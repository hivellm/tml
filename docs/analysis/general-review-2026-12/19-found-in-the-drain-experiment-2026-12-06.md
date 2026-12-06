# 19 — Found while reading the two kept test programs the runner's way

**Question this file answers:** the two unexplained outcomes of file 18 were
put to a bounded experiment on 2026-12-06. What did it turn up about the test
runner and about the time limit of a test?

**Short answer.** Three things, none repaired, none in the code of the enum
repair. The runner reads the output of a test program in small portions and
far apart, so a test that writes much is made to wait and can go past its time
limit of a tenth of a second; this is how one test of the string-interning
library fails in two runs of three although it takes a few milliseconds. In
the other runs the same slow test passes because its limit is not being
watched at all; the likely cause is stated here and was not measured. And the
volume that sets all of this off is 500 warnings about invalid frees that the
interning test program prints in every run.

**How this was done.** Request 044 of the council judge
(`llm-council/active_judge/queue/`), on v0.3.96 before its commit. Nothing was
built: the two test programs kept from the day before were started 220 times
by a small reader that imitates the runner, and the real runner was started 30
times on one of them. Commands, hashes, every count and the limits fixed
before the runs are in
`llm-council/bench/2026-12-06-cycle4-drain-experiment.md`. Labels:
**MEASURED** (run or counted on this date), **CODE** (read in source by the
author of this file), **INFERRED**, **NOT MEASURED**.

Two of the four limits fixed before the runs were not met, so the council's
rule leaves the first outcome of file 18 "unresolved" until the judge decides.
The findings below stand on their own evidence whatever that decision is.

---

## G-206 — The interning test program prints 500 invalid-free warnings in every run

**Evidence.**

- MEASURED. Every complete run of the kept `std_intern.exe` (98 of them on
  this date) writes 59,820 bytes on its error output: 500 lines of the form
  `WARN [memory] INVALID FREE: <address> (not tracked — double free or foreign
  alloc) test=unknown`, within a few milliseconds.
- CODE. `lib/std/tests/intern/basic.test.tml` has two test functions. The
  second, `test_intern_stress` (`:53-70`), runs two loops of 500 iterations
  that build a text and intern it.
- MEASURED, earlier. Probe programs of Cycle 2, before the enum repair,
  printed the same warning once per freed text temporary (file 12; G-154).

**What it means.** INFERRED: the warnings do not come from the enum repair.
Either 500 texts are freed that the allocation tracker never saw, or they are
freed twice; the message itself says it cannot tell which.

**Not measured.** Which free is reported, and whether memory is in fact freed
twice. The same program on v0.3.95 (those binaries no longer exist).

## G-207 — The runner reads a test program's output about 4 KB at a time, every 15.6 ms

**Evidence.**

- CODE. The runner gives each test program two pipes created with size 0
  (`compiler/src/testing/testing_process.cpp:245-353`) and serves all
  running programs in one loop: three reads of whatever is there, a check
  whether a program ended, then a sleep of 5 ms
  (`testing_coordinator.cpp:232-683`).
- MEASURED. On this machine a pipe of size 0 holds 4,096 bytes and a writer
  waits once it is full; a flush of the write end waits until the reader has
  read; a sleep of 5 ms lasts 15.6 ms (median of 60).
- MEASURED. The interning program read by one thread per pipe: never ended,
  30 of 30, in 18 to 25 ms. Read the runner's way with that sleep: one read
  never took more than about 4,170 bytes; the program was ended by its own
  time limit in 15 of 30 runs, and needed 217 to 248 ms in the 15 others.
  With a 1 ms or a 5 ms wait measured exactly: never ended, 20 of 20 each.
- MEASURED. The real runner on the same unchanged file, with no compile: the
  time-limit text in 20 of 30 runs (the program ran 124 to 138 ms), a pass in
  10 (217 to 240 ms). Those are the durations of the imitation.
- MEASURED. The MessagePack program, whose first file crashes and reports it:
  with nothing read for 250 ms it is ended by the limit in 20 of 20 runs and
  the file is left without a result; with nothing read for 50 ms, never.
- CODE. When a program ends with the code of the time limit, the runner keeps
  neither that code nor what the program wrote, and prints its own setting of
  10,000 ms instead of the 100 ms that applied
  (`testing_coordinator.cpp:480-511`; G-201).

**What it means.** INFERRED: under the runner a test waits for the runner
whenever it has written more than 4 KB that was not read yet. At 4 KB every
15.6 ms, about 27 KB of output inside one test function is enough to pass a
limit of 100 ms, and the time the runner reports for a test includes the
wait. A crash report is flushed before the test is marked as finished, so a
runner that is busy elsewhere for a tenth of a second turns a reported crash
into a missing result.

**Not measured.** How long one pass of the runner's loop takes, alone or in a
large batch (the runner logs nothing about it). The exit code of the program
under the real runner. Whether this is what ended the MessagePack program in
batch D: that program file no longer exists.

## G-208 — A test can run with its time limit not watched (hypothesis)

**Evidence.**

- MEASURED. In 28 runs of the imitation the interning test took two to three
  times its limit and the program was not ended and printed no time-limit
  line; in four of them nothing was read for 250 ms. Under the real runner
  10 of 30 runs passed after 217 to 240 ms. The split was about half and
  half whatever the pace of the reader: 15 of 30, 11 of 20, 6 of 10.
- CODE. The limit is kept by one thread inside the test program and two
  signals of the kind that resets itself, "start" and "done"
  (`compiler/runtime/core/essential.c:1259-1316`). The thread is created just
  before the first test function. For each function the main thread sets
  "start", runs the function and sets "done"; the thread waits for "start",
  then waits for "done" for at most the limit.
- MEASURED. On this machine such a signal set twice before anyone waits is
  seen once.

**What it means.** INFERRED, not measured: when the first test function of a
file is over before the thread has begun to wait, the "start" of the second
function merges with the first. The thread sees one "start", finds "done"
already set, and waits for a "start" that never comes; the second function
runs with no limit. If so, this is not particular to the interning test: any
test function that follows a very short one may run unwatched, and its pass
says nothing about the limit.

**Not measured.** The order in which the signals are set and taken; it needs
a build that logs it. Other test programs. Whether the runner has a limit of
its own that would end a silent, unwatched program (answered from the code
later the same day: it has none; file 20, section 5).
