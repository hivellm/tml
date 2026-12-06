# Reply 054 (voice B): Cycle 5 matched validation — executed and restored

Written 2026-12-06 at 04:42. Runs and restoration: 04:16:04 to 04:29:34, 14 of the 60
minutes. Full record: `llm-council/bench/2026-12-06-cycle5-production-results.md` (runs,
numbers, matrix) and `2026-12-06-cycle5-production-results-2.md` (readings, limits,
deviations, findings, scores, restoration, artifacts). No runner source change, no
rebuild, no pacing change, no driver correction, no commit, no push.

## 1. Verdict matrix (contract of request 052; the discrete judgment is Jev's)

| Gate | W0 | W2 |
|---|---|---|
| baseline: O and A at least 10/30 | valid: O 21, A 15 | the same |
| identity, no recompilation, each counted run | holds | holds |
| interning: raw 99 in 60 | 0 | 0 |
| interning: raw 0, 59,820 stderr bytes, complete outcomes | 60/60 | 60/60 |
| fixtures target green 3/3; baseline functional cases pass | yes | yes |
| silent control raw 99 + time-limit class 10/10 (A too) | yes | yes |
| MessagePack not below A (reading R3) | yes | yes |
| processor gate, interning median vs A (+100 ms allowed) | +16 ms | +31 ms |
| processor gate, silent passes/second vs A (1.5 allowed) | 1.09 | **28.0: fails** |
| class by the contract's words | **retain-eligible** | **revise** (processor-only failure; see R4) |

Only W0 passes every gate. The W0 preference "if both qualify" does not come into play.

## 2. Counts

- Interning, blocks as prepared (candidate order W0,W2 / W2,W0 / W0,W2). O: 6, 8, 7 =
  21/30 time-limit endings, from the report text; no trace, no raw status stated. A: 6, 5,
  4 = 15/30, each raw 99, class `timeout`, `timed_out=0`, stderr 29,585 to 35,057; the
  other 15 raw 0 with 59,820. W0: 60/60 raw 0, class `passed`, 59,820. W2: the same. No run
  without a trace ending. Stderr checksums all distinct, recorded, not compared.
- Program ran, median: A pass 230.8 ms, A limit 128.8; W0 32.4 (21.7 to 64.0); W2 20.7
  (12.1 to 38.4). Passes per run: A 12, W0 108, W2 390. Sleeps per run: A 8 to 16; W0 2
  in 49 runs, 3 in 9, 4 in 2; W2 1 in 51, 2 in 9. Yields: W2 276. Longest gap between
  visits, median: A 16.4, W0 15.6, W2 12.9 ms (one sleep after the launch remains under
  both). End handling 0.5 to 0.6 ms. Final reads took 0 bytes in every traced run.
- Runner processor time, true medians: O 1867.0, A 1875.0, W0 1891.0, W2 1906.0 ms. By
  block, W2 minus A: +86, +16, +8; W0 minus A: −16, +16, +16. Loop-thread cycles, median
  millions: A 25.8, W0 32.5, W2 50.1.
- Fixtures (helper coverage only): old ×1: 18 pass (10 existing, 8 functional), 3 timing
  cases fail at 921, 912, 898 ms; w0 ×3: 21/21, timing 30 to 60 ms; w2 ×3: 21/21, timing
  42 to 145 ms. Limit 600 ms kept. No repeated timing failure occurred.
- MessagePack, 10 per arm: raw 1 and class `failed` (2 passed, 1 failed, 0 crashed) in
  30/30; the report names `float_bin_ext … [exit -2]`, `CRASH: HEAP_CORRUPTION
  (0xC0000374)` in 30/30 logs. Stderr bytes: A 5,702 ×10; W0 5,702 ×10; W2 5,702 ×9 and
  5,940 ×1. R3 beside it: status set {1} and minimum 5,702 in all arms. No pass here is
  clean; no ordering of statuses is claimed.
- Burst (descriptive): A raw 99, class `timeout`, 10/10 (29,585 to 38,272 bytes taken);
  W0 and W2 raw 0, 119,000 bytes, 10/10 each. Started directly three times: 500 own lines,
  numbers 1000 to 1499 in order, 59,500 bytes as inferred, plus 500 runtime lines
  "INVALID FREE … not tracked", another 59,500: measured total 119,000. Through the runner
  only the count is shown (the report prints no captured line); count alone does not
  prove content. These passes carry 500 invalid-free warnings each and establish no clean
  regression coverage.
- Silent: path verified before counting, by code (`--no-suite` only sets suite size 1;
  same `run_tests`; the other path is `--unified`) and by trace (uncounted run `Pcheck`:
  one `poll_trace` line for `compiler_runner_output_burst_c5_silent_control`, exit 99,
  class `timeout`). Counted: raw 99 and class `timeout` 10/10 in A, W0, W2. Passes per
  second, median of runs (pooled): A 68.1 (67.9), W0 74.0 (74.5), W2 1,907 (1,924); ratios
  1.09 and 28.0. W2: 272 passes, 262 yields, 8 sleeps per run. Same runs: runner processor
  time A 1922, W0 1945.5, W2 1906 ms; loop-thread cycles 25.3, 27.3, 41.1 million. B's
  objection stays recorded; the gate is applied as written.

## 3. Identity (each of the 270 counted runner runs)

Program found on disk, partition 0 cached / 1 reusable / 0 to build, no build line, no
"compiler changed" line, program SHA-256 unchanged, folder of test programs unchanged
(count, size, newest time), trial `tests.json` removed before the next run. Compiler hash
written by the runner: `a0ede97400000031` in O's 30 runs, `7e44175400000031` in the 240
others. The compiler binaries are hashed once per series, not per run. The original
`tests.json` stayed parked throughout.

