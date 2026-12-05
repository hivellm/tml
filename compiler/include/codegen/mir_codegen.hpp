//! # MIR-based LLVM IR Code Generator
//!
//! This module generates LLVM IR from MIR (Mid-level IR). Unlike the
//! AST-based generator, this works with SSA form which enables:
//!
//! - Easier optimization passes
//! - More precise register allocation
//! - Cleaner control flow handling
//!
//! ## MIR Advantages
//!
//! The MIR is already in SSA form with explicit phi nodes, so we can
//! generate LLVM IR more directly without tracking variable assignments.
//!
//! ## Pipeline
//!
//! ```
//! TML Source -> AST -> MIR -> LLVM IR -> Object Code
//! ```
//!
//! ## SROA (Scalar Replacement of Aggregates)
//!
//! This generator produces LLVM IR optimized for SROA, which breaks up
//! stack-allocated structs into individual registers. This is critical
//! for OOP performance - stack-promoted objects become zero-cost:
//!
//! 1. `is_stack_eligible` constructor calls use `alloca` instead of heap
//! 2. Function attributes (`nounwind`, `willreturn`) enable aggressive opts
//! 3. Proper alignment (8-byte) for SROA eligibility
//! 4. No escaping pointers from stack allocations
//!
//! After LLVM's SROA pass runs:
//! - Stack-allocated Point(x, y) becomes two registers (%x, %y)
//! - No memory operations for field access
//! - Virtual dispatch inlined where possible

#pragma once

#include "codegen/abi.hpp"
#include "codegen/cg_value.hpp"
#include "codegen/ir_emitter.hpp"
#include "common.hpp"
#include "mir/mir.hpp"

#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace tml::codegen {

/// Options for MIR-to-LLVM code generation.
struct MirCodegenOptions {
    bool emit_comments = true;           ///< Include source comments in IR.
    bool dll_export = false;             ///< Add dllexport for Windows DLLs.
    bool coverage_enabled = false;       ///< Disable inlining for coverage builds.
    bool generate_exe_main = false;      ///< Emit @main(argc,argv) C entry point
                                         ///< (renames user `main` to `tml_main`).
    bool force_internal_linkage = false; ///< Force internal linkage (suite mode).
    bool instrument_profiler = false;    ///< Emit tml_profiler_enter/exit calls (--profile).
    std::string test_entry_name;         ///< When non-empty, rename test main to this
                                         ///< (e.g. "tml_test_0") instead of @main.
    std::string target_triple = "x86_64-pc-windows-msvc"; ///< LLVM target triple.
};

/// MIR-to-LLVM IR code generator.
///
/// Translates MIR (already in SSA form) to LLVM IR text format.
/// This is an alternative to the AST-based LLVMIRGen that may produce
/// better optimized code for certain patterns.
class MirCodegen {
public:
    /// Creates a MIR code generator with the given options.
    explicit MirCodegen(MirCodegenOptions options = {});

    /// Generates LLVM IR from a MIR module.
    auto generate(const mir::Module& module) -> std::string;

    /// Generates LLVM IR for a subset of functions (CGU mode).
    /// Functions at the given indices are emitted as `define` (full body).
    /// All other functions are emitted as `declare` (external stub).
    auto generate_cgu(const mir::Module& module, const std::vector<size_t>& function_indices)
        -> std::string;

    /// RC7 workaround: replaces unresolved type variable suffixes (__T, __U, etc.)
    /// in mangled names with __I64 for layout consistency.
    static auto replace_typevar_suffixes(const std::string& name) -> std::string;

private:
    MirCodegenOptions options_;
    std::stringstream output_;
    int temp_counter_ = 0;
    IREmitter emitter_{output_, temp_counter_}; // Typed IR emission helper
    int spill_counter_ = 0;                     // Counter for struct-to-ptr spill allocas
    int bounds_check_counter_ = 0;              // Dedicated counter for bc.panic.N / bc.ok.N labels
    int loop_metadata_counter_ = 9000;          // Metadata node IDs for !llvm.loop vectorization
    std::vector<std::string> loop_metadata_;    // Deferred !N = ... metadata lines emitted at end

