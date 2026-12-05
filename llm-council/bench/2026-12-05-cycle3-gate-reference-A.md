# Cycle 3: reference run of the test gate before the repair, part A (v0.3.95)

Council Cycle 3, request 026 of the judge, run by voice B on 2026-12-05. The first of
four runs that record, file by file, what the test suite does on the compiler as it is
committed, before the enum repair is built. It measures no benefit of the repair: it is
the "before" side that the same command will be compared with afterwards. The tests of
the frozen self-hosted compiler (`compiler-tml/tests/`, 69 files) are left out by the
judge's order: what is covered is the suite minus those tests, never the full suite.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are
local.

## 1. Result

| | |
|---|---|
| Planned | 350 files in 29 programs |
| Pass | 306 |
| Do not pass | 43: 20 do not compile or link, 14 crash, 6 time out, 3 fail |
| No outcome recorded by the runner | 1 |
| Wall clock | 12 min 5 s (17:57:05 to 18:09:10) |
| Exit code of the runner | 1 |
| Compiler before and after | identical (section 2) |

- The log names the 29 planned programs and 25 more, each the one-file program of a file
  of `other_1`, which does not link as one program.
- The runner's own totals agree with the counts made here from its log: 350 tests, 306
  passed, 31 failed and 12 crashed (43), and 1 that it calls skipped.
- "Skipped" is not a test left out on purpose. The runner computes it as the files that
  are neither passed, failed, crashed nor timed out. The file is
  `lib/test/tests/report/report_color.test.tml`; its name comes from a supplementary run
  (section 5.3).
- Against the second full run of the same day, which is not a matched comparison, 344 of
  the 350 files have the same status. Six passed there and do not pass here; none goes
  the other way (section 9).
- The three other parts (B, C and D), the repeat of the six groups named by the task and
  the four files run on their own have not been run.

## 2. Identity of the compiler and of the inputs

Recorded four times with `.sandbox/gate_identity.sh`, at 17:53:18 (before the lists),
17:56:55 (before the run), 18:09:14 (after the run) and 18:11:47 (after the
supplementary run). The four records are identical.

- Commit `9f5b4a465faaa2eb04b850c674a7f2758fa15b77` on `fix/review-2026-12-followups`:
  three commits after `55f1bd2c` (v0.3.95), which touch only `.rulebook/` and
  `llm-council/`.
- `git diff --stat 55f1bd2c -- compiler lib tools`: empty. `git status --short --
  compiler lib tools`: empty. Sources and tests under those trees are those of
  `55f1bd2c`, with nothing uncommitted and nothing untracked.
- `build/debug/bin/tml.exe --version`: `tml 0.3.95 (modular)`.
- No `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at any of
  the four moments.

| Binary | SHA-256 |
|---|---|
| `build/debug/bin/tml.exe` | `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3` |
| `plugins/tml_compiler.dll` | `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b` |
| `plugins/tml_codegen_x86.dll` | `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6` |
| `plugins/tml_mcp.dll` | `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb` |
| `plugins/tml_test.dll` | `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b` |
| `plugins/tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

These are the hashes of the two probe baselines of this cycle
(`2026-12-05-cycle3-baseline.md`, `2026-12-05-cycle3-added-baseline.md`).

The inputs. A script that repeats the runner's discovery rule finds 2105 test files.
Every one is tracked by git and none differs from commit `55f1bd2c`, so that commit is
the manifest. A per-file list with SHA-256 is kept as
`.sandbox/gate_manifest_v0.3.95.tsv` (part, program, group, bytes, hash, path). One
digest per part, the SHA-256 of its lines `hash<TAB>path` in path order:

| Part | Digest of the inputs |
|---|---|
| A | `1596dfccb85985c8eb982cf1928ceaf8077be193549e608772a7e1f44dff31f2` |
| B | `c553a37a844e99ea5be93389ac8ea2aee1ea8d1af9f91e257c47f564f407dbad` |
| C | `1536cb1d4b7bf62c320b63127d7dcd47444a2fb78b523f12690599d4a91c5a94` |
| D | `56ae4dc642b4f73f8119b3d90a2caf6a041c4bacb549a5cf4650c6c208cca146` |

## 3. The four parts and their reconciliation

The runner puts a test file in the group named by the folder after `tests`, sorts the
files of a group by path and cuts them into programs of 25. A filtered run filters the
file list first and groups afterwards, so a run that selects whole groups builds the
programs an unfiltered run builds (file 14 of the review, G-197).

