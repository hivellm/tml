TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Compiler Intrinsics
//!
//! This file implements compiler intrinsics that map directly to LLVM instructions.
//! Intrinsics are `@intrinsic` decorated functions from `core::intrinsics`.
//!
//! ## Arithmetic Intrinsics
//!
//! | Intrinsic   | Integer   | Float    |
//! |-------------|-----------|----------|
//! | `llvm_add`  | `add`     | `fadd`   |
//! | `llvm_sub`  | `sub`     | `fsub`   |
//! | `llvm_mul`  | `mul`     | `fmul`   |
//! | `llvm_div`  | `sdiv`    | `fdiv`   |
//! | `llvm_rem`  | `srem`    | `frem`   |
//! | `llvm_neg`  | `sub 0,x` | `fneg`   |
//!
//! ## Comparison Intrinsics
//!
//! | Intrinsic  | Integer     | Float       |
//! |------------|-------------|-------------|
//! | `llvm_eq`  | `icmp eq`   | `fcmp oeq`  |
//! | `llvm_ne`  | `icmp ne`   | `fcmp one`  |
//! | `llvm_lt`  | `icmp slt`  | `fcmp olt`  |
//! | `llvm_le`  | `icmp sle`  | `fcmp ole`  |
//! | `llvm_gt`  | `icmp sgt`  | `fcmp ogt`  |
//! | `llvm_ge`  | `icmp sge`  | `fcmp oge`  |
//!
//! ## Bitwise Intrinsics
//!
//! | Intrinsic   | LLVM Instruction |
//! |-------------|------------------|
//! | `llvm_and`  | `and`            |
//! | `llvm_or`   | `or`             |
//! | `llvm_xor`  | `xor`            |
//! | `llvm_not`  | `xor x, -1`      |
//! | `llvm_shl`  | `shl`            |
//! | `llvm_shr`  | `ashr`           |
//!
//! ## Memory Intrinsics
//!
//! | Intrinsic     | Description                     |
//! |---------------|---------------------------------|
//! | `ptr_read`    | Load from pointer               |
//! | `ptr_write`   | Store to pointer                |
//! | `ptr_offset`  | GEP-based pointer arithmetic    |
//!
//! ## Slice Intrinsics
//!
//! | Intrinsic        | Description                   |
//! |------------------|-------------------------------|
//! | `slice_get`      | Get element reference         |
//! | `slice_get_mut`  | Get mutable element reference |
//! | `slice_set`      | Set element value             |
//! | `slice_offset`   | Offset slice pointer          |
//! | `slice_swap`     | Swap two elements             |
//!
//! ## Array Intrinsics
//!
//! | Intrinsic            | Description                  |
//! |----------------------|------------------------------|
//! | `array_as_ptr`       | Get array data pointer       |
//! | `array_as_mut_ptr`   | Get mutable array pointer    |
//! | `array_offset_ptr`   | Offset within array          |
//!
//! ## Compiler Hints
//!
//! | Intrinsic     | LLVM                      |
//! |---------------|---------------------------|
//! | `unreachable` | `unreachable`             |
//! | `assume`      | `@llvm.assume`            |
//! | `likely`      | `@llvm.expect.i1(x,true)` |
//! | `unlikely`    | `@llvm.expect.i1(x,false)`|
//! | `fence`       | `fence seq_cst`           |
//!
//! ## Bit Manipulation
//!
//! | Intrinsic    | LLVM Intrinsic      |
//! |--------------|---------------------|
//! | `ctlz`       | `@llvm.ctlz`        |
//! | `cttz`       | `@llvm.cttz`        |
//! | `ctpop`      | `@llvm.ctpop`       |
//! | `bswap`      | `@llvm.bswap`       |
//! | `bitreverse` | `@llvm.bitreverse`  |
//!
//! ## Math Intrinsics
//!
//! | Intrinsic  | LLVM Intrinsic  |
//! |------------|-----------------|
//! | `sqrt`     | `@llvm.sqrt`    |
//! | `sin`      | `@llvm.sin`     |
//! | `cos`      | `@llvm.cos`     |
//! | `log`      | `@llvm.log`     |
//! | `exp`      | `@llvm.exp`     |
//! | `pow`      | `@llvm.pow`     |
//! | `floor`    | `@llvm.floor`   |
//! | `ceil`     | `@llvm.ceil`    |
//! | `round`    | `@llvm.round`   |
//! | `trunc`    | `@llvm.trunc`   |
//! | `fma`      | `@llvm.fma`     |
//! | `fabs`     | `@llvm.fabs`    |

#include "codegen/llvm/llvm_ir_gen.hpp"

#include <unordered_set>