    // Current function context
    std::string current_func_;
    std::string current_func_ret_type_; // LLVM return type of the current function

    // NRVO (Named Return Value Optimization) tracking.
    // When a sret-returning function calls another sret-returning function and
    // returns that result directly, we can pass %sret through to the callee
    // instead of creating an intermediate alloca+load+store sequence.
    bool current_func_has_sret_ = false;          // true if current function uses sret convention
    std::string current_func_sret_param_;         // LLVM register of sret param, e.g. "%sret"
    mir::ValueId current_func_sret_param_id_ = mir::INVALID_VALUE; // value_id of sret param
    // Set of call-result ValueIds that flow directly to the sret return slot (NRVO candidates)
    std::unordered_set<mir::ValueId> nrvo_call_results_;

    // phase1k — Str accumulator pattern detection.
    //
    // For each `var s: Str = ...; s = s + expr` accumulator in a loop,
    // we emit a shadow i64 length alloca (LLVM SROA promotes it to a
    // phi node) so the inner str_append can read/write the cached
    // length from an SSA register instead of loading from the heap
    // header — the key optimization that closes the gap vs Rust's
    // `String::push_str` (which keeps len in a struct field / SSA).
    //
    // `str_accumulator_allocas_`: maps the alloca ValueId that holds
    // the Str var to the LLVM register name of its shadow i64 alloca
    // (e.g. `%str_len_shadow_42`). Populated by a pre-scan of each
    // function's MIR before emission.
    //
    // `str_accumulator_adds_`: result ValueIds of BinaryInst(Add) nodes
    // that matched the accumulator pattern. When `emit_binary_inst`
    // sees these, it emits an SSA-tracked str_append path instead of
    // the generic call.
    std::unordered_map<mir::ValueId, std::string> str_accumulator_allocas_;
    std::unordered_set<mir::ValueId> str_accumulator_adds_;
    // Per-add mapping: result value ID → alloca ID whose shadow-len
    // this add updates. Needed to find the shadow register for the
    // store on the Add's hot path.
    std::unordered_map<mir::ValueId, mir::ValueId> str_accumulator_add_to_alloca_;
    // IR snippet emitted at the start of each function's entry block —
    // declares the shadow alloca(s). Prepared by emit_function(),
    // consumed by emit_block() once per function.
    std::string str_shadow_entry_ir_;

    // Profiler entry IR snippet to inject at the start of the entry block.
    // Prepared by emit_function(), consumed (and cleared) by emit_block() on first call.
    std::string profiler_entry_ir_;

    // Coverage entry IR snippet to inject at the start of the entry block.
    // Prepared by emit_function(), consumed (and cleared) by emit_block() on first call.
    std::string coverage_entry_ir_;

    // Value ID to LLVM register mapping
    std::unordered_map<mir::ValueId, std::string> value_regs_;

    // Value ID to typed CGValue mapping — primary type/value tracking for codegen.
    // Replaces the former value_types_ and value_spill_allocas_ maps.
    std::unordered_map<mir::ValueId, CGValue> cg_values_;

    // Struct name to field types mapping (for type coercion in struct init)
    std::unordered_map<std::string, std::vector<std::string>> struct_field_types_;

    // Block index to LLVM label mapping (entry label for each MIR block)
    std::unordered_map<uint32_t, std::string> block_labels_;

    // Block index to actual exit LLVM label (updated when bounds checks split blocks)
    // Used by phi nodes to reference the correct predecessor label.
    std::unordered_map<uint32_t, std::string> block_exit_labels_;

    // Current MIR block ID being emitted (for tracking exit labels)
    uint32_t current_block_id_ = 0;

