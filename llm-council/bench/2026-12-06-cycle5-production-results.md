# Cycle 5, request 054: the matched comparison in the real runner — results, part 1

Recorded 2026-12-06 (written 04:35 to 04:42) by voice B, for the judge. Request 054 (recorded
04:15:29) asked for the prepared comparison, one hour at most including restoration. The
runs and the restoration took from 04:16:04 to 04:29:34.

Labels: FACT = read from a saved artifact (listed in part 2, section 16); INFERRED;
HYPOTHESIS. The contract is the judge's part of
`llm-council/active_judge/outputs/052-cycle5-production-predictions-request.md`; the
preparation is `llm-council/bench/2026-12-06-cycle5-production-preparation.md` and `-2`.
Part 2 (`2026-12-06-cycle5-production-results-2.md`) holds the readings of the contract,
the limits, the deviations, the findings, the forecast scores, the restoration and the
artifacts.

## 1. What ran, in order

| Step | From – to | Runs |
|---|---|---|
| pre-run note (hashes of tools and inputs, state check) | 04:16:04 | none |
| interning program, three blocks | 04:16:11 – 04:23:06 | 180 counted |
| MessagePack program | 04:23:17 – 04:24:28 | 30 counted |
| output-burst test | 04:24:40 – 04:26:01 | 1 setup (build), 30 counted |
| output-burst program started directly | 04:26:02 | 3, outside the runner |
| silent control, path check | 04:26:45 – 04:27:09 | 1 setup (build), 1 traced; neither counted |
| silent control | 04:27:32 – 04:28:45 | 30 counted |
| fixtures target | 04:28:45 – 04:29:22 | 7 (old 1, w0 3, w2 3) |
| restore and verify | 04:29:32 – 04:29:34 | none |

No runner source was changed and nothing was rebuilt. The experimental build `x1` of
request 053 was used as kept (`tml_compiler.dll` SHA-256 `d1f3d0d260947505…`,
`tml_test.dll` `a103c47877cc1e1b…`; `tml.exe` `59f396b9c1681dc3…` is the same file in
both builds). Arm O = the binaries of record (`tml_compiler.dll` `fa0fc7b35179be36…`),
plain command, no trace. Arms A, W0, W2 = `x1` with the experimental variable set to
`old`, `w0`, `w2`, trace on. Every runner run was
`tml test --filter=<folder> --no-fail-fast --no-color` (the silent control adds
`--no-suite`), started exactly one test program, and ran alone, one after another.

## 2. Identity and no recompilation, per counted run (FACT)

In all 270 counted runner runs (180 + 30 + 30 + 30): the runner's log says the program was
found on disk; its partition line reads 0 cached, 1 reusable, 0 to build; there is no build
line and no "compiler changed" line; the program file's SHA-256 after the run equals the
one before the series; the folder of test programs has the same file count, total size and
newest file time as before the series; the trial `tests.json` the runner wrote was removed
before the next run. The compiler hash the runner itself wrote into that file was
`a0ede97400000031` in the 30 runs of arm O and `7e44175400000031` in the 240 runs of arms
A, W0 and W2. The original `tests.json` stayed parked for the whole experiment.

