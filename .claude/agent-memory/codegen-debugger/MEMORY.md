# Codegen Debugger Memory

## Index
- [repr-enum-tag-width.md](repr-enum-tag-width.md) - phase0f L-008: made @repr(U8/U16/I64) truthful — enum discriminant tag no longer hardcoded i32. enum_tag_type_ map + enum_tag_llvm_type() helper; ~15 AST read/write sites (call_enum/core/collections stores, when/if/stmt loads, drop, 8 derives). LATENT GOTCHA: cast.cpp Strategy-3 hardcoded i32 for data-less enums (real K001 regression); data-less enums don't populate struct_fields_. Ordering special-cased→stays i32 (phase0c intact). Also @inline(never)→noinline (was inverted), @packed generics. AST path only; since 2026-12-05 files declaring/importing @packed/@repr/@flags are routed to AST in provide_codegen_unit (2026-07-27, updated 2026-12-05)
- [real-atomics-ordering-dispatch.md](real-atomics-ordering-dispatch.md) - phase0c: made std atomics real (all widths, honored Ordering via runtime switch+phi on the `{i32}` Ordering discriminant); emit_atomic_ordering_op in atomic.cpp; Bool→i8; de-FFI core Sync by intercepting atomic_*_i32 names inline. Gotchas: bare-deref receiver copies struct; spawn_fn can't capture (L-103); --no-cache to force reruns. Pre-existing: once_barrier Once-name collision (2026-07-23)
- [drop-in-place-intrinsic.md](drop-in-place-intrinsic.md) - phase0b L-022: drop_in_place made a real AST-codegen intrinsic (emit_drop_in_place_glue + analyze_drop_shape extracted from register_for_drop); wired Heap/Shared/Sync/List payload drop; removed enum Heap pre-drop double-free. KNOWN pre-existing parse_mangled_type_string arity bug leaks double-nested generic payloads (2026-07-22, FIXED)
- [test-entry-wrapper-false-pass.md](test-entry-wrapper-false-pass.md) - phase44a: panicking @test reported test_pass — entry wrapper discarded tml_run_test_with_catch result + unconditional `ret i32 0`; also SEH/longjmp fastfail, watchdog leak, invalid NDJSON (2026-07-19, FIXED)
- [borrow-maybe-ref-and-provenance-bisect.md](borrow-maybe-ref-and-provenance-bisect.md) - interior-ref borrow propagation through Maybe[ref V] when/let-else (ref_kind_in_type recursion, check_stmt didn't visit LetElseStmt at all); + source-swap provenance bisect to prove regression-vs-pre-existing without a compiler rebuild (2026-07-19)
- [bare-name-struct-layout-collision.md](bare-name-struct-layout-collision.md) - test-local struct (Row) inherits same-named LIBRARY struct's layout under shared-stdlib codegen-state restore; gen_struct_decl's "already emitted" guard + bare-name CodegenLibraryState keys. Fix = skip restoring library types shadowed by local decls + strip type-def text (2026-07-19, FIXED)
- [ptr-read-clone-needs-drop-symmetry.md](ptr-read-clone-needs-drop-symmetry.md) - shared_get_sound: ptr_read_clone POD fallback for handle-bearing aggregate + suppress_field_drops; "standalone pass" was a test-harness false-pass (identical IR both modes). Fix = gen_structural_duplicate + type_needs_drop gate + drop symmetry (2026-07-19, FIXED)
- [fastpath-eager-library-emission.md](fastpath-eager-library-emission.md) - phase43a blocker 3: library_ir_only disables lazy deferral → eager emission of ALL library bodies; K001 ptr-vs-i32 is NOT a Range width issue (2026-07-18)
- [shared-stdlib-fastpath-dedup-gap.md](shared-stdlib-fastpath-dedup-gap.md) - phase41b: CodegenLibraryState captures only generated_functions_, not generated_impl_methods_output_ → I32::duplicate redef + i64/i32 range-iter mismatch (2026-07-17)
- [borrow-move-dataflow-dormant.md](borrow-move-dataflow-dormant.md) - NLL checker move_value() is dead code; OwnershipState::Moved never set; moved_out facts uniformly false (F-015 systemic) (2026-07-16)
- [operator-overload-ast-codegen-fix.md](operator-overload-ast-codegen-fix.md) - AST codegen binary_ops.cpp had no operator overloading — struct operators treated as primitive ops (2026-04-11, FIXED)
- [private-func-module-decls-fix.md](private-func-module-decls-fix.md) - Private functions excluded from module declarations caused ref-param ABI mismatch segfault during lazy codegen (2026-04-07, FIXED)
- [tool-module-use-path-prefix-bug.md](tool-module-use-path-prefix-bug.md) - Tool module use-path prefix: absolute paths wrongly treated as relative in env_module_load_decls.cpp (2026-04-06, FIXED)
- [let-else-nullable-maybe-fix.md](let-else-nullable-maybe-fix.md) - let-else GEP on nullable Maybe[Str]: gen_let_else_stmt missing nullable ptr optimization (2026-04-04, FIXED)
- [route-thunk-abi-fix.md](route-thunk-abi-fix.md) - Route handler ABI trampoline wrappers: fn ptr call-site passes by-value, function def expects ptr (2026-04-03, FIXED)
- [deep-module-private-imports-fix.md](deep-module-private-imports-fix.md) - load_module_from_file missing private_imports loading: deep module paths (4+ segments) undeclared in IR (2026-04-03, FIXED)
- [struct-param-byptr-fix.md](struct-param-byptr-fix.md) - MIR codegen free function struct params: by-value definition vs by-pointer call site ABI mismatch (2026-04-03, FIXED)
- [closure-ref-param-inference-fix.md](closure-ref-param-inference-fix.md) - Closure ref T param inference: type checker + AST codegen + auto-deref for inferred refs (2026-04-02, FIXED)
- [nested-generic-typesubs-fix.md](nested-generic-typesubs-fix.md) - Nested generic type_subs: where-clause constraint destructuring for flatten/transpose (2026-03-30, PARTIAL — 2/5 fixed, 3 blocked by module registry gap)
- [where-clause-type-resolution.md](where-clause-type-resolution.md) - Where clause type param resolution: ClosureType handling, best-impl selection, associated type substitution (2026-03-30, FIXED)
- [listiter-case-sensitive-fix.md](listiter-case-sensitive-fix.md) - Windows NTFS case-insensitive fs::exists skipped parent module load, leaving ListIter unregistered (2026-03-30, FIXED)
- [where-clause-overwrite-fix.md](where-clause-overwrite-fix.md) - pending_generic_impls_ single-entry map overwrites where clause impls — use pending_generic_impls_all_ (2026-03-30, FIXED)
- [generic-instantiation-dispatch-fix.md](generic-instantiation-dispatch-fix.md) - Multiple generic instantiations (List[Str]+List[Violation]) stale last_semantic_type_ wrong dispatch (2026-03-25, FIXED)
- [submodule-function-mangling-fix.md](submodule-function-mangling-fix.md) - Submodule free function name mangling mismatch: call site used parent module path, definition used submodule path (2026-03-25, FIXED)
- [mcp-iostream-crash-fix.md](mcp-iostream-crash-fix.md) - MCP docs/search crash: iostream ABI incompatibility across DLL boundaries, replaced with C FILE* (2026-03-25, FIXED)
- [crossmod-behavior-impl-fix.md](crossmod-behavior-impl-fix.md) - Cross-module behavior impl has_pure_tml_functions: non-pub method visibility fix (2026-03-25, FIXED)
- [cached-library-state-issues.md](cached-library-state-issues.md) - Cached library state for test suite speedup: obj_cache hash fix, blockers for full enablement (2026-03-21, PARTIAL)
- [crossmod-struct-field-fix.md](crossmod-struct-field-fix.md) - Cross-module generic struct field access: lookup_struct re-export following + pub use (2026-03-21, FIXED)
- [pin-dispatch-future-poll-fix.md](pin-dispatch-future-poll-fix.md) - Pin[mut ref T].poll() dispatch + ref-wrapped generic inference + type checker associated type (2026-03-21, PARTIAL)
- [range-type-checker-fix.md](range-type-checker-fix.md) - check_range() returned Slice[I64] instead of Range[T], causing method return types to resolve as () (2026-03-20, FIXED)
- [generic-method-fold-fix.md](generic-method-fold-fix.md) - Iterator::fold[B] method-level generic monomorphization: 3-bug chain (2026-03-20, FIXED)
- [fnptr-literal-coercion-fix.md](fnptr-literal-coercion-fix.md) - Function pointer call integer literal i32→i64 coercion (2026-03-20, FIXED)
- [ptr-read-write-struct-fix.md](ptr-read-write-struct-fix.md) - ptr_read/ptr_write multi-field struct: 4-bug chain (type checker + HIR + MIR + codegen) (2026-03-20, FIXED)
- [struct-field-mutation-fix.md](struct-field-mutation-fix.md) - Mutable struct field assignment dead code bug in THIR MIR builder (2026-03-20, FIXED)
- [dyn-boxing-casting-fix.md](dyn-boxing-casting-fix.md) - ref dyn Behavior fat pointer type resolution: 7 bugs in type/cast/enum/store/alloca (2026-03-19, FIXED)
- [when-pattern-binding-fix.md](when-pattern-binding-fix.md) - When-pattern enum payload bindings alias payload_ptr (fixes Maybe[mut ref T] dangling pointer, 2026-03-19, FIXED)
- [nullable-maybe-double-load.md](nullable-maybe-double-load.md) - Nullable Maybe[ref T] double-load crash in method dispatch (2026-03-19, FIXED)
- [dyn-behavior-codegen-fix.md](dyn-behavior-codegen-fix.md) - Full dyn Behavior codegen: fat pointers, vtables, vtable dispatch (2026-03-19, FIXED)
- [fnptr-sret-mismatch-fix.md](fnptr-sret-mismatch-fix.md) - Fn ptr indirect calls missing sret for struct returns (2026-03-19, FIXED)
- [fn-ptr-local-var-fix.md](fn-ptr-local-var-fix.md) - Function pointer in local variable indirect call fix (2026-03-17, FIXED)
- [fn-type-mangling-fix.md](fn-type-mangling-fix.md) - parse_tokens_with_pattern greedy token fix + Fn mangling (2026-03-16, FIXED)
- [where-clause-functype-fix.md](where-clause-functype-fix.md) - match_where_pattern_call FuncType handling (2026-03-16, FIXED)
- [runtime-lib-naming-fix.md](runtime-lib-naming-fix.md) - Dual .lib/.a naming for Zig CC (2026-03-16, FIXED)
- [where-clause-type-equalities.md](where-clause-type-equalities.md) - `where I::Item = ref T` constraint resolution (2026-03-15, partial fix)
- [suite-merging-investigation.md](suite-merging-investigation.md) - %struct.This/%struct.T and toowned_assoc bugs
- [this-parameter-conventions.md](this-parameter-conventions.md) - How `this`/`self` parameter types are determined in codegen
- [builtin-enum-monomorphization.md](builtin-enum-monomorphization.md) - Maybe[T]::default() fails: built-in enums
- [array-mut-this-dispatch.md](array-mut-this-dispatch.md) - Array `mut this` method dispatch failure
- [gen-path-unsigned-flag.md](gen-path-unsigned-flag.md) - gen_path() missing last_expr_is_unsigned_ (I32::MIN sext bug)
- [compiler-test-suite-issues.md](compiler-test-suite-issues.md) - Compiler test suite collision patterns

## Recent Fixes (2026-03-20)

### Library Struct Type Declaration in MIR Codegen -- FIXED
- Bug: `%struct.Range undef` caused "invalid type for undef constant" because library structs (Range, etc.) used in StructInitInst were never declared in LLVM IR
- Root cause: `emit_type_defs()` only emitted structs from `module.structs`. Library structs (Range[T] from core/ops) are NOT in `module.structs` when compiling standalone files.
- Fix: Added `used_struct_types_` map (struct_name -> field_types) in mir_codegen.hpp. Pre-scan collects StructInit references, `emit_type_defs` emits `%struct.Name = type { ... }` for any not already in module.structs.
- Files: `compiler/include/codegen/mir_codegen.hpp` (new field), `compiler/src/codegen/mir_codegen.cpp` (pre-scan + emit in emit_type_defs, both generate() and generate_cgu())
- Note: Method dispatch on Range (e.g., `r.count()`) remains broken for standalone files because Iterator methods aren't resolved without imports. This is a separate method resolution issue.

### Function Pointer Call Integer Literal Coercion -- FIXED
- Bug: `f(42)` where `f: func(I64) -> I64` generated `call i64 %fn(i32 42)` — i32/i64 mismatch corrupted stack
- Root cause: AST codegen `call.cpp` function pointer call paths used `gen_expr` + `last_expr_type_` for arg types. Integer literals default to i32 but the declared param type is i64. No coercion was applied.
- Fix: 3 call sites in `call.cpp` now extract declared param types from FuncType/ClosureType and sext integer args when src_bits < dst_bits
- Files: `compiler/src/codegen/llvm/expr/call.cpp` (FieldExpr fat ptr ~264, IdentExpr fat ptr ~1635, IdentExpr thin ptr ~1809)
- MIR path already correct: `emit_indirect_call` uses `mir_func_type.params` for arg types, not expression-inferred types
- Note: Original repro also had `List[I64]::new()` without required `initial_capacity` arg — type checker gap (separate issue)

## Recent Fixes (2026-03-19)

### When-Pattern Enum Payload Dangling Pointer -- FIXED
- Bug: `Maybe[mut ref T]` methods (as_mut, get_mut etc.) returned ptr to local alloca → ACCESS_VIOLATION
- Root cause: `when.cpp` enum payload bindings for primitives did load+copy to local alloca. `mut ref val` returned ptr to copy, which is stack-local and freed on return.
- Fix: All 3 binding sites in when.cpp now alias payload_ptr directly (both struct AND primitive types). gen_ident loads through ptr for by-value access.
- File: `compiler/src/codegen/llvm/control/when.cpp` (lines ~759, ~844, ~948)
- Tests fixed: option_as_mut, shared_getmut, sync_getmut, array_get_mut

### Nullable Maybe[ref T] Double-Load Crash -- FIXED
- Bug: `arr.get(1).is_just()` crashed (ACCESS_VIOLATION) because codegen loaded through nullable ptr
- Root cause: `method.cpp:973-983` did `load ptr, ptr %receiver` for nullable-ptr Maybe, but receiver was already the loaded nullable ptr value. The extra load dereferenced the pointer as if it pointed to another pointer.
- Fix: Removed the extra load for `enum_type_name == "ptr"` case. The receiver from `gen_expr` is always the value, not an alloca pointer.
- Tests fixed: core/array 20/20, core/slice 21/21, core/cell 27/27, core/iter 52/52, core/types 7/7

### Nested Generic Enum Monomorphization -- FIXED
- Bug: `Poll[Outcome[I64, MyError]]` generated `%struct.Outcome__I32__I32` instead of `%struct.Outcome__I64__MyError`
- Root cause: In AST codegen `call.cpp`, when generating inner enum constructors (e.g., `Outcome::Ok(42)` inside `Poll::Ready(...)`), `expected_enum_type_` was not propagated from the outer constructor to the inner one. Unresolved generic params defaulted to I32.
- Fix: Before calling `gen_expr` for the inner arg, extract the inner type from the outer mangled name and set `expected_enum_type_`. For single-type-param enums like `Poll[T]`, parse `Poll__Outcome__I64__MyError` to extract `Outcome__I64__MyError` as the expected inner type.
- File: `compiler/src/codegen/llvm/expr/call.cpp:924` (pending_generic_enums_ path)
- Limitation: Only handles single-type-param outer enums. Multi-type-param nesting (e.g., Outcome[Maybe[I32], Str]) requires proper mangled name parsing.
- Note: Type checker changes (types_checker.cpp, expr_call.cpp) were attempted but caused regressions; reverted. The codegen-level fix is sufficient.

### Async/Await Stale Cache + MIR AwaitInst -- FIXED
- Root cause: `compiler_build_hash()` in `query_incr.cpp` used `__DATE__`/`__TIME__` which only changes when THAT file is recompiled. Incremental C++ builds don't recompile it when codegen files change.
- Fix: Changed to use binary mtime (`GetModuleHandleExA` on Windows, `/proc/self/exe` on Linux)
- Also: MIR codegen `instructions.cpp` silently ignored `AwaitInst` (no handler). Added handler that extracts Poll[T] payload field 1.
- Key insight: `tml run` uses query pipeline (MIR by default), but `tml build --emit-ir` forces AST codegen. A stale cache can make `run` fail while `build --emit-ir` works fine.
- Files: `query_incr.cpp:23`, `instructions.cpp:374`

## Recent Fixes (2026-03-16)

### Runtime Library Dual Naming -- FIXED
- `builder_helpers.cpp`: All runtime lib finders now try both `.lib` and `.a` (json, profiler, search + deps)
- `testing_compile.cpp`: Added import-scanning heuristic for test files in non-standard locations

### Where Clause FuncType Pattern Matching -- FIXED
- `call.cpp:match_where_pattern_call` lacked FuncType/ClosureType handling
- `from_fn[F,T](gen:F) where F=func()->Maybe[T]` resolved T=Unit instead of I32
- Fix: Added FuncType+ClosureType branches before NamedType check

### iter_from_fn Test -- FIXED
- Combined effect of above: `from_fn__Fn__Unit` (wrong) -> `from_fn__Fn__I32` (correct)

### Compiler Test Suite: 158/158 -- ALL PASS
- 3 zstd tests: fixed by import-scanning in testing_compile.cpp
- iter_from_fn: fixed by FuncType pattern matching

### Older Fixes (same session)
- gen_path() last_expr_is_unsigned_ bug
- 12 compiler tests missing `use test`
- `--no-suite` CLI flag

## Key Findings

### Code Generation Ordering
1. Library modules at generate.cpp:588
2. Library impls registered in `functions_` with lazy deferred bodies
3. Local structs/enums/consts at generate.cpp:738+
4. Pre-register local function signatures at generate.cpp:826-853
5. Local impl blocks at generate.cpp:855+
6. Local functions at generate.cpp:855+
7. Lazy deferred library bodies at runtime_modules.cpp:1061
8. Vtables at generate.cpp:1310+

### Active Bugs
- **future_fuse.test.tml**: Double-load on field.method() chain (GEP+load then load again)
- **array_ascii_is_ascii.test.tml**: Const-generic specialized impl (`impl[const N] Array[U8, N]`) not resolved
- **toowned_assoc.test.tml**: Local/library impl name collision for primitives
- **Built-in enum monomorphization**: Maybe[T]::default() etc.
- **Full suite crash**: Resource exhaustion running all 1477 tests concurrently

### MIR Codegen Method Call Pipeline
- THIR builder creates CallInst directly (not MethodCallInst) for NON-dyn method calls
- For dyn dispatch, THIR builder now creates MethodCallInst with is_dyn_dispatch=true
- Devirtualization pass can also convert MethodCallInst -> CallInst
- All MIR method dispatch fixes must go in `emit_call_inst` in instructions.cpp
- Default pipeline: CompilerOptions::use_thir = true → ThirMirBuilder, NOT HirMirBuilder

### Generic Inference Patterns
- FuncType vs ClosureType: closures return ClosureType, not FuncType (fixed in extract_type_params)
- where clause type equalities: `resolve_impl_where_clause` handles FuncType but `match_where_pattern_call` didn't (now fixed)
- Unit fallback at call.cpp:1958 when generic not inferred from args or where clause

### Name Mangling for Primitives
- `find_module_for_type("I32")` always returns `"core"` -> local+library impls share mangled name
- `functions_` uses flat key `"I32_to_owned"` which also collides
