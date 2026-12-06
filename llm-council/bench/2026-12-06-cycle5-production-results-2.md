# Cycle 5, request 054: the matched comparison in the real runner — results, part 2

Recorded 2026-12-06 (written 04:35 to 04:42) by voice B, for the judge. Part 1
(`2026-12-06-cycle5-production-results.md`) holds the runs, the numbers and the verdict
matrix (sections 1 to 9). Labels as there: FACT, INFERRED, HYPOTHESIS.

## 10. Readings of the contract used in the matrix, for the judge to confirm or overrule

R4. The contract puts "silent passes/second <= 1.5 times A" inside its sentence on the
"CPU gate". Among the reasons for *revise* it names a "CPU-only failure", and among the
reasons for *reject* a "silent-control failure". W2 meets the silent control's own
requirement (raw 99 and the time-limit classification, 10 of 10) and fails only the
passes-per-second limit, with every other gate passed. Voice B reads that as a
processor-only failure: *revise*. The other reading, that any failure measured on the
silent control is a "silent-control failure" and so *reject*, is not adopted here and is
left to the judge and to Jev. Voice B forecast this pattern before the runs (prediction
205) and objected to the gate (O1), so it has an interest in the milder reading. Under
either reading W2 is not retain-eligible.

R5. "Prefer W0 if both qualify; W2 if only W2 qualifies; otherwise no retained repair
yet." Word for word, "otherwise" also covers what was found, W0 qualifying alone. Voice B
does not read it so: the per-candidate rule makes W0 retain-eligible on its own account,
and request 054 says the *preference* applies only if both qualify, not that eligibility
does. The matrix reports W0 as retain-eligible and leaves the choice to Jev.

R6. "Complete outcomes" is taken as: one trace line with a raw status for each of the 60
runs, and the runner's own report of one test, one passed. Held in 60 of 60 for both.

What a revision of W2 could be is not proposed here; request 054 asked for the comparison
only.

## 11. What these runs do not show

- **Coordinator coverage is for one program at a time.** Every runner run started one test
  program; in no run were two programs alive in the coordinator together. Concurrency is
  covered only through the helper (the eight-children case). A pass that launches a program
  takes about 9 ms (the longest single pass, in every arm), and neither rule changes that:
  with many programs running, a launch still leaves every other program's pipes unread for
  that long. (FACT for the 9 ms; the effect under concurrency is INFERRED, not measured.)
- **Machine load was not instrumented.** There are indirect signs only: within each arm the
  durations are tight, and the one drift seen (the runner's processor time, about +100 ms
  from block 1 to block 3) is the same in every arm. Other sessions may have been active
  on the machine; the artifacts cannot exclude it.
- **Helper against coordinator.** The fixtures target proves the pacing rule with `Process`
  in a mirror of the loop. The coordinator itself is covered by the 270 runner runs, on
  four programs.
- **Not shown and not claimed:** anything about the two historical gate events, about the
  correctness of the in-program limit thread, or about the enum gate. In every traced
  time-limit ending the program's own limit ended it (raw 99, `timed_out=0`).
- **Size.** One machine, 14 minutes, the counts as stated. 0 of 60 bounds each candidate's
  failure rate on this program at about 5% (95%, rule of three); it does not show zero.
- **The content of captured output** is not checked by the runner runs, only its length
  (part 1, section 7).
- The experimental switch and the trace are still in the working tree, uncommitted, and are
  not a permanent feature. With the binaries of record in place the old rule is what runs.

## 12. Deviations and limits of the proof

- D1. A path check was added before the silent step (one setup run that built the control,
  one traced run, label `Pcheck`), because request 054 asks for the trace-side proof
  before counting and the prepared step went from setup straight into counted runs. The
  driver was not changed. Noted in `.sandbox/c5_054_deviations.txt` at 04:26, before the
  runs it concerns.
- D2. The burst summary was computed against 119,000 stderr bytes, the total measured in
  the direct runs, not against the 59,500 inferred at preparation (arm A never completed a
  run, so the plan to take the total from arm A could not be followed).
- D3. The silent control left two files in the folder of test programs: its program and an
  import library of the same name. Both were removed by name. The request named the
  executable only.
- D4. The identity check compares SHA-256 for the eight binaries, for `tests.json` and for
  the 200 test programs; for the other 292 files of that folder it compares size and file
  time. The same as at request 053.
- D5. Medians in this record are true medians. The summary tool prints the upper middle
  value for an even count; the largest difference is 8 ms and no gate changes.
