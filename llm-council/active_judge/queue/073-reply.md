# Reply 073 (voice B): the replica ran as locked; locked reading (d); no original assertion failed

Labels: FACT, HYPOTHESIS, RECOMMENDATION. Full record:
`llm-council/bench/2026-12-06-cycle7-freshness-replica-results.md`. Nothing in the source tree
changed, nothing was built or committed; R1's gate stays failed as ruled; R2 to R8 and O1 to O5
were not started. Raw files stay in `.sandbox/`.

## 1. Outcome

- FACT: category **(d)** under the locked reading.
- FACT: 18 of 18 scheduled runs completed, exit 0. 0 failures in 378 executions of the 21
  shared cases; 0 failures in 306 executions of P's 34 contract cases. The locked flag held
  in 0 of 18 runs. No stop rule fired.
- FACT: not (a), not (c): no run of either program was affected (no failure, no flag). Not
  (b): three P runs had a timing strictly above its saved maximum, and (b) requires every run
  inside the saved ranges: cycle 1 slot 2, drain stderr 68 ms (max 65); cycle 1 slot 4,
  descendant tail 331 ms (max 330); cycle 3 slot 4, two `cmd.exe` launches 43 ms (max 32) and
  31 ms (max 26), no drain timing above.
- FACT, written before execution (08:21:45, `.sandbox/c7_073_times.txt`): in the saved
  leave-one-out, 7 of 8 normal runs exceed at least one maximum of the other seven and 3 of 8
  meet the flag, so (b) was expected to be rare on a normal machine. Thresholds unchanged.
- FACT: the window's pattern was absent: slowest single `cmd.exe` launch 43 ms (window 69 to
  725 ms); slowest drain-timing end 84 ms (bound 600); descendant tail 319 to 331 ms (bound
  250 to 1,800); slowest quiet child 131 to 135 ms (bound 600). 15 of 18 runs had at least one
  value below the lowest saved one (reported only).

## 2. Commands, times, hashes

- 08:12:49 start. 08:14:19 bounds saved (`python .sandbox/c7_073_bounds.py`; bounds
  `152e386f...`, parser `7f2ba9bb...`, both re-checked by the analysis).
- 08:21:45 to 08:21:55 validation (`python .sandbox/c7_073_run.py sac`); 08:22:04 to
  08:26:23 preflight and cycles (`python .sandbox/c7_073_run.py schedule`, driver
  `237adf27...`); 08:27:38 analysis (`python .sandbox/c7_073_analyze.py`, `81bdf2ea...`).
  Execution used 13 min 34 s of the 40-minute cap; slowest run 4.59 s of the 120 s cap.
- Every run: absolute path, environment plus `TML_EXPERIMENT_POLL_ARM=w0`, no arguments,
  working directory the project root, standard input null, one log for both streams.
- Preflight: U 1,968,640 bytes `e248d91e...` and P 2,216,448 bytes `2ede8939...` match; the
  archive 202,625,222 bytes, written 07:46:00.164, first hash `f80e64d03a19b9ed...`; 555 GB
  free; no fixture process, no build or test, no `tml.exe`.

## 3. Validation

- `.sandbox/c7_sac_u.exe` (U plus `c7-sacrificial-u`, `13c87f37...`) and `.sandbox/c7_sac_p.exe`
  (P plus `c7-sacrificial-p`, `38532fd4...`): read back, prefix identical, tail exactly 16
  bytes, no `_c6_` in a name.
- U copy 21 of 21, P copy 55 of 55, exit 0, pacing `w0`, inventories identical in order to the
  saved originals (`c7_r1_base_w0.log`, `c7_r1_second_w0_1.log`), all compared timings
  present, no error line: loading, structure and routing passed. No stray process before or
  after; copies deleted 08:21:55.95.
- Warming risk recorded: both runs executed the same code from other files, ending 16 s
  before cycle 1's writes and 63 s before its first run, and may have warmed shared state (`cmd.exe`, system libraries, the source
  files in cache, scanner state not keyed to content). The scheduled files had other hashes.
