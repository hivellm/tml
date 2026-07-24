TML_MODULE("compiler")

//! # HIR Builder - Expression Lowering
//!
//! This file implements expression lowering from AST to HIR.
//!
//! ## Overview
//!
//! Expression lowering transforms parser AST expressions into HIR expressions.
//! This process involves:
//!
//! - **Type inference**: Determining expression types from context
//! - **Desugaring**: Converting syntactic sugar to explicit forms
//! - **Name resolution**: Linking identifiers to their declarations
//!
//! ## Expression Categories
//!
//! | Category     | AST Types                  | HIR Types             |
//! |--------------|----------------------------|-----------------------|
//! | Atoms        | Literal, Ident, Path       | Literal, Var, Enum    |
//! | Operations   | Binary, Unary, Cast        | Binary, Unary, Cast   |
//! | Access       | Call, Method, Field, Index | Call, Method, Field   |
//! | Constructors | Tuple, Array, Struct       | Tuple, Array, Struct  |
//! | Control      | If, When, Loop, For, While | If, When, Loop, For   |
//! | Jumps        | Return, Break, Continue    | Return, Break, Continue|
//! | Special      | Closure, Try, Await, Range | Closure, Try, Await   |
//!
//! ## Key Transformations
//!
//! - `for` loops are desugared to iterator protocol calls
//! - Ternary `a ? b : c` becomes `if a { b } else { c }`
//! - `if let` becomes `when` with two arms
//! - Range `a..b` becomes `Range { start: a, end: b }`
//! - `?` operator becomes explicit error propagation
//!
//! ## See Also
//!
//! - `hir_builder.cpp` - Main builder implementation
//! - `hir_builder_stmt.cpp` - Statement lowering
//! - `hir_builder_pattern.cpp` - Pattern lowering

#include "hir/hir_builder.hpp"
#include "lexer/token.hpp"

#include <algorithm>