    // Fallback label for missing block targets (set to first return block)
    std::string fallback_label_;

    // Type definitions emitted (to avoid duplicates)
    std::set<std::string> emitted_types_;

    // Enum types used (collected from EnumInitInst, for imported enums)
    std::set<std::string> used_enum_types_;

    // Struct types used in StructInitInst but not defined in module.structs
    // Maps struct_name -> field types (MirTypePtr vector)
    std::unordered_map<std::string, std::vector<mir::MirTypePtr>> used_struct_types_;

    // Generic enum type definitions needed (mangled_name -> max payload size in bytes)
    // Collected from function signatures and instructions referencing generic enums
    std::unordered_map<std::string, size_t> generic_enum_defs_;

    // String constants (value -> global name)
    std::unordered_map<std::string, std::string> string_constants_;

    // ValueId -> string content (for compile-time constant string length optimization)
    std::unordered_map<mir::ValueId, std::string> value_string_contents_;

    // ValueId -> integer constant value (for zero-initialization detection)
    std::unordered_map<mir::ValueId, int64_t> value_int_constants_;

    // Coverage: mangled func name -> clean display name for coverage reporting.
    // Populated during string constant collection, consumed by emit_function().
    std::unordered_map<std::string, std::string> coverage_name_map_;

    // sret function tracking (func_name -> original return type as LLVM string)
    std::unordered_map<std::string, std::string> sret_functions_;

    // Vtable tracking for dyn dispatch
    // vtable key ("Type::Behavior") -> vtable global name ("@vtable.Type.Behavior")
    std::unordered_map<std::string, std::string> vtables_;
    // Behavior name -> ordered list of method names (for vtable slot indexing)
    std::unordered_map<std::string, std::vector<std::string>> behavior_method_order_;
    // Set of emitted vtable globals (to avoid duplicates)
    std::set<std::string> emitted_vtables_;
    // Set of emitted dyn type definitions (to avoid duplicates)
    std::set<std::string> emitted_dyn_types_;
    // ValueId -> semantic type for dyn dispatch tracking
    std::unordered_map<mir::ValueId, std::string> value_dyn_behavior_;

    // Parameter name to (value_id, type) mapping for indirect calls
    std::unordered_map<std::string, std::pair<mir::ValueId, mir::MirTypePtr>> param_info_;

    // Cached FnABI classifications keyed by mangled function name.
    // Populated at the start of generate()/generate_cgu() via compute_fn_abi().
    // Replaces the former func_param_types_ map — provides richer per-argument
    // ABI info (PassMode, llvm_type, mir_type) for call-site decisions.
    std::unordered_map<std::string, FnABI> fn_abi_cache_;

    // Generate helpers
    void emit_preamble();
    void emit_type_defs(const mir::Module& module);
    void emit_struct_def(const mir::StructDef& s);
    void emit_enum_def(const mir::EnumDef& e);
    void emit_function(const mir::Function& func);
    void emit_function_declaration(const mir::Function& func);
    void emit_main_wrapper(const mir::Module& module);
    void emit_test_entry_wrapper(const mir::Module& module);
    void emit_route_registration(const mir::Module& module);
    void emit_vtables(const mir::Module& module);
    void emit_block(const mir::BasicBlock& block);
    void emit_instruction(const mir::InstructionData& inst);
    void emit_terminator(const mir::Terminator& term);

    // Type conversion (implemented in mir/types.cpp)
    auto mir_type_to_llvm(const mir::MirTypePtr& type) -> std::string;
    auto mir_primitive_to_llvm(mir::PrimitiveType kind) -> std::string;
    auto mangle_mir_type_arg(const mir::MirTypePtr& type) -> std::string;
    void collect_enum_types_from_type(const mir::MirTypePtr& type);

    // Value lookup (implemented in mir/helpers.cpp)
    auto get_value_reg(const mir::Value& val) -> std::string;
    auto new_temp() -> std::string;

