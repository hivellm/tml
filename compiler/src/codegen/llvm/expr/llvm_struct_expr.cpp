TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Struct Construction
//!
//! This file implements struct construction (value and pointer modes).
//! Field access is in struct_field.cpp.
//!
//! ## Struct Construction
//!
//! `Point { x: 10, y: 20 }` generates:
//! ```llvm
//! %ptr = alloca %struct.Point
//! %field0 = getelementptr inbounds %struct.Point, ptr %ptr, i32 0, i32 0
//! store i32 10, ptr %field0
//! %field1 = getelementptr inbounds %struct.Point, ptr %ptr, i32 0, i32 1
//! store i32 20, ptr %field1
//! ```
//!
//! ## Key Functions
//!
//! | Function             | Purpose                          |
//! |----------------------|----------------------------------|
//! | `gen_struct_expr`    | Construct struct value           |
//! | `gen_struct_expr_ptr`| Return pointer to struct         |

#include "codegen/llvm/llvm_ir_gen.hpp"

#include <cctype>
#include <iostream>
#include <unordered_set>

namespace tml::codegen {

// Static helper to parse mangled type strings back to semantic types
// e.g., "ptr_ChannelNode__I32" -> PtrType{inner=NamedType{name="ChannelNode", type_args=[I32]}}
static types::TypePtr parse_mangled_type_string(const std::string& s) {
    // Primitives
    if (s == "I64")
        return types::make_i64();
    if (s == "I32")
        return types::make_i32();
    if (s == "I8") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::I8};
        return t;
    }
    if (s == "I16") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::I16};
        return t;
    }
    if (s == "U8") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::U8};
        return t;
    }
    if (s == "U16") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::U16};
        return t;
    }
    if (s == "U32") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::U32};
        return t;
    }
    if (s == "U64") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::U64};
        return t;
    }
    if (s == "Usize") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::U64};
        return t;
    }
    if (s == "Isize") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::I64};
        return t;
    }
    if (s == "F32") {
        auto t = std::make_shared<types::Type>();
        t->kind = types::PrimitiveType{types::PrimitiveKind::F32};
        return t;
    }
    if (s == "F64")
        return types::make_f64();
    if (s == "Bool")
        return types::make_bool();
    if (s == "Str")
        return types::make_str();

    // Check for pointer prefix (e.g., ptr_ChannelNode__I32 -> Ptr[ChannelNode[I32]])
    if (s.size() > 4 && s.substr(0, 4) == "ptr_") {
        std::string inner_str = s.substr(4);
        auto inner = parse_mangled_type_string(inner_str);
        if (inner) {
            auto t = std::make_shared<types::Type>();
            t->kind = types::PtrType{.is_mut = false, .inner = inner};
            return t;
        }
    }
    if (s.size() > 7 && s.substr(0, 7) == "mutptr_") {
        std::string inner_str = s.substr(7);
        auto inner = parse_mangled_type_string(inner_str);
        if (inner) {
            auto t = std::make_shared<types::Type>();
            t->kind = types::PtrType{.is_mut = true, .inner = inner};
            return t;
        }
    }

    // Check for nested generic (e.g., Mutex__I32)
    auto delim = s.find("__");
    if (delim != std::string::npos) {
        std::string base = s.substr(0, delim);
        std::string arg_str = s.substr(delim + 2);
        auto inner = parse_mangled_type_string(arg_str);
        if (inner) {
            auto t = std::make_shared<types::Type>();
            t->kind = types::NamedType{base, "", {inner}};
            return t;
        }
    }

    // Simple struct type
    auto t = std::make_shared<types::Type>();
    t->kind = types::NamedType{s, "", {}};
    return t;
}

// Generate SIMD struct expression via insertelement chain, returning pointer to alloca
auto LLVMIRGen::gen_simd_struct_expr_ptr(const parser::StructExpr& s, const SimdTypeInfo& info)
    -> std::string {
    std::string base_name = s.path.segments.empty() ? "anon" : s.path.segments.back();
    std::string vec_type = simd_vec_type_str(info);
    std::string struct_type_name = "%struct." + base_name;

    // Get struct name for field lookup
    std::string struct_name_for_lookup = base_name;

    // Build the vector value via insertelement chain (fallback for non-vectorizable patterns)
    std::string current_vec = "undef";
    for (size_t i = 0; i < s.fields.size(); ++i) {
        const std::string& field_name = s.fields[i].first;
        int field_idx = get_field_index(struct_name_for_lookup, field_name);

        // Set expected literal type for proper coercion (i32 explicit: bare
        // literals now default to I64 — see the general struct path below).
        if (info.element_llvm_type == "i8") {
            expected_literal_type_ = "i8";
            expected_literal_is_unsigned_ = false;
        } else if (info.element_llvm_type == "i16") {
            expected_literal_type_ = "i16";
            expected_literal_is_unsigned_ = false;
        } else if (info.element_llvm_type == "i32") {
            expected_literal_type_ = "i32";
            expected_literal_is_unsigned_ = false;
        } else if (info.element_llvm_type == "i64") {
            expected_literal_type_ = "i64";
            expected_literal_is_unsigned_ = false;
        }

        std::string field_val = gen_expr(*s.fields[i].second);
        std::string actual_type = last_expr_type_;

        expected_literal_type_.clear();
        expected_literal_is_unsigned_ = false;

        // Handle type coercions (double -> float, i32 -> i64, etc.)
        if (actual_type != info.element_llvm_type) {
            if (actual_type == "double" && info.element_llvm_type == "float") {
                std::string casted = fresh_reg();
                emit_line("  " + casted + " = fptrunc double " + field_val + " to float");
                field_val = casted;
            } else if (actual_type == "float" && info.element_llvm_type == "double") {
                std::string casted = fresh_reg();
                emit_line("  " + casted + " = fpext float " + field_val + " to double");
                field_val = casted;
            } else if (actual_type == "i32" && info.element_llvm_type == "i64") {
                std::string casted = fresh_reg();
                emit_line("  " + casted + " = sext i32 " + field_val + " to i64");
                field_val = casted;
            } else if (actual_type == "i64" && info.element_llvm_type == "i32") {
                std::string casted = fresh_reg();
                emit_line("  " + casted + " = trunc i64 " + field_val + " to i32");
                field_val = casted;
            }
        }

        std::string next_vec = fresh_reg();
        emit_line("  " + next_vec + " = insertelement " + vec_type + " " + current_vec + ", " +
                  info.element_llvm_type + " " + field_val + ", i32 " + std::to_string(field_idx));
        current_vec = next_vec;
    }

    // Store to alloca for consistency with rest of codegen
    std::string ptr = fresh_reg();
    emit_line("  " + ptr + " = alloca " + vec_type);
    emit_line("  store " + vec_type + " " + current_vec + ", ptr " + ptr);

    last_expr_type_ = struct_type_name;
    return ptr;
}

