# Reply 026 (voice B): reference batch A and the partition of the gate

Executed as locked, with one addition reported in D.3. No compiler edit, build, test addition or commit; batches B to D not started. Request recorded 17:49:00; batch 17:57:05 to 18:09:10, **12 min 5 s**. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` (REC; its sections 1 to 7 fit one 24,000-character read). `00-compiled.md`: 11,982 characters.

## A. Identity (MEASURED: four records, 17:53:18, 17:56:55, 18:09:14, 18:11:47, identical)

1. HEAD `9f5b4a46`; `git diff --stat 55f1bd2c -- compiler lib tools` empty; `git status --short -- compiler lib tools` empty; `tml 0.3.95 (modular)`; the six binaries have the hashes of both probe baselines (`tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623, `tml_mcp.dll` 9affa186, `tml_test.dll` e16d4dbf, `tml_tools.dll` 3387709a; full values REC 2).
2. Exclusive use: no `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at any record.
3. Inputs: 2105 discovered test files, every one tracked by git and equal to `55f1bd2c`, so that commit is the manifest. Per-file SHA-256: `.sandbox/gate_manifest_v0.3.95.tsv`. Digest of batch A's inputs 1596dfcc (B c553a37a, C 1536cb1d, D 56ae4dc6).

## B. Partition (MEASURED: a script that repeats the runner's discovery, checked against the runner)

| Batch | Filters | Files | Groups | Programs | Programs with the members of an unfiltered run |
|---|---|---|---|---|---|
| A | 7 | 350 | 19 | 29 | 27 |
| B `lib/core/tests/` | 1 | 804 | 60 | 75 | 75 |
| C `std` `aio` to `http` | 17 | 397 | 17 | 28 | 28 |
| D `std` `ia` to `zlib` | 36 | 485 | 36 | 44 | 44 |
| Sum | 61 | 2036 | 132 | 176 | 174 |
| Frozen `compiler-tml/` | | 69 | | 3 alone | |
| Unfiltered | | 2105 | 132 | 179 | |

- Disjoint; union equal to the eligible list of 2036; no frozen file matched by any batch filter; no eligible file outside the four; no program name in two batches. All 69 frozen files are under `compiler-tml/tests/`.
- The runner's own `tml test <filters> --list-suites --no-color` (runs nothing, 0.4 s) for unfiltered, A, B, C, D and frozen: program names and file counts equal to the script's in all six.
- The exclusion regroups `other`: 101 files in 5 programs unfiltered, 32 files in 2 programs here (`other_1` 25, `other_2` 7). No other program changes.
- Expanded filters and the four command lines: `.sandbox/gate_filters.txt`, repeated in REC 3.

## C. Batch A (MEASURED, one run)

Command as locked; log `.sandbox/gate_A_v0.3.95.log`, 1154 lines, SHA-256 23bf2584. Runner exit code 1. Runner totals: tests 350, passed 306, failed 31, crashed 12, skipped 1 (and "compile errors 19", a count of the runner's that is not per file).

| Status | Files |
|---|---|
| pass | 306 |
| compile or link error | 20 |
| crash | 14 |
| timeout | 6 |
| fail | 3 |
| no outcome | 1 |

- Programs: the log's first line is `Running 350 tests in 29 suites`; 29 of 29 planned programs have a build line, 27 `OK` and 2 `FAIL`. The 25 other names in the log are the one-file programs of the 25 files of `other_1`, which does not link (PostgreSQL client symbols) and is rebuilt file by file: 12 `OK`, 13 `FAIL`. `compiler_lint` fails because its two files are fixtures, not tests. Logged names equal the planned list.
- Counts made from the log equal the runner's: 306 and 306; 43 and 31 + 12; 1 and 1.
- By group: REC 5.2. All of `compiler/borrow`, `core`, `determinism`, `preprocessor`, `regression`, `test/bench`, `e2e`, `property`, `runner` pass; `compiler/compiler` 226 of 231; `other` 5 of 32.

## D. Per-file outcome

1. **Rule.** The runner prints no line for a passing file. `pass` here needs three things: an `OK` build line for the file's program, no failure entry, and a pass count for the program equal to the one in the runner's result cache (copied after the run). 53 units compared; 52 equal.
2. **Files** (unit, exit code and signature of each: REC 7; all 350 with their program: REC 8 and `.sandbox/gate_A_v0.3.95_outcomes.tsv`):
   - compile or link (20): `compiler/tests/compiler/heap_ctype_return_repro`; `compiler/tests/lint/alloc_size_negative.tml`, `alloc_size_positive.tml`; `compiler/tests/thir/exhaustiveness`; `lib/test/tests/assertions/assertions`, `minimal_assert`; `lib/test/tests/coverage/coverage`; `lib/coverage/tests/` `emit_lcov`, `filter`, `ingest_lcov`, `smoke`; `lib/chart/tests/` `chart_advanced`, `chart_basic`; `lib/postgresql/tests/` `pg_connect`, `pg_execute`, `pg_minimal_crash`, `pg_params`, `pg_query`, `pg_statement`, `pg_transaction`.
   - crash (14): invalid-free reports: `compiler/tests/cli/doc_generation`, `compiler/tests/compiler/cc_int_main`, `cc_with_stdio`, `lib/coverage/tests/emit_json`; access violation: `lib/backtrace/tests/frame`, `tools/ir_diff/tests/differ`, `differ_minimal`; heap corruption: `tools/ir_diff/tests/integration`, `norm_minimal`; 0xC00000FF: `lib/coverage/tests/ingest_legacy_json`, `ingest_llvm_json`, `tools/ir_diff/tests/normalizer`, `parser`; 0xC0000409: `lib/test/tests/mock/mock_advanced`.
   - timeout (6): 10 s: `compiler/tests/compiler/basics/mut_ref_value_context`, `behaviors/dyn_generic_method`, `lib/backtrace/tests/benchmark`, `capture`; 100 ms: `lib/test/tests/mock/mock_basic`, `mock_verify`.
   - fail (3): `compiler/tests/runtime/runtime_time` (exit 1, no message); `lib/coverage/tests/emit_cobertura`, `merge` (assertion).
   - no outcome (1): `lib/test/tests/report/report_color`.
3. **The missing outcome, and a deviation.** The runner's "Skipped: 1" is computed as tests minus passed, failed, crashed and timed out (`testing_reporter.cpp:136-140`): a file with no result, not a test left out on purpose. The batch log does not name it; the cache locates it (`test_report`: 9 files, 8 passed, 0 failed, no failure entry). To name it I ran that group alone once more with `--output=json:` (18:11:06 to 18:11:32, command in REC 5.3): same 8 and 1; the report gives `report_color` with `passed: false`, `exit_code: 0`. This run is outside the locked command and is no part of the reference outcome. Cause not traced. The second full run printed "Skipped: 1" too.

## E. Against the second full run (context, not a matched comparison: other sources, other grouping of `other`, other load)

344 of 350 files have the same status. Passed there and do not pass here: 6 (the two 10 s timeouts of `compiler/compiler`, `runtime_time`, and three files of the test library that no longer compile: `@assert_gt__I64` and `@assert_gte__I32` undefined in the generated code, in programs with unchanged members). None the other way. Three files changed class among timeout, crash and access violation.

HYPOTHESIS, two candidates, neither tested, for the three files: a change committed after that run (it ran at 12:55; v0.3.94 was committed at 15:41), or the order-dependent choice among same-named library functions (file 13, G-179). The second would let a file change status with any compiler change, the repair included.

## F. Predictions

**B** (part 8 of the predictions file, written 17:57, before the start at 17:57:05). Held: 39 (program names), 40 (`other_1` does not link), 42 (at least 340 same as the second run: 344), 43 (the four compile failures and the three invalid-free crashes stay), 44 (mock), second half of 45 (three new run-time failures), 46 (`ir_diff`), 47 (8 to 16 minutes), 48, 49. **Wrong: 41** (32 to 42 files do not pass: 43, plus one without outcome) and **the first half of 45** (no file newly fails to compile: three do). Not foreseen: a file with no outcome.

**Voices.** None predicted this run; their gate predictions concern the comparison after the repair and stay untested (outputs 023: A thresholds; C and D "no new reproducible regression"; E "zero confirmed pass to fail flips", confirmed at 2 of 3; F "regressions, if any, in enum-heavy AST-path cases"). C and D said the exclusion regroups `other`: measured (B above). E's 2-of-3 threshold is kept as a minority position, not adopted: the rule recorded is any failure in three reruns keeps the gate open.

## G. Thresholds applied

- Membership: logged program names equal the planned list. Met.
- Missing outcomes: one file. By the request's rule the reference is incomplete for that file; it is recorded as "no outcome", not as pass. Proposed for the comparison: any other status after the repair is a change to report.
- One run is one sample: 20 of the 43 failures are timeouts or crashes, classes that moved between two runs of today without a repair.
- No attribution to the enum defect from these counts.
- Not run: B, C, D (1686 files); the repeat of item 1.8's groups; the four files alone. Coverage is the suite minus `compiler-tml/tests/`.

## H. Proposed next requests, each under one hour

1. Batch B, then C, then D, one request each, commands of `.sandbox/gate_filters.txt`. A took 12 minutes against 13 estimated, but ran about four programs at a time, not five and a half: B and D may take 35 to 40 minutes, C about 27.
2. The repeat of the six groups of item 1.8 and the four files alone.
3. Then the patch and `scripts\build.bat`; matched validation; the gate on the repaired compiler; regression tests last.
4. Asked again: leave to commit the council's records (documents only). Requests 025 and 026 forbade commits; the records of requests 022, 025 and 026 are uncommitted.
5. For the owner, outside this cycle: the runner reports a file without result only as a dimmed count; three files of the test library do not compile on v0.3.95.
