TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Core Expressions
//!
//! This file implements fundamental expression code generation.
//!
//! ## Literal Generation
//!
//! | Literal Type | LLVM Type | Example Output      |
//! |--------------|-----------|---------------------|
//! | Integer      | i32/i64   | `42`                |
//! | Float        | double    | `3.14`              |
//! | Bool         | i1        | `1` or `0`          |
//! | String       | ptr       | `@.str.0`           |
//! | Char         | i32       | `65` (Unicode)      |
//! | Null         | ptr       | `null`              |
//!
//! ## Identifier Resolution
//!
//! `gen_ident()` resolves variable references by looking up the
//! variable's alloca register and emitting a load instruction.
//!
//! ## Lowlevel Blocks
//!
//! `@lowlevel { }` blocks disable safety checks and allow raw
//! pointer operations.
//!
//! ## String Interpolation
//!
//! `"Hello {name}!"` is lowered to sprintf-style formatting.

#include "codegen/llvm/llvm_ir_gen.hpp"
#include "lexer/lexer.hpp"

#include <iomanip>
#include <sstream>

namespace tml::codegen {

auto LLVMIRGen::gen_literal(const parser::LiteralExpr& lit) -> std::string {
    switch (lit.token.kind) {
    case lexer::TokenKind::IntLiteral: {
        // Use the actual numeric value, not the lexeme (handles 0x, 0b, etc.)
        const auto& int_val = lit.token.int_value();
        uint64_t val = int_val.value;

        // Check for type suffix to determine LLVM type
        if (!int_val.suffix.empty()) {
            const auto& suffix = int_val.suffix;
            if (suffix == "i8") {
                last_expr_type_ = "i8";
                last_expr_is_unsigned_ = false;
            } else if (suffix == "i16") {
                last_expr_type_ = "i16";
                last_expr_is_unsigned_ = false;
            } else if (suffix == "i32") {
                last_expr_type_ = "i32";
                last_expr_is_unsigned_ = false;
            } else if (suffix == "i64" || suffix == "i128") {
                last_expr_type_ = "i64";
                last_expr_is_unsigned_ = false;
            } else if (suffix == "u8") {
                last_expr_type_ = "i8";
                last_expr_is_unsigned_ = true;
            } else if (suffix == "u16") {
                last_expr_type_ = "i16";
                last_expr_is_unsigned_ = true;
            } else if (suffix == "u32") {
                last_expr_type_ = "i32";
                last_expr_is_unsigned_ = true;
            } else if (suffix == "u64" || suffix == "u128") {
                last_expr_type_ = "i64";
                last_expr_is_unsigned_ = true;
            }
            return std::to_string(val);
        }

        // No suffix - check for expected type context from variable declaration
        // e.g., "var a: U8 = 128" should use i8 for the literal
        if (!expected_literal_type_.empty()) {
            last_expr_type_ = expected_literal_type_;
            last_expr_is_unsigned_ = expected_literal_is_unsigned_;
            // If expected type is float/double, format as floating point literal
            // LLVM requires "3.0" not "3" for float constants
            if (expected_literal_type_ == "double" || expected_literal_type_ == "float") {
                return std::to_string(static_cast<double>(val));
            }
            return std::to_string(val);
        }

        // No local expected-type context: consult the type checker's resolved
        // type (L-001 single typed truth), then fall back to the unsuffixed
        // default I64. Defaulting to i32 here made a bare literal receiver emit
        // e.g. `sub i32 0, 5` for `(-5)` while its method (`.abs()`, via
        // infer_expr_type) ran the value in i64 — a width-mismatch K001. This
        // keeps literal *emission* consistent with the checker, HIR, and
        // infer_expr_type.
        if (auto tc_type = env_.get_expr_type(&lit)) {
            if (tc_type->is<types::PrimitiveType>()) {
                auto kind = tc_type->as<types::PrimitiveType>().kind;
                switch (kind) {
                case types::PrimitiveKind::I8:
                case types::PrimitiveKind::U8:
                    last_expr_type_ = "i8";
                    last_expr_is_unsigned_ = (kind == types::PrimitiveKind::U8);
                    return std::to_string(val);
                case types::PrimitiveKind::I16:
                case types::PrimitiveKind::U16:
                    last_expr_type_ = "i16";
                    last_expr_is_unsigned_ = (kind == types::PrimitiveKind::U16);
                    return std::to_string(val);
                case types::PrimitiveKind::I32:
                case types::PrimitiveKind::U32:
                    last_expr_type_ = "i32";
                    last_expr_is_unsigned_ = (kind == types::PrimitiveKind::U32);
                    return std::to_string(val);
                case types::PrimitiveKind::I64:
                case types::PrimitiveKind::U64:
                case types::PrimitiveKind::I128:
                case types::PrimitiveKind::U128:
                    last_expr_type_ = "i64";
                    last_expr_is_unsigned_ = (kind == types::PrimitiveKind::U64 ||
                                              kind == types::PrimitiveKind::U128);
                    return std::to_string(val);
                default:
                    break;
                }
            }
        }
        // No checker entry reachable from the codegen env (e.g. library code
        // checked in a separate query). Fall back to the value-magnitude rule:
        // values within signed i32 range stay i32, larger values use i64. This
        // preserves the historical emission width for library literals (whose
        // surrounding i32 contexts the codegen relies on) while the checker
        // consult above pins the L-001 default for reachable (user) code.
        constexpr uint64_t MAX_I32 = 2147483647ULL; // 2^31 - 1
        last_expr_type_ = (val > MAX_I32) ? "i64" : "i32";
        return std::to_string(val);
    }
    case lexer::TokenKind::FloatLiteral: {
        const auto& float_val = lit.token.float_value();
        // LLVM requires float literals to be in double format.
        // The suffix is handled by the type checker which determines the variable type.
        // The store code in llvm_ir_gen_stmt.cpp handles fptrunc conversion when
        // storing a double value to a float variable (var_type == "float" && last_expr_type_ ==
        // "double").
        last_expr_type_ = "double";
        // Use full precision for double literals (17 significant digits for IEEE 754)
        // std::to_string only gives 6 digits which causes precision loss
        std::ostringstream oss;
        oss << std::setprecision(17) << float_val.value;
        std::string result = oss.str();
        // LLVM requires a decimal point to recognize float literals
        // e.g., "0" must become "0.0", not just "0"
        if (result.find('.') == std::string::npos && result.find('e') == std::string::npos &&
            result.find('E') == std::string::npos) {
            result += ".0";
        }
        return result;
    }
    case lexer::TokenKind::BoolLiteral:
        last_expr_type_ = "i1";
        last_expr_is_unsigned_ = true; // Bool is unsigned (0 or 1), use zext not sext
        return lit.token.bool_value() ? "1" : "0";
    case lexer::TokenKind::StringLiteral: {
        std::string str_val = std::string(lit.token.string_value().value);
        std::string const_name = add_string_literal(str_val);
        last_expr_type_ = "ptr";
        return const_name;
    }
    case lexer::TokenKind::CharLiteral: {
        // Char literals are stored as i32 (Unicode code point)
        last_expr_type_ = "i32";
        return std::to_string(lit.token.char_value().value);
    }
    case lexer::TokenKind::NullLiteral:
        // null is a pointer type with value null
        last_expr_type_ = "ptr";
        return "null";
    default:
        last_expr_type_ = "i32";
        return "0";
    }
}

auto LLVMIRGen::gen_ident(const parser::IdentExpr& ident) -> std::string {
    // Check global constants first
    auto const_it = global_constants_.find(ident.name);
    if (const_it != global_constants_.end()) {
        // String constants are stored with "STR:" prefix — emit as string literal
        if (const_it->second.value.rfind("STR:", 0) == 0) {
            std::string str_val = const_it->second.value.substr(4);
            std::string const_name = add_string_literal(str_val);
            last_expr_type_ = "ptr";
            return const_name;
        }
        last_expr_type_ = const_it->second.llvm_type;
        return const_it->second.value;
    }

    // Check imported constants (from "use module::CONSTANT")
    auto import_path = env_.resolve_imported_symbol(ident.name);
    if (import_path) {
        auto pos = import_path->rfind("::");
        if (pos != std::string::npos) {
            std::string module_path = import_path->substr(0, pos);
            std::string symbol_name = import_path->substr(pos + 2);
            auto module = env_.get_module(module_path);
            if (module) {
                auto const_it2 = module->constants.find(symbol_name);
                if (const_it2 != module->constants.end()) {
                    if (const_it2->second.tml_type == "Str") {
                        // String constants need to be emitted as global string literals
                        std::string const_name = add_string_literal(const_it2->second.value);
                        last_expr_type_ = "ptr";
                        return const_name;
                    }
                    // Use the stored type, mapped to LLVM type
                    last_expr_type_ = llvm_type_name(const_it2->second.tml_type);
                    return const_it2->second.value;
                }
            }
        }
    }

    auto it = locals_.find(ident.name);
    // Fallback: get_param_name() in func.cpp/impl.cpp renames parameters that
    // conflict with LLVM basic block labels (entry, return, end, loop, etc.)
    // to "p_<name>". When the body references the original name, we must find
    // the renamed version.
    if (it == locals_.end()) {
        const auto& n = ident.name;
        if (n == "entry" || n == "return" || n == "then" || n == "else" || n == "end" ||
            n == "loop" || n == "body" || n == "cleanup") {
            it = locals_.find("p_" + n);
        }
    }
    if (it != locals_.end()) {
        const VarInfo& var = it->second;
        last_expr_type_ = var.type;
        // Check if semantic type is unsigned
        last_expr_is_unsigned_ = false;
        if (var.semantic_type) {
            if (auto* prim = std::get_if<types::PrimitiveType>(&var.semantic_type->kind)) {
                // Bool is treated as unsigned (0 or 1) for extension purposes
                last_expr_is_unsigned_ = prim->kind == types::PrimitiveKind::Bool ||
                                         prim->kind == types::PrimitiveKind::U8 ||
                                         prim->kind == types::PrimitiveKind::U16 ||
                                         prim->kind == types::PrimitiveKind::U32 ||
                                         prim->kind == types::PrimitiveKind::U64 ||
                                         prim->kind == types::PrimitiveKind::U128;
            }
        }
        // Check if it's an alloca (starts with %t and has digit after) that needs loading
        // Also check is_ptr_to_value for cases like 'mut this' on primitives
        // This includes ptr types - we load the pointer value from the alloca
        if ((var.reg[0] == '%' && var.reg[1] == 't' && var.reg.length() > 2 &&
             std::isdigit(var.reg[2])) ||
            var.is_ptr_to_value) {
            std::string reg = fresh_reg();
            emit_line("  " + reg + " = load " + var.type + ", ptr " + var.reg);

            // For `ref` / `mut ref` <primitive> parameters, the first load gets us the
            // pointer. We need a second load to dereference and get the actual primitive
            // value. e.g., `count: mut ref I64` → alloca holds ptr, ptr points to i64.
            //   load ptr, ptr %alloca  → pointer to the i64
            //   load i64, ptr %ptr     → the actual i64 value
            //
            // An IMMUTABLE `ref` derefs only when the consumer opts in via
            // `deref_ref_in_value_context_` (phase27d). Reading `n` as a binary
            // operand (e.g. `n < 100`, `n * 2` where `n: ref I64`) must load the
            // pointee to match the type checker's binary-operator auto-deref
            // (check_binary/deref_ref in types/checker/expr_ops.cpp).
            //
            // The opt-in is required because, unlike `mut ref`, a bare `ref` local
            // is routinely passed straight through to another `ref` parameter — e.g.
            // PartialEq's default `ne(this, other: ref Self) = not this.eq(other)`.
            // Those call sites want the POINTER, and the method-call argument path
            // has no `local_is_ref` bypass (only call_user.cpp's free-function path
            // does), so an unconditional deref there emits a bogus `inttoptr` for
            // integers and invalid IR for floats.
            if (var.type == "ptr" && var.semantic_type && var.semantic_type->is<types::RefType>() &&
                !suppress_mut_ref_auto_deref_) {
                const auto& ref = var.semantic_type->as<types::RefType>();
                if ((ref.is_mut || deref_ref_in_value_context_) && ref.inner) {
                    std::string inner_type = llvm_type_from_semantic(ref.inner);
                    // Only dereference for primitive types (i8, i16, i32, i64, float, etc.)
                    // Struct/enum refs should stay as ptr (used for GEP field access).
                    // Also exclude naked struct types like "{ ptr, i64 }" (fat pointers/slices).
                    if (!inner_type.empty() && inner_type[0] != '%' && inner_type[0] != '{' &&
                        inner_type != "ptr" && inner_type != "void") {
                        std::string deref_reg = fresh_reg();
                        emit_line("  " + deref_reg + " = load " + inner_type + ", ptr " + reg);
                        last_expr_type_ = inner_type;
                        return deref_reg;
                    }
                }
            }

            return reg;
        }
        return var.reg;
    }

    // Check if it's a function reference (first-class function)
    auto func_it = functions_.find(ident.name);

    // If not found by bare name, try qualifying with current_module_name_ (:: separated).
    // This handles intra-module function references like `app_conn_handler as *Unit`
    // inside library modules where functions are registered with qualified names
    // (e.g., "std::http::app::app_conn_handler") but not bare names.
    if (func_it == functions_.end() && !current_module_name_.empty() &&
        ident.name.find("::") == std::string::npos) {
        std::string qualified = current_module_name_ + "::" + ident.name;
        func_it = functions_.find(qualified);
    }

    // Also try current_module_prefix_ (underscore-separated) converted to :: format.
    // This handles cases where the module name format differs.
    if (func_it == functions_.end() && !current_module_prefix_.empty() &&
        ident.name.find("::") == std::string::npos) {
        std::string module_path = current_module_prefix_;
        size_t pos = 0;
        while ((pos = module_path.find("_", pos)) != std::string::npos) {
            module_path.replace(pos, 1, "::");
            pos += 2;
        }
        std::string qualified = module_path + "::" + ident.name;
        func_it = functions_.find(qualified);
    }

    if (func_it != functions_.end()) {
        const FuncInfo& func = func_it->second;
        last_expr_type_ = "ptr"; // Function pointers are ptr type in LLVM
        return func.llvm_name;   // Return @tml_funcname
    }

    // Check if it's an enum unit variant (variant without payload)
    // First check pending generic enums (locally defined generic enums)
    for (const auto& [enum_name, enum_decl] : pending_generic_enums_) {
        for (size_t variant_idx = 0; variant_idx < enum_decl->variants.size(); ++variant_idx) {
            const auto& variant = enum_decl->variants[variant_idx];
            // Unit variant: no tuple_fields or struct_fields
            bool is_unit = (!variant.tuple_fields.has_value() || variant.tuple_fields->empty()) &&
                           (!variant.struct_fields.has_value() || variant.struct_fields->empty());

            if (variant.name == ident.name && is_unit) {
                // Found unit variant - create enum value with just the tag
                std::string enum_type;

                // Use expected_enum_type_ if available (set by caller like generic function call)
                if (!expected_enum_type_.empty()) {
                    enum_type = expected_enum_type_;
                }
                // Or try to infer from function return type
                else if (!current_ret_type_.empty()) {
                    // Nullable Maybe optimization: ret type is bare "ptr"
                    if (current_ret_type_ == "ptr" && enum_name == "Maybe") {
                        enum_type = "ptr";
                    } else {
                        std::string prefix = "%struct." + enum_name + "__";
                        if (current_ret_type_.starts_with(prefix)) {
                            enum_type = current_ret_type_;
                        }
                        // If current_ret_type_ is a composite (e.g. tuple like "{ i64,
                        // %struct.Maybe__I64 }"), extract just the %struct.EnumName__*
                        // substring
                        else {
                            auto pos = current_ret_type_.find(prefix);
                            if (pos != std::string::npos) {
                                auto end =
                                    current_ret_type_.find_first_of(",} ", pos + prefix.size());
                                if (end == std::string::npos)
                                    end = current_ret_type_.size();
                                enum_type = current_ret_type_.substr(pos, end - pos);
                            }
                        }
                    }
                }
                // Inside inline closure evaluation: check closure_return_type_
                else if (!closure_return_type_.empty()) {
                    std::string prefix = "%struct." + enum_name + "__";
                    if (closure_return_type_.starts_with(prefix)) {
                        enum_type = closure_return_type_;
                    } else {
                        auto pos = closure_return_type_.find(prefix);
                        if (pos != std::string::npos) {
                            auto end =
                                closure_return_type_.find_first_of(",} ", pos + prefix.size());
                            if (end == std::string::npos)
                                end = closure_return_type_.size();
                            enum_type = closure_return_type_.substr(pos, end - pos);
                        }
                    }
                }
                // Try to use current type substitutions (e.g., when inside generic impl method)
                // This handles cases like `Ready { value: Nothing }` inside Ready[I64]::exhausted()
                else if (!current_type_subs_.empty() && !enum_decl->generics.empty()) {
                    std::vector<types::TypePtr> type_args;
                    bool all_resolved = true;
                    for (const auto& gp : enum_decl->generics) {
                        auto sub_it = current_type_subs_.find(gp.name);
                        if (sub_it != current_type_subs_.end() && sub_it->second) {
                            type_args.push_back(sub_it->second);
                        } else {
                            all_resolved = false;
                            break;
                        }
                    }
                    if (all_resolved && !type_args.empty()) {
                        std::string mangled = require_enum_instantiation(enum_name, type_args);
                        enum_type = "%struct." + mangled;
                    }
                }

                // If we still don't have a type, try to extract from current_impl_type_
                // e.g., inside Ready__I64 impl, use I64 as the type parameter
                if (enum_type.empty() && !current_impl_type_.empty()) {
                    // Look for __TypeName suffix in current_impl_type_
                    auto sep_pos = current_impl_type_.find("__");
                    if (sep_pos != std::string::npos) {
                        std::string type_suffix = current_impl_type_.substr(sep_pos + 2);
                        types::TypePtr type_arg = nullptr;

                        // Map suffix to type
                        if (type_suffix == "I32")
                            type_arg = types::make_i32();
                        else if (type_suffix == "I64")
                            type_arg = types::make_i64();
                        else if (type_suffix == "Bool")
                            type_arg = types::make_bool();
                        else if (type_suffix == "Str")
                            type_arg = types::make_str();
                        else if (type_suffix == "F32")
                            type_arg = types::make_primitive(types::PrimitiveKind::F32);
                        else if (type_suffix == "F64")
                            type_arg = types::make_f64();
                        else if (type_suffix == "Unit")
                            type_arg = types::make_unit();

                        if (type_arg) {
                            std::vector<types::TypePtr> args = {type_arg};
                            std::string mangled = require_enum_instantiation(enum_name, args);
                            enum_type = "%struct." + mangled;
                        }
                    }
                }

                // Default to I32 as the type parameter if still no type
                if (enum_type.empty()) {
                    std::vector<types::TypePtr> default_args = {types::make_i32()};
                    std::string mangled = require_enum_instantiation(enum_name, default_args);
                    enum_type = "%struct." + mangled;
                }

                // Nullable pointer optimization: Nothing → null
                // ONLY apply for Maybe, not for other enums
                if (enum_type == "ptr" && enum_name == "Maybe") {
                    last_expr_type_ = "ptr";
                    return "null";
                }

                std::string result = fresh_reg();
                std::string enum_val = fresh_reg();

                // Create enum value on stack
                emit_line("  " + enum_val + " = alloca " + enum_type + ", align 8");

                // Set tag
                std::string tag_ptr = fresh_reg();
                emit_line("  " + tag_ptr + " = getelementptr inbounds " + enum_type + ", ptr " +
                          enum_val + ", i32 0, i32 0");
                emit_line("  store " + enum_tag_llvm_type(enum_type) + " " +
                          std::to_string(variant_idx) + ", ptr " + tag_ptr);

                // No payload to set

                // Load the complete enum value
                emit_line("  " + result + " = load " + enum_type + ", ptr " + enum_val);
                last_expr_type_ = enum_type;
                return result;
            }
        }
    }

    // Also check local enums (non-generic)
    for (const auto& [enum_name, enum_def] : env_.all_enums()) {
        for (size_t variant_idx = 0; variant_idx < enum_def.variants.size(); ++variant_idx) {
            const auto& [variant_name, payload_types] = enum_def.variants[variant_idx];

            if (variant_name == ident.name && payload_types.empty()) {
                // Found unit variant - create enum value with just the tag
                std::string enum_type = "%struct." + enum_name;

                // For generic enums, try to infer the correct mangled type from context
                // Use expected_enum_type_ first if available
                if (!expected_enum_type_.empty()) {
                    enum_type = expected_enum_type_;
                }
                // Or try to infer from function return type
                else if (!enum_def.type_params.empty() && !current_ret_type_.empty()) {
                    // Nullable Maybe: ret type is bare ptr
                    if (current_ret_type_ == "ptr" && enum_name == "Maybe") {
                        enum_type = "ptr";
                    } else {
                        std::string prefix = "%struct." + enum_name + "__";
                        if (current_ret_type_.starts_with(prefix)) {
                            enum_type = current_ret_type_;
                        }
                        // If current_ret_type_ is a composite, extract %struct.EnumName__*
                        else {
                            auto pos = current_ret_type_.find(prefix);
                            if (pos != std::string::npos) {
                                auto end =
                                    current_ret_type_.find_first_of(",} ", pos + prefix.size());
                                if (end == std::string::npos)
                                    end = current_ret_type_.size();
                                enum_type = current_ret_type_.substr(pos, end - pos);
                            }
                        }
                    }
                }
                // Inside inline closure evaluation: check closure_return_type_
                else if (!enum_def.type_params.empty() && !closure_return_type_.empty()) {
                    std::string prefix = "%struct." + enum_name + "__";
                    if (closure_return_type_.starts_with(prefix)) {
                        enum_type = closure_return_type_;
                    } else {
                        auto pos = closure_return_type_.find(prefix);
                        if (pos != std::string::npos) {
                            auto end =
                                closure_return_type_.find_first_of(",} ", pos + prefix.size());
                            if (end == std::string::npos)
                                end = closure_return_type_.size();
                            enum_type = closure_return_type_.substr(pos, end - pos);
                        }
                    }
                }
                // Try to use current type substitutions (e.g., when inside generic impl method)
                if (enum_type == "%struct." + enum_name && !enum_def.type_params.empty() &&
                    !current_type_subs_.empty()) {
                    std::vector<types::TypePtr> type_args;
                    bool all_resolved = true;
                    for (const auto& param_name : enum_def.type_params) {
                        auto sub_it = current_type_subs_.find(param_name);
                        if (sub_it != current_type_subs_.end() && sub_it->second) {
                            type_args.push_back(sub_it->second);
                        } else {
                            all_resolved = false;
                            break;
                        }
                    }
                    if (all_resolved && !type_args.empty()) {
                        std::string mangled = require_enum_instantiation(enum_name, type_args);
                        enum_type = "%struct." + mangled;
                    }
                }
                // Nullable pointer optimization: Nothing → null
                // ONLY apply for Maybe, not for other enums
                if (enum_type == "ptr" && enum_name == "Maybe") {
                    last_expr_type_ = "ptr";
                    return "null";
                }

                std::string result = fresh_reg();
                std::string enum_val = fresh_reg();

                // Create enum value on stack
                emit_line("  " + enum_val + " = alloca " + enum_type + ", align 8");

                // Set tag
                std::string tag_ptr = fresh_reg();
                emit_line("  " + tag_ptr + " = getelementptr inbounds " + enum_type + ", ptr " +
                          enum_val + ", i32 0, i32 0");
                emit_line("  store " + enum_tag_llvm_type(enum_type) + " " +
                          std::to_string(variant_idx) + ", ptr " + tag_ptr);

                // No payload to set

                // Load the complete enum value
                emit_line("  " + result + " = load " + enum_type + ", ptr " + enum_val);
                last_expr_type_ = enum_type;
                return result;
            }
        }
    }

    // Also check module enums for variants
    for (const auto& [mod_path, mod] : env_.get_all_modules()) {
        for (const auto& [enum_name, enum_def] : mod.enums) {
            for (size_t variant_idx = 0; variant_idx < enum_def.variants.size(); ++variant_idx) {
                const auto& [variant_name, payload_types] = enum_def.variants[variant_idx];

                if (variant_name == ident.name && payload_types.empty()) {
                    // Found unit variant in module - create enum value with just the tag
                    std::string enum_type = "%struct." + enum_name;

                    // For generic enums, use expected_enum_type_ first if available
                    if (!expected_enum_type_.empty()) {
                        enum_type = expected_enum_type_;
                    }
                    // Or try to infer from function return type
                    else if (!enum_def.type_params.empty() && !current_ret_type_.empty()) {
                        // Nullable Maybe: ret type is bare ptr
                        if (current_ret_type_ == "ptr" && enum_name == "Maybe") {
                            enum_type = "ptr";
                        } else {
                            std::string prefix = "%struct." + enum_name + "__";
                            if (current_ret_type_.starts_with(prefix) ||
                                current_ret_type_.find(enum_name + "__") != std::string::npos) {
                                enum_type = current_ret_type_;
                            }
                        }
                    }
                    // Inside inline closure evaluation: check closure_return_type_
                    else if (!enum_def.type_params.empty() && !closure_return_type_.empty()) {
                        std::string prefix = "%struct." + enum_name + "__";
                        if (closure_return_type_.starts_with(prefix) ||
                            closure_return_type_.find(enum_name + "__") != std::string::npos) {
                            enum_type = closure_return_type_;
                        }
                    }
                    // Try to use current type substitutions (e.g., when inside generic impl method)
                    // This handles cases like `Ready { value: Nothing }` inside
                    // Ready[T]::exhausted()
                    if (enum_type == "%struct." + enum_name && !enum_def.type_params.empty() &&
                        !current_type_subs_.empty()) {
                        std::vector<types::TypePtr> type_args;
                        bool all_resolved = true;
                        for (const auto& param_name : enum_def.type_params) {
                            auto sub_it = current_type_subs_.find(param_name);
                            if (sub_it != current_type_subs_.end() && sub_it->second) {
                                type_args.push_back(sub_it->second);
                            } else {
                                all_resolved = false;
                                break;
                            }
                        }
                        if (all_resolved && !type_args.empty()) {
                            std::string mangled = require_enum_instantiation(enum_name, type_args);
                            enum_type = "%struct." + mangled;
                        }
                    }
                    // Nullable pointer optimization: Nothing → null
                    // ONLY apply for Maybe, not for other enums
                    if (enum_type == "ptr" && enum_name == "Maybe") {
                        last_expr_type_ = "ptr";
                        return "null";
                    }

                    std::string result = fresh_reg();
                    std::string enum_val = fresh_reg();

                    // Create enum value on stack
                    emit_line("  " + enum_val + " = alloca " + enum_type + ", align 8");

                    // Set tag
                    std::string tag_ptr = fresh_reg();
                    emit_line("  " + tag_ptr + " = getelementptr inbounds " + enum_type + ", ptr " +
                              enum_val + ", i32 0, i32 0");
                    emit_line("  store " + enum_tag_llvm_type(enum_type) + " " +
                          std::to_string(variant_idx) + ", ptr " + tag_ptr);

                    // No payload to set

                    // Load the complete enum value
                    emit_line("  " + result + " = load " + enum_type + ", ptr " + enum_val);
                    last_expr_type_ = enum_type;
                    return result;
                }
            }
        }
    }

    // Check if it's a const generic parameter (e.g., N in ArrayIter[T, const N: I64])
    auto const_gen_it = current_const_generic_values_.find(ident.name);
    if (const_gen_it != current_const_generic_values_.end()) {
        last_expr_type_ = "i64";
        return std::to_string(const_gen_it->second);
    }

    // Also try current_type_subs_ for const generic params
    auto type_sub_it = current_type_subs_.find(ident.name);
    if (type_sub_it != current_type_subs_.end() && type_sub_it->second &&
        type_sub_it->second->is<types::ConstGenericType>()) {
        const auto& cgt = type_sub_it->second->as<types::ConstGenericType>();
        if (cgt.resolved_value.has_value()) {
            last_expr_type_ = "i64";
            return std::to_string(*cgt.resolved_value);
        }
    }

    // Check type_subs for any type that looks numeric (handles NamedType{"3"} case)
    if (type_sub_it != current_type_subs_.end() && type_sub_it->second) {
        const auto& ts = type_sub_it->second;
        // NamedType with numeric name (e.g., NamedType{"3"}) — treat as const generic
        if (ts->is<types::NamedType>()) {
            const auto& named = ts->as<types::NamedType>();
            if (!named.name.empty() && std::isdigit(named.name[0])) {
                try {
                    int64_t val = std::stoll(named.name);
                    last_expr_type_ = "i64";
                    return std::to_string(val);
                } catch (...) {}
            }
        }
    }

    std::string diag = "Unknown variable: " + ident.name + " [const_gen_vals={";
    for (const auto& [k, v] : current_const_generic_values_) {
        diag += k + "=" + std::to_string(v) + ",";
    }
    diag += "} type_subs={";
    for (const auto& [k, v] : current_type_subs_) {
        diag += k + "=" + (v ? types::type_to_string(v) : "null") + ",";
    }
    diag += "}]";
    report_error(diag, ident.span, "C004");
    last_expr_type_ = "i32";
    return "0";
}

auto LLVMIRGen::gen_lowlevel(const parser::LowlevelExpr& lowlevel) -> std::string {
    // Lowlevel blocks are generated like regular blocks
    // but without borrow checking (which is handled at type check level)
    std::string result = "void";

    // Generate each statement
    for (const auto& stmt : lowlevel.stmts) {
        gen_stmt(*stmt);
    }

    // Generate trailing expression if present
    if (lowlevel.expr) {
        result = gen_expr(**lowlevel.expr);
    }

    return result;
}

auto LLVMIRGen::gen_interp_string(const parser::InterpolatedStringExpr& interp) -> std::string {
    // Generate code for interpolated string: "Hello {name}!"
    // Strategy: Convert each segment to a string, then concatenate them all
    // using str_concat

    if (interp.segments.empty()) {
        // Empty string
        std::string const_name = add_string_literal("");
        last_expr_type_ = "ptr";
        return const_name;
    }

    std::vector<std::string> segment_strs;

    for (const auto& segment : interp.segments) {
        if (std::holds_alternative<std::string>(segment.content)) {
            // Literal text segment - add as string constant
            const std::string& text = std::get<std::string>(segment.content);
            std::string const_name = add_string_literal(text);
            segment_strs.push_back(const_name);
        } else {
            // Expression segment - evaluate and convert to string if needed
            const auto& expr_ptr = std::get<parser::ExprPtr>(segment.content);
            std::string expr_val = gen_expr(*expr_ptr);
            std::string expr_type = last_expr_type_;

            // If the expression is already a string (ptr), use it directly
            // Otherwise, convert it to string using appropriate runtime function
            if (expr_type == "ptr") {
                segment_strs.push_back(expr_val);
            } else if (expr_type == "i8" || expr_type == "i16" || expr_type == "i32" ||
                       expr_type == "i64") {
                // Phase 45: Use TML Display behavior dispatch per type
                std::string tml_type;
                if (expr_type == "i8") {
                    tml_type = last_expr_is_unsigned_ ? "U8" : "I8";
                } else if (expr_type == "i16") {
                    tml_type = last_expr_is_unsigned_ ? "U16" : "I16";
                } else if (expr_type == "i32") {
                    tml_type = last_expr_is_unsigned_ ? "U32" : "I32";
                } else {
                    tml_type = last_expr_is_unsigned_ ? "U64" : "I64";
                }
                std::string func = "@" + mangle_impl_method(tml_type, "to_string");
                std::string str_result = fresh_reg();
                emit_line("  " + str_result + " = call ptr " + func + "(" + expr_type + " " +
                          expr_val + ")");
                segment_strs.push_back(str_result);
            } else if (expr_type == "double" || expr_type == "float") {
                // Phase 45: Use TML Display behavior dispatch
                std::string str_result = fresh_reg();
                if (expr_type == "float") {
                    std::string func = "@" + mangle_impl_method("F32", "to_string");
                    emit_line("  " + str_result + " = call ptr " + func + "(float " + expr_val +
                              ")");
                } else {
                    std::string func = "@" + mangle_impl_method("F64", "to_string");
                    emit_line("  " + str_result + " = call ptr " + func + "(double " + expr_val +
                              ")");
                }
                segment_strs.push_back(str_result);
            } else if (expr_type == "i1") {
                // Convert bool to string
                std::string str_result = fresh_reg();
                emit_line("  " + str_result + " = select i1 " + expr_val +
                          ", ptr @.str.true, ptr @.str.false");
                segment_strs.push_back(str_result);
            } else {
                // For unknown types, use the value as-is (assume it's a string ptr)
                segment_strs.push_back(expr_val);
            }
        }
    }

    // Concatenate all segments using str_concat
    if (segment_strs.size() == 1) {
        last_expr_type_ = "ptr";
        return segment_strs[0];
    }

    std::string result = segment_strs[0];
    for (size_t i = 1; i < segment_strs.size(); ++i) {
        std::string old_result = result;
        std::string new_result = fresh_reg();
        emit_line("  " + new_result + " = call ptr @str_concat_opt(ptr " + result + ", ptr " +
                  segment_strs[i] + ")");
        // Free the previous intermediate (old concat result or conversion temp).
        // Only free heap-allocated temps (registers starting with '%'), not
        // static string constants (globals starting with '@').
        if (!old_result.empty() && old_result[0] == '%') {
            emit_line("  call void @tml_str_free(ptr " + old_result + ")");
        }
        // Free segment conversion results (e.g., I32_to_string) after consumption.
        if (!segment_strs[i].empty() && segment_strs[i][0] == '%') {
            emit_line("  call void @tml_str_free(ptr " + segment_strs[i] + ")");
        }
        result = new_result;
    }

    last_expr_type_ = "ptr";
    return result;
}

auto LLVMIRGen::gen_template_literal(const parser::TemplateLiteralExpr& tpl) -> std::string {
    // Generate code for template literal: `Hello {name}!`
    // Strategy: Create a Text object via TML methods and build it by pushing string segments
    // This produces Text type instead of Str
    //
    // Uses TML-dispatched methods:
    //   Text::new() -> %struct.Text
    //   Text::from(ptr) -> %struct.Text
    //   Text::push_str(ptr %text_alloca, ptr %str) -> void
    std::string text_new_fn = "@" + mangle_impl_method("Text", "new");
    std::string text_from_fn = "@" + mangle_impl_method("Text", "from");
    std::string text_push_str_fn = "@" + mangle_impl_method("Text", "push_str");

    // Allocate stack space for the Text struct (needed for push_str calls)
    std::string text_alloca = fresh_reg();
    emit_line("  " + text_alloca + " = alloca %struct.Text");

    if (tpl.segments.empty()) {
        // Empty template literal - create empty Text
        std::string text_val = fresh_reg();
        emit_line("  " + text_val + " = call %struct.Text " + text_new_fn + "()");
        emit_line("  store %struct.Text " + text_val + ", ptr " + text_alloca);
        std::string result = fresh_reg();
        emit_line("  " + result + " = load %struct.Text, ptr " + text_alloca);
        last_expr_type_ = "%struct.Text";
        return result;
    }

    // Helper lambda to convert expression to string pointer
    auto convert_expr_to_str = [this](const parser::ExprPtr& expr_ptr) -> std::string {
        std::string expr_val = gen_expr(*expr_ptr);
        std::string expr_type = last_expr_type_;

        // If the expression is already a string (ptr), use it directly
        if (expr_type == "ptr") {
            return expr_val;
        } else if (expr_type == "i8" || expr_type == "i16" || expr_type == "i32" ||
                   expr_type == "i64") {
            // Phase 45: Use TML Display behavior dispatch per type
            std::string tml_type;
            if (expr_type == "i8") {
                tml_type = last_expr_is_unsigned_ ? "U8" : "I8";
            } else if (expr_type == "i16") {
                tml_type = last_expr_is_unsigned_ ? "U16" : "I16";
            } else if (expr_type == "i32") {
                tml_type = last_expr_is_unsigned_ ? "U32" : "I32";
            } else {
                tml_type = last_expr_is_unsigned_ ? "U64" : "I64";
            }
            std::string func = "@" + mangle_impl_method(tml_type, "to_string");
            std::string str_result = fresh_reg();
            emit_line("  " + str_result + " = call ptr " + func + "(" + expr_type + " " + expr_val +
                      ")");
            return str_result;
        } else if (expr_type == "double" || expr_type == "float") {
            // Phase 45: Use TML Display behavior dispatch
            std::string str_result = fresh_reg();
            if (expr_type == "float") {
                std::string func = "@" + mangle_impl_method("F32", "to_string");
                emit_line("  " + str_result + " = call ptr " + func + "(float " + expr_val + ")");
            } else {
                std::string func = "@" + mangle_impl_method("F64", "to_string");
                emit_line("  " + str_result + " = call ptr " + func + "(double " + expr_val + ")");
            }
            return str_result;
        } else if (expr_type == "i1") {
            // Convert bool to string
            std::string str_result = fresh_reg();
            emit_line("  " + str_result + " = select i1 " + expr_val +
                      ", ptr @.str.true, ptr @.str.false");
            return str_result;
        } else {
            // For unknown types, use the value as-is (assume it's a string ptr)
            return expr_val;
        }
    };

    // Create Text from first segment via TML Text::from()
    size_t start_idx = 0;

    const auto& first_segment = tpl.segments[0];
    if (std::holds_alternative<std::string>(first_segment.content)) {
        // First segment is literal text - create Text from it
        const std::string& text = std::get<std::string>(first_segment.content);
        std::string const_name = add_string_literal(text);
        std::string text_val = fresh_reg();
        emit_line("  " + text_val + " = call %struct.Text " + text_from_fn + "(ptr " + const_name +
                  ")");
        emit_line("  store %struct.Text " + text_val + ", ptr " + text_alloca);
        start_idx = 1;
    } else {
        // First segment is expression - convert to string and create Text from it
        const auto& expr_ptr = std::get<parser::ExprPtr>(first_segment.content);
        std::string str_val = convert_expr_to_str(expr_ptr);
        std::string text_val = fresh_reg();
        emit_line("  " + text_val + " = call %struct.Text " + text_from_fn + "(ptr " + str_val +
                  ")");
        emit_line("  store %struct.Text " + text_val + ", ptr " + text_alloca);
        start_idx = 1;
    }

    // Append remaining segments using TML Text::push_str()
    for (size_t i = start_idx; i < tpl.segments.size(); ++i) {
        const auto& segment = tpl.segments[i];
        if (std::holds_alternative<std::string>(segment.content)) {
            // Literal text segment
            const std::string& text = std::get<std::string>(segment.content);
            std::string const_name = add_string_literal(text);
            emit_line("  call void " + text_push_str_fn + "(ptr " + text_alloca + ", ptr " +
                      const_name + ")");
        } else {
            // Expression segment
            const auto& expr_ptr = std::get<parser::ExprPtr>(segment.content);
            std::string str_val = convert_expr_to_str(expr_ptr);
            emit_line("  call void " + text_push_str_fn + "(ptr " + text_alloca + ", ptr " +
                      str_val + ")");
        }
    }

    // Load the final Text struct from the alloca
    std::string struct_result = fresh_reg();
    emit_line("  " + struct_result + " = load %struct.Text, ptr " + text_alloca);

    last_expr_type_ = "%struct.Text";
    return struct_result;
}

} // namespace tml::codegen
