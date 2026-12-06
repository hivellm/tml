# Cycle 7: feasibility of the outcome-accounting repair (review for request 065)

Recorded 2026-12-06 at 07:23 by voice B, before any patch, build or run for Cycle 7.
Labels: FACT (code read for this review; line numbers are those of the work tree, which
carries the uncommitted W0 change), MEASURED (B1, request 061,
`2026-12-06-cycle6-b1-results.md`), HYPOTHESIS, RECOMMENDATION. The protocol is in
`2026-12-06-cycle7-protocol-proposal.md`; voice B's predictions are part 23 of
`2026-12-05-voice-b-predictions.md`. Unqualified line numbers are
`compiler/src/testing/testing_coordinator.cpp`.

Correction. File 26 section 10 first said the `retry_` roles write a start line in the
whole-file run. They write the suite start line only, so the file never starts, which is
why the runner runs them again. Voices C and D found it; the file was corrected at 06:58
with a dated note. No other statement of file 26 rested on it.

## 1. Verdict

- FEASIBLE as one bounded repair inside the runner library. Nothing changes in the process
  layer, the pacing rule (W0), the watchdog, the limits, the warning policy, the enum patch
  or the libraries. Estimate: about 550 changed production lines and 550 lines of tests,
  in four code requests of at most one hour each (section 11).
- The candidate contract holds, with two refinements (section 3): status 1 after a
  complete run with at least one accepted fail line is the dispatcher's own failing end,
  not an abnormal attempt; and "abnormal attempt" (what blocks success) is kept apart from
  the retry trigger, which stays exactly as it is.
- Three choices are not voice B's: `--unified` (RECOMMENDATION: explicit bounded
  deferral, section 5); the agent-facing test tool (RECOMMENDATION: a separate small
  request, it restarts the MCP server, section 6); stopping at the first abnormal program
  (RECOMMENDATION: not in this repair, section 8).

## 2. Where the runner lives, and what a runner-only rebuild does to the cache

- FACT. The coordinator, the reporters and the `tml test` command are in the static
  library `tml_cli` (`compiler/CMakeLists.txt` 1794), linked into `tml_compiler_plugin`,
  that is `build/debug/bin/plugins/tml_compiler.dll` (1880-1886). The thin `tml.exe`
  links only the plugin loader (1950); `tml_mcp` links `tml_mcp_lib`, not `tml_cli`
  (1976). MEASURED (Cycles 5 and 6): swapping `tml_compiler.dll` and `tml_test.dll` swaps
  the runner.
- FACT. The cache's `compiler_hash` is a CRC32C over "version:" + VERSION + the CRC32C and
  size of the full content of `plugins/tml_compiler.dll` next to the running `tml.exe`,
  plus the test runtime library (`testing_test_cache.cpp` 643-743), read whole by
  `crc32c_file` with no side cache (`compiler/src/common/crc32c.cpp` 14-26). The
  `tml_compiler.dll.bhash` side file, keyed by time and size, belongs to the incremental
  compiler cache (`compiler/src/query/query_incr.cpp` 44-104), not to this key.
- FACT. On load, a stored hash that differs from the current one runs
  `invalidate_all_exes` (1274-1280): every entry loses `all_passed` and every program it
  names is deleted (`testing_test_cache.cpp` 560-585); `compiler_changed` then forbids
  the disk fallback (1364). Load and save happen with `--no-cache` too (1257-1282).
- Conclusion from these facts: a runner-only rebuild changes the library's bytes, so the
  first run of the patched runner drops every old success, the stale ones written for
  cancelled suites (G-222) or false passes (G-223) included, and rebuilds every test
  program. No accounting-version field is needed. The cost is one full rebuild of the
  test programs on the first run, as after any compiler rebuild today.
- Consequence for any experiment: a swapped library must never meet the real
  `tests.json` (it would delete the real test programs it names); parking it, as B1 did,
  stays mandatory.

## 3. The contract, point by point

Required set: a whole-file attempt must report every file of its program except those
that failed to compile (`prefailed`, 160-189); a one-file attempt (`--test-index=N`) must
report file N.

1. Accepted file outcomes are kept. FEASIBLE: pass and fail lines keep their meaning.
2. Raw status for every launched attempt. FEASIBLE: the status is in hand at 510 for both
   forms. Each suite gets a list of attempts: kind (whole file, or file N alone), end
   (exited, killed by the stop, launch failed, runner timeout; the last is unreachable
   today, G-200) and status (null when not observed).
