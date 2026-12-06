# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Prediction and scope lock, not another critique round. Reply independently, at most 10000 characters. Sources attached: B's code review and proposed matched protocol; nothing executed yet. Label fact with source, hypothesis, recommendation. Record predictions for U and P on E1-E9, including file disposition versus process status, sticky retry failure, ordinary complete status-1 failure, missing results, cancellation/cache, JSON/JUnit and command exit. Give probabilities for oracle agreement and most likely concrete mismatch; distinguish desired contract from forecast. Also predict R1 finalizer tests and existing drain tests under unchanged pacing. Accept or identify blocking error in protocol thresholds before execution. Resolve scope independently: choose --unified bounded deferral with explicit exclusion, bounded integration, or refusal; choose MCP structured fields now versus separate follow-up; choose quiet-report fix now versus exclusion. Explain smallest viable boundary given B's facts, not broad redesign. No owner-only subsystem freeze authorized. Assess B's status-1 exception and unchanged retry/fail-fast triggers. Note that optional scenarios are not authorized, no existing gate relaxes, and all code/experiment requests must fit one hour. Preserve your earlier dissent where unchanged. Any requested protocol correction must specify exact oracle or validity change, not leave it for post-result interpretation.

---

# Attachment: llm-council/bench/2026-12-06-cycle7-feasibility.md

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


---

# Attachment: llm-council/bench/2026-12-06-cycle7-protocol-proposal.md

# Cycle 7: matched protocol, unchanged against patched runner (proposal for request 065)

Recorded 2026-12-06 at 07:25 by voice B, before anything is written, built or run for it.
Labels as in `2026-12-06-cycle7-feasibility.md`. Every expected value carries a tag:
MEASURED (B1, request 061), CODE (predicted from the code read for request 065) or
CONTRACT (what the repair must do). Nothing here has been run.

## 1. Arms and identity

- U, unchanged: libraries x1 (`.sandbox/c5_bin_x1__plugins__tml_compiler.dll` `d1f3d0d2...`,
  `.sandbox/c5_bin_x1__plugins__tml_test.dll` `a103c478...`) with
  `TML_EXPERIMENT_POLL_ARM=w0`, so the pacing is W0's. MEASURED: x1 classes the six B1 roles
  exactly as b0 does (9 of 9 runs identical across O, old and W0).
