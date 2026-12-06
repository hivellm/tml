# Cycle 3: batches A and B of the test gate on the repaired compiler (v0.3.96)

Council Cycle 3, request 033 of the judge, run by voice B on 2026-12-05. The two commands that
recorded the "before" side on v0.3.95 (`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md`
and `-B.md`) were run once each on the compiler that carries the enum repair of request 031,
and every file is compared with its reference outcome. Batch A is the compiler's tests, the test
library and the small folders; batch B is `lib/core/tests/`. Batches C and D (`lib/std`) are not
part of this request, and the gate stays open.

The repair is not committed: the compiler is the sources of commit `55f1bd2c` (v0.3.95) plus the
two patched files of reply 031. Scratch files named here are under `.sandbox/` (not in the
repository). Clock times are local. The request was recorded at 20:58:51 with a cap of one hour.

## 1. Result

| | Batch A | Batch B |
|---|---|---|
| Planned and observed | 350 files in 29 programs | 804 files in 75 programs |
| Passes counted by the runner: reference, repaired | 306, 306 | 757, 758 |
| Passes in the reference, does not pass here | 0 | 1 |
| Does not pass in the reference, passes here | 0 | 2 |
| Does not pass in either, another kind of failure | 3 | 3 |
| Same compile error, 11 lines further down in the generated code | 4 | 13 |
| Files with no outcome | 1 of the 9 of `test_report`, not named by the batch; the reference had 1 in the same program | 0; reference 0 |
| Wall clock: reference, repaired | 12 min 05 s, 12 min 27 s | 21 min 31 s, 21 min 28 s |
| Exit code of the runner: reference, repaired | 1, 1 | 1, 1 |
| Compiler and inputs before and after | identical (sections 2, 3) | identical |
| Programs ended by the watchdog | none | none |

- **One regression candidate.** `lib/core/tests/alloc/heap_set_fmt.test.tml` passes in the
  reference and is stopped by the 10-second limit here. The threshold fixed before the run asks
  for three more runs of its whole group, `lib/core/tests/alloc/` (45 files, two programs), in a
  separate request. Until then it is neither explained nor attributed.
- **Two files pass that did not in the reference** (`array_try_from_slice_error`,
  `ops_arith_assign`). Both passed in the two full runs of the day and were stopped by the
  10-second limit in the reference only. Not attributed to the repair.
- **Six files fail in another way** (section 5): four of them had changed their kind of failure
  before, on compilers without the repair. Two had not: `ptr_ops_advanced` and
  `reflect_field_access` crashed with the same code in three runs before the repair and are
  stopped by the 10-second limit here. Not traced.
- **The four files of item 1.8 are unchanged**: three crash and one runs into the time limit,
  each with the reference's kind of failure.
- **The 44 compile and link failures are the same files with the same class** (20 in A, 24 in B).
  In 17 of them the same message sits 11 lines further down in the generated code. The patch adds
  a line only where it keeps an old reservation (the comment "payload layout unknown"), so the
  likely reading is that the library types every test loads hold 11 variants the helper cannot
  size. That is an inference from line numbers, not a measurement (section 9).
- No program, file or identity drift: the planned programs are the observed ones, every file was
  built in the program of the reference, and compiler, patch and inputs are the same before and
  after each batch.

## 2. Identity of the compiler, before and after each batch

| | `pre-PA`, 21:01:42 | `post-PA`, 21:14:25 | `pre-PB`, 21:14:27 | `post-PB`, 21:36:10 |
|---|---|---|---|---|
| HEAD | `d6fda99e58b2` | `d6fda99e58b2` | `d6fda99e58b2` | `d6fda99e58b2` |
| Version | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` |
| Against `55f1bd2c` in `compiler`, `lib`, `tools` | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) |
| Uncommitted there | 2 files | 2 files | 2 files | 2 files |
| `tml.exe` | `59f396b9c1681dc3` | `59f396b9c1681dc3` | `59f396b9c1681dc3` | `59f396b9c1681dc3` |
| `tml_codegen_x86.dll` | `51140784905a4927` | `51140784905a4927` | `51140784905a4927` | `51140784905a4927` |
| `tml_compiler.dll` | `fa0fc7b35179be36` | `fa0fc7b35179be36` | `fa0fc7b35179be36` | `fa0fc7b35179be36` |
| `tml_mcp.dll` | `03e4a660e82a90ed` | `03e4a660e82a90ed` | `03e4a660e82a90ed` | `03e4a660e82a90ed` |
| `tml_test.dll` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` |
| `tml_tools.dll` | `3387709a4095801d` | `3387709a4095801d` | `3387709a4095801d` | `3387709a4095801d` |

All 4 records equal: yes. HEAD is `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2`. The uncommitted files are `compiler/include/codegen/llvm/llvm_ir_gen.hpp` and `compiler/src/codegen/llvm/decl/enum.cpp`: the patch of reply 031
(`VERSION` 0.3.96 is uncommitted too). Full SHA-256 values of the binaries (first 16 digits above):

- `tml.exe`: `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a`
- `tml_codegen_x86.dll`: `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1`
- `tml_compiler.dll`: `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5`
- `tml_mcp.dll`: `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16`
- `tml_test.dll`: `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce`
- `tml_tools.dll`: `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc`

The uncommitted compiler change (`git diff -- compiler`) is 16,563 bytes with SHA-256
`7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea`: the value recorded with reply
031 at 20:40, read again at 21:08 while batch A ran and at 21:37 after batch B. The compiler was
not rebuilt and no source was edited between reply 031 and the end of this request.