// Generate struct expression, returning pointer to allocated struct
auto LLVMIRGen::gen_struct_expr_ptr(const parser::StructExpr& s) -> std::string {
    std::string base_name = s.path.segments.empty() ? "anon" : s.path.segments.back();
    std::string struct_type;

    // Check if this is a SIMD type — use insertelement construction
    auto simd_it = simd_types_.find(base_name);
    if (simd_it != simd_types_.end()) {
        return gen_simd_struct_expr_ptr(s, simd_it->second);
    }

    // Check if this is a union type - unions have special initialization
    // Union literals only have one field set, and we bitcast to store it
    if (union_types_.find(base_name) != union_types_.end()) {
        std::string union_type = "%union." + base_name;

        // Allocate the union
        std::string ptr = fresh_reg();
        emit_line("  " + ptr + " = alloca " + union_type);

        // Unions only have one field provided - bitcast and store it
        if (!s.fields.empty()) {
            const std::string& field_name = s.fields[0].first;

            // Get the field type from struct_fields_ registry
            std::string field_type_llvm;
            auto fields_it = struct_fields_.find(base_name);
            if (fields_it != struct_fields_.end()) {
                for (const auto& finfo : fields_it->second) {
                    if (finfo.name == field_name) {
                        field_type_llvm = finfo.llvm_type;
                        break;
                    }
                }
            }

            // Generate the field value
            std::string field_val = gen_expr(*s.fields[0].second);
            if (field_type_llvm.empty()) {
                field_type_llvm = last_expr_type_;
            }

            // Store directly to the union pointer (all fields start at offset 0)
            emit_line("  store " + field_type_llvm + " " + field_val + ", ptr " + ptr);
        }

        last_expr_type_ = union_type;
        return ptr;
    }

    // Handle Self type - resolve to current_impl_type_ if set
    // This handles cases like `Self { ptr: addr }` inside impl blocks
    if (base_name == "Self" && !current_impl_type_.empty()) {
        struct_type = "%struct." + current_impl_type_;
        // Allocate and initialize struct
        std::string ptr = fresh_reg();
        emit_line("  " + ptr + " = alloca " + struct_type);

        // Get struct name for field lookup
        std::string struct_name_for_lookup = current_impl_type_;

        for (size_t i = 0; i < s.fields.size(); ++i) {
            const std::string& field_name = s.fields[i].first;
            int field_idx = get_field_index(struct_name_for_lookup, field_name);

            // Get field type BEFORE generating value - needed for generic enum variant inference
            std::string field_type = get_field_type(struct_name_for_lookup, field_name);

            // Set expected_enum_type_ if field is an enum type
            std::string saved_expected_enum_type = expected_enum_type_;
            if (!field_type.empty() && field_type.starts_with("%struct.")) {
                expected_enum_type_ = field_type;
            } else if (field_type == "ptr" && !nullable_maybe_types_.empty()) {
                // Nullable Maybe field: set expected to "ptr" so Nothing/Just use null repr
                expected_enum_type_ = "ptr";
            }

            // Set expected_literal_type_ for integer fields so a bare-literal
            // field value takes the field's width. The i32 case is explicit
            // (L-001): a bare literal now defaults to I64, so an i32 field like
            // `Duration.nanos: I32` initialised with `0` would otherwise emit an
            // i64 value and disagree with the i32 struct field.
            if (field_type == "i8") {
                expected_literal_type_ = "i8";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i16") {
                expected_literal_type_ = "i16";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i32") {
                expected_literal_type_ = "i32";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i64") {
                expected_literal_type_ = "i64";
                expected_literal_is_unsigned_ = false;
            }

            // Suppress auto-deref for mut ref fields: when a field expects ptr
            // (e.g., MutSlice.data: mut ref T), gen_ident should return the pointer,
            // not the dereferenced value.
            bool saved_suppress = suppress_mut_ref_auto_deref_;
            if (field_type == "ptr") {
                suppress_mut_ref_auto_deref_ = true;
            }
            std::string field_val = gen_expr(*s.fields[i].second);
            suppress_mut_ref_auto_deref_ = saved_suppress;

            // Mark variable as consumed if field value is an identifier (move semantics)
            if (s.fields[i].second->is<parser::IdentExpr>()) {
                const auto& ident = s.fields[i].second->as<parser::IdentExpr>();
                mark_var_consumed(ident.name);
            }

            // Restore expected types
            expected_enum_type_ = saved_expected_enum_type;
            expected_literal_type_.clear();
            expected_literal_is_unsigned_ = false;

            if (field_type.empty()) {
                field_type = last_expr_type_;
            }

            // If the expression is a pointer (like 'this') but the field expects a struct value,
            // we need to load the struct value from the pointer
            if (last_expr_type_ == "ptr" && field_type.starts_with("%struct.")) {
                std::string loaded = fresh_reg();
                emit_line("  " + loaded + " = load " + field_type + ", ptr " + field_val);
                field_val = loaded;
            }
            // Promote ptr (thin func pointer) to { ptr, ptr } (fat pointer with null env)
            else if (last_expr_type_ == "ptr" && field_type == "{ ptr, ptr }") {
                std::string fat = fresh_reg();
                emit_line("  " + fat + " = insertvalue { ptr, ptr } { ptr null, ptr null }, ptr " +
                          field_val + ", 0");
                field_val = fat;
            }
            // Bool (i1) values must be zero-extended to i8 for struct fields
            else if (last_expr_type_ == "i1" && field_type == "i8") {
                std::string extended = fresh_reg();
                emit_line("  " + extended + " = zext i1 " + field_val + " to i8");
                field_val = extended;
            }

            std::string field_ptr = fresh_reg();
            emit_line("  " + field_ptr + " = getelementptr inbounds " + struct_type + ", ptr " +
                      ptr + ", i32 0, i32 " + std::to_string(field_idx));
            emit_line("  store " + field_type + " " + field_val + ", ptr " + field_ptr);
        }

        last_expr_type_ = struct_type;
        return ptr;
    }

    // Check if the return type context tells us what type to use
    // This handles cases like `return RawPtr { addr: x }` where return type is RawPtr[U8]
    std::string ret_type_prefix = "%struct." + base_name + "__";
    if (!current_ret_type_.empty() && current_ret_type_.starts_with(ret_type_prefix)) {
        struct_type = current_ret_type_;
        // Allocate and initialize struct
        std::string ptr = fresh_reg();
        emit_line("  " + ptr + " = alloca " + struct_type);

        // Get struct name for field lookup (remove %struct. prefix)
        std::string struct_name_for_lookup = current_ret_type_.substr(8);

        for (size_t i = 0; i < s.fields.size(); ++i) {
            const std::string& field_name = s.fields[i].first;
            int field_idx = get_field_index(struct_name_for_lookup, field_name);

            // Get field type BEFORE generating value - needed for generic enum variant inference
            std::string field_type = get_field_type(struct_name_for_lookup, field_name);

            // Set expected_enum_type_ if field is an enum type
            std::string saved_expected_enum_type = expected_enum_type_;
            if (!field_type.empty() && field_type.starts_with("%struct.")) {
                expected_enum_type_ = field_type;
            } else if (field_type == "ptr" && !nullable_maybe_types_.empty()) {
                // Nullable Maybe field: set expected to "ptr" so Nothing/Just use null repr
                expected_enum_type_ = "ptr";
            }

            // Set expected_literal_type_ for integer fields to allow coercion of literals
            // This handles cases like `head: -1` where -1 should match the field.
            // The i32 case is explicit (L-001): bare literals now default to I64.
            if (field_type == "i8") {
                expected_literal_type_ = "i8";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i16") {
                expected_literal_type_ = "i16";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i32") {
                expected_literal_type_ = "i32";
                expected_literal_is_unsigned_ = false;
            } else if (field_type == "i64") {
                expected_literal_type_ = "i64";
                expected_literal_is_unsigned_ = false;
            }

            // Suppress auto-deref for mut ref fields: when a field expects ptr
            // (e.g., MutSlice.data: mut ref T), gen_ident should return the pointer,
            // not the dereferenced value.
            bool saved_suppress = suppress_mut_ref_auto_deref_;
            if (field_type == "ptr") {
                suppress_mut_ref_auto_deref_ = true;
            }
            std::string field_val = gen_expr(*s.fields[i].second);
            suppress_mut_ref_auto_deref_ = saved_suppress;

            // Mark variable as consumed if field value is an identifier (move semantics)
            if (s.fields[i].second->is<parser::IdentExpr>()) {
                const auto& ident = s.fields[i].second->as<parser::IdentExpr>();
                mark_var_consumed(ident.name);
            }

            // Restore expected types
            expected_enum_type_ = saved_expected_enum_type;
            expected_literal_type_.clear();
            expected_literal_is_unsigned_ = false;

            if (field_type.empty()) {
                field_type = last_expr_type_;
            }

            // If the expression is a pointer (like 'this') but the field expects a struct value,
            // we need to load the struct value from the pointer
            if (last_expr_type_ == "ptr" && field_type.starts_with("%struct.")) {
                std::string loaded = fresh_reg();
                emit_line("  " + loaded + " = load " + field_type + ", ptr " + field_val);
                field_val = loaded;
            }
            // Promote ptr (thin func pointer) to { ptr, ptr } (fat pointer with null env)
            else if (last_expr_type_ == "ptr" && field_type == "{ ptr, ptr }") {
                std::string fat = fresh_reg();
                emit_line("  " + fat + " = insertvalue { ptr, ptr } { ptr null, ptr null }, ptr " +
                          field_val + ", 0");
                field_val = fat;
            }
            // Bool (i1) values must be zero-extended to i8 for struct fields
            else if (last_expr_type_ == "i1" && field_type == "i8") {
                std::string extended = fresh_reg();
                emit_line("  " + extended + " = zext i1 " + field_val + " to i8");
                field_val = extended;
            }

            std::string field_ptr = fresh_reg();
            emit_line("  " + field_ptr + " = getelementptr inbounds " + struct_type + ", ptr " +
                      ptr + ", i32 0, i32 " + std::to_string(field_idx));
            emit_line("  store " + field_type + " " + field_val + ", ptr " + field_ptr);
        }

        last_expr_type_ = struct_type;
        return ptr;
    }

    // Check if this is a generic struct
    // IMPORTANT: We must verify that the struct being created matches the generic struct
    // declaration. Multiple modules can have structs with the same base name (e.g.,
    // std::sync::Once and core::iter::sources::Once[T]). If field names don't match,
    // this is a different struct and should not be treated as generic.
    auto generic_it = pending_generic_structs_.find(base_name);
    bool is_matching_generic = false;
    if (generic_it != pending_generic_structs_.end() && !s.fields.empty()) {
        // Verify field names match the generic struct declaration
        const parser::StructDecl* decl = generic_it->second;
        if (s.fields.size() <= decl->fields.size()) {
            is_matching_generic = true;
            for (size_t i = 0; i < s.fields.size(); ++i) {
                bool found = false;
                for (const auto& decl_field : decl->fields) {
                    if (decl_field.name == s.fields[i].first) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    is_matching_generic = false;
                    break;
                }
            }
        }
    }
    if (is_matching_generic) {
        // This is a generic struct - first check if we can use existing type context

        // If we're in an impl method for this same type, use its type args
        // e.g., inside Ready[I64]::exhausted(), `return Ready { ... }` should be Ready[I64]
        if (!current_impl_type_.empty() && current_impl_type_.starts_with(base_name + "__")) {
            struct_type = "%struct." + current_impl_type_;
            // Ensure struct fields are registered (may need to trigger instantiation)
            if (struct_fields_.find(current_impl_type_) == struct_fields_.end()) {
                // Parse type args from current_impl_type_ and instantiate
                // e.g., "Ready__I64" -> base="Ready", type_args=[I64]
                std::string type_args_str = current_impl_type_.substr(base_name.size() + 2);
                std::vector<types::TypePtr> type_args;
                // Simple single-arg case: type_args_str is just "I64", "I32", etc.
                if (type_args_str == "I32")
                    type_args.push_back(types::make_i32());
                else if (type_args_str == "I64")
                    type_args.push_back(types::make_i64());
                else if (type_args_str == "Bool")
                    type_args.push_back(types::make_bool());
                else if (type_args_str == "Str")
                    type_args.push_back(types::make_str());
                else if (type_args_str == "F32")
                    type_args.push_back(types::make_primitive(types::PrimitiveKind::F32));
                else if (type_args_str == "F64")
                    type_args.push_back(types::make_f64());
                else if (type_args_str == "Unit")
                    type_args.push_back(types::make_unit());
                else {
                    // Try as named type, using parse_mangled_type_string for proper handling
                    type_args.push_back(parse_mangled_type_string(type_args_str));
                }
                require_struct_instantiation(base_name, type_args);
            }
        }
        // Or check if return type provides the context
        else if (!current_ret_type_.empty() &&
                 current_ret_type_.starts_with("%struct." + base_name + "__")) {
            struct_type = current_ret_type_;
        }
        // Otherwise infer type arguments from field values
        else {
            const parser::StructDecl* decl = generic_it->second;

            // Build substitution map by matching field types
            std::vector<types::TypePtr> type_args;
            std::unordered_map<std::string, types::TypePtr> inferred_generics;

            for (const auto& generic_param : decl->generics) {
                inferred_generics[generic_param.name] = nullptr;
            }

            // Use explicit generic arguments if provided (e.g., MyStruct[I32, 3])
            if (s.generics.has_value() && !s.generics->args.empty()) {
                size_t arg_idx = 0;
                for (const auto& arg : s.generics->args) {
                    if (arg_idx >= decl->generics.size())
                        break;
                    if (arg.is_type()) {
                        types::TypePtr semantic_type =
                            resolve_parser_type_with_subs(*arg.as_type(), {});
                        inferred_generics[decl->generics[arg_idx].name] = semantic_type;
                    } else if (arg.is_const && arg.is_expr()) {
                        // Const generic argument (e.g., 3 in MyStruct[I32, 3])
                        int64_t const_val = 0;
                        const auto& expr = arg.as_expr();
                        if (expr && expr->is<parser::LiteralExpr>()) {
                            const auto& lit = expr->as<parser::LiteralExpr>();
                            if (lit.token.kind == lexer::TokenKind::IntLiteral) {
                                const_val = lit.token.int_value().value;
                            }
                        }
                        auto const_type = std::make_shared<types::Type>();
                        const_type->kind = types::ConstGenericType{std::to_string(const_val),
                                                                   types::make_i64(), const_val};
                        inferred_generics[decl->generics[arg_idx].name] = const_type;
                    }
                    arg_idx++;
                }
            }

            // First check if we have type substitutions from enclosing generic context
            for (const auto& generic_param : decl->generics) {
                if (inferred_generics[generic_param.name])
                    continue; // Already resolved
                auto sub_it = current_type_subs_.find(generic_param.name);
                if (sub_it != current_type_subs_.end() && sub_it->second) {
                    inferred_generics[generic_param.name] = sub_it->second;
                }
            }

            // Match fields to infer generic types (for parameters not already substituted)
            for (size_t fi = 0; fi < s.fields.size() && fi < decl->fields.size(); ++fi) {
                const auto& field_decl = decl->fields[fi];
                // Check if field type is a generic parameter
                if (field_decl.type && field_decl.type->is<parser::NamedType>()) {
                    const auto& ftype = field_decl.type->as<parser::NamedType>();
                    std::string type_name =
                        ftype.path.segments.empty() ? "" : ftype.path.segments.back();
                    auto gen_it = inferred_generics.find(type_name);
                    if (gen_it != inferred_generics.end() && !gen_it->second) {
                        // This field's type is a generic parameter - infer from value
                        gen_it->second = infer_expr_type(*s.fields[fi].second);
                    }
                }
                // Handle array field [T; N] — infer T from element type and N from array size
                else if (field_decl.type && field_decl.type->is<parser::ArrayType>()) {
                    const auto& arr_type = field_decl.type->as<parser::ArrayType>();
                    // Infer element type T
                    if (arr_type.element && arr_type.element->is<parser::NamedType>()) {
                        const auto& elem_named = arr_type.element->as<parser::NamedType>();
                        std::string elem_name =
                            elem_named.path.segments.empty() ? "" : elem_named.path.segments.back();
                        auto gen_it = inferred_generics.find(elem_name);
                        if (gen_it != inferred_generics.end() && !gen_it->second) {
                            // Infer element type from array literal elements
                            const auto& field_value = *s.fields[fi].second;
                            if (field_value.is<parser::ArrayExpr>()) {
                                const auto& arr_expr = field_value.as<parser::ArrayExpr>();
                                if (std::holds_alternative<std::vector<parser::ExprPtr>>(
                                        arr_expr.kind) &&
                                    !std::get<std::vector<parser::ExprPtr>>(arr_expr.kind)
                                         .empty()) {
                                    gen_it->second = infer_expr_type(
                                        *std::get<std::vector<parser::ExprPtr>>(arr_expr.kind)[0]);
                                }
                            }
                        }
                    }
                    // Infer const generic N from array literal size
                    if (arr_type.size && arr_type.size->is<parser::IdentExpr>()) {
                        const auto& size_ident = arr_type.size->as<parser::IdentExpr>();
                        auto gen_it = inferred_generics.find(size_ident.name);
                        if (gen_it != inferred_generics.end() && !gen_it->second) {
                            const auto& field_value = *s.fields[fi].second;
                            if (field_value.is<parser::ArrayExpr>()) {
                                const auto& arr_expr = field_value.as<parser::ArrayExpr>();
                                int64_t arr_size =
                                    std::holds_alternative<std::vector<parser::ExprPtr>>(
                                        arr_expr.kind)
                                        ? static_cast<int64_t>(
                                              std::get<std::vector<parser::ExprPtr>>(arr_expr.kind)
                                                  .size())
                                        : 0;
                                auto const_type = std::make_shared<types::Type>();
                                const_type->kind = types::ConstGenericType{
                                    std::to_string(arr_size), types::make_i64(), arr_size};
                                gen_it->second = const_type;
                            }
                        }
                    }
                }
            }

            // Build type_args in order
            for (const auto& generic_param : decl->generics) {
                auto inferred = inferred_generics[generic_param.name];
                type_args.push_back(inferred ? inferred : types::make_i32());
            }

            // Get mangled name and ensure instantiation
            std::string mangled = require_struct_instantiation(base_name, type_args);
            struct_type = "%struct." + mangled;
        }
    } else {
        // Check if it's a class type (via env or codegen registry)
        auto class_def = env_.lookup_class(base_name);
        if (class_def.has_value() || class_types_.find(base_name) != class_types_.end()) {
            struct_type = "%class." + base_name;
        } else {
            // Non-generic struct - ensure type is defined (handles imported structs)
            // Use llvm_type_from_semantic to trigger type emission if needed
            auto sem_type = std::make_shared<types::Type>(types::NamedType{base_name, "", {}});
            struct_type = llvm_type_from_semantic(sem_type, true);
        }
    }

    // Allocate struct - stack for structs and eligible classes, heap otherwise
    std::string ptr = fresh_reg();
    bool is_class = struct_type.starts_with("%class.");

    // Check if this class is a value class candidate (sealed, no virtual methods)
    // Value classes are returned by value and can be stack allocated safely.
    // Non-value classes must be heap allocated since they're returned by pointer.
    bool is_value_class = false;
    if (is_class) {
        is_value_class = env_.is_value_class_candidate(base_name);
    }

    if (is_class && !is_value_class) {
        // Heap allocate for non-value classes
        // Non-value classes are returned by pointer, so stack allocation would create
        // dangling pointers when returned from factory methods.
        // Calculate actual size of the class struct using LLVM GEP trick:
        // Get the address offset from element 0 to element 1, which equals the struct size
        std::string size_ptr = fresh_reg();
        std::string size_reg = fresh_reg();
        emit_line("  " + size_ptr + " = getelementptr inbounds " + struct_type +
                  ", ptr null, i32 1");
        emit_line("  " + size_reg + " = ptrtoint ptr " + size_ptr + " to i64");
        emit_line("  " + ptr + " = call ptr @malloc(i64 " + size_reg + ")");

        // Initialize vtable pointer (field 0) for class instances
        std::string vtable_ptr = fresh_reg();
        emit_line("  " + vtable_ptr + " = getelementptr inbounds " + struct_type + ", ptr " + ptr +
                  ", i32 0, i32 0");
        emit_line("  store ptr @vtable." + base_name + ", ptr " + vtable_ptr);
    } else {
        // Stack allocate for structs and value classes (no vtable needed)
        emit_line("  " + ptr + " = alloca " + struct_type);
    }

    // Initialize fields - look up field index by name, not expression order
    // Get the struct name for field index lookup
    std::string struct_name_for_lookup = struct_type;
    if (struct_name_for_lookup.starts_with("%struct.")) {
        struct_name_for_lookup = struct_name_for_lookup.substr(8);
    } else if (struct_name_for_lookup.starts_with("%class.")) {
        struct_name_for_lookup = struct_name_for_lookup.substr(7);
    }

    // Handle struct update syntax (..base)
    // If base is present, copy unspecified fields from base to the new struct.
    // We copy field-by-field (not bulk store) to handle type mismatches correctly.
    if (s.base.has_value()) {
        std::string base_val = gen_expr(**s.base);
        std::string base_type = last_expr_type_;

        if (struct_type != "{}") {
            // Build set of explicitly specified field names
            std::unordered_set<std::string> specified_fields;
            for (const auto& [fname, fexpr] : s.fields) {
                specified_fields.insert(fname);
            }

            // For each field NOT in the explicit list, copy from base
            auto fields_it = struct_fields_.find(struct_name_for_lookup);
            if (fields_it != struct_fields_.end()) {
                // If base is a pointer (alloca), store it first so we can GEP into it
                std::string base_ptr = fresh_reg();
                emit_line("  " + base_ptr + " = alloca " + struct_type);
                emit_line("  store " + struct_type + " " + base_val + ", ptr " + base_ptr);

                for (const auto& field_info : fields_it->second) {
                    if (specified_fields.count(field_info.name) == 0) {
                        // Copy this field from base to new struct
                        std::string src_gep = fresh_reg();
                        emit_line("  " + src_gep + " = getelementptr inbounds " + struct_type +
                                  ", ptr " + base_ptr + ", i32 0, i32 " +
                                  std::to_string(field_info.index));
                        std::string val = fresh_reg();
                        emit_line("  " + val + " = load " + field_info.llvm_type + ", ptr " +
                                  src_gep);
                        std::string dst_gep = fresh_reg();
                        emit_line("  " + dst_gep + " = getelementptr inbounds " + struct_type +
                                  ", ptr " + ptr + ", i32 0, i32 " +
                                  std::to_string(field_info.index));
                        emit_line("  store " + field_info.llvm_type + " " + val + ", ptr " +
                                  dst_gep);
                    }
                }
            } else {
                // Fallback: bulk store if no field info available
                emit_line("  store " + struct_type + " " + base_val + ", ptr " + ptr);
            }
        }
    }

    for (size_t i = 0; i < s.fields.size(); ++i) {
        const std::string& field_name = s.fields[i].first;
        std::string field_val;
        std::string field_type = "i32";

        // Look up field index by name
        int field_idx = get_field_index(struct_name_for_lookup, field_name);

        // Check if field value is a nested struct
        if (s.fields[i].second->is<parser::StructExpr>()) {
            // Nested struct - allocate and copy
            const auto& nested = s.fields[i].second->as<parser::StructExpr>();
            std::string nested_ptr = gen_struct_expr_ptr(nested);

            // Need to determine nested struct type (may also be generic)
            std::string nested_base = nested.path.segments.back();
            auto nested_generic_it = pending_generic_structs_.find(nested_base);
            if (nested_generic_it != pending_generic_structs_.end()) {
                // Generic nested struct - infer its type
                const parser::StructDecl* nested_decl = nested_generic_it->second;
                std::vector<types::TypePtr> nested_type_args;
                std::unordered_map<std::string, types::TypePtr> nested_inferred;

                for (const auto& gp : nested_decl->generics) {
                    nested_inferred[gp.name] = nullptr;
                }
                for (size_t ni = 0; ni < nested.fields.size() && ni < nested_decl->fields.size();
                     ++ni) {
                    const auto& nf = nested_decl->fields[ni];
                    if (nf.type && nf.type->is<parser::NamedType>()) {
                        const auto& nft = nf.type->as<parser::NamedType>();
                        std::string nft_name =
                            nft.path.segments.empty() ? "" : nft.path.segments.back();
                        auto ngen_it = nested_inferred.find(nft_name);
                        if (ngen_it != nested_inferred.end() && !ngen_it->second) {
                            ngen_it->second = infer_expr_type(*nested.fields[ni].second);
                        }
                    }
                }
                for (const auto& gp : nested_decl->generics) {
                    auto inf = nested_inferred[gp.name];
                    nested_type_args.push_back(inf ? inf : types::make_i32());
                }
                std::string nested_mangled =
                    require_struct_instantiation(nested_base, nested_type_args);
                field_type = "%struct." + nested_mangled;
            } else {
                field_type = "%struct." + nested_base;
            }

            std::string nested_val = fresh_reg();
            emit_line("  " + nested_val + " = load " + field_type + ", ptr " + nested_ptr);
            field_val = nested_val;
        } else {
            // Get the actual field type from the struct definition
            std::string target_field_type = get_field_type(struct_name_for_lookup, field_name);

            // Set expected_enum_type_ if field is a struct type
            std::string saved_expected_enum_type = expected_enum_type_;
            if (!target_field_type.empty() && target_field_type.starts_with("%struct.")) {
                expected_enum_type_ = target_field_type;
            } else if (target_field_type == "ptr" && !nullable_maybe_types_.empty()) {
                // Nullable Maybe field: set expected to "ptr" so Nothing/Just use null repr
                expected_enum_type_ = "ptr";
            }

            // Set expected type for integer literals based on field type
            // This allows "Point { x: 10, y: 20 }" without "10 as U8"
            // Note: float/double not included - LLVM literals are always double and need fptrunc
            if (target_field_type == "i8") {
                expected_literal_type_ = "i8";
                expected_literal_is_unsigned_ = false;
            } else if (target_field_type == "i16") {
                expected_literal_type_ = "i16";
                expected_literal_is_unsigned_ = false;
            } else if (target_field_type == "i32") {
                expected_literal_type_ = "i32";
                expected_literal_is_unsigned_ = false;
            } else if (target_field_type == "i64") {
                expected_literal_type_ = "i64";
                expected_literal_is_unsigned_ = false;
            }
            // Handle array types like "[4 x i8]" - extract element type for coercion
            else if (target_field_type.starts_with("[") &&
                     target_field_type.find(" x ") != std::string::npos) {
                // Parse "[N x elem_type]" to extract elem_type
                size_t x_pos = target_field_type.find(" x ");
                if (x_pos != std::string::npos) {
                    std::string elem_type = target_field_type.substr(x_pos + 3);
                    // Remove trailing "]"
                    if (!elem_type.empty() && elem_type.back() == ']') {
                        elem_type.pop_back();
                    }
                    // Set expected literal type for array elements
                    if (elem_type == "i8" || elem_type == "i16" || elem_type == "i32" ||
                        elem_type == "i64") {
                        expected_literal_type_ = elem_type;
                        expected_literal_is_unsigned_ = false;
                    }
                }
            }

            field_val = gen_expr(*s.fields[i].second);

            // Mark variable as consumed if field value is an identifier (move semantics)
            if (s.fields[i].second->is<parser::IdentExpr>()) {
                const auto& ident = s.fields[i].second->as<parser::IdentExpr>();
                mark_var_consumed(ident.name);
            }

            std::string actual_llvm_type =
                last_expr_type_; // Capture actual LLVM type from gen_expr
            expected_enum_type_ = saved_expected_enum_type; // Restore after expression
            expected_literal_type_.clear();
            expected_literal_is_unsigned_ = false;

            // If the expression is a pointer (like 'this') but the field expects a struct value,
            // we need to load the struct value from the pointer
            if (actual_llvm_type == "ptr" && target_field_type.starts_with("%struct.")) {
                std::string loaded = fresh_reg();
                emit_line("  " + loaded + " = load " + target_field_type + ", ptr " + field_val);
                field_val = loaded;
                field_type = target_field_type;
            }
            // If target field type is different from actual expression type, cast as needed
            // Use actual_llvm_type (from gen_expr) not inferred type, since expected_literal_type_
            // may have been used to generate the literal with the correct type already
            else if (target_field_type != actual_llvm_type && target_field_type != "i32") {
                // Cast integer types to the correct field type
                if ((actual_llvm_type == "i32" || actual_llvm_type == "i64") &&
                    (target_field_type == "i64" || target_field_type == "i32")) {
                    if (actual_llvm_type == "i32" && target_field_type == "i64") {
                        // Sign extend i32 to i64
                        std::string casted = fresh_reg();
                        emit_line("  " + casted + " = sext i32 " + field_val + " to i64");
                        field_val = casted;
                    } else if (actual_llvm_type == "i64" && target_field_type == "i32") {
                        // Truncate i64 to i32
                        std::string casted = fresh_reg();
                        emit_line("  " + casted + " = trunc i64 " + field_val + " to i32");
                        field_val = casted;
                    }
                }
                // Handle ptr -> { ptr, ptr } promotion (thin func pointer -> fat pointer with null
                // env)
                else if (actual_llvm_type == "ptr" && target_field_type == "{ ptr, ptr }") {
                    std::string fat = fresh_reg();
                    emit_line("  " + fat +
                              " = insertvalue { ptr, ptr } { ptr null, ptr null }, ptr " +
                              field_val + ", 0");
                    field_val = fat;
                }
                // Bool (i1) values must be zero-extended to i8 for struct fields
                else if (actual_llvm_type == "i1" && target_field_type == "i8") {
                    std::string extended = fresh_reg();
                    emit_line("  " + extended + " = zext i1 " + field_val + " to i8");
                    field_val = extended;
                }
                // Handle float/double conversions
                // LLVM float literals are always double, so truncate to float if needed
                else if (actual_llvm_type == "double" && target_field_type == "float") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = fptrunc double " + field_val + " to float");
                    field_val = casted;
                } else if (actual_llvm_type == "float" && target_field_type == "double") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = fpext float " + field_val + " to double");
                    field_val = casted;
                }
                field_type = target_field_type;
            } else {
                field_type = actual_llvm_type;
            }
        }

        std::string field_ptr;

        // Check if this is an inherited field that needs chained GEP
        bool is_inherited = false;
        if (is_class) {
            auto field_info = get_class_field_info(struct_name_for_lookup, field_name);
            if (field_info && field_info->is_inherited && !field_info->inheritance_path.empty()) {
                is_inherited = true;

                // Generate chained GEPs through inheritance path
                std::string current_ptr = ptr;
                std::string current_type = struct_type;

                for (size_t step_idx = 0; step_idx < field_info->inheritance_path.size();
                     ++step_idx) {
                    const auto& step = field_info->inheritance_path[step_idx];
                    std::string next_ptr = fresh_reg();
                    emit_line("  " + next_ptr + " = getelementptr inbounds " + current_type +
                              ", ptr " + current_ptr + ", i32 0, i32 " +
                              std::to_string(step.index));
                    current_ptr = next_ptr;
                    current_type = "%class." + step.class_name;
                }
                field_ptr = current_ptr;
            }
        }

        if (!is_inherited) {
            // Direct field access
            field_ptr = fresh_reg();
            emit_line("  " + field_ptr + " = getelementptr inbounds " + struct_type + ", ptr " +
                      ptr + ", i32 0, i32 " + std::to_string(field_idx));
        }

        emit_line("  store " + field_type + " " + field_val + ", ptr " + field_ptr);
    }

    // Generate default values for fields not explicitly provided in the literal
    // Build set of provided field names
    std::unordered_set<std::string> provided_fields;
    for (const auto& [fname, fexpr] : s.fields) {
        provided_fields.insert(fname);
    }

    // Look up struct declaration for default values
    const parser::StructDecl* decl = nullptr;
    auto decl_it = struct_decls_.find(base_name);
    if (decl_it != struct_decls_.end()) {
        decl = decl_it->second;
    } else {
        // Check pending_generic_structs_ for generic structs
        auto pending_decl_it = pending_generic_structs_.find(base_name);
        if (pending_decl_it != pending_generic_structs_.end()) {
            decl = pending_decl_it->second;
        }
    }

    // If we found the declaration, generate default values for missing fields
    if (decl) {
        for (const auto& field : decl->fields) {
            // Skip fields that were explicitly provided
            if (provided_fields.find(field.name) != provided_fields.end()) {
                continue;
            }
            // Generate default value if present
            if (field.default_value.has_value()) {
                int field_idx = get_field_index(struct_name_for_lookup, field.name);
                std::string target_field_type = get_field_type(struct_name_for_lookup, field.name);

                // Set expected types for literals
                std::string saved_expected_literal = expected_literal_type_;
                bool saved_unsigned = expected_literal_is_unsigned_;
                if (target_field_type == "i8" || target_field_type == "i16" ||
                    target_field_type == "i64") {
                    expected_literal_type_ = target_field_type;
                    expected_literal_is_unsigned_ = false;
                }

                std::string default_val = gen_expr(**field.default_value);
                std::string actual_type = last_expr_type_;

                // Restore expected types
                expected_literal_type_ = saved_expected_literal;
                expected_literal_is_unsigned_ = saved_unsigned;

                // Handle type coercions if needed
                if (!target_field_type.empty() && target_field_type != actual_type) {
                    if ((actual_type == "i32" || actual_type == "i64") &&
                        (target_field_type == "i64" || target_field_type == "i32")) {
                        if (actual_type == "i32" && target_field_type == "i64") {
                            std::string casted = fresh_reg();
                            emit_line("  " + casted + " = sext i32 " + default_val + " to i64");
                            default_val = casted;
                        } else if (actual_type == "i64" && target_field_type == "i32") {
                            std::string casted = fresh_reg();
                            emit_line("  " + casted + " = trunc i64 " + default_val + " to i32");
                            default_val = casted;
                        }
                        actual_type = target_field_type;
                    }
                }

                std::string field_ptr = fresh_reg();
                emit_line("  " + field_ptr + " = getelementptr inbounds " + struct_type + ", ptr " +
                          ptr + ", i32 0, i32 " + std::to_string(field_idx));
                emit_line("  store " +
                          (target_field_type.empty() ? actual_type : target_field_type) + " " +
                          default_val + ", ptr " + field_ptr);
            }
        }
    }

    return ptr;
}

