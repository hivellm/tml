# Reply 027 (voice B): reference batch B of the gate

Executed as locked; deviations in H. No compiler edit, build, test addition or commit; no run outside the command after the request was read; batches C and D not started. Request recorded 18:19:47; batch 18:25:17 to 18:46:48, **21 min 31 s**; this reply within the hour. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-B.md` (REC; its sections 1 to 8 fit one 24,000-character read).

## A. Identity (MEASURED: records of 18:24:21 and 18:46:48, identical, and equal to the four of request 026)

1. HEAD `9f5b4a46`; `git diff --stat 55f1bd2c -- compiler lib tools` empty; `git status --short -- compiler lib tools` empty; `tml 0.3.95 (modular)`; the six binaries unchanged (`tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623, `tml_mcp.dll` 9affa186, `tml_test.dll` e16d4dbf, `tml_tools.dll` 3387709a; full values REC 2).
2. Exclusive use: no `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at either record.
3. Inputs: the 804 files hashed again at 18:24:24 and at 18:46:51. Both times 804 of 804 have the size and SHA-256 of the manifest; digest c553a37a, the value of reply 026.

## B. Command, time, exit code (MEASURED, one run)

`build/debug/bin/tml.exe test --filter=lib/core/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_B_v0.3.95.log 2>&1`, the line of `.sandbox/gate_filters.txt`. Runner duration 1,290,160 ms; **exit code 1**. Log 1028 lines, SHA-256 dae58660. Result cache copied at the end: `.sandbox/gate_B_v0.3.95_tests_cache.json`, SHA-256 6c9c2f7c. Library state captured once, 49.9 s; program build times add up to 124.2 minutes (about six programs at a time).

## C. Membership, planned against observed

- Planned (runner's listing of request 026): 804 files, 60 groups, 75 programs. First line of the log: `Running 804 tests in 75 suites`.
- 75 of 75 planned programs have a build line; none built twice; 74 `OK`, 1 `FAIL`.
- `core_reflect` (6 files) does not link as one program. The runner rebuilt its six files one program each; all six link. These six names are the only names in the log outside the plan.
- The result cache's file count per program equals the plan in 74 programs; `core_reflect` has no entry of its own and its six one-file programs have one file each.
- The 47 failure entries all name planned files, each in its planned program.
- Limit of this check: the runner prints nothing for a passing file, so membership is observed by program name, file count and failure entries, not file by file.

## D. Per-file outcome (MEASURED)

| Status | Files |
|---|---|
| pass | 757 |
| compile or link error | 24 |
| crash | 16 |
| timeout | 7 |
| fail | 0 |
| no outcome | 0 |

Same evidence rule as batch A: `pass` needs an `OK` build line for the file's program, no failure entry, and a pass count equal to the result cache's. 80 units compared (74 programs, 6 one-file programs): equal in all 80. Signatures, units and exit codes: REC 8; all 804 with their program: REC 9 and `.sandbox/gate_B_v0.3.95_outcomes.tsv`. Paths below are under `lib/core/tests/`.

- compile or link (24): type mismatch in the IR (8): `async_iter/basic`, `cache/cache`, `cache_aligned_box`, `cache_soavec_set`, `future/future_fuse`, `pin/pin_extras`, `types/maybe_get_or_insert`, `types_encoding`; undefined method of the unit type (6): `fmt/fmt_unit_display_debug`, `fmt_unit_to_string`, `fmt_unit_type`, `option/option_unit`, `result/outcome_unit`, `tuple/unit`; unknown method or field (4): `ptr/ptr`, `random/random_primitives`, `simd/portable`, `time/time`; type error T056 (3): `simd/algorithms`, `types/types_advanced`, `unit_impls`; borrow error (2): `cell/lazy_cell`, `slice/slice`; object without its test entry (1): `types/maybe_unzip`.
- crash (16): 0xC0000409 (7): `option/option_methods_extra`, `option_zip`, `ptr/ptr_ops_advanced`, `ptr_ops_coverage`, `reflect/reflect_field_access`, `simd/avx2_gather`, `types/maybe_extras`; 0xC00000FF (5): `option/option_zip_with2`, `panic/panic_recovery`, `result/outcome_transpose2`, `types/maybe_replace`, `maybe_replace_isolated`; access violation (4): `result/test_closures_tmp`, `simd/i32x4_ops`, `slice/slice_split_pred`, `slice_splitn`.
- timeout, 10 s (7): `array/array_try_from_slice_error`, `cell/refcell_refmut`, `mem/mem_swap_replace2`, `ops/ops_arith_assign`, `ops/range`, `option/option_inspect`, `slice/slice_binary_search_by_key`.
- The four files of item 1.8: `option_zip`, `option_zip_with2`, `outcome_transpose2` crash; `option_inspect` times out.
- By group: REC 6. 40 of the 60 groups pass whole. Worst: `core/types` 5 of 13, `core/option` 23 of 28, `core/simd` 23 of 27, `core/slice` 21 of 25, `core/cache` 4 of 7, `core/panic` 0 of 1.

## E. Reconciliation with the runner's totals

Tests 804 and 804. Passed 757 and 757. Failed 35 plus crashed 12 against 47 here: the runner counts as failed the 24 compile or link errors, the 7 timeouts and the 4 access violations, and as crashed the other 12. `Compile errors: 24` equals the 24 files here. No `Skipped` line; no file without an outcome; none unresolved.

## F. Against the second full run (context only; other sources, other load)

799 of 804 files have the same status. Passed there, time out here (3): `array_try_from_slice_error`, `refcell_refmut`, `ops_arith_assign`. Timed out there, pass here (2): `fmt_impls_binary_octal`, `intrinsics_simd`. Not passing in both with another status (5): four move between timeout and crash; `simd/i32x4_ops` did not compile there and here compiles and crashes. 24 of the 25 compile failures of that run stay. No file newly fails to compile.

## G. Predictions

**B** (part 9 of the predictions file, appended 18:25:16, one second before the start). Held: 50 (membership), 51 (40 to 56 do not pass: 47), 52 (at least 788 same: 799), 53 (at least 23 of 25 compile failures stay: 24), 54 (0 to 6 new compile failures: 0; I gave the `core/assertions` file one chance in two of failing and it passes), 55, 56 (0 to 5 new run-time failures: 3), 57 (`Skipped` 0 to 2: 0), 59, 60. **Wrong: 58** (30 to 45 minutes: 21 min 31 s). After batch A I had taken four programs at a time as the machine's rate; this run averaged about six. The estimates of reply 026 for C and D are too high by the same factor.

**Voices.** None predicted this run. Their gate predictions (outputs 023) are about the comparison after the repair and stay locked and untested; E's 2-of-3 threshold stays recorded as a minority position.

## H. Deviations

1. The command ran under `timeout 2773`, which would have stopped it at 19:11:30, to keep the hour. Not reached.
2. Between the requests. At 18:19:54, after reply 026 and before I read request 027 (recorded 18:19:47, read at 18:23), I built `lib/test/tests/assertions/minimal_assert.test.tml` alone with the gate's flags (10 s). It belongs to neither protocol and to neither outcome. It fails alone with the same undefined `@assert_gt__I64`, so that failure of batch A does not depend on the other files of its program. It rewrote the runner's cache file; the binaries are unchanged (record of 18:24:21). No such run since the request was read.
3. One rule added to the outcome script because a rerun can no longer name a file: when the cache gives a program fewer passes than it has files without a failure entry, all those files become `unresolved`, none `pass`. It did not apply: no program differs.
4. Read in code, nothing run (file 15 of the review, G-198): why batch A has a file with no outcome. A test program writes each result as one line on standard output; `report_color` prints coloured text without ending the line, so its own result line does not parse; the runner skips an unparsable line silently, leaves the file counted nowhere and still exits 0 (`testing_coordinator.cpp:399-411, 474-531`). INFERRED for this file: its raw output was not read. For the gate: "no failure entry" is not "pass"; the cache count is the check.
5. Read in git and code, nothing run (file 15, G-199): v0.3.95 changed four command-line files and the MIR generator, and only comments in the test command's header. INFERRED: it is not the origin of the three test-library files that stopped compiling, which points at the work on v0.3.94 done after 12:55. They reach `assert_gt` and `assert_gte` through the root of the library (`use test`); the files that name the module `test::assertions` pass, in A and in B. Cause not traced.

## I. Thresholds and remaining gates

- Membership and input identity match exactly; no missing outcome in B. Reference coverage: 1154 of 2036 eligible files (A 350, B 804); incomplete for one file of A (`report_color`).
- One run is one sample: 23 of B's 47 failures are timeouts or crashes, and nine files moved among pass, timeout and crash since the second full run. No attribution to the enum defect.
- Not run: C (397 files) and D (485); the repeat of item 1.8's six groups; the four files alone.

Proposed next requests, each under one hour:

1. Batch C, then D, one request each, commands of `.sandbox/gate_filters.txt`. By this run's rate, under half an hour each; unmeasured.
2. The repeat of the six groups of item 1.8 and the four files alone.
3. Then the patch and `scripts\build.bat`; matched validation; the gate on the repaired compiler; regression tests last.
4. Asked a third time: leave to commit the council's records (documents only). The records of requests 022, 025, 026 and 027 are uncommitted.
5. For the owner, outside this cycle: G-198 and G-199.
