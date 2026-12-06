# 15 — Found while recording the "before" runs of the test gate

**Question this file answers:** before the enum defect of file 11 is repaired,
the council had the test suite run on the compiler as it is committed, in
parts, so that the same runs after the repair can be compared file by file.
What did those runs turn up that is not about the enum defect?

**Short answer.** Two things that the owner should know, neither repaired.
The test runner can lose the result of a test file without saying so: a test
that prints text without ending the line makes its own result line unreadable,
the runner skips the line, counts the file as neither passed nor failed, and
still ends with exit code 0. And three tests of the test library itself do not
compile on v0.3.95, although they passed in the full run made a few hours
earlier on older sources.

**How this was done.** Requests 026 and 027 of the council judge
(`llm-council/active_judge/queue/`). The runs are recorded in
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` and
`llm-council/bench/2026-12-05-cycle3-gate-reference-B.md`: commands, compiler
identity, and the outcome of every file. Done on 2026-12-05 on v0.3.95
(sources of `55f1bd2c`, nothing uncommitted under `compiler/`, `lib/` or
`tools/`). Labels: **MEASURED** (run or counted on this date), **CODE** (read
in source by the author of this file), **INFERRED**, **HYPOTHESIS** (nobody
ran it).

---

## G-198 — A test that prints without ending the line loses its own result, and the runner says nothing

**Evidence.**

- MEASURED. Part A of the gate (350 files) ends with `Passed: 306`,
  `Failed: 31`, `Crashed: 12` and `Skipped: 1`. No option of the command
  skips a test. The runner's result cache gives the program `test_report` 9
  files, 8 passed and 0 failed, and the log has no failure entry for any of
  the nine.
- MEASURED. The group run alone with a JSON report (`--output=json:<file>`)
  gives the same 8 and 1, names `lib/test/tests/report/report_color.test.tml`
  with `"passed": false, "exit_code": 0`, and the run itself ends with exit
  code 0. The second full run of the day printed `Skipped: 1` as well.
- CODE. A test program reports each result as one line of JSON on standard
  output, with a line end after it and none before
  (`compiler/src/testing/testing_dispatcher_gen.cpp:182-218`). The runner
  reads that output line by line and skips, without a message, any line it
  cannot parse (`compiler/src/testing/testing_coordinator.cpp:399-411`).
- CODE. A test for which no result line was read gets a result only when the
  program ended abnormally, or when it printed no result line at all
  (`testing_coordinator.cpp:474-531`). When the program ends with exit code 0
  and some lines were read, such a test keeps its initial state: not passed,
  no error, counted nowhere.
- CODE. The summary's `Skipped` is not a count of skipped tests. It is the
  total minus passed, failed, crashed and timed out
  (`compiler/src/testing/testing_reporter.cpp:136-140`), and it is printed
  dimmed.
- CODE. `print_colored`, `print_green`, `print_red`, `print_yellow` and
  `print_bold` write a colour code, the text and a reset code to standard
  output, with no line end (`lib/test/src/report.tml:247-283`). The six test
  functions of `report_color.test.tml` call them.
- INFERRED. The text printed by that file stays on the line on which its
  result is then written. The line does not parse, the result is skipped, the
  program ends with exit code 0, and the file is left without a result. The
  raw output of the program was not looked at.
- CODE. A program ends with a non-zero exit code when one of its tests failed
  (`testing_dispatcher_gen.cpp:648-652`). So a failing test whose result line
  is lost this way would be reported as a crash of that file, not hidden.

**Impact.** A passing file can vanish from the counts. The only trace is a
dimmed `Skipped: N` in a summary that otherwise reads as complete, and the
run's exit code stays 0. Any test that leaves an unfinished line on standard
output is exposed, not only this one. For a comparison of two runs file by
file it means that "no failure entry" is not "passed": the gate's records
count a file as passed only when the runner's own pass count for its program
agrees.

**Not done.** Nothing was changed. Two repairs are possible and independent:
the runner can report a file without a result as a failure of the run, by
name; and the result lines can go to a channel the test's own output does not
share, or start with a line end.

**Confidence.** High for the count and for the code. Medium for the mechanism
in this file: it fits every observation, and the program's raw output was not
read.

---

## G-199 — Three tests of the test library do not compile on v0.3.95

**Evidence.**

- MEASURED. In part A of the gate, `lib/test/tests/assertions/assertions.test.tml`
  and `lib/test/tests/assertions/minimal_assert.test.tml` end with `use of
  undefined value '@assert_gt__I64'` when the generated IR is parsed, and
  `lib/test/tests/coverage/coverage.test.tml` with `use of undefined value
  '@assert_gte__I32'`. The call is emitted and the function is not.
- MEASURED. `minimal_assert.test.tml` built alone, with the same options,
  fails the same way. The failure does not depend on the other files of its
  program. The same build prints a warning that
  `@tml_N4test14assert_str_lenE_SiS` was left unresolved.
- MEASURED. All three passed in the second full run of the day (12:55 to
  14:13), which was made on sources older than v0.3.94. The two versions
  committed after it are v0.3.94 (15:41) and v0.3.95 (16:13).
- GIT. Between v0.3.94 and v0.3.95 the compiler sources differ in four files
  of the command line and in `codegen/mir_codegen.cpp`
  (`git diff --stat 72ce5a5f 55f1bd2c -- compiler/src lib`). In the header
  of the test command the change is two comment lines. The test files take
  the other generator (file 02, G-020).
- CODE. `assert_gt`, `assert_gte`, `assert_lt`, `assert_lte` and
  `assert_in_range` are generic functions, declared once in the repository
  (`lib/test/src/assertions.tml:45-77`). The three files that fail reach
  them through the root of the test library: `use test`, or
  `use test::{..., assert_gte}`. The files that pass name the module:
  `lib/test/tests/assertions/assertions_coverage.test.tml` calls
  `assertions::assert_lt` and `assertions::assert_lte`, and
  `lib/core/tests/assertions/assertions_coverage.test.tml` (part B of the
  gate) has `use test::assertions::{assert_lt, assert_lte, ...}`.
- INFERRED. v0.3.95 is not the likely origin: what it changed is not on the
  path these files take. That leaves the work on v0.3.94 done after 12:55.
- HYPOTHESIS. Two explanations stay open and neither is tested: a change of
  that work, or the choice among same-named library functions that depends
  on the order of a hash table (file 13, G-179).

**Impact.** The test library's own assertion tests are among the files that
do not compile, so nothing checks `assert_gt` and `assert_gte` through these
files. For the gate it is one more reason to compare the repaired compiler
with a run of the same sources, and never with an older run.

**Not done.** The cause is not traced. No file was changed.

**Confidence.** High for the three failures and for the one that was built
alone. The cause is unknown.

## G-200 — A test program that keeps running is not ended by the runner

Seen once, in the second pass of six groups before the enum repair (request
030 of the judge; record
`llm-council/bench/2026-12-05-cycle3-gate-reference-repeat.md`, section 4).

- MEASURED. The command ran 490 test files in 23 programs on v0.3.95. The
  last program was built at 20:11:00 and the test programs were then run. In
  three earlier runs of the same day the report follows the last build line
  by 3.7 to 11.2 seconds. This time the log has no line for 6 min 53 s.
- MEASURED. At 20:17 one test program was still running: `std_http_5.exe`,
  started at 20:11:01, with 388 s of processor time in 390 s of wall clock,
  which is one processor in full use. The runner was waiting for it.
- MEASURED. The runner has a limit of 10 seconds for a test and reports
  `TIMEOUT: test exceeded 10000ms limit — killed` when it applies it; three
  files of the same run end that way. The limit did not end this program.
- MEASURED. The process was ended by hand at 20:17:53 and the runner wrote
  its report at 20:17:54. The report has an outcome for each of the 25 files
  of the program and none with the exit code of a process ended from
  outside: three do not compile, three are crashes the test program reports
  itself (one heap corruption, two access violations) and 19 pass, the count
  the runner's result cache gives.
- INFERRED. Every test of the program had reported before the program
  stopped making progress, so it was spinning after a reported crash or
  while ending. The log does not say which.

**Impact.** A run of the suite can wait without end for one test program,
with no line in the log. A run under a bound is then cut with no report at
all, and every file of it has no outcome. An automatic run would hang.

**Not done.** The cause was not looked for: neither which test left the
program running, nor why the limit did not apply. Not reproduced: seen
once. In reference part C, an hour earlier, the same program ended by
itself.

**Added 2026-12-06.** Why the limit did not apply was read in the code: the
loop that waits for the test programs never compares the time with the limit
it computed, so only the limit inside the test program can end one (file 20,
section 5). Which test left the program running is still not known.

**Confidence.** High for what was seen. The mechanism is unknown.
