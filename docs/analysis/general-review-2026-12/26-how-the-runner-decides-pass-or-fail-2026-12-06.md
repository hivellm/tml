# 26 — How the test runner decides pass or fail

**Question this file answers:** when a test program ends, how does `tml test`
turn what the program printed and its exit status into the result of each
test file, the console summary, the JSON and JUnit reports, the result cache,
and the exit status of `tml test` itself? Written for Cycle 7 of the council
(`llm-council/active_judge/docs/14-next-cycle-plan.md`), whose question is the
smallest change to the runner after which a program that ends badly or
reports nothing is never counted as passed. Facts only: this file holds no
proposal on purpose.

**Short answer.** The runner reads a program's result lines only after the
program has ended, and reads its exit status only when a started file has no
result line. One result line decides a file: the status of a program whose
files all reported is never read (G-217); a program that writes no result line
and ends with 0 has every file counted as passed (G-220); a file left without a
result after an end with 0 is counted nowhere, shown as "Skipped", and
`tml test` can still exit 0 (G-198). The report carries a program's exit status
in one case only (G-221). Found while reading for this file, none reproduced: a
run stopped at the first failure, the default, saves the suites it never
started as passed with zero files, and the next run skips them (G-222); a false
pass is saved as passed and the next run skips the program (G-223); the JUnit
report writes a file counted nowhere as a passing test (G-224).

**How this was done.** Read on 2026-12-06 in the working tree of v0.3.96, which
holds the uncommitted runner change of Cycle 5; line numbers are the working
tree's. That change touches no classification line: its diff removes two lines
only, the record that starts a program and the 5 ms sleep. In the committed
file, lines 539 to 824 of the coordinator are 151 lower and lines after 904 are
221 lower. A helper drew the map; the author read sections 3 to 7 and the new
findings again in the source; the line references of sections 1, 2, 8 and 9 are
the helper's. Labels: **CODE** (read in source), **MEASURED**, **INFERRED**,
**NOT MEASURED**. Paths are under `compiler/src/testing/` unless given;
"coordinator" is `testing_coordinator.cpp`.

---

## 1. What a result belongs to

- CODE. A result belongs to a test *file*, not to a `@test` function. Each file
  is one slot in the suite's result list (coordinator 160-175). The program
  calls one generated entry per file; it runs the file's `@test` functions and
  stops at the first that returns non-zero (`compiler/src/codegen/mir_codegen.cpp`
  794-798; AST path `compiler/src/codegen/llvm/core/generate_entry.cpp` 682-688).
- CODE. Files per program: up to 25 by default, 1 with `--no-suite` or coverage
  (`compiler/src/cli/commands/cmd_test.cpp` 186). A program runs all its files
  in one start (`--run-all`); `run_all_mode` is true and no option changes it
  (`compiler/include/testing/testing_coordinator.hpp` 60).
- CODE. Per file the runner keeps `passed` (false at the start), `exit_code`
  (0), `error` (empty) and `duration_us` (0); per suite `test_count` (the number
  of files), `passed`, `failed`, `crashed`, `compile_ok` and `cached` (header
  82-123). No per-file "crashed" or "timed out" flag, no per-suite exit status.
  The run's `timed_out` and `skipped` totals are never assigned.

## 2. What a program writes

- CODE. Per file, a start line, then a pass line or a fail line; at the end a
  suite-end line; then the program returns 1 if a file failed, else 0
  (`testing_dispatcher_gen.cpp` 540-612, 647-652). The fail line's `exit_code`
  is the return value of the file's entry, not a process status (588-590). The
  suite-end line's `crashed` is always 0 (605); the coordinator ignores the
  suite lines (620).
- CODE. The coordinator also understands crash, timeout, skip, output and
  coverage lines (`testing_protocol.cpp` 563-670), but nothing writes them: no
  emitter exists in the generated code or the runtime. Its branches for crash
  and timeout lines are never reached by a real program.
- CODE. The in-program limit ends the process with status 99
  (`compiler/runtime/core/essential.c` 1277; 100 ms per test, G-201). An AST-path
  `@should_panic` test that does not panic ends the process with status 1 after
  its start line (`generate_entry.cpp` 636-639).
- CODE. Lines are read only after the program has ended (coordinator 497); a
  line that does not parse is skipped (559-562).

## 3. The whole-file run

CODE, coordinator 547-682. The set of resolved files starts with the files that
failed to compile (548). A pass line marks its file passed (`passed++`); a fail
line marks it failed with the line's `exit_code` (`failed++`). Then, with an
abnormal end meaning any status other than 0 (631-632):

| Status | Every file has a result | Some files have one | No file has one |
|---|---|---|---|
| 0 | the lines decide | the others keep their initial values and are in no counter (G-198) | every file passed, a started one included (G-220); with a file that failed to compile: as in the middle column |
| not 0 | the lines decide; the status is not read (G-217) | branch A | branch A |

Branch A (633-675), for each file without a result:

- Started (a start line, no result): the offender. Status 99: failed, error
  "[X002] TIMEOUT: test exceeded 10000ms limit — killed" (the runner's option,
  not the program's 100 ms, G-201). Any other status: crashed, error
  "[X003] CRASH: " plus all the program wrote on standard error, or "Process
  crashed with exit code N" if it wrote none. `exit_code` stays 0 (G-221).
  Every started file without a result is classed so, not only the first.
- Not started, run not stopping: queued to run alone (section 4).
- Not started, run stopping: "NOT RUN", failed for 99, crashed otherwise.

Further:

- CODE. The `timed_out` arm of these tests is never true: the status comes from
  `wait(100 ms)` called after `is_done()` has seen the end (497, 510), and
  `wait` sets `timed_out` only while the process runs (`testing_process.cpp`
  382-407). The per-program limit set at 358-379 (the per-test option times
  the files plus 2 s, or plus 1 s for one file; at most 60 s per file) is used
  only by the argument-free `wait()`, which the coordinator never calls (G-200).
- CODE. A passed file slower than the per-test option gets the error
  "SLOW: ..." and stays passed (684-695).

## 4. The second chance: a file run alone

- CODE. Only from branch A, for files never started, while the run is not
  stopping (658-662); at most once per run, since the one-file path never
  queues (696-785). It runs with `--test-index=N`.
- CODE, 700-785. Any pass or fail line decides and the status is then not read
  (G-217, one-file form). With no result line: a status other than 0, 99
  included, gives crashed, `exit_code` = the status, error "[X003] " plus
  standard error (768-779), the only place where a process status reaches the
  report; status 0 gives passed (780-784; G-220, one-file form). The line's
  index is not checked against the file.
- CODE. The result goes into the same slot and the counters add (700, 789);
  branch A had left those files uncounted, so nothing is counted twice.

## 5. Stopping at the first failure (the default)

- CODE. `fail_fast` is on by default (`cmd_test.hpp` 176); off with
  `--no-fail-fast` and in coverage (`cmd_test.cpp` 197). The run is set to stop
  by a fail line (587-590; one file 731-734), by crash or timeout lines (never
  written), by a one-file run with no result and a status other than 0
  (776-779), by any suite with `failed > 0` (793), and by compile errors
  (1694-1696). A crash classed in branch A does not stop it; a one-file crash
  does. The comment at 791-792 says crashes never stop the run.
- CODE. After a status-99 offender its siblings are queued (661) before 793
  stops the loop, so they never start: initial values, no counter, "Skipped".
- CODE. On stop, running programs are killed and their output is not read
  (907-911). Then every suite that compiled, has no execution time and has no
  file with a sign of execution gets its file list emptied and `test_count = 0`
  (913-930).

## 6. What leaves the runner

**The exit status of `tml test`.** CODE: 1 if `failed`, `crashed` or
`compilation_errors` is above 0, else 0 (`cmd_test.cpp` 257); 1 on an argument
error. Files counted nowhere and the stop flag do not change it. MEASURED (B1):
1 in all nine runs, from the one crash. INFERRED: it is 0 when every failure of
a run is of the G-217, G-220 or G-198 kind.

**The console summary** (`testing_reporter.cpp` 104-148). CODE: "Tests" is the
sum of `test_count`; then "Passed", "Failed", "Crashed", "Timeout" (never set);
"Skipped" = tests − passed − failed − crashed, where files counted nowhere
appear; "ABORTED" when the run stopped. The failure details (150-193) list a
file only if it is not passed and shows a sign of execution (duration, exit
code, error): files counted nowhere are never listed. MEASURED (B1): "Tests: 6,
Passed: 5, Crashed: 1"; the three false passes look like real ones.

**The JSON report** (`--output=json:<path>`, 287-333). CODE: one line per
suite: name, group, passed, failed, crashed, compile_ok, cached, compile error;
per file: name, passed, exit_code, duration_us, error if any. No `test_count`,
no process status. A file's `exit_code` is the fail line's entry value, the
status of a one-file run without a result, or 0 (G-221). Written only without
`--quiet` (`cmd_test.cpp` 208-244).

**The JUnit report** (`--output=junit:<path>`, 365-435). CODE: per suite
`tests` = `test_count`, `failures` = failed, `errors` = crashed, `skipped`
computed; the root's `skipped` is the never-set total (0). A file not passed,
with `exit_code` 0 and no error, gets no failure element (G-224); a crash with
`exit_code` 0 is written as "Test assertion failed".

## 7. The result cache

- CODE. `build/debug/cache/tests.json`, one entry per suite (coordinator
  1402-1403; fields `testing_test_cache.cpp` 441-454). `all_passed` =
  `compile_ok && failed == 0 && crashed == 0 && passed == test_count`
  (1502-1503). Written after execution by `update_cache_entries` (1539, 1712),
  whose save (1516) does not depend on `--no-cache`: the cache is always loaded
  first (1257-1282) and `--no-cache` only stops it from skipping work.
- CODE. A later run skips a suite whose entry is `all_passed`, with the same
  flag hash (coverage and files per program only, `testing_test_cache.cpp`
  745-754) and the same source hashes (493-519): it builds the result from the
  entry, with no file list and `crashed = 0`, and logs "is cached (passed,
  skipping)" (1321-1343). A new compiler hash invalidates every entry
  (1274-1280). Coverage runs re-run cached suites (1325-1329).
