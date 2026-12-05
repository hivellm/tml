TML_MODULE("compiler")

//! # Type Checker - Type Expressions
//!
//! This file implements type checking for composite type expressions.
//!
//! ## Type Constructors
//!
//! | Expression   | Handler              | Result Type               |
//! |--------------|----------------------|---------------------------|
//! | `(a, b, c)`  | `check_tuple`        | `TupleType`               |
//! | `[1, 2, 3]`  | `check_array`        | `ArrayType`               |
//! | `Foo { .. }` | `check_struct_expr`  | `NamedType`               |
//! | `do(x) expr` | `check_closure`      | `ClosureType`             |
//! | `expr!`      | `check_try`          | Unwrapped `Maybe/Outcome` |
//!
//! ## Closure Capture Analysis
//!
//! `collect_captures_from_expr()` identifies variables captured by closures:
//! - Variables not defined in closure scope but in parent scope are captured
//! - Captured variables are stored in `closure.captured_vars` for codegen
//!
//! ## Path Resolution
//!
//! `check_path()` resolves multi-segment paths:
//! - Single segment: variable, function, or type name
//! - Two segments: `Type::method` or `Enum::Variant`

#include "types/checker.hpp"

#include <algorithm>
#include <unordered_set>

namespace tml::types {

auto TypeChecker::check_tuple(const parser::TupleExpr& tuple) -> TypePtr {
    std::vector<TypePtr> element_types;
    for (const auto& elem : tuple.elements) {
        element_types.push_back(check_expr(*elem));
    }
    return make_tuple(std::move(element_types));
}

auto TypeChecker::check_array(const parser::ArrayExpr& array) -> TypePtr {
    return check_array(array, nullptr);
}

auto TypeChecker::check_array(const parser::ArrayExpr& array, TypePtr expected_type) -> TypePtr {
    // Extract element type from expected array type for literal coercion
    TypePtr expected_elem_type = nullptr;
    if (expected_type && expected_type->is<ArrayType>()) {
        expected_elem_type = expected_type->as<ArrayType>().element;
    }

    return std::visit(
        [this, expected_elem_type](const auto& arr) -> TypePtr {
            using T = std::decay_t<decltype(arr)>;

            if constexpr (std::is_same_v<T, std::vector<parser::ExprPtr>>) {
                // [1, 2, 3] form
                if (arr.empty()) {
                    // Use expected element type if available for empty arrays
                    if (expected_elem_type) {
                        return make_array(expected_elem_type, 0);
                    }
                    return make_array(env_.fresh_type_var(), 0);
                }
                // Pass expected element type for numeric literal coercion
                auto first_type = check_expr(*arr[0], expected_elem_type);
                for (size_t i = 1; i < arr.size(); ++i) {
                    check_expr(*arr[i], expected_elem_type ? expected_elem_type : first_type);
                }
                return make_array(expected_elem_type ? expected_elem_type : first_type, arr.size());
            } else {
                // [expr; count] form
                auto elem_type = check_expr(*arr.first, expected_elem_type);
                check_expr(*arr.second); // The count expression

                // Evaluate array size from count expression (must be compile-time constant)
                size_t arr_size = 0;
                if (arr.second->template is<parser::LiteralExpr>()) {
                    const auto& lit = arr.second->template as<parser::LiteralExpr>();
                    if (lit.token.kind == lexer::TokenKind::IntLiteral) {
                        const auto& val = lit.token.int_value();
                        arr_size = static_cast<size_t>(val.value);
                    }
                }
                return make_array(expected_elem_type ? expected_elem_type : elem_type, arr_size);
            }
        },
        array.kind);
}

auto TypeChecker::check_struct_expr(const parser::StructExpr& struct_expr, TypePtr expected)
    -> TypePtr {
    std::string name = struct_expr.path.segments.empty() ? "" : struct_expr.path.segments.back();
    auto struct_def = env_.lookup_struct(name);

    if (struct_def) {
        // Build set of provided field names
        std::unordered_set<std::string> provided_fields;
        for (const auto& [field_name, field_expr] : struct_expr.fields) {
            provided_fields.insert(field_name);
        }

        // The type arguments of a generic struct, when the literal names them
        // (`Pair[I32] { a: 1 }`) or the expected type does (`let p: Pair[I32]
        // = Pair { a: 1 }`), stand for its type parameters in the field types,
        // so a literal field value takes the concrete width.
        std::unordered_map<std::string, TypePtr> field_subs;
        if (!struct_def->type_params.empty()) {
            if (struct_expr.generics.has_value() && !struct_expr.generics->args.empty()) {
                const auto& args = struct_expr.generics->args;
                for (size_t i = 0; i < struct_def->type_params.size() && i < args.size(); ++i) {
                    if (!args[i].is_const && args[i].is_type()) {
                        field_subs[struct_def->type_params[i]] = resolve_type(*args[i].as_type());
                    }
                }
            } else if (expected) {
                TypePtr resolved = env_.resolve(expected);
                if (resolved && resolved->is<NamedType>() &&
                    resolved->as<NamedType>().name == name) {
                    const auto& expected_args = resolved->as<NamedType>().type_args;
                    for (size_t i = 0;
                         i < struct_def->type_params.size() && i < expected_args.size(); ++i) {
                        if (expected_args[i] && !expected_args[i]->is<ConstGenericType>()) {
                            field_subs[struct_def->type_params[i]] = expected_args[i];
                        }
                    }
                }
            }
        }

        // Check field expressions with expected field types for coercion
        // Also collect actual field value types for generic type inference
        std::unordered_map<std::string, TypePtr> field_value_types;
        for (const auto& [field_name, field_expr] : struct_expr.fields) {
            // Look up the expected field type
            TypePtr expected_field_type = nullptr;
            bool field_found = false;
            for (const auto& fld : struct_def->fields) {
                if (fld.name == field_name) {
                    expected_field_type =
                        field_subs.empty() ? fld.type : substitute_type(fld.type, field_subs);
                    field_found = true;
                    break;
                }
            }
            if (!field_found) {
                std::string type_kind = struct_def->is_union ? "union" : "struct";
                error("Unknown field '" + field_name + "' in " + type_kind + " '" + name + "'",
                      struct_expr.span, "T059");
            }
            auto val_type = check_expr(*field_expr, expected_field_type);
            field_value_types[field_name] = val_type;
        }

        // For unions: exactly one field must be provided
        // For structs: all fields without defaults must be provided
        if (struct_def->is_union) {
            if (provided_fields.empty()) {
                error("Union literal requires exactly one field initializer", struct_expr.span,
                      "T060");
            } else if (provided_fields.size() > 1) {
                error("Union literal can only initialize one field at a time", struct_expr.span,
                      "T060");
            }
        } else {
            // Regular struct - check all fields without defaults are provided
            // (unless struct update syntax is used with ..base)
            bool has_base = struct_expr.base.has_value();

            if (has_base) {
                // Check the base expression type matches
                auto base_type = check_expr(*struct_expr.base.value());
                auto base_name = type_to_string(base_type);
                if (base_name != name) {
                    error("Struct update base has type '" + base_name + "' but expected '" + name +
                              "'",
                          struct_expr.span, "T062");
                }
            } else {
                // No base - all fields without defaults must be provided
                for (const auto& fld : struct_def->fields) {
                    if (provided_fields.find(fld.name) == provided_fields.end()) {
                        // Field is missing - check if it has a default
                        if (!fld.has_default) {
                            error("Missing field '" + fld.name +
                                      "' in struct literal (no default value)",
                                  struct_expr.span, "T061");
                        }
                    }
                }
            }
        }

        // Struct type - infer type arguments for generic structs
        std::vector<TypePtr> inferred_type_args;
        if (!struct_def->type_params.empty()) {
            // Check if explicit type args were provided
            if (struct_expr.generics.has_value() && !struct_expr.generics->args.empty()) {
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
                        auto const_type = std::make_shared<Type>();
                        const_type->kind =
                            ConstGenericType{std::to_string(const_val), make_i64(), const_val};
                        inferred_type_args.push_back(const_type);
                    } else if (arg.is_type()) {
                        inferred_type_args.push_back(resolve_type(*arg.as_type()));
                    }
                }
            } else {
                // Infer type args from field values
                std::unordered_map<std::string, TypePtr> param_subs;
                for (const auto& [field_name, val_type] : field_value_types) {
                    // Find the struct field definition to get the declared type
                    for (const auto& fld : struct_def->fields) {
                        if (fld.name == field_name && fld.type) {
                            // Match declared field type against actual value type
                            // to extract type parameter bindings
                            // E.g., field declared as `inner: T`, value is `ref I32`
                            //   -> T = ref I32
                            if (fld.type->is<NamedType>()) {
                                const auto& fld_named = fld.type->as<NamedType>();
                                if (fld_named.type_args.empty()) {
                                    for (const auto& tp : struct_def->type_params) {
                                        if (fld_named.name == tp) {
                                            param_subs[tp] = val_type;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
                // Build type_args in order of type_params
                for (const auto& tp : struct_def->type_params) {
                    auto it = param_subs.find(tp);
                    if (it != param_subs.end()) {
                        inferred_type_args.push_back(it->second);
                    }
                }
            }
        }

        auto type = std::make_shared<Type>();
        type->kind = NamedType{name, "", std::move(inferred_type_args)};
        return type;
    }

    // Check if it's a class type
    auto class_def = env_.lookup_class(name);
    if (class_def) {
        // Check field expressions with expected field types for coercion
        for (const auto& [field_name, field_expr] : struct_expr.fields) {
            // Look up the expected field type from class fields
            TypePtr expected_field_type = nullptr;
            for (const auto& class_field : class_def->fields) {
                if (class_field.name == field_name) {
                    expected_field_type = class_field.type;
                    break;
                }
            }
            check_expr(*field_expr, expected_field_type);
        }

        // Class type - return ClassType
        auto type = std::make_shared<Type>();
        type->kind = ClassType{name, "", {}};
        return type;
    }

    // Unknown type - still check expressions without expected types
    for (const auto& [field_name, field_expr] : struct_expr.fields) {
        check_expr(*field_expr);
    }

    error("Unknown struct or class: " + name, struct_expr.span, "T022");
    return make_unit();
}

/// True when `type` is fully known: no unbound type variable, no generic
/// parameter, and no bare name that is not a declared type. A bare name with
/// no module path and no type arguments that the environment does not know is
/// a type parameter of a library signature that leaked through an incomplete
/// substitution (for example the `U` of `map[U]` before the closure fixed it);
/// such a type must not be used as the context of a closure body.
/// Also used by check_call (expr_call.cpp) for constructor parameters.
auto is_known_type(TypeEnv& env, const TypePtr& type) -> bool {
    if (!type) {
        return false;
    }
    TypePtr resolved = env.resolve(type);
    if (!resolved) {
        return false;
    }
    if (resolved->is<TypeVar>() || resolved->is<GenericType>() ||
        resolved->is<ConstGenericType>()) {
        return false;
    }
    if (resolved->is<PrimitiveType>()) {
        return true;
    }
    if (resolved->is<NamedType>()) {
        const auto& named = resolved->as<NamedType>();
        if (named.type_args.empty() && named.module_path.empty() &&
            env.builtin_types().find(named.name) == env.builtin_types().end() &&
            !env.lookup_struct(named.name) && !env.lookup_enum(named.name) &&
            !env.lookup_class(named.name) && !env.lookup_interface(named.name) &&
            !env.lookup_type_alias(named.name)) {
            return false;
        }
        for (const auto& arg : named.type_args) {
            if (!is_known_type(env, arg)) {
                return false;
            }
        }
        return true;
    }
    if (resolved->is<RefType>()) {
        return is_known_type(env, resolved->as<RefType>().inner);
    }
    if (resolved->is<PtrType>()) {
        return is_known_type(env, resolved->as<PtrType>().inner);
    }
    if (resolved->is<ArrayType>()) {
        return is_known_type(env, resolved->as<ArrayType>().element);
    }
    if (resolved->is<SliceType>()) {
        return is_known_type(env, resolved->as<SliceType>().element);
    }
    if (resolved->is<TupleType>()) {
        for (const auto& elem : resolved->as<TupleType>().elements) {
            if (!is_known_type(env, elem)) {
                return false;
            }
        }
        return true;
    }
    if (resolved->is<FuncType>()) {
        const auto& func = resolved->as<FuncType>();
        for (const auto& param : func.params) {
            if (!is_known_type(env, param)) {
                return false;
            }
        }
        return is_known_type(env, func.return_type);
    }
    if (resolved->is<ClosureType>()) {
        const auto& clos = resolved->as<ClosureType>();
        for (const auto& param : clos.params) {
            if (!is_known_type(env, param)) {
                return false;
            }
        }
        return is_known_type(env, clos.return_type);
    }
    // dyn/impl behavior, class and interface types name declared entities.
    return true;
}

auto TypeChecker::check_closure(const parser::ClosureExpr& closure, TypePtr expected) -> TypePtr {
    // The expected function type, when the context gives one (a parameter of
    // type `func(A) -> R`, an annotated binding). Its known parts are the
    // context of the closure: an untyped parameter takes the expected
    // parameter type, and the body is checked against the expected return
    // type, so a bare literal in the body is typed by the context instead of
    // by the literal default. Unknown parts (a type parameter not fixed yet)
    // are left to unification after the body has been checked.
    const FuncType* expected_func = nullptr;
    if (expected) {
        TypePtr resolved_expected = env_.resolve(expected);
        if (resolved_expected && resolved_expected->is<FuncType>()) {
            expected_func = &resolved_expected->as<FuncType>();
            expected = resolved_expected; // keep the FuncType alive
        }
    }

    // Save parent scope to detect captures
    auto parent_scope = env_.current_scope();

    // Create a temporary empty scope for capture analysis
    env_.push_scope();
    auto temp_scope = env_.current_scope();

    // Collect captures BEFORE adding parameters to scope
    std::vector<CapturedVar> captures;
    collect_captures_from_expr(*closure.body, temp_scope, parent_scope, captures);

    // An expected type with a different arity is not this closure's context;
    // the mismatch is reported where the closure is used, as before.
    if (expected_func && expected_func->params.size() != closure.params.size()) {
        expected_func = nullptr;
    }

    // Define parameters in closure scope (reuse the same scope). An explicit
    // annotation always wins; an untyped parameter takes the expected
    // parameter type when that type is known.
    auto closure_scope = temp_scope;
    std::vector<TypePtr> param_types;
    for (size_t param_idx = 0; param_idx < closure.params.size(); ++param_idx) {
        const auto& [pattern, type_opt] = closure.params[param_idx];
        TypePtr ptype;
        if (type_opt) {
            ptype = resolve_type(**type_opt);
        } else if (expected_func && is_known_type(env_, expected_func->params[param_idx])) {
            ptype = env_.resolve(expected_func->params[param_idx]);
        } else {
            ptype = env_.fresh_type_var();
        }
        param_types.push_back(ptype);
        if (pattern->is<parser::IdentPattern>()) {
            auto& ident = pattern->as<parser::IdentPattern>();
            closure_scope->define(ident.name, ptype, ident.is_mut, pattern->span);
        }
    }

    // Store captured variable names in AST for codegen
    closure.captured_vars.clear();
    for (const auto& cap : captures) {
        closure.captured_vars.push_back(cap.name);
    }

    // Save the enclosing function's return type and set the closure's
    // return type so that `return` statements inside the closure body
    // are type-checked against the closure's declared return type.
    //
    // The body is checked against the closure's return type: the declared one
    // when the source writes it (it always wins), otherwise the expected
    // return type when the context knows it. A bare literal in the body, or
    // in a `return` inside it, is then typed by that context.
    TypePtr saved_return_type = current_return_type_;
    TypePtr body_expected = nullptr;
    if (closure.return_type) {
        current_return_type_ = resolve_type(**closure.return_type);
        body_expected = current_return_type_;
    } else if (expected_func && is_known_type(env_, expected_func->return_type)) {
        current_return_type_ = env_.resolve(expected_func->return_type);
        body_expected = current_return_type_;
    }

    auto body_type =
        body_expected ? check_expr(*closure.body, body_expected) : check_expr(*closure.body);
    TypePtr return_type = closure.return_type ? current_return_type_ : body_type;

    // Restore the enclosing function's return type
    current_return_type_ = saved_return_type;

    env_.pop_scope();

    // Store inferred types in AST for HIR builder to use (mutable annotations).
    // Use shared_ptr<void> for type erasure since parser headers can't include types headers.
    closure.inferred_param_types.clear();
    for (const auto& pt : param_types) {
        closure.inferred_param_types.push_back(std::static_pointer_cast<void>(pt));
    }
    closure.inferred_return_type = std::static_pointer_cast<void>(return_type);

    return make_closure(std::move(param_types), return_type, std::move(captures));
}

auto TypeChecker::check_try(const parser::TryExpr& try_expr) -> TypePtr {
    // The try operator (!) unwraps Outcome[T, E] or Maybe[T], propagating errors.
    // For Outcome[T, E], it returns T on Ok, or early-returns Err(E).
    // For Maybe[T], it returns T on Just, or early-returns/panics on Nothing.
    auto expr_type = check_expr(*try_expr.expr);

    if (!expr_type) {
        return make_unit();
    }

    // Check if it's a NamedType (Outcome or Maybe)
    if (expr_type->is<NamedType>()) {
        const auto& named = expr_type->as<NamedType>();

        // Handle Outcome[T, E] - returns T
        if (named.name == "Outcome" && named.type_args.size() >= 1) {
            return named.type_args[0]; // Return the T (success) type
        }

        // Handle Maybe[T] - returns T
        if (named.name == "Maybe" && named.type_args.size() >= 1) {
            return named.type_args[0]; // Return the T (Just value) type
        }
    }

    // If not Outcome or Maybe, report an error but continue with the original type
    // This allows partial compilation while flagging the issue
    error("try operator (!) can only be used on Outcome[T, E] or Maybe[T] types, got " +
              type_to_string(expr_type),
          try_expr.span, "T033");
    return expr_type;
}

void TypeChecker::collect_captures_from_expr(const parser::Expr& expr,
                                             std::shared_ptr<Scope> closure_scope,
                                             std::shared_ptr<Scope> parent_scope,
                                             std::vector<CapturedVar>& captures) {
    std::visit(
        [&](const auto& e) {
            using T = std::decay_t<decltype(e)>;

            if constexpr (std::is_same_v<T, parser::IdentExpr>) {
                // Check if this identifier is local to closure (parameter)
                auto local_sym = closure_scope->lookup_local(e.name);
                if (!local_sym.has_value() && parent_scope) {
                    // Not a closure parameter, check if it's in parent scope (captured)
                    auto parent_sym = parent_scope->lookup(e.name);
                    if (parent_sym.has_value()) {
                        // This is a captured variable - add it if not already captured
                        bool already_captured = false;
                        for (const auto& cap : captures) {
                            if (cap.name == e.name) {
                                already_captured = true;
                                break;
                            }
                        }
                        if (!already_captured) {
                            captures.push_back(
                                CapturedVar{e.name, parent_sym->type, parent_sym->is_mutable});
                        }
                    }
                }
            } else if constexpr (std::is_same_v<T, parser::BinaryExpr>) {
                collect_captures_from_expr(*e.left, closure_scope, parent_scope, captures);
                collect_captures_from_expr(*e.right, closure_scope, parent_scope, captures);
            } else if constexpr (std::is_same_v<T, parser::UnaryExpr>) {
                collect_captures_from_expr(*e.operand, closure_scope, parent_scope, captures);
            } else if constexpr (std::is_same_v<T, parser::CallExpr>) {
                collect_captures_from_expr(*e.callee, closure_scope, parent_scope, captures);
                for (const auto& arg : e.args) {
                    collect_captures_from_expr(*arg, closure_scope, parent_scope, captures);
                }
            } else if constexpr (std::is_same_v<T, parser::BlockExpr>) {
                for (const auto& stmt : e.stmts) {
                    if (stmt->kind.index() == 3) { // ExprStmt
                        auto& expr_stmt = std::get<parser::ExprStmt>(stmt->kind);
                        collect_captures_from_expr(*expr_stmt.expr, closure_scope, parent_scope,
                                                   captures);
                    }
                }
                if (e.expr) {
                    collect_captures_from_expr(**e.expr, closure_scope, parent_scope, captures);
                }
            } else if constexpr (std::is_same_v<T, parser::IfExpr>) {
                collect_captures_from_expr(*e.condition, closure_scope, parent_scope, captures);
                collect_captures_from_expr(*e.then_branch, closure_scope, parent_scope, captures);
                if (e.else_branch) {
                    collect_captures_from_expr(**e.else_branch, closure_scope, parent_scope,
                                               captures);
                }
            } else if constexpr (std::is_same_v<T, parser::TernaryExpr>) {
                collect_captures_from_expr(*e.condition, closure_scope, parent_scope, captures);
                collect_captures_from_expr(*e.true_value, closure_scope, parent_scope, captures);
                collect_captures_from_expr(*e.false_value, closure_scope, parent_scope, captures);
            } else if constexpr (std::is_same_v<T, parser::ReturnExpr>) {
                if (e.value) {
                    collect_captures_from_expr(**e.value, closure_scope, parent_scope, captures);
                }
            }
            // Add more cases as needed for other expression types
        },
        expr.kind);
}

auto TypeChecker::check_path(const parser::PathExpr& path_expr, SourceSpan span) -> TypePtr {
    const auto& segments = path_expr.path.segments;

    if (segments.empty()) {
        return make_unit();
    }

    if (segments.size() == 1) {
        auto sym = env_.current_scope()->lookup(segments[0]);
        if (sym) {
            return sym->type;
        }
        auto func = env_.lookup_func(segments[0]);
        if (func) {
            return make_func(func->params, func->return_type);
        }

        // Check if this is a type name (for static method calls like List[T].new())
        auto struct_def = env_.lookup_struct(segments[0]);
        if (struct_def) {
            auto type = std::make_shared<Type>();
            // Apply generic arguments if provided
            std::vector<TypePtr> type_args;
            if (path_expr.generics) {
                for (const auto& arg : path_expr.generics->args) {
                    if (arg.is_type()) {
                        type_args.push_back(resolve_type(*arg.as_type()));
                    }
                }
            }
            type->kind = NamedType{segments[0], "", std::move(type_args)};
            return type;
        }

        auto enum_def = env_.lookup_enum(segments[0]);
        if (enum_def) {
            auto type = std::make_shared<Type>();
            std::vector<TypePtr> type_args;
            if (path_expr.generics) {
                for (const auto& arg : path_expr.generics->args) {
                    if (arg.is_type()) {
                        type_args.push_back(resolve_type(*arg.as_type()));
                    }
                }
            }
            type->kind = NamedType{segments[0], "", std::move(type_args)};
            return type;
        }

        // Check imported types from modules
        auto imported_path = env_.resolve_imported_symbol(segments[0]);
        if (imported_path.has_value()) {
            std::string module_path;
            size_t pos = imported_path->rfind("::");
            if (pos != std::string::npos) {
                module_path = imported_path->substr(0, pos);
            }

            auto module = env_.get_module(module_path);
            if (module) {
                // Check if it's a struct
                auto struct_it = module->structs.find(segments[0]);
                if (struct_it != module->structs.end()) {
                    auto type = std::make_shared<Type>();
                    std::vector<TypePtr> type_args;
                    if (path_expr.generics) {
                        for (const auto& arg : path_expr.generics->args) {
                            if (arg.is_type()) {
                                type_args.push_back(resolve_type(*arg.as_type()));
                            }
                        }
                    }
                    type->kind = NamedType{segments[0], module_path, std::move(type_args)};
                    return type;
                }

                // Check if it's an enum
                auto enum_it = module->enums.find(segments[0]);
                if (enum_it != module->enums.end()) {
                    auto type = std::make_shared<Type>();
                    std::vector<TypePtr> type_args;
                    if (path_expr.generics) {
                        for (const auto& arg : path_expr.generics->args) {
                            if (arg.is_type()) {
                                type_args.push_back(resolve_type(*arg.as_type()));
                            }
                        }
                    }
                    type->kind = NamedType{segments[0], module_path, std::move(type_args)};
                    return type;
                }
            }
        }

        // Build error message with suggestions
        std::string msg = "Undefined: " + segments[0];
        auto all_names = get_all_known_names();
        auto similar = find_similar_names(segments[0], all_names);
        if (!similar.empty()) {
            msg += ". Did you mean: ";
            for (size_t i = 0; i < similar.size(); ++i) {
                if (i > 0)
                    msg += ", ";
                msg += "`" + similar[i] + "`";
            }
            msg += "?";
        }
        error(msg, span, "T207");
    }

    if (segments.size() == 2) {
        // Try function lookup with full path first (e.g., "Instant::now")
        std::string full_name = segments[0] + "::" + segments[1];
        auto func = env_.lookup_func(full_name);
        if (func) {
            return make_func(func->params, func->return_type);
        }

        // Then try enum variant lookup (local enums first)
        //
        // Resolution strategy (mirrors `bind_pattern` for phase0p C3):
        //   1. Local `lookup_enum(name)` — also searches all loaded modules
        //      via the registry fallback (checks both `enums` and `internal_enums`).
        //   2. If not found, resolve via the active import table and search
        //      the specific module's `enums` AND `internal_enums`. Without
        //      step 2's `internal_enums` check, non-`pub` enums imported via
        //      `use` could be pattern-matched (bind_pattern has the fallback)
        //      but could NOT be constructed (T056 "expected T, found ()").
        auto enum_def = env_.lookup_enum(segments[0]);
        std::string module_path = "";

        // If not found locally, check imports
        if (!enum_def) {
            auto imported_path = env_.resolve_imported_symbol(segments[0]);
            if (imported_path.has_value()) {
                size_t pos = imported_path->rfind("::");
                if (pos != std::string::npos) {
                    module_path = imported_path->substr(0, pos);
                    auto module = env_.get_module(module_path);
                    if (module) {
                        auto enum_it = module->enums.find(segments[0]);
                        if (enum_it != module->enums.end()) {
                            enum_def = enum_it->second;
                        } else {
                            auto internal_it = module->internal_enums.find(segments[0]);
                            if (internal_it != module->internal_enums.end()) {
                                enum_def = internal_it->second;
                            }
                        }
                    }
                }
            }
        }

        if (enum_def) {
            for (const auto& variant_pair : enum_def->variants) {
                if (variant_pair.first == segments[1]) {
                    // Get type arguments from path_expr.generics if provided
                    std::vector<TypePtr> type_args;
                    if (path_expr.generics) {
                        for (const auto& arg : path_expr.generics->args) {
                            if (arg.is_type()) {
                                type_args.push_back(resolve_type(*arg.as_type()));
                            }
                        }
                    }

                    auto enum_type = std::make_shared<Type>();
                    enum_type->kind = NamedType{segments[0], module_path, std::move(type_args)};

                    const auto& payload_types = variant_pair.second;
                    if (payload_types.empty()) {
                        // No payload - return enum type directly
                        return enum_type;
                    } else {
                        // Has payload - return function type: payload_types -> enum_type
                        return make_func(payload_types, enum_type);
                    }
                }
            }
        }

        // Try impl constant lookup (e.g., I32::MIN, I32::MAX)
        std::string qualified_name = segments[0] + "::" + segments[1];
        auto constant_sym = env_.current_scope()->lookup(qualified_name);
        if (constant_sym) {
            return constant_sym->type;
        }

        // Check module registry for impl constants from imported modules
        // This handles cases like AtomicBool::LOCK_FREE where the constant
        // is defined in an impl block in the module
        auto const_imported_path = env_.resolve_imported_symbol(segments[0]);
        if (const_imported_path.has_value()) {
            size_t const_pos = const_imported_path->rfind("::");
            if (const_pos != std::string::npos) {
                std::string const_module_path = const_imported_path->substr(0, const_pos);
                auto const_module = env_.get_module(const_module_path);
                if (const_module) {
                    auto const_it = const_module->constants.find(qualified_name);
                    if (const_it != const_module->constants.end()) {
                        // Convert tml_type to TypePtr
                        const std::string& tml_type = const_it->second.tml_type;
                        if (tml_type == "Bool") {
                            return make_primitive(PrimitiveKind::Bool);
                        } else if (tml_type == "I8") {
                            return make_primitive(PrimitiveKind::I8);
                        } else if (tml_type == "I16") {
                            return make_primitive(PrimitiveKind::I16);
                        } else if (tml_type == "I32") {
                            return make_primitive(PrimitiveKind::I32);
                        } else if (tml_type == "I64") {
                            return make_primitive(PrimitiveKind::I64);
                        } else if (tml_type == "I128") {
                            return make_primitive(PrimitiveKind::I128);
                        } else if (tml_type == "U8") {
                            return make_primitive(PrimitiveKind::U8);
                        } else if (tml_type == "U16") {
                            return make_primitive(PrimitiveKind::U16);
                        } else if (tml_type == "U32") {
                            return make_primitive(PrimitiveKind::U32);
                        } else if (tml_type == "U64") {
                            return make_primitive(PrimitiveKind::U64);
                        } else if (tml_type == "U128") {
                            return make_primitive(PrimitiveKind::U128);
                        } else if (tml_type == "F32") {
                            return make_primitive(PrimitiveKind::F32);
                        } else if (tml_type == "F64") {
                            return make_primitive(PrimitiveKind::F64);
                        }
                        // For other types, create a named type
                        auto type = std::make_shared<Type>();
                        type->kind = NamedType{tml_type, const_module_path, {}};
                        return type;
                    }
                }
            }
        }

        // Also check for primitive type constants directly
        // This handles cases where the constant wasn't registered in scope
        // but the type is a known primitive
        if (segments[1] == "MIN" || segments[1] == "MAX") {
            static const std::unordered_map<std::string, PrimitiveKind> primitive_kinds = {
                {"I8", PrimitiveKind::I8},     {"I16", PrimitiveKind::I16},
                {"I32", PrimitiveKind::I32},   {"I64", PrimitiveKind::I64},
                {"I128", PrimitiveKind::I128}, {"U8", PrimitiveKind::U8},
                {"U16", PrimitiveKind::U16},   {"U32", PrimitiveKind::U32},
                {"U64", PrimitiveKind::U64},   {"U128", PrimitiveKind::U128}};
            auto prim_it = primitive_kinds.find(segments[0]);
            if (prim_it != primitive_kinds.end()) {
                return make_primitive(prim_it->second);
            }
        }

        // Check for class static field access (e.g., Counter::count)
        auto class_def = env_.lookup_class(segments[0]);
        if (class_def.has_value()) {
            for (const auto& field : class_def->fields) {
                if (field.name == segments[1] && field.is_static) {
                    return field.type;
                }
            }
        }
    }

    // Handle N-segment fully-qualified paths (3+ segments).
    // e.g., compiler::parser::parse_stmt::parse_stmt(tokens, pos)
    // Module path = all segments except the last, joined with "::".
    // Function name = last segment.
    // Modules are loaded on demand via load_native_module() so that FQN
    // cross-module calls work even without an explicit `use` import, which
    // is the only way to break mutual parse_expr ↔ parse_stmt cycles in TML.
    if (segments.size() >= 3) {
        const std::string& func_name = segments.back();
        std::string module_path;
        for (size_t i = 0; i + 1 < segments.size(); ++i) {
            if (i > 0)
                module_path += "::";
            module_path += segments[i];
        }
        // Load the module on demand if not yet registered (silent to suppress warnings).
        env_.load_native_module(module_path, /*silent=*/true);
        auto module = env_.get_module(module_path);
        if (module) {
            auto func_it = module->functions.find(func_name);
            if (func_it != module->functions.end()) {
                return make_func(func_it->second.params, func_it->second.return_type);
            }
        }
    }

    return make_unit();
}

} // namespace tml::types
