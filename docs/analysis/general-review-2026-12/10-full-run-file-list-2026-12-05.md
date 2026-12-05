# 10 — Full run of 2026-12-05: the files that did not pass

**Question this file answers:** which test files did not pass in the full run
of 2026-12-05, and with which signature each? It is the reference list for
[09-full-run-baseline-2026-12-05.md](09-full-run-baseline-2026-12-05.md),
which explains the run, the classes and what they mean.

**How to read it.** 374 files, each listed once. Paths are relative to the
repository root. The class is assigned from the first error the runner printed
for the file, so it names a signature and not a cause: two files of one class
can have different causes, and one cause can show up in several classes. The
run-time classes (R1 to R7) are not stable from one run to the next (file 09,
G-136). "Entry in the July list" is filled when
`scripts/known-failures.txt` has an entry with the same test name; the text is
that entry's own error class.

Generated from the run log on 2026-12-05. Do not edit by hand.

## Did not compile or link (207)

### A. width: 64-bit value where 32-bit is expected (or the reverse) (30)

| File | Detail | Entry in the July list |
|---|---|---|
| `compiler/tests/compiler/basics/let_else_diverge.test.tml` | Maybe__I64 -> Maybe__I32 |  |
| `compiler/tests/compiler/basics/let_else_nondiverg.test.tml` | Maybe__I64 -> Maybe__I32 |  |
| `compiler/tests/compiler/basics/tuple_destructure.test.tml` | { i64, i64 } -> { i32, i32 } |  |
| `compiler/tests/compiler/closures/closure_type_inference.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/lowlevel/lowlevel_func_decl.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/memory/mem.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/memory/memory.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/memory/pointers.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/misc/implicit_returns.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/modules/modules.test.tml` | i64 -> i32 |  |
| `compiler/tests/compiler/when_switch_dense.test.tml` | i64 -> i32 |  |
| `lib/core/tests/drop/complex_ownership.test.tml` | Mutex__I64 -> Mutex__I32 |  |
| `lib/core/tests/iter/iter_range.test.tml` | i64 -> i32 |  |
| `lib/core/tests/iter/iter_range_from.test.tml` | i64 -> i32 |  |
| `lib/core/tests/iter/iter_range_inclusive.test.tml` | i64 -> i32 |  |
| `lib/core/tests/iter/iter_sources.test.tml` | i64 -> i32 |  |
| `lib/core/tests/lang/array_ops.test.tml` | [3 x i64] -> [3 x i32] |  |
| `lib/core/tests/lang/lang.test.tml` | [3 x i64] -> [3 x i32] |  |
| `lib/core/tests/lang/lang_closures.test.tml` | i64 -> i32 |  |
| `lib/core/tests/ops/ops_arith_mul_div.test.tml` | i64 -> i32 |  |
| `lib/core/tests/option/option.test.tml` | Maybe__I64 -> Maybe__I32 |  |
| `lib/core/tests/option/option_methods.test.tml` | i32 -> i64 |  |
| `lib/core/tests/result/result.test.tml` | i64 -> i32 |  |
| `lib/core/tests/result/result_transform.test.tml` | i32 -> i64 |  |
| `lib/std/tests/db/db_pool.test.tml` | i64 -> i32 |  |
| `lib/std/tests/db/db_pool_advanced.test.tml` | i64 -> i32 |  |
| `lib/std/tests/thread/thread.test.tml` | i64 -> i32 |  |
| `lib/std/tests/types/maybe_combinators.test.tml` | Maybe__I64 -> Maybe__I32 |  |
| `lib/std/tests/types/outcome_combinators.test.tml` | Outcome__I64__I32 -> Outcome__I32__I32 | std/types/outcome_combinators: K001 |
| `lib/test/tests/property/property_runners.test.tml` | i64 -> i32 |  |

### B. type mismatch in the IR, not a plain width difference (35)

