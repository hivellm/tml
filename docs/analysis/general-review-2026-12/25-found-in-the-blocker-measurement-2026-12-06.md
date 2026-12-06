# 25 — Found in the measurement of the runner's outcome blocker

**Question this file answers:** six small fake test programs, each written to
end in a known way, were started by the real test runner (`tml test`) from its
cache folder, nine times, with the binaries of record and with both arms of
the experimental build of Cycle 5. What did the runner report, and what else
did the runs show?

**Short answer.** In every run the runner counted three programs that should
fail as passed: two that ended with status 3 after every test reported a
pass (G-217, in both its whole-file and its one-test form), and one that
reported nothing and ended with 0 (G-220). It classed the program that crashed
in the middle of a test correctly. The experimental reading rule changed none
of this. And the JSON report gives exit code 0 for every test, the crash
included (G-221, new).

**How this was done.** Request 061 of the council judge
(`llm-council/active_judge/queue/`), on the working tree of v0.3.96 with the
uncommitted runner change of Cycle 5. The fake programs are copies of the C++
fixture program `tml_process_tests.exe`, which picks its behaviour from its
own file name. The record is
`llm-council/bench/2026-12-06-cycle6-b1-results.md`; the preparation is in
`...-b1-preparation.md`. Labels: **MEASURED**, **CODE** (read in source by
the author of this file), **INFERRED**, **NOT MEASURED**.

---

## G-217 and G-220 — measured through the real runner

- MEASURED. Nine valid runs (three with the binaries of record, three with
  each arm of the experimental build); in all nine: a program that reports
  its test as passed and then ends with 3 is counted as passed with the
  event's duration; a program that reports nothing in the whole-file run,
  ends with 3, is started again alone, reports a pass and ends with 3 is
  counted as passed; a program that writes nothing and ends with 0 is
  counted as passed with duration 0. The console summary says "Passed: 5,
  Crashed: 1" of 6: these passes look like real ones.
- MEASURED. A program that starts its test, writes to standard error and
  ends with 3 is reported as a crash whose text is "[X003] CRASH: " followed
  by exactly the bytes it wrote.

**What it means.** The defects read in the code (files 23 and 24) are real
in the binaries of record; they do not come from the experimental change. By
the council's locked rule (a false pass blocks acceptance), no change to the
runner can be accepted for production while they stand, unless the
acceptance is narrowed to exclude them.

## G-221 — The report's exit code is 0 for a test that crashed

**Evidence.**

- MEASURED. The JSON report (`tml test --output=json:<path>`) gave
  `"exit_code":0` for every test in nine of nine runs, also for the three
  programs that ended with status 3, the reported crash included.
- CODE. In a whole-file run, the branch that names a started test without a
  result sets `passed` and `error` but not `exit_code`
  (`compiler/src/testing/testing_coordinator.cpp:642-657`); `exit_code` is
  set only from a fail event (`:582`) or, in a one-test run without an
  event, from the status (`:770`). The report writes the field as it is
  (`testing_reporter.cpp:314-316`).

**What it means.** A tool or person reading the report cannot tell a crash
with status 3 from one with any other status, and the field claims 0, which
reads as a normal end. Together with G-217, the report carries a program's
status for none of the three programs that ended with 3.

**Not measured.** The time-limit form of the same branch (status 99), which
by the code also leaves `exit_code` at 0.

---

## Also seen

- MEASURED. The first `tml test` of the session's measurement wrote
  `[incr] ... ir_gc=4 files/1MB`: the incremental compiler cache removed four
  files outside the test-program folder; later runs removed none. Which files
  is not known.
- MEASURED. A run of the experimental build rewrote
  `build/debug/bin/plugins/tml_compiler.dll.bhash` with the same 40 bytes.
