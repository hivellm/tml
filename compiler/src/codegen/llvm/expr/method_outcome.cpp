TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Outcome[T, E] Methods
//!
//! This file implements methods for the `Outcome[T, E]` result type.
//!
//! ## Methods
//!
//! | Method       | Signature                 | Description             |
//! |--------------|---------------------------|-------------------------|
//! | `is_ok`      | `() -> Bool`              | Check if Ok variant     |
//! | `is_err`     | `() -> Bool`              | Check if Err variant    |
//! | `unwrap`     | `() -> T`                 | Extract value or panic  |
//! | `unwrap_err` | `() -> E`                 | Extract error or panic  |
//! | `ok`         | `() -> Maybe[T]`          | Convert to Maybe        |
//! | `err`        | `() -> Maybe[E]`          | Get error as Maybe      |

#include "codegen/llvm/llvm_ir_gen.hpp"

namespace tml::codegen {

// Helper: extract the effective value expression from a closure body.
// See method_maybe.cpp for the canonical version.
static const parser::Expr& get_closure_value_expr_outcome(const parser::Expr& body) {
    if (body.is<parser::BlockExpr>()) {
        const auto& block = body.as<parser::BlockExpr>();
        if (block.stmts.size() == 1 && !block.expr.has_value()) {
            const auto& stmt = *block.stmts[0];
            if (stmt.is<parser::ExprStmt>()) {
                const auto& expr_stmt = stmt.as<parser::ExprStmt>();
                if (expr_stmt.expr->is<parser::ReturnExpr>()) {
                    const auto& ret = expr_stmt.expr->as<parser::ReturnExpr>();
                    if (ret.value.has_value()) {
                        return *ret.value.value();
                    }
                }
            }
        }
        if (block.stmts.empty() && block.expr.has_value()) {
            // If the trailing expression is itself a ReturnExpr, unwrap it
            if (block.expr.value()->is<parser::ReturnExpr>()) {
                const auto& ret = block.expr.value()->as<parser::ReturnExpr>();
                if (ret.value.has_value()) {
                    return *ret.value.value();
                }
            }
            return *block.expr.value();
        }
    }
    if (body.is<parser::ReturnExpr>()) {
        const auto& ret = body.as<parser::ReturnExpr>();
        if (ret.value.has_value()) {
            return *ret.value.value();
        }
    }
    return body;
}

auto LLVMIRGen::gen_outcome_method(const parser::MethodCallExpr& call, const std::string& receiver,
                                   const std::string& enum_type_name, const std::string& tag_val,
                                   const types::NamedType& named) -> std::optional<std::string> {
    const std::string& method = call.method;

    // is_ok() -> Bool (tag == 0)
    if (method == "is_ok") {
        emit_coverage("Outcome::is_ok");
        std::string result = fresh_reg();
        emit_line("  " + result + " = icmp eq i32 " + tag_val + ", 0");
        last_expr_type_ = "i1";
        return result;
    }

    // is_err() -> Bool (tag == 1)
    if (method == "is_err") {
        emit_coverage("Outcome::is_err");
        std::string result = fresh_reg();
        emit_line("  " + result + " = icmp eq i32 " + tag_val + ", 1");
        last_expr_type_ = "i1";
        return result;
    }

    types::TypePtr ok_type = named.type_args[0];
    types::TypePtr err_type = named.type_args[1];
    std::string ok_llvm_type = llvm_type_from_semantic(ok_type, true);
    std::string err_llvm_type = llvm_type_from_semantic(err_type, true);

    // The type checker's resolved type for this call (Outcome[U, E] for map,
    // U for map_or, Outcome[T, F] for map_err/or_else, ...). It is the one
    // source of the type a closure or function reference inlined below
    // produces: the result slot and the result value take it. nullptr when
    // there is no complete record (a library body checked in another
    // environment, or an optional-chained call whose record is the flattened
    // chain type); the method then falls back to the closure's declared
    // return type, then to its previous behaviour.
    auto checked_call_type = [&]() -> types::TypePtr {
        return call.optional_chain ? nullptr : checker_result_type(&call);
    };
    // The closure's declared return type, when the source writes one.
    auto declared_return_type = [&](const parser::Expr& arg) -> types::TypePtr {
        if (arg.is<parser::ClosureExpr>()) {
            const auto& closure = arg.as<parser::ClosureExpr>();
            if (closure.return_type) {
                return resolve_parser_type_with_subs(**closure.return_type, current_type_subs_);
            }
        }
        return nullptr;
    };
    // A value of the Outcome type `outcome_llvm_type` with variant `tag`
    // (0 = Ok, 1 = Err) carrying `payload_val` of type `payload_llvm_type`.
    auto build_outcome = [&](const std::string& outcome_llvm_type, int tag,
                             const std::string& payload_llvm_type,
                             const std::string& payload_val) -> std::string {
        std::string slot = fresh_reg();
        emit_line("  " + slot + " = alloca " + outcome_llvm_type);
        std::string tag_ptr = fresh_reg();
        emit_line("  " + tag_ptr + " = getelementptr inbounds " + outcome_llvm_type + ", ptr " +
                  slot + ", i32 0, i32 0");
        emit_line("  store i32 " + std::to_string(tag) + ", ptr " + tag_ptr);
        // A Unit payload (`Outcome[Unit, E]`'s Ok) carries no data to store.
        if (payload_llvm_type != "void" && payload_llvm_type != "{}") {
            std::string data_ptr = fresh_reg();
            emit_line("  " + data_ptr + " = getelementptr inbounds " + outcome_llvm_type +
                      ", ptr " + slot + ", i32 0, i32 1");
            emit_line("  store " + payload_llvm_type + " " + payload_val + ", ptr " + data_ptr);
        }
        std::string value = fresh_reg();
        emit_line("  " + value + " = load " + outcome_llvm_type + ", ptr " + slot);
        return value;
    };
    // The receiver's payload of variant `payload_llvm_type` (field 1).
    auto load_payload = [&](const std::string& payload_llvm_type) -> std::string {
        if (payload_llvm_type == "void") {
            return "undef"; // Unit payload: no data (build_outcome stores none)
        }
        std::string slot = fresh_reg();
        emit_line("  " + slot + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + slot);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  slot + ", i32 0, i32 1");
        std::string value = fresh_reg();
        emit_line("  " + value + " = load " + payload_llvm_type + ", ptr " + data_ptr);
        return value;
    };

    // unwrap() -> T (get the Ok value)
    if (method == "unwrap" || method == "expect") {
        emit_coverage(method == "expect" ? "Outcome::expect" : "Outcome::unwrap");
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string result = fresh_reg();
        emit_line("  " + result + " = load " + ok_llvm_type + ", ptr " + data_ptr);
        last_expr_type_ = ok_llvm_type;
        return result;
    }

    // unwrap_err() -> E (get the Err value)
    if (method == "unwrap_err" || method == "expect_err") {
        emit_coverage(method == "expect_err" ? "Outcome::expect_err" : "Outcome::unwrap_err");
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string result = fresh_reg();
        emit_line("  " + result + " = load " + err_llvm_type + ", ptr " + data_ptr);
        last_expr_type_ = err_llvm_type;
        return result;
    }

    // unwrap_or(default) -> T
    if (method == "unwrap_or") {
        emit_coverage("Outcome::unwrap_or");
        if (call.args.empty()) {
            report_error("unwrap_or requires an argument", call.span, "C015");
            return "0";
        }
        std::string default_val = gen_expr(*call.args[0]);

        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        std::string result = fresh_reg();
        emit_line("  " + result + " = select i1 " + is_ok + ", " + ok_llvm_type + " " + ok_val +
                  ", " + ok_llvm_type + " " + default_val);
        last_expr_type_ = ok_llvm_type;
        return result;
    }

    // unwrap_or_default() -> T
    if (method == "unwrap_or_default") {
        emit_coverage("Outcome::unwrap_or_default");
        std::string default_val;
        if (ok_llvm_type == "i8" || ok_llvm_type == "i16" || ok_llvm_type == "i32" ||
            ok_llvm_type == "i64" || ok_llvm_type == "i128") {
            default_val = "0";
        } else if (ok_llvm_type == "float" || ok_llvm_type == "double") {
            default_val = "0.0";
        } else if (ok_llvm_type == "i1") {
            default_val = "false";
        } else {
            default_val = "zeroinitializer";
        }

        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        std::string result = fresh_reg();
        emit_line("  " + result + " = select i1 " + is_ok + ", " + ok_llvm_type + " " + ok_val +
                  ", " + ok_llvm_type + " " + default_val);
        last_expr_type_ = ok_llvm_type;
        return result;
    }