3. An abnormal attempt blocks suite success, cache success and command success, also after
   a clean retry. FEASIBLE, with this definition: abnormal = launch failed, runner
   timeout, or exited with a status other than 0, except status 1 when the attempt
   accepted at least one fail line and every required file has an outcome. The exception
   is the dispatcher's own failing end (`testing_dispatcher_gen.cpp` 647-652; one file
   457-466). Without it every ordinary failing run would also report a process failure.
   Sticky: `retry_ok` (whole file 3, alone 0) passes its file and still fails its suite
   and the command. Voices A, C, D and F agree; E's absorption rule is not adopted.
4. A required file without an outcome after a normal end fails, with no new retry.
   FEASIBLE: status 0 and a required file without an outcome gives that file "missing
   result", counted under failed; no requeue (status 0 never requeues today). This removes
   G-220 in both forms and G-198.
5. Retry trigger and bounds unchanged. FACT: whole file only, any status other than 0
   (631-633), files never started, run not stopping (658-662), at most once (the one-file
   path never requeues). The finalizer returns the same requeue list as today.
6. Status 3 is never interpreted: an unexplained non-zero status, nothing more.
7. Cancellation evidence and selected slots. FEASIBLE: programs killed at 906-911 get an
   attempt with end "killed" and status null; work items never launched leave their files
   "not run"; the clearing loop 913-930 is deleted, so `test_count` keeps the selected
   files and the cache predicate fails by itself (G-222). An unknown status is written as
   null, never 0.
8. JSON attempt statuses. FEASIBLE, additive (section 4).
9. JUnit. FEASIBLE (section 4).
10. A file's return code does not stand for a process status. FEASIBLE: the one-file path
    stops copying the status into the file's `exit_code` (770); the attempt carries it and
    the console prints "[process exit N]". G-221 is answered by the attempt record, not by
    writing statuses into files.

## 4. Smallest diff boundary, site by site

- Result types (`testing_coordinator.hpp` 81-123): per file `disposition`; per suite
  `attempts`, `not_run`, `process_failures`; per run `process_failures`, and `skipped`
  set to the not-run total; declarations of `suite_succeeded` and `run_succeeded`. About
  40 lines.
- Finalizer (new `testing_outcome.hpp` and `.cpp` in `tml_cli`, one CMake line):
  `finalize_attempt(input)` returns the dispositions of the required files, the requeue
  list and the attempt class; `tally(suite)` derives every counter from the dispositions.
  Pure. About 250 lines.
- Whole-file end (539-695): keep the line parser (547-623) and the stop on fail lines
  (587-590); replace 625-682 by one call and its application; keep SLOW (684-695). Net
  about -40 lines.
- One-file end (696-785): keep the parser, accept only lines for file N, replace 758-785
  by the finalizer. Net about -40.
- Launch failure (441-460): the finalizer with end "launch failed"; files that failed to
  compile are not counted again (G-225). About 10.
- Stop (906-930): record the killed attempts, mark never-launched files not run, delete
  the clearing. About 20.
- Fail-fast (791-795): unchanged; it sees missing results through `failed`.
- Cache (1502-1503): `entry.all_passed = suite_succeeded(sr)`. One line; the file format
  is unchanged.
- Totals (1745-1753): add process failures and not run. About 5.
- Command exit (`cmd_test.cpp` 257): `run_succeeded(result) ? 0 : 1`; success = no compile
  error, no failed, no crashed, no process failure, and `passed == total_tests`. The last
  clause also gives exit 1 to the `--unified` runs that crash (section 5).
- Console (`testing_reporter.cpp` 82-193): a "Process failures: N" line; the failure
  details also when the only fault is a process failure (today gated on failed, crashed
  or compile errors, 90-92); one line "FAIL <group>/<suite> [process exit N] (whole-file
  run | file K alone)" per abnormal attempt, which the existing MCP parser takes as a
  failure name and a diagnostic; a missing result is a FAIL line with its reason.
  Existing lines and words unchanged. About 40.
- JSON (287-333): per suite `test_count`, `not_run`, `process_failures`, `succeeded`,
  `attempts: [{kind, test_index, end, status or null, abnormal}]`; per file
  `disposition`. Existing fields kept. About 25.