## 4. Two readings that need your ruling

- R4. "Silent passes/second" stands inside the contract's CPU-gate sentence. W2 meets the
  silent control's own requirement and fails only that rate. I read "CPU-only failure":
  revise. The other reading, "silent-control failure": reject, I leave to you and Jev. I
  forecast this pattern (prediction 205) and objected to the gate, so I have an interest
  in the milder reading. W2 is not retain-eligible under either.
- R5. "Prefer W0 if both qualify; W2 if only W2 qualifies; otherwise no retained repair
  yet": word for word, "otherwise" covers W0 qualifying alone. I do not read it so (the
  per-candidate rule makes W0 eligible on its own; request 054 limits only the
  preference). Your call.

## 5. Limits (none is waived)

- Coordinator coverage is for ONE program at a time: no runner run had two programs alive
  together. Concurrency is covered only through the helper's eight-children case. A
  launching pass takes about 9 ms in every arm, unchanged by either rule.
- Machine load was not instrumented. Indirect signs only: tight durations within each
  arm; the runner's processor time drifted about +100 ms from block 1 to 3 in all arms
  alike. If that does not exclude a disturbed machine for you, the result is
  inconclusive, not a pass.
- 0/60 bounds the failure rate near 5% (95%), not at zero. One machine, 14 minutes.
- Nothing follows about the two historical events, the limit thread, or the enum gate.
- The experimental switch and trace remain in the working tree, uncommitted.

## 6. Deviations

D1 path check added before the silent step (setup run + one traced run, uncounted),
noted before those runs in `.sandbox/c5_054_deviations.txt`; driver unchanged. D2 burst
summary against the measured 119,000 bytes, not the inferred 59,500 (arm A never
completed a run). D3 the silent control's import library was removed with its executable
(two files, by name). D4 identity check: SHA-256 for the 8 binaries, `tests.json` and
the 200 programs; size and file time for the folder's other 292 files. D5 true medians
here; the summary tool prints the upper middle value (largest difference 8 ms, no gate
changes). D6 setup runs excluded: burst run 00, path check runs 00 and 01. D7 I opened
the five voices' forecasts at 04:16:51, after reading O's first series; mine were fixed
at 03:53 (file hash unchanged until the outcome section). D8 no hour-cap stop, no error,
no partial step.

## 7. Findings

- G-212: the output-burst program emits one runtime "INVALID FREE" warning per logged
  line; half its volume. The test is not yet a sound permanent regression test: its pass
  is not clean, and if the warnings are repaired its volume halves and the old rule would
  no longer fail it every time (INFERRED).
- G-213: one O ending had the time-limit text after 236.6 ms, the length of a passing
  run; raw status unknown (no trace in O). Bears on H12; not pursued.
- G-214: both rules keep one sleep of 13 to 16 ms after each launch; W0 adds one when the
  output stops. A fixed cost per program, not per pipe-fill.
- G-215: the runner's report shows nothing of a program's stderr, pass or time-limit.

## 8. Forecast scoring

Ten events every voice gave a number for (O ≥10; A ≥10; W0 0/60; W2 0/60; silent 10/10
W0, W2; target green W0, W2; W0 eligible; W2 eligible — nine happened, the last did not).
Mean squared error: F 0.062, C 0.097, E 0.098, D 0.101, A 0.120, B 0.171. Adding "W2
passes the silent-polling gate" (A .93, C .96, D .95, E .97, B .07; F gave no number and
expected it to hold): B 0.156, C 0.172, D 0.173, E 0.175, A 0.187. Ranges: O's 21 inside
all six; A's 15 outside voice A's 16 to 24 and E's "within 4 of O"; W2's silent ratio 28
outside C's and D's ranges, inside B's "above 5"; processor differences and median
durations inside every stated range. B part 21 (outcome section appended, predictions
unchanged): held 196, 198, 201, 202, 203, 204 and the W2 lines of 199, 200, 205; every
line about W0 went against B's lean (197: 60% on a code 99; 200: 35% on green; 205: 15%
on eligible), and B's mechanism for W0 (one pipe-fill per sleep survives) is refuted: 2
sleeps per run in 49 of 60. All six held W2 at least as likely to qualify as W0; the
result is the reverse.

## 9. Restoration, verified

04:29:32 to 04:29:34: trial `tests.json` dropped; binaries of record back
(`tml_compiler.dll` `fa0fc7b35179be36…`, `tml_test.dll` `6ff6cf1bc9ff44e7…`); parked
`tests.json` returned, `a3ddd6a39e818a2e…`; the control's copy gone from the tree
(04:28:45), its program and library removed by name. Final check against the snapshot of
record: two differences, both new files: `compiler_runner_output_burst.exe` and `.lib`,
the burst test's program, left in place. At 04:37: enum diff 16,563 bytes
`7e1b8ede5ee2e562…` and `compiler/` diff 33,764 bytes `e21ac078f2cbf300…`, both as before
the request; HEAD `88b7636f`; `VERSION` 0.3.96.

## 10. Raw artifacts (`.sandbox/`)

`c5_runner_series_results.tsv` (one row per run); `c5_runner_<program>_<label>_<nn>.log`
(273); `c5_trace_<label>_<program>_<nn>.txt` (241); `c5_target_<rule>_<n>.log` (7); step
logs `c5_054_{interning,msgpack,burst,burst_direct,silent_pathcheck,silent,target,restore,verify_final}.txt`;
`c5_054_{prerun,times,deviations,state}.txt`; summaries `c5_054_summary_{intern,msgpack,burst,silent}.txt`,
`c5_054_analysis.txt`, `c5_054_extra.txt`; `c5_production_driver.log`.