## 3. Inputs, commands and timing

| Batch | Files, programs | Inputs equal to the reference manifest: before, after | Start | End | Elapsed | Reference elapsed | Exit code |
|---|---|---|---|---|---|---|---|
| A, compiler tests, test library and the small folders | 350, 29 | 350 of 350, 350 of 350 | 21:01:45 | 21:14:12 | 0:12:27 | 0:12:05 | 1 (reference 1) |
| B, `lib/core` | 804, 75 | 804 of 804, 804 of 804 | 21:14:30 | 21:35:58 | 0:21:28 | 0:21:31 | 1 (reference 1) |

The exit code 1 is the runner's code when any file does not pass; the reference gave the same.
Digest of the input lines (size and SHA-256 of every file of the batch), equal to the reference
manifest before and after:

- A: `1596dfccb85985c8eb982cf1928ceaf8077be193549e608772a7e1f44dff31f2`
- B: `c553a37a844e99ea5be93389ac8ea2aee1ea8d1af9f91e257c47f564f407dbad`

| Batch | The runner's own totals, reference | The runner's own totals, repaired |
|---|---|---|
| A | Tests=350, Passed=306, Failed=31, Crashed=12, Compile errors=19, Skipped=1, Duration=724217ms | Tests=350, Passed=306, Failed=32, Crashed=11, Compile errors=19, Skipped=1, Duration=746201ms |
| B | Tests=804, Passed=757, Failed=35, Crashed=12, Compile errors=24, Duration=1290160ms | Tests=804, Passed=758, Failed=36, Crashed=10, Compile errors=24, Duration=1287158ms |

Commands: the lines of `.sandbox/gate_filters.txt` that the reference used, with only the name of
the log changed. Nothing else used the compiler while they ran:

```
build/debug/bin/tml.exe test --filter=compiler/tests/ --filter=lib/test/tests/ --filter=lib/backtrace/tests/ --filter=lib/chart/tests/ --filter=lib/coverage/tests/ --filter=lib/postgresql/tests/ --filter=tools/ir_diff/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_PA_v0.3.96.log 2>&1
build/debug/bin/tml.exe test --filter=lib/core/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_PB_v0.3.96.log 2>&1
```

| Batch | Raw log | Bytes, lines | SHA-256 | Result cache copy, SHA-256 |
|---|---|---|---|---|
| A | `.sandbox/gate_PA_v0.3.96.log` | 98729, 1156 | `fcc5303e5a554e930174d67d1787ea2b60c7f73b7a1dc70e5f9dd45e994f5bf6` | `796fe1aab03d09c9b40f91207020e2377fc73b343594d6ea0c7a9286d7c7332a` |
| B | `.sandbox/gate_PB_v0.3.96.log` | 86972, 1026 | `284dc06419b26e0fbcb0e0b20dcff2520e7039f3498c654a06b70ce884ab09b3` | `85351d86c9cd7773a066208dbeb720de7b37b660a9fc06a89b4053a27fbe4427` |

## 4. Planned against observed programs

Batch A:

```
planned programs: 29; files: 350
planned programs with a build line: 29
planned programs without a build line: []
other program names in the log: 25 ['other_benchmark', 'other_capture', 'other_chart_advanced', 'other_chart_basic', 'other_emit_cobertura', 'other_emit_html', 'other_emit_json', 'other_emit_lcov', 'other_filter', 'other_frame', 'other_ingest_lcov', 'other_ingest_legacy_json', 'other_ingest_llvm_json', 'other_merge', 'other_pg_connect', 'other_pg_dialect', 'other_pg_execute', 'other_pg_minimal_crash', 'other_pg_params', 'other_pg_query', 'other_pg_statement', 'other_pg_transaction', 'other_smoke', 'other_summary', 'other_symbol']
result cache: file count equal to the plan in 29 programs; different: []; no entry: []
failure entries: 28 files, outside the planned list: []
  other_benchmark: cache test_count 1, passed 0
  other_capture: cache test_count 1, passed 0
  other_chart_advanced: cache test_count 1, passed 0
  other_chart_basic: cache test_count 1, passed 0
  other_emit_cobertura: cache test_count 1, passed 0
  other_emit_html: cache test_count 1, passed 1
  other_emit_json: cache test_count 1, passed 0
  other_emit_lcov: cache test_count 1, passed 0
  other_filter: cache test_count 1, passed 0
  other_frame: cache test_count 1, passed 0
  other_ingest_lcov: cache test_count 1, passed 0
  other_ingest_legacy_json: cache test_count 1, passed 0
  other_ingest_llvm_json: cache test_count 1, passed 0
  other_merge: cache test_count 1, passed 0
  other_pg_connect: cache test_count 1, passed 0
  other_pg_dialect: cache test_count 1, passed 1
  other_pg_execute: cache test_count 1, passed 0
  other_pg_minimal_crash: cache test_count 1, passed 0
  other_pg_params: cache test_count 1, passed 0
  other_pg_query: cache test_count 1, passed 0
  other_pg_statement: cache test_count 1, passed 0
  other_pg_transaction: cache test_count 1, passed 0
  other_smoke: cache test_count 1, passed 0
  other_summary: cache test_count 1, passed 1
  other_symbol: cache test_count 1, passed 1
coordinator line: running (350, 29)
    reference: coordinator line: running (350, 29)
planned programs with a Building line: 29 of 29; missing: []
    reference: planned programs with a Building line: 29 of 29; missing: []
groups rebuilt file by file after a link failure: {'other_1': 25}
    reference: groups rebuilt file by file after a link failure: {'other_1': 25}
program results: OK 27, FAIL 2 (planned); one-file programs: OK 12, FAIL 13
    reference: program results: OK 27, FAIL 2 (planned); one-file programs: OK 12, FAIL 13
sum of program build times: 49.6 min
    reference: sum of program build times: 45.9 min
```