| Part | Filters | Files | Groups | Programs | Programs with the members of an unfiltered run |
|---|---|---|---|---|---|
| A: compiler, test library, side packages | 7 | 350 | 19 | 29 | 27 |
| B: `core` | 1 | 804 | 60 | 75 | 75 |
| C: `std`, `aio` to `http` | 17 | 397 | 17 | 28 | 28 |
| D: `std`, `ia` to `zlib` | 36 | 485 | 36 | 44 | 44 |
| The four together | 61 | 2036 | 132 | 176 | 174 |
| Left out: `compiler-tml/` | | 69 | part of `other` | 3 when listed alone | |
| Unfiltered | none | 2105 | 132 | 179 | |

Checked by `.sandbox/gate_partition.py`:

- No file is in two parts. No file under `compiler-tml/` is matched by a filter of any
  part. No other file is outside the four parts. The union of the four parts is the list
  of 2036 files. No program name is used by two parts.
- All 69 files left out are under `compiler-tml/tests/`.
- The runner itself was asked for the programs of each selection with
  `tml test <filters> --list-suites --no-color`, which prints the planned programs and
  runs nothing (0.4 s each): unfiltered, A, B, C, D and `--filter=compiler-tml/`. Names
  and file counts equal the script's in all six: 179 programs and 2105 files, 29 and 350,
  75 and 804, 28 and 397, 44 and 485, 3 and 69. Listings:
  `.sandbox/gate_suites_{full,A,B,C,D,frozen}.txt`.
- What leaving the frozen files out changes. The group `other` is 101 files in 5 programs
  in an unfiltered run. Here it is 32 files in 2 programs: `other_1` with 25 files and
  `other_2` with 7. Their members are not those of any program of an unfiltered run.
  Every other program has the members it has in an unfiltered run.

The filters, for reuse (also in `.sandbox/gate_filters.txt`, as full command lines):

- A: `compiler/tests/`, `lib/test/tests/`, `lib/backtrace/tests/`, `lib/chart/tests/`,
  `lib/coverage/tests/`, `lib/postgresql/tests/`, `tools/ir_diff/tests/`.
- B: `lib/core/tests/`.
- C: `lib/std/tests/<module>/` for `aio`, `cli`, `collections`, `console`, `crypto`,
  `datetime`, `db`, `debug`, `di`, `env`, `events`, `exception`, `ffi`, `file`, `glob`,
  `hash`, `http`.
- D: `lib/std/tests/<module>/` for `ia`, `inspector`, `intern`, `io`, `iter`, `json`,
  `log`, `lowlevel`, `math`, `mime`, `msgpack`, `net`, `object`, `observable`, `os`,
  `pipe`, `profiler`, `promise`, `protobuf`, `random`, `regex`, `runtime`, `search`,
  `semver`, `signal`, `sqlite`, `stream`, `subprocess`, `sync`, `text`, `thread`, `time`,
  `types`, `url`, `uuid`, `zlib`.

Each command is `build/debug/bin/tml.exe test`, one `--filter=<text>` per filter, then
`--no-cache --no-fail-fast --no-color > .sandbox/gate_<part>_v0.3.95.log 2>&1`.

## 4. Command and timing of part A

```
build/debug/bin/tml.exe test --filter=compiler/tests/ --filter=lib/test/tests/ --filter=lib/backtrace/tests/ --filter=lib/chart/tests/ --filter=lib/coverage/tests/ --filter=lib/postgresql/tests/ --filter=tools/ir_diff/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_A_v0.3.95.log 2>&1
```

- Started 17:57:05, ended 18:09:10: 12 min 5 s. The runner reports 724,217 ms. Exit
  code 1.
- Log: 1154 lines, SHA-256
  `23bf2584148f9a7145a1ff3d7040620b98b9955b483008265a8885da18eb1693`.
- The log's first line is `Running 350 tests in 29 suites`. The library state was
  captured once, in 48.4 s. The build times of the programs add up to 45.9 minutes.
- The runner's result cache was copied right after the run:
  `.sandbox/gate_A_v0.3.95_tests_cache.json`, SHA-256
  `3518cfdfb468d80e7fb047a2828ef685d269b01dd65fcded3273cca17c22196c`.

## 5. Outcome

### 5.1 How a status is derived

The runner prints no line for a file that passes. Its log has a build line per program,
a failure entry per file that does not pass, and totals. `.sandbox/gate_outcomes.py`
gives every planned file one status:

- `compile-error`: a failure entry from the compile or link step.
- `crash`, `timeout`, `fail`: a failure entry from the run.
- `pass`: the file's program has an `OK` build line, the log has no failure entry for
  the file, and the number of such files in the program equals the number the runner's
  result cache gives as passed for that program.
- `missing`: a planned file that is none of these.

Totals of the runner against the counts made here: tests 350 and 350; passed 306 and
306; failed 31 plus crashed 12 against 43 that do not pass; skipped 1 against 1 with no
outcome. Per program, 53 units compared (28 programs and the 25 one-file programs): the
counts are equal in 52, and `test_report` is the one that differs (section 5.3).

### 5.2 By group

| Group | Files | Pass | Compile error | Crash | Timeout | Fail | No outcome |
|---|---|---|---|---|---|---|---|
| `compiler/borrow` | 12 | 12 | | | | | |
| `compiler/cli` | 2 | 1 | | 1 | | | |
| `compiler/compiler` | 231 | 226 | 1 | 2 | 2 | | |
| `compiler/core` | 8 | 8 | | | | | |
| `compiler/determinism` | 9 | 9 | | | | | |
| `compiler/lint` | 2 | 0 | 2 | | | | |
| `compiler/preprocessor` | 7 | 7 | | | | | |
| `compiler/regression` | 1 | 1 | | | | | |
| `compiler/runtime` | 8 | 7 | | | | 1 | |
| `compiler/thir` | 8 | 7 | 1 | | | | |
| `other` | 32 | 5 | 13 | 10 | 2 | 2 | |
| `test/assertions` | 4 | 2 | 2 | | | | |
| `test/bench` | 2 | 2 | | | | | |
| `test/coverage` | 2 | 1 | 1 | | | | |
| `test/e2e` | 5 | 5 | | | | | |
| `test/mock` | 3 | 0 | | 1 | 2 | | |
| `test/property` | 3 | 3 | | | | | |
| `test/report` | 9 | 8 | | | | | 1 |
| `test/runner` | 2 | 2 | | | | | |
| Total | 350 | 306 | 20 | 14 | 6 | 3 | 1 |

### 5.3 The file with no outcome

The runner's summary line `Skipped: 1` is computed as tests minus passed, failed, crashed
and timed out (`compiler/src/testing/testing_reporter.cpp:136-140`): a file for which no
outcome was recorded. The batch log does not name it. The result cache locates it: the
program `test_report` has 9 files and 8 passed, 0 failed, and the log has no failure
entry for any of the nine.

To name the file, that group alone was run once more with a JSON report. This is a
supplementary run, outside the locked command, and no part of the reference outcome:

```
build/debug/bin/tml.exe test --filter=lib/test/tests/report/ --no-cache --no-fail-fast --no-color --log=.sandbox/gate_diag_report.jsonl --output=json:.sandbox/gate_diag_report.json > .sandbox/gate_diag_report.log 2>&1
```

18:11:06 to 18:11:32. Same program, same nine files: `Passed: 8`, `Skipped: 1`. The
report lists `report_color` with `"passed": false, "exit_code": 0` and the other eight
with `"passed": true`. So `lib/test/tests/report/report_color.test.tml` has no outcome:
by name in the supplementary run, by count in the batch. The second full run printed
`Skipped: 1` as well. Why the runner records nothing for this file is not traced.

## 6. Programs

One row per planned program. "Build" is the runner's own line for the program. A group
that does not link is built again one file per program; its row then says so.