namespace tml::hir {

// ============================================================================
// Expression Lowering Dispatch
// ============================================================================
//
// Main entry point for expression lowering. Uses std::visit to dispatch
// to type-specific lowering functions based on the expression variant.
// Each expression type has its own lower_* function below.

auto HirBuilder::lower_expr(const parser::Expr& expr) -> HirExprPtr {
    return std::visit(
        [&](const auto& e) -> HirExprPtr {
            using T = std::decay_t<decltype(e)>;

            if constexpr (std::is_same_v<T, parser::LiteralExpr>) {
                return lower_literal(e);
            } else if constexpr (std::is_same_v<T, parser::IdentExpr>) {
                return lower_ident(e);
            } else if constexpr (std::is_same_v<T, parser::BinaryExpr>) {
                return lower_binary(e);
            } else if constexpr (std::is_same_v<T, parser::UnaryExpr>) {
                return lower_unary(e);
            } else if constexpr (std::is_same_v<T, parser::CallExpr>) {
                return lower_call(e);
            } else if constexpr (std::is_same_v<T, parser::MethodCallExpr>) {
                return lower_method_call(e);
            } else if constexpr (std::is_same_v<T, parser::FieldExpr>) {
                return lower_field(e);
            } else if constexpr (std::is_same_v<T, parser::IndexExpr>) {
                return lower_index(e);
            } else if constexpr (std::is_same_v<T, parser::TupleExpr>) {
                return lower_tuple(e);
            } else if constexpr (std::is_same_v<T, parser::ArrayExpr>) {
                return lower_array(e);
            } else if constexpr (std::is_same_v<T, parser::StructExpr>) {
                return lower_struct_expr(e);
            } else if constexpr (std::is_same_v<T, parser::IfExpr>) {
                return lower_if(e);
            } else if constexpr (std::is_same_v<T, parser::TernaryExpr>) {
                return lower_ternary(e);
            } else if constexpr (std::is_same_v<T, parser::IfLetExpr>) {
                return lower_if_let(e);
            } else if constexpr (std::is_same_v<T, parser::WhenExpr>) {
                return lower_when(e);
            } else if constexpr (std::is_same_v<T, parser::LoopExpr>) {
                return lower_loop(e);
            } else if constexpr (std::is_same_v<T, parser::WhileExpr>) {
                return lower_while(e);
            } else if constexpr (std::is_same_v<T, parser::ForExpr>) {
                return lower_for(e);
            } else if constexpr (std::is_same_v<T, parser::BlockExpr>) {
                return lower_block(e);
            } else if constexpr (std::is_same_v<T, parser::ReturnExpr>) {
                return lower_return(e);
            } else if constexpr (std::is_same_v<T, parser::BreakExpr>) {
                return lower_break(e);
            } else if constexpr (std::is_same_v<T, parser::ContinueExpr>) {
                return lower_continue(e);
            } else if constexpr (std::is_same_v<T, parser::ClosureExpr>) {
                return lower_closure(e);
            } else if constexpr (std::is_same_v<T, parser::RangeExpr>) {
                return lower_range(e);
            } else if constexpr (std::is_same_v<T, parser::CastExpr>) {
                return lower_cast(e);
            } else if constexpr (std::is_same_v<T, parser::TryExpr>) {
                return lower_try(e);
            } else if constexpr (std::is_same_v<T, parser::AwaitExpr>) {
                return lower_await(e);
            } else if constexpr (std::is_same_v<T, parser::PathExpr>) {
                return lower_path(e);
            } else if constexpr (std::is_same_v<T, parser::LowlevelExpr>) {
                return lower_lowlevel(e);
            } else if constexpr (std::is_same_v<T, parser::TemplateLiteralExpr>) {
                return lower_template_literal(e);
            } else if constexpr (std::is_same_v<T, parser::InterpolatedStringExpr>) {
                return lower_template_literal_segments(e.segments, expr.span);
            } else {
                // H001: Unsupported expression type in HIR lowering
                hir_error("Unsupported expression type in HIR lowering", expr.span, "H001");
                return make_hir_literal(fresh_id(), int64_t(0), types::make_unit(), expr.span);
            }
        },
        expr.kind);
}

// ============================================================================
// Literal Expressions
// ============================================================================
//
// Literals are compile-time constants. The type is determined by:
// - Explicit suffix: `42i64`, `3.14f32`
// - Default inference: integers default to I32, floats to F64
// - Context: string literals are Str, bool literals are Bool

auto HirBuilder::lower_literal(const parser::LiteralExpr& lit) -> HirExprPtr {
    HirId id = fresh_id();

    switch (lit.token.kind) {
    case lexer::TokenKind::IntLiteral: {
        if (std::holds_alternative<lexer::IntValue>(lit.token.value)) {
            auto int_val = std::get<lexer::IntValue>(lit.token.value);
            // Determine type from suffix, then from the type checker's
            // resolved-type map, else fall back to the L-001 default I64.
            //
            // The type checker is the single source of typed truth: every
            // literal (both the expected-type and no-expected-type paths)
            // records its resolved type in `expr_types_` (see
            // checker/expr.cpp). We consult that map first; the I64 fallback
            // only fires if the checker somehow left no entry, and it must
            // match the checker's own unsuffixed default (I64) so the two
            // stages can never disagree (phase0e). This also avoids emitting a
            // useless `sext i32 138 to i64` at the LLVM level for cases like
            // `i <= 138` where `i: I64`.
            HirType type = types::make_i64();
            if (!int_val.suffix.empty()) {
                const auto& suffix = int_val.suffix;
                if (suffix == "i8")
                    type = types::make_primitive(types::PrimitiveKind::I8);
                else if (suffix == "i16")
                    type = types::make_primitive(types::PrimitiveKind::I16);
                else if (suffix == "i32")
                    type = types::make_i32();
                else if (suffix == "i64")
                    type = types::make_i64();
                else if (suffix == "u8")
                    type = types::make_primitive(types::PrimitiveKind::U8);
                else if (suffix == "u16")
                    type = types::make_primitive(types::PrimitiveKind::U16);
                else if (suffix == "u32")
                    type = types::make_primitive(types::PrimitiveKind::U32);
                else if (suffix == "u64")
                    type = types::make_primitive(types::PrimitiveKind::U64);
            } else if (auto tc_type = type_env_.get_expr_type(&lit)) {
                // Only override the I32 default with a type the checker
                // actually resolved to a primitive integer — avoid trusting
                // type-variable or unresolved entries.
                if (tc_type->is<types::PrimitiveType>()) {
                    auto kind = tc_type->as<types::PrimitiveType>().kind;
                    switch (kind) {
                    case types::PrimitiveKind::I8:
                    case types::PrimitiveKind::I16:
                    case types::PrimitiveKind::I32:
                    case types::PrimitiveKind::I64:
                    case types::PrimitiveKind::I128:
                    case types::PrimitiveKind::U8:
                    case types::PrimitiveKind::U16:
                    case types::PrimitiveKind::U32:
                    case types::PrimitiveKind::U64:
                    case types::PrimitiveKind::U128:
                        type = tc_type;
                        break;
                    default:
                        break;
                    }
                }
            }
            return make_hir_literal(id, static_cast<int64_t>(int_val.value), type, lit.span);
        }
        break;
    }
    case lexer::TokenKind::FloatLiteral: {
        if (std::holds_alternative<lexer::FloatValue>(lit.token.value)) {
            auto float_val = std::get<lexer::FloatValue>(lit.token.value);
            HirType type = types::make_f64();
            if (float_val.suffix == "f32") {
                type = types::make_primitive(types::PrimitiveKind::F32);
            } else if (float_val.suffix.empty()) {
                // W3: same logic as IntLiteral above — consult the
                // type-checker's resolved-type map for unsuffixed floats.
                if (auto tc_type = type_env_.get_expr_type(&lit)) {
                    if (tc_type->is<types::PrimitiveType>()) {
                        auto kind = tc_type->as<types::PrimitiveType>().kind;
                        if (kind == types::PrimitiveKind::F32 ||
                            kind == types::PrimitiveKind::F64) {
                            type = tc_type;
                        }
                    }
                }
            }
            return make_hir_literal(id, float_val.value, type, lit.span);
        }
        break;
    }
    case lexer::TokenKind::StringLiteral: {
        if (std::holds_alternative<lexer::StringValue>(lit.token.value)) {
            auto str_val = std::get<lexer::StringValue>(lit.token.value);
            return make_hir_literal(id, str_val.value, types::make_str(), lit.span);
        }
        break;
    }
    case lexer::TokenKind::CharLiteral: {
        if (std::holds_alternative<lexer::CharValue>(lit.token.value)) {
            auto char_val = std::get<lexer::CharValue>(lit.token.value);
            return make_hir_literal(id, static_cast<char>(char_val.value),
                                    types::make_primitive(types::PrimitiveKind::Char), lit.span);
        }
        break;
    }
    case lexer::TokenKind::BoolLiteral: {
        if (std::holds_alternative<bool>(lit.token.value)) {
            return make_hir_literal(id, std::get<bool>(lit.token.value), types::make_bool(),
                                    lit.span);
        }
        break;
    }
    default:
        break;
    }

    // Fallback
    return make_hir_literal(id, int64_t(0), types::make_unit(), lit.span);
}

// ============================================================================
// Identifier Expressions
// ============================================================================

auto HirBuilder::lower_ident(const parser::IdentExpr& ident) -> HirExprPtr {
    // Look up variable type from type environment
    HirType type = types::make_unit();
    auto scope = type_env_.current_scope();
    if (scope) {
        if (auto var = scope->lookup(ident.name)) {
            type = type_env_.resolve(var->type);
        }
    }

    // If not found as a variable, check if it's a function reference
    bool is_unit = !type || (type->is<types::PrimitiveType>() &&
                             type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit);
    if (is_unit) {
        if (auto func_sig = type_env_.lookup_func(ident.name)) {
            // Create a function type for the function reference
            type = types::make_func(func_sig->params, func_sig->return_type);
        }
    }

    return make_hir_var(fresh_id(), ident.name, type, ident.span);
}

// ============================================================================
// Binary Expressions
// ============================================================================
//
// Binary expressions include:
// - Arithmetic: +, -, *, /, %
// - Comparison: ==, !=, <, <=, >, >=
// - Logical: and, or
// - Bitwise: &, |, ^, <<, >>
// - Assignment: =, +=, -=, etc.
//
// Assignment and compound assignment are handled separately since they
// don't produce a value like other binary operations.

auto HirBuilder::lower_binary(const parser::BinaryExpr& binary) -> HirExprPtr {
    // Handle assignment separately
    if (binary.op == parser::BinaryOp::Assign) {
        auto target = lower_expr(*binary.left);
        auto value = lower_expr(*binary.right);

        auto expr = std::make_unique<HirExpr>();
        expr->kind = HirAssignExpr{fresh_id(), std::move(target), std::move(value), binary.span};
        return expr;
    }

    // Handle compound assignment
    if (binary.op >= parser::BinaryOp::AddAssign) {
        auto target = lower_expr(*binary.left);
        auto value = lower_expr(*binary.right);

        HirCompoundOp op;
        switch (binary.op) {
        case parser::BinaryOp::AddAssign:
            op = HirCompoundOp::Add;
            break;
        case parser::BinaryOp::SubAssign:
            op = HirCompoundOp::Sub;
            break;
        case parser::BinaryOp::MulAssign:
            op = HirCompoundOp::Mul;
            break;
        case parser::BinaryOp::DivAssign:
            op = HirCompoundOp::Div;
            break;
        case parser::BinaryOp::ModAssign:
            op = HirCompoundOp::Mod;
            break;
        case parser::BinaryOp::BitAndAssign:
            op = HirCompoundOp::BitAnd;
            break;
        case parser::BinaryOp::BitOrAssign:
            op = HirCompoundOp::BitOr;
            break;
        case parser::BinaryOp::BitXorAssign:
            op = HirCompoundOp::BitXor;
            break;
        case parser::BinaryOp::ShlAssign:
            op = HirCompoundOp::Shl;
            break;
        case parser::BinaryOp::ShrAssign:
            op = HirCompoundOp::Shr;
            break;
        default:
            op = HirCompoundOp::Add;
            break;
        }

        auto expr = std::make_unique<HirExpr>();
        expr->kind =
            HirCompoundAssignExpr{fresh_id(), op, std::move(target), std::move(value), binary.span};
        return expr;
    }

    // Regular binary operation
    auto left = lower_expr(*binary.left);
    auto right = lower_expr(*binary.right);

    // Infer result type based on operator and operand types
    HirType type = left->type();

    // Comparison operators always produce Bool
    if (binary.op >= parser::BinaryOp::Eq && binary.op <= parser::BinaryOp::Ge) {
        type = types::make_bool();
    }
    // Logical operators also produce Bool
    else if (binary.op == parser::BinaryOp::And || binary.op == parser::BinaryOp::Or) {
        type = types::make_bool();
    }
    // Arithmetic operators use the left operand type (already set)

    return make_hir_binary(fresh_id(), convert_binary_op(binary.op), std::move(left),
                           std::move(right), type, binary.span);
}

// ============================================================================
// Unary Expressions
// ============================================================================

auto HirBuilder::lower_unary(const parser::UnaryExpr& unary) -> HirExprPtr {
    auto operand = lower_expr(*unary.operand);
    HirType type = operand->type();

    // Adjust type for ref/deref
    if (unary.op == parser::UnaryOp::Ref || unary.op == parser::UnaryOp::RefMut) {
        type = types::make_ref(type, unary.op == parser::UnaryOp::RefMut);
    } else if (unary.op == parser::UnaryOp::Deref) {
        if (type && type->is<types::RefType>()) {
            type = type->as<types::RefType>().inner;
        }
    } else if (unary.op == parser::UnaryOp::Not) {
        type = types::make_bool();
    }

    return make_hir_unary(fresh_id(), convert_unary_op(unary.op), std::move(operand), type,
                          unary.span);
}

// ============================================================================
// Call Expressions
// ============================================================================

auto HirBuilder::lower_call(const parser::CallExpr& call) -> HirExprPtr {
    // Get function name from callee
    std::string func_name;
    if (call.callee->is<parser::IdentExpr>()) {
        func_name = call.callee->as<parser::IdentExpr>().name;
    } else if (call.callee->is<parser::PathExpr>()) {
        const auto& path = call.callee->as<parser::PathExpr>();
        for (size_t i = 0; i < path.path.segments.size(); ++i) {
            if (i > 0) {
                func_name += "::";
            }
            func_name += path.path.segments[i];
        }
    }

    // W4: Detect bare enum-variant constructor calls like `Just(1)` or
    // `Some(value)`. The type checker handles this path via `all_enums()`
    // lookup; the HIR must mirror that logic and emit a `HirEnumExpr` so
    // downstream THIR/MIR sees a proper enum construction — not a function
    // call to a non-existent `Just` symbol.
    //
    // We try this only for IdentExpr callees (bare variant name). PathExpr
    // callees of the form `Enum::Variant` are handled by `lower_path` (which
    // routes through `check_path`); their CallExpr wrapping is handled below
    // via the general lower_expr(callee) fallback that produces the enum.
    if (call.callee->is<parser::IdentExpr>()) {
        const std::string& variant_name = call.callee->as<parser::IdentExpr>().name;
        // Skip shadowing check: prefer an actual function of the same name
        // over an enum variant lookup. This matches the type checker order
        // in `check_call` (function lookup first, then enum variant fallback).
        bool is_function = type_env_.lookup_func(variant_name).has_value();
        if (!is_function) {
            for (const auto& [enum_name, enum_def] : type_env_.all_enums()) {
                int variant_index = -1;
                for (size_t vi = 0; vi < enum_def.variants.size(); ++vi) {
                    if (enum_def.variants[vi].first == variant_name) {
                        variant_index = static_cast<int>(vi);
                        break;
                    }
                }
                if (variant_index < 0) {
                    continue;
                }
                // Found a matching enum variant. Lower the payload arguments
                // and consult the type checker's stored type for the full
                // CallExpr so the enum's generic type arguments flow through
                // bidirectional inference (W4: e.g. `Just(1)` inside
                // `(I64, Maybe[I64])` takes `Maybe[I64]`).
                std::vector<HirExprPtr> payload;
                payload.reserve(call.args.size());
                for (const auto& arg : call.args) {
                    payload.push_back(lower_expr(*arg));
                }

                // Build the enum type. Prefer the type the type checker
                // recorded for this CallExpr (contains concrete type args
                // inferred via expected type propagation); otherwise fall
                // back to payload-based inference in THIR.
                HirType type;
                if (auto tc_type = type_env_.get_expr_type(&call)) {
                    type = tc_type;
                }
                std::vector<HirType> type_args;
                if (type && type->is<types::NamedType>()) {
                    const auto& n = type->as<types::NamedType>();
                    type_args = n.type_args;
                } else {
                    // No stored type: synthesize a NamedType with empty
                    // type_args — THIR's `lower_enum_expr` will recover the
                    // concrete types from the payload via
                    // `collect_type_param_substs`.
                    type = std::make_shared<types::Type>();
                    type->kind = types::NamedType{enum_name, "", {}};
                }

                auto expr = std::make_unique<HirExpr>();
                expr->kind = HirEnumExpr{
                    fresh_id(),           enum_name,          variant_name, variant_index,
                    std::move(type_args), std::move(payload), type,         call.span};
                return expr;
            }
        }
    }

    // Extract generic type arguments from callee (e.g., ptr_read[MyState])
    std::vector<HirType> type_args;
    if (call.callee->is<parser::PathExpr>()) {
        const auto& path = call.callee->as<parser::PathExpr>();
        if (path.generics) {
            for (const auto& ga : path.generics->args) {
                if (ga.is_type()) {
                    type_args.push_back(resolve_type(*ga.as_type()));
                }
            }
        }
    }

    // Lower arguments
    std::vector<HirExprPtr> args;
    for (const auto& arg : call.args) {
        args.push_back(lower_expr(*arg));
    }

    // Look up function return type from type environment
    HirType return_type = types::make_unit();
    if (auto sig = type_env_.lookup_func(func_name)) {
        return_type = type_env_.resolve(sig->return_type);
    } else {
        // Check for class static method (ClassName::method)
        auto pos = func_name.find("::");
        if (pos != std::string::npos) {
            std::string class_name = func_name.substr(0, pos);
            std::string method_name = func_name.substr(pos + 2);

            // Try to find the class and its static method
            if (auto class_def = type_env_.lookup_class(class_name)) {
                for (const auto& method : class_def->methods) {
                    if (method.sig.name == method_name && method.is_static) {
                        return_type = type_env_.resolve(method.sig.return_type);
                        break;
                    }
                }
            }
        }

        // Fallback: callee may be a variable with function type (function pointer call)
        // e.g., `f(x)` where `f: func(I32) -> I32` is a parameter or local variable
        if (return_type && return_type->is<types::PrimitiveType>() &&
            return_type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit) {
            auto callee_type = get_expr_type(*call.callee);
            if (callee_type && callee_type->is<types::FuncType>()) {
                return_type = type_env_.resolve(callee_type->as<types::FuncType>().return_type);
            } else if (callee_type && callee_type->is<types::ClosureType>()) {
                return_type = type_env_.resolve(callee_type->as<types::ClosureType>().return_type);
            }
        }
    }

    // For generic intrinsics like ptr_read[T], the type checker registers the return type
    // as I32 (placeholder). Override it with the actual type argument T so that downstream
    // MIR building and codegen see the correct struct type for field access, etc.
    if (!type_args.empty() && type_args[0]) {
        static const std::unordered_set<std::string> read_intrinsics = {
            "ptr_read", "ptr_read_volatile", "ptr_read_unaligned", "volatile_read", "transmute"};
        if (read_intrinsics.count(func_name)) {
            return_type = type_args[0];
        }
    }

    // Mangle func_name for class static methods: "Class::method" -> "Class__method"
    std::string mangled_func_name = func_name;
    auto pos = func_name.find("::");
    if (pos != std::string::npos) {
        std::string class_name = func_name.substr(0, pos);
        std::string method_name = func_name.substr(pos + 2);
        // Check if it's a class static method
        if (type_env_.lookup_class(class_name).has_value()) {
            mangled_func_name = class_name + "__" + method_name;
        }
    }

    return make_hir_call(fresh_id(), mangled_func_name, std::move(type_args), std::move(args),
                         return_type, call.span);
}

// ============================================================================
// Method Call Expressions
// ============================================================================

auto HirBuilder::lower_method_call(const parser::MethodCallExpr& call) -> HirExprPtr {
    auto receiver = lower_expr(*call.receiver);
    HirType receiver_type = receiver->type();

    // Lower type arguments
    std::vector<HirType> type_args;
    for (const auto& type_arg : call.type_args) {
        type_args.push_back(resolve_type(*type_arg));
    }

    // Lower arguments
    std::vector<HirExprPtr> args;
    for (const auto& arg : call.args) {
        args.push_back(lower_expr(*arg));
    }

    // Look up method return type from type environment.
    // Priority: type checker's per-expression map > lookup_func substitution.
    HirType return_type = types::make_unit();

    // Check the type checker's per-expression map first. The type checker correctly
    // resolves return types for generic combinators (map, and_then, flatten, etc.)
    // including closure-return-type inference added in phase0j. If available and
    // concrete, use it directly — no need for argument-based substitution.
    if (auto tc_type = type_env_.get_expr_type(&call)) {
        bool is_unit = tc_type->is<types::PrimitiveType>() &&
                       tc_type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit;
        if (!is_unit) {
            return_type = tc_type;
            // tc_type is already concrete from the type checker — skip lookup_func path
            // and proceed directly to dyn-dispatch fallback and HIR node construction.
            goto after_return_type_lookup;
        }
    }

    // Get type name from receiver to look up method
    {
        std::string type_name;
        if (receiver_type && receiver_type->is<types::NamedType>()) {
            type_name = receiver_type->as<types::NamedType>().name;
        } else if (receiver_type && receiver_type->is<types::ClassType>()) {
            type_name = receiver_type->as<types::ClassType>().name;
        }

        if (!type_name.empty()) {
            std::string method_name = type_name + "::" + call.method;

            // Helper to substitute generic type parameters in a method's return type.
            // Infers type args from:
            //   1. Receiver's type args (for impl-level generics like T in List[T])
            //   2. Explicit turbofish type args (fold[I64](...))
            auto substitute_method_generics = [&](const types::FuncSig& sig) -> types::TypePtr {
                auto resolved_ret = type_env_.resolve(sig.return_type);
                if (sig.type_params.empty()) {
                    return resolved_ret;
                }

                std::unordered_map<std::string, types::TypePtr> subs;

                // 1. Substitute from receiver's type_args (e.g., T -> I64 from ListIter[I64])
                if (receiver_type && receiver_type->is<types::NamedType>()) {
                    const auto& recv_named = receiver_type->as<types::NamedType>();
                    if (auto struct_def = type_env_.lookup_struct(recv_named.name)) {
                        for (size_t i = 0;
                             i < struct_def->type_params.size() && i < recv_named.type_args.size();
                             ++i) {
                            subs[struct_def->type_params[i]] = recv_named.type_args[i];
                        }
                    }
                }

                // 2. Explicit type args (turbofish): fold[I64](...) -> B = I64
                if (!type_args.empty()) {
                    for (size_t i = 0; i < sig.type_params.size() && i < type_args.size(); ++i) {
                        subs[sig.type_params[i]] = type_args[i];
                    }
                }

                if (subs.empty()) {
                    return resolved_ret;
                }
                return types::substitute_type(resolved_ret, subs);
            };

            if (auto sig = type_env_.lookup_func(method_name)) {
                return_type = substitute_method_generics(*sig);
            } else if (auto class_def = type_env_.lookup_class(type_name)) {
                // Try to find instance method in class definition
                for (const auto& method : class_def->methods) {
                    if (method.sig.name == call.method && !method.is_static) {
                        return_type = substitute_method_generics(method.sig);
                        break;
                    }
                }
            }
        }
    }

after_return_type_lookup:

    // Handle dyn behavior method calls: ref dyn Behavior or dyn Behavior
    if (return_type && return_type->is<types::PrimitiveType>() &&
        return_type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit) {
        // Return type was not resolved — check for dyn dispatch
        types::TypePtr dyn_check = receiver_type;
        if (dyn_check && dyn_check->is<types::RefType>()) {
            dyn_check = dyn_check->as<types::RefType>().inner;
        }
        if (dyn_check && dyn_check->is<types::DynBehaviorType>()) {
            auto& dyn = dyn_check->as<types::DynBehaviorType>();
            auto behavior_def = type_env_.lookup_behavior(dyn.behavior_name);
            if (behavior_def) {
                for (const auto& method : behavior_def->methods) {
                    if (method.name == call.method) {
                        return_type = type_env_.resolve(method.return_type);
                        break;
                    }
                }
            }
        }
    }

    return make_hir_method_call(fresh_id(), std::move(receiver), call.method, std::move(type_args),
                                std::move(args), receiver_type, return_type, call.span);
}

// ============================================================================
// Field Access Expressions
// ============================================================================

auto HirBuilder::lower_field(const parser::FieldExpr& field) -> HirExprPtr {
    auto object = lower_expr(*field.object);
    HirType object_type = object->type();

    // Get field index
    std::string type_name;
    int field_index = -1;
    HirType field_type = types::make_unit();

    // Handle tuple types - field name is numeric index like "0", "1"
    if (object_type && object_type->is<types::TupleType>()) {
        const auto& tuple = object_type->as<types::TupleType>();
        try {
            field_index = std::stoi(field.field);
            if (field_index >= 0 && static_cast<size_t>(field_index) < tuple.elements.size()) {
                field_type = type_env_.resolve(tuple.elements[field_index]);
            }
        } catch (...) {
            // Not a numeric field name
            field_index = -1;
        }
    } else {
        // Unwrap reference/pointer types to get the underlying struct type.
        // E.g. 'self: ref SomeStruct' has type RefType{inner: NamedType("SomeStruct")}.
        auto resolved = object_type;
        if (resolved && resolved->is<types::RefType>()) {
            resolved = type_env_.resolve(resolved->as<types::RefType>().inner);
        } else if (resolved && resolved->is<types::PtrType>()) {
            resolved = type_env_.resolve(resolved->as<types::PtrType>().inner);
        }

        if (resolved && resolved->is<types::NamedType>()) {
            type_name = resolved->as<types::NamedType>().name;
        } else if (resolved && resolved->is<types::ClassType>()) {
            type_name = resolved->as<types::ClassType>().name;
        } else if (object_type && object_type->is<types::NamedType>()) {
            type_name = object_type->as<types::NamedType>().name;
        } else if (object_type && object_type->is<types::ClassType>()) {
            type_name = object_type->as<types::ClassType>().name;
        }
        field_index = get_field_index(type_name, field.field);
    }

    // Look up field type from struct definition or class definition
    if (!type_name.empty()) {
        if (auto struct_def = type_env_.lookup_struct(type_name)) {
            for (const auto& f : struct_def->fields) {
                if (f.name == field.field) {
                    field_type = type_env_.resolve(f.type);
                    break;
                }
            }
        } else if (auto class_def = type_env_.lookup_class(type_name)) {
            // Search for field in current class and all ancestor classes
            std::string current_class = type_name;
            bool found = false;
            while (!found && !current_class.empty()) {
                auto cur_class_def = type_env_.lookup_class(current_class);
                if (!cur_class_def.has_value()) {
                    break;
                }
                for (const auto& f : cur_class_def->fields) {
                    if (f.name == field.field) {
                        field_type = type_env_.resolve(f.type);
                        found = true;
                        break;
                    }
                }
                // Move to base class if field not found
                if (!found) {
                    if (cur_class_def->base_class.has_value() &&
                        !cur_class_def->base_class->empty()) {
                        current_class = *cur_class_def->base_class;
                    } else {
                        break;
                    }
                }
            }
        }
    }

    return make_hir_field(fresh_id(), std::move(object), field.field, field_index, field_type,
                          field.span);
}

// ============================================================================
// Index Expressions
// ============================================================================

auto HirBuilder::lower_index(const parser::IndexExpr& index) -> HirExprPtr {
    auto object = lower_expr(*index.object);
    auto idx = lower_expr(*index.index);

    // Get element type from container type
    HirType element_type = types::make_unit();
    HirType container_type = object->type();
    if (container_type) {
        if (container_type->is<types::ArrayType>()) {
            element_type = container_type->as<types::ArrayType>().element;
        } else if (container_type->is<types::SliceType>()) {
            element_type = container_type->as<types::SliceType>().element;
        }
    }

    return make_hir_index(fresh_id(), std::move(object), std::move(idx), element_type, index.span);
}

// ============================================================================
// Tuple Expressions
// ============================================================================

auto HirBuilder::lower_tuple(const parser::TupleExpr& tuple) -> HirExprPtr {
    std::vector<HirExprPtr> elements;
    std::vector<types::TypePtr> element_types;

    for (const auto& elem : tuple.elements) {
        auto lowered = lower_expr(*elem);
        element_types.push_back(lowered->type());
        elements.push_back(std::move(lowered));
    }

    HirType type = types::make_tuple(std::move(element_types));

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirTupleExpr{fresh_id(), std::move(elements), type, tuple.span};
    return expr;
}

// ============================================================================
// Array Expressions
// ============================================================================

auto HirBuilder::lower_array(const parser::ArrayExpr& array) -> HirExprPtr {
    if (std::holds_alternative<std::vector<parser::ExprPtr>>(array.kind)) {
        // Element list: [1, 2, 3]
        const auto& elems = std::get<std::vector<parser::ExprPtr>>(array.kind);

        std::vector<HirExprPtr> elements;
        HirType element_type = types::make_unit();

        for (const auto& elem : elems) {
            auto lowered = lower_expr(*elem);
            if (elements.empty()) {
                element_type = lowered->type();
            }
            elements.push_back(std::move(lowered));
        }

        size_t size = elements.size();
        HirType type = types::make_array(element_type, size);

        auto expr = std::make_unique<HirExpr>();
        expr->kind =
            HirArrayExpr{fresh_id(), std::move(elements), element_type, size, type, array.span};
        return expr;
    } else {
        // Repeat syntax: [expr; count]
        const auto& [value_expr, count_expr] =
            std::get<std::pair<parser::ExprPtr, parser::ExprPtr>>(array.kind);

        auto value = lower_expr(*value_expr);
        HirType element_type = value->type();

        // Evaluate count at compile time from literal expression
        size_t count = 0;
        if (count_expr->is<parser::LiteralExpr>()) {
            const auto& lit = count_expr->as<parser::LiteralExpr>();
            if (std::holds_alternative<lexer::IntValue>(lit.token.value)) {
                count = static_cast<size_t>(std::get<lexer::IntValue>(lit.token.value).value);
            }
        }

        HirType type = types::make_array(element_type, count);

        auto expr = std::make_unique<HirExpr>();
        expr->kind = HirArrayRepeatExpr{fresh_id(), std::move(value), count, type, array.span};
        return expr;
    }
}

// ============================================================================
// Struct Expressions
// ============================================================================

auto HirBuilder::lower_struct_expr(const parser::StructExpr& struct_expr) -> HirExprPtr {
    std::string struct_name;
    if (!struct_expr.path.segments.empty()) {
        struct_name = struct_expr.path.segments.back();
    }

    // Lower type arguments (including const generic values)
    std::vector<HirType> type_args;
    if (struct_expr.generics) {
        for (const auto& arg : struct_expr.generics->args) {
            if (arg.is_const && arg.is_expr()) {
                // Const generic argument (e.g., 3 in Wrapper[I32, 3])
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
                type_args.push_back(const_type);
            } else if (arg.is_type()) {
                type_args.push_back(resolve_type(*arg.as_type()));
            }
        }
    }

    // Lower fields — inject default values for fields omitted from the literal
    std::vector<std::pair<std::string, HirExprPtr>> fields;

    // Build set of explicitly-provided field names
    std::unordered_set<std::string> provided_names;
    for (const auto& [name, _] : struct_expr.fields) {
        provided_names.insert(name);
    }

    // Lower explicitly-provided fields
    for (const auto& [name, value] : struct_expr.fields) {
        fields.emplace_back(name, lower_expr(*value));
    }

    // Inject defaults for fields not provided, in declaration order.
    // This ensures the downstream MIR codegen sees all fields and emits
    // correct insertvalue indices without uninitialized (undef) fields.
    auto decl_it = struct_decl_map_.find(struct_name);
    if (decl_it != struct_decl_map_.end()) {
        for (const auto& field : decl_it->second->fields) {
            if (provided_names.count(field.name) == 0 && field.default_value.has_value()) {
                fields.emplace_back(field.name, lower_expr(**field.default_value));
            }
        }
    }

    // Sort fields into declaration order so indices match the struct layout
    if (decl_it != struct_decl_map_.end()) {
        std::unordered_map<std::string, size_t> field_order;
        for (size_t k = 0; k < decl_it->second->fields.size(); ++k) {
            field_order[decl_it->second->fields[k].name] = k;
        }
        std::stable_sort(fields.begin(), fields.end(), [&](const auto& a, const auto& b) {
            auto ia = field_order.find(a.first);
            auto ib = field_order.find(b.first);
            size_t oa = (ia != field_order.end()) ? ia->second : SIZE_MAX;
            size_t ob = (ib != field_order.end()) ? ib->second : SIZE_MAX;
            return oa < ob;
        });
    }

    // Lower base (struct update syntax)
    std::optional<HirExprPtr> base;
    if (struct_expr.base) {
        base = lower_expr(**struct_expr.base);
    }

    // Create struct type
    HirType type = std::make_shared<types::Type>();
    type->kind = types::NamedType{struct_name, "", std::move(type_args)};

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirStructExpr{fresh_id(), struct_name,     {}, std::move(fields), std::move(base),
                               type,       struct_expr.span};
    return expr;
}

// ============================================================================
// Control Flow Expressions
// ============================================================================

auto HirBuilder::lower_if(const parser::IfExpr& if_expr) -> HirExprPtr {
    auto condition = lower_expr(*if_expr.condition);
    auto then_branch = lower_expr(*if_expr.then_branch);

    std::optional<HirExprPtr> else_branch;
    if (if_expr.else_branch) {
        else_branch = lower_expr(**if_expr.else_branch);
    }

    HirType type = then_branch->type();

    return make_hir_if(fresh_id(), std::move(condition), std::move(then_branch),
                       std::move(else_branch), type, if_expr.span);
}

auto HirBuilder::lower_ternary(const parser::TernaryExpr& ternary) -> HirExprPtr {
    // Desugar to if expression
    auto condition = lower_expr(*ternary.condition);
    auto then_branch = lower_expr(*ternary.true_value);
    auto else_branch = lower_expr(*ternary.false_value);

    HirType type = then_branch->type();

    return make_hir_if(fresh_id(), std::move(condition), std::move(then_branch),
                       std::move(else_branch), type, ternary.span);
}

auto HirBuilder::lower_if_let(const parser::IfLetExpr& if_let) -> HirExprPtr {
    // Desugar if let to when expression with two arms:
    // 1. The pattern match arm (then branch)
    // 2. A wildcard arm (else branch)
    auto scrutinee = lower_expr(*if_let.scrutinee);
    HirType scrutinee_type = scrutinee->type();

    std::vector<HirWhenArm> arms;

    // First arm: the pattern match
    HirWhenArm match_arm;
    match_arm.pattern = lower_pattern(*if_let.pattern, scrutinee_type);
    match_arm.body = lower_expr(*if_let.then_branch);
    match_arm.span = if_let.then_branch->span;
    arms.push_back(std::move(match_arm));

    // Second arm: wildcard for else branch (or unit if no else)
    HirWhenArm else_arm;
    else_arm.pattern = make_hir_wildcard_pattern(fresh_id(), if_let.span);
    if (if_let.else_branch) {
        else_arm.body = lower_expr(**if_let.else_branch);
        else_arm.span = (*if_let.else_branch)->span;
    } else {
        // Create unit expression for missing else
        else_arm.body = make_hir_literal(fresh_id(), int64_t(0), types::make_unit(), if_let.span);
        else_arm.span = if_let.span;
    }
    arms.push_back(std::move(else_arm));

    HirType type = arms[0].body->type();

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirWhenExpr{fresh_id(), std::move(scrutinee), std::move(arms), type, if_let.span};
    return expr;
}

auto HirBuilder::lower_when(const parser::WhenExpr& when) -> HirExprPtr {
    auto scrutinee = lower_expr(*when.scrutinee);

    std::vector<HirWhenArm> arms;
    for (const auto& arm : when.arms) {
        HirWhenArm hir_arm;
        hir_arm.pattern = lower_pattern(*arm.pattern, scrutinee->type());
        if (arm.guard) {
            hir_arm.guard = lower_expr(**arm.guard);
        }
        hir_arm.body = lower_expr(*arm.body);
        hir_arm.span = arm.span;
        arms.push_back(std::move(hir_arm));
    }

    HirType type = arms.empty() ? types::make_unit() : arms[0].body->type();

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirWhenExpr{fresh_id(), std::move(scrutinee), std::move(arms), type, when.span};
    return expr;
}

auto HirBuilder::lower_loop(const parser::LoopExpr& loop) -> HirExprPtr {
    HirType type = types::make_unit(); // Conditional loops return unit

    // Handle loop variable declaration: loop (var i: I64 < N)
    std::optional<HirLoopVarDecl> hir_loop_var;
    if (loop.loop_var) {
        // Push new scope for the loop variable
        scopes_.emplace_back();
        type_env_.push_scope();

        HirType var_type = resolve_type(*loop.loop_var->type);
        hir_loop_var = HirLoopVarDecl{
            .name = loop.loop_var->name, .type = var_type, .span = loop.loop_var->span};

        // Register variable in scope
        scopes_.back().insert(loop.loop_var->name);
        if (auto scope = type_env_.current_scope()) {
            scope->define(loop.loop_var->name, var_type, true /* mutable */, loop.loop_var->span);
        }
    }

    auto condition = lower_expr(*loop.condition);
    auto body = lower_expr(*loop.body);

    if (loop.loop_var) {
        // Pop the scope
        type_env_.pop_scope();
        scopes_.pop_back();
    }

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirLoopExpr{
        fresh_id(), loop.label, std::move(hir_loop_var), std::move(condition), std::move(body),
        type,       loop.span};
    return expr;
}

auto HirBuilder::lower_while(const parser::WhileExpr& while_expr) -> HirExprPtr {
    auto condition = lower_expr(*while_expr.condition);
    auto body = lower_expr(*while_expr.body);

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirWhileExpr{fresh_id(),      while_expr.label,   std::move(condition),
                              std::move(body), types::make_unit(), while_expr.span};
    return expr;
}

auto HirBuilder::lower_for(const parser::ForExpr& for_expr) -> HirExprPtr {
    HirType iter_type = get_expr_type(*for_expr.iter);
    auto pattern = lower_pattern(*for_expr.pattern, iter_type);
    auto iter = lower_expr(*for_expr.iter);
    auto body = lower_expr(*for_expr.body);

    auto expr = std::make_unique<HirExpr>();
    expr->kind =
        HirForExpr{fresh_id(),      for_expr.label,     std::move(pattern), std::move(iter),
                   std::move(body), types::make_unit(), for_expr.span};
    return expr;
}

auto HirBuilder::lower_block(const parser::BlockExpr& block) -> HirExprPtr {
    scopes_.emplace_back();
    type_env_.push_scope(); // Push type environment scope for variable types

    std::vector<HirStmtPtr> stmts;
    for (const auto& stmt : block.stmts) {
        stmts.push_back(lower_stmt(*stmt));
    }

    std::optional<HirExprPtr> expr;
    if (block.expr) {
        expr = lower_expr(**block.expr);
    }

    HirType type = expr ? (*expr)->type() : types::make_unit();

    type_env_.pop_scope(); // Pop type environment scope
    scopes_.pop_back();

    return make_hir_block(fresh_id(), std::move(stmts), std::move(expr), type, block.span);
}

// ============================================================================
// Control Flow Statements as Expressions
// ============================================================================

auto HirBuilder::lower_return(const parser::ReturnExpr& ret) -> HirExprPtr {
    std::optional<HirExprPtr> value;
    if (ret.value) {
        value = lower_expr(**ret.value);
    }
    return make_hir_return(fresh_id(), std::move(value), ret.span);
}

auto HirBuilder::lower_break(const parser::BreakExpr& brk) -> HirExprPtr {
    std::optional<HirExprPtr> value;
    if (brk.value) {
        value = lower_expr(**brk.value);
    }
    return make_hir_break(fresh_id(), brk.label, std::move(value), brk.span);
}

auto HirBuilder::lower_continue(const parser::ContinueExpr& cont) -> HirExprPtr {
    return make_hir_continue(fresh_id(), cont.label, cont.span);
}

// ============================================================================
// Closure Expressions
// ============================================================================

auto HirBuilder::lower_closure(const parser::ClosureExpr& closure) -> HirExprPtr {
    std::vector<std::pair<std::string, HirType>> params;

    // Lower parameters.
    // For untyped closure params (e.g., `do(x) x + 1`), the type checker stores
    // inferred types in the AST's `inferred_param_types` field.
    for (size_t pi = 0; pi < closure.params.size(); ++pi) {
        const auto& [pattern, type_opt] = closure.params[pi];
        std::string name = "_";
        if (pattern->is<parser::IdentPattern>()) {
            name = pattern->as<parser::IdentPattern>().name;
        }

        HirType type = types::make_unit();
        if (type_opt) {
            type = resolve_type(**type_opt);
        } else if (pi < closure.inferred_param_types.size() && closure.inferred_param_types[pi]) {
            // Use type checker's inferred type (resolved from type variables)
            auto inferred = std::static_pointer_cast<types::Type>(closure.inferred_param_types[pi]);
            type = type_env_.resolve(inferred);
        } else {
        }

        params.emplace_back(name, type);
    }

    // Collect captures before lowering body
    auto captures = collect_captures(closure);

    // Enter closure scope
    scopes_.emplace_back();
    for (const auto& [name, _] : params) {
        scopes_.back().insert(name);
    }

    auto body = lower_expr(*closure.body);

    scopes_.pop_back();

    // Build closure type
    std::vector<types::TypePtr> param_types;
    for (const auto& [_, type] : params) {
        param_types.push_back(type);
    }
    HirType return_type = body->type();
    // Use inferred return type from type checker if body type is null/unit
    if ((!return_type ||
         (return_type->is<types::PrimitiveType>() &&
          return_type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit)) &&
        closure.inferred_return_type) {
        auto inferred = std::static_pointer_cast<types::Type>(closure.inferred_return_type);
        return_type = type_env_.resolve(inferred);
    }

    std::vector<types::CapturedVar> captured_vars;
    for (const auto& cap : captures) {
        captured_vars.push_back({cap.name, cap.type, cap.is_mut});
    }

    HirType type =
        types::make_closure(std::move(param_types), return_type, std::move(captured_vars));

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirClosureExpr{fresh_id(), std::move(params), std::move(body), std::move(captures),
                                type,       closure.span};
    return expr;
}

// ============================================================================
// Other Expressions
// ============================================================================

auto HirBuilder::lower_range(const parser::RangeExpr& range) -> HirExprPtr {
    // Desugar range to Range struct construction
    // Range types: Range (half-open), RangeInclusive (closed)
    std::optional<HirExprPtr> start;
    std::optional<HirExprPtr> end;

    if (range.start) {
        start = lower_expr(**range.start);
    }
    if (range.end) {
        end = lower_expr(**range.end);
    }

    // Determine element type from bounds
    HirType elem_type = types::make_i64(); // Default to I64
    if (start) {
        elem_type = (*start)->type();
    } else if (end) {
        elem_type = (*end)->type();
    }

    // Determine range type name based on inclusivity and bounds
    std::string range_type;
    if (!start && !end) {
        range_type = "RangeFull";
    } else if (!start) {
        range_type = range.inclusive ? "RangeToInclusive" : "RangeTo";
    } else if (!end) {
        range_type = "RangeFrom";
    } else {
        range_type = range.inclusive ? "RangeInclusive" : "Range";
    }

    // Create Range type with element type parameter
    HirType type = std::make_shared<types::Type>();
    type->kind = types::NamedType{range_type, "", {elem_type}};

    // Build struct fields
    std::vector<std::pair<std::string, HirExprPtr>> fields;
    if (start) {
        fields.emplace_back("start", std::move(*start));
    }
    if (end) {
        fields.emplace_back("end", std::move(*end));
    }

    auto expr = std::make_unique<HirExpr>();
    expr->kind = HirStructExpr{fresh_id(),   range_type, {},        std::move(fields),
                               std::nullopt, type,       range.span};
    return expr;
}

auto HirBuilder::lower_cast(const parser::CastExpr& cast) -> HirExprPtr {
    auto expr = lower_expr(*cast.expr);
    HirType target_type = resolve_type(*cast.target);

    auto result = std::make_unique<HirExpr>();
    result->kind = HirCastExpr{fresh_id(), std::move(expr), target_type, target_type, cast.span};
    return result;
}

auto HirBuilder::lower_try(const parser::TryExpr& try_expr) -> HirExprPtr {
    auto expr = lower_expr(*try_expr.expr);
    HirType original_type = expr->type();

    // Extract inner type from Maybe[T] or Outcome[T,E]
    HirType type = original_type;
    if (original_type && original_type->is<types::NamedType>()) {
        const auto& named = original_type->as<types::NamedType>();
        if ((named.name == "Maybe" || named.name == "Outcome") && !named.type_args.empty()) {
            // Extract the success type (first type argument)
            type = named.type_args[0];
        }
    }

    auto result = std::make_unique<HirExpr>();
    result->kind = HirTryExpr{fresh_id(), std::move(expr), type, try_expr.span};
    return result;
}

auto HirBuilder::lower_await(const parser::AwaitExpr& await) -> HirExprPtr {
    auto expr = lower_expr(*await.expr);
    HirType original_type = expr->type();

    // Extract inner type from Future[T] or Poll[T]
    HirType type = original_type;
    if (original_type && original_type->is<types::NamedType>()) {
        const auto& named = original_type->as<types::NamedType>();
        if ((named.name == "Future" || named.name == "Poll") && !named.type_args.empty()) {
            // Extract the output type (first type argument)
            type = named.type_args[0];
        }
    }

    auto result = std::make_unique<HirExpr>();
    result->kind = HirAwaitExpr{fresh_id(), std::move(expr), type, await.span};
    return result;
}

auto HirBuilder::lower_path(const parser::PathExpr& path) -> HirExprPtr {
    // Handle path expressions (enum variants, static methods, etc.)
    std::string full_path;
    for (size_t i = 0; i < path.path.segments.size(); ++i) {
        if (i > 0) {
            full_path += "::";
        }
        full_path += path.path.segments[i];
    }

    // Check if this is an enum variant
    if (path.path.segments.size() >= 2) {
        std::string enum_name = path.path.segments[path.path.segments.size() - 2];
        std::string variant_name = path.path.segments.back();

        int variant_index = get_variant_index(enum_name, variant_name);
        if (variant_index >= 0) {
            // Lower type arguments
            std::vector<HirType> type_args;
            if (path.generics) {
                for (const auto& arg : path.generics->args) {
                    if (arg.is_type()) {
                        type_args.push_back(resolve_type(*arg.as_type()));
                    }
                }
            }

            // Create enum type
            HirType type = std::make_shared<types::Type>();
            type->kind = types::NamedType{enum_name, "", std::move(type_args)};

            auto expr = std::make_unique<HirExpr>();
            expr->kind = HirEnumExpr{fresh_id(), enum_name, variant_name, variant_index,
                                     {},         {},        type,         path.span};
            return expr;
        }
    }

    // Otherwise treat as a variable/function reference
    // Look up variable type from type environment
    HirType type = types::make_unit();
    auto scope = type_env_.current_scope();
    if (scope) {
        // Try the last segment as variable name
        std::string var_name = path.path.segments.empty() ? full_path : path.path.segments.back();
        if (auto var = scope->lookup(var_name)) {
            type = type_env_.resolve(var->type);
        }
    }
    // Also check for function type
    if (type == types::make_unit()) {
        if (auto sig = type_env_.lookup_func(full_path)) {
            type = type_env_.resolve(sig->return_type);
        }
    }
    return make_hir_var(fresh_id(), full_path, type, path.span);
}

auto HirBuilder::lower_lowlevel(const parser::LowlevelExpr& lowlevel) -> HirExprPtr {
    scopes_.emplace_back();

    std::vector<HirStmtPtr> stmts;
    for (const auto& stmt : lowlevel.stmts) {
        stmts.push_back(lower_stmt(*stmt));
    }

    std::optional<HirExprPtr> expr;
    if (lowlevel.expr) {
        expr = lower_expr(**lowlevel.expr);
    }

    HirType type = expr ? (*expr)->type() : types::make_unit();

    scopes_.pop_back();

    auto result = std::make_unique<HirExpr>();
    result->kind =
        HirLowlevelExpr{fresh_id(), std::move(stmts), std::move(expr), type, lowlevel.span};
    return result;
}

// ============================================================================
// Template Literal Desugaring
// ============================================================================
//
// Desugars template literals into a chain of str_concat_opt() calls:
//   `{i}: {s}` → str_concat_opt(str_concat_opt(I64::to_string(i), ": "), s)
//
// Each non-string expression is converted to a string via Type::to_string().
// String segments become literal constants. The result type is Str (ptr).

auto HirBuilder::lower_template_literal(const parser::TemplateLiteralExpr& tpl) -> HirExprPtr {
    return lower_template_literal_segments(tpl.segments, tpl.span);
}

auto HirBuilder::lower_template_literal_segments(
    const std::vector<parser::InterpolatedSegment>& segments, SourceSpan span) -> HirExprPtr {
    auto str_type = types::make_primitive(types::PrimitiveKind::Str);

    if (segments.empty()) {
        // Empty template → empty string literal
        return make_hir_literal(fresh_id(), std::string(""), str_type, span);
    }

    // Convert each segment to a Str-typed HirExpr
    std::vector<HirExprPtr> str_parts;
    for (const auto& seg : segments) {
        if (std::holds_alternative<std::string>(seg.content)) {
            // Literal text segment → string literal
            const auto& text = std::get<std::string>(seg.content);
            if (!text.empty()) {
                str_parts.push_back(make_hir_literal(fresh_id(), text, str_type, seg.span));
            }
        } else {
            // Expression segment → lower the expression, then convert to string
            const auto& expr_ptr = std::get<parser::ExprPtr>(seg.content);
            auto lowered = lower_expr(*expr_ptr);

            // Check if expression is already Str — skip to_string
            auto expr_resolved_type = get_expr_type(*expr_ptr);
            if (expr_resolved_type && expr_resolved_type->is<types::PrimitiveType>() &&
                expr_resolved_type->as<types::PrimitiveType>().kind == types::PrimitiveKind::Str) {
                str_parts.push_back(std::move(lowered));
                continue; // Already a string, no conversion needed
            }

            // Emit val.to_string() as a method call — the MIR codegen
            // knows how to dispatch method calls to the correct mangled names.
            auto receiver_type = expr_resolved_type ? expr_resolved_type : types::make_i64();
            str_parts.push_back(make_hir_method_call(fresh_id(), std::move(lowered), "to_string",
                                                     {}, {}, receiver_type, str_type, seg.span));
        }
    }

    if (str_parts.empty()) {
        return make_hir_literal(fresh_id(), std::string(""), str_type, span);
    }

    // Chain str_concat_opt calls: fold left
    auto result = std::move(str_parts[0]);
    for (size_t i = 1; i < str_parts.size(); ++i) {
        std::vector<HirExprPtr> concat_args;
        concat_args.push_back(std::move(result));
        concat_args.push_back(std::move(str_parts[i]));
        result =
            make_hir_call(fresh_id(), "str_concat_opt", {}, std::move(concat_args), str_type, span);
    }

    return result;
}

} // namespace tml::hir