auto LLVMIRGen::gen_struct_expr(const parser::StructExpr& s) -> std::string {
    std::string base_name = s.path.segments.empty() ? "anon" : s.path.segments.back();

    // Fast path: use insertvalue chain for simple value-type struct literals.
    // Conditions: not SIMD, not union, not class, no ..base update syntax,
    // all fields explicitly provided (no defaults), and all field types are
    // simple (no arrays or complex types that may need store-through-memory coercion).
    bool use_insertvalue = false;
    if (!s.base.has_value() && !s.fields.empty() &&
        simd_types_.find(base_name) == simd_types_.end() &&
        union_types_.find(base_name) == union_types_.end() &&
        !env_.lookup_class(base_name).has_value()) {
        auto generic_it = pending_generic_structs_.find(base_name);
        if (generic_it == pending_generic_structs_.end()) {
            auto fields_it = struct_fields_.find(base_name);
            if (fields_it != struct_fields_.end() && s.fields.size() == fields_it->second.size()) {
                // Verify all field types are insertvalue-safe (no arrays, no complex types)
                use_insertvalue = true;
                for (const auto& fi : fields_it->second) {
                    if (fi.llvm_type.starts_with("[") || fi.llvm_type.empty()) {
                        use_insertvalue = false;
                        break;
                    }
                }
            }
        }
    }

    if (use_insertvalue) {
        // Resolve struct type
        std::string struct_type;
        if (base_name == "Self" && !current_impl_type_.empty()) {
            struct_type = "%struct." + current_impl_type_;
        } else {
            std::string ret_type_prefix = "%struct." + base_name + "__";
            if (!current_ret_type_.empty() && current_ret_type_.starts_with(ret_type_prefix)) {
                struct_type = current_ret_type_;
            } else {
                auto sem_type = std::make_shared<types::Type>(types::NamedType{base_name, "", {}});
                struct_type = llvm_type_from_semantic(sem_type, true);
            }
        }

        // Resolve the lookup name from struct_type
        std::string struct_name_for_lookup = struct_type;
        if (struct_name_for_lookup.starts_with("%struct.")) {
            struct_name_for_lookup = struct_name_for_lookup.substr(8);
        }

        // Build the struct value with insertvalue chain
        std::string current = "undef";
        for (size_t i = 0; i < s.fields.size(); ++i) {
            const std::string& field_name = s.fields[i].first;
            int field_idx = get_field_index(struct_name_for_lookup, field_name);
            std::string target_field_type = get_field_type(struct_name_for_lookup, field_name);

            // Set expected types for integer/float literal coercion
            std::string saved_expected_enum_type = expected_enum_type_;
            if (!target_field_type.empty() && target_field_type.starts_with("%struct.")) {
                expected_enum_type_ = target_field_type;
            } else if (target_field_type == "ptr" && !nullable_maybe_types_.empty()) {
                // Nullable Maybe field: set expected to "ptr" so Nothing/Just use null repr
                expected_enum_type_ = "ptr";
            }
            if (target_field_type == "i8" || target_field_type == "i16" ||
                target_field_type == "i64") {
                expected_literal_type_ = target_field_type;
                expected_literal_is_unsigned_ = false;
            }

            std::string field_val = gen_expr(*s.fields[i].second);
            std::string actual_type = last_expr_type_;

            // Mark variable as consumed (move semantics)
            if (s.fields[i].second->is<parser::IdentExpr>()) {
                const auto& ident = s.fields[i].second->as<parser::IdentExpr>();
                mark_var_consumed(ident.name);
            }

            expected_enum_type_ = saved_expected_enum_type;
            expected_literal_type_.clear();
            expected_literal_is_unsigned_ = false;

            // Type coercions (same as alloca path)
            std::string field_type = actual_type;
            if (actual_type == "ptr" && target_field_type.starts_with("%struct.")) {
                std::string loaded = fresh_reg();
                emit_line("  " + loaded + " = load " + target_field_type + ", ptr " + field_val);
                field_val = loaded;
                field_type = target_field_type;
            } else if (target_field_type != actual_type && target_field_type != "i32") {
                if (actual_type == "i32" && target_field_type == "i64") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = sext i32 " + field_val + " to i64");
                    field_val = casted;
                    field_type = "i64";
                } else if (actual_type == "i64" && target_field_type == "i32") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = trunc i64 " + field_val + " to i32");
                    field_val = casted;
                    field_type = "i32";
                } else if (actual_type == "ptr" && target_field_type == "{ ptr, ptr }") {
                    std::string fat = fresh_reg();
                    emit_line("  " + fat +
                              " = insertvalue { ptr, ptr } { ptr null, ptr null }, ptr " +
                              field_val + ", 0");
                    field_val = fat;
                    field_type = "{ ptr, ptr }";
                } else if (actual_type == "double" && target_field_type == "float") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = fptrunc double " + field_val + " to float");
                    field_val = casted;
                    field_type = "float";
                } else if (actual_type == "float" && target_field_type == "double") {
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = fpext float " + field_val + " to double");
                    field_val = casted;
                    field_type = "double";
                } else if (actual_type == "i1" && target_field_type == "i8") {
                    // Bool (i1) promoted to i8 in struct fields — zext before insertvalue
                    std::string casted = fresh_reg();
                    emit_line("  " + casted + " = zext i1 " + field_val + " to i8");
                    field_val = casted;
                    field_type = "i8";
                } else {
                    // Unhandled type mismatch — keep actual_type so insertvalue
                    // uses the correct type for the value.
                    field_type = actual_type;
                }
            }

            std::string next = fresh_reg();
            emit_line("  " + next + " = insertvalue " + struct_type + " " + current + ", " +
                      field_type + " " + field_val + ", " + std::to_string(field_idx));
            current = next;
        }

        last_expr_type_ = struct_type;
        return current;
    }

    // Fallback: alloca+GEP+store+load path (for classes, unions, SIMD, ..base, defaults)
    std::string ptr = gen_struct_expr_ptr(s);
    std::string struct_type;

    // Check if this is a SIMD vector type
    auto simd_it = simd_types_.find(base_name);
    if (simd_it != simd_types_.end()) {
        const auto& info = simd_it->second;
        std::string vec_type = simd_vec_type_str(info);
        std::string result = fresh_reg();
        emit_line("  " + result + " = load " + vec_type + ", ptr " + ptr);
        last_expr_type_ = vec_type;
        return result;
    }

    // Check if this is a union type
    if (union_types_.find(base_name) != union_types_.end()) {
        std::string union_type = "%union." + base_name;

        // Load the union value
        std::string result = fresh_reg();
        emit_line("  " + result + " = load " + union_type + ", ptr " + ptr);
        last_expr_type_ = union_type;
        return result;
    }

    // Handle Self type - resolve to current_impl_type_
    if (base_name == "Self" && !current_impl_type_.empty()) {
        struct_type = "%struct." + current_impl_type_;
    } else {
        // Check if return type context tells us what type to use
        std::string ret_type_prefix = "%struct." + base_name + "__";
        if (!current_ret_type_.empty() && current_ret_type_.starts_with(ret_type_prefix)) {
            struct_type = current_ret_type_;
        } else {
            // Check if this is a generic struct - same logic as gen_struct_expr_ptr
            // IMPORTANT: Verify field names match to avoid collisions between modules
            auto generic_it = pending_generic_structs_.find(base_name);
            bool is_matching_generic_expr = false;
            if (generic_it != pending_generic_structs_.end() && !s.fields.empty()) {
                const parser::StructDecl* decl = generic_it->second;
                if (s.fields.size() <= decl->fields.size()) {
                    is_matching_generic_expr = true;
                    for (size_t i = 0; i < s.fields.size(); ++i) {
                        bool found = false;
                        for (const auto& decl_field : decl->fields) {
                            if (decl_field.name == s.fields[i].first) {
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            is_matching_generic_expr = false;
                            break;
                        }
                    }
                }
            }
            if (is_matching_generic_expr) {
                const parser::StructDecl* decl = generic_it->second;
                std::vector<types::TypePtr> type_args;
                std::unordered_map<std::string, types::TypePtr> inferred_generics;

                for (const auto& generic_param : decl->generics) {
                    inferred_generics[generic_param.name] = nullptr;
                }

                // First check if we have type substitutions from enclosing generic context
                // This is critical for generic functions like channel[T]() where T is
                // not directly visible in field values but is in current_type_subs_
                for (const auto& generic_param : decl->generics) {
                    auto sub_it = current_type_subs_.find(generic_param.name);
                    if (sub_it != current_type_subs_.end() && sub_it->second) {
                        inferred_generics[generic_param.name] = sub_it->second;
                    }
                }

                // Then try to infer from field values for any remaining unresolved params
                for (size_t fi = 0; fi < s.fields.size() && fi < decl->fields.size(); ++fi) {
                    const auto& field_decl = decl->fields[fi];
                    if (field_decl.type && field_decl.type->is<parser::NamedType>()) {
                        const auto& ftype = field_decl.type->as<parser::NamedType>();
                        std::string type_name =
                            ftype.path.segments.empty() ? "" : ftype.path.segments.back();
                        auto gen_it = inferred_generics.find(type_name);
                        if (gen_it != inferred_generics.end() && !gen_it->second) {
                            gen_it->second = infer_expr_type(*s.fields[fi].second);
                        }
                    }
                }
                for (const auto& generic_param : decl->generics) {
                    auto inferred = inferred_generics[generic_param.name];
                    type_args.push_back(inferred ? inferred : types::make_i32());
                }
                std::string mangled = require_struct_instantiation(base_name, type_args);
                struct_type = "%struct." + mangled;
            } else {
                // Check if it's a class type
                auto class_def = env_.lookup_class(base_name);
                if (class_def.has_value()) {
                    struct_type = "%class." + base_name;
                } else {
                    // Non-generic struct - ensure type is defined (handles imported structs)
                    // Use llvm_type_from_semantic to trigger type emission if needed
                    auto sem_type =
                        std::make_shared<types::Type>(types::NamedType{base_name, "", {}});
                    struct_type = llvm_type_from_semantic(sem_type, true);
                }
            }
        }
    }

    // For classes, return the pointer directly (reference type)
    // For structs, load and return the value
    bool is_class = struct_type.starts_with("%class.");
    if (is_class) {
        last_expr_type_ = "ptr";
        return ptr;
    }

    // Load the struct value
    std::string result = fresh_reg();
    emit_line("  " + result + " = load " + struct_type + ", ptr " + ptr);

    // Set last_expr_type_ for proper type tracking (e.g., for enum payloads)
    last_expr_type_ = struct_type;

    return result;
}

} // namespace tml::codegen