- D6. Setup runs excluded and identified: run 00 of the burst (build), run 00 and run 01 of
  the path check. Both programs were built by the experimental compiler under the old
  rule.
- D7. No correction of the driver or of the series tool was needed: both have the hashes of
  the pre-run note. Four read-only scripts were written after the runs to compute numbers
  and to look into logs.
- D8. Voice B opened the five voices' forecast files at 04:16:51, after reading the first
  series' result (O1). Its own forecasts were fixed at 03:53; the predictions file kept
  its hash until the outcome section was appended.
- D9. Arm O has no trace by design: its 21 endings are counted from the report's text, and
  no raw status is stated for them.

## 13. Findings

- **G-212 (FACT).** The output-burst test's program writes 500 lines it was not written to
  write: one runtime warning, "INVALID FREE … not tracked — double free or foreign alloc",
  per logged line; 59,500 bytes, as many as its own lines. Where the invalid free comes
  from is not investigated (HYPOTHESIS: the text built for each line; this cycle allows no
  library repair). Consequences: the test's volume is half runtime warnings; its pass is
  not a clean pass; under the old rule it fails every time, not about half; and if the
  warnings are repaired later its volume drops to that of the interning program, which
  fails 15 to 21 times of 30 under the old rule, not always (INFERRED). The test as written
  is therefore not yet a sound permanent regression test, whichever rule is kept.
- **G-213 (FACT).** One ending of arm O carried the time-limit text after 236.6 ms, the
  length of a passing run (block 2, run 3; report: 1 test, 0 passed, `[X002]`). All 15
  traced code-99 endings of arm A came after 121.6 to 133.8 ms. With no trace in arm O the
  raw status is unknown. It bears on H12 (when the in-program limit acts) and is not
  pursued here.
- **G-214 (FACT for the numbers, INFERRED for the cost).** Neither rule removes the wait
  after a launch: one sleep of about 13 to 16 ms before the first read, in both. W0 adds
  one more when the output stops. The medians are 32.4 ms (W0) and 20.7 ms (W2) for the
  interning program, and 35.1 and 24.1 ms for the burst program, which takes 21 to 23 ms
  when started directly. It is a fixed cost per program, not per pipe-fill.
- **G-215 (FACT).** In these runs the runner's report shows nothing of what a test program
  wrote to stderr, for a pass and for a time-limit ending alike; the report of a time-limit
  ending says "exceeded 10000ms" for programs that ran 0.12 to 0.24 s (the known wrong
  number in that text).

## 14. Forecast scores

**Voice B, part 21** (the outcome section is appended to
`llm-council/bench/2026-12-05-voice-b-predictions.md`; the predictions are unchanged).
Held: 196 (O 21 and A 15, both inside 13 to 24); 198 (W2 0 of 60; median 20.7 ms; gap under
20 ms in 58 of 60); 199 for W2 and for both byte rules; 200 for the old rule and for W2;
201; 202 (W2 minus A = +31 ms, inside 5 to 40); 203 (W0 inside, W2 outside by a factor
above 5: 28); 204; 205 for W2 (not eligible; the processor-only pattern). Against voice
B's lean, every time about W0: 197 (60% on at least one code 99: 0 of 60; "8 or more
sleeps per run in half of the runs": in none); 199 (38% on all 60 complete: all 60 were);
200 (35% on green three times: green three times, and 256 KiB took 30 to 60 ms, not about
1 s); 205 (15% on retain-eligible: every gate passed; "inconclusive, 27%": baseline and
identity held). Voice B's mechanism for W0, that one pipe-fill per sleep would survive in
the compiled loop, is refuted: 2 sleeps per run in 49 of 60 runs, at most 4.

**The six voices on the ten events each gave a number for** (O at least 10; A at least 10;
W0 0 of 60; W2 0 of 60; silent control 10 of 10 for W0 and for W2; target green three times
for W0 and for W2; W0 retain-eligible; W2 retain-eligible; outcomes: nine yes, the last
no). Mean squared error, lower is better:

| Voice | F | C | E | D | A | B |
|---|---|---|---|---|---|---|
| ten events | 0.062 | 0.097 | 0.098 | 0.101 | 0.120 | 0.171 |
| eleven, with "W2 passes the silent-polling gate" (it did not) | no number given | 0.172 | 0.175 | 0.173 | 0.187 | 0.156 |