    // ok() -> Maybe[T]
    if (method == "ok") {
        emit_coverage("Outcome::ok");
        std::vector<types::TypePtr> maybe_type_args = {ok_type};
        std::string maybe_mangled = require_enum_instantiation("Maybe", maybe_type_args);
        bool nullable = nullable_maybe_types_.count(maybe_mangled) > 0;
        std::string maybe_type = nullable ? "ptr" : "%struct." + maybe_mangled;

        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        std::string is_ok_label = fresh_label("is_ok");
        std::string is_err_label = fresh_label("is_err");
        std::string end_label = fresh_label("ok_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string just_val;
        if (nullable) {
            // Nullable: Just(val) = val directly (it's a ptr)
            just_val = ok_val;
        } else {
            std::string just_alloca = fresh_reg();
            emit_line("  " + just_alloca + " = alloca " + maybe_type);
            std::string just_tag_ptr = fresh_reg();
            emit_line("  " + just_tag_ptr + " = getelementptr inbounds " + maybe_type + ", ptr " +
                      just_alloca + ", i32 0, i32 0");
            emit_line("  store i32 0, ptr " + just_tag_ptr);
            std::string just_data_ptr = fresh_reg();
            emit_line("  " + just_data_ptr + " = getelementptr inbounds " + maybe_type + ", ptr " +
                      just_alloca + ", i32 0, i32 1");
            emit_line("  store " + ok_llvm_type + " " + ok_val + ", ptr " + just_data_ptr);
            just_val = fresh_reg();
            emit_line("  " + just_val + " = load " + maybe_type + ", ptr " + just_alloca);
        }
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string nothing_val;
        if (nullable) {
            // Nullable: Nothing = null
            nothing_val = "null";
        } else {
            std::string nothing_alloca = fresh_reg();
            emit_line("  " + nothing_alloca + " = alloca " + maybe_type);
            std::string nothing_tag_ptr = fresh_reg();
            emit_line("  " + nothing_tag_ptr + " = getelementptr inbounds " + maybe_type +
                      ", ptr " + nothing_alloca + ", i32 0, i32 0");
            emit_line("  store i32 1, ptr " + nothing_tag_ptr);
            nothing_val = fresh_reg();
            emit_line("  " + nothing_val + " = load " + maybe_type + ", ptr " + nothing_alloca);
        }
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + maybe_type + " [ " + just_val + ", %" + is_ok_label +
                  " ], [ " + nothing_val + ", %" + is_err_label + " ]");
        last_expr_type_ = maybe_type;
        return result;
    }

    // err() -> Maybe[E]
    if (method == "err") {
        emit_coverage("Outcome::err");
        std::vector<types::TypePtr> maybe_type_args = {err_type};
        std::string maybe_mangled = require_enum_instantiation("Maybe", maybe_type_args);
        bool nullable = nullable_maybe_types_.count(maybe_mangled) > 0;
        std::string maybe_type = nullable ? "ptr" : "%struct." + maybe_mangled;

        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr);

        std::string is_err_label = fresh_label("is_err");
        std::string is_ok_label = fresh_label("is_ok");
        std::string end_label = fresh_label("err_end");

