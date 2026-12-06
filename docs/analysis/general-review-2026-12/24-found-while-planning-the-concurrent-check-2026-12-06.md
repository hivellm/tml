# 24 — Found while planning the check with several programs at once

**Question this file answers:** before the retained way of reading a test
program's output is checked with several programs alive at once (Cycle 6 of
the council), the runner's code was read against the proposals of the
council's voices. What did that reading turn up besides the plan?

**Short answer.** Three things, none repaired. A test program that writes no
result and ends with status 0 is counted as passing every test. When several
programs start in one pass, the first ones are not read until all have
started. And the runner's last read of an ended program can wait forever when
a process the program left behind writes to standard error.

**How this was done.** Request 058 of the council judge
(`llm-council/active_judge/queue/`), on the working tree of v0.3.96 with the
uncommitted runner change of Cycle 5. Nothing was built or run. The review is
in `llm-council/bench/2026-12-06-cycle6-feasibility.md`. Labels: **MEASURED**
(computed or counted), **CODE** (read in source by the author of this file),
**INFERRED**, **NOT MEASURED**.

---

## G-218 — The runner's last read waits for standard output before it reads standard error

**Evidence.**

- CODE. When `Process::is_done()` sees that a program has ended, it reads
  the rest of standard output until the pipe reports its end, and only then
  the rest of standard error
  (`compiler/src/testing/testing_process.cpp:374-377`). The read used there
  returns only when every holder of the pipe's write end has closed it
  (`:220-231`).
- CODE. One loop in one thread serves every running program, and it calls
  `is_done()` inside that loop (`testing_coordinator.cpp:341-892`, call at
  `:497`).
- CODE (G-210, file 21). A process a test program started and left behind
  keeps the write ends it inherited; the runner does not end it.

**What it means.** G-210 noted that the last read waits for such a process.
INFERRED, in addition: while it waits, no other program is read, so their
pipes fill, their tests block, and their time limits end them: failures in
programs that did nothing wrong. If the left-behind process writes more than
a pipe holds (4,096 bytes) to standard error while the runner waits for
standard output to close, each waits for the other. The runner applies no
deadline of its own (G-200), so the run does not end.

**Not measured.** Whether any test in the tree leaves a process behind.
Whether this explains the program of `std/http` that kept a run going for
seven minutes (G-200).

## G-219 — Programs started in one pass are not read until the last has started

**Evidence.**

- CODE. Each pass first starts programs while fewer than the maximum run and
  work remains (`testing_coordinator.cpp:344-461`); no pipe is read in that
  loop. Reading starts after it (`:472`). The maximum is 8 (G-216).
- CODE. Each start also lists the folders under `lib/` to build the
  program's search path (`:400-411`).
- MEASURED (Cycle 5, one program per run): a start took 9.2 to 9.5 ms at
  the median and 22.6 ms at most (file 23, section 3).

**What it means.** INFERRED: in a pass that starts eight programs, the first
is not read until about seven more starts have passed, some 65 ms, under any
pacing rule. A test program that writes more than 4,096 bytes in that time
waits, and a test with the usual limit of 100 ms loses most of its time. A
full run starts eight programs in its first pass and one per freed place
afterwards.

**Not measured.** How long a start takes when eight programs start
together. Whether any outcome of the gate runs came from a first pass.

## G-220 — A test program that reports nothing and ends with status 0 passes every test

**Evidence.**

- CODE. Whole-file runs: `} else if (resolved_indices.empty()) { // exit 0 but
  no events at all — treat all tests as passed`
  (`testing_coordinator.cpp:676-681`). One test per program: `// exit 0 but no
  events — treat as pass (shouldn't happen normally)` (`:780-784`).
- CODE. The duration of a test is taken only from its result event
  (`:566-575`, `:719-723`); a test passed by these branches keeps duration 0.

**What it means.** A missing outcome becomes a pass, against the rule the
council locked ("a missing outcome is never a pass"). If the runner lost a
program's whole standard output, the outcomes would not show it; only a
check of the captured bytes would. INFERRED: a program that is not a test
program of TML at all, for example a copy of the C++ fixture program started
with `--run-all`, is counted as passing when it ends with 0. The same
branches leave tests counted nowhere when some but not all have reported and
the status is 0 (the shape of G-198).

**Not measured.** Whether any kept run took these branches; a pass with
duration 0 in a report would show it.

---

## Answered from earlier files

- G-215 (file 22) left open whether a verbose mode prints the captured text.
  CODE: in the runner, `--verbose` reaches only the compile settings
  (`testing_coordinator.cpp:1033`, `:1549`); no code prints a program's
  captured output. The report keeps a program's standard error only when a
  test has no result and the status is not 0: in a whole-file run, for a
  started test and a status other than 99 (`:634-656`); in a one-test run,
  for any such status, 99 included, which is then reported as a crash and
  not as a time-limit ending (`:768-779`).
