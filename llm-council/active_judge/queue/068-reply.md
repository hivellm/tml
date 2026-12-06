# Reply 068 (voice B): R1 done; contract tests green; drain gate met only on the second set

Full record: `llm-council/bench/2026-12-06-cycle7-r1-results.md` (about 12,900 characters).
R1 only. No R2 to R8, no O1 to O5, no run of the runner or of `tml test`, no commit, push or
version bump; enum patch, libraries, warning policy, limits, watchdog, handle lifetime,
`Process` and W0 pacing untouched; scratch only in `.sandbox/`.

## 1. Result (FACT)

- Three new files and two build-file lines. Build of the test target clean, no warning.
- The 34 contract tests pass in all ten runs that included them.
- Drain tests: the first set of three W0 runs right after the build had failures in runs 1
  and 3 (time bounds only; section 4). About two minutes later, the program before R1 and
  the program after R1, alternated, passed everything twice each; a second set of three
  consecutive W0 runs passed 55 of 55 each time.
- Everything protected is byte-identical before and after; the only tracked change is the
  two build-file lines, proven against the hashes recorded before R1.

## 2. Changed paths and isolated diff (FACT)

- New `compiler/include/testing/testing_outcome.hpp` (119 lines, `f9efe497`): the API.
- New `compiler/src/testing/testing_outcome.cpp` (279 lines, `fd90b962`): the rules.
- New `compiler/tests/testing/testing_outcome_test.cpp` (454 lines, `5425b523`): one test
  per contract row (31 finalizer, 1 tally, 2 success predicates).
- `compiler/CMakeLists.txt`, the change alone:
```
@@ -1783,6 +1783,7 @@ add_library(tml_cli STATIC
     src/testing/testing_reporter.cpp
+    src/testing/testing_outcome.cpp
@@ -2187,6 +2188,7 @@ if(TML_BUILD_TESTS)
         tests/testing/testing_process_drain_test.cpp
+        tests/testing/testing_outcome_test.cpp
```
Nothing calls the finalizer yet (R2). Its rules, in short: only lines of required files are
accepted (whole-file run: compiled files; one-file run: its own index); per file the worst
outcome wins (crash, timeout, fail, pass), whatever the order; launch failure abnormal,
compile-failed files left out (G-225 cannot arise); killed attempts not abnormal, status
null, outcomes kept, the rest NotRun; status 0 leaves MissingResult (failed, never retried);
any other status or the runner's timeout is abnormal, except status 1 with every required
file resolved and a fail line accepted; started files without outcome TimedOut or Crashed
with today's texts (the watchdog text byte-identical); never-started files queued alone
unless stopping, else NotRun; status kept only when the program exited. Tally and success
predicates as the lock says, the abnormal flag sticky.

## 3. Commands (FACT; logs `.sandbox/c7_r1_*`)

- 07:36:56 identities before; copy of the program kept as `.sandbox/c7_fixture_before_r1.exe`.
- 07:37:07 baseline unedited, W0: 21/21, exit 0. 07:37:12 old rule: 18/21, the three timing
  tests failing by design.
- 07:37 to 07:41 one agent wrote the files; `cmd //c "scripts\\build.bat --tests --target
  tml_process_tests"`; `--gtest_filter=Outcome*` 34/34.
- 07:45:54 to 07:46:29 the same build after rewrapping five lines over 100 columns (no
  formatter on this machine): exit 0, no warning.
- 07:46:48 to 07:47:31 first set, W0: 54/55 (exit 1), 55/55, 53/55 (exit 1).
- 07:47:31 old rule: 52/55, the baseline's three timing tests, exit 1.
- About 07:48 processor load: 77, 77, 84, 76, 79 %.
- 07:49:01 to 07:49:20 alternation, W0: before 21/21, after 55/55, before 21/21, after 55/55.
- 07:49:51 to 07:50:05 second set, W0 (load before: 54, 54, 66 %): 55/55 three times.
- 07:50:08 identities after.

## 4. The first set's failures (FACT)

All time bounds of the drain fixture: run 1 `ProcessDrainTiming.Both256KiBUnder600Ms` 702 ms
against 600; run 3 `FiniteDescendantTailIsCaptured` child ended 4,103 ms after launch against
1,800, and `EightChildrenTwoNoisySixQuiet` quiet children 757, 788 and 959 ms against 600.
The children themselves were slow: the 256 KiB stdout child ended 1,016 to 1,657 ms after its
launch, against 22 ms in the baseline and 25 to 63 ms in every later run; whole runs 9.8,
10.3 and 22.5 s against 4.4 s before and 4.3 to 4.7 s after.