| Program | Files | Build | Seconds | Pass | Do not pass | No outcome |
|---|---|---|---|---|---|---|
| `compiler_borrow` | 12 | OK | 74 | 12 | 0 | 0 |
| `compiler_cli` | 2 | OK | 10 | 1 | 1 | 0 |
| `compiler_compiler_1` | 25 | OK | 159 | 24 | 1 | 0 |
| `compiler_compiler_10` | 6 | OK | 49 | 6 | 0 | 0 |
| `compiler_compiler_2` | 25 | OK | 176 | 24 | 1 | 0 |
| `compiler_compiler_3` | 25 | OK | 200 | 23 | 2 | 0 |
| `compiler_compiler_4` | 25 | OK | 155 | 24 | 1 | 0 |
| `compiler_compiler_5` | 25 | OK | 160 | 25 | 0 | 0 |
| `compiler_compiler_6` | 25 | OK | 169 | 25 | 0 | 0 |
| `compiler_compiler_7` | 25 | OK | 173 | 25 | 0 | 0 |
| `compiler_compiler_8` | 25 | OK | 214 | 25 | 0 | 0 |
| `compiler_compiler_9` | 25 | OK | 199 | 25 | 0 | 0 |
| `compiler_core` | 8 | OK | 58 | 8 | 0 | 0 |
| `compiler_determinism` | 9 | OK | 95 | 9 | 0 | 0 |
| `compiler_lint` | 2 | FAIL |  | 0 | 2 | 0 |
| `compiler_preprocessor` | 7 | OK | 58 | 7 | 0 | 0 |
| `compiler_regression` | 1 | OK | 16 | 1 | 0 | 0 |
| `compiler_runtime` | 8 | OK | 88 | 7 | 1 | 0 |
| `compiler_thir` | 8 | OK | 71 | 7 | 1 | 0 |
| `other_1` | 25 | FAIL, then one file per program |  | 4 | 21 | 0 |
| `other_2` | 7 | OK | 153 | 1 | 6 | 0 |
| `test_assertions` | 4 | OK | 35 | 2 | 2 | 0 |
| `test_bench` | 2 | OK | 17 | 2 | 0 | 0 |
| `test_coverage` | 2 | OK | 18 | 1 | 1 | 0 |
| `test_e2e` | 5 | OK | 65 | 5 | 0 | 0 |
| `test_mock` | 3 | OK | 26 | 0 | 3 | 0 |
| `test_property` | 3 | OK | 26 | 3 | 0 | 0 |
| `test_report` | 9 | OK | 68 | 8 | 0 | 1 |
| `test_runner` | 2 | OK | 17 | 2 | 0 | 0 |

## 7. Files that do not pass or have no outcome

43 files that do not pass and 1 with no outcome, of 350. "Unit" is the program the file
was built in. "Class" is the label given by the scratch triage tool. The signature is
the first line of the runner's failure entry, with addresses and clock times removed.