Batch B:

```
planned programs: 75; files: 804
planned programs with a build line: 75
planned programs without a build line: []
other program names in the log: 6 ['core_reflect_reflect', 'core_reflect_reflect_consolidated', 'core_reflect_reflect_field_access', 'core_reflect_reflect_struct', 'core_reflect_test_let_basic', 'core_reflect_test_patterns']
result cache: file count equal to the plan in 74 programs; different: []; no entry: ['core_reflect']
failure entries: 46 files, outside the planned list: []
  core_reflect_reflect: cache test_count 1, passed 1
  core_reflect_reflect_consolidated: cache test_count 1, passed 1
  core_reflect_reflect_field_access: cache test_count 1, passed 0
  core_reflect_reflect_struct: cache test_count 1, passed 1
  core_reflect_test_let_basic: cache test_count 1, passed 1
  core_reflect_test_patterns: cache test_count 1, passed 1
coordinator line: running (804, 75)
    reference: coordinator line: running (804, 75)
planned programs with a Building line: 75 of 75; missing: []
    reference: planned programs with a Building line: 75 of 75; missing: []
groups rebuilt file by file after a link failure: {'core_reflect': 6}
    reference: groups rebuilt file by file after a link failure: {'core_reflect': 6}
program results: OK 74, FAIL 1 (planned); one-file programs: OK 6, FAIL 0
    reference: program results: OK 74, FAIL 1 (planned); one-file programs: OK 6, FAIL 0
sum of program build times: 124.6 min
    reference: sum of program build times: 124.2 min
```

## 5. Outcome against the reference, file by file

### Batch A

| Status | Reference, v0.3.95 | Repaired, v0.3.96 |
|---|---|---|
| pass | 306 | 298 |
| compile-error | 20 | 20 |
| crash | 14 | 15 |
| timeout | 6 | 5 |
| fail | 3 | 3 |
| missing | 1 | 0 |
| unresolved | 0 | 9 |
| all files | 350 | 350 |

| Comparison, file by file | Files |
|---|---|
| same status and class | 338 |
| outcome not named by the batch on one side (a count only) | 9 |
| passes in the reference, does not pass on the repaired compiler | 0 |
| does not pass in the reference, passes on the repaired compiler | 0 |
| does not pass in either, with another status or class | 3 |
| does not pass in either, same class, another failure text | 0 |
| does not pass in either, same class and message, at another line of the generated code | 4 |
| planned program differs | 0 |
| no outcome, file named: reference, repaired | 1, 0 |

| File | Group | Program | Reference | Repaired |
|---|---|---|---|---|
| `lib/backtrace/tests/benchmark.test.tml` | backtrace/tests | other_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) |
| `lib/backtrace/tests/capture.test.tml` | backtrace/tests | other_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) |
| `lib/test/tests/mock/mock_advanced.test.tml` | test/mock | test_mock | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit |
| `lib/test/tests/report/report.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_bench.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_color.test.tml` | test/report | test_report | missing: no outcome recorded by the runner | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_format.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_ignored.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_print.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_stats.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_summary.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |
| `lib/test/tests/report/report_verbose.test.tml` | test/report | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which |

Same class and message, at another line of the generated code:

| File | Class | Message on the repaired compiler | Line moved by |
|---|---|---|---|
| `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4957:28: error: use of undefined value '@tml_N4core5Specs9duplicateE' | +11 |
| `lib/test/tests/assertions/assertions.test.tml` | compile-error: D2. undefined assert_* instantiation | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4934:17: error: use of undefined value '@assert_gt__I64' | +11 |
| `lib/test/tests/assertions/minimal_assert.test.tml` | compile-error: D2. undefined assert_* instantiation | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4934:17: error: use of undefined value '@assert_gt__I64' | +11 |
| `lib/test/tests/coverage/coverage.test.tml` | compile-error: D2. undefined assert_* instantiation | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4973:17: error: use of undefined value '@assert_gte__I32' | +11 |

| Group | Files | Not passing: reference | Not passing: repaired | Pass to not pass | Not pass to pass | Other class |
|---|---|---|---|---|---|---|
| backtrace/tests | 4 | 3 | 3 | 0 | 0 | 2 |
| chart/tests | 2 | 2 | 2 | 0 | 0 | 0 |
| compiler/cli | 2 | 1 | 1 | 0 | 0 | 0 |
| compiler/compiler | 231 | 5 | 5 | 0 | 0 | 0 |
| compiler/lint | 2 | 2 | 2 | 0 | 0 | 0 |
| compiler/runtime | 8 | 1 | 1 | 0 | 0 | 0 |
| compiler/thir | 8 | 1 | 1 | 0 | 0 | 0 |
| coverage/tests | 11 | 9 | 9 | 0 | 0 | 0 |
| postgresql/tests | 9 | 7 | 7 | 0 | 0 | 0 |
| test/assertions | 4 | 2 | 2 | 0 | 0 | 0 |
| test/coverage | 2 | 1 | 1 | 0 | 0 | 0 |
| test/mock | 3 | 3 | 3 | 0 | 0 | 1 |
| test/report | 9 | 1 | 9 | 0 | 0 | 0 |
| tools/ir_diff | 6 | 6 | 6 | 0 | 0 | 0 |

Groups not listed pass in full on both sides.

Reading of batch A:

- **No file changes between passing and not passing.** The runner's own count of passes is 306
  on both sides.
- **`test_report`, nine files, shown as "unresolved".** The runner's result cache counts 8 passes
  among the 9 files of this program and its log has no failure entry for any of them: one file
  has no outcome and the batch does not say which. The reference batch gave the same count. The
  name in the reference table (`report_color.test.tml`, finding G-198) came from a supplementary
  run of that group with a JSON report, which is not part of this request. So none of the nine is
  counted as a pass in the comparison above, and that is the whole difference between 306 and 298
  in the status table.
- **Three files fail in another way.** None of them passes on any compiler of the day, and each
  has changed its kind of failure before, on compilers without the repair:

  | File | First full run, v0.3.92 | Second full run | Reference, v0.3.95 | Repaired, v0.3.96 |
  |---|---|---|---|---|
  | `lib/backtrace/tests/benchmark.test.tml` | 10-second limit | crash 0xC0000409 | 10-second limit | heap corruption 0xC0000374 |
  | `lib/backtrace/tests/capture.test.tml` | heap corruption 0xC0000374 | 10-second limit | 10-second limit | heap corruption 0xC0000374 |
  | `lib/test/tests/mock/mock_advanced.test.tml` | 10-second limit | 10-second limit | crash 0xC0000409 | 10-second limit |

  The first column is read from the log of that run (`.sandbox/full_run_1.log`); the second from
  section 9 of reference record A, which lists `benchmark` and `mock_advanced` as changed and
  `capture` as not. So the heap corruption of `capture` and the time limit of `mock_advanced` were
  seen before the repair; for `benchmark` the heap corruption is new, and it is the report its
  neighbour gave in the morning. Not traced. Whether the larger reservations moved the symptom of
  an existing memory fault is not known: one run on each side cannot tell.
- **Four compile errors report the same message 11 lines further down.** The file, the class and
  the undefined name are the same; the line of the generated code is 11 higher in each of the
  four. The patch adds a line to the generated code only where it leaves a reservation as it was
  (the comment "payload layout unknown"), so the likely reading is that the library types these
  small tests load carry 11 such comments. That is an inference from line numbers: the gate does
  not keep the generated code, and no program was built to check it.

### Batch B

| Status | Reference, v0.3.95 | Repaired, v0.3.96 |
|---|---|---|
| pass | 757 | 758 |
| compile-error | 24 | 24 |
| crash | 16 | 13 |
| timeout | 7 | 9 |
| all files | 804 | 804 |

| Comparison, file by file | Files |
|---|---|
| same status and class | 798 |
| outcome not named by the batch on one side (a count only) | 0 |
| passes in the reference, does not pass on the repaired compiler | 1 |
| does not pass in the reference, passes on the repaired compiler | 2 |
| does not pass in either, with another status or class | 3 |
| does not pass in either, same class, another failure text | 0 |
| does not pass in either, same class and message, at another line of the generated code | 13 |
| planned program differs | 0 |
| no outcome, file named: reference, repaired | 0, 0 |

| File | Group | Program | Reference | Repaired |
|---|---|---|---|---|
| `lib/core/tests/alloc/heap_set_fmt.test.tml` | core/alloc | core_alloc_1 | pass | timeout: R1. timeout, 10 s limit |
| `lib/core/tests/array/array_try_from_slice_error.test.tml` | core/array | core_array | timeout: R1. timeout, 10 s limit | pass |
| `lib/core/tests/ops/ops_arith_assign.test.tml` | core/ops | core_ops_1 | timeout: R1. timeout, 10 s limit | pass |
| `lib/core/tests/option/option_methods_extra.test.tml` | core/option | core_option_1 | crash: R6. crash: exit code 0xC0000409 | timeout: R2. timeout, 100 ms per-test limit |
| `lib/core/tests/ptr/ptr_ops_advanced.test.tml` | core/ptr | core_ptr_2 | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit |
| `lib/core/tests/reflect/reflect_field_access.test.tml` | core/reflect | core_reflect | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit |

Same class and message, at another line of the generated code:

| File | Class | Message on the repaired compiler | Line moved by |
|---|---|---|---|
| `lib/core/tests/async_iter/basic.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4968:34: error: '%t60' defined with type 'i32' but expected '%struct.Pha | +11 |
| `lib/core/tests/cache/cache.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5592:13: error: '%t455' defined with type 'i64' but expected 'ptr' | +11 |
| `lib/core/tests/cache/cache_aligned_box.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4975:13: error: '%t47' defined with type 'i32' but expected 'ptr' | +11 |
| `lib/core/tests/cache/cache_soavec_set.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5083:13: error: '%t85' defined with type 'i32' but expected 'ptr' | +11 |
| `lib/core/tests/fmt/fmt_unit_display_debug.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4972:19: error: use of undefined value '@tml_s1317312437_Unit_debug_stri | +11 |
| `lib/core/tests/fmt/fmt_unit_to_string.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4942:17: error: use of undefined value '@tml_s1548766052_Unit_default' | +11 |
| `lib/core/tests/fmt/fmt_unit_type.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4945:18: error: use of undefined value '@tml_s356158768_Unit_debug_strin | +11 |
| `lib/core/tests/future/future_fuse.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4963:13: error: '%t14' defined with type '%struct.Maybe__I32.13964 = typ | +11 |
| `lib/core/tests/option/option_unit.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4946:17: error: use of undefined value '@tml_s639416979_Unit_default' | +11 |
| `lib/core/tests/pin/pin_extras.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5013:13: error: '%t90' defined with type 'i32' but expected 'ptr' | +11 |
| `lib/core/tests/result/outcome_unit.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4945:17: error: use of undefined value '@tml_s620828503_Unit_default' | +11 |
| `lib/core/tests/tuple/unit.test.tml` | compile-error: D1. undefined method of the unit type | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5054:18: error: use of undefined value '@tml_s564864067_Unit_clone' | +11 |
| `lib/core/tests/types/maybe_get_or_insert.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5108:40: error: '%t66' defined with type '{ ptr, ptr }' but expected 'i3 | +11 |

| Group | Files | Not passing: reference | Not passing: repaired | Pass to not pass | Not pass to pass | Other class |
|---|---|---|---|---|---|---|
| core/alloc | 45 | 0 | 1 | 1 | 0 | 0 |
| core/array | 23 | 1 | 0 | 0 | 1 | 0 |
| core/async_iter | 2 | 1 | 1 | 0 | 0 | 0 |
| core/cache | 7 | 3 | 3 | 0 | 0 | 0 |
| core/cell | 31 | 2 | 2 | 0 | 0 | 0 |
| core/fmt | 46 | 3 | 3 | 0 | 0 | 0 |
| core/future | 7 | 1 | 1 | 0 | 0 | 0 |
| core/mem | 12 | 1 | 1 | 0 | 0 | 0 |
| core/ops | 47 | 2 | 1 | 0 | 1 | 0 |
| core/option | 28 | 5 | 5 | 0 | 0 | 1 |
| core/panic | 1 | 1 | 1 | 0 | 0 | 0 |
| core/pin | 6 | 1 | 1 | 0 | 0 | 0 |
| core/ptr | 32 | 3 | 3 | 0 | 0 | 1 |
| core/random | 3 | 1 | 1 | 0 | 0 | 0 |
| core/reflect | 6 | 1 | 1 | 0 | 0 | 1 |
| core/result | 20 | 3 | 3 | 0 | 0 | 0 |
| core/simd | 27 | 4 | 4 | 0 | 0 | 0 |
| core/slice | 25 | 4 | 4 | 0 | 0 | 0 |
| core/time | 2 | 1 | 1 | 0 | 0 | 0 |
| core/tuple | 5 | 1 | 1 | 0 | 0 | 0 |
| core/types | 13 | 8 | 8 | 0 | 0 | 0 |

Groups not listed pass in full on both sides.

Reading of batch B, with the same files in the earlier runs of the day. Runs 1 and 2 are the two
full runs (`.sandbox/full_run_1.log` on v0.3.92, `.sandbox/full_run_2.log` before v0.3.94), read
from their logs; "repeat" is the second pass of six groups on v0.3.95 (request 030), which holds
`option` and none of the other five folders.

| File | Run 1 | Run 2 | Reference, v0.3.95 | Repeat, v0.3.95 | Repaired, v0.3.96 |
|---|---|---|---|---|---|
| `alloc/heap_set_fmt` | pass | pass | pass | not in it | 10-second limit |
| `array/array_try_from_slice_error` | pass | pass | 10-second limit | not in it | pass |
| `ops/ops_arith_assign` | pass | pass | 10-second limit | not in it | pass |
| `option/option_methods_extra` | 100 ms limit | 100 ms limit | crash 0xC0000409 | crash 0xC0000409 | 100 ms limit |
| `ptr/ptr_ops_advanced` | crash 0xC0000409 | crash 0xC0000409 | crash 0xC0000409 | not in it | 10-second limit |
| `reflect/reflect_field_access` | crash 0xC0000409 | crash 0xC0000409 | crash 0xC0000409 | not in it | 10-second limit |

- **One regression candidate: `lib/core/tests/alloc/heap_set_fmt.test.tml`.** It passed in the
  reference and in both full runs, and here it is stopped by the 10-second limit. Under the
  threshold fixed before the run its whole group, `lib/core/tests/alloc/` (programs
  `core_alloc_1` and `core_alloc_2`), has to be run three more times, in a separate request. Not
  explained. What is known about this kind of result: the two files in the next rows were stopped
  by the same limit in the reference after passing twice, on compilers without the repair.
- **Two files pass that did not in the reference**, both stopped by the 10-second limit there.
  Both passed in runs 1 and 2, so their one failure is the odd result, and it happened without
  the repair. Not attributed to the repair.
- **Three files fail in another way.** `option_methods_extra` has moved between the same two
  kinds before. `ptr_ops_advanced` and `reflect_field_access` are different: each crashed with
  0xC0000409 in three runs out of three before the repair and is stopped by the 10-second limit
  here. Neither passes on any compiler, so by the rule of the request they are not regressions;
  a change after three equal results is worth a look, and it is not traced.
- **Thirteen compile errors report the same message 11 lines further down**, the shift of the
  four in batch A. The other eleven compile errors of the batch have identical text. All 24 are
  the same files with the same class: the comment the patch writes breaks no build.
- **The four files of item 1.8 are unchanged**: `option_zip` crashes with 0xC0000409,
  `option_zip_with2` and `outcome_transpose2` with 0xC00000FF, and `option_inspect` is stopped by
  the 10-second limit, each as in the reference. The repair did not make any of them pass.

## 6. Every file that does not pass on either side

Every file of the two batches that is not in this table passes on both compilers.

| Batch | File | Program | Reference, v0.3.95 | Repaired, v0.3.96 | Same |
|---|---|---|---|---|---|
| A | `compiler/tests/cli/doc_generation.test.tml` | compiler_cli | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| A | `compiler/tests/compiler/basics/mut_ref_value_context.test.tml` | compiler_compiler_1 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| A | `compiler/tests/compiler/behaviors/dyn_generic_method.test.tml` | compiler_compiler_2 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| A | `compiler/tests/compiler/cc_int_main.test.tml` | compiler_compiler_3 | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| A | `compiler/tests/compiler/cc_with_stdio.test.tml` | compiler_compiler_3 | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| A | `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | compiler_compiler_4 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| A | `compiler/tests/lint/alloc_size_negative.tml` | compiler_lint | compile-error: L. lint fixture compiled as a test (not a .test.tml file) | compile-error: L. lint fixture compiled as a test (not a .test.tml file) | yes |
| A | `compiler/tests/lint/alloc_size_positive.tml` | compiler_lint | compile-error: L. lint fixture compiled as a test (not a .test.tml file) | compile-error: L. lint fixture compiled as a test (not a .test.tml file) | yes |
| A | `compiler/tests/runtime/runtime_time.test.tml` | compiler_runtime | fail: R10. exit code other than zero, no message | fail: R10. exit code other than zero, no message | yes |
| A | `compiler/tests/thir/exhaustiveness.test.tml` | compiler_thir | compile-error: I. unknown or undefined variable | compile-error: I. unknown or undefined variable | yes |
| A | `lib/backtrace/tests/benchmark.test.tml` | other_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) | **no** |
| A | `lib/backtrace/tests/capture.test.tml` | other_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) | **no** |
| A | `lib/backtrace/tests/frame.test.tml` | other_1 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| A | `lib/chart/tests/chart_advanced.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/chart/tests/chart_basic.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/coverage/tests/emit_cobertura.test.tml` | other_1 | fail: R7. assertion failed | fail: R7. assertion failed | yes |
| A | `lib/coverage/tests/emit_json.test.tml` | other_1 | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| A | `lib/coverage/tests/emit_lcov.test.tml` | other_1 | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| A | `lib/coverage/tests/filter.test.tml` | other_1 | compile-error: I. unknown or undefined variable | compile-error: I. unknown or undefined variable | yes |
| A | `lib/coverage/tests/ingest_lcov.test.tml` | other_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| A | `lib/coverage/tests/ingest_legacy_json.test.tml` | other_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| A | `lib/coverage/tests/ingest_llvm_json.test.tml` | other_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| A | `lib/coverage/tests/merge.test.tml` | other_1 | fail: R7. assertion failed | fail: R7. assertion failed | yes |
| A | `lib/coverage/tests/smoke.test.tml` | other_1 | compile-error: I. unknown or undefined variable | compile-error: I. unknown or undefined variable | yes |
| A | `lib/postgresql/tests/pg_connect.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_execute.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_minimal_crash.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_params.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_query.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_statement.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/postgresql/tests/pg_transaction.test.tml` | other_1 | compile-error: N. link failed | compile-error: N. link failed | yes |
| A | `lib/test/tests/assertions/assertions.test.tml` | test_assertions | compile-error: D2. undefined assert_* instantiation | compile-error: D2. undefined assert_* instantiation | yes |
| A | `lib/test/tests/assertions/minimal_assert.test.tml` | test_assertions | compile-error: D2. undefined assert_* instantiation | compile-error: D2. undefined assert_* instantiation | yes |
| A | `lib/test/tests/coverage/coverage.test.tml` | test_coverage | compile-error: D2. undefined assert_* instantiation | compile-error: D2. undefined assert_* instantiation | yes |
| A | `lib/test/tests/mock/mock_advanced.test.tml` | test_mock | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit | **no** |
| A | `lib/test/tests/mock/mock_basic.test.tml` | test_mock | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| A | `lib/test/tests/mock/mock_verify.test.tml` | test_mock | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| A | `lib/test/tests/report/report.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_bench.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_color.test.tml` | test_report | missing: no outcome recorded by the runner | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_format.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_ignored.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_print.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_stats.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_summary.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `lib/test/tests/report/report_verbose.test.tml` | test_report | pass | unresolved: 1 of these 9 files of the program have no outcome; the run does not say which | **no** |
| A | `tools/ir_diff/tests/differ.test.tml` | other_2 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| A | `tools/ir_diff/tests/differ_minimal.test.tml` | other_2 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| A | `tools/ir_diff/tests/integration.test.tml` | other_2 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| A | `tools/ir_diff/tests/norm_minimal.test.tml` | other_2 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| A | `tools/ir_diff/tests/normalizer.test.tml` | other_2 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| A | `tools/ir_diff/tests/parser.test.tml` | other_2 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/alloc/heap_set_fmt.test.tml` | core_alloc_1 | pass | timeout: R1. timeout, 10 s limit | **no** |
| B | `lib/core/tests/array/array_try_from_slice_error.test.tml` | core_array | timeout: R1. timeout, 10 s limit | pass | **no** |
| B | `lib/core/tests/async_iter/basic.test.tml` | core_async_iter | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/cache/cache.test.tml` | core_cache | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/cache/cache_aligned_box.test.tml` | core_cache | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/cache/cache_soavec_set.test.tml` | core_cache | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/cell/lazy_cell.test.tml` | core_cell_1 | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| B | `lib/core/tests/cell/refcell_refmut.test.tml` | core_cell_1 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| B | `lib/core/tests/fmt/fmt_unit_display_debug.test.tml` | core_fmt_2 | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/fmt/fmt_unit_to_string.test.tml` | core_fmt_2 | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/fmt/fmt_unit_type.test.tml` | core_fmt_2 | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/future/future_fuse.test.tml` | core_future | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/mem/mem_swap_replace2.test.tml` | core_mem | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| B | `lib/core/tests/ops/ops_arith_assign.test.tml` | core_ops_1 | timeout: R1. timeout, 10 s limit | pass | **no** |
| B | `lib/core/tests/ops/range.test.tml` | core_ops_2 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| B | `lib/core/tests/option/option_inspect.test.tml` | core_option_1 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| B | `lib/core/tests/option/option_methods_extra.test.tml` | core_option_1 | crash: R6. crash: exit code 0xC0000409 | timeout: R2. timeout, 100 ms per-test limit | **no** |
| B | `lib/core/tests/option/option_unit.test.tml` | core_option_1 | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/option/option_zip.test.tml` | core_option_1 | crash: R6. crash: exit code 0xC0000409 | crash: R6. crash: exit code 0xC0000409 | yes |
| B | `lib/core/tests/option/option_zip_with2.test.tml` | core_option_2 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/panic/panic_recovery.test.tml` | core_panic | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/pin/pin_extras.test.tml` | core_pin | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/ptr/ptr.test.tml` | core_ptr_1 | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| B | `lib/core/tests/ptr/ptr_ops_advanced.test.tml` | core_ptr_2 | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit | **no** |
| B | `lib/core/tests/ptr/ptr_ops_coverage.test.tml` | core_ptr_2 | crash: R6. crash: exit code 0xC0000409 | crash: R6. crash: exit code 0xC0000409 | yes |
| B | `lib/core/tests/random/random_primitives.test.tml` | core_random | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| B | `lib/core/tests/reflect/reflect_field_access.test.tml` | core_reflect | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit | **no** |
| B | `lib/core/tests/result/outcome_transpose2.test.tml` | core_result | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/result/outcome_unit.test.tml` | core_result | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/result/test_closures_tmp.test.tml` | core_result | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| B | `lib/core/tests/simd/algorithms.test.tml` | core_simd_1 | compile-error: J. other compiler error T056 | compile-error: J. other compiler error T056 | yes |
| B | `lib/core/tests/simd/avx2_gather.test.tml` | core_simd_1 | crash: R6. crash: exit code 0xC0000409 | crash: R6. crash: exit code 0xC0000409 | yes |
| B | `lib/core/tests/simd/i32x4_ops.test.tml` | core_simd_1 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| B | `lib/core/tests/simd/portable.test.tml` | core_simd_1 | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| B | `lib/core/tests/slice/slice.test.tml` | core_slice | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| B | `lib/core/tests/slice/slice_binary_search_by_key.test.tml` | core_slice | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| B | `lib/core/tests/slice/slice_split_pred.test.tml` | core_slice | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| B | `lib/core/tests/slice/slice_splitn.test.tml` | core_slice | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| B | `lib/core/tests/time/time.test.tml` | core_time | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| B | `lib/core/tests/tuple/unit.test.tml` | core_tuple | compile-error: D1. undefined method of the unit type | compile-error: D1. undefined method of the unit type | yes |
| B | `lib/core/tests/types/maybe_extras.test.tml` | core_types | crash: R6. crash: exit code 0xC0000409 | crash: R6. crash: exit code 0xC0000409 | yes |
| B | `lib/core/tests/types/maybe_get_or_insert.test.tml` | core_types | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/types/maybe_replace.test.tml` | core_types | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/types/maybe_replace_isolated.test.tml` | core_types | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| B | `lib/core/tests/types/maybe_unzip.test.tml` | core_types | compile-error: G. object lacks its test entry (link) | compile-error: G. object lacks its test entry (link) | yes |
| B | `lib/core/tests/types/types_advanced.test.tml` | core_types | compile-error: J. other compiler error T056 | compile-error: J. other compiler error T056 | yes |
| B | `lib/core/tests/types/types_encoding.test.tml` | core_types | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| B | `lib/core/tests/types/unit_impls.test.tml` | core_types | compile-error: J. other compiler error T056 | compile-error: J. other compiler error T056 | yes |

## 7. The watchdog for a test program that keeps running

Batch A: 0 checks with the log silent for five minutes or more; processes ended: 0.

Batch B: 0 checks with the log silent for five minutes or more; processes ended: 0.

## 8. Predictions against the result

Voice B's predictions are part 13 of `llm-council/bench/2026-12-05-voice-b-predictions.md`,
appended at 21:01:36 before either batch started; the file was 60,752 bytes with SHA-256
`2b47aa92dbe308f88ef92da7896c9360cb677043ce1a42385446c3225439ea8c` then and when the batches ended.

| # | Prediction | Result |
|---|---|---|
| 97 | The planned programs are the observed ones, 29 and 75, with the files of the reference | held |
| 98 | A: no file goes from passing to not passing (70%); at most 2 | held: none |
| 99 | A: 0 to 4 files go from not passing to passing, all among the run-time failures | held: none |
| 100 | A: the 20 compile and link failures are the same with the same class; the file with no outcome has none again | held: the same 20; `test_report` again has one file with no outcome, which the batch does not name |
| 101 | B: no file goes from passing to not passing (65%); at most 3 | the 65% case did not happen: one file, `heap_set_fmt`; inside the bound of 3 |
| 102 | B: 0 to 6 files go from not passing to passing | held: 2 |
| 103 | B: the 24 compile failures are the same with the same class; the comment for an unknown layout breaks no build | held |
| 104 | B: the four files of item 1.8 still do not pass (75%) | held: all four, each with the reference's kind of failure |
| 105 | No test program has to be ended by the watchdog (90%) | held |
| 106 | Elapsed: A 10 to 15 minutes, B 19 to 26 | held: 12 min 27 s and 21 min 28 s |
| 107 | Passing: A 304 to 310, B 755 to 763 | held: 306 (the runner's count) and 758 |

Not foreseen: two files that crashed with the same code in three runs before the repair are
stopped by the time limit here; and the line numbers of the compile errors give a first count of
the variants the helper could not size.

The five voices' predictions for the gate are in
`llm-council/active_judge/outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md`, tracked
by git and unmodified; they are read here, not revised.

| Voice | What it said about the gate | After batches A and B |
|---|---|---|
| A | No semantic regression in the supported groups from a reservation that only grows; read the per-file table, not the exit code | open: one candidate, not yet repeated |
| C | Passing files stay passing, enum-sensitive tests may improve, unrelated failures persist; no reproducible regression; a file that passed and now fails falsifies this | open: one such file, reproducibility not yet tested; the four files of item 1.8 did not improve |
| D | No prediction of the outcome | - |
| E | Per-file results identical to the reference, no confirmed flip from pass to fail, flips only in the favourable direction, the four crashing files of `lib/core/tests` as candidates | not identical: 3 flips, one of them unfavourable and unconfirmed; the four files did not flip |
| F | Regressions, if any, concentrate in enum-heavy cases; no broad regression | no broad regression; the one candidate is in `alloc`, and whether it is enum-heavy was not examined |

## 9. Deviations and what this run does not show

Deviations from the request and from the reference:

1. **Launcher.** The reference batches were started by `.sandbox/gate_run_batch.sh`, which names
   its files by the batch letter only. To leave every reference artifact untouched the repaired
   batches were started by a second script, `.sandbox/gate_repaired.sh`, which takes the same
   command line from `.sandbox/gate_filters.txt` and writes under the keys `PA` and `PB` with the
   tag `v0.3.96`. The command lines differ from the reference in the name of the log only.
2. **Bound.** Each batch ran under `timeout`: A with 1,200 s and B with 1,860 s, chosen so that the
   two fit in the one-hour cap of the request. The reference ran A without a bound and B under
   2,773 s. No bound was reached: both commands ended by themselves.
3. **Watchdog.** A second process ran beside each batch, with the rule the judge fixed in request
   033 (section 7). The reference had none. It only reads the age of the log and the process list
   unless the log is silent for five minutes.
4. **Prediction time.** Part 13 of the predictions file was appended at 21:01:36, after the request
   was recorded (20:58:51) and before the first batch started (21:01:45). Its size and SHA-256 at
   that moment are in `.sandbox/gate_PAB_pred_hash.txt`.

5. **Reading of `test_report`.** The reference names its file with no outcome from a supplementary
   run of that group; this request covers the two batches only, so the repaired side has the count
   and no name (section 5, batch A).
6. **Earlier runs used as context.** The tables of section 5 quote the two full runs of the day and
   the second pass of six groups. They ran on other compilers or under another load and are no
   "before" for this comparison; they only show which files had changed their result already.

Not shown by this run:

- Batches C and D (`lib/std`, 882 files) were not run on the repaired compiler. They hold the
  program that kept running in the reference (finding G-200) and the groups with heap corruption.
- No group was run again. The request fixes that a file passing in the reference and not passing
  here needs three more runs of its whole group, in a separate bounded request.
- The 69 files of `compiler-tml/tests/` are in no batch, on either compiler: that tree is frozen.
  Nothing here is a claim about the full suite.
- The gate does not keep the generated code of the test programs, so it does not say how many
  enums of the libraries now reserve more bytes, nor which variants the helper could not size
  (those keep the old reservation and carry a comment in the generated code). The 11-line shift
  of 17 compile errors suggests 11 such comments in the library types that every test loads; no
  program was built to read them. If one of those variants has two or more fields, its
  reservation can still be too small, and extending the helper would change the compiler and
  void batches A and B. Reading the comments in the generated code of one small test settles it
  in a few minutes and is proposed before batches C and D.
- The regression tests of the task are not in the tree yet, and item 1.8 (the six groups and the
  four files, compared with the earlier passes) is not done by this run alone.

## 10. Artifacts

Under `.sandbox/`, per batch `X` in `A`, `B`: the raw log `gate_PX_v0.3.96.log`; the times, exit
code and command `gate_PX_times.txt`; the copy of the runner's result cache
`gate_PX_v0.3.96_tests_cache.json`; the outcome of every file `gate_PX_v0.3.96_outcomes.tsv` and
its comparison with the reference `gate_PX_v0.3.96_against_ref.tsv`; the input checks
`gate_PX_inputs_before.txt` and `_after.txt`; the watchdog report `gate_PX_watchdog.txt`; the
identity records `pre-PX` and `post-PX` in `gate_identity.log`. The reference side:
`gate_X_v0.3.95_outcomes.tsv`, `gate_X_v0.3.95.log`, `gate_manifest_v0.3.95.tsv`. Tools:
`gate_repaired.sh` (runner), `gate_watchdog.py`, `gate_repaired_inputs.py`, `gate_outcomes.py`,
`gate_membership_check.py`, `gate_repaired_compare.py`, `gate_repaired_record.py` (this record).
