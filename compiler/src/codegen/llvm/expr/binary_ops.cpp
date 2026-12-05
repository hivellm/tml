TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Binary Operator Evaluation
//!
//! This file implements operand evaluation, type coercion, and operator codegen
//! for binary expressions. It is the second half of the binary expression pipeline,
//! called from gen_binary() after assignment and string concatenation are handled.
//!
//! ## Responsibilities
//!
//! - Evaluate left/right operands
//! - Tuple comparison (element-by-element equality and ordering)
//! - Enum struct tag comparison
//! - Type promotion (integer widening, float conversion)
//! - String detection (Str vs raw pointer)
//! - Pointer arithmetic
//! - Operator switch: arithmetic, comparison, logical, bitwise

#include "codegen/llvm/llvm_ir_gen.hpp"
#include "lexer/lexer.hpp"
#include "types/module.hpp"

#include <algorithm>
#include <functional>
#include <unordered_set>

namespace tml::codegen {

auto LLVMIRGen::gen_binary_ops(const parser::BinaryExpr& bin) -> std::string {
    // phase27d: binary operands are read in VALUE context, so a `ref`/`mut ref`
    // operand must be dereferenced — matching the type checker's `deref_ref` in
    // check_binary (types/checker/expr_ops.cpp), which now types `n + 1` as the
    // pointee type. `mut ref` already derefs unconditionally in gen_ident; this
    // opts IMMUTABLE `ref` in as well.
    //
    // Scoped to a DIRECT identifier operand so the flag cannot leak into nested
    // expressions where the reference itself is the intended value (e.g.
    // `this.eq(other) + 1` must still pass `other` to `eq` as a pointer).
    auto gen_value_operand = [&](const parser::Expr& operand) -> std::string {
        bool saved = deref_ref_in_value_context_;
        deref_ref_in_value_context_ = operand.is<parser::IdentExpr>();
        std::string v = gen_expr(operand);
        deref_ref_in_value_context_ = saved;
        return v;
    };

    std::string left = gen_value_operand(*bin.left);
    std::string left_type = last_expr_type_;
    std::string right = gen_value_operand(*bin.right);
    std::string right_type = last_expr_type_;
    std::string result = fresh_reg();

    // Check if either operand is a struct (enum)
    bool is_enum_struct = left_type.starts_with("%struct.") && right_type.starts_with("%struct.");
    // Set when an enum comparison falls back to its tags and the tag is a
    // @repr(U8/U16) unsigned discriminant (ordering must then be unsigned).
    bool enum_tag_unsigned = false;

    // =========================================================================
    // Operator Overloading for User-Defined Struct Types
    // =========================================================================
    // When the left operand is a struct type and the operator maps to a known
    // behavior (Add, Sub, Mul, Div, Mod, BitAnd, BitOr, BitXor, Shl, Shr),
    // desugar the operator to a method call: `a + b` → `a.add(b)`.
    //
    // The method is called with `this` as a pointer (ptr) and the right operand
    // by value (%struct.T), matching the calling convention of impl methods.
    if (left_type.starts_with("%struct.") && left_type == right_type) {
        // Map binary operators to their behavior method names
        const char* op_method = nullptr;
        switch (bin.op) {
        case parser::BinaryOp::Add:
            op_method = "add";
            break;
        case parser::BinaryOp::Sub:
            op_method = "sub";
            break;
        case parser::BinaryOp::Mul:
            op_method = "mul";
            break;
        case parser::BinaryOp::Div:
            op_method = "div";
            break;
        case parser::BinaryOp::Mod:
            op_method = "rem";
            break;
        case parser::BinaryOp::BitAnd:
            op_method = "bitand";
            break;
        case parser::BinaryOp::BitOr:
            op_method = "bitor";
            break;
        case parser::BinaryOp::BitXor:
            op_method = "bitxor";
            break;
        case parser::BinaryOp::Shl:
            op_method = "shl";
            break;
        case parser::BinaryOp::Shr:
            op_method = "shr";
            break;
        default:
            break;
        }

        if (op_method) {
            // Extract type name from "%struct.Vec2" → "Vec2"
            std::string type_name = left_type.substr(8); // skip "%struct."

            // Check if the operator method is registered in functions_ map.
            // The key format is "TypeName_method" (e.g., "Vec2_add"), which is
            // set during impl block registration in gen_impl_method.
            std::string func_key = type_name + "_" + op_method;
            auto fn_it = functions_.find(func_key);
            if (fn_it != functions_.end()) {
                // Use the LLVM function name from the registered FuncInfo
                const std::string& fn_ref = fn_it->second.llvm_name;

                // Spill left operand to memory for `this` (ptr) parameter
                std::string left_alloca = fresh_reg();
                emit_line("  " + left_alloca + " = alloca " + left_type);
                emit_line("  store " + left_type + " " + left + ", ptr " + left_alloca);

                // Call the method: result = @fn_name(ptr %this, %struct.T %rhs)
                emit_line("  " + result + " = call " + left_type + " " + fn_ref + "(ptr " +
                          left_alloca + ", " + left_type + " " + right + ")");
                last_expr_type_ = left_type;
                return result;
            }
        }
    }

    // Check if operands are tuples (anonymous LLVM structs: { type1, type2, ... })
    bool is_tuple = left_type.starts_with("{ ") && left_type.ends_with(" }") &&
                    right_type.starts_with("{ ") && right_type.ends_with(" }") &&
                    left_type == right_type;

    // Handle tuple comparison (element-by-element)
    if (is_tuple && (bin.op == parser::BinaryOp::Eq || bin.op == parser::BinaryOp::Ne)) {
        // Emit coverage for tuple PartialEq
        if (bin.op == parser::BinaryOp::Eq) {
            emit_coverage("PartialEq::eq");
        } else {
            emit_coverage("PartialEq::ne");
        }

        // Parse tuple element types from the LLVM type string "{ i32, i32 }"
        std::vector<std::string> elem_types;
        std::string inner = left_type.substr(2, left_type.size() - 4); // Remove "{ " and " }"
        size_t pos = 0;
        while (pos < inner.size()) {
            // Find the next comma or end
            size_t comma_pos = inner.find(", ", pos);
            if (comma_pos == std::string::npos) {
                elem_types.push_back(inner.substr(pos));
                break;
            }
            elem_types.push_back(inner.substr(pos, comma_pos - pos));
            pos = comma_pos + 2; // Skip ", "
        }

        // Allocate space for both tuples
        std::string left_alloca = fresh_reg();
        emit_line("  " + left_alloca + " = alloca " + left_type);
        emit_line("  store " + left_type + " " + left + ", ptr " + left_alloca);

        std::string right_alloca = fresh_reg();
        emit_line("  " + right_alloca + " = alloca " + right_type);
        emit_line("  store " + right_type + " " + right + ", ptr " + right_alloca);

        // Compare element by element
        std::string cmp_result = "1"; // Start with true (i1 1)
        for (size_t i = 0; i < elem_types.size(); ++i) {
            // Get pointers to elements
            std::string left_elem_ptr = fresh_reg();
            emit_line("  " + left_elem_ptr + " = getelementptr inbounds " + left_type + ", ptr " +
                      left_alloca + ", i32 0, i32 " + std::to_string(i));
            std::string left_elem = fresh_reg();
            emit_line("  " + left_elem + " = load " + elem_types[i] + ", ptr " + left_elem_ptr);

            std::string right_elem_ptr = fresh_reg();
            emit_line("  " + right_elem_ptr + " = getelementptr inbounds " + right_type + ", ptr " +
                      right_alloca + ", i32 0, i32 " + std::to_string(i));
            std::string right_elem = fresh_reg();
            emit_line("  " + right_elem + " = load " + elem_types[i] + ", ptr " + right_elem_ptr);

            // Compare elements
            std::string elem_cmp = fresh_reg();
            if (elem_types[i] == "double" || elem_types[i] == "float") {
                emit_line("  " + elem_cmp + " = fcmp oeq " + elem_types[i] + " " + left_elem +
                          ", " + right_elem);
            } else {
                emit_line("  " + elem_cmp + " = icmp eq " + elem_types[i] + " " + left_elem + ", " +
                          right_elem);
            }

            // AND with previous result
            std::string new_result = fresh_reg();
            emit_line("  " + new_result + " = and i1 " + cmp_result + ", " + elem_cmp);
            cmp_result = new_result;
        }

        // For != we need to negate the result
        if (bin.op == parser::BinaryOp::Ne) {
            std::string neg_result = fresh_reg();
            emit_line("  " + neg_result + " = xor i1 " + cmp_result + ", 1");
            last_expr_type_ = "i1";
            return neg_result;
        }

        last_expr_type_ = "i1";
        return cmp_result;
    }

    // Handle tuple ordering comparison (lexicographic order: <, >, <=, >=)
    if (is_tuple && (bin.op == parser::BinaryOp::Lt || bin.op == parser::BinaryOp::Gt ||
                     bin.op == parser::BinaryOp::Le || bin.op == parser::BinaryOp::Ge)) {
        // Emit coverage for tuple PartialOrd
        emit_coverage("PartialOrd::partial_cmp");

        // Parse tuple element types from the LLVM type string "{ i32, i32 }"
        std::vector<std::string> elem_types;
        std::string inner = left_type.substr(2, left_type.size() - 4); // Remove "{ " and " }"
        size_t pos = 0;
        while (pos < inner.size()) {
            size_t comma_pos = inner.find(", ", pos);
            if (comma_pos == std::string::npos) {
                elem_types.push_back(inner.substr(pos));
                break;
            }
            elem_types.push_back(inner.substr(pos, comma_pos - pos));
            pos = comma_pos + 2;
        }

        // Allocate space for both tuples
        std::string left_alloca = fresh_reg();
        emit_line("  " + left_alloca + " = alloca " + left_type);
        emit_line("  store " + left_type + " " + left + ", ptr " + left_alloca);

        std::string right_alloca = fresh_reg();
        emit_line("  " + right_alloca + " = alloca " + right_type);
        emit_line("  store " + right_type + " " + right + ", ptr " + right_alloca);

        // Lexicographic comparison using result alloca
        // Initialize with "all equal" result (false for </>, true for <=/>=)
        bool equal_result = (bin.op == parser::BinaryOp::Le || bin.op == parser::BinaryOp::Ge);
        std::string final_label = fresh_label("tuple_cmp_done");
        std::string result_alloca = fresh_reg();
        emit_line("  " + result_alloca + " = alloca i1");
        emit_line("  store i1 " + std::string(equal_result ? "1" : "0") + ", ptr " + result_alloca);

        for (size_t i = 0; i < elem_types.size(); ++i) {
            // Get pointers to elements
            std::string left_elem_ptr = fresh_reg();
            emit_line("  " + left_elem_ptr + " = getelementptr inbounds " + left_type + ", ptr " +
                      left_alloca + ", i32 0, i32 " + std::to_string(i));
            std::string left_elem = fresh_reg();
            emit_line("  " + left_elem + " = load " + elem_types[i] + ", ptr " + left_elem_ptr);

            std::string right_elem_ptr = fresh_reg();
            emit_line("  " + right_elem_ptr + " = getelementptr inbounds " + right_type + ", ptr " +
                      right_alloca + ", i32 0, i32 " + std::to_string(i));
            std::string right_elem = fresh_reg();
            emit_line("  " + right_elem + " = load " + elem_types[i] + ", ptr " + right_elem_ptr);

            // Check if elements are equal
            std::string eq_cmp = fresh_reg();
            bool is_float_elem = (elem_types[i] == "double" || elem_types[i] == "float");
            if (is_float_elem) {
                emit_line("  " + eq_cmp + " = fcmp oeq " + elem_types[i] + " " + left_elem + ", " +
                          right_elem);
            } else {
                emit_line("  " + eq_cmp + " = icmp eq " + elem_types[i] + " " + left_elem + ", " +
                          right_elem);
            }

            std::string not_eq_label = fresh_label("tuple_cmp_neq");
            std::string next_label =
                (i + 1 < elem_types.size()) ? fresh_label("tuple_cmp_next") : final_label;

            emit_line("  br i1 " + eq_cmp + ", label %" + next_label + ", label %" + not_eq_label);

            // Not equal - do the actual comparison
            emit_line(not_eq_label + ":");
            std::string cmp_result = fresh_reg();

            // Determine comparison predicate based on operator
            std::string cmp_pred;
            if (is_float_elem) {
                switch (bin.op) {
                case parser::BinaryOp::Lt:
                    cmp_pred = "olt";
                    break;
                case parser::BinaryOp::Gt:
                    cmp_pred = "ogt";
                    break;
                case parser::BinaryOp::Le:
                    cmp_pred = "olt";
                    break; // for <=, if not equal, check <
                case parser::BinaryOp::Ge:
                    cmp_pred = "ogt";
                    break; // for >=, if not equal, check >
                default:
                    cmp_pred = "oeq";
                }
                emit_line("  " + cmp_result + " = fcmp " + cmp_pred + " " + elem_types[i] + " " +
                          left_elem + ", " + right_elem);
            } else {
                switch (bin.op) {
                case parser::BinaryOp::Lt:
                    cmp_pred = "slt";
                    break;
                case parser::BinaryOp::Gt:
                    cmp_pred = "sgt";
                    break;
                case parser::BinaryOp::Le:
                    cmp_pred = "slt";
                    break; // for <=, if not equal, check <
                case parser::BinaryOp::Ge:
                    cmp_pred = "sgt";
                    break; // for >=, if not equal, check >
                default:
                    cmp_pred = "eq";
                }
                emit_line("  " + cmp_result + " = icmp " + cmp_pred + " " + elem_types[i] + " " +
                          left_elem + ", " + right_elem);
            }

            emit_line("  store i1 " + cmp_result + ", ptr " + result_alloca);
            emit_line("  br label %" + final_label);

            // Continue to next element
            if (i + 1 < elem_types.size()) {
                emit_line(next_label + ":");
            }
        }

        // All elements were equal - result_alloca already has the correct value
        emit_line(final_label + ":");
        std::string final_result = fresh_reg();
        emit_line("  " + final_result + " = load i1, ptr " + result_alloca);

        last_expr_type_ = "i1";
        return final_result;
    }

    // For @flags enum bitwise operations, extract underlying iN, operate, wrap back
    if (is_enum_struct) {
        // Check if this is a @flags enum
        std::string enum_name = left_type.substr(8); // Remove "%struct."
        auto flags_it = flags_enums_.find(enum_name);
        bool is_flags = (flags_it != flags_enums_.end());

        // Determine underlying integer type for tag field (@flags underlying type,
        // else the @repr tag width, default i32)
        std::string tag_type = enum_tag_llvm_type(enum_name);
        if (is_flags) {
            tag_type = flags_it->second.underlying_llvm_type;
        }

        // Extract tag/value from left
        std::string left_alloca = fresh_reg();
        emit_line("  " + left_alloca + " = alloca " + left_type);
        emit_line("  store " + left_type + " " + left + ", ptr " + left_alloca);
        std::string left_tag_ptr = fresh_reg();
        emit_line("  " + left_tag_ptr + " = getelementptr inbounds " + left_type + ", ptr " +
                  left_alloca + ", i32 0, i32 0");
        std::string left_tag = fresh_reg();
        emit_line("  " + left_tag + " = load " + tag_type + ", ptr " + left_tag_ptr);

        // Extract tag/value from right
        std::string right_alloca = fresh_reg();
        emit_line("  " + right_alloca + " = alloca " + right_type);
        emit_line("  store " + right_type + " " + right + ", ptr " + right_alloca);
        std::string right_tag_ptr = fresh_reg();
        emit_line("  " + right_tag_ptr + " = getelementptr inbounds " + right_type + ", ptr " +
                  right_alloca + ", i32 0, i32 0");
        std::string right_tag = fresh_reg();
        emit_line("  " + right_tag + " = load " + tag_type + ", ptr " + right_tag_ptr);

        // For @flags enums with bitwise ops, operate on raw values and wrap result
        if (is_flags && (bin.op == parser::BinaryOp::BitOr || bin.op == parser::BinaryOp::BitAnd ||
                         bin.op == parser::BinaryOp::BitXor)) {
            std::string op_str;
            if (bin.op == parser::BinaryOp::BitOr)
                op_str = "or";
            else if (bin.op == parser::BinaryOp::BitAnd)
                op_str = "and";
            else
                op_str = "xor";

            std::string raw_result = fresh_reg();
            emit_line("  " + raw_result + " = " + op_str + " " + tag_type + " " + left_tag + ", " +
                      right_tag);

            // Wrap back into struct
            std::string res_alloca = fresh_reg();
            emit_line("  " + res_alloca + " = alloca " + left_type);
            std::string res_ptr = fresh_reg();
            emit_line("  " + res_ptr + " = getelementptr inbounds " + left_type + ", ptr " +
                      res_alloca + ", i32 0, i32 0");
            emit_line("  store " + tag_type + " " + raw_result + ", ptr " + res_ptr);
            std::string final_result = fresh_reg();
            emit_line("  " + final_result + " = load " + left_type + ", ptr " + res_alloca);
            last_expr_type_ = left_type;
            return final_result;
        }

        // For == and != on generic builtin enum structs (Maybe, Outcome, Poll), call their
        // PartialEq::eq() method instead of comparing only the discriminant tag.
        // Tag-only comparison is incorrect: Just(42) == Just(99) would erroneously return true.
        if (bin.op == parser::BinaryOp::Eq || bin.op == parser::BinaryOp::Ne) {
            // Extract base name from mangled enum name (e.g., "Maybe__I32" → "Maybe")
            std::string base_name = enum_name;
            size_t dpos = enum_name.find("__");
            if (dpos != std::string::npos) {
                base_name = enum_name.substr(0, dpos);
            }

            bool is_generic_builtin = pending_generic_enums_.count(base_name) > 0;
            // Also check if this is a generic struct with eq impl (e.g., List[T])
            bool is_generic_struct_with_eq = false;
            if (!is_generic_builtin && pending_generic_impls_.count(base_name) > 0) {
                // Check if any impl for this type has an eq method
                auto all_it = pending_generic_impls_all_.find(base_name);
                if (all_it != pending_generic_impls_all_.end()) {
                    for (const auto* impl : all_it->second) {
                        for (const auto& m : impl->methods) {
                            if (m.name == "eq") {
                                is_generic_struct_with_eq = true;
                                break;
                            }
                        }
                        if (is_generic_struct_with_eq)
                            break;
                    }
                }
            }
            std::string eq_fn_name = "@" + mangle_impl_method(enum_name, "eq");
            bool has_eq_fn = generated_functions_.count(eq_fn_name) > 0;

            if (is_generic_builtin || is_generic_struct_with_eq || has_eq_fn) {
                // For generic builtins, queue the eq method instantiation so the body gets
                // generated in generate_pending_instantiations(). The type_subs recovery
                // logic there will fill in type substitutions from the mangled_type_name.
                if ((is_generic_builtin || is_generic_struct_with_eq) && !has_eq_fn) {
                    PendingImplMethod pim;
                    pim.base_type_name = base_name;
                    pim.mangled_type_name = enum_name;
                    pim.method_name = "eq";
                    pim.is_library_type = true;
                    pending_impl_method_instantiations_.push_back(pim);
                }

                // eq() takes (ptr %this, ptr %other) — pass both by pointer
                std::string left_ptr = fresh_reg();
                emit_line("  " + left_ptr + " = alloca " + left_type + ", align 8");
                emit_line("  store " + left_type + " " + left + ", ptr " + left_ptr);

                std::string right_ptr = fresh_reg();
                emit_line("  " + right_ptr + " = alloca " + right_type + ", align 8");
                emit_line("  store " + right_type + " " + right + ", ptr " + right_ptr);

                // Call: i1 eq(ptr this, ptr other)
                std::string eq_result = fresh_reg();
                emit_line("  " + eq_result + " = call i1 " + eq_fn_name + "(ptr " + left_ptr +
                          ", ptr " + right_ptr + ")");

                if (bin.op == parser::BinaryOp::Ne) {
                    std::string neg = fresh_reg();
                    emit_line("  " + neg + " = xor i1 " + eq_result + ", 1");
                    last_expr_type_ = "i1";
                    return neg;
                }
                last_expr_type_ = "i1";
                return eq_result;
            }
        }

        // For all other comparison ops (and == on non-PartialEq enums), use extracted tag values
        left = left_tag;
        right = right_tag;
        left_type = tag_type;
        right_type = tag_type;
        enum_tag_unsigned = !is_flags && enum_tag_is_unsigned(tag_type);
    }

    // Get semantic types for signedness detection
    types::TypePtr left_semantic = infer_expr_type(*bin.left);
    types::TypePtr right_semantic = infer_expr_type(*bin.right);

    auto check_unsigned = [](const types::TypePtr& t) -> bool {
        if (!t)
            return false;
        if (auto* prim = std::get_if<types::PrimitiveType>(&t->kind)) {
            return prim->kind == types::PrimitiveKind::U8 ||
                   prim->kind == types::PrimitiveKind::U16 ||
                   prim->kind == types::PrimitiveKind::U32 ||
                   prim->kind == types::PrimitiveKind::U64 ||
                   prim->kind == types::PrimitiveKind::U128;
        }
        return false;
    };

    bool left_unsigned = enum_tag_unsigned || check_unsigned(left_semantic);
    bool right_unsigned = enum_tag_unsigned || check_unsigned(right_semantic);

    // Check if either operand is a float
    bool is_float = (left_type == "double" || left_type == "float" || right_type == "double" ||
                     right_type == "float");

    // Determine if we're dealing with F32 (float) or F64 (double)
    // F32 is only used when BOTH operands are float (not mixed with double)
    bool is_f32 = (left_type == "float" && (right_type == "float" || right_type != "double")) ||
                  (right_type == "float" && (left_type == "float" || left_type != "double"));
    // Override: if either is double, use double
    if (left_type == "double" || right_type == "double") {
        is_f32 = false;
    }
    std::string float_type = is_f32 ? "float" : "double";

    // Handle float literals (e.g., 3.0)
    if (!is_float && bin.right->is<parser::LiteralExpr>()) {
        const auto& lit = bin.right->as<parser::LiteralExpr>();
        if (lit.token.kind == lexer::TokenKind::FloatLiteral) {
            is_float = true;
        }
    }
    if (!is_float && bin.left->is<parser::LiteralExpr>()) {
        const auto& lit = bin.left->as<parser::LiteralExpr>();
        if (lit.token.kind == lexer::TokenKind::FloatLiteral) {
            is_float = true;
        }
    }

    // Helper to get integer type size in bits
    auto int_type_size = [](const std::string& t) -> int {
        if (t == "i8")
            return 8;
        if (t == "i16")
            return 16;
        if (t == "i32")
            return 32;
        if (t == "i64")
            return 64;
        if (t == "i128")
            return 128;
        return 0;
    };

    // Helper to coerce integer to target type (widening or narrowing)
    auto coerce_int = [&](std::string& val, const std::string& from_type,
                          const std::string& to_type, bool is_unsigned_val) {
        if (from_type == to_type)
            return;
        int from_size = int_type_size(from_type);
        int to_size = int_type_size(to_type);
        if (from_size <= 0 || to_size <= 0)
            return;
        std::string conv = fresh_reg();
        if (from_size < to_size) {
            // Widening: sext (signed) or zext (unsigned)
            if (is_unsigned_val) {
                emit_line("  " + conv + " = zext " + from_type + " " + val + " to " + to_type);
            } else {
                emit_line("  " + conv + " = sext " + from_type + " " + val + " to " + to_type);
            }
        } else {
            // Narrowing: trunc
            emit_line("  " + conv + " = trunc " + from_type + " " + val + " to " + to_type);
        }
        val = conv;
    };

    if (is_float) {
        // Convert integer operands to the target float type if needed
        if (int_type_size(left_type) > 0) {
            std::string conv = fresh_reg();
            if (left_unsigned) {
                emit_line("  " + conv + " = uitofp " + left_type + " " + left + " to " +
                          float_type);
            } else {
                emit_line("  " + conv + " = sitofp " + left_type + " " + left + " to " +
                          float_type);
            }
            left = conv;
            left_type = float_type;
        }
        if (int_type_size(right_type) > 0) {
            std::string conv = fresh_reg();
            if (right_unsigned) {
                emit_line("  " + conv + " = uitofp " + right_type + " " + right + " to " +
                          float_type);
            } else {
                emit_line("  " + conv + " = sitofp " + right_type + " " + right + " to " +
                          float_type);
            }
            right = conv;
            right_type = float_type;
        }
        // Handle float <-> double conversions
        if (left_type == "float" && float_type == "double") {
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = fpext float " + left + " to double");
            left = conv;
            left_type = "double";
        } else if (left_type == "double" && float_type == "float") {
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = fptrunc double " + left + " to float");
            left = conv;
            left_type = "float";
        }
        if (right_type == "float" && float_type == "double") {
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = fpext float " + right + " to double");
            right = conv;
            right_type = "double";
        } else if (right_type == "double" && float_type == "float") {
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = fptrunc double " + right + " to float");
            right = conv;
            right_type = "float";
        }
        // Also handle float literals
        if (bin.right->is<parser::LiteralExpr>()) {
            const auto& lit = bin.right->as<parser::LiteralExpr>();
            if (lit.token.kind == lexer::TokenKind::FloatLiteral) {
                right = std::to_string(lit.token.float_value().value);
            }
        }
    } else {
        // Integer type promotion: promote both to the larger type
        int left_size = int_type_size(left_type);
        int right_size = int_type_size(right_type);

        if (left_size > 0 && right_size > 0 && left_size != right_size) {
            // Promote smaller to larger
            if (left_size > right_size) {
                coerce_int(right, right_type, left_type, right_unsigned);
                right_type = left_type;
            } else {
                coerce_int(left, left_type, right_type, left_unsigned);
                left_type = right_type;
            }
        }
    }

    // Check for smaller integer types (i8, i16)
    bool is_i8 = (left_type == "i8" && right_type == "i8");
    bool is_i16 = (left_type == "i16" && right_type == "i16");

    // Check if either operand is Bool (i1)
    bool is_bool = (left_type == "i1" || right_type == "i1");

    // Helper to check if semantic type is a string (Str)
    auto is_str_type = [](const types::TypePtr& t) -> bool {
        if (!t)
            return false;
        // Check for Str primitive type
        if (auto* prim = std::get_if<types::PrimitiveType>(&t->kind)) {
            return prim->kind == types::PrimitiveKind::Str;
        }
        // Check for NamedType "Str"
        if (auto* named = std::get_if<types::NamedType>(&t->kind)) {
            return named->name == "Str";
        }
        return false;
    };

    // Helper to check if type is unknown (null or unit - meaning type couldn't be determined)
    auto is_unknown_type = [](const types::TypePtr& t) -> bool {
        if (!t)
            return true;
        // Check for unit type (void) - this happens when infer_expr_type fails
        if (auto* prim = std::get_if<types::PrimitiveType>(&t->kind)) {
            return prim->kind == types::PrimitiveKind::Unit;
        }
        return false;
    };

    // Check if BOTH operands are strings (Str type) - only then use str_eq/str_concat
    // Important: Don't use str_eq for general pointer comparisons (like Ptr[Node[T]])
    bool is_string = false;
    if (left_type == "ptr" && right_type == "ptr") {
        bool left_is_str = is_str_type(left_semantic);
        bool right_is_str = is_str_type(right_semantic);

        // If both are known Str, definitely string operation
        if (left_is_str && right_is_str) {
            is_string = true;
        }
        // For Add operation: if at least one is known Str, and the other is unknown
        // (null or unit semantic type), treat as string concatenation.
        // Reasoning: ptr + ptr as integer addition makes no sense.
        else if (bin.op == parser::BinaryOp::Add) {
            bool left_unknown = is_unknown_type(left_semantic);
            bool right_unknown = is_unknown_type(right_semantic);

            // If one is Str and other is unknown, it's probably string concat
            if ((left_is_str && right_unknown) || (right_is_str && left_unknown)) {
                is_string = true;
            }
            // If both are unknown but we're adding two ptrs, also assume string concat
            // (since ptr + ptr is meaningless otherwise)
            else if (left_unknown && right_unknown) {
                is_string = true;
            }
        }
    }

    // Determine the integer type to use (largest type wins)
    std::string int_type = "i32";
    if (is_bool) {
        int_type = "i1";
    } else if (left_type == "i128" || right_type == "i128") {
        int_type = "i128";
    } else if (left_type == "i64" || right_type == "i64") {
        int_type = "i64";
    } else if (is_i16) {
        int_type = "i16";
    } else if (is_i8) {
        int_type = "i8";
    }

    // Use unsigned operations if either operand is unsigned
    bool is_unsigned = left_unsigned || right_unsigned;

    // Check for pointer arithmetic (ptr + int or int + ptr)
    bool is_ptr_arith =
        (left_type == "ptr" && right_type != "ptr") || (right_type == "ptr" && left_type != "ptr");
    std::string ptr_operand, idx_operand;
    types::TypePtr ptr_semantic_type = nullptr;
    if (is_ptr_arith) {
        if (left_type == "ptr") {
            ptr_operand = left;
            idx_operand = right;
            ptr_semantic_type = left_semantic;
        } else {
            ptr_operand = right;
            idx_operand = left;
            ptr_semantic_type = right_semantic;
        }
    }

    // =========================================================================
    // Coverage Tracking for Inlined Primitive Operators
    // =========================================================================
    // When coverage is enabled, we track which trait methods are implicitly
    // used by inlined primitive operators. This allows coverage reports to
    // show that using `a & b` exercises `BitAnd::bitand`.
    auto emit_operator_coverage = [&](const std::string& trait_name, const std::string& method) {
        emit_coverage(trait_name + "::" + method);
        // Also emit concrete type coverage (e.g., "I32::add" alongside "Add::add")
        if (left_semantic) {
            if (auto* prim = std::get_if<types::PrimitiveType>(&left_semantic->kind)) {
                emit_coverage(types::primitive_kind_to_string(prim->kind) + "::" + method);
            }
        }
    };

    switch (bin.op) {
    case parser::BinaryOp::Add:
        emit_operator_coverage("Add", "add");
        if (is_ptr_arith) {
            // Pointer arithmetic: ptr + int -> getelementptr
            // Determine element type from semantic pointer type
            std::string elem_type = "i8"; // default to byte-level arithmetic
            if (ptr_semantic_type && ptr_semantic_type->is<types::PtrType>()) {
                const auto& ptr = ptr_semantic_type->as<types::PtrType>();
                if (ptr.inner) {
                    elem_type = llvm_type_from_semantic(ptr.inner);
                }
            }
            emit_line("  " + result + " = getelementptr inbounds " + elem_type + ", ptr " +
                      ptr_operand + ", i64 " + idx_operand);
            last_expr_type_ = "ptr";
        } else if (is_string) {
            // String concatenation using `str_append` (phase1i) — amortized
            // O(1) per append. When the left operand is a heap allocation
            // with slack, the append lands in place (no realloc). When it
            // must grow, we realloc with exponential doubling. The caller
            // never frees the left operand after this call (it's been
            // consumed), so aliasing the input as the result is safe.
            emit_line("  " + result + " = call ptr @str_append(ptr " + left + ", ptr " + right +
                      ")");
            // Free the right operand if it's a heap temporary we own; the
            // left operand's buffer is now owned by the result (possibly
            // the same pointer when in-place succeeds).
            if (is_heap_str_producer(*bin.left)) {
                // Left is consumed by str_append — just drop it from the
                // pending-free list without emitting a tml_str_free (doing
                // so would double-free in the in-place path).
                auto it = std::find(pending_str_temps_.begin(), pending_str_temps_.end(), left);
                if (it != pending_str_temps_.end())
                    pending_str_temps_.erase(it);
            }
            if (is_heap_str_producer(*bin.right)) {
                emit_line("  call void @tml_str_free(ptr " + right + ")");
                auto it = std::find(pending_str_temps_.begin(), pending_str_temps_.end(), right);
                if (it != pending_str_temps_.end())
                    pending_str_temps_.erase(it);
            }
            last_expr_type_ = "ptr";
        } else if (is_float) {
            emit_line("  " + result + " = fadd " + float_type + " " + left + ", " + right);
            last_expr_type_ = float_type;
        } else if (CompilerOptions::checked_math) {
            // Checked addition: panic on overflow instead of UB
            std::string ov_type = "{ " + int_type + ", i1 }";
            std::string intrinsic =
                is_unsigned ? "@llvm.uadd.with.overflow." : "@llvm.sadd.with.overflow.";
            std::string ov_result = fresh_reg();
            emit_line("  " + ov_result + " = call " + ov_type + " " + intrinsic + int_type + "(" +
                      int_type + " " + left + ", " + int_type + " " + right + ")");
            emit_line("  " + result + " = extractvalue " + ov_type + " " + ov_result + ", 0");
            std::string overflow_flag = fresh_reg();
            emit_line("  " + overflow_flag + " = extractvalue " + ov_type + " " + ov_result +
                      ", 1");
            std::string label_ok = fresh_label("add_ok");
            std::string label_panic = fresh_label("add_overflow");
            emit_line("  br i1 " + overflow_flag + ", label %" + label_panic + ", label %" +
                      label_ok);
            emit_line(label_panic + ":");
            std::string panic_msg =
                add_string_literal("integer overflow on addition at " + options_.source_file + ":" +
                                   std::to_string(bin.span.start.line));
            emit_line("  call void @panic(ptr " + panic_msg + ")");
            emit_line("  unreachable");
            emit_line(label_ok + ":");
            current_block_ = label_ok;
            block_terminated_ = false;
            last_expr_type_ = int_type;
        } else if (is_unsigned) {
            emit_line("  " + result + " = add nuw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        } else {
            emit_line("  " + result + " = add nsw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        }
        break;
    case parser::BinaryOp::Sub:
        emit_operator_coverage("Sub", "sub");
        if (is_float) {
            emit_line("  " + result + " = fsub " + float_type + " " + left + ", " + right);
            last_expr_type_ = float_type;
        } else if (CompilerOptions::checked_math) {
            // Checked subtraction: panic on overflow instead of UB
            std::string ov_type = "{ " + int_type + ", i1 }";
            std::string intrinsic =
                is_unsigned ? "@llvm.usub.with.overflow." : "@llvm.ssub.with.overflow.";
            std::string ov_result = fresh_reg();
            emit_line("  " + ov_result + " = call " + ov_type + " " + intrinsic + int_type + "(" +
                      int_type + " " + left + ", " + int_type + " " + right + ")");
            emit_line("  " + result + " = extractvalue " + ov_type + " " + ov_result + ", 0");
            std::string overflow_flag = fresh_reg();
            emit_line("  " + overflow_flag + " = extractvalue " + ov_type + " " + ov_result +
                      ", 1");
            std::string label_ok = fresh_label("sub_ok");
            std::string label_panic = fresh_label("sub_overflow");
            emit_line("  br i1 " + overflow_flag + ", label %" + label_panic + ", label %" +
                      label_ok);
            emit_line(label_panic + ":");
            std::string panic_msg =
                add_string_literal("integer overflow on subtraction at " + options_.source_file +
                                   ":" + std::to_string(bin.span.start.line));
            emit_line("  call void @panic(ptr " + panic_msg + ")");
            emit_line("  unreachable");
            emit_line(label_ok + ":");
            current_block_ = label_ok;
            block_terminated_ = false;
            last_expr_type_ = int_type;
        } else if (is_unsigned) {
            emit_line("  " + result + " = sub nuw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        } else {
            emit_line("  " + result + " = sub nsw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        }
        break;
    case parser::BinaryOp::Mul:
        emit_operator_coverage("Mul", "mul");
        if (is_float) {
            emit_line("  " + result + " = fmul " + float_type + " " + left + ", " + right);
            last_expr_type_ = float_type;
        } else if (CompilerOptions::checked_math) {
            // Checked multiplication: panic on overflow instead of UB
            // Always use i64 for the overflow check to avoid type mismatches
            // when the result is passed to functions expecting i64 (mem_alloc, ptr ops).
            // TML's default integer is I64, so promoting i32 multiplication to i64 is safe.
            std::string check_type = (int_type == "i32") ? "i64" : int_type;
            // Promote operands to check_type if needed
            std::string check_left = left;
            std::string check_right = right;
            if (int_type == "i32" && check_type == "i64") {
                std::string ext_l = fresh_reg();
                std::string ext_r = fresh_reg();
                std::string ext_op = is_unsigned ? "zext" : "sext";
                emit_line("  " + ext_l + " = " + ext_op + " i32 " + left + " to i64");
                emit_line("  " + ext_r + " = " + ext_op + " i32 " + right + " to i64");
                check_left = ext_l;
                check_right = ext_r;
            }
            std::string ov_type = "{ " + check_type + ", i1 }";
            std::string intrinsic =
                is_unsigned ? "@llvm.umul.with.overflow." : "@llvm.smul.with.overflow.";
            std::string ov_result = fresh_reg();
            emit_line("  " + ov_result + " = call " + ov_type + " " + intrinsic + check_type + "(" +
                      check_type + " " + check_left + ", " + check_type + " " + check_right + ")");
            emit_line("  " + result + " = extractvalue " + ov_type + " " + ov_result + ", 0");
            std::string overflow_flag = fresh_reg();
            emit_line("  " + overflow_flag + " = extractvalue " + ov_type + " " + ov_result +
                      ", 1");
            std::string label_ok = fresh_label("mul_ok");
            std::string label_panic = fresh_label("mul_overflow");
            emit_line("  br i1 " + overflow_flag + ", label %" + label_panic + ", label %" +
                      label_ok);
            emit_line(label_panic + ":");
            std::string panic_msg =
                add_string_literal("integer overflow on multiplication at " + options_.source_file +
                                   ":" + std::to_string(bin.span.start.line));
            emit_line("  call void @panic(ptr " + panic_msg + ")");
            emit_line("  unreachable");
            emit_line(label_ok + ":");
            current_block_ = label_ok;
            block_terminated_ = false;
            last_expr_type_ = check_type;
        } else if (is_unsigned) {
            emit_line("  " + result + " = mul nuw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        } else {
            emit_line("  " + result + " = mul nsw " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        }
        break;
    case parser::BinaryOp::Div:
        emit_operator_coverage("Div", "div");
        if (is_float) {
            emit_line("  " + result + " = fdiv " + float_type + " " + left + ", " + right);
            last_expr_type_ = float_type;
        } else if (is_unsigned) {
            emit_line("  " + result + " = udiv " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        } else {
            emit_line("  " + result + " = sdiv " + int_type + " " + left + ", " + right);
            last_expr_type_ = int_type;
        }
        break;
    case parser::BinaryOp::Mod:
        emit_operator_coverage("Rem", "rem");
        if (is_unsigned) {
            emit_line("  " + result + " = urem " + int_type + " " + left + ", " + right);
        } else {
            emit_line("  " + result + " = srem " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = int_type;
        break;
    // Comparisons return i1 (use fcmp for floats, icmp for integers, str_eq for strings)
    case parser::BinaryOp::Eq:
        emit_operator_coverage("Eq", "eq");
        if (is_float) {
            emit_line("  " + result + " = fcmp oeq " + float_type + " " + left + ", " + right);
        } else if (is_string) {
            // Direct strcmp — TML Str is never null by language design,
            // so we skip the null checks that str_eq performs
            std::string cmp_result = fresh_reg();
            emit_line("  " + cmp_result + " = call i32 @strcmp(ptr " + left + ", ptr " + right +
                      ")");
            emit_line("  " + result + " = icmp eq i32 " + cmp_result + ", 0");
        } else if (left_type == "ptr" && right_type == "ptr") {
            // Check if this is a struct type with PartialEq impl
            // If so, dispatch to eq() method instead of pointer comparison
            bool dispatched_eq = false;
            if (left_semantic && left_semantic->is<types::NamedType>()) {
                const auto& lnamed = left_semantic->as<types::NamedType>();
                std::string eq_qualified = lnamed.name + "::eq";
                // Check if eq method exists in any module
                bool has_eq = false;
                if (env_.lookup_func(eq_qualified)) {
                    has_eq = true;
                } else if (env_.module_registry()) {
                    for (const auto& [mn, mod] : env_.module_registry()->get_all_modules()) {
                        if (mod.functions.find(eq_qualified) != mod.functions.end()) {
                            has_eq = true;
                            break;
                        }
                    }
                }
                if (!has_eq) {
                    for (const auto& [mp, mod] : types::GlobalModuleCache::instance().get_all()) {
                        if (mod.functions.find(eq_qualified) != mod.functions.end()) {
                            has_eq = true;
                            break;
                        }
                    }
                }
                if (has_eq) {
                    // Dispatch to eq() method
                    std::string mangled_type = lnamed.name;
                    if (!lnamed.type_args.empty()) {
                        mangled_type = mangle_struct_name(lnamed.name, lnamed.type_args);
                    }
                    std::string eq_fn = "@" + mangle_impl_method(mangled_type, "eq");
                    // Queue instantiation if generic
                    if (!lnamed.type_args.empty() && generated_functions_.count(eq_fn) == 0) {
                        PendingImplMethod pim;
                        pim.base_type_name = lnamed.name;
                        pim.mangled_type_name = mangled_type;
                        pim.method_name = "eq";
                        pim.is_library_type = true;
                        // Build type_subs from type args
                        if (env_.module_registry()) {
                            for (const auto& [mn, mod] :
                                 env_.module_registry()->get_all_modules()) {
                                auto sit = mod.structs.find(lnamed.name);
                                if (sit != mod.structs.end()) {
                                    for (size_t i = 0; i < sit->second.type_params.size() &&
                                                       i < lnamed.type_args.size();
                                         ++i) {
                                        pim.type_subs[sit->second.type_params[i]] =
                                            lnamed.type_args[i];
                                    }
                                    break;
                                }
                            }
                        }
                        pending_impl_method_instantiations_.push_back(pim);
                    }
                    emit_line("  " + result + " = call i1 " + eq_fn + "(ptr " + left + ", ptr " +
                              right + ")");
                    dispatched_eq = true;
                }
            }
            if (!dispatched_eq) {
                // Pointer equality comparison (non-string pointers)
                emit_line("  " + result + " = icmp eq ptr " + left + ", " + right);
            }
        } else {
            // Fix mixed i1/wider-integer comparisons (e.g., i32 operand vs i1 literal).
            // When one side is i1 (bool) and the other is a wider integer, zext the i1
            // to the wider type so LLVM gets a valid icmp instruction.
            std::string lhs_eq = left;
            std::string rhs_eq = right;
            std::string cmp_type_eq = int_type;
            if (cmp_type_eq == "i1") {
                if (left_type != "i1" && left_type.size() > 1 && left_type[0] == 'i') {
                    // left is wider int, right is i1: zext right to left_type
                    std::string widened = fresh_reg();
                    emit_line("  " + widened + " = zext i1 " + rhs_eq + " to " + left_type);
                    rhs_eq = widened;
                    cmp_type_eq = left_type;
                } else if (right_type != "i1" && right_type.size() > 1 && right_type[0] == 'i') {
                    // right is wider int, left is i1: zext left to right_type
                    std::string widened = fresh_reg();
                    emit_line("  " + widened + " = zext i1 " + lhs_eq + " to " + right_type);
                    lhs_eq = widened;
                    cmp_type_eq = right_type;
                }
            }
            emit_line("  " + result + " = icmp eq " + cmp_type_eq + " " + lhs_eq + ", " + rhs_eq);
        }
        last_expr_type_ = "i1";
        break;
    case parser::BinaryOp::Ne:
        emit_operator_coverage("Eq", "ne");
        if (is_float) {
            emit_line("  " + result + " = fcmp one " + float_type + " " + left + ", " + right);
        } else if (is_string) {
            // Direct strcmp — TML Str is never null by language design
            std::string cmp_result = fresh_reg();
            emit_line("  " + cmp_result + " = call i32 @strcmp(ptr " + left + ", ptr " + right +
                      ")");
            emit_line("  " + result + " = icmp ne i32 " + cmp_result + ", 0");
        } else if (left_type == "ptr" && right_type == "ptr") {
            // Check if this is a struct type with PartialEq impl (ne = !eq)
            bool dispatched_ne = false;
            if (left_semantic && left_semantic->is<types::NamedType>()) {
                const auto& lnamed = left_semantic->as<types::NamedType>();
                std::string eq_qualified = lnamed.name + "::eq";
                bool has_eq = false;
                if (env_.lookup_func(eq_qualified)) {
                    has_eq = true;
                } else if (env_.module_registry()) {
                    for (const auto& [mn, mod] : env_.module_registry()->get_all_modules()) {
                        if (mod.functions.find(eq_qualified) != mod.functions.end()) {
                            has_eq = true;
                            break;
                        }
                    }
                }
                if (!has_eq) {
                    for (const auto& [mp, mod] : types::GlobalModuleCache::instance().get_all()) {
                        if (mod.functions.find(eq_qualified) != mod.functions.end()) {
                            has_eq = true;
                            break;
                        }
                    }
                }
                if (has_eq) {
                    std::string mangled_type = lnamed.name;
                    if (!lnamed.type_args.empty()) {
                        mangled_type = mangle_struct_name(lnamed.name, lnamed.type_args);
                    }
                    std::string eq_fn = "@" + mangle_impl_method(mangled_type, "eq");
                    if (!lnamed.type_args.empty() && generated_functions_.count(eq_fn) == 0) {
                        PendingImplMethod pim;
                        pim.base_type_name = lnamed.name;
                        pim.mangled_type_name = mangled_type;
                        pim.method_name = "eq";
                        pim.is_library_type = true;
                        if (env_.module_registry()) {
                            for (const auto& [mn, mod] :
                                 env_.module_registry()->get_all_modules()) {
                                auto sit = mod.structs.find(lnamed.name);
                                if (sit != mod.structs.end()) {
                                    for (size_t i = 0; i < sit->second.type_params.size() &&
                                                       i < lnamed.type_args.size();
                                         ++i) {
                                        pim.type_subs[sit->second.type_params[i]] =
                                            lnamed.type_args[i];
                                    }
                                    break;
                                }
                            }
                        }
                        pending_impl_method_instantiations_.push_back(pim);
                    }
                    // ne = !eq
                    std::string eq_result = fresh_reg();
                    emit_line("  " + eq_result + " = call i1 " + eq_fn + "(ptr " + left + ", ptr " +
                              right + ")");
                    emit_line("  " + result + " = xor i1 " + eq_result + ", true");
                    dispatched_ne = true;
                }
            }
            if (!dispatched_ne) {
                // Pointer inequality comparison (non-string pointers)
                emit_line("  " + result + " = icmp ne ptr " + left + ", " + right);
            }
        } else {
            // Fix mixed i1/wider-integer comparisons (same as Eq above).
            std::string lhs_ne = left;
            std::string rhs_ne = right;
            std::string cmp_type_ne = int_type;
            if (cmp_type_ne == "i1") {
                if (left_type != "i1" && left_type.size() > 1 && left_type[0] == 'i') {
                    std::string widened = fresh_reg();
                    emit_line("  " + widened + " = zext i1 " + rhs_ne + " to " + left_type);
                    rhs_ne = widened;
                    cmp_type_ne = left_type;
                } else if (right_type != "i1" && right_type.size() > 1 && right_type[0] == 'i') {
                    std::string widened = fresh_reg();
                    emit_line("  " + widened + " = zext i1 " + lhs_ne + " to " + right_type);
                    lhs_ne = widened;
                    cmp_type_ne = right_type;
                }
            }
            emit_line("  " + result + " = icmp ne " + cmp_type_ne + " " + lhs_ne + ", " + rhs_ne);
        }
        last_expr_type_ = "i1";
        break;
    case parser::BinaryOp::Lt:
        emit_operator_coverage("Ord", "lt");
        if (is_float) {
            emit_line("  " + result + " = fcmp olt " + float_type + " " + left + ", " + right);
        } else if (is_unsigned) {
            emit_line("  " + result + " = icmp ult " + int_type + " " + left + ", " + right);
        } else {
            emit_line("  " + result + " = icmp slt " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = "i1";
        break;
    case parser::BinaryOp::Gt:
        emit_operator_coverage("Ord", "gt");
        if (is_float) {
            emit_line("  " + result + " = fcmp ogt " + float_type + " " + left + ", " + right);
        } else if (is_unsigned) {
            emit_line("  " + result + " = icmp ugt " + int_type + " " + left + ", " + right);
        } else {
            emit_line("  " + result + " = icmp sgt " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = "i1";
        break;
    case parser::BinaryOp::Le:
        emit_operator_coverage("Ord", "le");
        if (is_float) {
            emit_line("  " + result + " = fcmp ole " + float_type + " " + left + ", " + right);
        } else if (is_unsigned) {
            emit_line("  " + result + " = icmp ule " + int_type + " " + left + ", " + right);
        } else {
            emit_line("  " + result + " = icmp sle " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = "i1";
        break;
    case parser::BinaryOp::Ge:
        emit_operator_coverage("Ord", "ge");
        if (is_float) {
            emit_line("  " + result + " = fcmp oge " + float_type + " " + left + ", " + right);
        } else if (is_unsigned) {
            emit_line("  " + result + " = icmp uge " + int_type + " " + left + ", " + right);
        } else {
            emit_line("  " + result + " = icmp sge " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = "i1";
        break;
    // Logical operators work on i1 — coerce non-i1 operands (K001 fix).
    // TML's `and`/`or` keywords expect boolean operands, but when a field
    // like `is_mut: I64` is used directly in `a and b`, the operand is i64.
    case parser::BinaryOp::And: {
        std::string lhs = left;
        std::string rhs = right;
        if (left_type != "i1") {
            lhs = fresh_reg();
            emit_line("  " + lhs + " = icmp ne " + left_type + " " + left + ", 0");
        }
        if (right_type != "i1") {
            rhs = fresh_reg();
            emit_line("  " + rhs + " = icmp ne " + right_type + " " + right + ", 0");
        }
        emit_line("  " + result + " = and i1 " + lhs + ", " + rhs);
        last_expr_type_ = "i1";
        break;
    }
    case parser::BinaryOp::Or: {
        std::string lhs = left;
        std::string rhs = right;
        if (left_type != "i1") {
            lhs = fresh_reg();
            emit_line("  " + lhs + " = icmp ne " + left_type + " " + left + ", 0");
        }
        if (right_type != "i1") {
            rhs = fresh_reg();
            emit_line("  " + rhs + " = icmp ne " + right_type + " " + right + ", 0");
        }
        emit_line("  " + result + " = or i1 " + lhs + ", " + rhs);
        last_expr_type_ = "i1";
        break;
    }
    // Bitwise operators work on same type
    case parser::BinaryOp::BitAnd:
        emit_operator_coverage("BitAnd", "bitand");
        emit_line("  " + result + " = and " + int_type + " " + left + ", " + right);
        last_expr_type_ = int_type;
        break;
    case parser::BinaryOp::BitOr:
        emit_operator_coverage("BitOr", "bitor");
        emit_line("  " + result + " = or " + int_type + " " + left + ", " + right);
        last_expr_type_ = int_type;
        break;
    case parser::BinaryOp::BitXor:
        emit_operator_coverage("BitXor", "bitxor");
        emit_line("  " + result + " = xor " + int_type + " " + left + ", " + right);
        last_expr_type_ = int_type;
        break;
    case parser::BinaryOp::Shl:
        emit_operator_coverage("Shl", "shift_left");
        // nuw = no unsigned wrap for shift
        emit_line("  " + result + " = shl nuw " + int_type + " " + left + ", " + right);
        last_expr_type_ = int_type;
        break;
    case parser::BinaryOp::Shr:
        emit_operator_coverage("Shr", "shift_right");
        if (is_unsigned) {
            // Logical shift right for unsigned (fills with 0s)
            emit_line("  " + result + " = lshr " + int_type + " " + left + ", " + right);
        } else {
            // Arithmetic shift right for signed (fills with sign bit)
            emit_line("  " + result + " = ashr " + int_type + " " + left + ", " + right);
        }
        last_expr_type_ = int_type;
        break;
    // Note: Assign is handled above before evaluating left/right
    default:
        emit_line("  " + result + " = add nsw i32 " + left + ", " + right);
        break;
    }

    return result;
}

} // namespace tml::codegen