| File | Detail | Entry in the July list |
|---|---|---|
| `lib/core/tests/async_iter/basic.test.tml` | i32 -> PhantomData__I32 |  |
| `lib/core/tests/cache/cache.test.tml` | i64 -> ptr |  |
| `lib/core/tests/cache/cache_aligned_box.test.tml` | i32 -> ptr |  |
| `lib/core/tests/cache/cache_soavec_set.test.tml` | i32 -> ptr |  |
| `lib/core/tests/future/future_fuse.test.tml` | Maybe__I32 -> i32 |  |
| `lib/core/tests/pin/pin_extras.test.tml` | i32 -> ptr |  |
| `lib/core/tests/types/maybe_get_or_insert.test.tml` | { ptr, ptr } -> i32 |  |
| `lib/core/tests/types/types_encoding.test.tml` | [4 x i8] -> ptr |  |
| `lib/coverage/tests/ingest_lcov.test.tml` | Text -> ptr |  |
| `lib/std/tests/aio/async_file.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/cli/cli_basic.test.tml` | i32 -> ptr |  |
| `lib/std/tests/cli/cli_defaults.test.tml` | i32 -> ptr |  |
| `lib/std/tests/cli/cli_errors.test.tml` | i32 -> ptr |  |
| `lib/std/tests/cli/cli_help.test.tml` | i32 -> ptr |  |
| `lib/std/tests/cli/cli_mixed.test.tml` | i32 -> ptr |  |
| `lib/std/tests/cli/cli_positional.test.tml` | i32 -> ptr |  |
| `lib/std/tests/db/db_orm_relations_integration.test.tml` | ptr -> Relation |  |
| `lib/std/tests/db/db_orm_relations_phase4.test.tml` | ptr -> Relation |  |
| `lib/std/tests/http/response_accessors.test.tml` | i32 -> ptr |  |
| `lib/std/tests/http/response_coverage.test.tml` | i32 -> Status |  |
| `lib/std/tests/http/response_text.test.tml` | i32 -> ptr |  |
| `lib/std/tests/io/io_text_transform.test.tml` | i64 -> ptr |  |
| `lib/std/tests/promise/promise_all_settled.test.tml` | i32 -> List__PromiseState__I32 |  |
| `lib/std/tests/text/text_search_transform.test.tml` | i64 -> ptr | std/text/text_search_transform: K001 |
| `lib/std/tests/thread/spawn_blocking_basic.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_builder.test.tml` | ptr -> i32 |  |
| `lib/std/tests/thread/thread_builder_basic.test.tml` | ptr -> i32 |  |
| `lib/std/tests/thread/thread_builder_spawn_real.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_park_preunpark.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_park_unpark.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_spawn_basic.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_spawn_compute.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_spawn_compute_real.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_spawn_i64.test.tml` | i64 -> RawThread |  |
| `lib/std/tests/thread/thread_spawn_joinhandle.test.tml` | i64 -> RawThread |  |

### C. undefined function whose name ends in _I64 (argument typed I64) (4)

| File | Detail |
|---|---|
| `compiler/tests/compiler/misc/generic_class_minimal.test.tml` | @tml_s1140905609_Box__I32_new_I64 |
| `compiler/tests/compiler/misc/oop.test.tml` | @tml_s334328241_Box__I32_new_I64 |
| `compiler/tests/compiler/misc/simple_class.test.tml` | @tml_s1855710813_SimpleBox_new_I64 |
| `compiler/tests/compiler/reflect/dynamic_dispatch.test.tml` | @tml_s989672503_Calculator_new_I64 |

### D1. undefined method of the unit type (6)

| File | Detail |
|---|---|
| `lib/core/tests/fmt/fmt_unit_display_debug.test.tml` | @tml_s1317312437_Unit_debug_string |
| `lib/core/tests/fmt/fmt_unit_to_string.test.tml` | @tml_s1548766052_Unit_default |
| `lib/core/tests/fmt/fmt_unit_type.test.tml` | @tml_s356158768_Unit_debug_string |
| `lib/core/tests/option/option_unit.test.tml` | @tml_s639416979_Unit_default |
| `lib/core/tests/result/outcome_unit.test.tml` | @tml_s620828503_Unit_default |
| `lib/core/tests/tuple/unit.test.tml` | @tml_s564864067_Unit_clone |

### D2. undefined assert_* instantiation (3)

| File | Detail |
|---|---|
| `lib/test/tests/assertions/assertions.test.tml` | @assert_gt__I64 |
| `lib/test/tests/assertions/minimal_assert.test.tml` | @assert_gt__I64 |
| `lib/test/tests/coverage/coverage.test.tml` | @assert_gte__I32 |

### D3. undefined value, other (12)