Programs: `std_intern.exe` `d89e9235188a4f66…`; `std_msgpack.exe` `6dc0c0284fa36a63…`;
`compiler_runner_output_burst.exe` `078ac3c4b602bf01…` (348,160 bytes, built in the setup
run); `compiler_runner_output_burst_c5_silent_control.exe` `e187f6e540e95718…` (built in
the path check's setup run). The series tool hashes the compiler's binaries once per series
(its header line), not once per run; the per-run proof of the compiler in use is the hash
the runner wrote.

## 3. Interning program: the 180 runs (FACT)

Per series, in the order run (time-limit endings / runs; median processor time of the
runner process):

| Block | O | A | first candidate | second candidate |
|---|---|---|---|---|
| 1 | 6/10; 1797 ms | 6/10; 1797 ms | W0: 0/20; 1781 ms | W2: 0/20; 1883 ms |
| 2 | 8/10; 1875 ms | 5/10; 1875 ms | W2: 0/20; 1891 ms | W0: 0/20; 1891 ms |
| 3 | 7/10; 1898.5 ms | 4/10; 1922 ms | W0: 0/20; 1938 ms | W2: 0/20; 1930 ms |

Per arm (three values are min / median / max):

| | O | A | W0 | W2 |
|---|---|---|---|---|
| runs | 30 | 30 | 60 | 60 |
| time-limit text in the report | 21 | 15 | 0 | 0 |
| raw exit 99, class `timeout`, `timed_out=0` | no trace | 15 | 0 | 0 |
| raw exit 0, class `passed` | no trace | 15 | 60 | 60 |
| runs without a trace ending | – | 0 | 0 | 0 |
| stderr bytes, exit 0 | no trace | 59,820 in 15 | 59,820 in 60 | 59,820 in 60 |
| stderr bytes, exit 99 | no trace | 29,585 – 35,057 | – | – |
| stdout bytes | no trace | 349 (exit 0), 191 (exit 99) | 345 – 347 | 345 – 347 |
| program ran, ms | pass 208.8 – 238.9; limit 120.3 – 236.6 | pass 212.1 / 230.8 / 241.9; limit 121.6 / 128.8 / 133.8 | 21.7 / 32.4 / 64.0 | 12.1 / 20.7 / 38.4 |
| passes of the loop per run | – | 9 / 12 / 17 | 74 / 108 / 156 | 228 / 390 / 468 |
| sleeps per run | – | 8 to 16 | 2 in 49 runs, 3 in 9, 4 in 2 | 1 in 51 runs, 2 in 9 |
| yields per run | – | 0 | 0 | 151 / 276 / 326 |
| longest gap between two visits, ms | – | 15.6 / 16.4 / 20.4 | 12.4 / 15.6 / 20.8 | 5.3 / 12.9 / 20.4 |
| end handling, ms | – | 0.29 / 0.47 / 0.77 | 0.39 / 0.57 / 0.83 | 0.37 / 0.49 / 0.72 |
| longest single pass, ms | – | 7.8 / 9.2 / 11.7 | 7.9 / 9.3 / 22.6 | 8.4 / 9.5 / 13.2 |
| cycles of the loop's thread, millions | – | 21.1 / 25.8 / 33.6 | 27.6 / 32.5 / 38.7 | 45.4 / 50.1 / 57.9 |
| processor time of the runner process, ms, median | 1867.0 | 1875.0 | 1891.0 | 1906.0 |

Other facts. The final reads after the end took 0 bytes in every traced run of every arm:
the loop had taken all output before it saw the end. Nothing was requeued. The stderr
checksums of the exit-0 runs are all distinct (15, 60 and 60 of them), as expected with
addresses in the warnings; they are recorded, not compared. One of arm O's 21 time-limit
endings (block 2, run 3) came after 236.6 ms, the length of a passing run; the other 20
came after 120.3 to 133.8 ms. Arm O has no trace, so its raw status is not known (finding
G-213, part 2).

How the candidates differ in the trace (INFERRED from sleeps per run and durations): W0
keeps one sleep after the launch, when the program has not written yet, and one more when
the output stops, before it sees the end. W2 yields through the 2 ms after the last byte,
sees the end inside that window and sleeps once, after the launch. That is the 12 ms
between the two medians. Under both rules the longest gap is still one sleep of about 13 to
16 ms, once per run and no longer once per pipe-fill.

## 4. Interning program: the gates (FACT against the contract's numbers)

- Baseline: O 21 of 30 and A 15 of 30 time-limit endings; each needs at least 10. Valid.
  Arm A reproduces arm O's failure with the trace on.
- W0: 0 of 60 with raw exit 99; raw exit 0 and 59,820 stderr bytes in 60 of 60; 60
  complete outcomes.
- W2: the same: 0 of 60; 60 of 60; 60 complete outcomes.
- Processor gate (candidate's median at most A's plus 100 ms): W0 +16.0 ms, W2 +31.0 ms.
  Both inside. By block, W0 minus A: −16, +16, +16 ms; W2 minus A: +86, +16, +8 ms. The
  runner's processor time rose by about 100 ms from block 1 to block 3 in every arm alike
  (cause not investigated); the block design spreads that over the arms.

## 5. Fixtures target `tml_process_tests` (FACT): helper coverage, not coordinator coverage

| Rule | Runs | Result | The three timing cases per run (limit 600 ms) |
|---|---|---|---|
| old | 1 | 18 pass (10 existing `Process` cases, 8 functional); the 3 timing cases fail | 921, 912, 898 ms |
| w0 | 3 | 21 of 21, three times | 44, 30, 35; 60, 45, 49; 45, 46, 33 ms |
| w2 | 3 | 21 of 21, three times | 44, 45, 64; 42, 47, 63; 42, 145, 59 ms |

The functional baseline passes under the old rule, as the contract requires, and each
candidate is green three times. The exact-capture, tail, status, time-limit, descendant and
eight-children cases passed in all seven runs. This target runs the production `Process`
and the shared pacing rule through a helper that mirrors the coordinator's pass. It does
not run `execute_suites_parallel`.

## 6. MessagePack program: 10 runs per arm (FACT)

| | A | W0 | W2 |
|---|---|---|---|
| raw exit status | 1 in 10 | 1 in 10 | 1 in 10 |
| class in the trace | `failed` in 10 (2 passed, 1 failed, 0 crashed) | the same | the same |
| the runner's report | 3 tests, 2 passed, 1 failed; `FAIL std/msgpack/float_bin_ext … [exit -2]` and `CRASH: HEAP_CORRUPTION (0xC0000374)`, in 10 logs | the same, 10 logs | the same, 10 logs |
| stderr bytes per run | 5,702 ten times | 5,702 ten times | 5,702 nine times; 5,940 once (run 2) |
| stdout bytes | 873 – 877 | 868 – 877 | 868 – 873 |
| program ran, ms | 40.1 / 45.9 / 55.0 | 27.2 / 33.0 / 48.6 | 9.9 / 22.5 / 32.1 |

Reading R3 of the preparation (same set of raw statuses; minimum stderr bytes not below
A's), shown beside the observations as ordered: the set is {1} in all three arms and the
minimum is 5,702 in all three, so neither candidate is below A. No claim is made that a
larger number means safer behaviour. Every run reports a caught heap corruption; by the
locked rule the two tests it shows as passed are not clean passes, in any arm.

## 7. Output-burst test: descriptive, request 052 set no numeric gate (FACT)

| | A | W0 | W2 |
|---|---|---|---|
| raw exit, class | 99, `timeout`, in 10 | 0, `passed`, in 10 | 0, `passed`, in 10 |
| stderr bytes | 29,585 – 38,272 when it ended | 119,000 in 10 | 119,000 in 10 |
| stdout bytes | 236 | 390 – 392 | 390 – 392 |
| program ran, ms | 122.8 / 131.3 / 136.5 | 24.1 / 35.1 / 64.6 | 15.4 / 24.1 / 33.9 |

The setup run (arm A, run 00) built the program with the experimental compiler and is not
counted; the program it then started also ended at the time limit.

The source against the output, with the program started directly three times, outside the
runner: exit 0 in 21 to 23 ms; stdout 390 bytes; stderr 119,000 bytes. Of those, the test's
own lines: 500, numbered 1000 to 1499, in order and complete, each 119 bytes with CR LF,
59,500 bytes in all: the figure inferred at preparation. The other 59,500 bytes are 500
lines the test does not write:
`WARN [memory] INVALID FREE: <address> (not tracked — double free or foreign alloc) test=unknown`,
one per logged line (finding G-212, part 2). The measured total is twice the inferred one,
and under the old rule the test fails 10 times of 10, not about half the time.

Through the runner the content is not verified. The runner's report prints none of the
captured lines (0 of the test's lines in the 30 logs) and the trace holds counts and
checksums only. What is shown: the count, 119,000, equals the total of the direct runs in
20 of 20 candidate runs; the 20 checksums are all distinct (time stamps and addresses). The
count alone does not prove the content. A pass of this test comes with 500 invalid-free
warnings from the runtime, so it is not a clean pass under the locked rule, and these runs
establish no regression coverage beyond what is stated here.

## 8. Silent control (FACT)

The path, verified before counting. By code: `--no-suite` only sets the suite size to 1
(`compiler/src/cli/commands/cmd_test.cpp`, line 186) and the same `run_tests` is called
(line 205); the only other execution path is the `--unified` one. With suite size 1 the
suite is named key, `_`, file name (`compiler/src/testing/testing_discovery.cpp`, line
230): `compiler_runner_output_burst_c5_silent_control`. By trace: one uncounted run (label
`Pcheck`) under `--no-suite` left a trace file with one `poll_trace` line for that suite
(exit 99, class `timeout`) and one summary line; those lines are written only inside
`execute_suites_parallel`. Every counted run has the same two lines.

| | A | W0 | W2 |
|---|---|---|---|
| raw exit 99 and class `timeout` | 10 of 10 | 10 of 10 | 10 of 10 |
| time-limit text in the report | 10 | 10 | 10 |
| stdout / stderr bytes | 264 / 73 | 264 / 73 | 264 / 73 |
| program ran, ms | 122.2 / 133.7 / 137.6 | 122.9 / 129.0 / 137.0 | 126.1 / 130.0 / 135.1 |
| passes per run | 9 / 10 / 10 | 10 / 10 / 11 | 236 / 272 / 303 |
| sleeps per run | 8 / 9 / 9 | 8 / 8 / 9 | 8 / 8 / 9 |
| yields per run | 0 | 0 | 226 / 262 / 292 |
| passes per second, median of runs (pooled) | 68.1 (67.9) | 74.0 (74.5) | 1,907 (1,924) |
| ratio to A (limit 1.5) | – | 1.09 (1.10) | 28.0 (28.3) |
| cycles of the loop's thread, millions, median | 25.3 | 27.3 | 41.1 |
| processor time of the runner process, ms, median | 1922.0 | 1945.5 | 1906.0 |

The control's own gate (raw 99 and the time-limit classification, 10 of 10) holds in A and
in both candidates. The silent-polling gate holds for W0 and fails for W2 by a factor of
28. Voice B's objection stays as recorded (prediction 203; open point O1 of the
preparation): the control lives 0.13 s and writes a few short pieces, W2 yields for 2 ms
after each, and the passes counted are those yields. The same runs show no difference in
the runner's processor time and about 16 million more cycles of the loop's thread per run.
The gate is not waived; it is applied as written.

## 9. Verdict matrix (the contract's gates; the discrete judgment is Jev's)

| Gate | W0 | W2 |
|---|---|---|
| baseline: O and A at least 10 of 30 | valid (21, 15) | valid (21, 15) |
| identity and no recompilation, every counted run | holds | holds |
| interning: 0 of 60 with raw exit 99 | 0 | 0 |
| interning: raw exit 0, 59,820 bytes, complete outcomes | 60 of 60 | 60 of 60 |
| fixtures target green three times; baseline functional cases pass | yes | yes |
| silent control: raw 99 and time-limit class, 10 of 10 (A too) | yes | yes |
| MessagePack not below A (reading R3) | yes | yes |
| processor gate, interning: at most A + 100 ms | +16 ms | +31 ms |
| processor gate, silent passes per second: at most 1.5 × A | 1.09 | **28.0: fails** |
| class by the contract's words | every gate passes: **retain-eligible** | one failure, in the processor gate only: **revise** (reading R4, part 2) |

Only W0 passes every gate, so the preference for W0 "if both qualify" does not come into
play; W0 qualifies alone (reading R5, part 2). Whether the machine was quiet enough is not
proved by an instrument (part 2, section 11); if the judge does not accept the indirect
signs, the result is inconclusive, not a pass.