        std::string is_err = fresh_reg();
        emit_line("  " + is_err + " = icmp eq i32 " + tag_val + ", 1");
        emit_line("  br i1 " + is_err + ", label %" + is_err_label + ", label %" + is_ok_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string just_val;
        if (nullable) {
            // Nullable: Just(val) = val directly (it's a ptr)
            just_val = err_val;
        } else {
            std::string just_alloca = fresh_reg();
            emit_line("  " + just_alloca + " = alloca " + maybe_type);
            std::string just_tag_ptr = fresh_reg();
            emit_line("  " + just_tag_ptr + " = getelementptr inbounds " + maybe_type + ", ptr " +
                      just_alloca + ", i32 0, i32 0");
            emit_line("  store i32 0, ptr " + just_tag_ptr);
            std::string just_data_ptr = fresh_reg();
            emit_line("  " + just_data_ptr + " = getelementptr inbounds " + maybe_type + ", ptr " +
                      just_alloca + ", i32 0, i32 1");
            emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + just_data_ptr);
            just_val = fresh_reg();
            emit_line("  " + just_val + " = load " + maybe_type + ", ptr " + just_alloca);
        }
        emit_line("  br label %" + end_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string nothing_val;
        if (nullable) {
            // Nullable: Nothing = null
            nothing_val = "null";
        } else {
            std::string nothing_alloca = fresh_reg();
            emit_line("  " + nothing_alloca + " = alloca " + maybe_type);
            std::string nothing_tag_ptr = fresh_reg();
            emit_line("  " + nothing_tag_ptr + " = getelementptr inbounds " + maybe_type +
                      ", ptr " + nothing_alloca + ", i32 0, i32 0");
            emit_line("  store i32 1, ptr " + nothing_tag_ptr);
            nothing_val = fresh_reg();
            emit_line("  " + nothing_val + " = load " + maybe_type + ", ptr " + nothing_alloca);
        }
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + maybe_type + " [ " + just_val + ", %" + is_err_label +
                  " ], [ " + nothing_val + ", %" + is_ok_label + " ]");
        last_expr_type_ = maybe_type;
        return result;
    }

    // contains(ref value) -> Bool
    if (method == "contains") {
        emit_coverage("Outcome::contains");
        if (call.args.empty()) {
            report_error("contains requires an argument", call.span, "C015");
            return "false";
        }
        std::string cmp_val = gen_expr(*call.args[0]);
        std::string cmp_val_type = last_expr_type_;

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");

        std::string is_ok_label = fresh_label("contains_ok_check");
        std::string is_not_ok_label = fresh_label("contains_ok_false");
        std::string end_label = fresh_label("contains_ok_end");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_not_ok_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        // If cmp_val is a pointer (ref argument), load the value
        // We always need to dereference the ref, even for Str (ptr) types
        std::string cmp_val_deref = cmp_val;
        if (cmp_val_type == "ptr") {
            cmp_val_deref = fresh_reg();
            emit_line("  " + cmp_val_deref + " = load " + ok_llvm_type + ", ptr " + cmp_val);
        }

        std::string values_eq = fresh_reg();
        if (ok_llvm_type == "ptr") {
            // Direct strcmp — Str is never null
            std::string cmp_result = fresh_reg();
            emit_line("  " + cmp_result + " = call i32 @strcmp(ptr " + ok_val + ", ptr " +
                      cmp_val_deref + ")");
            emit_line("  " + values_eq + " = icmp eq i32 " + cmp_result + ", 0");
        } else {
            emit_line("  " + values_eq + " = icmp eq " + ok_llvm_type + " " + ok_val + ", " +
                      cmp_val_deref);
        }
        emit_line("  br label %" + end_label);

        emit_line(is_not_ok_label + ":");
        current_block_ = is_not_ok_label;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi i1 [ " + values_eq + ", %" + is_ok_label +
                  " ], [ false, %" + is_not_ok_label + " ]");
        last_expr_type_ = "i1";
        return result;
    }

    // contains_err(ref value) -> Bool
    if (method == "contains_err") {
        emit_coverage("Outcome::contains_err");
        if (call.args.empty()) {
            report_error("contains_err requires an argument", call.span, "C015");
            return "false";
        }
        std::string cmp_val = gen_expr(*call.args[0]);
        std::string cmp_val_type = last_expr_type_;

        std::string is_err = fresh_reg();
        emit_line("  " + is_err + " = icmp eq i32 " + tag_val + ", 1");

        std::string is_err_label = fresh_label("contains_err_check");
        std::string is_not_err_label = fresh_label("contains_err_false");
        std::string end_label = fresh_label("contains_err_end");
        emit_line("  br i1 " + is_err + ", label %" + is_err_label + ", label %" +
                  is_not_err_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr);

        // If cmp_val is a pointer (ref argument), load the value
        // We always need to dereference the ref, even for Str (ptr) types
        std::string cmp_val_deref = cmp_val;
        if (cmp_val_type == "ptr") {
            cmp_val_deref = fresh_reg();
            emit_line("  " + cmp_val_deref + " = load " + err_llvm_type + ", ptr " + cmp_val);
        }

        std::string values_eq = fresh_reg();
        if (err_llvm_type == "ptr") {
            // Direct strcmp — Str is never null
            std::string cmp_result = fresh_reg();
            emit_line("  " + cmp_result + " = call i32 @strcmp(ptr " + err_val + ", ptr " +
                      cmp_val_deref + ")");
            emit_line("  " + values_eq + " = icmp eq i32 " + cmp_result + ", 0");
        } else {
            emit_line("  " + values_eq + " = icmp eq " + err_llvm_type + " " + err_val + ", " +
                      cmp_val_deref);
        }
        emit_line("  br label %" + end_label);

        emit_line(is_not_err_label + ":");
        current_block_ = is_not_err_label;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi i1 [ " + values_eq + ", %" + is_err_label +
                  " ], [ false, %" + is_not_err_label + " ]");
        last_expr_type_ = "i1";
        return result;
    }

    // alt(other) -> Outcome[T, E]
    if (method == "alt") {
        emit_coverage("Outcome::alt");
        if (call.args.empty()) {
            report_error("alt requires an argument", call.span, "C015");
            return receiver;
        }
        std::string other = gen_expr(*call.args[0]);

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        std::string result = fresh_reg();
        emit_line("  " + result + " = select i1 " + is_ok + ", " + enum_type_name + " " + receiver +
                  ", " + enum_type_name + " " + other);
        last_expr_type_ = enum_type_name;
        return result;
    }

    // also(other) -> Outcome[U, E]
    if (method == "also") {
        emit_coverage("Outcome::also");
        if (call.args.empty()) {
            report_error("also requires an argument", call.span, "C015");
            return receiver;
        }
        std::string other = gen_expr(*call.args[0]);
        std::string other_type = last_expr_type_;

        std::string is_ok_label = fresh_label("also_ok");
        std::string is_err_label = fresh_label("also_err");
        std::string end_label = fresh_label("also_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr);

        std::string err_alloca = fresh_reg();
        emit_line("  " + err_alloca + " = alloca " + other_type);
        std::string err_tag_ptr = fresh_reg();
        emit_line("  " + err_tag_ptr + " = getelementptr inbounds " + other_type + ", ptr " +
                  err_alloca + ", i32 0, i32 0");
        emit_line("  store i32 1, ptr " + err_tag_ptr);
        std::string err_data_ptr = fresh_reg();
        emit_line("  " + err_data_ptr + " = getelementptr inbounds " + other_type + ", ptr " +
                  err_alloca + ", i32 0, i32 1");
        emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + err_data_ptr);
        std::string err_result = fresh_reg();
        emit_line("  " + err_result + " = load " + other_type + ", ptr " + err_alloca);
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + other_type + " [ " + other + ", %" + is_ok_label +
                  " ], [ " + err_result + ", %" + is_err_label + " ]");
        last_expr_type_ = other_type;
        return result;
    }

    // is_ok_and(predicate) -> Bool
    if (method == "is_ok_and") {
        emit_coverage("Outcome::is_ok_and");
        if (call.args.empty()) {
            report_error("is_ok_and requires a predicate argument", call.span, "C017");
            return "false";
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("is_ok_and requires a closure or function reference", call.span, "C021");
            return "false";
        }

        std::string is_ok_label = fresh_label("is_ok_and_ok");
        std::string is_err_label = fresh_label("is_ok_and_err");
        std::string end_label = fresh_label("is_ok_and_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        std::string pred_result;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + ok_llvm_type);
            emit_line("  store " + ok_llvm_type + " " + ok_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, ok_llvm_type, ok_type, std::nullopt};

            std::string merge = fresh_label("is_ok_and_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca i1");
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = "i1";
            closure_return_label_ = merge;

            pred_result = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store i1 " + pred_result + ", ptr " + ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            pred_result = fresh_reg();
            emit_line("  " + pred_result + " = load i1, ptr " + ret_alloca);
            locals_.erase(param_name);
        } else {
            // Function reference - generate a call
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            pred_result = fresh_reg();
            emit_line("  " + pred_result + " = call i1 " + fn_name + "(" + ok_llvm_type + " " +
                      ok_val + ")");
        }
        std::string ok_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi i1 [ " + pred_result + ", %" + ok_end_block +
                  " ], [ false, %" + is_err_label + " ]");
        last_expr_type_ = "i1";
        return result;
    }

    // is_err_and(predicate) -> Bool
    if (method == "is_err_and") {
        emit_coverage("Outcome::is_err_and");
        if (call.args.empty()) {
            report_error("is_err_and requires a predicate argument", call.span, "C017");
            return "false";
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("is_err_and requires a closure or function reference", call.span, "C021");
            return "false";
        }

        std::string is_err_label = fresh_label("is_err_and_err");
        std::string is_ok_label = fresh_label("is_err_and_ok");
        std::string end_label = fresh_label("is_err_and_end");

        std::string is_err = fresh_reg();
        emit_line("  " + is_err + " = icmp eq i32 " + tag_val + ", 1");
        emit_line("  br i1 " + is_err + ", label %" + is_err_label + ", label %" + is_ok_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr);

        std::string pred_result;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + err_llvm_type);
            emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, err_llvm_type, err_type, std::nullopt};

            std::string merge = fresh_label("is_err_and_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca i1");
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = "i1";
            closure_return_label_ = merge;

            pred_result = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store i1 " + pred_result + ", ptr " + ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            pred_result = fresh_reg();
            emit_line("  " + pred_result + " = load i1, ptr " + ret_alloca);
            locals_.erase(param_name);
        } else {
            // Function reference - generate a call
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            pred_result = fresh_reg();
            emit_line("  " + pred_result + " = call i1 " + fn_name + "(" + err_llvm_type + " " +
                      err_val + ")");
        }
        std::string err_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi i1 [ " + pred_result + ", %" + err_end_block +
                  " ], [ false, %" + is_ok_label + " ]");
        last_expr_type_ = "i1";
        return result;
    }

    // unwrap_or_else(f) -> T
    if (method == "unwrap_or_else") {
        emit_coverage("Outcome::unwrap_or_else");
        if (call.args.empty()) {
            report_error("unwrap_or_else requires a function argument", call.span, "C017");
            return "0";
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("unwrap_or_else requires a closure or function reference", call.span,
                         "C021");
            return "0";
        }

        std::string is_ok_label = fresh_label("unwrap_else_ok");
        std::string is_err_label = fresh_label("unwrap_else_err");
        std::string end_label = fresh_label("unwrap_else_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string alloca_reg2 = fresh_reg();
        emit_line("  " + alloca_reg2 + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg2);
        std::string data_ptr2 = fresh_reg();
        emit_line("  " + data_ptr2 + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg2 + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr2);

        std::string closure_result;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + err_llvm_type);
            emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, err_llvm_type, err_type, std::nullopt};

            std::string merge = fresh_label("unwrap_else_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + ok_llvm_type);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = ok_llvm_type;
            closure_return_label_ = merge;

            closure_result = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + ok_llvm_type + " " + closure_result + ", ptr " + ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = load " + ok_llvm_type + ", ptr " + ret_alloca);
            locals_.erase(param_name);
        } else {
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = call " + ok_llvm_type + " " + fn_name + "(" +
                      err_llvm_type + " " + err_val + ")");
        }
        std::string err_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + ok_llvm_type + " [ " + ok_val + ", %" + is_ok_label +
                  " ], [ " + closure_result + ", %" + err_end_block + " ]");
        last_expr_type_ = ok_llvm_type;
        return result;
    }

    // map(f) -> Outcome[U, E]
    if (method == "map") {
        emit_coverage("Outcome::map");
        if (call.args.empty()) {
            report_error("map requires a function argument", call.span, "C017");
            return receiver;
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("map requires a closure or function reference", call.span, "C021");
            return receiver;
        }

        std::string is_ok_label = fresh_label("map_ok");
        std::string is_err_label = fresh_label("map_err");
        std::string end_label = fresh_label("map_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        // The mapped type U: the checker's Outcome[U, E] for this call, else
        // the closure's declared return type. Unknown: the closure body's own
        // type, or T for a function reference.
        types::TypePtr result_semantic = checked_call_type();
        types::TypePtr mapped_semantic;
        if (result_semantic && result_semantic->is<types::NamedType>() &&
            result_semantic->as<types::NamedType>().name == "Outcome" &&
            result_semantic->as<types::NamedType>().type_args.size() == 2) {
            mapped_semantic = result_semantic->as<types::NamedType>().type_args[0];
        } else {
            result_semantic = nullptr;
            mapped_semantic = declared_return_type(*call.args[0]);
        }
        std::string mapped_llvm =
            mapped_semantic ? llvm_type_from_semantic(mapped_semantic, true) : ok_llvm_type;

        std::string mapped_val;
        std::string mapped_type;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + ok_llvm_type);
            emit_line("  store " + ok_llvm_type + " " + ok_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, ok_llvm_type, ok_type, std::nullopt};

            std::string merge = fresh_label("map_ok_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + mapped_llvm);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = mapped_llvm;
            closure_return_label_ = merge;

            mapped_val = gen_expr(get_closure_value_expr_outcome(*closure.body));
            mapped_type = mapped_semantic ? mapped_llvm : last_expr_type_;

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + mapped_type + " " + mapped_val + ", ptr " + ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            mapped_val = fresh_reg();
            emit_line("  " + mapped_val + " = load " + mapped_type + ", ptr " + ret_alloca);
            locals_.erase(param_name);
        } else {
            // Function reference: it returns U (T when U is not known)
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            mapped_type = mapped_llvm;
            mapped_val = fresh_reg();
            emit_line("  " + mapped_val + " = call " + mapped_type + " " + fn_name + "(" +
                      ok_llvm_type + " " + ok_val + ")");
        }

        std::string result_type_name = enum_type_name;
        if (result_semantic) {
            result_type_name = llvm_type_from_semantic(result_semantic, true);
        } else if (mapped_semantic) {
            auto declared_result = std::make_shared<types::Type>();
            declared_result->kind = types::NamedType{"Outcome", "", {mapped_semantic, err_type}};
            result_type_name = llvm_type_from_semantic(declared_result, true);
        } else if (mapped_type != ok_llvm_type) {
            types::TypePtr mapped_semantic_type = semantic_type_from_llvm(mapped_type);
            std::vector<types::TypePtr> new_type_args = {mapped_semantic_type, err_type};
            std::string new_mangled = require_enum_instantiation("Outcome", new_type_args);
            result_type_name = "%struct." + new_mangled;
        }

        std::string ok_alloca = fresh_reg();
        emit_line("  " + ok_alloca + " = alloca " + result_type_name);
        std::string ok_tag_ptr = fresh_reg();
        emit_line("  " + ok_tag_ptr + " = getelementptr inbounds " + result_type_name + ", ptr " +
                  ok_alloca + ", i32 0, i32 0");
        emit_line("  store i32 0, ptr " + ok_tag_ptr);
        std::string ok_data_ptr = fresh_reg();
        emit_line("  " + ok_data_ptr + " = getelementptr inbounds " + result_type_name + ", ptr " +
                  ok_alloca + ", i32 0, i32 1");
        emit_line("  store " + mapped_type + " " + mapped_val + ", ptr " + ok_data_ptr);
        std::string ok_result = fresh_reg();
        emit_line("  " + ok_result + " = load " + result_type_name + ", ptr " + ok_alloca);
        std::string ok_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string err_result;
        if (result_type_name != enum_type_name) {
            std::string err_alloca_orig = fresh_reg();
            emit_line("  " + err_alloca_orig + " = alloca " + enum_type_name);
            emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + err_alloca_orig);
            std::string err_data_ptr_orig = fresh_reg();
            emit_line("  " + err_data_ptr_orig + " = getelementptr inbounds " + enum_type_name +
                      ", ptr " + err_alloca_orig + ", i32 0, i32 1");
            std::string err_val_orig = fresh_reg();
            emit_line("  " + err_val_orig + " = load " + err_llvm_type + ", ptr " +
                      err_data_ptr_orig);

            std::string new_err_alloca = fresh_reg();
            emit_line("  " + new_err_alloca + " = alloca " + result_type_name);
            std::string new_err_tag_ptr = fresh_reg();
            emit_line("  " + new_err_tag_ptr + " = getelementptr inbounds " + result_type_name +
                      ", ptr " + new_err_alloca + ", i32 0, i32 0");
            emit_line("  store i32 1, ptr " + new_err_tag_ptr);
            std::string new_err_data_ptr = fresh_reg();
            emit_line("  " + new_err_data_ptr + " = getelementptr inbounds " + result_type_name +
                      ", ptr " + new_err_alloca + ", i32 0, i32 1");
            emit_line("  store " + err_llvm_type + " " + err_val_orig + ", ptr " +
                      new_err_data_ptr);
            err_result = fresh_reg();
            emit_line("  " + err_result + " = load " + result_type_name + ", ptr " +
                      new_err_alloca);
        } else {
            err_result = receiver;
        }
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + result_type_name + " [ " + ok_result + ", %" +
                  ok_end_block + " ], [ " + err_result + ", %" + is_err_label + " ]");
        last_expr_type_ = result_type_name;
        return result;
    }

    // map_or(default, f) -> U
    if (method == "map_or") {
        emit_coverage("Outcome::map_or");
        if (call.args.size() < 2) {
            report_error("map_or requires a default value and a function", call.span, "C018");
            return "0";
        }
        bool is_closure = call.args[1]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[1]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("map_or requires a closure or function reference", call.span, "C021");
            return "0";
        }

        // Generate default value first (before the branch, so it dominates the
        // phi). The result type U is the checker's type for this call — the
        // closure's return type, which also typed the default — else the
        // closure's declared return type, else the default's own type.
        std::string default_val = gen_expr(*call.args[0]);
        types::TypePtr result_semantic = checked_call_type();
        if (!result_semantic) {
            result_semantic = declared_return_type(*call.args[1]);
        }
        std::string default_type =
            result_semantic ? llvm_type_from_semantic(result_semantic, true) : last_expr_type_;

        std::string is_ok_label = fresh_label("map_or_ok");
        std::string is_err_label = fresh_label("map_or_err");
        std::string end_label = fresh_label("map_or_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        std::string mapped_val;
        if (is_closure) {
            auto& closure = call.args[1]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + ok_llvm_type);
            emit_line("  store " + ok_llvm_type + " " + ok_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, ok_llvm_type, ok_type, std::nullopt};

            std::string merge = fresh_label("map_or_ok_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + default_type);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = default_type;
            closure_return_label_ = merge;

            mapped_val = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + default_type + " " + mapped_val + ", ptr " + ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            mapped_val = fresh_reg();
            emit_line("  " + mapped_val + " = load " + default_type + ", ptr " + ret_alloca);
            locals_.erase(param_name);
        } else {
            auto& ident = call.args[1]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            mapped_val = fresh_reg();
            emit_line("  " + mapped_val + " = call " + default_type + " " + fn_name + "(" +
                      ok_llvm_type + " " + ok_val + ")");
        }
        std::string ok_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + default_type + " [ " + mapped_val + ", %" +
                  ok_end_block + " ], [ " + default_val + ", %" + is_err_label + " ]");
        last_expr_type_ = default_type;
        return result;
    }

    // and_then(f) -> Outcome[U, E]
    if (method == "and_then") {
        emit_coverage("Outcome::and_then");
        if (call.args.empty()) {
            report_error("and_then requires a function argument", call.span, "C017");
            return receiver;
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("and_then requires a closure or function reference", call.span, "C021");
            return receiver;
        }

        std::string is_ok_label = fresh_label("and_then_ok");
        std::string is_err_label = fresh_label("and_then_err");
        std::string end_label = fresh_label("and_then_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + data_ptr);

        // The result type Outcome[U, E]: the checker's type for this call, else
        // the closure's declared return type, else the receiver's type.
        types::TypePtr result_semantic = checked_call_type();
        if (!result_semantic) {
            result_semantic = declared_return_type(*call.args[0]);
        }
        std::string result_type_name =
            result_semantic ? llvm_type_from_semantic(result_semantic, true) : enum_type_name;

        std::string closure_result;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + ok_llvm_type);
            emit_line("  store " + ok_llvm_type + " " + ok_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, ok_llvm_type, ok_type, std::nullopt};

            std::string merge = fresh_label("and_then_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + result_type_name);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = result_type_name;
            closure_return_label_ = merge;

            closure_result = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + result_type_name + " " + closure_result + ", ptr " +
                          ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = load " + result_type_name + ", ptr " +
                      ret_alloca);
            locals_.erase(param_name);
        } else {
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            // The function returns the result type Outcome[U, E]
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = call " + result_type_name + " " + fn_name + "(" +
                      ok_llvm_type + " " + ok_val + ")");
        }
        std::string ok_end_block = current_block_;
        emit_line("  br label %" + end_label);

        // err block: propagate Err(e). The receiver is that Err only when the
        // result type is the receiver's type; otherwise an Err of the result
        // type is built from the receiver's error value.
        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string err_result = receiver;
        if (result_type_name != enum_type_name) {
            err_result =
                build_outcome(result_type_name, 1, err_llvm_type, load_payload(err_llvm_type));
        }
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + result_type_name + " [ " + closure_result + ", %" +
                  ok_end_block + " ], [ " + err_result + ", %" + is_err_label + " ]");
        last_expr_type_ = result_type_name;
        return result;
    }

    // or_else(f) -> Outcome[T, F]
    if (method == "or_else") {
        emit_coverage("Outcome::or_else");
        if (call.args.empty()) {
            report_error("or_else requires a function argument", call.span, "C017");
            return receiver;
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("or_else requires a closure or function reference", call.span, "C021");
            return receiver;
        }

        std::string is_ok_label = fresh_label("or_else_ok");
        std::string is_err_label = fresh_label("or_else_err");
        std::string end_label = fresh_label("or_else_end");

        // The result type Outcome[T, F]: the checker's type for this call, else
        // the closure's declared return type, else the receiver's type.
        types::TypePtr result_semantic = checked_call_type();
        if (!result_semantic) {
            result_semantic = declared_return_type(*call.args[0]);
        }
        std::string result_type_name =
            result_semantic ? llvm_type_from_semantic(result_semantic, true) : enum_type_name;

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        // ok block: propagate Ok(v). The receiver is that Ok only when the
        // result type is the receiver's type; otherwise an Ok of the result
        // type is built from the receiver's value.
        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string ok_result = receiver;
        if (result_type_name != enum_type_name) {
            ok_result = build_outcome(result_type_name, 0, ok_llvm_type, load_payload(ok_llvm_type));
        }
        emit_line("  br label %" + end_label);

        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string alloca_reg = fresh_reg();
        emit_line("  " + alloca_reg + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + alloca_reg);
        std::string data_ptr = fresh_reg();
        emit_line("  " + data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  alloca_reg + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + data_ptr);

        std::string closure_result;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + err_llvm_type);
            emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, err_llvm_type, err_type, std::nullopt};

            std::string merge = fresh_label("or_else_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + result_type_name);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = result_type_name;
            closure_return_label_ = merge;

            closure_result = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + result_type_name + " " + closure_result + ", ptr " +
                          ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = load " + result_type_name + ", ptr " +
                      ret_alloca);
            locals_.erase(param_name);
        } else {
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            // The function returns the result type Outcome[T, F]
            closure_result = fresh_reg();
            emit_line("  " + closure_result + " = call " + result_type_name + " " + fn_name + "(" +
                      err_llvm_type + " " + err_val + ")");
        }
        std::string err_end_block = current_block_;
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + result_type_name + " [ " + ok_result + ", %" +
                  is_ok_label + " ], [ " + closure_result + ", %" + err_end_block + " ]");
        last_expr_type_ = result_type_name;
        return result;
    }

    // duplicate() -> Outcome[T, E] (copy semantics)
    if (method == "duplicate") {
        emit_coverage("Outcome::duplicate");
        // For value types (primitives), just return the receiver as-is
        // since it's already passed by value
        last_expr_type_ = enum_type_name;
        return receiver;
    }

    // to_string() -> Str / debug_string() -> Str
    if (method == "to_string" || method == "debug_string") {
        emit_coverage("Outcome::" + method);

        std::string is_ok_label = fresh_label("outcome_tostr_ok");
        std::string is_err_label = fresh_label("outcome_tostr_err");
        std::string end_label = fresh_label("outcome_tostr_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        // Helper lambda to convert a value to string via TML behavior dispatch
        // (Phase 44: replaced hardcoded IR function calls with TML Display/Debug impls)
        auto val_to_string = [&](const std::string& val, const std::string& llvm_type,
                                 const types::TypePtr& val_type) -> std::string {
            std::string str_val;
            if (val_type && val_type->is<types::PrimitiveType>()) {
                auto& prim = val_type->as<types::PrimitiveType>();
                if (prim.kind == types::PrimitiveKind::Str) {
                    if (method == "to_string") {
                        str_val = val; // Str::to_string is identity
                    } else {
                        // Str::debug_string wraps in quotes
                        std::string quote = add_string_literal("\"");
                        std::string tmp = fresh_reg();
                        emit_line("  " + tmp + " = call ptr @str_concat_opt(ptr " + quote +
                                  ", ptr " + val + ")");
                        str_val = fresh_reg();
                        emit_line("  " + str_val + " = call ptr @str_concat_opt(ptr " + tmp +
                                  ", ptr " + quote + ")");
                    }
                } else {
                    // All other primitives: call @tml_<Type>_<method>(<llvm_type> %val)
                    std::string type_name = types::primitive_kind_to_string(prim.kind);
                    std::string fn_name = "@" + mangle_impl_method(type_name, method);
                    str_val = fresh_reg();
                    emit_line("  " + str_val + " = call ptr " + fn_name + "(" + llvm_type + " " +
                              val + ")");
                }
            } else {
                str_val = add_string_literal("...");
            }
            return str_val;
        };

        // Ok block: "Ok(value)"
        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string ok_alloca = fresh_reg();
        emit_line("  " + ok_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + ok_alloca);
        std::string ok_data_ptr = fresh_reg();
        emit_line("  " + ok_data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  ok_alloca + ", i32 0, i32 1");
        std::string ok_val = fresh_reg();
        emit_line("  " + ok_val + " = load " + ok_llvm_type + ", ptr " + ok_data_ptr);

        std::string ok_str = val_to_string(ok_val, ok_llvm_type, ok_type);
        std::string ok_prefix = add_string_literal("Ok(");
        std::string ok_suffix = add_string_literal(")");
        std::string ok_with_prefix = fresh_reg();
        emit_line("  " + ok_with_prefix + " = call ptr @str_concat_opt(ptr " + ok_prefix +
                  ", ptr " + ok_str + ")");
        std::string ok_result = fresh_reg();
        emit_line("  " + ok_result + " = call ptr @str_concat_opt(ptr " + ok_with_prefix +
                  ", ptr " + ok_suffix + ")");
        emit_line("  br label %" + end_label);

        // Err block: "Err(error)"
        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string err_alloca = fresh_reg();
        emit_line("  " + err_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + err_alloca);
        std::string err_data_ptr = fresh_reg();
        emit_line("  " + err_data_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  err_alloca + ", i32 0, i32 1");
        std::string err_val = fresh_reg();
        emit_line("  " + err_val + " = load " + err_llvm_type + ", ptr " + err_data_ptr);

        std::string err_str = val_to_string(err_val, err_llvm_type, err_type);
        std::string err_prefix = add_string_literal("Err(");
        std::string err_with_prefix = fresh_reg();
        emit_line("  " + err_with_prefix + " = call ptr @str_concat_opt(ptr " + err_prefix +
                  ", ptr " + err_str + ")");
        std::string err_result = fresh_reg();
        emit_line("  " + err_result + " = call ptr @str_concat_opt(ptr " + err_with_prefix +
                  ", ptr " + ok_suffix + ")");
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi ptr [ " + ok_result + ", %" + is_ok_label + " ], [ " +
                  err_result + ", %" + is_err_label + " ]");
        last_expr_type_ = "ptr";
        return result;
    }

    // ============================================================================
    // Phase 0g RC2 fallback methods — return self for inspector-style methods.
    // Match type checker entries in expr_call_method_types.cpp
    // ============================================================================

    // inspect(f) / inspect_err(f) — call closure if matching variant, return self
    if (method == "inspect" || method == "inspect_err") {
        emit_coverage("Outcome::" + method);
        last_expr_type_ = enum_type_name;
        return receiver;
    }

    // as_ref() / as_mut() — Outcome[T,E] → Outcome[ref T, ref E]
    // Each variant's payload is replaced with a pointer into the original allocation.
    if (method == "as_ref" || method == "as_mut") {
        emit_coverage("Outcome::" + method);
        bool is_mut = (method == "as_mut");
        // Construct ref_T and ref_E types
        auto ref_ok_type =
            std::make_shared<types::Type>(types::RefType{is_mut, ok_type, std::nullopt});
        auto ref_err_type =
            std::make_shared<types::Type>(types::RefType{is_mut, err_type, std::nullopt});
        std::string ref_outcome_mangled =
            require_enum_instantiation("Outcome", {ref_ok_type, ref_err_type});
        std::string ref_outcome_type = "%struct." + ref_outcome_mangled;

        // Store receiver on stack to get addressable memory
        std::string src_alloca = fresh_reg();
        emit_line("  " + src_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + src_alloca);

        std::string aref_ok_label = fresh_label("as_ref_ok");
        std::string aref_err_label = fresh_label("as_ref_err");
        std::string aref_end_label = fresh_label("as_ref_end");

        std::string is_ok_cmp = fresh_reg();
        emit_line("  " + is_ok_cmp + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok_cmp + ", label %" + aref_ok_label + ", label %" +
                  aref_err_label);

        // OK branch: get pointer to ok field, pack in result with disc=0
        emit_line(aref_ok_label + ":");
        current_block_ = aref_ok_label;
        std::string ok_field_ptr = fresh_reg();
        emit_line("  " + ok_field_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  src_alloca + ", i32 0, i32 1");
        std::string ok_ref_alloca = fresh_reg();
        emit_line("  " + ok_ref_alloca + " = alloca " + ref_outcome_type);
        std::string ok_disc_ptr = fresh_reg();
        emit_line("  " + ok_disc_ptr + " = getelementptr inbounds " + ref_outcome_type + ", ptr " +
                  ok_ref_alloca + ", i32 0, i32 0");
        emit_line("  store i32 0, ptr " + ok_disc_ptr);
        std::string ok_payload_ptr = fresh_reg();
        emit_line("  " + ok_payload_ptr + " = getelementptr inbounds " + ref_outcome_type +
                  ", ptr " + ok_ref_alloca + ", i32 0, i32 1");
        emit_line("  store ptr " + ok_field_ptr + ", ptr " + ok_payload_ptr);
        std::string ok_ref_val = fresh_reg();
        emit_line("  " + ok_ref_val + " = load " + ref_outcome_type + ", ptr " + ok_ref_alloca);
        emit_line("  br label %" + aref_end_label);

        // ERR branch: get pointer to err field, pack in result with disc=1
        emit_line(aref_err_label + ":");
        current_block_ = aref_err_label;
        std::string err_field_ptr = fresh_reg();
        emit_line("  " + err_field_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  src_alloca + ", i32 0, i32 1");
        std::string err_ref_alloca = fresh_reg();
        emit_line("  " + err_ref_alloca + " = alloca " + ref_outcome_type);
        std::string err_disc_ptr = fresh_reg();
        emit_line("  " + err_disc_ptr + " = getelementptr inbounds " + ref_outcome_type + ", ptr " +
                  err_ref_alloca + ", i32 0, i32 0");
        emit_line("  store i32 1, ptr " + err_disc_ptr);
        std::string err_payload_ptr = fresh_reg();
        emit_line("  " + err_payload_ptr + " = getelementptr inbounds " + ref_outcome_type +
                  ", ptr " + err_ref_alloca + ", i32 0, i32 1");
        emit_line("  store ptr " + err_field_ptr + ", ptr " + err_payload_ptr);
        std::string err_ref_val = fresh_reg();
        emit_line("  " + err_ref_val + " = load " + ref_outcome_type + ", ptr " + err_ref_alloca);
        emit_line("  br label %" + aref_end_label);

        // Merge
        emit_line(aref_end_label + ":");
        current_block_ = aref_end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + ref_outcome_type + " [ " + ok_ref_val + ", %" +
                  aref_ok_label + " ], [ " + err_ref_val + ", %" + aref_err_label + " ]");
        last_expr_type_ = ref_outcome_type;
        return result;
    }

    // copied() / duplicated() — return self
    if (method == "copied" || method == "duplicated") {
        emit_coverage("Outcome::" + method);
        last_expr_type_ = enum_type_name;
        return receiver;
    }

    // map_err(f) -> Outcome[T, F]: Err(e) becomes Err(f(e)), Ok(v) stays Ok(v)
    if (method == "map_err") {
        emit_coverage("Outcome::map_err");
        if (call.args.empty()) {
            report_error("map_err requires a function argument", call.span, "C017");
            return receiver;
        }
        bool is_closure = call.args[0]->is<parser::ClosureExpr>();
        bool is_func_ref = call.args[0]->is<parser::IdentExpr>();
        if (!is_closure && !is_func_ref) {
            report_error("map_err requires a closure or function reference", call.span, "C021");
            return receiver;
        }

        // F: the checker's Outcome[T, F] for this call, else the closure's
        // declared return type (or the referenced function's return type).
        // When neither is known, F is the type the closure body produces,
        // which is why the err block is generated before the ok block.
        types::TypePtr mapped_err_semantic;
        if (types::TypePtr call_type = checked_call_type();
            call_type && call_type->is<types::NamedType>() &&
            call_type->as<types::NamedType>().name == "Outcome" &&
            call_type->as<types::NamedType>().type_args.size() == 2) {
            mapped_err_semantic = call_type->as<types::NamedType>().type_args[1];
        } else if (is_closure) {
            mapped_err_semantic = declared_return_type(*call.args[0]);
        } else if (auto func_sig = env_.lookup_func(call.args[0]->as<parser::IdentExpr>().name)) {
            mapped_err_semantic = apply_type_substitutions(func_sig->return_type, current_type_subs_);
        }

        std::string is_ok_label = fresh_label("map_err_ok");
        std::string is_err_label = fresh_label("map_err_err");
        std::string end_label = fresh_label("map_err_end");

        std::string is_ok = fresh_reg();
        emit_line("  " + is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + is_ok + ", label %" + is_ok_label + ", label %" + is_err_label);

        // err block: apply f to the error value
        emit_line(is_err_label + ":");
        current_block_ = is_err_label;
        std::string err_val = load_payload(err_llvm_type);

        std::string mapped_err_val;
        std::string mapped_err_llvm;
        if (is_closure) {
            auto& closure = call.args[0]->as<parser::ClosureExpr>();
            std::string param_name = "_";
            if (!closure.params.empty() && closure.params[0].first->is<parser::IdentPattern>()) {
                param_name = closure.params[0].first->as<parser::IdentPattern>().name;
            }
            std::string param_alloca = fresh_reg();
            emit_line("  " + param_alloca + " = alloca " + err_llvm_type);
            emit_line("  store " + err_llvm_type + " " + err_val + ", ptr " + param_alloca);
            locals_[param_name] = VarInfo{param_alloca, err_llvm_type, err_type, std::nullopt};

            if (!mapped_err_semantic) {
                mapped_err_semantic =
                    infer_expr_type(get_closure_value_expr_outcome(*closure.body));
            }
            if (!mapped_err_semantic) {
                locals_.erase(param_name);
                report_error("map_err: cannot determine the result type of the closure",
                             call.span, "C021");
                return receiver;
            }
            mapped_err_llvm = llvm_type_from_semantic(mapped_err_semantic, true);

            std::string merge = fresh_label("map_err_merge");
            std::string ret_alloca = fresh_reg();
            emit_line("  " + ret_alloca + " = alloca " + mapped_err_llvm);
            std::string saved_ca = closure_return_alloca_;
            std::string saved_ct = closure_return_type_;
            std::string saved_cl = closure_return_label_;
            closure_return_alloca_ = ret_alloca;
            closure_return_type_ = mapped_err_llvm;
            closure_return_label_ = merge;

            mapped_err_val = gen_expr(get_closure_value_expr_outcome(*closure.body));

            closure_return_alloca_ = saved_ca;
            closure_return_type_ = saved_ct;
            closure_return_label_ = saved_cl;

            if (!block_terminated_) {
                emit_line("  store " + mapped_err_llvm + " " + mapped_err_val + ", ptr " +
                          ret_alloca);
                emit_line("  br label %" + merge);
            }
            emit_line(merge + ":");
            current_block_ = merge;
            block_terminated_ = false;
            mapped_err_val = fresh_reg();
            emit_line("  " + mapped_err_val + " = load " + mapped_err_llvm + ", ptr " +
                      ret_alloca);
            locals_.erase(param_name);
        } else {
            if (!mapped_err_semantic) {
                report_error("map_err: cannot determine the result type of the function",
                             call.span, "C021");
                return receiver;
            }
            mapped_err_llvm = llvm_type_from_semantic(mapped_err_semantic, true);
            auto& ident = call.args[0]->as<parser::IdentExpr>();
            std::string fn_name = "@tml_" + get_suite_prefix() + ident.name;
            mapped_err_val = fresh_reg();
            emit_line("  " + mapped_err_val + " = call " + mapped_err_llvm + " " + fn_name + "(" +
                      err_llvm_type + " " + err_val + ")");
        }

        auto result_semantic = std::make_shared<types::Type>();
        result_semantic->kind = types::NamedType{"Outcome", "", {ok_type, mapped_err_semantic}};
        std::string result_type_name = llvm_type_from_semantic(result_semantic, true);

        std::string err_result = build_outcome(result_type_name, 1, mapped_err_llvm, mapped_err_val);
        std::string err_end_block = current_block_;
        emit_line("  br label %" + end_label);

        // ok block: Ok(v) of the result type (the receiver itself when the
        // result type is the receiver's type)
        emit_line(is_ok_label + ":");
        current_block_ = is_ok_label;
        std::string ok_result = receiver;
        if (result_type_name != enum_type_name) {
            ok_result = build_outcome(result_type_name, 0, ok_llvm_type, load_payload(ok_llvm_type));
        }
        emit_line("  br label %" + end_label);

        emit_line(end_label + ":");
        current_block_ = end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + result_type_name + " [ " + ok_result + ", %" +
                  is_ok_label + " ], [ " + err_result + ", %" + err_end_block + " ]");
        last_expr_type_ = result_type_name;
        return result;
    }

    // transpose() — Outcome[Maybe[T],E] → Maybe[Outcome[T,E]]
    // Ok(Just(x)) → Just(Ok(x)), Ok(Nothing) → Nothing, Err(e) → Just(Err(e))
    if (method == "transpose") {
        emit_coverage("Outcome::transpose");
        // ok_type must be Maybe[T]
        if (!ok_type->is<types::NamedType>() ||
            ok_type->as<types::NamedType>().name != "Maybe" ||
            ok_type->as<types::NamedType>().type_args.empty()) {
            report_error("transpose requires Outcome[Maybe[T], E]", call.span, "C025");
            last_expr_type_ = enum_type_name;
            return receiver;
        }
        types::TypePtr inner_t = ok_type->as<types::NamedType>().type_args[0];
        std::string inner_t_llvm = llvm_type_from_semantic(inner_t, true);
        // outcome_inner_type = Outcome[T, E]
        auto outcome_inner_ptr =
            std::make_shared<types::Type>(types::NamedType{"Outcome", "", {inner_t, err_type}});
        std::string outcome_inner_mangled =
            require_enum_instantiation("Outcome", {inner_t, err_type});
        std::string outcome_inner_type = "%struct." + outcome_inner_mangled;
        // maybe_outcome_type = Maybe[Outcome[T, E]]
        std::string maybe_outcome_mangled =
            require_enum_instantiation("Maybe", {outcome_inner_ptr});
        bool nullable_mo = nullable_maybe_types_.count(maybe_outcome_mangled) > 0;
        std::string maybe_outcome_type =
            nullable_mo ? "ptr" : "%struct." + maybe_outcome_mangled;

        // Store outer receiver on stack
        std::string outer_alloca = fresh_reg();
        emit_line("  " + outer_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + outer_alloca);

        std::string tp_ok_label = fresh_label("tp_ok");
        std::string tp_err_label = fresh_label("tp_err");
        std::string tp_end_label = fresh_label("tp_end");

        std::string outer_is_ok = fresh_reg();
        emit_line("  " + outer_is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + outer_is_ok + ", label %" + tp_ok_label + ", label %" +
                  tp_err_label);

        // ---- OK branch: inner value is Maybe[T] ----
        emit_line(tp_ok_label + ":");
        current_block_ = tp_ok_label;
        // Load inner Maybe[T] from outer field 1
        std::string inner_maybe_ptr = fresh_reg();
        emit_line("  " + inner_maybe_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  outer_alloca + ", i32 0, i32 1");
        std::string inner_maybe_val = fresh_reg();
        emit_line("  " + inner_maybe_val + " = load " + ok_llvm_type + ", ptr " + inner_maybe_ptr);
        // Extract inner Maybe disc
        std::string inner_maybe_alloca = fresh_reg();
        emit_line("  " + inner_maybe_alloca + " = alloca " + ok_llvm_type);
        emit_line("  store " + ok_llvm_type + " " + inner_maybe_val + ", ptr " + inner_maybe_alloca);
        std::string inner_disc_ptr = fresh_reg();
        emit_line("  " + inner_disc_ptr + " = getelementptr inbounds " + ok_llvm_type + ", ptr " +
                  inner_maybe_alloca + ", i32 0, i32 0");
        std::string inner_disc = fresh_reg();
        emit_line("  " + inner_disc + " = load i32, ptr " + inner_disc_ptr);

        std::string tp_just_label = fresh_label("tp_just");
        std::string tp_nothing_label = fresh_label("tp_nothing");
        std::string tp_ok_end_label = fresh_label("tp_ok_end");

        std::string inner_is_just = fresh_reg();
        emit_line("  " + inner_is_just + " = icmp eq i32 " + inner_disc + ", 0");
        emit_line("  br i1 " + inner_is_just + ", label %" + tp_just_label + ", label %" +
                  tp_nothing_label);

        // Just(x) → Just(Ok(x))
        emit_line(tp_just_label + ":");
        current_block_ = tp_just_label;
        std::string inner_val_ptr = fresh_reg();
        emit_line("  " + inner_val_ptr + " = getelementptr inbounds " + ok_llvm_type + ", ptr " +
                  inner_maybe_alloca + ", i32 0, i32 1");
        std::string inner_val = fresh_reg();
        emit_line("  " + inner_val + " = load " + inner_t_llvm + ", ptr " + inner_val_ptr);
        // Build Ok(inner_val) : Outcome[T, E]
        std::string ok_of_t_alloca = fresh_reg();
        emit_line("  " + ok_of_t_alloca + " = alloca " + outcome_inner_type);
        emit_line("  store " + outcome_inner_type + " zeroinitializer, ptr " + ok_of_t_alloca);
        std::string ok_of_t_disc_ptr = fresh_reg();
        emit_line("  " + ok_of_t_disc_ptr + " = getelementptr inbounds " + outcome_inner_type +
                  ", ptr " + ok_of_t_alloca + ", i32 0, i32 0");
        emit_line("  store i32 0, ptr " + ok_of_t_disc_ptr);
        std::string ok_of_t_payload_ptr = fresh_reg();
        emit_line("  " + ok_of_t_payload_ptr + " = getelementptr inbounds " + outcome_inner_type +
                  ", ptr " + ok_of_t_alloca + ", i32 0, i32 1");
        emit_line("  store " + inner_t_llvm + " " + inner_val + ", ptr " + ok_of_t_payload_ptr);
        std::string ok_of_t_val = fresh_reg();
        emit_line("  " + ok_of_t_val + " = load " + outcome_inner_type + ", ptr " + ok_of_t_alloca);
        // Build Just(Ok(inner_val)) : Maybe[Outcome[T, E]]
        std::string just_ok_alloca = fresh_reg();
        emit_line("  " + just_ok_alloca + " = alloca " + maybe_outcome_type);
        emit_line("  store " + maybe_outcome_type + " zeroinitializer, ptr " + just_ok_alloca);
        std::string just_ok_disc_ptr = fresh_reg();
        emit_line("  " + just_ok_disc_ptr + " = getelementptr inbounds " + maybe_outcome_type +
                  ", ptr " + just_ok_alloca + ", i32 0, i32 0");
        emit_line("  store i32 0, ptr " + just_ok_disc_ptr);
        std::string just_ok_payload_ptr = fresh_reg();
        emit_line("  " + just_ok_payload_ptr + " = getelementptr inbounds " + maybe_outcome_type +
                  ", ptr " + just_ok_alloca + ", i32 0, i32 1");
        emit_line("  store " + outcome_inner_type + " " + ok_of_t_val + ", ptr " +
                  just_ok_payload_ptr);
        std::string just_ok_val = fresh_reg();
        emit_line("  " + just_ok_val + " = load " + maybe_outcome_type + ", ptr " + just_ok_alloca);
        emit_line("  br label %" + tp_ok_end_label);

        // Nothing → Nothing : Maybe[Outcome[T, E]]
        emit_line(tp_nothing_label + ":");
        current_block_ = tp_nothing_label;
        std::string nothing_alloca = fresh_reg();
        emit_line("  " + nothing_alloca + " = alloca " + maybe_outcome_type);
        emit_line("  store " + maybe_outcome_type + " zeroinitializer, ptr " + nothing_alloca);
        std::string nothing_disc_ptr = fresh_reg();
        emit_line("  " + nothing_disc_ptr + " = getelementptr inbounds " + maybe_outcome_type +
                  ", ptr " + nothing_alloca + ", i32 0, i32 0");
        emit_line("  store i32 1, ptr " + nothing_disc_ptr);
        std::string nothing_val = fresh_reg();
        emit_line("  " + nothing_val + " = load " + maybe_outcome_type + ", ptr " + nothing_alloca);
        emit_line("  br label %" + tp_ok_end_label);

        emit_line(tp_ok_end_label + ":");
        current_block_ = tp_ok_end_label;
        std::string ok_branch_result = fresh_reg();
        emit_line("  " + ok_branch_result + " = phi " + maybe_outcome_type + " [ " + just_ok_val +
                  ", %" + tp_just_label + " ], [ " + nothing_val + ", %" + tp_nothing_label + " ]");
        emit_line("  br label %" + tp_end_label);

        // ---- ERR branch: Err(e) → Just(Err(e)) ----
        emit_line(tp_err_label + ":");
        current_block_ = tp_err_label;
        std::string outer_err_fptr = fresh_reg();
        emit_line("  " + outer_err_fptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  outer_alloca + ", i32 0, i32 1");
        std::string outer_err_val = fresh_reg();
        emit_line("  " + outer_err_val + " = load " + err_llvm_type + ", ptr " + outer_err_fptr);
        // Build Err(e) : Outcome[T, E]
        std::string err_of_e_alloca = fresh_reg();
        emit_line("  " + err_of_e_alloca + " = alloca " + outcome_inner_type);
        emit_line("  store " + outcome_inner_type + " zeroinitializer, ptr " + err_of_e_alloca);
        std::string err_of_e_disc_ptr = fresh_reg();
        emit_line("  " + err_of_e_disc_ptr + " = getelementptr inbounds " + outcome_inner_type +
                  ", ptr " + err_of_e_alloca + ", i32 0, i32 0");
        emit_line("  store i32 1, ptr " + err_of_e_disc_ptr);
        std::string err_of_e_payload_ptr = fresh_reg();
        emit_line("  " + err_of_e_payload_ptr + " = getelementptr inbounds " + outcome_inner_type +
                  ", ptr " + err_of_e_alloca + ", i32 0, i32 1");
        emit_line("  store " + err_llvm_type + " " + outer_err_val + ", ptr " + err_of_e_payload_ptr);
        std::string err_of_e_val = fresh_reg();
        emit_line("  " + err_of_e_val + " = load " + outcome_inner_type + ", ptr " + err_of_e_alloca);
        // Build Just(Err(e)) : Maybe[Outcome[T, E]]
        std::string just_err_alloca = fresh_reg();
        emit_line("  " + just_err_alloca + " = alloca " + maybe_outcome_type);
        emit_line("  store " + maybe_outcome_type + " zeroinitializer, ptr " + just_err_alloca);
        std::string just_err_disc_ptr = fresh_reg();
        emit_line("  " + just_err_disc_ptr + " = getelementptr inbounds " + maybe_outcome_type +
                  ", ptr " + just_err_alloca + ", i32 0, i32 0");
        emit_line("  store i32 0, ptr " + just_err_disc_ptr);
        std::string just_err_payload_ptr = fresh_reg();
        emit_line("  " + just_err_payload_ptr + " = getelementptr inbounds " + maybe_outcome_type +
                  ", ptr " + just_err_alloca + ", i32 0, i32 1");
        emit_line("  store " + outcome_inner_type + " " + err_of_e_val + ", ptr " +
                  just_err_payload_ptr);
        std::string just_err_val = fresh_reg();
        emit_line("  " + just_err_val + " = load " + maybe_outcome_type + ", ptr " + just_err_alloca);
        emit_line("  br label %" + tp_end_label);

        // ---- Merge ----
        emit_line(tp_end_label + ":");
        current_block_ = tp_end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + maybe_outcome_type + " [ " + ok_branch_result + ", %" +
                  tp_ok_end_label + " ], [ " + just_err_val + ", %" + tp_err_label + " ]");
        last_expr_type_ = maybe_outcome_type;
        return result;
    }

    // flatten() — Outcome[Outcome[T,E],E] → Outcome[T,E]
    // Ok(inner) → inner, Err(e) → Err(e) wrapped in inner Outcome type
    if (method == "flatten") {
        emit_coverage("Outcome::flatten");
        // ok_llvm_type IS the inner Outcome[T, E] struct type

        std::string fl_ok_label = fresh_label("flatten_ok");
        std::string fl_err_label = fresh_label("flatten_err");
        std::string fl_end_label = fresh_label("flatten_end");

        std::string fl_is_ok = fresh_reg();
        emit_line("  " + fl_is_ok + " = icmp eq i32 " + tag_val + ", 0");
        emit_line("  br i1 " + fl_is_ok + ", label %" + fl_ok_label + ", label %" + fl_err_label);

        // OK branch: extract inner Outcome[T, E] from field 1 of outer
        emit_line(fl_ok_label + ":");
        current_block_ = fl_ok_label;
        std::string fl_outer_alloca = fresh_reg();
        emit_line("  " + fl_outer_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + fl_outer_alloca);
        std::string fl_inner_ptr = fresh_reg();
        emit_line("  " + fl_inner_ptr + " = getelementptr inbounds " + enum_type_name + ", ptr " +
                  fl_outer_alloca + ", i32 0, i32 1");
        std::string fl_inner_val = fresh_reg();
        emit_line("  " + fl_inner_val + " = load " + ok_llvm_type + ", ptr " + fl_inner_ptr);
        emit_line("  br label %" + fl_end_label);

        // ERR branch: construct new inner Outcome[T, E] as Err with outer error
        emit_line(fl_err_label + ":");
        current_block_ = fl_err_label;
        std::string fl_err_outer_alloca = fresh_reg();
        emit_line("  " + fl_err_outer_alloca + " = alloca " + enum_type_name);
        emit_line("  store " + enum_type_name + " " + receiver + ", ptr " + fl_err_outer_alloca);
        std::string fl_outer_err_fptr = fresh_reg();
        emit_line("  " + fl_outer_err_fptr + " = getelementptr inbounds " + enum_type_name +
                  ", ptr " + fl_err_outer_alloca + ", i32 0, i32 1");
        std::string fl_outer_err_val = fresh_reg();
        emit_line("  " + fl_outer_err_val + " = load " + err_llvm_type + ", ptr " +
                  fl_outer_err_fptr);
        // Build Err(outer_err) using the inner Outcome[T, E] layout
        std::string fl_new_alloca = fresh_reg();
        emit_line("  " + fl_new_alloca + " = alloca " + ok_llvm_type);
        emit_line("  store " + ok_llvm_type + " zeroinitializer, ptr " + fl_new_alloca);
        std::string fl_new_disc_ptr = fresh_reg();
        emit_line("  " + fl_new_disc_ptr + " = getelementptr inbounds " + ok_llvm_type + ", ptr " +
                  fl_new_alloca + ", i32 0, i32 0");
        emit_line("  store i32 1, ptr " + fl_new_disc_ptr);
        std::string fl_new_err_fptr = fresh_reg();
        emit_line("  " + fl_new_err_fptr + " = getelementptr inbounds " + ok_llvm_type + ", ptr " +
                  fl_new_alloca + ", i32 0, i32 1");
        emit_line("  store " + err_llvm_type + " " + fl_outer_err_val + ", ptr " + fl_new_err_fptr);
        std::string fl_new_err_val = fresh_reg();
        emit_line("  " + fl_new_err_val + " = load " + ok_llvm_type + ", ptr " + fl_new_alloca);
        emit_line("  br label %" + fl_end_label);

        // Merge
        emit_line(fl_end_label + ":");
        current_block_ = fl_end_label;
        std::string result = fresh_reg();
        emit_line("  " + result + " = phi " + ok_llvm_type + " [ " + fl_inner_val + ", %" +
                  fl_ok_label + " ], [ " + fl_new_err_val + ", %" + fl_err_label + " ]");
        last_expr_type_ = ok_llvm_type;
        return result;
    }

    // Method not handled
    return std::nullopt;
}

} // namespace tml::codegen