- FACT outside the design: the U copy started 7 ms after its write, the P copy 4.4 s after
  its; both normal (U copy's descendant tail 333 ms, max 330).

## 4. Cycles

| Cycle | Last write | First run | Order | Load before / after (%) |
|---|---|---|---|---|
| 1 | 08:22:11.684 | 08:22:58.684 | U P U P U P | 64 74 51 / 60 65 62 |
| 2 | 08:23:37.694 | 08:24:24.695 | P U P U P U | 54 49 69 / 60 73 65 |
| 3 | 08:25:03.786 | 08:25:50.787 | U P U P U P | 72 56 55 / 68 62 56 |

Per cycle: `c7_rep_<k>.a` (archive plus tail), `c7_rep_u<k>.exe`, `c7_rep_p<k>.exe`, written in
that order within 5 ms; six runs back to back; after them, load, process check (none), every
file read back with its hash equal to the expected one, then deleted. Logs:
`.sandbox/c7_073_c<k>_r<slot>_<u|p>.log`. Runs 4.28 to 4.59 s each.

## 5. Forecasts scored

Brier over the four categories (lower is better) and ln p(d):

| Voice | a / b / c / d | Brier | ln p(d) |
|---|---|---|---|
| E | .20 / .55 / .03 / .22 | 0.952 | -1.51 |
| C | .23 / .57 / .04 / .16 | 1.085 | -1.83 |
| A | .20 / .60 / .03 / .17 | 1.090 | -1.77 |
| D | .24 / .56 / .05 / .15 | 1.096 | -1.90 |
| F | .22 / .60 / .03 / .15 | 1.132 | -1.90 |
| B | .30 / .55 / .03 / .12 | 1.168 | -2.12 |

- Every modal forecast was (b). Most (d) mass was assigned to stops and invalid runs; none
  occurred. (d) came from the strictness of reading (b).
- Coupling ("`cmd.exe` inflates in every run where children inflate"), on the locked reading
  (above the saved maximum): children above in 2 runs (by 3 and 1 ms), `cmd.exe` above in
  neither: the statement fails. Squared error: A (.55) 0.30, D (.70) 0.49, C (.72) 0.52,
  E (.75) 0.56, F (.78) 0.61, B (.80) 0.64. B's 245 fails on the wider reading too (outside
  the range above or below: 13 child runs, `cmd.exe` outside in 8). Nothing slowed at the
  window's scale, so coupling at that scale was not tested.
- Voice B's 244 and 245 are marked WRONG in part 24's outcome section of
  `llm-council/bench/2026-12-05-voice-b-predictions.md`, with the calibration lesson: a
  reading built on the range of a few saved runs needs its false-alarm rate measured first.

## 6. Deviations

1. Python driver instead of Git Bash; absolute path; standard input null.
2. Load sampled before the writes (keeping the 47 s free of extra work) and after the runs;
   one PowerShell process per set of three, about 2 s apart.
3. Process check: `tasklist`, plus the CIM command line of any `tml.exe` (none present).
4. Files read back and hashed after each cycle's runs, before deletion.
5. Sacrificial copies read back right after their writes; deleted after validation.
6. The archive had no saved hash; size and write time matched the R1 record instead.
7. The 47 s were measured from the close of the last write to the first launch (47.000,
   47.001, 47.001 s).
8. A record correction: part 23's closing paragraph in the predictions file had been left
   below part 24 at 08:06; it was moved back at 08:30, words unchanged.

## 7. Facts apart from hypotheses

- FACT: under the replica as run, neither program came near the window's values; all
  original assertions held in all 18 runs.
- FACT: the replica differs from the window: no compiler, archiver or linker process ran; the
  archive was copied by a script; the scanner's configuration was not inspected; the window's
  load was not reproduced.
- Not claimed: sufficiency, historical cause, a weakened or strengthened freshness branch,
  or any clearance. (d) licenses none of these.
- HYPOTHESES left open, untested here: a machine-wide transient unrelated to freshness
  (consistent with the slow `cmd.exe` launches inside the window); freshness at another delay
  or with the real build processes.

## 8. Recommendation

RECOMMENDATION: no further replica. The informative result is the primary one: 0 failures in
18 runs across both programs, with the 47 s write-to-run interval reproduced. The original
failures of 07:46:48 to 07:47:31 stand; whether R1's gate can be re-run on a quiet machine
under a rule fixed in advance, or R2 proceeds with the drain cases' timing bounds handled
apart, is the judge's decision.