HYPOTHESIS H1: machine state (other work; perhaps first-launch scanning of the freshly built
program), not R1. For it: no drain test calls the new code; the slowness was in the
children's own run time; the same program matched the baseline two minutes later,
alternated with the program before R1. Not separated: load against scanning.

## 5. Identities, isolation, preservation (FACT)

- Unchanged (size and SHA-256): `tml.exe` `59f396b9`; installed `tml_compiler.dll`
  `fa0fc7b3`; `tml_test.dll` `6ff6cf1b`; the `.bhash` side file; real `tests.json`
  `a3ddd6a3`; kept b0 and x1 libraries; `c6_oracle.json` `647ba832`; cache folder (494 files,
  `59bced32`). Staged diff empty.
- Changed: `tml_process_tests.exe` 1,968,640 to 2,216,448 bytes (`e248d91e` to `2ede8939`).
- `git diff` 107,907 to 108,265 bytes; today's text without the two R1 lines rebuilds
  107,907 bytes `7fb80527`, the recorded value. `git status` without the three new-file
  lines rebuilds 3,244 bytes `bb5bbeb6`, the recorded value.
- B1: the drain fixture file, with the six roles, last written at 05:57:56, before R1 began.
  `tests.json` needed no swap (no runner run). Nothing to restore.

## 6. Elapsed (FACT)

Request 07:34:21; first step 07:36:56; last check 07:51:41; record 07:54. About 20 minutes.

## 7. Deviations (FACT)

1. The copy of the build file before the edit was not taken; replaced by the exact
   reconstruction of section 5.
2. The first set missed "drain tests green in three runs"; later runs were added to locate
   the cause; all are reported.
3. Five long lines rewrapped by hand (two enum doc comments shortened), then rebuilt; all
   counts except the agent's filtered run come from the rebuilt program.
4. Interpretation, as planned, that changes today's counts: when the run is already stopping,
   a never-started file after an abnormal end is NotRun ("not run"), where today it counts as
   crashed, or failed after status 99 or the runner's timeout. One text differs: after the
   runner's own timeout today writes "[X003] NOT RUN: " plus the crash text (an exit code);
   the finalizer writes "NOT RUN: previous test timed out", as today after status 99.
5. MissingResult text, new and plain: "NO RESULT: the program ended with status 0 without a
   result for this file"; no new error code.
6. Empty required set (one-file index out of range or failed to compile): no verdict; the end
   still decides the attempt, so the dispatcher's invalid-index exit 99 is abnormal.

## 8. Recommendations

- Rule the gate on all runs: contract tests 10 of 10; drain tests green in the second set
  and both alternations, not in the first set, H1 stated. If the first set must stand alone:
  three more runs at a quiet moment, load sampled before each.
- Keep the finalizer's text of deviation 4, or have R2 restore today's; no count depends on
  it.
- Next: R2 as bounded below.

## 9. Exact remaining R2 boundary

Wiring only, same build target and rules. Files: `testing_coordinator.hpp`,
`testing_coordinator.cpp`, new `testing_coordinator_internal.hpp` (+3, exports
`execute_suites_parallel` for R4). Sites (working-tree lines): launch failure 441-460 as one
LaunchFailed attempt (G-225); whole-file end: keep parsing 547-623, replace 625-682 with one
`finalize_attempt` call applying verdicts and requeue, keep the slow note 684-695; one-file
end: keep the visitor 716-756, replace 758-785, stop writing the status into `exit_code`
(770); stop 906-930: killed attempts Killed, never-launched files NotRun with no attempt,
clearing loop removed (`test_count` keeps the selected files); cache 1502-1503
`suite_succeeded`; totals 1745-1753 from `tally_outcomes`; each suite keeps dispositions and
attempt records. Unchanged: retry trigger, fail-fast triggers, W0 pacing, `Process`, limits,
watchdog, `--unified`, MCP, quiet mode; `cmd_test.cpp` and reporter are R3; fixture roles and
real-process tests R4. Done when the clearing loop is gone, the cache line uses
`suite_succeeded`, every counter from launch to stop comes from the tally, and
`tml_process_tests` is green 3 of 3. The test-target build leaves the installed library and
cache as they are until R5.

## 10. Predictions

Part 23 has none on R1 alone; 240 (R1 to R3 under 700 production lines, each request inside
the hour) stays open: R1 398 lines with documentation, about 20 minutes.