| File | Detail | Entry in the July list |
|---|---|---|
| `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | @tml_N4core5Specs9duplicateE |  |
| `lib/std/tests/http/ws_upgrade_coverage.test.tml` | @tml_N3std6crypto6Digest7destroyE |  |
| `lib/std/tests/ia/autograd_backward.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/autograd_extra.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/optim_clip.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/optim_sgd.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/train_checkpoint.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/train_dataloader.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/ia/train_dataset.test.tml` | @tml_N3std2ia6tensor6Layout9duplicateE |  |
| `lib/std/tests/search/search.test.tml` | @tml_N3std6search4hnsw15TfIdfVectorizer6createE |  |
| `lib/std/tests/sync/sync_barrier.consolidated.test.tml` | @tml_N4core17IsoDualMutexInner4dropE | std/sync/sync_barrier.consolidated: K001 |
| `lib/std/tests/sync/sync_isolation.test.tml` | @tml_N4core14DualMutexInner4dropE | std/sync/sync_isolation: K001 |

### E. T051 integer literal out of range (3)

| File | Detail |
|---|---|
| `compiler/tests/compiler/i64_tostring_fast.test.tml` | Integer literal 9223372036854775808 overflows type I64 (max 9223372036854775807) |
| `compiler/tests/compiler/types/primitive_methods.test.tml` | Integer literal 9223372036854775808 overflows type I64 (max 9223372036854775807) |
| `lib/core/tests/num/traits.test.tml` | Integer literal 9223372036854775808 overflows type I64 (max 9223372036854775807) |

### F. invalid getelementptr (1)

| File |
|---|
| `lib/core/tests/arena/arena.test.tml` |

### G. object lacks its test entry (link) (1)

| File |
|---|
| `lib/core/tests/types/maybe_unzip.test.tml` |

### H. borrow checker error (8)

| File | Detail | Entry in the July list |
|---|---|---|
| `lib/core/tests/cell/lazy_cell.test.tml` | cannot borrow 'cell' as mutable because it is also borrowed as immutable |  |
| `lib/core/tests/slice/slice.test.tml` | use of moved value: 'slice' | core/slice/slice: runtime (sum!=15) |
| `lib/coverage/tests/emit_lcov.test.tml` | use of moved value: 'a' | coverage/emit_lcov: K001 |
| `lib/std/tests/http/h2_frame_decode.test.tml` | use of moved value: 'payload' | std/http/h2_frame_decode: K001 |
| `lib/std/tests/http/h2_frame_encode.test.tml` | use of moved value: 'buf' | std/http/h2_frame_encode: K001 |
| `lib/std/tests/observable/behavior_subject.test.tml` | use of moved value: 'bs' | std/observable/behavior_subject: move/borrow |
| `lib/std/tests/observable/replay_subject.test.tml` | use of moved value: 'rs' | std/observable/replay_subject: K001 |
| `lib/std/tests/observable/subject_basic.test.tml` | use of moved value: 'subj' | std/observable/subject_basic: move/borrow |

### I. unknown or undefined variable (3)

| File | Detail |
|---|---|
| `compiler/tests/thir/exhaustiveness.test.tml` | Unknown variable: x [const_gen_vals={} type_subs={}] |
| `lib/coverage/tests/filter.test.tml` | lib\coverage\tests\filter.test.tml:67:16: Undefined variable: filter. Did you mean: 'files', 'floor'? |
| `lib/coverage/tests/smoke.test.tml` | lib\coverage\tests\smoke.test.tml:48:15: Undefined variable: filter. Did you mean: 'floor'? |

### J. other compiler error K001 (5)

| File | Detail | Entry in the July list |
|---|---|---|
| `lib/std/tests/http/h2_build_response.test.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:15839:21: error: integer constant must have integer type | std/http/h2_build_response: K001 |
| `lib/std/tests/http/h2_connection_streams.test.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13662:21: error: integer constant must have integer type | std/http/h2_connection_streams: K001 |
| `lib/std/tests/http/h2_flow_control.test.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13035:21: error: integer constant must have integer type | std/http/h2_flow_control: K001 |
| `lib/std/tests/http/h2_hpack_headers.test.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:11942:21: error: integer constant must have integer type |  |
| `lib/std/tests/sync/once_lock_get_or_init.test.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5347:9: error: void type only allowed for function results | std/sync/once_lock_get_or_init: K001 |

### J. other compiler error T056 (5)

