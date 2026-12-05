TML_MODULE("compiler")

//! # Type Checker - Control Flow
//!
//! This file implements type checking for control flow expressions.
//!
//! ## Conditional Expressions
//!
//! | Expression   | Handler          | Condition Type | Result Type       |
//! |--------------|------------------|----------------|-------------------|
//! | `if`         | `check_if`       | Bool           | then_type or Unit |
//! | `if cond ? a : b` | `check_ternary` | Bool      | unified branches  |
//! | `if let`     | `check_if_let`   | Pattern match  | then_type or Unit |
//! | `when`       | `check_when`     | Pattern match  | unified arms      |
//!
//! ## Loop Expressions
//!
//! | Expression | Handler       | Return Type |
//! |------------|---------------|-------------|
//! | `loop`     | `check_loop`  | Unit        |
//! | `for in`   | `check_for`   | Unit        |
//!
//! ## Control Flow
//!
//! | Expression | Handler         | Return Type |
//! |------------|-----------------|-------------|
//! | `return`   | `check_return`  | Never       |
//! | `break`    | `check_break`   | Never       |
//! | `to/through` | `check_range` | Range[T] / RangeInclusive[T] |

#include "types/checker.hpp"

#include "lexer/token.hpp"
#include "thir/exhaustiveness.hpp"

#include <functional>

