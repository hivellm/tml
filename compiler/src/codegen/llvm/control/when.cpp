TML_MODULE("codegen_x86")

//! # LLVM IR Generator - When/Pattern Matching
//!
//! This file implements when expression and pattern comparison code generation.

#include "codegen/llvm/llvm_ir_gen.hpp"

namespace tml::codegen {

/// Parse a tuple LLVM type string into its element types.
/// e.g., "{ i32, i64, ptr }" -> ["i32", "i64", "ptr"]
static std::vector<std::string> parse_tuple_types(const std::string& tuple_type) {
    std::vector<std::string> element_types;
    if (tuple_type.size() > 2 && tuple_type.front() == '{' && tuple_type.back() == '}') {
        std::string inner = tuple_type.substr(2, tuple_type.size() - 4);
        int brace_depth = 0;
        int bracket_depth = 0;
        std::string current;

        for (size_t i = 0; i < inner.size(); ++i) {
            char c = inner[i];
            if (c == '{') {
                brace_depth++;
                current += c;
            } else if (c == '}') {
                brace_depth--;
                current += c;
            } else if (c == '[') {
                bracket_depth++;
                current += c;
            } else if (c == ']') {
                bracket_depth--;
                current += c;
            } else if (c == ',' && brace_depth == 0 && bracket_depth == 0) {
                size_t start = current.find_first_not_of(" ");
                size_t end = current.find_last_not_of(" ");
                if (start != std::string::npos) {
                    element_types.push_back(current.substr(start, end - start + 1));
                }
                current.clear();
            } else {
                current += c;
            }
        }
        if (!current.empty()) {
            size_t start = current.find_first_not_of(" ");
            size_t end = current.find_last_not_of(" ");
            if (start != std::string::npos) {
                element_types.push_back(current.substr(start, end - start + 1));
            }
        }
    }
    return element_types;
}

/// True if the payload pattern list is eligible for the multi-field binding
/// path in `gen_when` — every element must be either an IdentPattern
/// (named binding, wildcard-by-prefix-`_`, or real binding) or a
/// WildcardPattern. Anything else (LiteralPattern, TuplePattern, nested
/// EnumPattern) falls through to the single-field or unsupported paths.
static bool multi_field_pattern_eligible(
    const std::vector<std::unique_ptr<parser::Pattern>>& payload) {
    bool saw_binding = false;
    for (const auto& elem : payload) {
        if (elem->is<parser::IdentPattern>()) {
            saw_binding = true;
            continue;
        }
        if (elem->is<parser::WildcardPattern>()) {
            continue;
        }
        return false;
    }
    // Require at least one real binding in the payload — a pure all-`_`
    // form like Two(_, _) is a match-only (no binding) and the branch's
    // loop does nothing useful; the variant-tag comparison in
    // gen_pattern_cmp already handles that case.
    return saw_binding;
}

auto LLVMIRGen::gen_pattern_cmp(const parser::Pattern& pattern, const std::string& scrutinee,
                                const std::string& scrutinee_type, const std::string& tag,
                                bool is_primitive) -> std::string {
    if (pattern.is<parser::LiteralPattern>()) {
        const auto& lit_pat = pattern.as<parser::LiteralPattern>();
        std::string lit_val;

        // Get literal value based on token type
        if (lit_pat.literal.kind == lexer::TokenKind::IntLiteral) {
            // Convert to decimal for LLVM IR (handles 0x, 0b, 0o prefixes)
            lit_val = std::to_string(lit_pat.literal.int_value().value);
        } else if (lit_pat.literal.kind == lexer::TokenKind::BoolLiteral) {
            lit_val = lit_pat.literal.bool_value() ? "1" : "0";
        } else if (lit_pat.literal.kind == lexer::TokenKind::FloatLiteral) {
            lit_val = std::to_string(lit_pat.literal.float_value().value);
        } else if (lit_pat.literal.kind == lexer::TokenKind::StringLiteral) {
            // String pattern matching: direct strcmp (Str is never null)
            std::string str_val = std::string(lit_pat.literal.string_value().value);
            std::string pattern_str = add_string_literal(str_val);

            std::string cmp_result = fresh_reg();
            emit_line("  " + cmp_result + " = call i32 @strcmp(ptr " + scrutinee + ", ptr " +
                      pattern_str + ")");

            std::string cmp = fresh_reg();
            emit_line("  " + cmp + " = icmp eq i32 " + cmp_result + ", 0");
            return cmp;
        } else {
            // Unsupported literal type
            return "";
        }

        std::string cmp = fresh_reg();
        if (scrutinee_type == "float" || scrutinee_type == "double") {
            emit_line("  " + cmp + " = fcmp oeq " + scrutinee_type + " " + scrutinee + ", " +
                      lit_val);
        } else {
            emit_line("  " + cmp + " = icmp eq " + scrutinee_type + " " + scrutinee + ", " +
                      lit_val);
        }
        return cmp;
    } else if (pattern.is<parser::EnumPattern>()) {
        const auto& enum_pat = pattern.as<parser::EnumPattern>();
        std::string variant_name;
        if (enum_pat.path.segments.size() >= 1) {
            variant_name = enum_pat.path.segments.back();
        }

        // Find variant tag
        int variant_tag = -1;
        std::string scrutinee_enum_name;
        if (scrutinee_type.starts_with("%struct.")) {
            scrutinee_enum_name = scrutinee_type.substr(8);
        }

        // For nullable Maybe (ptr type), use well-known variant tags
        // Just=0, Nothing=1 (matches the non-nullable encoding)
        if (scrutinee_enum_name.empty() && scrutinee_type == "ptr" &&
            (variant_name == "Just" || variant_name == "Nothing")) {
            variant_tag = (variant_name == "Just") ? 0 : 1;
        }

        if (!scrutinee_enum_name.empty()) {
            std::string key = scrutinee_enum_name + "::" + variant_name;
            auto it = enum_variants_.find(key);
            if (it != enum_variants_.end()) {
                variant_tag = it->second;
            }
        }

        // Fallback: Try full path
        if (variant_tag < 0) {
            std::string full_path;
            for (size_t i = 0; i < enum_pat.path.segments.size(); ++i) {
                if (i > 0)
                    full_path += "::";
                full_path += enum_pat.path.segments[i];
            }
            auto it = enum_variants_.find(full_path);
            if (it != enum_variants_.end()) {
                variant_tag = it->second;
            }
        }

        if (variant_tag >= 0) {
            // For unit-only enums (represented as just i32), scrutinee IS the tag
            // If tag is empty, use scrutinee directly
            std::string tag_value = tag.empty() ? scrutinee : tag;
            // Use the @repr tag width for the loaded discriminant (default i32);
            // for primitive representations the scrutinee's own type applies.
            std::string cmp_type = tag.empty() ? scrutinee_type : enum_tag_llvm_type(scrutinee_type);

            // For @flags enums, use bitwise AND (check if flag IS SET)
            // instead of equality (which only matches exact value)
            if (!scrutinee_enum_name.empty() && flags_enums_.count(scrutinee_enum_name) > 0) {
                std::string masked = fresh_reg();
                emit_line("  " + masked + " = and " + cmp_type + " " + tag_value + ", " +
                          std::to_string(variant_tag));
                std::string cmp = fresh_reg();
                emit_line("  " + cmp + " = icmp ne " + cmp_type + " " + masked + ", 0");
                return cmp;
            }

            std::string cmp = fresh_reg();
            emit_line("  " + cmp + " = icmp eq " + cmp_type + " " + tag_value + ", " +
                      std::to_string(variant_tag));
            return cmp;
        }
        return "";
    } else if (pattern.is<parser::IdentPattern>()) {
        const auto& ident_pat = pattern.as<parser::IdentPattern>();

        // For primitives, IdentPattern is a binding (always matches)
        if (is_primitive) {
            return "";
        }

        // For enums, check if it's a unit variant
        int variant_tag = -1;
        std::string scrutinee_enum_name;
        if (scrutinee_type.starts_with("%struct.")) {
            scrutinee_enum_name = scrutinee_type.substr(8);
        }

        // For nullable Maybe (ptr type), use well-known variant tags
        if (scrutinee_enum_name.empty() && scrutinee_type == "ptr" &&
            (ident_pat.name == "Just" || ident_pat.name == "Nothing")) {
            variant_tag = (ident_pat.name == "Just") ? 0 : 1;
        }

        if (!scrutinee_enum_name.empty()) {
            std::string key = scrutinee_enum_name + "::" + ident_pat.name;
            auto it = enum_variants_.find(key);
            if (it != enum_variants_.end()) {
                variant_tag = it->second;
            }
        }

        if (variant_tag >= 0) {
            // For unit-only enums (represented as just i32), scrutinee IS the tag
            // If tag is empty, use scrutinee directly
            std::string tag_value = tag.empty() ? scrutinee : tag;
            // Use the @repr tag width for the loaded discriminant (default i32);
            // for primitive representations the scrutinee's own type applies.
            std::string cmp_type = tag.empty() ? scrutinee_type : enum_tag_llvm_type(scrutinee_type);

            // For @flags enums, use bitwise AND (check if flag IS SET)
            if (!scrutinee_enum_name.empty() && flags_enums_.count(scrutinee_enum_name) > 0) {
                std::string masked = fresh_reg();
                emit_line("  " + masked + " = and " + cmp_type + " " + tag_value + ", " +
                          std::to_string(variant_tag));
                std::string cmp = fresh_reg();
                emit_line("  " + cmp + " = icmp ne " + cmp_type + " " + masked + ", 0");
                return cmp;
            }

            std::string cmp = fresh_reg();
            emit_line("  " + cmp + " = icmp eq " + cmp_type + " " + tag_value + ", " +
                      std::to_string(variant_tag));
            return cmp;
        }
        return ""; // Binding pattern - always matches
    } else if (pattern.is<parser::WildcardPattern>()) {
        return ""; // Always matches
    } else if (pattern.is<parser::RangePattern>()) {
        const auto& range_pat = pattern.as<parser::RangePattern>();

        // Generate comparisons for range bounds
        // Range pattern: start to end (exclusive) or start through end (inclusive)
        std::string cmp_start;
        std::string cmp_end;

        // Generate start comparison: scrutinee >= start
        if (range_pat.start.has_value()) {
            std::string start_val = gen_expr(*range_pat.start.value());
            std::string start_type = last_expr_type_;

            // Ensure types match
            if (start_type != scrutinee_type && !start_type.empty()) {
                // Try to convert if needed
                if ((scrutinee_type == "i64" && start_type == "i32") ||
                    (scrutinee_type == "i32" && start_type == "i64")) {
                    std::string conv = fresh_reg();
                    if (scrutinee_type == "i64" && start_type == "i32") {
                        emit_line("  " + conv + " = sext i32 " + start_val + " to i64");
                    } else {
                        emit_line("  " + conv + " = trunc i64 " + start_val + " to i32");
                    }
                    start_val = conv;
                }
            }

            cmp_start = fresh_reg();
            if (scrutinee_type == "float" || scrutinee_type == "double") {
                emit_line("  " + cmp_start + " = fcmp oge " + scrutinee_type + " " + scrutinee +
                          ", " + start_val);
            } else {
                emit_line("  " + cmp_start + " = icmp sge " + scrutinee_type + " " + scrutinee +
                          ", " + start_val);
            }
        }

        // Generate end comparison: scrutinee < end (exclusive) or scrutinee <= end (inclusive)
        if (range_pat.end.has_value()) {
            std::string end_val = gen_expr(*range_pat.end.value());
            std::string end_type = last_expr_type_;

            // Ensure types match
            if (end_type != scrutinee_type && !end_type.empty()) {
                if ((scrutinee_type == "i64" && end_type == "i32") ||
                    (scrutinee_type == "i32" && end_type == "i64")) {
                    std::string conv = fresh_reg();
                    if (scrutinee_type == "i64" && end_type == "i32") {
                        emit_line("  " + conv + " = sext i32 " + end_val + " to i64");
                    } else {
                        emit_line("  " + conv + " = trunc i64 " + end_val + " to i32");
                    }
                    end_val = conv;
                }
            }

            cmp_end = fresh_reg();
            if (scrutinee_type == "float" || scrutinee_type == "double") {
                if (range_pat.inclusive) {
                    emit_line("  " + cmp_end + " = fcmp ole " + scrutinee_type + " " + scrutinee +
                              ", " + end_val);
                } else {
                    emit_line("  " + cmp_end + " = fcmp olt " + scrutinee_type + " " + scrutinee +
                              ", " + end_val);
                }
            } else {
                if (range_pat.inclusive) {
                    emit_line("  " + cmp_end + " = icmp sle " + scrutinee_type + " " + scrutinee +
                              ", " + end_val);
                } else {
                    emit_line("  " + cmp_end + " = icmp slt " + scrutinee_type + " " + scrutinee +
                              ", " + end_val);
                }
            }
        }

        // Combine comparisons
        if (!cmp_start.empty() && !cmp_end.empty()) {
            std::string combined = fresh_reg();
            emit_line("  " + combined + " = and i1 " + cmp_start + ", " + cmp_end);
            return combined;
        } else if (!cmp_start.empty()) {
            return cmp_start; // Only lower bound
        } else if (!cmp_end.empty()) {
            return cmp_end; // Only upper bound
        }
        return ""; // Open range - always matches
    }
    return ""; // Default: always matches
}

auto LLVMIRGen::gen_when(const parser::WhenExpr& when) -> std::string {
    // phase44b: a scrutinee produced by a call/method-call is a TEMPORARY that
    // owns its payload with no other binding aliasing it (e.g. `when it.next()`
    // where `next()` clone-reads the element and returns `Maybe[T]`). Unlike a
    // named enum variable — whose payload the scrutinee itself will drop later —
    // a temporary's payload has no other owner, so an arm binding extracted from
    // it MUST be dropped at arm exit to balance the clone-read bump. Without this
    // the yielded copy leaks and the source's strong-count is never restored.
    bool scrutinee_is_temporary = when.scrutinee->is<parser::MethodCallExpr>() ||
                                  when.scrutinee->is<parser::CallExpr>();

    // Evaluate scrutinee
    std::string scrutinee = gen_expr(*when.scrutinee);
    std::string scrutinee_type = last_expr_type_;

    // Check if scrutinee is a string (Str type) by examining semantic type
    bool is_string_scrutinee = false;
    types::TypePtr scrutinee_semantic = infer_expr_type(*when.scrutinee);
    if (scrutinee_semantic && scrutinee_semantic->is<types::PrimitiveType>()) {
        const auto& prim = scrutinee_semantic->as<types::PrimitiveType>();
        is_string_scrutinee = (prim.kind == types::PrimitiveKind::Str);
    }

    // If scrutinee_type is ptr, infer the actual struct type from the expression
    // Exception: strings remain as ptr for string pattern matching
    std::string scrutinee_ptr;
    if (scrutinee_type == "ptr") {
        if (!is_string_scrutinee && scrutinee_semantic) {
            scrutinee_type = llvm_type_from_semantic(scrutinee_semantic);
        }
        // scrutinee is already a pointer, use it directly
        scrutinee_ptr = scrutinee;
    } else {
        // Allocate space for scrutinee and store the value
        scrutinee_ptr = fresh_reg();
        emit_line("  " + scrutinee_ptr + " = alloca " + scrutinee_type);
        emit_line("  store " + scrutinee_type + " " + scrutinee + ", ptr " + scrutinee_ptr);
    }

    // Check if scrutinee is a simple primitive type (not enum/struct)
    // Strings are also treated as primitives for pattern matching (compared with str_eq)
    bool is_primitive_scrutinee =
        is_string_scrutinee ||
        (scrutinee_type == "i8" || scrutinee_type == "i16" || scrutinee_type == "i32" ||
         scrutinee_type == "i64" || scrutinee_type == "i128" || scrutinee_type == "float" ||
         scrutinee_type == "double" || scrutinee_type == "i1");

    // Check for nullable Maybe (ptr-optimized Maybe[Str], Maybe[ref T], etc.)
    bool is_nullable_maybe = false;
    if (scrutinee_type == "ptr" && !is_string_scrutinee && scrutinee_semantic &&
        scrutinee_semantic->is<types::NamedType>() &&
        scrutinee_semantic->as<types::NamedType>().name == "Maybe") {
        is_nullable_maybe = true;
    }

    // For enums/structs, extract tag; for primitives (including strings), we'll compare directly
    std::string tag;
    if (!is_primitive_scrutinee) {
        if (is_nullable_maybe) {
            // Nullable pointer optimization: null = Nothing (tag 1), non-null = Just (tag 0)
            std::string is_null = fresh_reg();
            emit_line("  " + is_null + " = icmp eq ptr " + scrutinee + ", null");
            tag = fresh_reg();
            emit_line("  " + tag + " = zext i1 " + is_null + " to i32");
        } else {
            // Extract tag (field 0). Width follows @repr (default i32).
            std::string tag_ptr = fresh_reg();
            emit_line("  " + tag_ptr + " = getelementptr inbounds " + scrutinee_type + ", ptr " +
                      scrutinee_ptr + ", i32 0, i32 0");
            tag = fresh_reg();
            emit_line("  " + tag + " = load " + enum_tag_llvm_type(scrutinee_type) + ", ptr " +
                      tag_ptr);
        }
    }

    // Generate labels for each arm + end
    std::vector<std::string> arm_labels;
    for (size_t i = 0; i < when.arms.size(); ++i) {
        arm_labels.push_back(fresh_label("when_arm"));
    }
    std::string label_end = fresh_label("when_end");

    // Allocate temporary for result - will track actual type during arm processing
    std::string result_ptr = fresh_reg();
    std::string result_type = "void"; // Default void, updated when an arm produces a value
    bool result_type_set = false;
    bool all_arms_terminate = true;
    // Use [4 x i64] (32 bytes) to accommodate fat pointers and other multi-word types.
    // The result_ptr is treated as an opaque ptr — the actual type is tracked in result_type
    // and used for loads/stores. 32 bytes handles: primitives, ptrs, fat ptrs ({ptr,ptr}),
    // and small structs. When-expressions returning larger types are rare.
    emit_line("  " + result_ptr + " = alloca [4 x i64]");

    // scrutinee_semantic already computed above for string detection

    // Pre-scan for switch eligibility: emit a single LLVM `switch` instruction for
    // dense integer patterns (≥4 LiteralPattern int/bool arms, no guards, no OrPattern).
    // LLVM lowers switch to a jump table or binary search — far faster than icmp chains.
    static constexpr int kMinSwitchArms = 4;
    bool can_use_switch = false;
    std::string sw_default_label;

    {
        bool is_int_scrutinee =
            (scrutinee_type == "i1" || scrutinee_type == "i8" || scrutinee_type == "i16" ||
             scrutinee_type == "i32" || scrutinee_type == "i64") &&
            !is_string_scrutinee;

        if (is_int_scrutinee) {
            bool all_eligible = true;
            int const_count = 0;
            for (const auto& a : when.arms) {
                if (a.guard.has_value()) {
                    all_eligible = false;
                    break;
                }
                if (a.pattern->is<parser::WildcardPattern>())
                    continue;
                if (a.pattern->is<parser::IdentPattern>() && is_primitive_scrutinee)
                    continue; // binding (catch-all)
                if (!a.pattern->is<parser::LiteralPattern>()) {
                    all_eligible = false;
                    break;
                }
                const auto& lit = a.pattern->as<parser::LiteralPattern>();
                if (lit.literal.kind != lexer::TokenKind::IntLiteral &&
                    lit.literal.kind != lexer::TokenKind::BoolLiteral) {
                    all_eligible = false;
                    break;
                }
                ++const_count;
            }
            can_use_switch = all_eligible && (const_count >= kMinSwitchArms);
        }
    }

    if (can_use_switch) {
        // Default arm: first wildcard/binding arm, or label_end if no catch-all
        sw_default_label = label_end;
        for (size_t ai = 0; ai < when.arms.size(); ++ai) {
            const auto& a = when.arms[ai];
            if (a.pattern->is<parser::WildcardPattern>() ||
                (a.pattern->is<parser::IdentPattern>() && is_primitive_scrutinee)) {
                sw_default_label = arm_labels[ai];
                break;
            }
        }
        emit_line("  switch " + scrutinee_type + " " + scrutinee + ", label %" +
                  sw_default_label + " [");
        for (size_t ai = 0; ai < when.arms.size(); ++ai) {
            const auto& a = when.arms[ai];
            if (!a.pattern->is<parser::LiteralPattern>())
                continue;
            const auto& lit = a.pattern->as<parser::LiteralPattern>();
            int64_t sw_val = 0;
            if (lit.literal.kind == lexer::TokenKind::IntLiteral)
                sw_val = lit.literal.int_value().value;
            else
                sw_val = lit.literal.bool_value() ? 1 : 0;
            emit_line("    " + scrutinee_type + " " + std::to_string(sw_val) + ", label %" +
                      arm_labels[ai]);
        }
        emit_line("  ]");
    }

    // Generate per-arm comparison and body
    for (size_t arm_idx = 0; arm_idx < when.arms.size(); ++arm_idx) {
        const auto& arm = when.arms[arm_idx];
        std::string next_label;
        if (!can_use_switch) {
            next_label =
                (arm_idx + 1 < when.arms.size()) ? fresh_label("when_next") : label_end;

        // Check if pattern matches
        // Handle OrPattern: generate comparisons for each sub-pattern and OR them together
        if (arm.pattern->is<parser::OrPattern>()) {
            const auto& or_pat = arm.pattern->as<parser::OrPattern>();
            std::vector<std::string> cmp_results;

            for (const auto& sub_pattern : or_pat.patterns) {
                std::string cmp = gen_pattern_cmp(*sub_pattern, scrutinee, scrutinee_type, tag,
                                                  is_primitive_scrutinee);
                if (!cmp.empty()) {
                    cmp_results.push_back(cmp);
                }
            }

            if (cmp_results.empty()) {
                // All patterns always match (all wildcards)
                emit_line("  br label %" + arm_labels[arm_idx]);
            } else if (cmp_results.size() == 1) {
                emit_line("  br i1 " + cmp_results[0] + ", label %" + arm_labels[arm_idx] +
                          ", label %" + next_label);
            } else {
                // Combine with OR
                std::string combined = cmp_results[0];
                for (size_t i = 1; i < cmp_results.size(); ++i) {
                    std::string new_combined = fresh_reg();
                    emit_line("  " + new_combined + " = or i1 " + combined + ", " + cmp_results[i]);
                    combined = new_combined;
                }
                emit_line("  br i1 " + combined + ", label %" + arm_labels[arm_idx] + ", label %" +
                          next_label);
            }
        } else if (arm.pattern->is<parser::TuplePattern>()) {
            // Tuple pattern: check each element's pattern (e.g., (Just(a), Just(b)))
            const auto& tuple_pat = arm.pattern->as<parser::TuplePattern>();
            std::vector<std::string> elem_types = parse_tuple_types(scrutinee_type);

            // Get semantic element types for enum variant lookup
            std::vector<types::TypePtr> semantic_elem_types;
            if (scrutinee_semantic && scrutinee_semantic->is<types::TupleType>()) {
                const auto& tup = scrutinee_semantic->as<types::TupleType>();
                semantic_elem_types = tup.elements;
            }

            std::vector<std::string> cmp_results;

            for (size_t ei = 0; ei < tuple_pat.elements.size(); ++ei) {
                const auto& elem_pat = *tuple_pat.elements[ei];
                std::string et = ei < elem_types.size() ? elem_types[ei] : "i32";
                types::TypePtr sem_elem =
                    ei < semantic_elem_types.size() ? semantic_elem_types[ei] : nullptr;

                if (elem_pat.is<parser::EnumPattern>()) {
                    const auto& enum_elem = elem_pat.as<parser::EnumPattern>();
                    std::string variant_name;
                    if (!enum_elem.path.segments.empty()) {
                        variant_name = enum_elem.path.segments.back();
                    }

                    // Find variant tag
                    int variant_tag = -1;
                    // Try using the semantic element type name
                    std::string enum_name;
                    if (sem_elem && sem_elem->is<types::NamedType>()) {
                        enum_name = sem_elem->as<types::NamedType>().name;
                    }
                    if (enum_name.empty() && et.starts_with("%struct.")) {
                        enum_name = et.substr(8);
                    }

                    if (!enum_name.empty()) {
                        std::string key = enum_name + "::" + variant_name;
                        auto it = enum_variants_.find(key);
                        if (it != enum_variants_.end()) {
                            variant_tag = it->second;
                        }
                    }

                    if (variant_tag >= 0) {
                        // Extract the i-th element from the tuple
                        std::string elem_ptr = fresh_reg();
                        emit_line("  " + elem_ptr + " = getelementptr inbounds " + scrutinee_type +
                                  ", ptr " + scrutinee_ptr + ", i32 0, i32 " + std::to_string(ei));

                        // Check for nullable Maybe (ptr-optimized)
                        bool elem_is_nullable_maybe = (et == "ptr" && enum_name == "Maybe");

                        std::string cmp;
                        if (elem_is_nullable_maybe) {
                            // Nullable: null = Nothing (tag 1), non-null = Just (tag 0)
                            std::string elem_val = fresh_reg();
                            emit_line("  " + elem_val + " = load ptr, ptr " + elem_ptr);
                            std::string is_null = fresh_reg();
                            emit_line("  " + is_null + " = icmp eq ptr " + elem_val + ", null");
                            // tag 0 = Just, tag 1 = Nothing
                            // variant_tag 0 = Just: match when NOT null (is_null == false)
                            // variant_tag 1 = Nothing: match when null (is_null == true)
                            if (variant_tag == 0) {
                                // Just: match when not null
                                cmp = fresh_reg();
                                emit_line("  " + cmp + " = icmp ne ptr " + elem_val + ", null");
                            } else {
                                // Nothing: match when null
                                cmp = is_null;
                            }
                        } else {
                            std::string tag_ptr = fresh_reg();
                            emit_line("  " + tag_ptr + " = getelementptr inbounds " + et +
                                      ", ptr " + elem_ptr + ", i32 0, i32 0");
                            std::string elem_tag_ty = enum_tag_llvm_type(et);
                            std::string elem_tag = fresh_reg();
                            emit_line("  " + elem_tag + " = load " + elem_tag_ty + ", ptr " +
                                      tag_ptr);
                            cmp = fresh_reg();
                            emit_line("  " + cmp + " = icmp eq " + elem_tag_ty + " " + elem_tag +
                                      ", " + std::to_string(variant_tag));
                        }
                        cmp_results.push_back(cmp);
                    }
                } else if (elem_pat.is<parser::IdentPattern>()) {
                    // Check if it's a unit variant name
                    const auto& ident = elem_pat.as<parser::IdentPattern>();
                    std::string enum_name;
                    if (sem_elem && sem_elem->is<types::NamedType>()) {
                        enum_name = sem_elem->as<types::NamedType>().name;
                    }
                    if (enum_name.empty() && et.starts_with("%struct.")) {
                        enum_name = et.substr(8);
                    }
                    if (!enum_name.empty()) {
                        std::string key = enum_name + "::" + ident.name;
                        auto it = enum_variants_.find(key);
                        if (it != enum_variants_.end()) {
                            // It's a unit variant - extract tag and compare
                            std::string elem_ptr = fresh_reg();
                            emit_line("  " + elem_ptr + " = getelementptr inbounds " +
                                      scrutinee_type + ", ptr " + scrutinee_ptr + ", i32 0, i32 " +
                                      std::to_string(ei));

                            bool elem_is_nullable_maybe = (et == "ptr" && enum_name == "Maybe");

                            std::string cmp;
                            if (elem_is_nullable_maybe) {
                                // Nullable Maybe: null = Nothing (tag 1), non-null = Just (tag 0)
                                std::string elem_val = fresh_reg();
                                emit_line("  " + elem_val + " = load ptr, ptr " + elem_ptr);
                                if (it->second == 0) {
                                    // Just: match when not null
                                    cmp = fresh_reg();
                                    emit_line("  " + cmp + " = icmp ne ptr " + elem_val + ", null");
                                } else {
                                    // Nothing: match when null
                                    cmp = fresh_reg();
                                    emit_line("  " + cmp + " = icmp eq ptr " + elem_val + ", null");
                                }
                            } else {
                                std::string tag_ptr = fresh_reg();
                                emit_line("  " + tag_ptr + " = getelementptr inbounds " + et +
                                          ", ptr " + elem_ptr + ", i32 0, i32 0");
                                std::string elem_tag_ty = enum_tag_llvm_type(et);
                                std::string elem_tag = fresh_reg();
                                emit_line("  " + elem_tag + " = load " + elem_tag_ty + ", ptr " +
                                          tag_ptr);
                                cmp = fresh_reg();
                                emit_line("  " + cmp + " = icmp eq " + elem_tag_ty + " " +
                                          elem_tag + ", " + std::to_string(it->second));
                            }
                            cmp_results.push_back(cmp);
                        }
                        // else: binding pattern, always matches - no cmp needed
                    }
                }
                // WildcardPattern and other always-match patterns: no comparison needed
            }

            if (cmp_results.empty()) {
                emit_line("  br label %" + arm_labels[arm_idx]);
            } else if (cmp_results.size() == 1) {
                emit_line("  br i1 " + cmp_results[0] + ", label %" + arm_labels[arm_idx] +
                          ", label %" + next_label);
            } else {
                // AND all element comparisons together
                std::string combined = cmp_results[0];
                for (size_t ci = 1; ci < cmp_results.size(); ++ci) {
                    std::string new_combined = fresh_reg();
                    emit_line("  " + new_combined + " = and i1 " + combined + ", " +
                              cmp_results[ci]);
                    combined = new_combined;
                }
                emit_line("  br i1 " + combined + ", label %" + arm_labels[arm_idx] + ", label %" +
                          next_label);
            }
        } else {
            // Single pattern
            std::string cmp = gen_pattern_cmp(*arm.pattern, scrutinee, scrutinee_type, tag,
                                              is_primitive_scrutinee);
            if (cmp.empty()) {
                // Pattern always matches (wildcard, binding, etc.)
                emit_line("  br label %" + arm_labels[arm_idx]);
            } else {
                emit_line("  br i1 " + cmp + ", label %" + arm_labels[arm_idx] + ", label %" +
                          next_label);
            }
        }
        } // end if (!can_use_switch) — comparison dispatch

        // Generate arm body
        emit_line(arm_labels[arm_idx] + ":");
        block_terminated_ = false;

        // Push a drop scope for arm-local bindings (e.g., destructured guards)
        push_drop_scope();
        // Save current locals so we can clean up arm-scoped bindings later
        auto saved_locals = locals_;

        // Bind pattern variables
        if (arm.pattern->is<parser::EnumPattern>()) {
            const auto& enum_pat = arm.pattern->as<parser::EnumPattern>();

            if (enum_pat.payload.has_value() && !enum_pat.payload->empty()) {
                // Check if the payload type is Unit (zero-sized) — if so, skip the
                // GEP entirely since the enum struct only has a discriminant field.
                // Example: Maybe[Unit] = { i32 } — no field at index 1.
                bool payload_is_unit = false;
                if (scrutinee_semantic && scrutinee_semantic->is<types::NamedType>()) {
                    const auto& named_check = scrutinee_semantic->as<types::NamedType>();
                    std::string variant_check;
                    if (!enum_pat.path.segments.empty()) {
                        variant_check = enum_pat.path.segments.back();
                    }
                    types::TypePtr payload_check = nullptr;
                    if (named_check.name == "Maybe" && !named_check.type_args.empty() &&
                        variant_check == "Just") {
                        payload_check = named_check.type_args[0];
                    } else if (named_check.name == "Outcome" && named_check.type_args.size() >= 2) {
                        if (variant_check == "Ok")
                            payload_check = named_check.type_args[0];
                        else if (variant_check == "Err")
                            payload_check = named_check.type_args[1];
                    }
                    if (payload_check && payload_check->is<types::PrimitiveType>()) {
                        auto kind = payload_check->as<types::PrimitiveType>().kind;
                        payload_is_unit = (kind == types::PrimitiveKind::Unit);
                    }
                }

                // Extract payload pointer (points to the data bytes of the enum)
                std::string payload_ptr;
                if (payload_is_unit) {
                    // Unit payload — zero-sized, no data field in the enum struct.
                    // Skip GEP and use a null pointer as a dummy (won't be dereferenced).
                    payload_ptr = "null";
                } else if (is_nullable_maybe) {
                    // Nullable pointer optimization: the scrutinee IS the payload (a ptr value)
                    // For Just(x), bind x to the scrutinee pointer directly
                    // We need a pointer to the value for consistency with the binding code below
                    payload_ptr = fresh_reg();
                    emit_line("  " + payload_ptr + " = alloca ptr");
                    emit_line("  store ptr " + scrutinee + ", ptr " + payload_ptr);
                } else {
                    payload_ptr = fresh_reg();
                    emit_line("  " + payload_ptr + " = getelementptr inbounds " + scrutinee_type +
                              ", ptr " + scrutinee_ptr + ", i32 0, i32 1");
                }

                // Get the semantic type of the scrutinee to find the payload type
                // (scrutinee_semantic is already computed at the start of gen_when)

                // Check if the payload pattern is a TuplePattern
                if (enum_pat.payload->at(0)->is<parser::TuplePattern>()) {
                    const auto& tuple_pat = enum_pat.payload->at(0)->as<parser::TuplePattern>();

                    // Get the tuple type from the enum's type arguments
                    // For Outcome[T, E], Ok's payload is T
                    // For Maybe[T], Just's payload is T
                    types::TypePtr payload_type = nullptr;
                    if (scrutinee_semantic && scrutinee_semantic->is<types::NamedType>()) {
                        const auto& named = scrutinee_semantic->as<types::NamedType>();
                        std::string variant_name;
                        if (!enum_pat.path.segments.empty()) {
                            variant_name = enum_pat.path.segments.back();
                        }

                        // For Outcome: Ok uses type_args[0] (T), Err uses type_args[1] (E)
                        if (named.name == "Outcome" && named.type_args.size() >= 2) {
                            if (variant_name == "Ok") {
                                payload_type = named.type_args[0];
                            } else if (variant_name == "Err") {
                                payload_type = named.type_args[1];
                            }
                        }
                        // For Maybe: Just uses type_args[0] (T)
                        else if (named.name == "Maybe" && !named.type_args.empty()) {
                            if (variant_name == "Just") {
                                payload_type = named.type_args[0];
                            }
                        } else {
                            // Look up the enum definition to get the payload type
                            auto enum_def = env_.lookup_enum(named.name);
                            if (enum_def.has_value()) {
                                for (const auto& [var_name, var_payloads] : enum_def->variants) {
                                    if (var_name == variant_name && !var_payloads.empty()) {
                                        payload_type = var_payloads[0];
                                        break;
                                    }
                                }
                            }
                            // For generic enums, substitute type parameters
                            if (payload_type && !named.type_args.empty()) {
                                std::unordered_map<std::string, types::TypePtr> enum_type_subs;
                                auto enum_def2 = env_.lookup_enum(named.name);
                                if (enum_def2 && !enum_def2->type_params.empty()) {
                                    for (size_t i = 0; i < enum_def2->type_params.size() &&
                                                       i < named.type_args.size();
                                         ++i) {
                                        enum_type_subs[enum_def2->type_params[i]] =
                                            named.type_args[i];
                                    }
                                }
                                if (!enum_type_subs.empty()) {
                                    payload_type =
                                        types::substitute_type(payload_type, enum_type_subs);
                                }
                            }
                        }
                    }

                    // The payload is a tuple stored as an anonymous struct
                    // Get the element types from the payload_type if it's a TupleType
                    std::vector<types::TypePtr> element_types;
                    if (payload_type && payload_type->is<types::TupleType>()) {
                        element_types = payload_type->as<types::TupleType>().elements;
                    }

                    // Get the LLVM type of the tuple for proper GEP
                    std::string tuple_llvm_type =
                        payload_type ? llvm_type_from_semantic(payload_type, true) : "{ i64, i64 }";

                    // For each element in the tuple pattern, extract and bind
                    for (size_t i = 0; i < tuple_pat.elements.size(); ++i) {
                        const auto& elem_pat = tuple_pat.elements[i];

                        if (elem_pat->is<parser::IdentPattern>()) {
                            const auto& ident = elem_pat->as<parser::IdentPattern>();

                            // Skip wildcard patterns like _stride
                            if (ident.name.empty() || ident.name[0] == '_') {
                                continue;
                            }

                            // Get the element type (from inference or default to i64)
                            std::string elem_type = "i64";
                            types::TypePtr elem_semantic_type = nullptr;
                            if (i < element_types.size()) {
                                elem_semantic_type = element_types[i];
                                elem_type = llvm_type_from_semantic(elem_semantic_type, true);
                            }

                            // Extract the i-th element from the tuple
                            // The tuple is stored at payload_ptr as tuple_llvm_type
                            std::string elem_ptr = fresh_reg();
                            emit_line("  " + elem_ptr + " = getelementptr inbounds " +
                                      tuple_llvm_type + ", ptr " + payload_ptr + ", i32 0, i32 " +
                                      std::to_string(i));

                            // Alias the payload pointer so `ref val` / `mut ref val`
                            // returns a pointer into the original struct (not a
                            // dangling pointer to a local copy).  gen_ident loads
                            // through the pointer for by-value access.
                            locals_[ident.name] =
                                VarInfo{elem_ptr, elem_type, elem_semantic_type, std::nullopt};
                        } else if (elem_pat->is<parser::WildcardPattern>()) {
                            // Wildcard _ - skip binding
                            continue;
                        }
                    }
                } else if (enum_pat.payload->size() > 1 &&
                           multi_field_pattern_eligible(*enum_pat.payload)) {
                    // Multi-field variant pattern: Two(a, b), Two(_, b), Two(a, _), etc.
                    // Each element is either an IdentPattern (binds a field) or a
                    // WildcardPattern (skips binding). The guard used to require
                    // payload[0] to be IdentPattern, which made Two(_, b) fall
                    // through to the no-binding path — leaving `b` unresolved
                    // ("Unknown variable" at codegen time). Allow any mix of
                    // Ident / Wildcard at any position; the per-element loop
                    // below already skips non-binding forms.

                    // Look up the enum variant's payload types
                    std::vector<types::TypePtr> field_types;
                    if (scrutinee_semantic && scrutinee_semantic->is<types::NamedType>()) {
                        const auto& named = scrutinee_semantic->as<types::NamedType>();
                        std::string variant_name;
                        if (!enum_pat.path.segments.empty()) {
                            variant_name = enum_pat.path.segments.back();
                        }
                        auto enum_def = env_.lookup_enum(named.name);
                        if (enum_def.has_value()) {
                            for (const auto& [var_name, var_payloads] : enum_def->variants) {
                                if (var_name == variant_name) {
                                    field_types = var_payloads;
                                    break;
                                }
                            }
                        }
                        // For generic enums, substitute type parameters
                        if (!field_types.empty() && !named.type_args.empty()) {
                            std::unordered_map<std::string, types::TypePtr> enum_type_subs;
                            if (enum_def && !enum_def->type_params.empty()) {
                                for (size_t i = 0;
                                     i < enum_def->type_params.size() && i < named.type_args.size();
                                     ++i) {
                                    enum_type_subs[enum_def->type_params[i]] = named.type_args[i];
                                }
                            }
                            if (!enum_type_subs.empty()) {
                                for (auto& ft : field_types) {
                                    ft = types::substitute_type(ft, enum_type_subs);
                                }
                            }
                        }
                    }

                    // Build tuple LLVM type from field types
                    std::vector<std::string> field_llvm_types;
                    for (size_t i = 0; i < field_types.size(); ++i) {
                        field_llvm_types.push_back(llvm_type_from_semantic(field_types[i], true));
                    }
                    // Fallback if type lookup failed
                    while (field_llvm_types.size() < enum_pat.payload->size()) {
                        field_llvm_types.push_back("i64");
                    }

                    std::string tuple_type = "{ ";
                    for (size_t i = 0; i < field_llvm_types.size(); ++i) {
                        if (i > 0)
                            tuple_type += ", ";
                        tuple_type += field_llvm_types[i];
                    }
                    tuple_type += " }";

                    // Bind each field
                    for (size_t i = 0; i < enum_pat.payload->size(); ++i) {
                        if (!enum_pat.payload->at(i)->is<parser::IdentPattern>())
                            continue;
                        const auto& ident = enum_pat.payload->at(i)->as<parser::IdentPattern>();
                        if (ident.name.empty() || ident.name[0] == '_')
                            continue;

                        std::string elem_type = field_llvm_types[i];
                        types::TypePtr elem_semantic =
                            i < field_types.size() ? field_types[i] : nullptr;

                        std::string elem_ptr = fresh_reg();
                        emit_line("  " + elem_ptr + " = getelementptr inbounds " + tuple_type +
                                  ", ptr " + payload_ptr + ", i32 0, i32 " + std::to_string(i));

                        // Alias the payload pointer so `ref val` / `mut ref val`
                        // returns a pointer into the original struct.
                        locals_[ident.name] =
                            VarInfo{elem_ptr, elem_type, elem_semantic, std::nullopt};
                    }
                } else if (enum_pat.payload->at(0)->is<parser::IdentPattern>()) {
                    // Simple ident pattern - original behavior (single field)
                    const auto& ident = enum_pat.payload->at(0)->as<parser::IdentPattern>();

                    // Get payload type from enum type args
                    types::TypePtr payload_type = nullptr;
                    if (scrutinee_semantic && scrutinee_semantic->is<types::NamedType>()) {
                        const auto& named = scrutinee_semantic->as<types::NamedType>();
                        std::string variant_name;
                        if (!enum_pat.path.segments.empty()) {
                            variant_name = enum_pat.path.segments.back();
                        }

                        if (named.name == "Outcome" && named.type_args.size() >= 2) {
                            if (variant_name == "Ok") {
                                payload_type = named.type_args[0];
                            } else if (variant_name == "Err") {
                                payload_type = named.type_args[1];
                            }
                        } else if (named.name == "Maybe" && !named.type_args.empty()) {
                            if (variant_name == "Just") {
                                payload_type = named.type_args[0];
                            }
                        } else {
                            // Look up the enum definition to get the payload type
                            auto enum_def = env_.lookup_enum(named.name);
                            if (enum_def.has_value()) {
                                // Find the variant and get its payload type
                                for (const auto& [var_name, var_payloads] : enum_def->variants) {
                                    if (var_name == variant_name && !var_payloads.empty()) {
                                        payload_type = var_payloads[0];
                                        break;
                                    }
                                }
                            }
                            // For generic enums, the payload type may be a type parameter (T)
                            // Use type args from the scrutinee type to substitute
                            if (payload_type && !named.type_args.empty()) {
                                // Build type subs from enum type params -> type args
                                std::unordered_map<std::string, types::TypePtr> enum_type_subs;
                                auto enum_def2 = env_.lookup_enum(named.name);
                                if (enum_def2 && !enum_def2->type_params.empty()) {
                                    for (size_t i = 0; i < enum_def2->type_params.size() &&
                                                       i < named.type_args.size();
                                         ++i) {
                                        enum_type_subs[enum_def2->type_params[i]] =
                                            named.type_args[i];
                                    }
                                }
                                // Apply substitutions
                                if (!enum_type_subs.empty()) {
                                    payload_type =
                                        types::substitute_type(payload_type, enum_type_subs);
                                }
                            }
                        }
                    }

                    std::string bound_type =
                        payload_type ? llvm_type_from_semantic(payload_type, true) : "i64";

                    // If payload type inference failed (bound_type is fallback "i64"),
                    // check the compact enum layout map for the actual field type.
                    // With compact layouts like { i32, i32 }, loading i64 would
                    // read past the struct boundary.
                    if (!payload_type) {
                        auto pl_it = enum_payload_type_.find(scrutinee_type);
                        if (pl_it != enum_payload_type_.end() && !pl_it->second.empty()) {
                            bound_type = pl_it->second;
                        }
                    }

                    // Bind the variable as a pointer to the payload location.
                    // For struct/tuple types, this aliases the scrutinee's payload —
                    // the value is "moved" out of the Outcome/enum.
                    // For primitive types, this also aliases the payload pointer
                    // so that `ref val` / `mut ref val` returns a pointer into
                    // the original struct (not a dangling pointer to a local copy).
                    // gen_ident will load through the pointer when the value is
                    // used by value (e.g., val + 1).
                    locals_[ident.name] =
                        VarInfo{payload_ptr, bound_type, payload_type, std::nullopt};
                }
            }
        }
        // Bind struct pattern variables
        else if (arm.pattern->is<parser::StructPattern>()) {
            const auto& struct_pat = arm.pattern->as<parser::StructPattern>();

            // Get the struct type name from the pattern path
            std::string struct_name;
            if (!struct_pat.path.segments.empty()) {
                struct_name = struct_pat.path.segments.back();
            }

            // Get semantic type info for field types
            // (scrutinee_semantic is already computed at the start of gen_when)

            // Look up struct field info from struct_fields_
            auto struct_it = struct_fields_.find(struct_name);

            for (size_t i = 0; i < struct_pat.fields.size(); ++i) {
                const auto& [field_name, field_pattern] = struct_pat.fields[i];

                // Only handle ident patterns for now
                if (!field_pattern->is<parser::IdentPattern>()) {
                    continue;
                }

                const auto& ident = field_pattern->as<parser::IdentPattern>();
                if (ident.name.empty() || ident.name == "_") {
                    continue;
                }

                // Find field index in struct
                int field_idx = -1;
                std::string field_type = "i64"; // Default
                if (struct_it != struct_fields_.end()) {
                    const auto& fields = struct_it->second;
                    for (size_t fi = 0; fi < fields.size(); ++fi) {
                        if (fields[fi].name == field_name) {
                            field_idx = fields[fi].index;
                            field_type = fields[fi].llvm_type;
                            break;
                        }
                    }
                }

                if (field_idx < 0) {
                    // Field not found in struct_fields_, try to use sequential index
                    field_idx = static_cast<int>(i);
                }

                // Extract field pointer from scrutinee
                std::string field_ptr = fresh_reg();
                emit_line("  " + field_ptr + " = getelementptr inbounds " + scrutinee_type +
                          ", ptr " + scrutinee_ptr + ", i32 0, i32 " + std::to_string(field_idx));

                // For struct/complex types, store pointer directly
                if (field_type.starts_with("%struct.") || field_type.starts_with("{")) {
                    locals_[ident.name] = VarInfo{field_ptr, field_type, nullptr, std::nullopt};
                } else {
                    // For primitives, load and store
                    std::string field_val = fresh_reg();
                    emit_line("  " + field_val + " = load " + field_type + ", ptr " + field_ptr);

                    std::string var_alloca = fresh_reg();
                    emit_line("  " + var_alloca + " = alloca " + field_type);
                    emit_line("  store " + field_type + " " + field_val + ", ptr " + var_alloca);
                    locals_[ident.name] = VarInfo{var_alloca, field_type, nullptr, std::nullopt};
                }
            }
        }
        // Bind tuple pattern variables
        else if (arm.pattern->is<parser::TuplePattern>()) {
            const auto& tuple_pat = arm.pattern->as<parser::TuplePattern>();

            // Use the existing helper function for tuple pattern binding
            // (scrutinee_semantic is already computed at the start of gen_when)
            gen_tuple_pattern_binding(tuple_pat, scrutinee, scrutinee_type, scrutinee_semantic);
        }
        // Bind array pattern variables: [a, b, c] or [head, ..rest]
        else if (arm.pattern->is<parser::ArrayPattern>()) {
            const auto& array_pat = arm.pattern->as<parser::ArrayPattern>();

            // (scrutinee_semantic is already computed at the start of gen_when)

            // Parse element type from the array type string (e.g., "[5 x i32]" -> "i32")
            std::string elem_type = "i32"; // Default
            size_t x_pos = scrutinee_type.find(" x ");
            if (x_pos != std::string::npos) {
                size_t end_pos = scrutinee_type.rfind(']');
                if (end_pos != std::string::npos && end_pos > x_pos + 3) {
                    elem_type = scrutinee_type.substr(x_pos + 3, end_pos - x_pos - 3);
                }
            }

            // Get semantic element type if available
            types::TypePtr semantic_elem = nullptr;
            if (scrutinee_semantic && scrutinee_semantic->is<types::ArrayType>()) {
                const auto& arr = scrutinee_semantic->as<types::ArrayType>();
                semantic_elem = arr.element;
            }

            // Store the array value to a temporary so we can GEP into it
            std::string array_ptr = fresh_reg();
            emit_line("  " + array_ptr + " = alloca " + scrutinee_type);
            emit_line("  store " + scrutinee_type + " " + scrutinee + ", ptr " + array_ptr);

            // Bind each element pattern
            for (size_t i = 0; i < array_pat.elements.size(); ++i) {
                const auto& elem_pattern = *array_pat.elements[i];

                // Get pointer to element
                std::string elem_ptr = fresh_reg();
                emit_line("  " + elem_ptr + " = getelementptr inbounds " + scrutinee_type +
                          ", ptr " + array_ptr + ", i32 0, i32 " + std::to_string(i));

                // Load the element
                std::string elem_val = fresh_reg();
                emit_line("  " + elem_val + " = load " + elem_type + ", ptr " + elem_ptr);

                // Bind based on pattern type
                if (elem_pattern.is<parser::IdentPattern>()) {
                    const auto& ident = elem_pattern.as<parser::IdentPattern>();
                    if (!ident.name.empty() && ident.name != "_") {
                        std::string alloca_reg = fresh_reg();
                        emit_line("  " + alloca_reg + " = alloca " + elem_type);
                        emit_line("  store " + elem_type + " " + elem_val + ", ptr " + alloca_reg);
                        locals_[ident.name] =
                            VarInfo{alloca_reg, elem_type, semantic_elem, std::nullopt};
                    }
                } else if (elem_pattern.is<parser::WildcardPattern>()) {
                    // Ignore the value
                }
                // Note: Nested patterns could be added here recursively
            }

            // Handle rest pattern if present (e.g., [a, b, ..rest])
            // Rest pattern binds to the remaining elements as a slice/array
            if (array_pat.rest) {
                const auto& rest_pattern = *array_pat.rest;
                if (rest_pattern->is<parser::IdentPattern>()) {
                    const auto& rest_ident = rest_pattern->as<parser::IdentPattern>();
                    if (!rest_ident.name.empty() && rest_ident.name != "_") {
                        // Calculate remaining elements pointer
                        size_t rest_start = array_pat.elements.size();
                        std::string rest_ptr = fresh_reg();
                        emit_line("  " + rest_ptr + " = getelementptr inbounds " + scrutinee_type +
                                  ", ptr " + array_ptr + ", i32 0, i32 " +
                                  std::to_string(rest_start));
                        // Bind as a pointer to the rest of the array
                        locals_[rest_ident.name] =
                            VarInfo{rest_ptr, "ptr", scrutinee_semantic, std::nullopt};
                    }
                }
            }
        }
        // Bind ident pattern (simple variable binding to scrutinee)
        // Skip binding if the ident is a known enum unit variant (e.g., Nothing, None)
        // to avoid shadowing the variant name with a local variable.
        else if (arm.pattern->is<parser::IdentPattern>()) {
            const auto& ident = arm.pattern->as<parser::IdentPattern>();
            if (!ident.name.empty() && ident.name != "_") {
                // Check if this ident is actually a unit variant of the scrutinee enum
                bool is_unit_variant = false;
                if (scrutinee_type.starts_with("%struct.")) {
                    std::string enum_name = scrutinee_type.substr(8);
                    std::string key = enum_name + "::" + ident.name;
                    if (enum_variants_.find(key) != enum_variants_.end()) {
                        is_unit_variant = true;
                    }
                }
                // For nullable Maybe (ptr-optimized), check the semantic type.
                // When scrutinee_type is "ptr" (nullable pointer optimization),
                // "Nothing" is a unit variant, not a variable binding.
                if (!is_unit_variant && is_nullable_maybe && scrutinee_semantic &&
                    scrutinee_semantic->is<types::NamedType>()) {
                    const auto& named = scrutinee_semantic->as<types::NamedType>();
                    // Check if the ident is a known unit variant of the enum
                    for (const auto& [en, edecl] : pending_generic_enums_) {
                        if (en == named.name) {
                            for (const auto& v : edecl->variants) {
                                bool is_unit =
                                    (!v.tuple_fields.has_value() || v.tuple_fields->empty()) &&
                                    (!v.struct_fields.has_value() || v.struct_fields->empty());
                                if (v.name == ident.name && is_unit) {
                                    is_unit_variant = true;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }

                if (!is_unit_variant) {
                    // Bind the entire scrutinee to the variable
                    if (scrutinee_type.starts_with("%struct.") || scrutinee_type.starts_with("{")) {
                        locals_[ident.name] =
                            VarInfo{scrutinee_ptr, scrutinee_type, nullptr, std::nullopt};
                    } else {
                        std::string var_alloca = fresh_reg();
                        emit_line("  " + var_alloca + " = alloca " + scrutinee_type);
                        emit_line("  store " + scrutinee_type + " " + scrutinee + ", ptr " +
                                  var_alloca);
                        locals_[ident.name] =
                            VarInfo{var_alloca, scrutinee_type, nullptr, std::nullopt};
                    }
                }
            }
        }

        // Pattern guard (`Just(v) if pred(v) => ...`): the arm is taken only when
        // the guard holds over the bindings above; otherwise control falls to the
        // next arm's test. Evaluated before any arm binding is registered for
        // drop, so the false edge leaves nothing to clean up. (A `switch`
        // dispatch is never chosen when an arm has a guard — see above.)
        if (arm.guard.has_value() && !can_use_switch) {
            std::string guard_val = gen_expr(**arm.guard);
            std::string guard_type = last_expr_type_;
            if (guard_type != "i1") {
                std::string as_bool = fresh_reg();
                emit_line("  " + as_bool + " = icmp ne " + guard_type + " " + guard_val + ", 0");
                guard_val = as_bool;
            }
            std::string guard_ok = fresh_label("when_guard_ok");
            emit_line("  br i1 " + guard_val + ", label %" + guard_ok + ", label %" + next_label);
            emit_line(guard_ok + ":");
            current_block_ = guard_ok;
            block_terminated_ = false;
        }

        // Register arm-bound variables for drop (e.g., MutexGuard from Just(guard))
        // BUT: if the scrutinee is an enum, pattern bindings are GEP aliases into
        // the enum's payload — registering them for independent drop would cause
        // double-free (once from the arm cleanup, once from the enum's own drop
        // or the scrutinee going out of scope).
        // Without move semantics, arm bindings from `when` should NEVER be
        // independently dropped — the scrutinee owns the data.
        bool scrutinee_is_enum = false;
        if (scrutinee_semantic && scrutinee_semantic->is<types::NamedType>()) {
            const auto& named = scrutinee_semantic->as<types::NamedType>();
            auto enum_def = env_.lookup_enum(named.name);
            if (enum_def.has_value()) {
                scrutinee_is_enum = true;
            }
        }
        for (const auto& [name, info] : locals_) {
            if (saved_locals.find(name) == saved_locals.end()) {
                // This variable was bound in this arm
                std::string type_name;
                if (info.type.starts_with("%struct.")) {
                    type_name = info.type.substr(8); // Strip "%struct."
                }
                // Without move semantics, arm bindings from a NAMED enum
                // variable are aliases into the scrutinee's payload; dropping
                // them independently double-frees with the scrutinee's own drop.
                // A TEMPORARY enum scrutinee (a call/method-call result) has no
                // other owner, so its arm binding is the sole owner of the
                // payload and MUST be dropped at arm exit — symmetric with the
                // clone-read that produced it (phase44b 1.3c).
                if (!scrutinee_is_enum || scrutinee_is_temporary) {
                    if (!type_name.empty()) {
                        register_for_drop(name, info.reg, type_name, info.type);
                    } else if (info.type == "ptr" && info.semantic_type) {
                        if (info.semantic_type->is<types::PrimitiveType>() &&
                            info.semantic_type->as<types::PrimitiveType>().kind ==
                                types::PrimitiveKind::Str) {
                            register_heap_str_for_drop(name, info.reg);
                        }
                    }
                }
            }
        }

        // Execute arm body
        size_t temps_before_arm = temp_drops_.size();
        size_t str_temps_before_arm = pending_str_temps_.size();
        std::string arm_value = gen_expr(*arm.body);
        std::string arm_type = last_expr_type_;

        // Track if this arm terminates (return/break/continue)
        // and update result_type from the first non-terminating arm
        if (!block_terminated_) {
            all_arms_terminate = false;
            if (!result_type_set && arm_type != "void") {
                result_type = arm_type;
                result_type_set = true;
            }
        }

        // If the arm result is a droppable binding variable being moved out,
        // mark it as consumed so emit_scope_drops() won't drop it.
        // This handles patterns like `Ok(b) => b` where `b` should be moved
        // into the when-expression result, not dropped at arm scope exit.
        if (!block_terminated_ && arm_type != "void" && arm_type != "{}") {
            // Check if arm body is directly an IdentExpr
            if (arm.body->is<parser::IdentExpr>()) {
                const auto& ident = arm.body->as<parser::IdentExpr>();
                // Only consume if it's an arm-scoped binding (not an outer variable)
                if (saved_locals.find(ident.name) == saved_locals.end() &&
                    locals_.find(ident.name) != locals_.end()) {
                    mark_var_consumed(ident.name);
                }
            }
            // Check if arm body is a BlockExpr whose tail expression is an IdentExpr
            else if (arm.body->is<parser::BlockExpr>()) {
                const auto& block = arm.body->as<parser::BlockExpr>();
                if (!block.stmts.empty()) {
                    const auto& last_stmt = block.stmts.back();
                    if (last_stmt->is<parser::ExprStmt>()) {
                        const auto& expr_stmt = last_stmt->as<parser::ExprStmt>();
                        if (expr_stmt.expr->is<parser::IdentExpr>()) {
                            const auto& ident = expr_stmt.expr->as<parser::IdentExpr>();
                            if (saved_locals.find(ident.name) == saved_locals.end() &&
                                locals_.find(ident.name) != locals_.end()) {
                                mark_var_consumed(ident.name);
                            }
                        }
                    }
                }
            }
        }

        // Store arm value to result (with type conversion if needed)
        // Don't store void or Unit types - they don't produce storable values
        if (!block_terminated_ && arm_type != "void" && arm_type != "{}") {
            std::string store_value = arm_value;
            std::string store_type = arm_type;

            // Convert i1 to i32 for storage compatibility
            if (arm_type == "i1") {
                std::string converted = fresh_reg();
                emit_line("  " + converted + " = zext i1 " + arm_value + " to i32");
                store_value = converted;
                store_type = "i32";
            }

            emit_store(store_type, store_value, result_ptr);
            // Drop Str temps created within this arm
            if (temp_drops_.size() > temps_before_arm) {
                for (auto it = temp_drops_.begin() + static_cast<ptrdiff_t>(temps_before_arm);
                     it != temp_drops_.end(); ++it) {
                    if (it->is_heap_str) {
                        emit_drop_call(*it);
                    }
                }
                temp_drops_.erase(temp_drops_.begin() + static_cast<ptrdiff_t>(temps_before_arm),
                                  temp_drops_.end());
            }
            // Flush Str temps created within this arm — but skip store_value,
            // which was just stored to result_ptr and must not be freed here.
            if (pending_str_temps_.size() > str_temps_before_arm) {
                require_runtime_decl("tml_str_free");
                for (auto it =
                         pending_str_temps_.begin() + static_cast<ptrdiff_t>(str_temps_before_arm);
                     it != pending_str_temps_.end(); ++it) {
                    if (*it != store_value) {
                        emit_line("  call void @tml_str_free(ptr " + *it + ")");
                    }
                }
                pending_str_temps_.erase(pending_str_temps_.begin() +
                                             static_cast<ptrdiff_t>(str_temps_before_arm),
                                         pending_str_temps_.end());
            }
            // Drop arm-scoped variables before leaving the arm
            emit_scope_drops();
            emit_line("  br label %" + label_end);
        } else if (!block_terminated_) {
            // Void arm - just branch to end
            // Drop Str temps created within this arm
            if (temp_drops_.size() > temps_before_arm) {
                for (auto it = temp_drops_.begin() + static_cast<ptrdiff_t>(temps_before_arm);
                     it != temp_drops_.end(); ++it) {
                    if (it->is_heap_str) {
                        emit_drop_call(*it);
                    }
                }
                temp_drops_.erase(temp_drops_.begin() + static_cast<ptrdiff_t>(temps_before_arm),
                                  temp_drops_.end());
            }
            // Flush Str temps created within this arm
            if (pending_str_temps_.size() > str_temps_before_arm) {
                require_runtime_decl("tml_str_free");
                for (auto it =
                         pending_str_temps_.begin() + static_cast<ptrdiff_t>(str_temps_before_arm);
                     it != pending_str_temps_.end(); ++it) {
                    emit_line("  call void @tml_str_free(ptr " + *it + ")");
                }
                pending_str_temps_.erase(pending_str_temps_.begin() +
                                             static_cast<ptrdiff_t>(str_temps_before_arm),
                                         pending_str_temps_.end());
            }
            // Drop arm-scoped variables before leaving the arm
            emit_scope_drops();
            emit_line("  br label %" + label_end);
        } else {
            // Arm terminated (return/break) — discard branch-local temps
            if (temp_drops_.size() > temps_before_arm) {
                temp_drops_.erase(temp_drops_.begin() + static_cast<ptrdiff_t>(temps_before_arm),
                                  temp_drops_.end());
            }
            if (pending_str_temps_.size() > str_temps_before_arm) {
                pending_str_temps_.erase(pending_str_temps_.begin() +
                                             static_cast<ptrdiff_t>(str_temps_before_arm),
                                         pending_str_temps_.end());
            }
        }

        // Pop drop scope and restore locals (arm bindings are out of scope)
        pop_drop_scope();
        locals_ = saved_locals;

        // Next check label (if not last arm) — only needed for linear if/else path
        if (!can_use_switch && arm_idx + 1 < when.arms.size()) {
            emit_line(next_label + ":");
            block_terminated_ = false;
        }
    }

    // End label
    emit_line(label_end + ":");
    current_block_ = label_end;
    block_terminated_ = false;

    // If all arms terminate (return/break/continue), the when_end is unreachable
    if (all_arms_terminate) {
        emit_line("  unreachable");
        block_terminated_ = true;
        last_expr_type_ = "void";
        return "0";
    }

    // If result type is void or Unit, don't load anything
    if (result_type == "void" || result_type == "{}") {
        last_expr_type_ = result_type;
        return "0";
    }

    // Load result (and convert back if needed)
    std::string result = fresh_reg();
    if (result_type == "i1") {
        // i1 was stored as i32, load as i32 and convert back
        std::string loaded_i32 = fresh_reg();
        emit_line("  " + loaded_i32 + " = load i32, ptr " + result_ptr);
        emit_line("  " + result + " = trunc i32 " + loaded_i32 + " to i1");
    } else {
        emit_line("  " + result + " = load " + result_type + ", ptr " + result_ptr);
    }
    last_expr_type_ = result_type;
    return result;
}

} // namespace tml::codegen