| File | Unit | Status | Class | Exit | Signature |
|---|---|---|---|---|---|
| `compiler/tests/cli/doc_generation.test.tml` | `compiler_cli` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `compiler/tests/compiler/basics/mut_ref_value_context.test.tml` | `compiler_compiler_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `compiler/tests/compiler/behaviors/dyn_generic_method.test.tml` | `compiler_compiler_2` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `compiler/tests/compiler/cc_int_main.test.tml` | `compiler_compiler_3` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `compiler/tests/compiler/cc_with_stdio.test.tml` | `compiler_compiler_3` | crash | R5. crash with invalid-free reports | -1073741569 | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | `compiler_compiler_4` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4946:28: error: use of undefined value '@tml_N4core5 |
| `compiler/tests/lint/alloc_size_negative.tml` | `compiler_lint` | compile-error | L. lint fixture compiled as a test (not a .test.tml file) |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:406:34: error: use of undefined value '%v0' |
| `compiler/tests/lint/alloc_size_positive.tml` | `compiler_lint` | compile-error | L. lint fixture compiled as a test (not a .test.tml file) |  | Linking failed: compiled object does not define its test entry 'tml_test_9631060' (codegen entry-emission bug — this fil |
| `compiler/tests/runtime/runtime_time.test.tml` | `compiler_runtime` | fail | R10. exit code other than zero, no message | 1 | non-zero exit |
| `compiler/tests/thir/exhaustiveness.test.tml` | `compiler_thir` | compile-error | I. unknown or undefined variable |  | Unknown variable: x [const_gen_vals={} type_subs={}] |
| `lib/backtrace/tests/benchmark.test.tml` | `other_benchmark` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/backtrace/tests/capture.test.tml` | `other_capture` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/backtrace/tests/frame.test.tml` | `other_frame` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/chart/tests/chart_advanced.test.tml` | `other_chart_advanced` | compile-error | N. link failed |  |  |
| `lib/chart/tests/chart_basic.test.tml` | `other_chart_basic` | compile-error | N. link failed |  |  |
| `lib/coverage/tests/emit_cobertura.test.tml` | `other_emit_cobertura` | fail | R7. assertion failed | -1 | assertion failed at :31: filename attribute |
| `lib/coverage/tests/emit_json.test.tml` | `other_emit_json` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/coverage/tests/emit_lcov.test.tml` | `other_emit_lcov` | compile-error | H. borrow checker error |  | use of moved value: 'a' |
| `lib/coverage/tests/filter.test.tml` | `other_filter` | compile-error | I. unknown or undefined variable |  | lib\coverage\tests\filter.test.tml:67:16: Undefined variable: filter. Did you mean: 'files', 'floor'? |
| `lib/coverage/tests/ingest_lcov.test.tml` | `other_ingest_lcov` | compile-error | B. type mismatch in the IR, not a plain width difference |  | Text -> ptr |
| `lib/coverage/tests/ingest_legacy_json.test.tml` | `other_ingest_legacy_json` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/coverage/tests/ingest_llvm_json.test.tml` | `other_ingest_llvm_json` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/coverage/tests/merge.test.tml` | `other_merge` | fail | R7. assertion failed | -1 | assertion failed at :22: path preserved |
| `lib/coverage/tests/smoke.test.tml` | `other_smoke` | compile-error | I. unknown or undefined variable |  | lib\coverage\tests\smoke.test.tml:48:15: Undefined variable: filter. Did you mean: 'floor'? |
| `lib/postgresql/tests/pg_connect.test.tml` | `other_pg_connect` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_execute.test.tml` | `other_pg_execute` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_minimal_crash.test.tml` | `other_pg_minimal_crash` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_params.test.tml` | `other_pg_params` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_query.test.tml` | `other_pg_query` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_statement.test.tml` | `other_pg_statement` | compile-error | N. link failed |  |  |
| `lib/postgresql/tests/pg_transaction.test.tml` | `other_pg_transaction` | compile-error | N. link failed |  |  |
| `lib/test/tests/assertions/assertions.test.tml` | `test_assertions` | compile-error | D2. undefined assert_* instantiation |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4923:17: error: use of undefined value '@assert_gt__ |
| `lib/test/tests/assertions/minimal_assert.test.tml` | `test_assertions` | compile-error | D2. undefined assert_* instantiation |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4923:17: error: use of undefined value '@assert_gt__ |
| `lib/test/tests/coverage/coverage.test.tml` | `test_coverage` | compile-error | D2. undefined assert_* instantiation |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4962:17: error: use of undefined value '@assert_gte_ |
| `lib/test/tests/mock/mock_advanced.test.tml` | `test_mock` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/test/tests/mock/mock_basic.test.tml` | `test_mock` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/test/tests/mock/mock_verify.test.tml` | `test_mock` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/test/tests/report/report_color.test.tml` | `test_report` | missing | no outcome recorded by the runner |  |  |
| `tools/ir_diff/tests/differ.test.tml` | `other_2` | crash | R4. crash: access violation (0xC0000005) |  | [X003] CRASH: |
| `tools/ir_diff/tests/differ_minimal.test.tml` | `other_2` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `tools/ir_diff/tests/integration.test.tml` | `other_2` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `tools/ir_diff/tests/norm_minimal.test.tml` | `other_2` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `tools/ir_diff/tests/normalizer.test.tml` | `other_2` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `tools/ir_diff/tests/parser.test.tml` | `other_2` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |

## 8. Members of every program

Every planned file, by program and folder. A name is written without its `.test.tml`
ending; a file with another ending is written in full. A file not listed in the section
before this one passed.

- `compiler_borrow` (12):
  - `compiler/tests/borrow/`: closure_capture, explicit_lifetime, generic_bounds, interior_mut, lifetime_bounds, lifetime_elision, lifetime_mismatch, partial_move, reborrow, two_phase, two_phase_index, two_phase_method
- `compiler_cli` (2):
  - `compiler/tests/cli/`: doc_generation, test_out_dir_fixture.tml
- `compiler_compiler_1` (25):
  - `compiler/tests/compiler/`: base_as_local_name
  - `compiler/tests/compiler/basics/`: basics, cipher_from_name, conditionals, control_flow, control_flow_comprehensive, expressions, features, for_in_range, foreach, function_calls, functions, generic_inference, if_let_basic, let_else_basic, let_else_diverge, let_else_nondiverg, let_else_simple, let_tuple_destruct, logical_ops, loops, mut_ref_value_context, nested_const, operators, recursion
- `compiler_compiler_10` (6):
  - `compiler/tests/compiler/types/`: strings_comprehensive
  - `compiler/tests/compiler/`: when_block_body, when_switch_dense, zstd_dict_train_debug, zstd_link_test, zstd_train_isolate
- `compiler_compiler_2` (25):
  - `compiler/tests/compiler/basics/`: ref_buffer_method, ref_method_call, simplified_cipher, string_when_pattern, string_when_simple, tuple_destructure, type_inference, variables, while_loops
  - `compiler/tests/compiler/behaviors/`: assoc_type_comprehensive, assoc_type_imported, assoc_type_lookup, behavior_alias, default_impls, default_method_dispatch, dyn_advanced, dyn_array, dyn_associated, dyn_basic, dyn_generic, dyn_generic_method, dyn_inheritance, dyn_return, impl_behavior_return, impl_behavior_return_full
- `compiler_compiler_3` (25):
  - `compiler/tests/compiler/behaviors/`: operator_overload, toowned_assoc
  - `compiler/tests/compiler/`: bool_i32_comparison, bool_short_circuit, cc_int_main, cc_with_stdio, enum_pattern_bind_multiple_fields
  - `compiler/tests/compiler/closures/`: closure_basic, closure_capture_fat_ptr, closure_fn_traits, closure_fold, closure_hof, closure_type_inference, closures
  - `compiler/tests/compiler/contracts/`: pre_condition
  - `compiler/tests/compiler/directives/`: auto, inline, packed, repr, repr_wide
  - `compiler/tests/compiler/enums/`: enums_comprehensive, generic_enum_debug, generic_enum_methods, maybe_outcome_tostring
  - `compiler/tests/compiler/error_handling/`: throw
- `compiler_compiler_4` (25):
  - `compiler/tests/compiler/error_handling/`: try_operator, try_operator_error
  - `compiler/tests/compiler/`: for_in_f64_accumulator, forin_assume_opt, get_deep_clone, hashmap_get_maybe, heap_ctype_return_repro, heap_decl_var_repro, i64_tostring_fast, if_expr_f64_branches, insertvalue_struct, int_literal_inference, large_enum_by_value_duplicate, list_buffer_debug
  - `compiler/tests/compiler/generics/`: const_generics, gats, generics, generics_comprehensive, generics_struct_only, parameterized_bounds
  - `compiler/tests/compiler/iter/`: forin_list_pointer_stepping
  - `compiler/tests/compiler/iterators/`: iter_assoc_type, iter_basic, iter_from_fn, iter_higher_order
- `compiler_compiler_5` (25):
  - `compiler/tests/compiler/`: list_inline, list_str_push_k001, match_keyword_diagnostic, maybe_f64_parse
  - `compiler/tests/compiler/lowlevel/`: lowlevel_func_decl, lowlevel_func_extern
  - `compiler/tests/compiler/memory/`: cell, drop, mem, memory, memory_comprehensive, pointers, ptr
  - `compiler/tests/compiler/misc/`: arena_minimal, assertions_demo, associated_type_defaults, async_await, bounds_check_elim, cfg_minimal, cfg_phi_edge_cases, cfg_phi_standalone, comprehensive_assertions, coverage, doc_comments_lexer, doc_comments_parser
- `compiler_compiler_6` (25):
  - `compiler/tests/compiler/misc/`: field_iteration, generic_class_minimal, implicit_returns, iter_adapters, late_init, loop_var, maybe_inference, nested_while_o3, oop, phi_loop_regression, simple_class, skip_adapter, stats_test, sync, test_arr100, test_arr_loop2, test_loop_arr, time, time_comprehensive, type_id_intrinsic, union_basic, union_func, volatile
  - `compiler/tests/compiler/modules/`: const_import, modules
- `compiler_compiler_7` (25):
  - `compiler/tests/compiler/modules/`: pub_crate_visibility, pub_use_reexport, submodules_basic, submodules_nested
  - `compiler/tests/compiler/`: nested_constructor_push, nrvo_sret, partial_move_drop, partial_move_simple
  - `compiler/tests/compiler/patterns/`: array_pattern, pattern_guards, patterns, range_pattern, tuple_pattern, when_block_body
  - `compiler/tests/compiler/reflect/`: class_reflection, derive_reflect, dynamic_dispatch, field_count, field_metadata, field_name, impl_reflection, interface_reflection, reflect_manual, type_info, type_name
- `compiler_compiler_8` (25):
  - `compiler/tests/compiler/reflect/`: variant_count
  - `compiler/tests/compiler/regression/`: c2_enum_as_i64, class_member_args_param_width, closure_param_narrow_receiver, closure_result_maybe_map, closure_result_maybe_map_or, closure_result_outcome_map_or, closure_result_outcome_unwrap_or_else, closure_typed_param_width, closure_untyped_param_literal_width, generic_call_literal_from_nested_param, generic_class_ctor_expected_args, library_bare_name_other_module, library_when_payload_compact_enum, literal_context_assignment, literal_context_ternary_branches, maybe_and_then_bare_nothing, maybe_iter_real_iterator, outcome_unit_ok_combinators, ptr_offset_count_width, w3_bidirectional_inference, when_arm_guard_ast_path
  - `compiler/tests/compiler/`: release_mode_basic, return_struct_literal, select_if_else
- `compiler_compiler_9` (25):
  - `compiler/tests/compiler/`: str_concat_reuse, str_methods_ast, tcp_minimal
  - `compiler/tests/compiler/structs/`: bool_struct_fields, chained_ref_access, default_field_values, derive_on_generic_warn, destructuring_let, nested_field_mutation, struct_pattern, struct_update, structs_comprehensive
  - `compiler/tests/compiler/types/`: core_num_import, floats, i32_methods, i8_i16_negation, i8_i16_no_suffix, i8_methods, i8_negative, negative_literals, nested_string_return, never_coercion, null_literal, number_suffixes, primitive_methods
- `compiler_core` (8):
  - `compiler/tests/core/`: arithmetic, atomic, builtins, concurrency, dyn, fixed_array, math_utils, structs
- `compiler_determinism` (9):
  - `compiler/tests/determinism/`: churn_uzdb_shape, f002_hashmap, f002_list, f013_refcount_cycles, f016_arc_makemut, f016_list_iter, f016_retain, f022_destroy_releases, partial_move_enum
- `compiler_lint` (2):
  - `compiler/tests/lint/`: alloc_size_negative.tml, alloc_size_positive.tml
- `compiler_preprocessor` (7):
  - `compiler/tests/preprocessor/`: preproc_define, preproc_defined, preproc_elif, preproc_ifdef, preproc_logical, preproc_nested, preproc_platform
- `compiler_regression` (1):
  - `compiler/tests/regression/`: behavior_fqn_collision
- `compiler_runtime` (8):
  - `compiler/tests/runtime/`: char, enums, enums_comparison, io, memory, option_result, runtime_time, strings
- `compiler_thir` (8):
  - `compiler/tests/thir/`: casts_and_behaviors, closures_functions, control_flow, exhaustiveness, method_resolution, numeric_coercions, pattern_matching, structs_enums
- `other_1` (25):
  - `lib/backtrace/tests/`: benchmark, capture, frame, symbol
  - `lib/chart/tests/`: chart_advanced, chart_basic
  - `lib/coverage/tests/`: emit_cobertura, emit_html, emit_json, emit_lcov, filter, ingest_lcov, ingest_legacy_json, ingest_llvm_json, merge, smoke, summary
  - `lib/postgresql/tests/`: pg_connect, pg_dialect, pg_execute, pg_minimal_crash, pg_params, pg_query, pg_statement, pg_transaction
- `other_2` (7):
  - `lib/postgresql/tests/`: pg_types
  - `tools/ir_diff/tests/`: differ, differ_minimal, integration, norm_minimal, normalizer, parser
- `test_assertions` (4):
  - `lib/test/tests/assertions/`: assertions, assertions_coverage, assertions_gt_gte, minimal_assert
- `test_bench` (2):
  - `lib/test/tests/bench/`: bench, bench_funcs
- `test_coverage` (2):
  - `lib/test/tests/coverage/`: coverage, coverage_assertions
- `test_e2e` (5):
  - `lib/test/tests/e2e/`: e2e_client_opts, e2e_result, e2e_server_coverage, e2e_tcp_echo, e2e_udp_echo
- `test_mock` (3):
  - `lib/test/tests/mock/`: mock_advanced, mock_basic, mock_verify
- `test_property` (3):
  - `lib/test/tests/property/`: property_advanced, property_basic, property_runners
- `test_report` (9):
  - `lib/test/tests/report/`: report, report_bench, report_color, report_format, report_ignored, report_print, report_stats, report_summary, report_verbose
- `test_runner` (2):
  - `lib/test/tests/runner/`: runner, runner_functions

## 9. Against the second full run (not a matched comparison)

The second full run of the same day (`.sandbox/full_run_2.log`, 12:55 to 14:13, 2105
files in one run) was made on a working tree before v0.3.94 was committed. It differs
from this run in the compiler sources (the commits of 15:41 and 16:13 came after it), in
the programs of the group `other`, and in what else was being compiled and run at the
same time. It says where to look. It is not a "before" for anything.

Of the 350 files, 37 did not pass there. 344 have the same status in both runs.

Passed there, do not pass here (6):

| File | Now |
|---|---|
| `compiler/tests/compiler/basics/mut_ref_value_context.test.tml` | timeout, 10 s limit |
| `compiler/tests/compiler/behaviors/dyn_generic_method.test.tml` | timeout, 10 s limit |
| `compiler/tests/runtime/runtime_time.test.tml` | exit code 1, no message |
| `lib/test/tests/assertions/assertions.test.tml` | does not compile: `@assert_gt__I64` undefined in the generated code |
| `lib/test/tests/assertions/minimal_assert.test.tml` | does not compile: `@assert_gt__I64` undefined |
| `lib/test/tests/coverage/coverage.test.tml` | does not compile: `@assert_gte__I32` undefined |

Did not pass there, pass here: none.

Do not pass in both, with another status (3): `lib/backtrace/tests/benchmark.test.tml`
(crash 0xC0000409 then, timeout now), `lib/test/tests/mock/mock_advanced.test.tml`
(timeout then, crash 0xC0000409 now), `tools/ir_diff/tests/differ.test.tml` (timeout
then, access violation now).

The three files of the test library that no longer compile sit in programs with the same
members as in the second full run (`test_assertions`, `test_coverage`). The cause is not
traced. Two explanations are open and neither is tested: a change committed after 12:55,
or the order-dependent choice among same-named library functions of file 13, G-179. Both
matter for the gate: the second one means a file can change status with any change of
the compiler, the repair included.

## 10. Predictions against the result

Voice B's predictions for this run are part 8 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`, written at 17:57, before the run
started at 17:57:05.