- P, patched: libraries x2 from request R5 (x1's sources plus R1 to R3), same environment.
- Both arms: the same `tml.exe` (b0, `59f396b9...`), the same fixture binary after R4 (its
  new hash recorded in R5), the same copies, placeholders, flags and machine. Every run sets
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c7_trace_<arm>_<id>_<n>.txt`; the trace's `exit=` per
  launch is the status reference shared by both arms.
- Order in blocks: install, swap x1, every U run, swap x2, every P run, swap b0, restore.
  Two swaps. No interleaving: B1 found the classification deterministic (9 of 9).

## 2. Inputs

Roles. The six B1 roles keep their bytes (`.sandbox/c6_oracle.json`, kept as history):
`g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, `unresolved_exit3`,
copies named `compiler_runner_output_burst_c6_<role>.exe`. New roles (request R4) are
chosen by the marker `_c7_` in the copy's name; the suite-mode role comes from the
environment variable `TML_C7_ROLE` when the name has no marker (children inherit the
runner's environment). Lines as in B1, with CRLF: `ss` suite start, `ts` start of file 0,
`tp` pass of file 0, `tf` fail of file 0 with `exit_code` 1, `se` suite end.

| Role | Whole-file run (`--run-all`) | Alone (`--test-index=0`) |
|---|---|---|
| `started_silent0` | ss, ts; exit 0 | not used |
| `fail_exit1` | ss, ts, tf, se (failed 1); exit 1 | not used |
| `slow_ok_<k>` | waits 3 s, then ss, ts, tp, se; exit 0 | not used |
| `retry_silent0` | ss; exit 3 | nothing; exit 0 |
| `retry_unresolved3` | ss; exit 3 | ts; exit 3 |
| `partial_exit0` (environment) | ss (2 files), ts and tp of file 0 only; exit 0 | not used |

Any other role and mode: "C7-UNEXPECTED <role> <arguments>" on standard error, exit 97.

Placeholders (written by the driver, removed at restore) in
`compiler/tests/runner_output_burst/`: the six `c6_<role>.test.tml` of B1 and 14
`c7_<name>.test.tml` (`started_silent0`, `fail_exit1`, `slow_ok_1` to `slow_ok_8`,
`retry_silent0`, `retry_unresolved3`, `partial_a`, `partial_b`), each a valid test that
prints "C7-PLACEHOLDER-COMPILED" and is never built in the essential scenarios.

Copies of the fixture in `build/debug/cache/tests/`: six `..._c6_<role>.exe`, twelve
`compiler_runner_output_burst_c7_<role>.exe` (all new roles but `partial_exit0`), and
`compiler_runner_output_burst.exe` for the suite-mode scenario. A file of that last name
exists (written at 04:24 by a run of the real burst test): it is parked first and restored.

## 3. Scenarios and commands

From the project folder, with the absolute path of `build/debug/bin/tml.exe`:
`tml.exe test <filters> <mode flags> --no-color --output=json:.sandbox/c7_<arm>_<id>_<n>.json`,
console to `.sandbox/c7_<arm>_<id>_<n>.log`. A filter is
`--filter=runner_output_burst/<name>` (a substring of the path; several are joined by OR).
Every run removes its trial `tests.json` afterwards, except E7a (below).

Essential, three runs per arm:

- E1, the B1 set: filter `c6_`; `--no-suite --no-fail-fast`.
- E2, B1 without `unresolved_exit3`: filters `c6_g217_ok`, `c6_g217_exit3`, `c6_retry_ok`,
  `c6_retry_exit3`, `c6_silent_exit0`; `--no-suite --no-fail-fast`. Shows the exit status.
- E3, clean control alone: filter `c6_g217_ok`; `--no-suite --no-fail-fast`.
- E4, the sticky rule alone: filter `c6_retry_ok`; `--no-suite --no-fail-fast`.
- E5, the new one-file roles: filters `c7_started_silent0`, `c7_fail_exit1`,
  `c7_retry_silent0`, `c7_retry_unresolved3`; `--no-suite --no-fail-fast`.
- E6, partial results at a normal end (suite mode): `TML_C7_ROLE=partial_exit0`; filter
  `c7_partial`; `--no-fail-fast`, without `--no-suite` (one program for both files, named
  after the suite).
- E7, the stop and the cache, a pair per repetition. E7a: filters `c7_fail_exit1`,
  `c7_slow_ok`; `--no-suite`, fail-fast on (the default). Its trial `tests.json` is kept.
  E7b: filter `c7_slow_ok`; `--no-suite`. Then the trial `tests.json` is removed. Nine
  programs, at most min(8, hardware threads) at once (146-152): with 8, the failing
  program and seven slow ones start, the eighth waits; the failing one ends first.
- E8, JUnit, one run per arm of each: E1, E6 and E7a with `--output=junit:<path>.xml` in
  place of the JSON option.
- E9, legacy entries, no extra run: the `compiler_hash` stored by each arm's E7a
  `tests.json` must differ (with the code facts of the review, section 2, this settles
  whether old successes can survive the patched runner).

Optional: O1, a third run of E7 (what each arm serves after E7b); O2, cross-arm legacy
run (U's E7a `tests.json` kept, swap x2, run E7b: expect "Compiler/runtime changed -
invalidating all cached EXEs", the named copies deleted and the eight placeholders built;
the only scenario that compiles, copies reinstalled after); O3, a suite-mode retry of file
1 (needs a `--test-index=1` mode); O4, a launch failure through the runner (a copy that is
not a program); O5, all results then status 99.

## 4. Oracles

- History, not rewritten: `.sandbox/c6_oracle.json` and B1's measured results.
- New: `.sandbox/c7_oracle_bytes.json`, the bytes and status of each new role and mode,
  generated from the table of section 2 by `.sandbox/c7_make_oracle.py`; and
  `.sandbox/c7_oracle_outcomes.json`, per arm and scenario, the values below with their
  tags. "PF" = process failures; "missing" = missing result, counted under failed.

| Scenario | U, unchanged | P, patched (CONTRACT) |
|---|---|---|
| E1 | 5 passed, `unresolved_exit3` crashed; Tests 6, Passed 5, Crashed 1; exit 1 (MEASURED) | passed: `g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`; `silent_exit0` missing; `unresolved_exit3` crashed with B1's error; PF 5 (1 + 1 + 2 + 1); exit 1 |
| E2 | 5 passed; exit 0 (CODE, from B1's per-role results) | Passed 4, Failed 1, PF 4; exit 1 |
| E3 | passed; exit 0 (CODE; the pass itself MEASURED) | passed; PF 0; exit 0 |
| E4 | passed; exit 0 (CODE) | passed; PF 1; suite not succeeded; exit 1 |
| E5 | `started_silent0` passed, `retry_silent0` passed, `fail_exit1` failed with `exit_code` 1, `retry_unresolved3` crashed with report `exit_code` 3; Tests 4, Passed 2; exit 1 (CODE) | `started_silent0`, `retry_silent0` missing; `fail_exit1` failed, its status-1 attempt not abnormal; `retry_unresolved3` crashed, `exit_code` 0, two attempts at status 3; Passed 0, Failed 3, Crashed 1, PF 3; exit 1 |
| E6 | Tests 2, Passed 1, Skipped 1; exit 0; entry not `all_passed` (CODE, G-198) | file b missing; Failed 1; exit 1; entry not `all_passed` |
| E7a | `fail_exit1` failed; eight slow suites with no files (`test_count` 0); entries `all_passed` true with `test_count` 0; exit 1 (CODE, G-222) | eight not run: killed attempts with status null, one never launched (7 and 1 with 8 threads); `test_count` 1 each; entries false; exit 1 |
| E7b | eight "is cached (passed, skipping)", nothing runs; exit 0 (CODE) | eight "exe reusable", run, passed; exit 0; entries true, `test_count` 1 |
| E8 | E1: the crash written as "Test assertion failed" while `errors="1"`; E6: file b as a passing case (G-224); E7a: no cases for the eight (CODE) | every count equals the elements written; no file that did not pass appears as passing; one `[process]` case per abnormal attempt; not run as `<skipped/>` |
| E9 | the two hashes differ (CODE) | same |

## 5. Procedure: driver `.sandbox/c7_runner_stage.py` (from B1's)

Actions: `selfcheck`, `install`, `status`, `swap x1|x2|b0`, `run <arm> <id> <n> auth=<request>`,
`restore`.

- `selfcheck`: record the fixture's hash; run each role directly in each of its modes (no
  runner) and compare bytes and status with the oracles; the six B1 roles must also equal
  `c6_oracle.json`.
- `install`: write a manifest (`tml.exe`, every plugin, the kept libraries b0, x1 and x2,
  the fixture, `tests.json`, `compiler_runner_output_burst.exe` and `.lib`,
  `plugins/tml_compiler.dll.bhash` with a kept copy, the cache folder by name, size and
  hash, the git status hash); park `tests.json` as `.sandbox/c7_tests_cache_original.json`
  and the suite program as `.sandbox/c7_parked_compiler_runner_output_burst.exe`; write the
  20 placeholders and 19 copies.
- `run`: refuses when a real `tests.json` is in place (E7b requires the trial file its E7a
  wrote, checked by hash) or when the installed libraries are not the arm's; sets the
  environment; runs; checks the routes; extracts the metrics; removes the trial
  `tests.json` unless the scenario keeps it.
- `restore`: remove copies and placeholders; put both parked files back; swap b0; compare
  with the manifest; put the kept `.bhash` back if its content changed (B1 saw only its
  time change).

## 6. Metrics, per run

- File: passed, disposition (P), error class, report `exit_code`, duration.
- Launch: test index, `exit=`, requeued (trace, both arms); attempts with end, status and
  abnormal (P's JSON).
- Suite: `test_count` (P's JSON; U from the console and the cache), counters, succeeded.
- Command: exit status; console lines Tests, Passed, Failed, Crashed, Skipped, Process
  failures, ABORTED; the FAIL lines.
- Cache (E6, E7): per entry `all_passed`, `test_count`, `passed_count`, `failed_count`,
  `compiler_hash`, program present.
- JUnit (E8): counts per suite and root against elements; the child of each case.
- Routes: "exe found on disk", "exe reusable" or "is cached (passed, skipping)" as
  expected; no build line; no placeholder or UNEXPECTED text.

## 7. Acceptance, revision, rejection

A run is valid when its routes are as expected and `tml.exe`, the arm's libraries, the
copies and the fixture are unchanged; the U arm must reproduce B1's measured
classification in 3 of 3 E1 runs.

- Accept the repair when P equals the outcome oracle in 3 of 3 runs of E1 to E7 and in E8
  and E9 (dispositions; attempt statuses equal to the trace's `exit=`; counts; exit
  status; cache entries; JSON fields; JUnit counts); U shows each predicted defect (G-217,
  both forms of G-220, G-198, G-222, G-224) in 3 of 3, else that scenario does not
  discriminate and is revised; `tml_process_tests` passes 3 of 3 (finalizer, execution
  and drain tests); the B1 roles are byte-identical.
- Revise when a difference traces to the harness (oracle, driver, role, filter): fix it and
  rerun that scenario three times in both arms. One revision round; then the judge.
- Reject, back to design, on any of: a false pass in P; an unknown status written as 0; a
  selected file missing from a report; a success entry saved for a suite with a not-run,
  missing or abnormal record; a counter not derivable from dispositions; a JUnit count
  unequal to its elements; any difference between the arms on E3 beyond the new fields.

## 8. Stop rules: stop, restore, report

- A hash change of `tml.exe`, of the installed libraries against the arm's, of a copy or
  of the fixture.
- A build line, "need recompilation" above 0, placeholder text or UNEXPECTED text (O2
  excepted).
- A real `tests.json` present when a run starts; `tests.json` or the parked program not
  restored byte-identical.
- A run longer than 60 s; any other process with `tml_compiler.dll` loaded (module list,
  as in B1).
- U differing from B1 on E1: stop before any P run.

## 9. Cost

Self-check and install about 5 minutes; 27 runs per arm of 2 to 6 s (B1: 2.2 to 2.9 s;
E7b waits for the slow roles, about 4 s); two swaps; restore about 2 minutes. About 20 to
30 minutes in all. O2 adds a build of eight placeholders.

## 10. What it cannot show

Real test programs (the fixture stands for them); `--unified`; coverage runs (same code
path, not run); several noisy programs at once (Cycle 6, stage C); external JUnit
readers; the MCP tool's view (request R7).

## 11. Assumptions of B1's harness that change

- Names: `_c7_` besides `_c6_`, and one suite-mode copy named after its suite, its role
  taken from the environment.
- B1 removed every trial `tests.json`; E7 keeps E7a's for E7b of the same arm and
  repetition.
- B1 expected exit 1 in every run (one crash); here the exit status is measured.
- Arms O, old and W0 become U and P, both under W0; O is dropped (B1: W0 changes no class).
- The trace's class token is computed from counter changes; in P the counters come from
  the tally, so the token compares files only; process failures are read from P's JSON;
  the trace's `exit=` remains the shared status reference.
- The fixture binary changes (new roles, new tests): new hash, the B1 roles checked
  byte-identical before any run.


---

# Attachment: docs/analysis/general-review-2026-12/27-found-while-planning-the-runner-repair-2026-12-06.md

# 27 — Found while planning the runner repair

**Question this file answers:** while checking whether the repair planned in
Cycle 7 of the council can be built (`llm-council/bench/2026-12-06-cycle7-feasibility.md`),
what else did the reading of the test runner show? Facts only.

**Short answer.** Two counting faults outside the cases of file 26. When a
test program cannot be started, the runner counts again the files of that
program that had already failed to compile (G-225). The `--unified` mode, off
by default, can end with exit 0 after its program crashed, could not start, or
failed to link (G-226). Neither was reproduced.

**How this was done.** Read on 2026-12-06 in the working tree of v0.3.96 (the
uncommitted runner change of Cycle 5 included); line numbers are the working
tree's, as in file 26. Unqualified line numbers are
`compiler/src/testing/testing_coordinator.cpp`.

---

## G-225 — A program that cannot be started has its uncompiled files counted twice

- CODE. Files that failed to compile are marked failed and counted once when
  the run is prepared (`failed++`, 176-187). If the program of their suite then
  cannot be started, every file of the suite is marked failed with "[X004]
  Failed to launch subprocess" and the whole file count is added to `failed`
  (446-454), those files included.
- INFERRED. "Failed" in the summary, the JSON report and the JUnit report is
  then higher than the number of failed files, and those files lose their
  compile error text. The exit status is 1 either way.
- NOT MEASURED.

## G-226 — `--unified` can end with exit 0 after a crash, a launch failure or a link failure

- CODE. The unified path (1021-1234) reads the program's exit status and drops
  it (1133); when the program cannot be started nothing is read (1107-1137); it
  counts pass and fail lines only (1184-1209), so a file with no such line is in
  no counter (1214-1223). `tml test` exits 1 only for failed, crashed or compile
  errors (`compiler/src/cli/commands/cmd_test.cpp` 257). A compile failure that
  reports no per-file error returns zero tests and no error count (1050-1057);
  `docs/patches/v0.3.67-0.3.76.md` 164 records the link-failure case and calls
  the mode "disqualified as the default".
- INFERRED. A run with `--unified` whose program crashes after some files, or
  never starts, ends with exit 0. The mode is off by default and no script,
  skill or gate passes it.
- NOT MEASURED.

## Also seen

- CODE. The process layer does not check the return of `GetExitCodeProcess`
  (`compiler/src/testing/testing_process.cpp` 369-371, 412-414, 466-468); a
  failed call would read the status as 0. Not known to happen.