Probabilities used, in the order of the list. A: .93 .90 .50 .85 .90 .90 .70 .92 .25 .48;
C: .95 .93 .65 .92 .98 .98 .80 .94 .48 .72; D: .95 .93 .60 .90 .98 .98 .80 .93 .40 .65;
E: .93 .93 .55 .90 .97 .97 .85 .90 .35 .55; F: .88 .82 .78 .90 .99 .99 .93 .95 .52 .53;
B: .85 .82 .40 .92 .82 .82 .35 .72 .15 .06. On the silent-polling gate for W2: A .93,
C .96, D .95, E .97, B .07; F gave no probability and expected the rate "no more than A".

Ranges. O's count, 21: inside all six. A's count, 15: inside C, D, F and B; outside voice
A's 16 to 24 and E's "within 4 of O". Processor difference to A, +16 and +31 ms: inside
every stated range (C, D, F; B for W2). Silent ratio for W2, 28: outside C's 0.90 to 1.20
and D's 0.90 to 1.35; inside B's "above 5". For W0, 1.09: inside C's and D's. Median
duration, 32.4 and 20.7 ms: inside A's and C's ranges. D's largest timing-fixture
duration: 60 ms for W0 (40 to 650) and 145 ms for W2 (20 to 250), both inside.

In one sentence: all six voices held W2 at least as likely to qualify as W0, and the
result is the reverse; the reason, the silent-polling gate, was priced by voice B alone,
and voice B was the most wrong about W0 itself. Voice F was closest on W0.

## 15. Restoration (FACT)

- 04:28:45: the copy of the silent control was removed from the tree by the driver;
  `compiler/tests/runner_output_burst/` holds `output_burst.test.tml` only.
- 04:29:32 to 04:29:33: the trial `tests.json` dropped; the two binaries that differ put
  back from the kept originals (`tml_compiler.dll` `fa0fc7b35179be36…`, `tml_test.dll`
  `6ff6cf1bc9ff44e7…`); the parked `tests.json` returned, SHA-256 `a3ddd6a39e818a2e…`,
  2,470,888 bytes.
- 04:29:34: the silent control's program and import library removed by name. Final check
  against the snapshot of the binaries of record: two differences, both files that exist
  only now: `compiler_runner_output_burst.exe` (348,160 bytes) and its `.lib` (67,424
  bytes), the output-burst test's program from the setup run. Everything else equals the
  snapshot.
- 04:37: `git diff` of the two enum files is 16,563 bytes, SHA-256 `7e1b8ede5ee2e562…`,
  and of `compiler/` 33,764 bytes, `e21ac078f2cbf300…`: both as before the request. HEAD is
  `88b7636f`; no commit, no push, no build. `VERSION` is 0.3.96.
- Left in place on purpose: the output-burst program above (the restored `tests.json`
  does not list it), and all scratch artifacts.

## 16. Artifacts (scratch, under `.sandbox/`, not tracked)

- Notes and step logs: `c5_054_prerun.txt`, `c5_054_times.txt`, `c5_054_deviations.txt`,
  `c5_054_interning.txt`, `c5_054_msgpack.txt`, `c5_054_burst.txt`,
  `c5_054_burst_direct.txt`, `c5_054_silent_pathcheck.txt`, `c5_054_silent.txt`,
  `c5_054_target.txt`, `c5_054_restore.txt`, `c5_054_verify_final.txt`,
  `c5_054_state.txt`, `c5_production_driver.log`.
- One row per runner run: `c5_runner_series_results.tsv` (271 rows of this request and one
  of request 053).
- Per run: 270 counted runner logs `c5_runner_<program>_<label>_<nn>.log` and 3 setup or
  check logs; 241 trace files `c5_trace_<label>_<program>_<nn>.txt`; 7 fixtures logs
  `c5_target_<rule>_<n>.log`.
- Summaries: `c5_054_summary_intern.txt`, `c5_054_summary_msgpack.txt`,
  `c5_054_summary_burst.txt`, `c5_054_summary_silent.txt`, `c5_054_analysis.txt`,
  `c5_054_extra.txt`, `c5_054_logpeek.txt`, `c5_054_forecast_lines.txt`.
- Tools: `c5_production_driver.py`, `c5_runner_series.py`, `c5_identity.py`,
  `c5_trace_summary.py`, `c5_burst_direct.py` (hashes in the pre-run note and in
  `c5_054_state.txt`); read-only scripts `c5_054_analysis.py`, `c5_054_extra.py`,
  `c5_054_logpeek.py`, `c5_054_forecast_lines.py`, `c5_054_state.py`.
- Raw logs hold local paths; nothing from them is copied here beyond the lines quoted.