namespace tml::types {

// Forward declarations from helpers.cpp
bool is_integer_type(const TypePtr& type);

// ============================================================================
// Exhaustiveness support (phase0d)
// ============================================================================
//
// The THIR exhaustiveness engine (compiler/src/thir/exhaustiveness.cpp) is the
// project's only Maranget-usefulness implementation, but it historically ran
// only during HIR->THIR lowering — a layer `tml check` never reaches — and its
// output was demoted to a spanless log line. These helpers drive that same
// engine from the type-check phase so a non-exhaustive `when` becomes a real,
// deny-by-default diagnostic (T087) on every path.
//
// To reuse the engine we build THIR patterns straight from the AST. The
// conversion is deliberately conservative: any pattern we cannot confidently
// model (ranges, arrays, nested or-patterns, non-bool literals, unresolved
// enums) collapses to a wildcard. A wildcard can only ever make a match look
// *more* covered, so uncertainty produces false negatives (a missed error),
// never a false positive (a spurious error on exhaustive code).
namespace {

/// A scrutinee type resolved to its underlying enum definition, following one
/// level of type-alias indirection (e.g. `CryptoResult[T]` -> `Outcome[T, E]`).
struct ResolvedEnum {
    EnumDef def;
    std::string name;             ///< Underlying enum name (post-alias).
    std::vector<TypePtr> type_args; ///< Concrete type arguments in scope.
};

auto resolve_enum(const TypeEnv& env, const TypePtr& type) -> std::optional<ResolvedEnum> {
    if (!type || !type->is<NamedType>()) {
        return std::nullopt;
    }
    const auto& named = type->as<NamedType>();

    if (auto def = env.lookup_enum(named.name)) {
        return ResolvedEnum{*def, named.name, named.type_args};
    }

    // One level of type-alias resolution to an enum target.
    auto alias = env.lookup_type_alias(named.name);
    if (alias && (*alias)->is<NamedType>()) {
        const auto& an = (*alias)->as<NamedType>();
        if (auto def = env.lookup_enum(an.name)) {
            std::vector<TypePtr> args = an.type_args;
            auto alias_generics = env.lookup_type_alias_generics(named.name);
            if (alias_generics && !alias_generics->empty()) {
                std::unordered_map<std::string, TypePtr> subs;
                for (size_t i = 0; i < alias_generics->size() && i < named.type_args.size(); ++i) {
                    subs[(*alias_generics)[i]] = named.type_args[i];
                }
                for (auto& a : args) {
                    a = substitute_type(a, subs);
                }
            }
            return ResolvedEnum{*def, an.name, std::move(args)};
        }
    }
    return std::nullopt;
}

auto exh_wildcard(SourceSpan span) -> thir::ThirPatternPtr {
    auto p = std::make_unique<thir::ThirPattern>();
    p->kind = thir::ThirWildcardPattern{thir::INVALID_THIR_ID, span};
    return p;
}

/// Build a THIR enum-variant pattern for exhaustiveness, resolving the variant
/// index and (optionally) converting the payload against the variant's
/// generically-substituted field types. Returns a wildcard if the enum or the
/// variant cannot be resolved (safe: over-covers, never over-fires).
auto exh_enum_pattern(const TypeEnv& env, const std::string& variant_name,
                      const std::optional<std::vector<parser::PatternPtr>>& payload,
                      const TypePtr& expected, SourceSpan span,
                      const std::function<thir::ThirPatternPtr(const parser::Pattern&,
                                                               const TypePtr&)>& convert)
    -> thir::ThirPatternPtr {
    auto re = resolve_enum(env, expected);
    if (!re) {
        return exh_wildcard(span);
    }
    int variant_index = -1;
    const std::vector<TypePtr>* variant_fields = nullptr;
    for (size_t i = 0; i < re->def.variants.size(); ++i) {
        if (re->def.variants[i].first == variant_name) {
            variant_index = static_cast<int>(i);
            variant_fields = &re->def.variants[i].second;
            break;
        }
    }
    if (variant_index < 0) {
        return exh_wildcard(span);
    }

    // Substitution map: enum type params -> concrete args in scope.
    std::unordered_map<std::string, TypePtr> subs;
    for (size_t i = 0; i < re->def.type_params.size() && i < re->type_args.size(); ++i) {
        subs[re->def.type_params[i]] = re->type_args[i];
    }

    std::optional<std::vector<thir::ThirPatternPtr>> thir_payload;
    if (payload && variant_fields && payload->size() == variant_fields->size()) {
        std::vector<thir::ThirPatternPtr> subs_payload;
        for (size_t i = 0; i < payload->size(); ++i) {
            TypePtr field_ty = substitute_type((*variant_fields)[i], subs);
            subs_payload.push_back(convert(*(*payload)[i], field_ty));
        }
        thir_payload = std::move(subs_payload);
    }

    auto p = std::make_unique<thir::ThirPattern>();
    p->kind = thir::ThirEnumPattern{thir::INVALID_THIR_ID, re->name,       variant_name,
                                    variant_index,         std::move(thir_payload), expected,
                                    span};
    return p;
}

/// Recursively convert an AST pattern into a THIR pattern suitable for the
/// exhaustiveness engine. `expected` is the type the pattern matches against.
auto to_thir_pattern(const TypeEnv& env, const parser::Pattern& pat, const TypePtr& expected)
    -> thir::ThirPatternPtr {
    std::function<thir::ThirPatternPtr(const parser::Pattern&, const TypePtr&)> recurse =
        [&](const parser::Pattern& p, const TypePtr& ty) -> thir::ThirPatternPtr {
        return to_thir_pattern(env, p, ty);
    };

    if (pat.is<parser::WildcardPattern>()) {
        return exh_wildcard(pat.span);
    }

    if (pat.is<parser::IdentPattern>()) {
        // A capitalized identifier may name a nullary enum variant of the
        // scrutinee enum (the bare `Nothing` / `Red` idiom). Otherwise it is a
        // plain binding, which covers everything like a wildcard.
        const auto& ip = pat.as<parser::IdentPattern>();
        if (auto re = resolve_enum(env, expected)) {
            for (const auto& v : re->def.variants) {
                if (v.first == ip.name && v.second.empty()) {
                    return exh_enum_pattern(env, ip.name, std::nullopt, expected, pat.span, recurse);
                }
            }
        }
        return exh_wildcard(pat.span);
    }

    if (pat.is<parser::LiteralPattern>()) {
        // Only boolean literals contribute to a finite (exhaustible) domain.
        // Every other literal collapses to a wildcard (safe over-cover).
        const auto& lp = pat.as<parser::LiteralPattern>();
        if (lp.literal.kind == lexer::TokenKind::BoolLiteral &&
            std::holds_alternative<bool>(lp.literal.value)) {
            auto p = std::make_unique<thir::ThirPattern>();
            p->kind = thir::ThirLiteralPattern{thir::INVALID_THIR_ID,
                                               std::get<bool>(lp.literal.value), expected, pat.span};
            return p;
        }
        return exh_wildcard(pat.span);
    }

    if (pat.is<parser::EnumPattern>()) {
        const auto& ep = pat.as<parser::EnumPattern>();
        std::string variant_name =
            ep.path.segments.empty() ? std::string{} : ep.path.segments.back();
        return exh_enum_pattern(env, variant_name, ep.payload, expected, pat.span, recurse);
    }

    if (pat.is<parser::TuplePattern>()) {
        const auto& tp = pat.as<parser::TuplePattern>();
        std::vector<TypePtr> elem_types;
        if (expected && expected->is<TupleType>()) {
            elem_types = expected->as<TupleType>().elements;
        }
        std::vector<thir::ThirPatternPtr> elems;
        for (size_t i = 0; i < tp.elements.size(); ++i) {
            TypePtr et = i < elem_types.size() ? elem_types[i] : nullptr;
            elems.push_back(recurse(*tp.elements[i], et));
        }
        auto p = std::make_unique<thir::ThirPattern>();
        p->kind = thir::ThirTuplePattern{thir::INVALID_THIR_ID, std::move(elems), expected,
                                         pat.span};
        return p;
    }

    if (pat.is<parser::StructPattern>()) {
        const auto& sp = pat.as<parser::StructPattern>();
        std::string struct_name = sp.path.segments.empty() ? std::string{} : sp.path.segments.back();

        // A struct-shaped pattern whose head names an enum variant is an enum
        // struct-variant (`Branch { value }`). Model it as its variant with
        // wildcard fields so it fully covers that variant (the field patterns
        // are irrelevant to enum-level exhaustiveness).
        if (auto re = resolve_enum(env, expected)) {
            for (size_t i = 0; i < re->def.variants.size(); ++i) {
                if (re->def.variants[i].first == struct_name) {
                    std::vector<thir::ThirPatternPtr> wild_payload;
                    for (size_t k = 0; k < re->def.variants[i].second.size(); ++k) {
                        wild_payload.push_back(exh_wildcard(pat.span));
                    }
                    auto p = std::make_unique<thir::ThirPattern>();
                    p->kind = thir::ThirEnumPattern{thir::INVALID_THIR_ID,
                                                    re->name,
                                                    struct_name,
                                                    static_cast<int>(i),
                                                    std::move(wild_payload),
                                                    expected,
                                                    pat.span};
                    return p;
                }
            }
        }

        std::unordered_map<std::string, TypePtr> field_types;
        if (auto sd = env.lookup_struct(struct_name)) {
            for (const auto& f : sd->fields) {
                field_types[f.name] = f.type;
            }
        }
        std::vector<std::pair<std::string, thir::ThirPatternPtr>> fields;
        for (const auto& [fname, fpat] : sp.fields) {
            auto it = field_types.find(fname);
            TypePtr ft = it != field_types.end() ? it->second : nullptr;
            fields.emplace_back(fname, recurse(*fpat, ft));
        }
        auto p = std::make_unique<thir::ThirPattern>();
        p->kind = thir::ThirStructPattern{thir::INVALID_THIR_ID, struct_name, std::move(fields),
                                          sp.has_rest, expected, pat.span};
        return p;
    }

    // OrPattern (nested), RangePattern, ArrayPattern, and anything else collapse
    // to a wildcard: we cannot model them precisely, so we over-cover rather
    // than risk a spurious "non-exhaustive" error.
    return exh_wildcard(pat.span);
}

} // namespace

void TypeChecker::check_when_exhaustiveness(const parser::WhenExpr& when, TypePtr scrutinee_type) {
    if (!scrutinee_type) {
        return;
    }
    TypePtr resolved = env_.resolve(scrutinee_type);

    // Enforcement is scoped to finite-constructor scrutinees: enums (excluding
    // @flags, whose values are combinable) and bool. Integer/string/char/float,
    // struct, tuple, slice and generic scrutinees keep their existing rules so
    // the check does not over-fire.
    TypePtr engine_type;
    if (auto re = resolve_enum(env_, resolved)) {
        if (re->def.is_flags) {
            return;
        }
        engine_type = std::make_shared<Type>(Type{NamedType{re->name, {}, re->type_args}});
    } else if (resolved && resolved->is<PrimitiveType>() &&
               resolved->as<PrimitiveType>().kind == PrimitiveKind::Bool) {
        engine_type = resolved;
    } else {
        return;
    }

    // Collect one coverage pattern per unguarded arm. A guarded arm may fail its
    // guard at runtime, so it cannot be relied upon to cover its constructor
    // (matches Rust E0004). Top-level or-patterns are flattened into separate
    // coverage patterns so each alternative counts.
    std::vector<thir::ThirPatternPtr> patterns;
    for (const auto& arm : when.arms) {
        if (arm.guard || !arm.pattern) {
            continue;
        }
        const auto& p = *arm.pattern;
        if (p.is<parser::OrPattern>()) {
            for (const auto& alt : p.as<parser::OrPattern>().patterns) {
                patterns.push_back(to_thir_pattern(env_, *alt, engine_type));
            }
        } else {
            patterns.push_back(to_thir_pattern(env_, p, engine_type));
        }
    }

    thir::ExhaustivenessChecker checker(env_);
    auto missing = checker.check_patterns(patterns, engine_type);
    if (missing.empty()) {
        return;
    }

    std::string joined;
    for (size_t i = 0; i < missing.size(); ++i) {
        if (i > 0) {
            joined += ", ";
        }
        joined += missing[i];
    }
    std::string note = "add the missing arm(s) — " + joined +
                       " — or an `_ => ...` catch-all to cover every case";
    errors_.push_back(TypeError{"non-exhaustive `when`: missing " + joined, when.span, {note},
                                "T087"});
}

auto TypeChecker::check_if(const parser::IfExpr& if_expr, TypePtr expected) -> TypePtr {
    auto cond_type = check_expr(*if_expr.condition);
    if (!types_equal(env_.resolve(cond_type), make_bool())) {
        error("If condition must be Bool", if_expr.condition->span, "T014");
    }

    // With an `else`, the value of the `if` is the value of a branch, so the
    // expected type of the `if` is the expected type of each branch. Without
    // one the `if` is Unit and its branch value is discarded.
    if (expected && if_expr.else_branch) {
        auto then_type = check_expr(*if_expr.then_branch, expected);
        check_expr(**if_expr.else_branch, expected);
        return then_type;
    }

    auto then_type = check_expr(*if_expr.then_branch);

    if (if_expr.else_branch) {
        check_expr(**if_expr.else_branch);
        return then_type;
    }

    return make_unit();
}

auto TypeChecker::check_ternary(const parser::TernaryExpr& ternary, TypePtr expected) -> TypePtr {
    // Check condition is Bool
    auto cond_type = check_expr(*ternary.condition);
    if (!types_equal(env_.resolve(cond_type), make_bool())) {
        error("Ternary condition must be Bool", ternary.condition->span, "T014");
    }

    // Check both branches and ensure they return the same type. The expected
    // type of the ternary is the expected type of each branch.
    auto true_type =
        expected ? check_expr(*ternary.true_value, expected) : check_expr(*ternary.true_value);
    auto false_type =
        expected ? check_expr(*ternary.false_value, expected) : check_expr(*ternary.false_value);

    // Handle Never type coercion:
    // - Never coerces to any type (it's a bottom type)
    if (is_never(true_type)) {
        return false_type;
    }
    if (is_never(false_type)) {
        return true_type;
    }

    // Both branches must have the same type
    if (!types_equal(env_.resolve(true_type), env_.resolve(false_type))) {
        error("Ternary branches must have the same type", ternary.span, "T015");
    }

    return true_type;
}

auto TypeChecker::check_if_let(const parser::IfLetExpr& if_let, TypePtr expected) -> TypePtr {
    // Type check the scrutinee
    auto scrutinee_type = check_expr(*if_let.scrutinee);

    // As for `if`: with an `else`, the expected type reaches both branches.
    const bool branches_expected = expected && if_let.else_branch;

    // Type check the then branch with pattern bindings in scope
    env_.push_scope();
    bind_pattern(*if_let.pattern, scrutinee_type);
    auto then_type = branches_expected ? check_expr(*if_let.then_branch, expected)
                                       : check_expr(*if_let.then_branch);
    env_.pop_scope();

    // Type check the else branch if present
    if (if_let.else_branch) {
        if (branches_expected) {
            check_expr(**if_let.else_branch, expected);
        } else {
            check_expr(**if_let.else_branch);
        }
        return then_type;
    }

    return make_unit();
}

auto TypeChecker::check_when(const parser::WhenExpr& when, TypePtr expected) -> TypePtr {
    auto scrutinee_type = check_expr(*when.scrutinee);
    TypePtr result_type = nullptr;

    for (const auto& arm : when.arms) {
        env_.push_scope();
        bind_pattern(*arm.pattern, scrutinee_type);

        if (arm.guard) {
            check_expr(**arm.guard);
        }

        // The expected type of the `when` is the expected type of every arm.
        // Without one, pass the accumulated result_type as expected type for
        // the arm body: integer literals in later arms then match the type
        // established by the first arm (e.g., 0 infers as I32 not I64).
        auto arm_type = expected      ? check_expr(*arm.body, expected)
                        : result_type ? check_expr(*arm.body, result_type)
                                      : check_expr(*arm.body);

        // Unify arm types with Never type coercion:
        // - Never type coerces to any type (it's a bottom type)
        // - If result_type is Never, take the new arm's type
        // - If arm_type is Never, keep the existing result_type
        if (!result_type) {
            result_type = arm_type;
        } else if (is_never(result_type)) {
            // Previous result was Never, take this arm's type
            result_type = arm_type;
        } else if (!is_never(arm_type)) {
            // Both types are non-Never, they should match
            auto resolved_result = env_.resolve(result_type);
            auto resolved_arm = env_.resolve(arm_type);
            if (!types_equal(resolved_result, resolved_arm)) {
                error("When arm type mismatch: expected " + type_to_string(resolved_result) +
                          ", found " + type_to_string(resolved_arm),
                      arm.body->span, "T015");
            }
        }
        // If arm_type is Never, keep result_type as-is

        env_.pop_scope();
    }

    // phase0d: enforce pattern exhaustiveness as a real check-time diagnostic.
    check_when_exhaustiveness(when, scrutinee_type);

    return result_type ? result_type : make_unit();
}

auto TypeChecker::check_loop(const parser::LoopExpr& loop) -> TypePtr {
    loop_depth_++;

    // Handle loop variable declaration: loop (var i: I64 < N)
    if (loop.loop_var.has_value()) {
        env_.push_scope();
        const auto& var_decl = *loop.loop_var;
        TypePtr var_type = resolve_type(*var_decl.type);
        env_.current_scope()->define(var_decl.name, var_type, true /* mutable */, var_decl.span);
    }

    // Check condition (required in new syntax)
    check_expr(*loop.condition);

    // Check body
    check_expr(*loop.body);

    if (loop.loop_var.has_value()) {
        env_.pop_scope();
    }

    loop_depth_--;
    return make_unit();
}

auto TypeChecker::check_for(const parser::ForExpr& for_expr) -> TypePtr {
    loop_depth_++;
    env_.push_scope();

    auto iter_type = check_expr(*for_expr.iter);

    // Extract element type from slice or collection for pattern binding
    TypePtr element_type = make_unit();
    if (iter_type->is<SliceType>()) {
        element_type = iter_type->as<SliceType>().element;
    } else if (iter_type->is<NamedType>()) {
        // Check if it's a collection type (List, HashMap, Buffer, Vec)
        const auto& named = iter_type->as<NamedType>();
        if ((named.name == "Range" || named.name == "RangeInclusive" ||
             named.name == "RangeFrom") &&
            !named.type_args.empty()) {
            // Range[T] / RangeInclusive[T] / RangeFrom[T] — element type is T
            element_type = named.type_args[0];
        } else if (named.name == "List" || named.name == "Vec" || named.name == "Buffer") {
            // For List/Vec/Buffer, elements are I32 (stored as i64 but converted)
            element_type = make_primitive(PrimitiveKind::I32);
        } else if (named.name == "HashMap") {
            // For HashMap iteration, we get values (I32)
            element_type = make_primitive(PrimitiveKind::I32);
        } else if (env_.type_implements(named.name, "Iterator")) {
            // Any type implementing Iterator: extract Item from next() return type
            // next() returns Maybe[Item], so we unwrap the type arg of Maybe
            auto next_sig = env_.lookup_func(named.name + "::next");
            if (next_sig && next_sig->return_type && next_sig->return_type->is<NamedType>()) {
                const auto& ret_named = next_sig->return_type->as<NamedType>();
                if ((ret_named.name == "Maybe" || ret_named.name == "Option") &&
                    !ret_named.type_args.empty()) {
                    element_type = ret_named.type_args[0];
                } else {
                    element_type = next_sig->return_type;
                }
                // Substitute generic type params from the concrete iterator type.
                // E.g. BTreeMapIter[I64, I64]::next() -> Maybe[MapEntry[K, V]]
                //   => substitute K->I64, V->I64 => MapEntry[I64, I64]
                if (!named.type_args.empty()) {
                    auto struct_def = env_.lookup_struct(named.name);
                    if (struct_def && struct_def->type_params.size() == named.type_args.size()) {
                        std::unordered_map<std::string, TypePtr> subs;
                        for (size_t i = 0; i < struct_def->type_params.size(); ++i) {
                            subs[struct_def->type_params[i]] = named.type_args[i];
                        }
                        element_type = substitute_type(element_type, subs);
                    }
                }
            } else {
                element_type = make_unit();
            }
        } else if (env_.type_implements(named.name, "IntoIterator")) {
            // Types implementing IntoIterator (e.g. BTreeMap) are usable in
            // for-in via the desugaring `for x in expr` =>
            // `for x in expr.into_iter()`. Element type comes from the
            // iterator's `next()` return.
            auto into_iter_sig = env_.lookup_func(named.name + "::into_iter");
            if (into_iter_sig && into_iter_sig->return_type &&
                into_iter_sig->return_type->is<NamedType>()) {
                const auto& iter_named = into_iter_sig->return_type->as<NamedType>();
                auto next_sig = env_.lookup_func(iter_named.name + "::next");
                if (next_sig && next_sig->return_type &&
                    next_sig->return_type->is<NamedType>()) {
                    const auto& ret_named = next_sig->return_type->as<NamedType>();
                    if ((ret_named.name == "Maybe" || ret_named.name == "Option") &&
                        !ret_named.type_args.empty()) {
                        element_type = ret_named.type_args[0];
                    } else {
                        element_type = next_sig->return_type;
                    }
                    // Substitute from the collection's type args. BTreeMap[K,V]'s
                    // IntoIter is BTreeMapIter[K,V] with matching params, so we
                    // can reuse the collection's substitution map.
                    if (!named.type_args.empty()) {
                        auto struct_def = env_.lookup_struct(named.name);
                        if (struct_def &&
                            struct_def->type_params.size() == named.type_args.size()) {
                            std::unordered_map<std::string, TypePtr> subs;
                            for (size_t i = 0; i < struct_def->type_params.size(); ++i) {
                                subs[struct_def->type_params[i]] = named.type_args[i];
                            }
                            element_type = substitute_type(element_type, subs);
                        }
                    }
                } else {
                    element_type = make_unit();
                }
            } else {
                element_type = make_unit();
            }
        } else if (iter_type->is<PrimitiveType>()) {
            // Allow iteration over integer ranges (for i in 0 to 10)
            element_type = iter_type;
        } else {
            error("For loop requires slice or collection type, found: " + type_to_string(iter_type),
                  for_expr.span, "T050");
            element_type = make_unit();
        }
    } else if (iter_type->is<PrimitiveType>()) {
        // Allow iteration over integer ranges (for i in 0 to 10)
        element_type = iter_type;
    } else {
        error("For loop requires slice or collection type, found: " + type_to_string(iter_type),
              for_expr.span, "T050");
        element_type = make_unit();
    }

    bind_pattern(*for_expr.pattern, element_type);

    check_expr(*for_expr.body);

    env_.pop_scope();
    loop_depth_--;

    return make_unit();
}

auto TypeChecker::check_range(const parser::RangeExpr& range) -> TypePtr {
    // Check start expression (if present)
    TypePtr start_type = make_primitive(PrimitiveKind::I64);
    if (range.start) {
        start_type = check_expr(**range.start);
        if (!is_integer_type(start_type)) {
            error("Range start must be an integer type", range.span, "T051");
        }
    }

    // Check end expression (if present)
    TypePtr end_type = make_primitive(PrimitiveKind::I64);
    if (range.end) {
        end_type = check_expr(**range.end);
        if (!is_integer_type(end_type)) {
            error("Range end must be an integer type", range.span, "T051");
        }
    }

    // Determine the element type T for Range[T] / RangeInclusive[T].
    // Use the start type if present, otherwise the end type.
    // Both default to I64 if neither is present.
    TypePtr elem_type = range.start ? start_type : end_type;

    // Return Range[T] for exclusive (..) or RangeInclusive[T] for inclusive (..=/through)
    std::string range_type_name = range.inclusive ? "RangeInclusive" : "Range";
    auto result = std::make_shared<Type>();
    result->kind = NamedType{range_type_name, "", {elem_type}};
    return result;
}

// Forward declaration from helpers.cpp
bool types_compatible(const TypePtr& expected, const TypePtr& actual);

auto TypeChecker::check_return(const parser::ReturnExpr& ret) -> TypePtr {
    TypePtr value_type = make_unit();
    if (ret.value) {
        // Pass expected return type so array literals can infer their size
        // and so generic enum constructors (e.g. Just(1)) can pick up T from
        // the enclosing function signature.
        value_type = check_expr(**ret.value, current_return_type_);
    }

    // Check return type matches function signature
    if (current_return_type_) {
        TypePtr resolved_expected = env_.resolve(current_return_type_);
        TypePtr resolved_actual = env_.resolve(value_type);

        if (!types_compatible(resolved_expected, resolved_actual)) {
            error("Return type mismatch: expected " + type_to_string(resolved_expected) +
                      ", found " + type_to_string(resolved_actual),
                  SourceSpan{}, "T016");
        }
    }

    return make_never();
}

auto TypeChecker::check_break(const parser::BreakExpr& brk) -> TypePtr {
    if (loop_depth_ == 0) {
        error("break outside of loop", SourceSpan{}, "T030");
    }
    if (brk.value) {
        check_expr(**brk.value);
    }
    return make_never();
}

} // namespace tml::types