| File | Detail |
|---|---|
| `lib/core/tests/option/option_iter2.test.tml` | lib\core\tests\option\option_iter2.test.tml:8:5: [T056] Type mismatch: expected Maybe[I32], found () |
| `lib/core/tests/simd/algorithms.test.tml` | lib\core\tests\simd\algorithms.test.tml:42:5: [T056] Type mismatch: expected Array[F32, I64], found [F64; 4] |
| `lib/core/tests/types/types_advanced.test.tml` | lib\core\tests\types\types_advanced.test.tml:296:5: [T056] Type mismatch: expected Duration, found () |
| `lib/core/tests/types/unit_impls.test.tml` | lib\core\tests\types\unit_impls.test.tml:6:5: [T056] Type mismatch: expected (), found () |
| `lib/std/tests/net/socket_addr_coverage.test.tml` | lib\std\tests\net\socket_addr_coverage.test.tml:41:5: [T056] Type mismatch: expected SocketAddrV4, found () |

### J. other compiler error X002 (1)

| File | Detail |
|---|---|
| `lib/std/tests/zlib/zlib_deflate.test.tml` | [X002] Codegen timed out after 60s |

### K. compiler-tml test: its package is not in the workspace (T027) (68)

| File | Entry in the July list |
|---|---|
| `compiler-tml/tests/ast/ast_construction.test.tml` |  |
| `compiler-tml/tests/ast/ast_stmts_oop.test.tml` |  |
| `compiler-tml/tests/ast/node_roundtrip.test.tml` |  |
| `compiler-tml/tests/bootstrap/bootstrap_verify.test.tml` |  |
| `compiler-tml/tests/cli/cli_basic.test.tml` |  |
| `compiler-tml/tests/codegen/calls.test.tml` |  |
| `compiler-tml/tests/codegen/derive_extended.test.tml` |  |
| `compiler-tml/tests/codegen/drop_glue.test.tml` |  |
| `compiler-tml/tests/codegen/instructions.test.tml` |  |
| `compiler-tml/tests/codegen/ir_diff.test.tml` |  |
| `compiler-tml/tests/codegen/layout.test.tml` |  |
| `compiler-tml/tests/codegen/let_patterns.test.tml` | compiler/let_patterns: X002 |
| `compiler-tml/tests/codegen/print_format.test.tml` |  |
| `compiler-tml/tests/codegen/types.test.tml` |  |
| `compiler-tml/tests/hir/hir_types.test.tml` | compiler/hir_types: K001 |
| `compiler-tml/tests/lexer/lexer_basic.test.tml` |  |
| `compiler-tml/tests/lexer/lexer_strings.test.tml` |  |
| `compiler-tml/tests/mir/mir_optimization_passes.test.tml` |  |
| `compiler-tml/tests/mir/mir_passes.test.tml` |  |
| `compiler-tml/tests/mir/mir_types.test.tml` |  |
| `compiler-tml/tests/native/aarch64/encode_basic.test.tml` |  |
| `compiler-tml/tests/native/c_frontend.test.tml` | compiler/c_frontend: K001 |
| `compiler-tml/tests/native/c_lexer.test.tml` |  |
| `compiler-tml/tests/native/c_parser.test.tml` |  |
| `compiler-tml/tests/native/c_preproc.test.tml` |  |
| `compiler-tml/tests/native/c_preprocessor.test.tml` | compiler/c_preprocessor: K001 |
| `compiler-tml/tests/native/closure_codegen.test.tml` | other/closure_codegen: X003/X002 |
| `compiler-tml/tests/native/coff_basic.test.tml` |  |
| `compiler-tml/tests/native/debug_info.test.tml` |  |
| `compiler-tml/tests/native/e2e_native_build.test.tml` |  |
| `compiler-tml/tests/native/elf_emit.test.tml` |  |
| `compiler-tml/tests/native/elf_linker_roundtrip.test.tml` |  |
| `compiler-tml/tests/native/generic_inst.test.tml` |  |
| `compiler-tml/tests/native/incr_linker.test.tml` |  |
| `compiler-tml/tests/native/machir_basic.test.tml` |  |
| `compiler-tml/tests/native/macho_emit.test.tml` |  |
| `compiler-tml/tests/native/macho_linker_roundtrip.test.tml` |  |
| `compiler-tml/tests/native/method_dispatch.test.tml` |  |
| `compiler-tml/tests/native/name_mangle.test.tml` |  |
| `compiler-tml/tests/native/pe_linker.test.tml` |  |
| `compiler-tml/tests/native/regalloc_basic.test.tml` |  |
| `compiler-tml/tests/native/x86_encode.test.tml` |  |
| `compiler-tml/tests/native/x86_sse_peephole.test.tml` |  |
| `compiler-tml/tests/parser/parse_decl_expr_stmt_pattern.test.tml` |  |
| `compiler-tml/tests/parser/parse_named_type.test.tml` |  |
| `compiler-tml/tests/parser/parse_path_full.test.tml` |  |
| `compiler-tml/tests/parser/parse_path_only.test.tml` |  |
| `compiler-tml/tests/parser/parse_type_basic.test.tml` |  |
| `compiler-tml/tests/parser/parse_type_new_keyword.test.tml` |  |
| `compiler-tml/tests/parser/parser_basic.test.tml` |  |
| `compiler-tml/tests/parser/test_frontend_sim.test.tml` |  |
| `compiler-tml/tests/parser/test_tokenize_basic.test.tml` |  |
| `compiler-tml/tests/query/query_basic.test.tml` |  |
| `compiler-tml/tests/serial/ast_roundtrip.test.tml` |  |
| `compiler-tml/tests/serial/serial_roundtrip.test.tml` |  |
| `compiler-tml/tests/source/source_basic.test.tml` |  |
| `compiler-tml/tests/thir/thir_types.test.tml` |  |
| `compiler-tml/tests/token/token_utils.test.tml` |  |
| `compiler-tml/tests/types/behavior_dispatch.test.tml` |  |
| `compiler-tml/tests/types/builtins_imports.test.tml` | compiler/builtins_imports: X002 |
| `compiler-tml/tests/types/differential_check.test.tml` |  |
| `compiler-tml/tests/types/env_simple.test.tml` |  |
| `compiler-tml/tests/types/infer_differential.test.tml` | compiler/infer_differential: K001 |
| `compiler-tml/tests/types/module_imports.test.tml` |  |
| `compiler-tml/tests/types/type_basic.test.tml` |  |
| `compiler-tml/tests/types/unify_basic.test.tml` |  |
| `compiler-tml/tests/types/unify_minimal.test.tml` |  |
| `compiler-tml/tests/types/unify_primitives.test.tml` |  |