- JUnit (365-435): file cases kept; passed: no child; failed, missing, timeout, launch
  failure: `<failure>`; crashed: `<error>`; not run: `<skipped/>`; one `[process]` case
  with `<error type="ProcessFailure">` per abnormal attempt; a suite that failed to
  compile: one `[compile]` case with `<error>`; `tests`, `failures`, `errors` and
  `skipped` counted from the elements written; the root sums them. About 45.
- Not touched: process layer, pacer, watchdog, dispatcher, discovery, compile, cache
  format, enum code, the trace (it reads counters after the tally).

## 5. Coverage, link fallback, `--unified`

- FACT. Coverage runs and the per-file link fallback (1636-1678) go through
  `execute_suites_parallel` (1534-1536, 1707-1709): they get the repair with no extra code.
- FACT. `--unified` (1021-1234) is a separate path: one program, pass and fail lines only,
  the status read at 1133 and dropped, no crash count, no cache, and a compile failure
  without per-file errors returns zero tests (1050-1057). Its patch note calls it
  "disqualified as the default" (`docs/patches/v0.3.67-0.3.76.md` 164). Off by default;
  only the argument parser, its test and one agent note mention it; no script, skill or
  gate uses it.
- Integrate: about 60 lines (one attempt for all suites, finalizer per mapped file,
  launch failure, compile failure counted), and its check needs real test programs
  compiled, because the unified program is rebuilt every run and the fixture cannot stand
  in for it. Bounded deferral: no code; the run-success clause `passed == total_tests`
  already gives exit 1 to its crash and launch-failure cases; the link failure with zero
  tests remains, as documented. Refusal: about 5 lines, but it changes what the command
  accepts: the owner's call.
- RECOMMENDATION: bounded deferral, with a tracked item "integrate before `--unified` is
  used by any gate or made the default", and the acceptance naming the exclusion.

## 6. Consumers inside the project

- FACT. The MCP `test` tool in structured mode (`compiler/src/mcp/mcp_tools_codegen.cpp`
  292-534) reads "Tests/Passed/Failed/Crashed/Compile errors" and the FAIL lines and
  returns no exit status; its text mode uses the exit status (536-555). After the repair
  a run whose only fault is an abnormal program shows failed 0 and crashed 0 there, with
  the new FAIL line in `failures` and `diagnostics`. RECOMMENDATION (R7, separable): add
  `exit_code` and `process_failures` to the structured result; rebuilding `tml_mcp`
  restarts the MCP server, so it is its own step.
- FACT. `scripts/determinism-gate.sh` (pre-push) reads the exit status: it gets stricter.
  The shell tests keep every line and field they check: `dispatcher_panic_fail.sh`
  118-148 checks the fail line's `exit_code` (-1 from the panic), not a process status;
  `test_aggregation.sh` 139-161 checks "Failed:  2", unchanged because the hang stays a
  failed file. They create folders, so they cannot run under the current folder rule.
- FACT. JUnit has no reader in the project: the word appears only in the writer, the
  argument parser, its test and two records. External readers stay a HYPOTHESIS.

## 7. Index membership and duplicates

- FACT. One-file lines are accepted whatever their index (713-756; a pass line for any
  index marks file N passed, 719-723). Whole-file lines are only bounds-checked, so a
  pass line for a file that failed to compile counts it passed while it is already
  counted failed (183, then 574).
- Membership is necessary for this repair: "every required file has an outcome" is a
  statement about the required set, and without the check a pass line for another index
  would satisfy file N. One comparison per line.
- Duplicates: counters derived from dispositions cannot be inflated; with two different
  outcomes for one file the finalizer keeps the worse (crash, then timeout, then fail,
  then pass). Part of the finalizer, not extra. A distinct "conflicting results" message
  is separable hardening.

## 8. Fail-fast

- FACT (file 26 section 5): the run stops on fail lines, a one-file run without a result
  and a status other than 0, any `failed > 0` after a program ends (793), and compile
  errors; not on a branch-A crash, not on a launch failure.
- In the repair the triggers stay. Missing results count under `failed`, so 793 stops on
  them (a consequence, no new code). An abnormal attempt whose files all passed does not
  stop the run, like a branch-A crash today; the run still ends with exit 1.