namespace tml::codegen {

auto LLVMIRGen::try_gen_intrinsic(const std::string& fn_name, const parser::CallExpr& call)
    -> std::optional<std::string> {

    // Known intrinsic function names (from core::intrinsics module)
    // These are matched by name rather than @intrinsic attribute for simplicity
    static const std::unordered_set<std::string> intrinsics = {
        "unreachable", "assume", "likely", "unlikely", "llvm_add", "llvm_sub", "llvm_mul",
        "llvm_div", "llvm_rem", "llvm_neg", "llvm_and", "llvm_or", "llvm_xor", "llvm_not",
        "llvm_shl", "llvm_shr", "llvm_eq", "llvm_ne", "llvm_lt", "llvm_le", "llvm_gt", "llvm_ge",
        "transmute", "size_of", "align_of", "alignof_type", "sizeof_type", "type_name", "type_id",
        "unchecked_mul", "unchecked_add", "unchecked_sub",
        "ptr_offset", "ptr_read", "ptr_read_clone", "ptr_write", "ptr_copy", "store_byte",
        // Reference-from-address conversions (zero-copy borrow accessors)
        "ptr_as_ref", "ptr_as_mut",
        "volatile_read",
        "volatile_write", "ptr_read_volatile", "ptr_write_volatile", "ptr_read_unaligned",
        "ptr_write_unaligned", "memcpy", "memmove", "memset", "atomic_load", "atomic_store",
        "atomic_cas", "atomic_exchange", "atomic_add", "atomic_sub", "atomic_and", "atomic_or",
        "atomic_xor", "fence", "compiler_fence", "black_box", "spin_loop_hint",
        // Slice intrinsics
        "slice_get", "slice_get_mut", "slice_set", "slice_swap", "slice_offset",
        // List zero-copy mutable element access (IndexMut) — element math from the
        // 32-byte List header {data@0, len@8, cap@16, stride@24}.
        "list_get_mut",
        // Math intrinsics
        "sqrt", "sin", "cos", "log", "exp", "pow", "floor", "ceil", "round", "trunc", "fma", "fabs",
        "copysign", "minnum", "maxnum",
        // Bit manipulation intrinsics
        "ctlz", "cttz", "ctpop", "bswap", "bitreverse",
        // Drop intrinsic - for explicit destruction
        "drop",
        // drop_in_place[T](mut ref T) - run T's destructor in place (no move)
        "drop_in_place",
        // Checked arithmetic intrinsics
        "checked_add", "checked_sub", "checked_mul", "checked_div",
        // Saturating arithmetic intrinsics
        "saturating_add", "saturating_sub", "saturating_mul",
        // Reflection intrinsics
        "field_count", "variant_count", "field_name", "field_type_id", "field_offset",
        // OOP reflection intrinsics
        "base_class", "is_abstract", "is_sealed", "method_count", "method_name", "is_virtual",
        "is_override", "is_static_method", "interface_method_count", "interface_method_name",
        "impl_count", "impl_name",
        // Dynamic function pointer call intrinsics
        "call_fn_ptr_i64", "call_fn_ptr_void", "call_fn_ptr_ptr",
        // Memory copy/set intrinsics
        "copy_nonoverlapping", "copy", "write_bytes",
        // SIMD vector intrinsics
        "simd_load", "simd_store", "simd_extract", "simd_insert", "simd_splat", "simd_load_ptr",
        "simd_bitmask",
        // Native SSE2 intrinsics
        "sse2_cmpeq_epi8", "sse2_movemask_epi8",
        // SSE2 comparison
        "sse2_cmpgt_epi8", "sse2_cmpeq_epi16", "sse2_cmpeq_epi32", "sse2_cmpgt_epi16",
        "sse2_cmpgt_epi32", "sse2_cmplt_epi8",
        // SSE2 bitwise
        "sse2_and_si128", "sse2_or_si128", "sse2_xor_si128", "sse2_andnot_si128",
        // SSE2 min/max
        "sse2_min_epu8", "sse2_max_epu8", "sse2_min_epi16", "sse2_max_epi16",
        // SSE2 movemask
        "sse2_movemask_ps", "sse2_movemask_pd",
        // SSE2 pack/unpack
        "sse2_packs_epi16", "sse2_packus_epi16", "sse2_packs_epi32", "sse2_unpacklo_epi8",
        "sse2_unpackhi_epi8",
        // SSE2 shift
        "sse2_slli_epi16", "sse2_slli_epi32", "sse2_slli_epi64", "sse2_srli_epi16",
        "sse2_srli_epi32", "sse2_srli_epi64", "sse2_srai_epi16", "sse2_srai_epi32",
        // SSE2 memory
        "sse2_storeu_si128", "sse2_store_si128",
        // SSE4.2 string comparison
        "sse42_cmpistrm", "sse42_cmpistri", "sse42_cmpestrm", "sse42_cmpestri",
        // SSE4.2 CRC32
        "sse42_crc32_u8", "sse42_crc32_u16", "sse42_crc32_u32", "sse42_crc32_u64",
        // POPCNT
        "popcnt_u32", "popcnt_u64",
        // AVX2 comparison
        "avx2_cmpeq_epi8", "avx2_cmpeq_epi16", "avx2_cmpeq_epi32", "avx2_cmpgt_epi8",
        "avx2_cmpgt_epi16", "avx2_cmpgt_epi32",
        // AVX2 bitwise & movemask
        "avx2_and_si256", "avx2_or_si256", "avx2_xor_si256", "avx2_movemask_epi8",
        // AVX2 shuffle & permute
        "avx2_shuffle_epi8", "avx2_permute4x64_epi64", "avx2_permute2x128_si256",
        // AVX2 horizontal & pack
        "avx2_hadd_epi16", "avx2_hadd_epi32", "avx2_packs_epi16", "avx2_packs_epi32",
        "avx2_packus_epi16", "avx2_packus_epi32",
        // AVX2 gather
        "avx2_gather_epi32", "avx2_gather_epi64", "avx2_gather_ps",
        // AVX2 variable shift
        "avx2_sllv_epi32", "avx2_sllv_epi64", "avx2_srlv_epi32", "avx2_srlv_epi64",
        // FMA intrinsics
        "fma_fmadd_ps", "fma_fmadd_pd", "fma_fmsub_ps", "fma_fmsub_pd", "fma_fnmadd_ps",
        "fma_fnmadd_pd", "fma_fmadd_ss", "fma_fmadd_sd",
        // Array element intrinsics
        "array_take", "array_get", "array_get_ref", "array_set", "array_uninit"};

    // Extract base name for intrinsic matching - handles qualified paths like
    // "core::intrinsics::sqrt" by extracting just "sqrt"
    std::string base_name = fn_name;
    if (fn_name.find("::") != std::string::npos) {
        size_t last_sep = fn_name.rfind("::");
        if (last_sep != std::string::npos) {
            base_name = fn_name.substr(last_sep + 2);
        }
    }

    if (intrinsics.find(base_name) == intrinsics.end()) {
        return std::nullopt;
    }

    // Guard: Math intrinsics like "log", "exp", "sin" etc. can collide with
    // user-defined functions (e.g., std::console::log). Only treat as an intrinsic
    // if the call is to a known intrinsic module or an unqualified name.
    // Qualified calls from non-intrinsic modules (e.g., "console::log") are skipped.
    static const std::unordered_set<std::string> math_intrinsic_names = {
        "sqrt",  "sin",   "cos", "log",  "exp",    "pow",    "floor",   "ceil",
        "round", "trunc", "fma", "fabs", "minnum", "maxnum", "copysign"};
    if (math_intrinsic_names.count(base_name) > 0 && fn_name.find("::") != std::string::npos) {
        // Allow intrinsic paths: unqualified names, core::intrinsics::*,
        // core::runtime::intrinsics::*, std::math::*, and math::* (common qualified intrinsic call
        // patterns)
        bool is_intrinsic_path =
            (fn_name.find("intrinsics::") != std::string::npos ||
             fn_name.find("std::math::") != std::string::npos || fn_name.find("math::") == 0);
        if (!is_intrinsic_path) {
            // This is a module-qualified call like "console::log" — not a math intrinsic
            return std::nullopt;
        }
    }

    // Same collision guard for `array_*` intrinsics: `json::array_get`,
    // `json::array_len`, `std::collections::array_set` etc. are NOT calls
    // to the element-access intrinsics at all — they're FFI/free functions
    // in other modules that happen to share the suffix. Treat as intrinsic
    // only when unqualified or explicitly in an `intrinsics::` path.
    static const std::unordered_set<std::string> array_intrinsic_names = {
        "array_take", "array_get", "array_get_ref", "array_set", "array_uninit"};
    if (array_intrinsic_names.count(base_name) > 0 && fn_name.find("::") != std::string::npos) {
        bool is_intrinsic_path = fn_name.find("intrinsics::") != std::string::npos;
        if (!is_intrinsic_path) {
            return std::nullopt;
        }
    }

    // Use base_name for all subsequent intrinsic checks
    const std::string& intrinsic_name = base_name;

    // Coverage instrumentation for intrinsics
    // This tracks all intrinsic calls uniformly, regardless of which specific intrinsic
    emit_coverage(intrinsic_name);

    // Function signature lookup (used by some intrinsics for type info)
    auto func_sig = env_.lookup_func(fn_name);

    // Helper: check if a type string is a float type (scalar or vector)
    // Matches "float", "double", "<N x float>", "<N x double>"
    auto is_float_type = [](const std::string& t) -> bool {
        if (t == "float" || t == "double")
            return true;
        if (t.starts_with("<") &&
            (t.find("x float>") != std::string::npos || t.find("x double>") != std::string::npos))
            return true;
        return false;
    };

    // ============================================================================
    // Arithmetic Intrinsics
    // ============================================================================

    // llvm_add[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_add") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fadd " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = add " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_sub[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_sub") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fsub " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = sub " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_mul[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_mul") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fmul " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = mul " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_div[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_div") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fdiv " + a_type + " " + a + ", " + b);
            } else {
                // Default to signed division for now
                emit_line("  " + result + " = sdiv " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_rem[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_rem") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = frem " + a_type + " " + a + ", " + b);
            } else {
                // Default to signed remainder
                emit_line("  " + result + " = srem " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_neg[T](a: T) -> T
    if (intrinsic_name == "llvm_neg") {
        if (!call.args.empty()) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fneg " + a_type + " " + a);
            } else {
                emit_line("  " + result + " = sub " + a_type + " 0, " + a);
            }
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // ============================================================================
    // Comparison Intrinsics
    // ============================================================================

    // llvm_eq[T](a: T, b: T) -> Bool (or <N x i1> for vector types)
    if (intrinsic_name == "llvm_eq") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp oeq " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = icmp eq " + a_type + " " + a + ", " + b);
            }
            // Vector comparison returns <N x i1>, scalar returns i1
            if (a_type.starts_with("<")) {
                auto space_pos = a_type.find(' ');
                std::string n = a_type.substr(1, space_pos - 1);
                last_expr_type_ = "<" + n + " x i1>";
            } else {
                last_expr_type_ = "i1";
            }
            return result;
        }
        return "0";
    }

    // llvm_ne[T](a: T, b: T) -> Bool (or <N x i1> for vector types)
    if (intrinsic_name == "llvm_ne") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp one " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = icmp ne " + a_type + " " + a + ", " + b);
            }
            // Vector comparison returns <N x i1>, scalar returns i1
            if (a_type.starts_with("<")) {
                auto space_pos = a_type.find(' ');
                std::string n = a_type.substr(1, space_pos - 1);
                last_expr_type_ = "<" + n + " x i1>";
            } else {
                last_expr_type_ = "i1";
            }
            return result;
        }
        return "0";
    }

    // llvm_lt[T](a: T, b: T) -> Bool
    if (intrinsic_name == "llvm_lt") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp olt " + a_type + " " + a + ", " + b);
            } else {
                // Default to signed comparison
                emit_line("  " + result + " = icmp slt " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = "i1";
            return result;
        }
        return "0";
    }

    // llvm_le[T](a: T, b: T) -> Bool
    if (intrinsic_name == "llvm_le") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp ole " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = icmp sle " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = "i1";
            return result;
        }
        return "0";
    }

    // llvm_gt[T](a: T, b: T) -> Bool
    if (intrinsic_name == "llvm_gt") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp ogt " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = icmp sgt " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = "i1";
            return result;
        }
        return "0";
    }

    // llvm_ge[T](a: T, b: T) -> Bool
    if (intrinsic_name == "llvm_ge") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();

            if (is_float_type(a_type)) {
                emit_line("  " + result + " = fcmp oge " + a_type + " " + a + ", " + b);
            } else {
                emit_line("  " + result + " = icmp sge " + a_type + " " + a + ", " + b);
            }
            last_expr_type_ = "i1";
            return result;
        }
        return "0";
    }

    // ============================================================================
    // Bitwise Intrinsics
    // ============================================================================

    // llvm_and[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_and") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = and " + a_type + " " + a + ", " + b);
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_or[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_or") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = or " + a_type + " " + a + ", " + b);
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_xor[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_xor") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = xor " + a_type + " " + a + ", " + b);
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_not[T](a: T) -> T
    if (intrinsic_name == "llvm_not") {
        if (!call.args.empty()) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string result = fresh_reg();
            emit_line("  " + result + " = xor " + a_type + " " + a + ", -1");
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_shl[T](a: T, b: T) -> T
    if (intrinsic_name == "llvm_shl") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            emit_line("  " + result + " = shl " + a_type + " " + a + ", " + b);
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // llvm_shr[T](a: T, b: T) -> T (arithmetic shift right for signed)
    if (intrinsic_name == "llvm_shr") {
        if (call.args.size() >= 2) {
            std::string a = gen_expr(*call.args[0]);
            std::string a_type = last_expr_type_;
            std::string b = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            // Default to arithmetic shift (preserves sign)
            emit_line("  " + result + " = ashr " + a_type + " " + a + ", " + b);
            last_expr_type_ = a_type;
            return result;
        }
        return "0";
    }

    // ============================================================================
    // Memory Intrinsics
    // ============================================================================

    // Helper: resolve element type for ptr_read/ptr_write family intrinsics
    // Priority: 1) generic type param [T], 2) pointer inner type, 3) default i32
    auto resolve_ptr_elem_type = [&](const parser::CallExpr& c, int ptr_arg_idx) -> std::string {
        // Try generic type parameter first (e.g., ptr_read[I32](...))
        if (c.callee->is<parser::PathExpr>()) {
            const auto& path_expr = c.callee->as<parser::PathExpr>();
            if (path_expr.generics && !path_expr.generics->args.empty()) {
                const auto& first_arg = path_expr.generics->args[0];
                if (first_arg.is_type()) {
                    auto resolved =
                        resolve_parser_type_with_subs(*first_arg.as_type(), current_type_subs_);
                    std::string type_llvm = llvm_type_from_semantic(resolved, true);
                    if (type_llvm != "void" && type_llvm != "{}")
                        return type_llvm;
                }
            }
        }
        // Fall back to pointer inner type
        if (ptr_arg_idx < static_cast<int>(c.args.size())) {
            types::TypePtr arg_type = infer_expr_type(*c.args[ptr_arg_idx]);
            if (arg_type && arg_type->is<types::PtrType>()) {
                std::string elem =
                    llvm_type_from_semantic(arg_type->as<types::PtrType>().inner, true);
                if (elem != "void" && elem != "{}")
                    return elem;
            }
        }
        return std::string("i32"); // Default
    };

    // ptr_read[T](ptr: Ptr[T]) -> T
    if (intrinsic_name == "ptr_read") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string elem_type = resolve_ptr_elem_type(call, 0);

            std::string result = fresh_reg();
            emit_line("  " + result + " = load " + elem_type + ", ptr " + ptr);
            last_expr_type_ = elem_type;
            return result;
        }
        return "0";
    }

    // ptr_read_clone[T](ptr: Ptr[T]) -> T
    //
    // Like ptr_read, but if T has a non-trivial Duplicate impl (i.e. T is an
    // aggregate / struct / enum, not a primitive), emit a call to T::duplicate
    // on the bitwise-loaded slot. The bitwise temp itself is NOT registered
    // for drop — its inner refcounted handles continue to be owned by the
    // caller-side slot, while the duplicated result has its own bumped
    // refcounts. This is the codegen-level fix for the Shared/HashMap/List
    // get aliasing class (phase24n).
    //
    // For primitive T (i1/i8/i16/i32/i64/i128/f32/f64/ptr) the result is
    // identical to ptr_read — no duplicate call is emitted.
    if (intrinsic_name == "ptr_read_clone") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string elem_type = resolve_ptr_elem_type(call, 0);

            // 1. Bitwise load (current ptr_read behavior)
            std::string raw = fresh_reg();
            emit_line("  " + raw + " = load " + elem_type + ", ptr " + ptr);
            last_expr_type_ = elem_type;

            // 2. If T is a primitive LLVM type, duplicate is identity — return
            //    the bitwise load directly.
            //    Primitives covered: i1/i8/i16/i32/i64/i128/f32/f64/ptr.
            auto is_primitive_llvm = [](const std::string& t) -> bool {
                return t == "i1" || t == "i8" || t == "i16" || t == "i32" || t == "i64" ||
                       t == "i128" || t == "f32" || t == "f64" || t == "ptr" || t == "void";
            };
            if (is_primitive_llvm(elem_type)) {
                return raw;
            }

            // 3. T is an aggregate (struct/enum). Look up its Duplicate impl
            //    via mangle_impl_method. Strip the LLVM "%struct." or "%enum."
            //    prefix to recover the type's mangled name.
            std::string type_name = elem_type;
            if (type_name.size() > 8 && type_name.substr(0, 8) == "%struct.") {
                type_name = type_name.substr(8);
            } else if (type_name.size() > 6 && type_name.substr(0, 6) == "%enum.") {
                type_name = type_name.substr(6);
            } else {
                // Unrecognized aggregate form — fall back to bitwise read.
                // (Tuples, arrays, etc. — these don't have nested refcounted
                // handles in practice; bitwise is fine.)
                return raw;
            }

            // 4a. Detect whether T actually has a Duplicate impl available.
            //     Three sources:
            //       (i)   @derive(Duplicate) / @auto(duplicate) on the struct
            //             or enum decl (`struct_decls_` / `pending_generic_structs_`
            //             / pending_generic_enums_).
            //       (ii)  Manual `impl[T] Duplicate for X[T]` in
            //             `pending_generic_impls_` (Shared, Heap, Box, Rc, ...).
            //       (iii) Library type whose Duplicate is auto-derived at
            //             instantiation time via `gen_derive_duplicate_instantiation`
            //             (covered by case (i) on the base struct decl).
            //
            //     If none of these are present, T does NOT support
            //     duplicate() — fall back to bitwise read. This is correct
            //     for pure POD aggregates (e.g. CQualifiers) which do not
            //     contain refcounted handles and thus do not need a clone.
            auto has_duplicate_decoration = [](const auto& decorators) -> bool {
                for (const auto& deco : decorators) {
                    if (deco.name != "derive" && deco.name != "auto") {
                        continue;
                    }
                    for (const auto& arg : deco.args) {
                        if (arg->template is<parser::IdentExpr>()) {
                            const auto& name = arg->template as<parser::IdentExpr>().name;
                            if (name == "Duplicate" || name == "Copy" ||
                                name == "duplicate") {
                                return true;
                            }
                        }
                    }
                }
                return false;
            };

            // Strip the generic instantiation suffix to get the base type
            // name for impl/decorator lookup.
            std::string base_type_for_lookup = type_name;
            std::string type_arg_for_lookup;
            auto dunder_split = type_name.find("__");
            if (dunder_split != std::string::npos) {
                base_type_for_lookup = type_name.substr(0, dunder_split);
                type_arg_for_lookup = type_name.substr(dunder_split + 2);
            }

            bool has_duplicate_impl = false;

            // Check struct decls (local + library generic).
            auto sd_it = struct_decls_.find(base_type_for_lookup);
            if (sd_it != struct_decls_.end() && sd_it->second) {
                if (has_duplicate_decoration(sd_it->second->decorators)) {
                    has_duplicate_impl = true;
                }
            }
            if (!has_duplicate_impl) {
                auto pgs_it = pending_generic_structs_.find(base_type_for_lookup);
                if (pgs_it != pending_generic_structs_.end() && pgs_it->second) {
                    if (has_duplicate_decoration(pgs_it->second->decorators)) {
                        has_duplicate_impl = true;
                    }
                }
            }

            // Check enum decls (local + library generic).
            if (!has_duplicate_impl) {
                auto pge_it = pending_generic_enums_.find(base_type_for_lookup);
                if (pge_it != pending_generic_enums_.end() && pge_it->second) {
                    if (has_duplicate_decoration(pge_it->second->decorators)) {
                        has_duplicate_impl = true;
                    }
                }
            }

            // Check manual `impl Duplicate for X[T]` in
            // pending_generic_impls_ / pending_generic_impls_all_.
            if (!has_duplicate_impl) {
                auto chk_impl = [&](const parser::ImplDecl& impl) -> bool {
                    for (const auto& m : impl.methods) {
                        if (m.name == "duplicate") {
                            return true;
                        }
                    }
                    return false;
                };
                auto pi_it = pending_generic_impls_.find(base_type_for_lookup);
                if (pi_it != pending_generic_impls_.end() && pi_it->second &&
                    chk_impl(*pi_it->second)) {
                    has_duplicate_impl = true;
                }
                if (!has_duplicate_impl) {
                    auto pia_it = pending_generic_impls_all_.find(base_type_for_lookup);
                    if (pia_it != pending_generic_impls_all_.end()) {
                        for (const parser::ImplDecl* alt : pia_it->second) {
                            if (alt && chk_impl(*alt)) {
                                has_duplicate_impl = true;
                                break;
                            }
                        }
                    }
                }
            }

            // Whether we must synthesize a structural clone below (a
            // needs-drop aggregate with no explicit Duplicate impl/derive).
            bool synthesize_structural_clone = false;
            if (!has_duplicate_impl) {
                // No explicit Duplicate. A bitwise read is only sound when T is
                // GENUINELY handle-free. If T's drop-glue would decrement nested
                // refcounted handles (Shared/Heap/Str/nested aggregate), then a
                // bitwise read aliases those handles and the copy's later drop
                // double-frees — the exact phase24 class this intrinsic exists
                // to prevent. Detect this SYMMETRICALLY with the drop-glue
                // predicate (mode-independent: no reliance on suite packing or
                // restored library state) and synthesize a field-wise clone.
                bool needs_clone = env_.type_needs_drop(type_name) ||
                                   env_.type_needs_drop(base_type_for_lookup) ||
                                   struct_has_droppable_field(type_name);
                if (!needs_clone) {
                    // T is a genuinely handle-free POD aggregate — bitwise read
                    // is correct. (Conservative fallback preserved.)
                    return raw;
                }
                synthesize_structural_clone = true;
            }

            std::string dup_func = "@" + mangle_impl_method(type_name, "duplicate");

            // Synthesize the structural duplicate now so `dup_func` resolves at
            // the call emitted below. If no field layout is available we cannot
            // build a sound clone — fall back to a bitwise read rather than emit
            // a call to an undefined symbol.
            if (synthesize_structural_clone) {
                if (!gen_structural_duplicate(type_name)) {
                    return raw;
                }
            }

            // 4a-bis. For non-generic local/library structs and enums with
            //     @derive(Duplicate) / @auto(duplicate), drive the derive
            //     emitter directly — but ONLY if the function isn't already
            //     generated. The emitter is idempotent
            //     (`generated_functions_` guards prevent double emission)
            //     and generates the duplicate function into
            //     `type_defs_buffer_`. This is necessary because
            //     `gen_struct_decl` / `gen_enum_decl` skip the derive
            //     emitters when the type was pre-registered by
            //     `runtime_modules.cpp` (a common path for library types).
            if (generated_functions_.count(dup_func) == 0 &&
                sd_it != struct_decls_.end() && sd_it->second &&
                has_duplicate_decoration(sd_it->second->decorators)) {
                gen_derive_duplicate_struct(*sd_it->second);
            }

            // 4. Queue generation of T::duplicate so the symbol resolves at
            //    link time. Two cases to handle:
            //
            //    (a) Generic library type with manual `impl[T] Duplicate for
            //        Foo[T]` (e.g. Shared, Heap, Box) — find the impl in
            //        `pending_generic_impls_` keyed by base type name and
            //        push a PendingImplMethod for the `duplicate` method
            //        with type_subs for the generic param.
            //
            //    (b) Local @derive(Duplicate) / @auto(duplicate) struct or
            //        enum — `gen_derive_duplicate_struct` /
            //        `gen_derive_duplicate_instantiation` is wired through
            //        the regular dispatch path; raw IR call sites still need
            //        the function emitted, so we defer to the recovery
            //        verify-and-recover loop in `runtime_modules_library.cpp`
            //        for those (no extra work here).
            //
            // The generated function is what consumes the ptr argument we
            // pass below.
            {
                // Strip method-level type suffix from name to extract base
                // type. Pattern: "Shared__Inner" -> base "Shared", arg "Inner".
                std::string base_type = type_name;
                std::string type_arg_str;
                auto dunder = type_name.find("__");
                if (dunder != std::string::npos) {
                    base_type = type_name.substr(0, dunder);
                    type_arg_str = type_name.substr(dunder + 2);
                }

                // Look for a generic impl block keyed by base type.
                auto impl_it = pending_generic_impls_.find(base_type);
                if (impl_it != pending_generic_impls_.end()) {
                    const auto& impl_block = *impl_it->second;
                    // Find the duplicate method in the impl block.
                    const parser::FuncDecl* dup_method = nullptr;
                    for (const auto& m : impl_block.methods) {
                        if (m.name == "duplicate") {
                            dup_method = &m;
                            break;
                        }
                    }
                    // Also check pending_generic_impls_all_ for additional
                    // impl blocks of the same base type (e.g. impl Drop AND
                    // impl Duplicate are stored separately).
                    if (!dup_method) {
                        auto all_it = pending_generic_impls_all_.find(base_type);
                        if (all_it != pending_generic_impls_all_.end()) {
                            for (const parser::ImplDecl* alt_impl : all_it->second) {
                                for (const auto& m : alt_impl->methods) {
                                    if (m.name == "duplicate") {
                                        dup_method = &m;
                                        break;
                                    }
                                }
                                if (dup_method) {
                                    break;
                                }
                            }
                        }
                    }

                    if (dup_method) {
                        std::string mangled_method =
                            mangle_impl_method(type_name, "duplicate");
                        if (generated_impl_methods_.count(mangled_method) == 0) {
                            // Build type_subs from the type arg suffix.
                            // Recover a TypePtr from the mangled type-arg
                            // string: handles primitives directly and falls
                            // back to a NamedType for aggregates. Sufficient
                            // for the duplicate dispatch — the actual codegen
                            // re-resolves any nested generics.
                            std::unordered_map<std::string, types::TypePtr> type_subs;
                            if (impl_block.generics.size() == 1 && !type_arg_str.empty()) {
                                types::TypePtr type_arg;
                                if (type_arg_str == "I8")
                                    type_arg = types::make_primitive(types::PrimitiveKind::I8);
                                else if (type_arg_str == "I16")
                                    type_arg = types::make_primitive(types::PrimitiveKind::I16);
                                else if (type_arg_str == "I32")
                                    type_arg = types::make_i32();
                                else if (type_arg_str == "I64")
                                    type_arg = types::make_i64();
                                else if (type_arg_str == "U8")
                                    type_arg = types::make_primitive(types::PrimitiveKind::U8);
                                else if (type_arg_str == "U16")
                                    type_arg = types::make_primitive(types::PrimitiveKind::U16);
                                else if (type_arg_str == "U32")
                                    type_arg = types::make_primitive(types::PrimitiveKind::U32);
                                else if (type_arg_str == "U64")
                                    type_arg = types::make_primitive(types::PrimitiveKind::U64);
                                else if (type_arg_str == "F32")
                                    type_arg = types::make_primitive(types::PrimitiveKind::F32);
                                else if (type_arg_str == "F64")
                                    type_arg = types::make_f64();
                                else if (type_arg_str == "Bool")
                                    type_arg = types::make_bool();
                                else if (type_arg_str == "Str")
                                    type_arg = types::make_str();
                                else {
                                    // Aggregate — synthesize a NamedType.
                                    auto t = std::make_shared<types::Type>();
                                    types::NamedType named;
                                    named.name = type_arg_str;
                                    t->kind = std::move(named);
                                    type_arg = t;
                                }
                                if (type_arg) {
                                    type_subs[impl_block.generics[0].name] = type_arg;
                                }
                            }
                            pending_impl_method_instantiations_.push_back(PendingImplMethod{
                                type_name, "duplicate", type_subs, base_type, "",
                                /*is_library_type=*/true});
                            generated_impl_methods_.insert(mangled_method);
                        }
                    }
                }
            }

            // 5. Spill bitwise load to a temp alloca so we can pass it as ptr
            //    to T::duplicate(ptr).  This temp is deliberately NOT
            //    registered for drop — it's a transient bitwise alias whose
            //    inner refcounted handles still belong to the source slot.
            std::string spill = fresh_reg();
            emit_line("  " + spill + " = alloca " + elem_type);
            emit_line("  store " + elem_type + " " + raw + ", ptr " + spill);

            // 6. Call T::duplicate(spill) — refcount-bumps every nested handle.
            std::string dup_result = fresh_reg();
            emit_line("  " + dup_result + " = call " + elem_type + " " + dup_func + "(ptr " +
                      spill + ")");

            // 7. Return the duplicated result. last_expr_type_ already set.
            return dup_result;
        }
        return "0";
    }

    // ptr_as_ref[T](addr: I64) -> ref T
    // ptr_as_mut[T](addr: I64) -> mut ref T
    //
    // Zero-copy borrow accessors: reinterpret a raw integer address as a
    // reference. A `ref T` / `mut ref T` lowers to a plain `ptr` in LLVM, so the
    // only work is `inttoptr` when the argument is an i64 (the common case —
    // callers pass `this.ptr.addr()` / `this.ptr as I64`). If the argument is
    // already a `ptr` (e.g. a pointer field), pass it through unchanged. The
    // result is tagged `ptr` so downstream field/deref codegen treats it as a
    // reference, NOT the silent i32-default the generic-call path would produce.
    if (intrinsic_name == "ptr_as_ref" || intrinsic_name == "ptr_as_mut") {
        if (!call.args.empty()) {
            std::string addr = gen_expr(*call.args[0]);
            std::string addr_type = last_expr_type_;
            if (addr_type == "ptr") {
                // Already a pointer — reference is the same value.
                last_expr_type_ = "ptr";
                return addr;
            }
            // Normalize any integer width to i64, then inttoptr.
            if (addr_type != "i64") {
                std::string ext = fresh_reg();
                if (addr_type == "i32" || addr_type == "i16" || addr_type == "i8" ||
                    addr_type == "i1") {
                    emit_line("  " + ext + " = sext " + addr_type + " " + addr + " to i64");
                    addr = ext;
                } else if (addr_type == "i128") {
                    emit_line("  " + ext + " = trunc i128 " + addr + " to i64");
                    addr = ext;
                }
            }
            std::string result = fresh_reg();
            emit_line("  " + result + " = inttoptr i64 " + addr + " to ptr");
            last_expr_type_ = "ptr";
            return result;
        }
        return "null";
    }

    // ptr_write[T](ptr: Ptr[T], val: T)
    if (intrinsic_name == "ptr_write") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            // If the pointer argument is i64 (e.g., RawMutPtr.addr field),
            // convert it to ptr with inttoptr
            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string val = gen_expr(*call.args[1]);
            std::string val_type = last_expr_type_;
            emit_line("  store " + val_type + " " + val + ", ptr " + ptr);
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // drop_in_place[T](value: mut ref T)
    //
    // Compiler intrinsic (L-022 fix): runs T's destructor on the value the
    // pointer addresses, WITHOUT moving it. The library body of
    // `core::ops::drop_in_place` is `lowlevel { drop_in_place(value) }`; that
    // inner self-call is intercepted here and lowered to the monomorphized drop
    // glue for the concrete pointee type T, instead of a (recursive) function
    // call. No-op when T is trivially destructible.
    if (intrinsic_name == "drop_in_place") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;
            // The argument is a `mut ref T` / `*T`, which lowers to `ptr`. If it
            // materialized as an integer address, normalize with inttoptr.
            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            // Recover the concrete pointee type T at this monomorphized site.
            types::TypePtr pointee;
            // 1. Explicit generic argument: drop_in_place[T](...)
            if (call.callee->is<parser::PathExpr>()) {
                const auto& path_expr = call.callee->as<parser::PathExpr>();
                if (path_expr.generics && !path_expr.generics->args.empty() &&
                    path_expr.generics->args[0].is_type()) {
                    pointee = resolve_parser_type_with_subs(*path_expr.generics->args[0].as_type(),
                                                            current_type_subs_);
                }
            }
            // 2. Otherwise infer from the argument: `mut ref T` / `*T` → pointee T,
            //    then substitute any active generic params (T → concrete).
            if (!pointee) {
                types::TypePtr arg_type = infer_expr_type(*call.args[0]);
                if (arg_type) {
                    if (arg_type->is<types::RefType>()) {
                        pointee = arg_type->as<types::RefType>().inner;
                    } else if (arg_type->is<types::PtrType>()) {
                        pointee = arg_type->as<types::PtrType>().inner;
                    } else {
                        // Fallback: the arg was already a value place of type T.
                        pointee = arg_type;
                    }
                }
                if (pointee) {
                    pointee = apply_type_substitutions(pointee, current_type_subs_);
                }
            }

            if (pointee) {
                emit_drop_in_place_glue(ptr, pointee);
            }
            last_expr_type_ = "void";
            return std::string("0");
        }
        return std::string("0");
    }

    // store_byte(ptr: *U8, offset: I64, byte: I32) - store byte at ptr+offset
    // Optimized for tight loops - combines GEP and store in one intrinsic
    if (intrinsic_name == "store_byte") {
        if (call.args.size() >= 3) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string offset = gen_expr(*call.args[1]);
            std::string byte_val = gen_expr(*call.args[2]);
            std::string gep_reg = fresh_reg();
            std::string trunc_reg = fresh_reg();
            // GEP to get offset pointer
            emit_line("  " + gep_reg + " = getelementptr i8, ptr " + ptr + ", i64 " + offset);
            // Truncate I32 to i8
            emit_line("  " + trunc_reg + " = trunc i32 " + byte_val + " to i8");
            // Store the byte
            emit_line("  store i8 " + trunc_reg + ", ptr " + gep_reg);
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // ptr_read_volatile[T](ptr) -> T
    // Like ptr_read but with volatile semantics (prevents reordering/elimination)
    if (intrinsic_name == "ptr_read_volatile" || intrinsic_name == "volatile_read") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string elem_type = resolve_ptr_elem_type(call, 0);

            std::string result = fresh_reg();
            emit_line("  " + result + " = load volatile " + elem_type + ", ptr " + ptr);
            last_expr_type_ = elem_type;
            return result;
        }
        return "0";
    }

    // ptr_write_volatile[T](ptr, val)
    // Like ptr_write but with volatile semantics
    if (intrinsic_name == "ptr_write_volatile" || intrinsic_name == "volatile_write") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string val = gen_expr(*call.args[1]);
            std::string val_type = last_expr_type_;
            emit_line("  store volatile " + val_type + " " + val + ", ptr " + ptr);
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // ptr_read_unaligned[T](ptr) -> T
    // Like ptr_read but with align 1 (no alignment requirement)
    if (intrinsic_name == "ptr_read_unaligned") {
        if (!call.args.empty()) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string elem_type = resolve_ptr_elem_type(call, 0);

            std::string result = fresh_reg();
            emit_line("  " + result + " = load " + elem_type + ", ptr " + ptr + ", align 1");
            last_expr_type_ = elem_type;
            return result;
        }
        return "0";
    }

    // ptr_write_unaligned[T](ptr, val)
    // Like ptr_write but with align 1 (no alignment requirement)
    if (intrinsic_name == "ptr_write_unaligned") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);
            std::string ptr_type = last_expr_type_;

            if (ptr_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + ptr + " to ptr");
                ptr = conv;
            }

            std::string val = gen_expr(*call.args[1]);
            std::string val_type = last_expr_type_;
            emit_line("  store " + val_type + " " + val + ", ptr " + ptr + ", align 1");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // memcpy(dst, src, size) - non-overlapping memory copy
    if (intrinsic_name == "memcpy") {
        if (call.args.size() >= 3) {
            std::string dst = gen_expr(*call.args[0]);
            std::string dst_type = last_expr_type_;
            if (dst_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + dst + " to ptr");
                dst = conv;
            }

            std::string src = gen_expr(*call.args[1]);
            std::string src_type = last_expr_type_;
            if (src_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + src + " to ptr");
                src = conv;
            }

            std::string size = gen_expr(*call.args[2]);
            std::string size_type = last_expr_type_;
            std::string size64 = size;
            if (size_type == "i32") {
                size64 = fresh_reg();
                emit_line("  " + size64 + " = sext i32 " + size + " to i64");
            }

            emit_line("  call void @llvm.memcpy.p0.p0.i64(ptr " + dst + ", ptr " + src + ", i64 " +
                      size64 + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // memmove(dst, src, size) - potentially overlapping memory copy
    if (intrinsic_name == "memmove") {
        if (call.args.size() >= 3) {
            std::string dst = gen_expr(*call.args[0]);
            std::string dst_type = last_expr_type_;
            if (dst_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + dst + " to ptr");
                dst = conv;
            }

            std::string src = gen_expr(*call.args[1]);
            std::string src_type = last_expr_type_;
            if (src_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + src + " to ptr");
                src = conv;
            }

            std::string size = gen_expr(*call.args[2]);
            std::string size_type = last_expr_type_;
            std::string size64 = size;
            if (size_type == "i32") {
                size64 = fresh_reg();
                emit_line("  " + size64 + " = sext i32 " + size + " to i64");
            }

            emit_line("  call void @llvm.memmove.p0.p0.i64(ptr " + dst + ", ptr " + src + ", i64 " +
                      size64 + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // memset(dst, value, size) - fill memory with byte value
    if (intrinsic_name == "memset") {
        if (call.args.size() >= 3) {
            std::string dst = gen_expr(*call.args[0]);
            std::string dst_type = last_expr_type_;
            if (dst_type == "i64") {
                std::string conv = fresh_reg();
                emit_line("  " + conv + " = inttoptr i64 " + dst + " to ptr");
                dst = conv;
            }

            std::string val = gen_expr(*call.args[1]);
            std::string val_type = last_expr_type_;
            // Truncate to i8 if needed
            std::string val8 = val;
            if (val_type != "i8") {
                val8 = fresh_reg();
                emit_line("  " + val8 + " = trunc " + val_type + " " + val + " to i8");
            }

            std::string size = gen_expr(*call.args[2]);
            std::string size_type = last_expr_type_;
            std::string size64 = size;
            if (size_type == "i32") {
                size64 = fresh_reg();
                emit_line("  " + size64 + " = sext i32 " + size + " to i64");
            }

            emit_line("  call void @llvm.memset.p0.i64(ptr " + dst + ", i8 " + val8 + ", i64 " +
                      size64 + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // Helper: coerce a value to ptr type for memory intrinsics.
    // RawPtr[T]/RawMutPtr[T] structs wrap an i64 addr field — extract and inttoptr.
    auto coerce_to_ptr = [&](std::string val, const std::string& val_type) -> std::string {
        if (val_type == "ptr")
            return val;
        if (val_type == "i64") {
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = inttoptr i64 " + val + " to ptr");
            return conv;
        }
        // Struct types like %struct.RawMutPtr__I64 — extract field 0 (i64 addr), then inttoptr
        if (val_type.find("%struct.") != std::string::npos ||
            val_type.find("{ i64 }") != std::string::npos) {
            std::string addr = fresh_reg();
            emit_line("  " + addr + " = extractvalue " + val_type + " " + val + ", 0");
            std::string conv = fresh_reg();
            emit_line("  " + conv + " = inttoptr i64 " + addr + " to ptr");
            return conv;
        }
        return val;
    };

    // copy_nonoverlapping[T](src: Ptr[T], dst: Ptr[T], count: I64)
    // ptr_copy[T](src: Ptr[T], dst: Ptr[T], count: I64) - alias
    // Copies count*sizeof(T) bytes from src to dst. Regions must NOT overlap.
    if (intrinsic_name == "copy_nonoverlapping" || intrinsic_name == "ptr_copy") {
        if (call.args.size() >= 3) {
            std::string src = gen_expr(*call.args[0]);
            std::string src_type = last_expr_type_;
            std::string dst = gen_expr(*call.args[1]);
            std::string dst_type = last_expr_type_;
            std::string count = gen_expr(*call.args[2]);
            std::string count_type = last_expr_type_;

            // Resolve element size from type parameter [T]
            int elem_size = 1; // Default to byte
            if (call.callee->is<parser::PathExpr>()) {
                const auto& path_expr = call.callee->as<parser::PathExpr>();
                if (path_expr.generics && !path_expr.generics->args.empty()) {
                    const auto& first_arg = path_expr.generics->args[0];
                    if (first_arg.is_type()) {
                        auto resolved =
                            resolve_parser_type_with_subs(*first_arg.as_type(), current_type_subs_);
                        std::string type_llvm = llvm_type_from_semantic(resolved);
                        if (type_llvm == "i8")
                            elem_size = 1;
                        else if (type_llvm == "i16")
                            elem_size = 2;
                        else if (type_llvm == "i32" || type_llvm == "float")
                            elem_size = 4;
                        else if (type_llvm == "i64" || type_llvm == "double" || type_llvm == "ptr")
                            elem_size = 8;
                        else if (type_llvm == "i128")
                            elem_size = 16;
                    }
                }
            }

            // Convert count to i64 if needed
            std::string count64 = count;
            if (count_type == "i32") {
                count64 = fresh_reg();
                emit_line("  " + count64 + " = sext i32 " + count + " to i64");
            }

            // Compute byte_count = count * elem_size
            std::string byte_count;
            if (elem_size == 1) {
                byte_count = count64;
            } else {
                byte_count = fresh_reg();
                emit_line("  " + byte_count + " = mul i64 " + count64 + ", " +
                          std::to_string(elem_size));
            }

            src = coerce_to_ptr(src, src_type);
            dst = coerce_to_ptr(dst, dst_type);
            emit_line("  call void @llvm.memcpy.p0.p0.i64(ptr " + dst + ", ptr " + src + ", i64 " +
                      byte_count + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // copy[T](src: Ptr[T], dst: Ptr[T], count: I64)
    // Copies count*sizeof(T) bytes from src to dst. Safe for overlapping regions.
    if (intrinsic_name == "copy") {
        if (call.args.size() >= 3) {
            std::string src = gen_expr(*call.args[0]);
            std::string src_type = last_expr_type_;
            std::string dst = gen_expr(*call.args[1]);
            std::string dst_type = last_expr_type_;
            std::string count = gen_expr(*call.args[2]);
            std::string count_type = last_expr_type_;

            // Resolve element size from type parameter [T]
            int elem_size = 1;
            if (call.callee->is<parser::PathExpr>()) {
                const auto& path_expr = call.callee->as<parser::PathExpr>();
                if (path_expr.generics && !path_expr.generics->args.empty()) {
                    const auto& first_arg = path_expr.generics->args[0];
                    if (first_arg.is_type()) {
                        auto resolved =
                            resolve_parser_type_with_subs(*first_arg.as_type(), current_type_subs_);
                        std::string type_llvm = llvm_type_from_semantic(resolved);
                        if (type_llvm == "i8")
                            elem_size = 1;
                        else if (type_llvm == "i16")
                            elem_size = 2;
                        else if (type_llvm == "i32" || type_llvm == "float")
                            elem_size = 4;
                        else if (type_llvm == "i64" || type_llvm == "double" || type_llvm == "ptr")
                            elem_size = 8;
                        else if (type_llvm == "i128")
                            elem_size = 16;
                    }
                }
            }

            // Convert count to i64 if needed
            std::string count64 = count;
            if (count_type == "i32") {
                count64 = fresh_reg();
                emit_line("  " + count64 + " = sext i32 " + count + " to i64");
            }

            // Compute byte_count = count * elem_size
            std::string byte_count;
            if (elem_size == 1) {
                byte_count = count64;
            } else {
                byte_count = fresh_reg();
                emit_line("  " + byte_count + " = mul i64 " + count64 + ", " +
                          std::to_string(elem_size));
            }

            src = coerce_to_ptr(src, src_type);
            dst = coerce_to_ptr(dst, dst_type);
            emit_line("  call void @llvm.memmove.p0.p0.i64(ptr " + dst + ", ptr " + src + ", i64 " +
                      byte_count + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // write_bytes[T](dst: Ptr[T], val: U8, count: I64)
    // Sets count*sizeof(T) bytes at dst to val.
    if (intrinsic_name == "write_bytes") {
        if (call.args.size() >= 3) {
            std::string dst = gen_expr(*call.args[0]);
            std::string dst_type = last_expr_type_;
            std::string val = gen_expr(*call.args[1]);
            std::string val_type = last_expr_type_;
            std::string count = gen_expr(*call.args[2]);
            std::string count_type = last_expr_type_;

            // Resolve element size from type parameter [T]
            int elem_size = 1;
            if (call.callee->is<parser::PathExpr>()) {
                const auto& path_expr = call.callee->as<parser::PathExpr>();
                if (path_expr.generics && !path_expr.generics->args.empty()) {
                    const auto& first_arg = path_expr.generics->args[0];
                    if (first_arg.is_type()) {
                        auto resolved =
                            resolve_parser_type_with_subs(*first_arg.as_type(), current_type_subs_);
                        std::string type_llvm = llvm_type_from_semantic(resolved);
                        if (type_llvm == "i8")
                            elem_size = 1;
                        else if (type_llvm == "i16")
                            elem_size = 2;
                        else if (type_llvm == "i32" || type_llvm == "float")
                            elem_size = 4;
                        else if (type_llvm == "i64" || type_llvm == "double" || type_llvm == "ptr")
                            elem_size = 8;
                        else if (type_llvm == "i128")
                            elem_size = 16;
                    }
                }
            }

            // Convert count to i64 if needed
            std::string count64 = count;
            if (count_type == "i32") {
                count64 = fresh_reg();
                emit_line("  " + count64 + " = sext i32 " + count + " to i64");
            }

            // Compute byte_count = count * elem_size
            std::string byte_count;
            if (elem_size == 1) {
                byte_count = count64;
            } else {
                byte_count = fresh_reg();
                emit_line("  " + byte_count + " = mul i64 " + count64 + ", " +
                          std::to_string(elem_size));
            }

            // Truncate val to i8 if needed
            std::string val8 = val;
            if (val_type != "i8") {
                val8 = fresh_reg();
                emit_line("  " + val8 + " = trunc " + val_type + " " + val + " to i8");
            }

            dst = coerce_to_ptr(dst, dst_type);
            emit_line("  call void @llvm.memset.p0.i64(ptr " + dst + ", i8 " + val8 + ", i64 " +
                      byte_count + ", i1 false)");
            last_expr_type_ = "void";
            return "0";
        }
        return "0";
    }

    // unchecked_mul/add/sub — emit raw LLVM mul/add/sub without overflow checks.
    // Critical for hot loops where the overflow branch blocks auto-vectorization.
    if (intrinsic_name == "unchecked_mul" || intrinsic_name == "unchecked_add" ||
        intrinsic_name == "unchecked_sub") {
        if (call.args.size() >= 2) {
            std::string lhs = gen_expr(*call.args[0]);
            std::string lhs_type = last_expr_type_;
            std::string rhs = gen_expr(*call.args[1]);
            std::string result = fresh_reg();
            std::string op;
            if (intrinsic_name == "unchecked_mul") op = "mul";
            else if (intrinsic_name == "unchecked_add") op = "add";
            else op = "sub";
            emit_line("  " + result + " = " + op + " " + lhs_type + " " + lhs + ", " + rhs);
            last_expr_type_ = lhs_type;
            return result;
        }
    }

    // ptr_offset[T](ptr: Ptr[T], count: I64) -> Ptr[T]
    // Also handles ptr_offset(ptr: mut ref T, count: I32) -> mut ref T for memory tests
    if (intrinsic_name == "ptr_offset") {
        if (call.args.size() >= 2) {
            std::string ptr = gen_expr(*call.args[0]);

            // Infer element type from Ptr[T] or ref T
            // Default to i8 for *Unit (void*) so offset counts bytes, not i32-sized slots
            std::string elem_type = "i8";
            types::TypePtr arg_type = infer_expr_type(*call.args[0]);
            if (arg_type) {
                auto is_unit_type = [](const types::TypePtr& t) {
                    if (t && t->is<types::PrimitiveType>()) {
                        return t->as<types::PrimitiveType>().kind == types::PrimitiveKind::Unit;
                    }
                    return false;
                };

                if (arg_type->is<types::PtrType>()) {
                    auto inner = arg_type->as<types::PtrType>().inner;
                    // For *Unit (void*), keep i8 (byte-level offset)
                    if (!is_unit_type(inner)) {
                        elem_type = llvm_type_from_semantic(inner);
                    }
                } else if (arg_type->is<types::RefType>()) {
                    auto inner = arg_type->as<types::RefType>().inner;
                    if (!is_unit_type(inner)) {
                        elem_type = llvm_type_from_semantic(inner);
                    }
                }
            }

            std::string count = gen_expr(*call.args[1]);
            std::string count_type = last_expr_type_;

            // Convert count to i64 if it's i32
            std::string count64 = count;
            if (count_type == "i32") {
                count64 = fresh_reg();
                emit_line("  " + count64 + " = sext i32 " + count + " to i64");
            }

            std::string result = fresh_reg();
            emit_line("  " + result + " = getelementptr inbounds " + elem_type + ", ptr " + ptr +
                      ", i64 " + count64);
            last_expr_type_ = "ptr";
            return result;
        }
        return "null";
    }

    // Slice, Array, Type Info, Unsafe Conversions, SIMD, and SSE2 intrinsics
    // Delegated to intrinsics_slice_simd.cpp
    if (auto result = try_gen_intrinsic_slice_simd(intrinsic_name, fn_name, call)) {
        return result;
    }

    // Delegate to extended intrinsics (compiler hints, checked/saturating arithmetic,
    // bit manipulation, math, reflection) in intrinsics_extended.cpp
    return try_gen_intrinsic_extended(intrinsic_name, call, fn_name);
}

} // namespace tml::codegen