- CODE. A suite with a file counted nowhere is not `all_passed`: it runs again.

## 8. Other paths

- CODE. Launch failure: "[X004] Failed to launch subprocess" (446-459). A file
  that failed to compile: failed and resolved (176-187); a suite that failed to
  compile adds its `test_count` to failed (1750-1752). A suite that fails at
  link stage is split into one program per file (1636-1678).
- CODE. `--unified` (off by default, 1023-1234): one program for all files;
  pass and fail lines only; the exit status is never read and no crash is
  counted (1112-1137, 1184-1209).
- CODE. `--debug-layers` adds IR text to failing files' errors and changes no
  counter (1756-1757).

## 9. Existing tests of this code

- CODE. No test runs `execute_suites_parallel`, checks how a status or a
  missing result is classed, or checks the `all_passed` formula. In
  `compiler/tests/testing/`: `testing_coordinator_test.cpp` checks defaults and
  hand-made totals (it expects 8 files per program and 20 s where the header
  has 1 and 10; it is in the C++ test program that does not build, G-100);
  `testing_protocol_test.cpp` the line formats; `testing_dispatcher_gen_test.cpp`
  the generated text; `testing_test_cache_test.cpp` `is_cached` (107-120);
  `testing_process_test.cpp` and the uncommitted `testing_process_drain_test.cpp`
  the process layer, with exact statuses 3 and 99; the latter says it does not
  cover `execute_suites_parallel` (19-22). The burst test
  `compiler/tests/runner_output_burst/output_burst.test.tml` asserts nothing
  about classification.
- The B1 fixture (the uncommitted `testing_process_drain_test.cpp` 332-444)
  plays six roles chosen by its file name; their bytes and expected outcomes
  are in `llm-council/bench/2026-12-06-cycle6-b1-preparation.md`.

## 10. What B1 measured

MEASURED (request 061, file 25; nine valid runs, the same in O, old and W0):
`g217_ok` passed; `g217_exit3` (start and pass lines, status 3) passed, a
false pass; `retry_ok` (whole-file run: the suite start line only, so the file
never starts, status 3; alone: start and pass lines, status 0) passed;
`retry_exit3` (the same, alone status 3) passed, a false pass; `silent_exit0`
(nothing, status 0) passed with duration 0, a false pass; `unresolved_exit3`
(start line, standard error, status 3) crashed, its error exactly its bytes.
Report `exit_code` 0 for all six. One relaunch per `retry_` role in each
traced run. (Corrected at 06:58: the first version said the `retry_` roles
wrote a start line in the whole-file run; their bytes, in the preparation
record section 2, have none, which is why they are run again.)

---

## G-222 — A run stopped at the first failure saves the suites it never started as passed

- CODE. Section 5: the never-started suites get `test_count = 0`; then
  `update_cache_entries` (1712) finds `all_passed` true for them (no failure, no
  crash, 0 passed of 0 files) and saves their source hashes. The next run with
  the cache finds them "cached (passed, skipping)" and adds 0 files to "Tests".
- INFERRED. After a default `tml test` that stops at a failure, the next
  default run neither builds nor runs those suites, and says so only in that log
  line; their files leave the totals until their sources, the flags or the
  compiler change.
- NOT MEASURED.

## G-223 — A false pass is saved as passed, and later runs skip the program

- CODE. A program counted as passed through G-217 or G-220 has
  `passed == test_count` and no failure: its entry is `all_passed`
  (1502-1503), after a `--no-cache` run too (section 7). The next run with the
  cache does not start it (1321-1343).
- INFERRED. Such a false pass shows in one run at most; later runs report the
  suite as passed from the cache, with no file list.
- NOT MEASURED. In B1 each run's trial `tests.json` was removed, so no run met
  the skip.

## G-224 — The JUnit report writes a file counted nowhere as a passing test

- CODE. A file left at its initial values (G-198; section 5) has `passed`
  false, `exit_code` 0 and no error; the JUnit writer gives it a test case with
  no failure element (409-425), which JUnit readers count as passed, while the
  suite's computed `skipped` counts it.
- NOT MEASURED.

## Also seen

- CODE. `tml test --release` sets the runner's optimisation level to 3
  (`cmd_test.cpp` 203), but the flag hash leaves it out; its comment says the
  level cannot be set (`testing_test_cache.cpp` 750-751). Whether `--release`
  changes the built test programs was not read.

## What is not known

- Whether any current test program ends with 0 without writing a result line,
  the case the "no file has one" cell turns into passes: not measured. By the
  generated entry, every file in it writes a start line and a pass or fail line.
- The one-file form of G-220 and the status-99 forms of branch A and of G-221:
  read, not run through the runner.
- `--unified` and coverage runs: read only.
- How many programs were alive at once in B1, and the exact captured bytes (B1
  checked counts and FNV-1a only).
