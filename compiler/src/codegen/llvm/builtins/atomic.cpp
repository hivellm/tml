TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Atomic Builtins
//!
//! This file implements atomic operation intrinsics.
//!
//! ## Atomic Operations
//!
//! | Function         | LLVM Instruction             |
//! |------------------|------------------------------|
//! | `atomic_load`    | `load atomic seq_cst`        |
//! | `atomic_store`   | `store atomic seq_cst`       |
//! | `atomic_add`     | `atomicrmw add seq_cst`      |
//! | `atomic_sub`     | `atomicrmw sub seq_cst`      |
//! | `atomic_exchange`| `atomicrmw xchg seq_cst`     |
//! | `atomic_cas`     | `cmpxchg seq_cst`            |
//! | `atomic_and`     | `atomicrmw and seq_cst`      |
//! | `atomic_or`      | `atomicrmw or seq_cst`       |
//!
//! ## Memory Fences
//!
//! | Function        | LLVM Instruction             |
//! |-----------------|------------------------------|
//! | `fence_acquire` | `fence acquire`              |
//! | `fence_release` | `fence release`              |
//! | `fence`         | `fence seq_cst`              |

#include "codegen/llvm/llvm_ir_gen.hpp"

#include <unordered_map>
#include <utility>
#include <vector>

