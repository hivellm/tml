# 22 — Found in the comparison of the runner's two reading rules

**Question this file answers:** the two candidate ways of reading a test
program's output were compared in the real runner (Cycle 5 of the council,
request 054). What did those runs turn up besides the result of the
comparison?

**Short answer.** Four things, none repaired. The new test that prints 500
lines also makes the runtime print 500 memory warnings, one per line, so half
of what it writes is not its own and its pass is not a clean pass. One run of
the original runner reported a time-limit ending for a program that had run
as long as a passing one. Both candidate rules still wait once, about 15 ms,
after starting each test program. And the runner's report shows nothing of
what a test program wrote to standard error.

**How this was done.** Request 054 of the council judge, 2026-12-06, 04:16 to
04:29, on the working tree of v0.3.96 with the experimental build of request
053: 270 runs of the real runner, each starting one test program already
built, and three direct runs of one program. The comparison itself is in
`llm-council/bench/2026-12-06-cycle5-production-results.md` and `-2`. Labels:
**MEASURED** (counted on this date), **INFERRED**, **NOT MEASURED**.

---

## G-212 — The output-burst test makes the runtime print one "INVALID FREE" warning per line

**Evidence.**

- MEASURED. The program built from
  `compiler/tests/runner_output_burst/output_burst.test.tml`, started
  directly three times: exit 0; 119,000 bytes on standard error. Of those,
  500 lines are the test's own, numbered 1000 to 1499, in order, 59,500
  bytes. The other 500 lines, 59,500 bytes, read
  `WARN [memory] INVALID FREE: <address> (not tracked — double free or foreign alloc) test=unknown`.
- MEASURED. Through the runner with the old reading rule the test ended at
  its time limit in 10 runs of 10; with each candidate rule it passed in 10
  of 10 with 119,000 bytes captured.

**What it means.** The test was written to give 59,500 bytes; it gives twice
that, and the second half comes from a defect it did not mean to exercise.
INFERRED: the text built for each line (a number turned into text and joined
to two others) is freed in a way the allocator's tracking does not know.
Under the council's rule a pass that comes with such warnings is not a clean
pass. If the warnings are repaired, the test's volume halves, to that of the
interning test, which the old rule fails in 15 to 21 runs of 30, not in all.

**Not measured.** Which call frees what. Whether other tests that log in a
loop show the same warning.

## G-213 — A time-limit ending after the length of a passing run

**Evidence.**

- MEASURED. With the original runner, 21 of 30 runs of the interning test
  were reported as ended by the time limit. In 20 the program had run 120 to
  134 ms. In one it had run 236.6 ms, as long as the 9 passing runs (209 to
  239 ms).
- MEASURED. With the experimental build and the old rule, all 15 such endings
  came after 122 to 134 ms, each with exit code 99 from the program itself.

**What it means.** INFERRED: the limit inside the program can act late, not
only at about 0.12 s. It fits the earlier observation that slow passing runs
show no limit line (file 19).

**Not measured.** The exit code of that one run: the original runner records
none. Whether the limit acted late or the report was written late.

## G-214 — Both candidate rules still wait once after each start

**Evidence.**

- MEASURED. Sleeps of the runner's loop per run of the interning test: 8 to
  16 with the old rule; 2 with the rule that skips the pause after progress
  (in 49 runs of 60; never more than 4); 1 with the rule that also waits 2 ms
  before pausing (in 51 of 60; never more than 2). The longest gap between
  two readings is still 13 to 16 ms at the median, in all three.
- MEASURED. The program's time in the runner: about 230 ms when it passes
  under the old rule; 32 ms and 21 ms at the median under the two candidates.

**What it means.** INFERRED: the pause that remains is the one taken right
after the program is started, before it has written anything; the first rule
takes one more when the output stops. It is a fixed cost for each test
program, no longer one pause for every 4 KB written.

**Not measured.** The cost over a full run with several hundred programs and
several of them alive at once.

## G-215 — The runner's report shows nothing of a test program's standard error

**Evidence.**

- MEASURED. In the 30 logs of the output-burst test none of the program's
  500 lines appears, neither when it passed nor when it ended at its time
  limit; the report of a time-limit ending is one line that says "exceeded
  10000ms" for programs that ran 0.12 to 0.24 s.

**What it means.** A test that fails at its limit leaves no trace of what it
had printed, and the number in the line is not the limit that acted (file
16, G-201). It also means the comparison could check how many bytes the
runner captured, not what they were.

**Not measured.** Whether a verbose mode prints the captured text.