    // Binary operation helpers (implemented in mir/helpers.cpp)
    auto get_binop_name(mir::BinOp op, bool is_float, bool is_signed) -> std::string;
    auto get_cmp_predicate(mir::BinOp op, bool is_float, bool is_signed) -> std::string;

    // Atomic operation helpers (implemented in mir/helpers.cpp)
    auto atomic_ordering_to_llvm(mir::AtomicOrdering ordering) -> std::string;
    auto atomic_rmw_op_to_llvm(mir::AtomicRMWOp op) -> std::string;
    auto get_type_alignment(const mir::MirTypePtr& type) -> size_t;

    // Unit type helpers
    /// Returns true if the given MIR type is Unit (empty struct "{}").
    /// Used to emit "void" as the LLVM function return type for Unit-returning
    /// functions, since LLVM requires `ret void` (not `ret {}`).
    auto is_unit_type(const mir::MirTypePtr& type) -> bool;

    // Name helpers
    /// Quote a function name for use in LLVM IR to avoid keyword collisions.
    /// LLVM IR keywords like `double`, `float`, `void`, `call`, etc. cannot be used
    /// as bare identifiers. Quoting (e.g., `@"double"`) makes any name safe.
    /// Names starting with llvm., str_concat_opt, assert, or drop_ are internal
    /// and don't need quoting.
    auto quote_func_name(const std::string& name) -> std::string;

    // Emit helpers
    void emit(const std::string& s);
    void emitln(const std::string& s = "");

    /// Emits the module identification metadata (`!llvm.ident`, `!0`) and the range
    /// metadata `!1` that the string helpers reference. Both the whole-module and the
    /// per-CGU generators end with it, so every emitted module defines every id it uses.
    void emit_module_metadata();
    void emit_comment(const std::string& s);

    // Instruction emission helpers (implemented in mir/instructions.cpp)
    void emit_binary_inst(const mir::BinaryInst& i, const std::string& result_reg,
                          const mir::MirTypePtr& result_type, const mir::InstructionData& inst);
    void emit_unary_inst(const mir::UnaryInst& i, const std::string& result_reg);
    void emit_extract_value_inst(const mir::ExtractValueInst& i, const std::string& result_reg,
                                 const mir::InstructionData& inst);
    void emit_insert_value_inst(const mir::InsertValueInst& i, const std::string& result_reg);
    void emit_call_inst(const mir::CallInst& i, const std::string& result_reg,
                        const mir::InstructionData& inst);
    void emit_indirect_call(const mir::CallInst& i, const std::string& param_name,
                            mir::ValueId value_id, const mir::MirTypePtr& func_type,
                            const std::string& result_reg, const mir::InstructionData& inst);
    void emit_method_call_inst(const mir::MethodCallInst& i, const std::string& result_reg,
                               const mir::InstructionData& inst);
    void emit_cast_inst(const mir::CastInst& i, const std::string& result_reg,
                        const mir::InstructionData& inst);
    void emit_phi_inst(const mir::PhiInst& i, const std::string& result_reg,
                       const mir::InstructionData& inst);
    void emit_constant_inst(const mir::ConstantInst& i, const std::string& result_reg,
                            const mir::InstructionData& inst);
    void emit_struct_init_inst(const mir::StructInitInst& i, const std::string& result_reg,
                               const mir::MirTypePtr& result_type,
                               const mir::InstructionData& inst);
    void emit_tuple_init_inst(const mir::TupleInitInst& i, const std::string& result_reg);
    void emit_array_init_inst(const mir::ArrayInitInst& i, const std::string& result_reg);
    void emit_closure_init_inst(const mir::ClosureInitInst& i, const std::string& result_reg,
                                const mir::InstructionData& inst);
    void emit_make_dyn_object_inst(const mir::MakeDynObjectInst& i, const std::string& result_reg,
                                   const mir::InstructionData& inst);
    void emit_atomic_load_inst(const mir::AtomicLoadInst& i, const std::string& result_reg,
                               const mir::InstructionData& inst);
    void emit_atomic_store_inst(const mir::AtomicStoreInst& i);
    void emit_atomic_rmw_inst(const mir::AtomicRMWInst& i, const std::string& result_reg,
                              const mir::InstructionData& inst);
    void emit_atomic_cmpxchg_inst(const mir::AtomicCmpXchgInst& i, const std::string& result_reg,
                                  const mir::InstructionData& inst);