| Prediction | Outcome |
|---|---|
| 39. The log names the 29 programs and no other, except one-file programs of a group that does not link (95%) | held |
| 40. `other_1` does not link and its 25 files are built one by one (85%) | held |
| 41. Between 32 and 42 files do not pass (80%) | wrong: 43, and one more with no outcome |
| 42. At least 340 files keep the status of the second full run (80%) | held: 344 |
| 43. The four compile failures of the `compiler` folders stay (85%); the three crashes with invalid-free reports stay (75%) | held, both |
| 44. The three files of `lib/test/tests/mock/` do not pass (80%) | held |
| 45. No file that passed in the second full run fails to compile here (80%); 0 to 3 fail at run time (70%) | first part wrong: three files; second part held: three files |
| 46. The six files of `tools/ir_diff/tests/` do not pass, at least one with another status (60%) | held |
| 47. Wall clock 8 to 16 minutes (80%) | held: 12 min 5 s |
| 48. The runner's exit code is not zero (99%) | held: 1 |
| 49. Compiler identity unchanged (99%) | held |

Not foreseen: a file with no outcome, and the three files of the test library that no
longer compile.

The other voices made no prediction of this run. Their gate predictions are about the
comparison after the repair (outputs 023 of the judge's folder) and stay untested. Two of
them, C and D, said that leaving the frozen files out changes the programs of `other`:
measured in section 3.

## 11. What this run is and is not

- One run of 350 files on v0.3.95: the reference outcome of part A, one sample. Six of
  the 43 failures are timeouts and fourteen are crashes; three files changed between
  those classes since the second full run and three more newly fail at run time. A status
  of these classes can change with no change of the compiler.
- It attributes nothing to the enum defect. A count of failures does not say which of
  them, if any, comes from it.
- It is not the full suite: 69 files of `compiler-tml/tests/` are left out, and parts B,
  C and D (1686 files) have not been run. Neither have the repeat of the six groups named
  by item 1.8 of the task nor the four files of `lib/core/tests` run on their own.
- For the matched run after the repair: the same command, the same files (section 2),
  the same machine. The comparison is file by file against `.sandbox/gate_A_v0.3.95_outcomes.tsv`,
  which sections 7 and 8 reproduce. A file that passes here and fails there is run three
  more times with its whole group before anything is concluded.

Artifacts under `.sandbox/`: `gate_A_v0.3.95.log` (raw log), `gate_A_v0.3.95_outcomes.tsv`
(one row per file), `gate_A_v0.3.95_summary.txt`, `gate_A_v0.3.95_tests_cache.json`,
`gate_A_times.txt`, `gate_identity.log`, `gate_partition.txt`, `gate_filters.txt`,
`gate_list_{A,B,C,D,frozen}.txt`, `gate_programs_{A,B,C,D}.txt`,
`gate_suites_{full,A,B,C,D,frozen}.txt`, `gate_manifest_v0.3.95.tsv`,
`gate_prev_A.tsv` (the second full run's failures among these files),
`gate_diag_report.{log,json,jsonl}`, and the tools `gate_identity.sh`,
`gate_partition.py`, `gate_list_suites.py`, `gate_predict.py`, `gate_outcomes.py`,
`gate_tables.py`, `triage_full_run.py`.