### L. lint fixture compiled as a test (not a .test.tml file) (2)

| File | Detail |
|---|---|
| `compiler/tests/lint/alloc_size_negative.tml` | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:406:34: error: use of undefined value '%v0' |
| `compiler/tests/lint/alloc_size_positive.tml` | Linking failed: compiled object does not define its test entry 'tml_test_9631060' (codegen entry-emission bug — this file fails to link in p |

### M. unknown method or field (6)

| File | Detail |
|---|---|
| `lib/core/tests/ptr/ptr.test.tml` | Unknown method: unwrap |
| `lib/core/tests/random/random_primitives.test.tml` | Unknown method: next_i32 |
| `lib/core/tests/simd/portable.test.tml` | lib\core\tests\simd\portable.test.tml:113:15: [T005] Unknown field: lo |
| `lib/core/tests/time/time.test.tml` | Unknown method: eq |
| `lib/std/tests/net/ip_addr_eq_direct.test.tml` | Unknown method: eq |
| `lib/std/tests/net/ip_fmt_cmp.test.tml` | Unknown method: eq |

### N. link failed (9)

| File |
|---|
| `lib/chart/tests/chart_advanced.test.tml` |
| `lib/chart/tests/chart_basic.test.tml` |
| `lib/postgresql/tests/pg_connect.test.tml` |
| `lib/postgresql/tests/pg_execute.test.tml` |
| `lib/postgresql/tests/pg_minimal_crash.test.tml` |
| `lib/postgresql/tests/pg_params.test.tml` |
| `lib/postgresql/tests/pg_query.test.tml` |
| `lib/postgresql/tests/pg_statement.test.tml` |
| `lib/postgresql/tests/pg_transaction.test.tml` |

### O. comparison between a value and the unit type (5)

| File | Detail |
|---|---|
| `lib/std/tests/net/ip_addr.test.tml` | lib\std\tests\net\ip_addr.test.tml:70:12: Binary operator 'comparison' requires matching types, found IpAddr and () |
| `lib/std/tests/net/ip_addr_remaining.test.tml` | lib\std\tests\net\ip_addr_remaining.test.tml:16:12: Binary operator 'comparison' requires matching types, found IpAddr and () |
| `lib/std/tests/net/ip_v4_traits.test.tml` | lib\std\tests\net\ip_v4_traits.test.tml:68:12: Binary operator 'comparison' requires matching types, found Ipv4Addr and () |
| `lib/std/tests/net/ip_v6_traits.test.tml` | lib\std\tests\net\ip_v6_traits.test.tml:69:12: Binary operator 'comparison' requires matching types, found Ipv6Addr and () |
| `lib/std/tests/net/net_socket.test.tml` | lib\std\tests\net\net_socket.test.tml:401:12: Binary operator 'comparison' requires matching types, found () and U16 |

## Compiled, failed at run time (167)

### R1. timeout, 10 s limit (30)

| File | Entry in the July list |
|---|---|
| `compiler/tests/compiler/basics/conditionals.test.tml` |  |
| `compiler/tests/compiler/cc_int_main.test.tml` |  |
| `compiler/tests/compiler/generics/generics.test.tml` |  |
| `compiler/tests/compiler/patterns/pattern_guards.test.tml` |  |
| `compiler/tests/compiler/types/i32_methods.test.tml` |  |
| `compiler/tests/core/concurrency.test.tml` |  |
| `lib/backtrace/tests/benchmark.test.tml` |  |
| `lib/core/tests/encoding/hex_comprehensive.test.tml` |  |
| `lib/core/tests/num/num_overflow.test.tml` |  |
| `lib/core/tests/slice/slice_binary_search.test.tml` |  |
| `lib/core/tests/types/maybe_extras.test.tml` |  |
| `lib/std/tests/collections/drop_btree_debug.test.tml` |  |
| `lib/std/tests/crypto/cipher.test.tml` |  |
| `lib/std/tests/db/db_orm_entity_phase2.test.tml` |  |
| `lib/std/tests/http/cors_coverage.test.tml` |  |
| `lib/std/tests/http/h2_frame_min.test.tml` |  |
| `lib/std/tests/http/incoming_coverage.test.tml` |  |
| `lib/std/tests/http/response_parse.test.tml` |  |
| `lib/std/tests/ia/nn_activation_extra.test.tml` |  |
| `lib/std/tests/ia/tensor_shape.test.tml` |  |
| `lib/std/tests/intern/basic.test.tml` |  |
| `lib/std/tests/json/json_from_json.test.tml` |  |
| `lib/std/tests/math/bigint.test.tml` | std/math/bigint: K001 |
| `lib/std/tests/net/dns_realworld.test.tml` |  |
| `lib/std/tests/net/net_tls.test.tml` |  |
| `lib/std/tests/observable/observable_factories.test.tml` |  |
| `lib/std/tests/protobuf/protobuf_fields.test.tml` |  |
| `lib/std/tests/uuid/uuid_convert.test.tml` |  |
| `lib/std/tests/zlib/zlib_stream_coverage.test.tml` |  |
| `lib/test/tests/mock/mock_advanced.test.tml` |  |

### R2. timeout, 100 ms per-test limit (16)

| File |
|---|
| `compiler/tests/compiler/generics/generics_struct_only.test.tml` |
| `lib/core/tests/option/option_methods_extra.test.tml` |
| `lib/core/tests/slice/slice_is_sorted.test.tml` |
| `lib/core/tests/slice/slice_rotate_copy.test.tml` |
| `lib/core/tests/slice/slice_sort.test.tml` |
| `lib/core/tests/slice/slice_sort_by.test.tml` |
| `lib/std/tests/crypto/cipher_aes.test.tml` |
| `lib/std/tests/crypto/key.test.tml` |
| `lib/std/tests/net/tls_cert_verify.test.tml` |
| `lib/std/tests/net/tls_cloudflare.test.tml` |
| `lib/std/tests/net/tls_google.test.tml` |
| `lib/std/tests/net/tls_verify.test.tml` |
| `lib/std/tests/thread/thread_local_mut.test.tml` |
| `lib/std/tests/thread/thread_park.test.tml` |
| `lib/test/tests/mock/mock_basic.test.tml` |
| `lib/test/tests/mock/mock_verify.test.tml` |

### R3. crash: heap corruption (0xC0000374) (38)

| File |
|---|
| `lib/backtrace/tests/capture.test.tml` |
| `lib/std/tests/crypto/crypto_error.test.tml` |
| `lib/std/tests/crypto/error.test.tml` |
| `lib/std/tests/db/db_ddl.test.tml` |
| `lib/std/tests/db/db_orm_lifecycle.test.tml` |
| `lib/std/tests/db/db_orm_queryset.test.tml` |
| `lib/std/tests/exception/exception.test.tml` |
| `lib/std/tests/file/pathbuf.test.tml` |
| `lib/std/tests/hash/hash.test.tml` |
| `lib/std/tests/http/chunked_coverage.test.tml` |
| `lib/std/tests/http/cors_preflight_headers.test.tml` |
| `lib/std/tests/http/http_json_response.test.tml` |
| `lib/std/tests/http/incoming_headers.test.tml` |
| `lib/std/tests/http/incoming_more.test.tml` |
| `lib/std/tests/http/incoming_parse.test.tml` |
| `lib/std/tests/http/multipart_coverage.test.tml` |
| `lib/std/tests/http/router_mixed.test.tml` |
| `lib/std/tests/http/router_params.test.tml` |
| `lib/std/tests/http/security_coverage.test.tml` |
| `lib/std/tests/http/security_headers.test.tml` |
| `lib/std/tests/http/stream_coverage.test.tml` |
| `lib/std/tests/http/ws_coverage.test.tml` |
| `lib/std/tests/io/io_json.test.tml` |
| `lib/std/tests/json/json_methods.test.tml` |
| `lib/std/tests/msgpack/float_bin_ext.test.tml` |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` |
| `lib/std/tests/protobuf/protobuf_float.test.tml` |
| `lib/std/tests/protobuf/protobuf_interop.test.tml` |
| `lib/std/tests/protobuf/protobuf_map.test.tml` |
| `lib/std/tests/protobuf/protobuf_messages.test.tml` |
| `lib/std/tests/protobuf/protobuf_packed.test.tml` |
| `lib/std/tests/protobuf/protobuf_scalars.test.tml` |
| `lib/std/tests/protobuf/protobuf_sint.test.tml` |
| `lib/std/tests/protobuf/protobuf_spec_examples.test.tml` |
| `lib/std/tests/protobuf/protobuf_well_known.test.tml` |
| `lib/std/tests/sqlite/value.test.tml` |
| `tools/ir_diff/tests/integration.test.tml` |
| `tools/ir_diff/tests/norm_minimal.test.tml` |

### R4. crash: access violation (0xC0000005) (38)

| File | Entry in the July list |
|---|---|
| `compiler/tests/core/math_utils.test.tml` |  |
| `lib/backtrace/tests/frame.test.tml` |  |
| `lib/core/tests/ops/range.test.tml` |  |
| `lib/core/tests/result/test_closures_tmp.test.tml` |  |
| `lib/core/tests/simd/i32x4_ops.test.tml` |  |
| `lib/core/tests/slice/slice_binary_search_by_key.test.tml` |  |
| `lib/core/tests/slice/slice_split_pred.test.tml` | compiler/slice_split_pred: X002 |
| `lib/core/tests/slice/slice_splitn.test.tml` |  |
| `lib/std/tests/file/dir_ops.test.tml` |  |
| `lib/std/tests/file/file_sync.test.tml` |  |
| `lib/std/tests/http/h2_connection_frames.test.tml` |  |
| `lib/std/tests/ia/nn_activation.test.tml` |  |
| `lib/std/tests/ia/nn_dropout.test.tml` |  |
| `lib/std/tests/ia/nn_embedding.test.tml` |  |
| `lib/std/tests/ia/nn_linear.test.tml` |  |
| `lib/std/tests/ia/nn_loss.test.tml` |  |
| `lib/std/tests/ia/nn_loss_extra.test.tml` |  |
| `lib/std/tests/ia/nn_norm.test.tml` |  |
| `lib/std/tests/ia/tensor_broadcast.test.tml` |  |
| `lib/std/tests/ia/tensor_compare.test.tml` |  |
| `lib/std/tests/ia/tensor_creation.test.tml` |  |
| `lib/std/tests/ia/tensor_creation_extra.test.tml` |  |
| `lib/std/tests/ia/tensor_index.test.tml` |  |
| `lib/std/tests/ia/tensor_matmul.test.tml` |  |
| `lib/std/tests/ia/tensor_ops.test.tml` |  |
| `lib/std/tests/ia/tensor_ops_extra.test.tml` |  |
| `lib/std/tests/ia/tensor_reduce.test.tml` |  |
| `lib/std/tests/ia/tensor_reduce_extra.test.tml` |  |
| `lib/std/tests/ia/tensor_reshape.test.tml` |  |
| `lib/std/tests/ia/tensor_reshape_extra.test.tml` |  |
| `lib/std/tests/json/json_advanced.test.tml` |  |
| `lib/std/tests/json/json_serialize_coverage.test.tml` |  |
| `lib/std/tests/net/tls_alpn.test.tml` |  |
| `lib/std/tests/observable/observable_basic.test.tml` |  |
| `lib/std/tests/observable/operators.test.tml` |  |
| `lib/std/tests/sync/sync_channel_try_send.test.tml` |  |
| `tools/ir_diff/tests/differ.test.tml` |  |
| `tools/ir_diff/tests/differ_minimal.test.tml` |  |

### R5. crash with invalid-free reports (4)

| File |
|---|
| `compiler/tests/cli/doc_generation.test.tml` |
| `compiler/tests/compiler/cc_with_stdio.test.tml` |
| `lib/coverage/tests/emit_json.test.tml` |
| `lib/std/tests/url/url_query.test.tml` |

### R6. crash: exit code 0xC00000FF (18)

| File |
|---|
| `lib/core/tests/option/option_zip_with2.test.tml` |
| `lib/core/tests/panic/panic_recovery.test.tml` |
| `lib/core/tests/result/outcome_transpose2.test.tml` |
| `lib/core/tests/slice/slice_partition_point.test.tml` |
| `lib/core/tests/types/maybe_replace.test.tml` |
| `lib/core/tests/types/maybe_replace_isolated.test.tml` |
| `lib/coverage/tests/ingest_legacy_json.test.tml` |
| `lib/coverage/tests/ingest_llvm_json.test.tml` |
| `lib/std/tests/db/db_query_groupby.test.tml` |
| `lib/std/tests/http/cache_control_basic.test.tml` |
| `lib/std/tests/http/cache_control_coverage.test.tml` |
| `lib/std/tests/http/cache_control_immutable.test.tml` |
| `lib/std/tests/http/h2_server_basic.test.tml` |
| `lib/std/tests/protobuf/protobuf_file_io.test.tml` |
| `lib/std/tests/protobuf/protobuf_oneof.test.tml` |
| `lib/std/tests/protobuf/protobuf_proto_parser.test.tml` |
| `tools/ir_diff/tests/normalizer.test.tml` |
| `tools/ir_diff/tests/parser.test.tml` |

### R6. crash: exit code 0xC0000409 (14)

| File |
|---|
| `lib/core/tests/iter/iter_range_sizehint.test.tml` |
| `lib/core/tests/lang/lang_advanced.test.tml` |
| `lib/core/tests/mem/mem_swap_replace2.test.tml` |
| `lib/core/tests/option/option_inspect.test.tml` |
| `lib/core/tests/option/option_ok_or_else.test.tml` |
| `lib/core/tests/option/option_zip.test.tml` |
| `lib/core/tests/ptr/ptr_ops_advanced.test.tml` |
| `lib/core/tests/ptr/ptr_ops_coverage.test.tml` |
| `lib/core/tests/reflect/reflect_field_access.test.tml` |
| `lib/core/tests/simd/avx2_gather.test.tml` |
| `lib/core/tests/slice/slice_is_sorted_by.test.tml` |
| `lib/core/tests/slice/slice_mutslice.test.tml` |
| `lib/std/tests/iter/iter.test.tml` |
| `lib/std/tests/thread/thread_local.test.tml` |

### R7. assertion failed (9)

| File | Detail |
|---|---|
| `compiler/tests/thir/closures_functions.test.tml` | assertion failed at :52: abs(5) = 5 |
| `lib/core/tests/slice/slice_binary_search_by.test.tml` | assertion failed at :20: should find 5 |
| `lib/core/tests/slice/slice_cmp.test.tml` | assertion failed at :25: should contain first element |
| `lib/core/tests/slice/slice_ops.test.tml` | assertion failed at :47: taken[0] should be 10 |
| `lib/coverage/tests/emit_cobertura.test.tml` | assertion failed at :31: filename attribute |
| `lib/coverage/tests/merge.test.tml` | assertion failed at :22: path preserved |
| `lib/std/tests/db/db_convenience.test.tml` | assertion failed at :179: correct name |
| `lib/std/tests/protobuf/protobuf_codegen.test.tml` | assertion failed at :14: should have Person struct |
| `lib/std/tests/protobuf/protobuf_defaults.test.tml` | assertion failed at :21: int32 guarded by != 0 |