    // Call emission helpers (implemented in mir/instructions_call.cpp)
    void emit_llvm_intrinsic_call(const mir::CallInst& i, const std::string& base_name,
                                  const std::string& result_reg, const mir::InstructionData& inst);
    void emit_sret_call(const std::string& func_name, const std::string& orig_ret_type,
                        const std::vector<std::string>& processed_args,
                        const std::string& result_reg, const mir::InstructionData& inst);
    void emit_normal_call(const mir::CallInst& i, const std::string& func_name,
                          const std::vector<std::string>& processed_args,
                          const std::string& result_reg, const mir::InstructionData& inst);

    // Intrinsic emission methods (implemented in mir/instructions_call.cpp)
    // Each method corresponds to one or more IntrinsicKind values and produces
    // exactly the same LLVM IR as the original if/else chain it was extracted from.
    void emit_intrinsic_ptr_read(const mir::CallInst& i, const std::string& result_reg,
                                 const mir::InstructionData& inst);
    void emit_intrinsic_ptr_read_clone(const mir::CallInst& i, const std::string& result_reg,
                                       const mir::InstructionData& inst);
    void emit_intrinsic_ptr_write(const mir::CallInst& i);
    void emit_intrinsic_ptr_read_volatile(const mir::CallInst& i, const std::string& result_reg,
                                          const mir::InstructionData& inst);
    void emit_intrinsic_ptr_write_volatile(const mir::CallInst& i);
    void emit_intrinsic_ptr_read_unaligned(const mir::CallInst& i, const std::string& result_reg,
                                           const mir::InstructionData& inst);
    void emit_intrinsic_ptr_write_unaligned(const mir::CallInst& i);
    void emit_intrinsic_ptr_offset(const mir::CallInst& i, const std::string& result_reg,
                                   const mir::InstructionData& inst);
    void emit_intrinsic_mem_free(const mir::CallInst& i);
    void emit_intrinsic_copy_nonoverlapping(const mir::CallInst& i);
    void emit_intrinsic_memcpy(const mir::CallInst& i);
    void emit_intrinsic_memmove(const mir::CallInst& i, const std::string& base_name);
    void emit_intrinsic_memset(const mir::CallInst& i, const std::string& base_name);
    void emit_intrinsic_black_box(const mir::CallInst& i, const std::string& base_name,
                                  const std::string& result_reg, const mir::InstructionData& inst);
    void emit_intrinsic_store_byte(const mir::CallInst& i);
    void emit_intrinsic_char_to_string(const mir::CallInst& i, const std::string& result_reg,
                                       const mir::InstructionData& inst);
    void emit_intrinsic_str_to_string(const mir::CallInst& i, const std::string& result_reg,
                                      const mir::InstructionData& inst);
    void emit_intrinsic_bare_to_string(const mir::CallInst& i, const std::string& result_reg,
                                       const mir::InstructionData& inst);

    // Intrinsic helpers — shared logic extracted from pointer intrinsics
    std::string resolve_read_element_type(const mir::CallInst& i);
    std::string resolve_write_element_type(const mir::CallInst& i);
    std::string ensure_ptr_reg(const mir::Value& v, const std::string& reg,
                               const std::string& prefix);
    std::string promote_to_i64(const mir::Value& v, const std::string& reg,
                               const std::string& prefix);
};

} // namespace tml::codegen