- "Stop at the first abnormal program, before its retry" (voices' latch) changes when the
  crash-isolation retry runs under the default flags. RECOMMENDATION: a separate decision.

## 9. Not in this repair

`--quiet` (it disables every report, `cmd_test.cpp` 208); the timeout texts (G-201);
G-200; the 0.1 s limit; `--release` in the flag hash; the unchecked return of
`GetExitCodeProcess` (`testing_process.cpp` 369-371, 412-414: a failed call would read
status 0; theoretical, separable).

## 10. Permanent regression seam

- Pure: finalizer unit tests in `tml_process_tests`, the C++ test target that builds
  (`tml_tests` does not, G-100, G-101): every B1 role, the new roles, status 1,
  membership, conflicts, launch failure, killed, never launched, files that failed to
  compile, and both success predicates.
- Real processes through production code: `execute_suites_parallel` made non-static and
  declared in `testing_coordinator_internal.hpp` (3 lines). Tests copy the fixture binary
  to role-named files next to itself (files only, removed after), build `Suite` and
  `CompileResult` values that point at them, call it, and check dispositions, attempts,
  requeues, the stop (`exec_concurrent = 2`, one failing role and two slow ones: one
  killed, one never launched) and a launch failure (a path that is not a program). No
  cache, no compiler, seconds per test.
- Reporters: tests write JSON and JUnit for hand-made results next to the binary and check
  the counts against the elements.
- Not permanent: the unchanged-versus-patched comparison through `tml.exe`, which needs
  library swaps, stays a `.sandbox` driver for this cycle.

## 11. Work requests (each at most one hour; builds only through `scripts\build.bat`)

- R1, finalizer and its unit tests. New `compiler/include/testing/testing_outcome.hpp`,
  `compiler/src/testing/testing_outcome.cpp`, `compiler/tests/testing/testing_outcome_test.cpp`;
  `compiler/CMakeLists.txt` +2 lines. Build `cmd //c "scripts\\build.bat --tests --target
  tml_process_tests"`. Done when one test per row of the contract passes 3 runs of 3 and
  the drain tests stay green.
- R2, wiring. `testing_coordinator.hpp`, `testing_coordinator.cpp` (sites of section 4),
  `testing_coordinator_internal.hpp` (+3). Same build. Done when the clearing loop is
  gone, the cache line uses `suite_succeeded`, every counter between 441 and 930 comes
  from the tally, and the unit tests stay green.
- R3, exit and reports. `cmd_test.cpp` (1 line), `testing_reporter.cpp`, reporter tests
  added to R1's test file. Same build.
- R4, fixture roles and real-process tests. `testing_process_drain_test.cpp` (new roles,
  the six B1 roles byte-identical), new `testing_execution_test.cpp` (+1 CMake line).
  Same build. Done when the six B1 roles match `.sandbox/c6_oracle.json` and the new tests
  pass 3 of 3.
- R5, build `x2` and prepare the matched run. Full `cmd //c "scripts\\build.bat"`; keep
  the two libraries as `.sandbox/c7_bin_x2__plugins__*`; reinstall b0 from
  `.sandbox/c5_bin_b0__*` and check every hash of `.sandbox/c5_bin_listing.txt`; write the
  driver and the oracles of the protocol document; self-check every role. VERSION stays
  0.3.96 for the experiment; the bump comes with acceptance.
- R6, the matched execution of the protocol document (about 30 minutes).
- R7, optional: `exit_code` and `process_failures` in the MCP structured result; rebuilds
  `tml_mcp` and restarts its server.
- R8, optional: `--unified` integration, only if the judge prefers it to deferral.

## 12. New findings (file 27)

- G-225: a launch failure counts the files that already failed to compile a second time
  (446-454 after 183).
- G-226: `--unified` can end with exit 0 after a crash, a launch failure or a link
  failure (1050-1057, 1112-1137, 1184-1223; `cmd_test.cpp` 257).

## 13. Where voice B stands among the voices

- Stale cache: the condition voices A and D set ("unless the compiler hash covers the
  runner") is met by the code (section 2).
- `--unified`: deferral, as the option C and D left open; not refusal (A, E) and not
  integration now (F).
- Index checks: membership necessary (with C, D, F); a separate conflict message optional
  (with A, E).
- Seam: the voices' pure function plus the exported execution loop with real processes.
- Status 1 with a fail line: B adds this refinement; without it the contract would report
  every ordinary failing run twice.