namespace tml::codegen {

// phase0c: emit a real LLVM atomic op whose memory ordering is chosen at runtime
// by switching on an Ordering enum discriminant. This is how honoring the
// `Ordering` argument end-to-end is achieved without requiring the stdlib method
// to inline: each ordering arm emits the atomic instruction with a statically
// valid LLVM ordering keyword, and a phi merges the value-returning arms. When
// the caller ultimately passes a constant ordering, LLVM's SCCP/jump-threading
// folds the switch to a single instruction. `kind` selects the instruction
// family; the Ordering enum lowers to `%struct.Ordering = { i32 }`, so the
// discriminant is field 0 (Relaxed=0, Acquire=1, Release=2, AcqRel=3, SeqCst=4).
auto LLVMIRGen::emit_atomic_ordering_op(const std::string& kind, const std::string& ty,
                                        const std::string& ptr, const std::string& val,
                                        const std::string& expected, const std::string& order_reg,
                                        const std::string& order_ty) -> std::string {
    // ---- 1. Extract the i32 ordering discriminant from the Ordering argument ----
    std::string disc;
    std::string disc_ty = "i32";
    if (order_ty == "ptr") {
        std::string dp = fresh_reg();
        emit_line("  " + dp +
                  " = getelementptr inbounds %struct.Ordering, ptr " + order_reg + ", i32 0, i32 0");
        disc = fresh_reg();
        emit_line("  " + disc + " = load i32, ptr " + dp);
    } else if (order_ty.find("Ordering") != std::string::npos) {
        // Ordering passed by value as `%struct.Ordering` — pull field 0.
        disc = fresh_reg();
        emit_line("  " + disc + " = extractvalue " + order_ty + " " + order_reg + ", 0");
    } else {
        // Already an integer discriminant.
        disc = order_reg;
        disc_ty = order_ty.empty() ? "i32" : order_ty;
    }

    // ---- 2. Alignment from the value width ----
    std::string align = "8";
    if (ty == "i32") {
        align = "4";
    } else if (ty == "i16") {
        align = "2";
    } else if (ty == "i8" || ty == "i1") {
        align = "1";
    }

    // cmpxchg failure ordering: must be no stronger than success and one of
    // monotonic/acquire/seq_cst.
    auto cmpxchg_fail = [](const std::string& o) -> std::string {
        if (o == "release") {
            return "monotonic";
        }
        if (o == "acq_rel") {
            return "acquire";
        }
        return o; // monotonic, acquire, seq_cst
    };

    // Emits the atomic instruction for one LLVM ordering keyword; returns its
    // result register (or "" for void ops).
    auto emit_for = [&](const std::string& ord) -> std::string {
        if (kind == "load") {
            std::string r = fresh_reg();
            emit_line("  " + r + " = load atomic " + ty + ", ptr " + ptr + " " + ord + ", align " +
                      align);
            return r;
        }
        if (kind == "store") {
            emit_line("  store atomic " + ty + " " + val + ", ptr " + ptr + " " + ord + ", align " +
                      align);
            return std::string();
        }
        if (kind == "cas") {
            std::string pair = fresh_reg();
            emit_line("  " + pair + " = cmpxchg ptr " + ptr + ", " + ty + " " + expected + ", " +
                      ty + " " + val + " " + ord + " " + cmpxchg_fail(ord) + ", align " + align);
            std::string old = fresh_reg();
            emit_line("  " + old + " = extractvalue { " + ty + ", i1 } " + pair + ", 0");
            return old;
        }
        if (kind == "fence") {
            emit_line("  fence " + ord);
            return std::string();
        }
        // read-modify-write: xchg/add/sub/and/or/xor/max/min/umax/umin
        std::string r = fresh_reg();
        emit_line("  " + r + " = atomicrmw " + kind + " ptr " + ptr + ", " + ty + " " + val + " " +
                  ord + ", align " + align);
        return r;
    };

    // ---- 3. Valid ordering arms per instruction family ----
    std::vector<std::pair<int, std::string>> arms;
    std::string result_ty;
    if (kind == "load") {
        arms = {{0, "monotonic"}, {1, "acquire"}, {4, "seq_cst"}};
        result_ty = ty;
    } else if (kind == "store") {
        arms = {{0, "monotonic"}, {2, "release"}, {4, "seq_cst"}};
    } else if (kind == "fence") {
        arms = {{1, "acquire"}, {2, "release"}, {3, "acq_rel"}, {4, "seq_cst"}};
    } else {
        // rmw + cas: all five orderings are valid on the success edge
        arms = {{0, "monotonic"}, {1, "acquire"}, {2, "release"}, {3, "acq_rel"}, {4, "seq_cst"}};
        result_ty = (kind == "cas") ? ty : ty;
    }
    const std::string default_ord = "seq_cst";

    // ---- 4. Emit switch + arms + merge/phi ----
    std::string merge = fresh_label("atom.done");
    std::string defl = fresh_label("atom.def");
    std::vector<std::string> labels;
    labels.reserve(arms.size());
    for (size_t i = 0; i < arms.size(); ++i) {
        labels.push_back(fresh_label("atom.ord"));
    }
    std::string sw = "  switch " + disc_ty + " " + disc + ", label %" + defl + " [";
    for (size_t i = 0; i < arms.size(); ++i) {
        sw += " " + disc_ty + " " + std::to_string(arms[i].first) + ", label %" + labels[i];
    }
    sw += " ]";
    emit_line(sw);

    std::vector<std::pair<std::string, std::string>> phi; // (value, predecessor label)
    for (size_t i = 0; i < arms.size(); ++i) {
        emit_line(labels[i] + ":");
        std::string r = emit_for(arms[i].second);
        if (!result_ty.empty()) {
            phi.emplace_back(r, labels[i]);
        }
        emit_line("  br label %" + merge);
    }
    emit_line(defl + ":");
    std::string rd = emit_for(default_ord);
    if (!result_ty.empty()) {
        phi.emplace_back(rd, defl);
    }
    emit_line("  br label %" + merge);

    emit_line(merge + ":");
    block_terminated_ = false;
    if (result_ty.empty()) {
        last_expr_type_ = "void";
        return std::string();
    }
    std::string res = fresh_reg();
    std::string phis = "  " + res + " = phi " + result_ty + " ";
    for (size_t i = 0; i < phi.size(); ++i) {
        if (i != 0) {
            phis += ", ";
        }
        phis += "[ " + phi[i].first + ", %" + phi[i].second + " ]";
    }
    emit_line(phis);
    last_expr_type_ = result_ty;
    return res;
}

auto LLVMIRGen::try_gen_builtin_atomic(const std::string& fn_name, const parser::CallExpr& call)
    -> std::optional<std::string> {

    // ========================================================================
    // phase0c: real, all-width, ordering-honoring atomics.
    // These generic intrinsics (`atomic_*_ord[T]`, declared in core::sync) back
    // the std::sync::atomic wrapper types. Width is taken from the value operand
    // (or the [T] type parameter for `load`); memory ordering is honored via a
    // runtime switch on the `Ordering` argument (see emit_atomic_ordering_op).
    // ========================================================================
    static const std::unordered_map<std::string, std::string> ord_ops = {
        {"atomic_load_ord", "load"},  {"atomic_store_ord", "store"},
        {"atomic_swap_ord", "xchg"},  {"atomic_add_ord", "add"},
        {"atomic_sub_ord", "sub"},    {"atomic_and_ord", "and"},
        {"atomic_or_ord", "or"},      {"atomic_xor_ord", "xor"},
        {"atomic_max_ord", "max"},    {"atomic_min_ord", "min"},
        {"atomic_umax_ord", "umax"},  {"atomic_umin_ord", "umin"},
        {"atomic_cas_ord", "cas"},
    };

    // Resolve the LLVM element type for `load` (no value operand): prefer the
    // explicit [T] type parameter, else the pointer's pointee type.
    auto resolve_atomic_elem_type = [&](const parser::CallExpr& c) -> std::string {
        if (c.callee->is<parser::PathExpr>()) {
            const auto& pe = c.callee->as<parser::PathExpr>();
            if (pe.generics && !pe.generics->args.empty() && pe.generics->args[0].is_type()) {
                auto resolved = resolve_parser_type_with_subs(*pe.generics->args[0].as_type(),
                                                              current_type_subs_);
                std::string t = llvm_type_from_semantic(resolved, true);
                if (t != "void" && t != "{}") {
                    return t;
                }
            }
        }
        if (!c.args.empty()) {
            types::TypePtr at = infer_expr_type(*c.args[0]);
            if (at && at->is<types::PtrType>()) {
                std::string e = llvm_type_from_semantic(at->as<types::PtrType>().inner, true);
                if (e != "void" && e != "{}") {
                    return e;
                }
            }
        }
        return "i64";
    };

    if (auto op_it = ord_ops.find(fn_name); op_it != ord_ops.end()) {
        const std::string& kind = op_it->second;
        // arg 0 = pointer (ref/mut ref T)
        std::string ptr = gen_expr(*call.args[0]);
        if (last_expr_type_ == "i64") {
            std::string c = fresh_reg();
            emit_line("  " + c + " = inttoptr i64 " + ptr + " to ptr");
            ptr = c;
        }
        std::string ty;
        std::string val;
        std::string expected;
        std::string order_reg;
        std::string order_ty;
        if (kind == "load") {
            ty = resolve_atomic_elem_type(call);
            order_reg = gen_expr(*call.args[1]);
            order_ty = last_expr_type_;
        } else if (kind == "cas") {
            // atomic_cas_ord[T](ptr, expected, desired, success, failure) -> old
            expected = gen_expr(*call.args[1]);
            std::string exp_ty = last_expr_type_;
            val = gen_expr(*call.args[2]);
            ty = last_expr_type_;
            if (ty == "void" || ty.empty()) {
                ty = exp_ty;
            }
            order_reg = gen_expr(*call.args[3]); // success ordering; failure derived
            order_ty = last_expr_type_;
        } else {
            // store + rmw: atomic_*_ord[T](ptr, value, order)
            val = gen_expr(*call.args[1]);
            ty = last_expr_type_;
            order_reg = gen_expr(*call.args[2]);
            order_ty = last_expr_type_;
        }

        // Bool atomics: LLVM forbids i1 atomics, so operate on i8 storage.
        bool is_bool = (ty == "i1");
        std::string store_ty = is_bool ? "i8" : ty;
        if (is_bool) {
            if (!val.empty()) {
                std::string z = fresh_reg();
                emit_line("  " + z + " = zext i1 " + val + " to i8");
                val = z;
            }
            if (!expected.empty()) {
                std::string z = fresh_reg();
                emit_line("  " + z + " = zext i1 " + expected + " to i8");
                expected = z;
            }
        }

        std::string r =
            emit_atomic_ordering_op(kind, store_ty, ptr, val, expected, order_reg, order_ty);

        if (is_bool && !r.empty()) {
            std::string t = fresh_reg();
            emit_line("  " + t + " = trunc i8 " + r + " to i1");
            last_expr_type_ = "i1";
            return t;
        }
        return r.empty() ? std::string("0") : r;
    }

    // atomic_fence_ord(order) — real fence honoring the Ordering argument.
    if (fn_name == "atomic_fence_ord") {
        std::string order_reg = gen_expr(*call.args[0]);
        std::string order_ty = last_expr_type_;
        emit_atomic_ordering_op("fence", "", "", "", "", order_reg, order_ty);
        last_expr_type_ = "void";
        return "0";
    }

    // ========================================================================
    // phase0c (1.5 / L-107): inline the typed i32 refcount atomics used by
    // core::alloc::sync::Sync[T] instead of out-of-line C FFI (Interlocked*).
    // These were previously `@extern("atomic_*_i32")` calls into the C runtime;
    // intercepting them here lowers them to real inline LLVM atomics with the
    // same seq_cst semantics as the Windows Interlocked / __sync builtins they
    // replaced. This puts std Arc and core Sync on one atomic foundation.
    // ========================================================================
    if (fn_name == "atomic_fetch_add_i32" && call.args.size() >= 2) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string val = gen_expr(*call.args[1]);
        std::string r = fresh_reg();
        emit_line("  " + r + " = atomicrmw add ptr " + ptr + ", i32 " + val + " seq_cst, align 4");
        last_expr_type_ = "i32";
        return r;
    }
    if (fn_name == "atomic_fetch_sub_i32" && call.args.size() >= 2) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string val = gen_expr(*call.args[1]);
        std::string r = fresh_reg();
        emit_line("  " + r + " = atomicrmw sub ptr " + ptr + ", i32 " + val + " seq_cst, align 4");
        last_expr_type_ = "i32";
        return r;
    }
    if (fn_name == "atomic_swap_i32" && call.args.size() >= 2) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string val = gen_expr(*call.args[1]);
        std::string r = fresh_reg();
        emit_line("  " + r + " = atomicrmw xchg ptr " + ptr + ", i32 " + val + " seq_cst, align 4");
        last_expr_type_ = "i32";
        return r;
    }
    if (fn_name == "atomic_load_i32" && !call.args.empty()) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string r = fresh_reg();
        emit_line("  " + r + " = load atomic i32, ptr " + ptr + " seq_cst, align 4");
        last_expr_type_ = "i32";
        return r;
    }
    if (fn_name == "atomic_store_i32" && call.args.size() >= 2) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string val = gen_expr(*call.args[1]);
        emit_line("  store atomic i32 " + val + ", ptr " + ptr + " seq_cst, align 4");
        last_expr_type_ = "void";
        return "0";
    }
    if (fn_name == "atomic_compare_exchange_i32" && call.args.size() >= 3) {
        std::string ptr = gen_expr(*call.args[0]);
        std::string expected = gen_expr(*call.args[1]);
        std::string desired = gen_expr(*call.args[2]);
        std::string pair = fresh_reg();
        emit_line("  " + pair + " = cmpxchg ptr " + ptr + ", i32 " + expected + ", i32 " + desired +
                  " seq_cst seq_cst, align 4");
        std::string old = fresh_reg();
        emit_line("  " + old + " = extractvalue { i32, i1 } " + pair + ", 0");
        last_expr_type_ = "i32";
        return old;
    }
    if (fn_name == "atomic_fence" && call.args.empty()) {
        emit_line("  fence seq_cst");
        last_expr_type_ = "void";
        return "0";
    }
    if (fn_name == "atomic_fence_acquire" && call.args.empty()) {
        emit_line("  fence acquire");
        last_expr_type_ = "void";
        return "0";
    }
    if (fn_name == "atomic_fence_release" && call.args.empty()) {
        emit_line("  fence release");
        last_expr_type_ = "void";
        return "0";
    }

    // atomic_load(ptr) -> I32 - Thread-safe read
    if (fn_name == "atomic_load") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = load atomic i32, ptr " + ptr + " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // atomic_store(ptr, value) - Thread-safe write
    if (fn_name == "atomic_store") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            emit_line("  store atomic i32 " + val + ", ptr " + ptr + " seq_cst, align 4");
        }
        last_expr_type_ = "void";
        return "0";
    }

    // atomic_add(ptr, value) -> I32 - Atomic fetch-and-add, returns old value
    if (fn_name == "atomic_add") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = atomicrmw add ptr " + ptr + ", i32 " + val +
                      " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // atomic_sub(ptr, value) -> I32 - Atomic fetch-and-sub, returns old value
    if (fn_name == "atomic_sub") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = atomicrmw sub ptr " + ptr + ", i32 " + val +
                      " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // atomic_exchange(ptr, value) -> I32 - Atomic exchange, returns old value
    if (fn_name == "atomic_exchange") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = atomicrmw xchg ptr " + ptr + ", i32 " + val +
                      " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // atomic_cas(ptr, expected, desired) -> Bool - Compare-and-swap
    // Returns true if exchange happened (old value == expected)
    if (fn_name == "atomic_cas") {
        if (call.args.size() >= 3) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string expected = gen_expr(*call.args[1]);
            std::string desired = gen_expr(*call.args[2]);
            std::string cas_result = fresh_reg();
            std::string success = fresh_reg();
            emit_line("  " + cas_result + " = cmpxchg ptr " + ptr + ", i32 " + expected + ", i32 " +
                      desired + " seq_cst seq_cst, align 4");
            emit_line("  " + success + " = extractvalue { i32, i1 } " + cas_result + ", 1");
            last_expr_type_ = "i1";
            return success;
        }
        return "0";
    }

    // atomic_cas_val(ptr, expected, desired) -> I32 - CAS returning old value
    if (fn_name == "atomic_cas_val") {
        if (call.args.size() >= 3) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string expected = gen_expr(*call.args[1]);
            std::string desired = gen_expr(*call.args[2]);
            std::string cas_result = fresh_reg();
            std::string old_val = fresh_reg();
            emit_line("  " + cas_result + " = cmpxchg ptr " + ptr + ", i32 " + expected + ", i32 " +
                      desired + " seq_cst seq_cst, align 4");
            emit_line("  " + old_val + " = extractvalue { i32, i1 } " + cas_result + ", 0");
            last_expr_type_ = "i32";
            return old_val;
        }
        return "0";
    }

    // atomic_and(ptr, value) -> I32 - Atomic fetch-and-and
    if (fn_name == "atomic_and") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = atomicrmw and ptr " + ptr + ", i32 " + val +
                      " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // atomic_or(ptr, value) -> I32 - Atomic fetch-and-or
    if (fn_name == "atomic_or") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string val = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = atomicrmw or ptr " + ptr + ", i32 " + val +
                      " seq_cst, align 4");
            last_expr_type_ = "i32";
            return result;
        }
        return "0";
    }

    // fence() - Memory barrier (full fence)
    if (fn_name == "fence") {
        emit_line("  fence seq_cst");
        return "0";
    }

    // compiler_fence() - Compiler-only barrier (no hardware fence)
    if (fn_name == "compiler_fence") {
        emit_line("  fence syncscope(\"singlethread\") seq_cst");
        return "0";
    }

    // fence_acquire() - Acquire fence
    if (fn_name == "fence_acquire") {
        emit_line("  fence acquire");
        return "0";
    }

    // fence_release() - Release fence
    if (fn_name == "fence_release") {
        emit_line("  fence release");
        return "0";
    }

    // Typed atomic operations (atomic_fetch_add_i32, atomic_swap_i64, etc.) — REMOVED (Phase 24)
    // Now handled via @extern FFI declarations in core::alloc::sync.tml
    // atomic_fence, atomic_fence_acquire, atomic_fence_release — also removed (use @extern)
    // Generic atomics (atomic_load, atomic_store, atomic_add, etc.) still handled above as inline
    // LLVM

    return std::nullopt;
}

} // namespace tml::codegen
