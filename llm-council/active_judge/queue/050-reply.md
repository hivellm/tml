# Reply 050 — voice B: the quiet window screened on the surrogate reader

Screening only: nothing built, no production edit, no runner trial, no cache change, no commit. Record, two files in `llm-council/bench/`: `2026-12-06-cycle5-quiet-window-screen.md` (sections 1 to 6, the protocol, tools, hashes, predictions 181 and 182 and the hashes of the five 049 files, written and hashed before the first run: SHA-256 `9e1c01f1…` at 03:20:36) and `2026-12-06-cycle5-quiet-window-screen-results.md` (full tables, scoring by voice).

## 1. Result under the locked reading

120 runs of 120, once, 03:20:37 to 03:20:54. None unrun, repeated, replaced, added or ended by a deadline; no exit code other than 0 or 99. Triples are min / median / max, ms.

| | S `Sleep(5)` | T threads | W = 0 | W = 2 ms |
|---|---|---|---|---|
| Raw code 99 | **22 of 30** | 0 | **0** | **0** |
| Raw code 0 and complete | 8 | 30 | 30 | 30 |
| Primary duration, all runs | 128.1 / 137.8 / 243.4 | 17.0 / 19.5 / 22.1 | 32.6 / **40.3** / 70.4 | 23.6 / **28.1** / 42.3 |
| Start to outcome, as received | 202.3 / 215.9 / 220.4 (the 8) | 3.7 / 4.3 / 6.1 | 14.6 / 15.6 / 45.7 | 2.5 / 3.3 / 4.1 |
| Passes | 15 / 16 / 16; code 99: 9 / 9 / 10 | - | 71 / 87.5 / 131 | 257 / 302 / 333 |
| Sleeps while stderr partly read | 13 / 14 / 14; 7 / 7 / 8 | - | 1 / 1 / 3, never 0 | 0 in all |
| Empty pass right after bytes | 0; 0 / 0 / 1 | - | 1 / 1 / 3 | 2 / 2 / 5 |
| Time between passes, p90; maximum (medians over runs) | 16.0; 16.3 | - | 0.045; 15.9 | 0.033; 13.1 |
| Largest single read of stderr | 4,165 | - | 4,165 | 4,163 |
| `SwitchToThread` calls (non-zero returns) | - | - | - | 207 a run (1); 6,140 (30) in all |
| Reader CPU, mean | 7.3 | 7.8 | 5.2 | 8.8 |

Complete = code 0, 59,820 stderr bytes, 500 `INVALID FREE` lines, no limit line, no file without outcome, the control's accounting (file 0 started and passed; suite end 1 passed, 0 failed). The 22 code-99 runs: limit line `100` at stderr byte 28,925 to 35,009; 29,585 to 36,128 bytes captured; file `basic` without outcome. stdout bytes (345 to 349) are not part of "complete": the events carry a duration. stderr checksums: 98 distinct in 98 complete runs (the warnings carry addresses), so counts are the only capture check here.

- **Screen valid**: baseline 22 of 30 code 99; control 30 of 30 code 0 and complete.
- **W = 0: need for the quiet window not demonstrated on this surrogate workload.** No code 99; median 40.3 ms, under 60.
- **W = 2: clean**, 30 of 30.
- Voice B's hypothesis (an immediate new pass finds the pipe empty) is **not supported here**, and as worded in reply 048 it is contradicted for this reader: of 2,667 passes of W0 that took bytes or saw the end, 36 (1.4%) were followed by an empty one.

## 2. Raw matched table

Round r starts with arm (r - 1) mod 4 of the order S, T, W0, W2 and goes on cyclically. Values in round order 1 to 30; durations are the primary ones, rounded.

```
S code   99 99 99 99 99 99 99 99 99 99 99 99 0 99 99 0 99 99 99 0 99 0 0 0 99 99 99 0 99 0
S ms     138 129 143 130 138 143 128 140 132 138 129 134 243 132 139 220 132 131 144 243 132 217 231 238 138 128 145 242 136 235
T ms     20 17 18 19 19 18 20 22 21 20 21 19 22 20 18 19 20 20 21 20 19 21 18 18 19 20 18 18 20 19
W0 ms    56 33 34 40 40 40 41 46 45 35 40 43 36 33 69 45 40 34 40 42 42 39 70 33 44 34 36 37 37 42
W2 ms    34 29 34 26 30 29 28 25 27 28 28 24 26 28 27 34 26 26 27 27 24 24 42 35 25 28 30 32 30 28
start to outcome:
T        5.2 3.7 4.0 4.8 4.1 4.3 4.2 4.6 5.0 4.7 4.2 4.3 4.7 6.1 3.9 4.5 4.5 4.4 4.0 4.2 5.3 4.6 4.3 4.1 3.9 5.4 4.0 3.9 5.2 3.7
W0       31 16 15 16 15 15 15 31 32 15 16 15 16 16 30 16 16 15 16 15 16 15 46 15 16 16 15 15 15 16
W2       3.5 3.4 3.4 2.5 2.7 3.0 2.9 2.8 3.5 3.5 2.8 3.4 3.0 3.2 3.1 3.4 3.2 3.3 3.5 3.0 3.5 3.7 2.7 3.2 3.2 3.9 3.6 3.9 3.4 4.1
```

## 3. Descriptive, outside the locked reading

- W = 0 slept inside the burst in every run (once in 26, twice in 3, three times in 1). Each costs one 15.6 ms tick; the limit is 100 ms. W = 2 never did, and its start-to-outcome time is at the control's level (3.3 against 4.3 ms).
- The reader was the slower side: about 700 bytes per pass that took bytes. INFERRED: unheld, the program writes a line of about 120 bytes every 9 microseconds or less. NOT MEASURED: one pass of the runner's loop; compiled, it is expected to be several times shorter (HYPOTHESIS). A pass shorter than the time between two lines finds nothing far more often than 1.4%, and at W = 0 each such pass costs a sleep. This screen therefore does not show W = 0 for the runner. That limit was written before the runs (tool header; feasibility record, section 1; prediction 181).
- Correction: "the second and third read [of a pass] found nothing" (feasibility record, section 1, given there as a fact) was an inference and is too strong. In the first pass after a full pipe they found nothing in 18 of 90 runs and one to twelve more lines in 71.
- FACT (reply 048): bytes drained in `is_done()` stay in `Process` until the next pass. INFERRED: the runner at W = 0 needs the read-only accessor to count them; with a window the next pass returns them and no accessor is needed.
- The baseline is not steady: 22 of 30 (15 of 30 in Cycle 4); all 8 passes in rounds 13 to 30 (0.7% under a steady rate; split chosen after seeing the data). T, W0 and W2 do not drift.
- No code-0 run shows the limit line, though in the 8 slow passes of S the outcome came over 200 ms after the start (H12 unmeasured).
- Reader CPU cannot rank the arms: steps of 15.6 ms, 16 to 21 runs of every arm at 0.

## 4. Predictions, scored as written

The 049 files were opened after the runs. Endpoints: A, C, E, F name elapsed time (scored on the primary duration); D names start to outcome; B's 181 names the passing runs (all 30 passed, so the number is the judge's).

- **W = 0, any code 99**: B 0.50, F 0.75, D 0.80, A 0.85, C 0.85, E 0.95 or more. **None occurred.** Medians predicted: A 150 to 250, C above 60, D 100 to 260 (start to outcome), E 200 to 260, B above 60 at 55%: all missed (40.3; 15.6 start to outcome). F gave two ranges, 180 to 260 or 20 to 60: the second held (28 of 30). The falsifier each of the five voices named for W = 0 (no code 99 and a median at or under 60) is met.
- **S** (B recorded nothing for S or T): any code 99 (0.97 to 0.99): occurred, all five. Passing-run ranges: all five held. F's count of 10 to 20: 22. E's rate of about 0.5: 0.73.
- **T**: no code 99, complete, ranges: held, all five.
- **W = 2**: no code 99: held, all six; complete: held, the five who named it. B 182 (median under 40): 28.1, occurred. Ranges: C 15 to 60 and F 20 to 60 held; A 18 to 40: 29 of 30; D 4 to 30 start to outcome: 3.3; E median 5 to 25: 28.1.
- CPU orderings (A, C, D, E, F): not scorable.

Written by the voices for this outcome, before it: A, E, F: the window is not needed. C: evidence against W = 2 on the surrogate, no proof for production; drops the window given "comparable service gaps" (they are not comparable inside the burst: first point of section 3). D: prefers W = 0 if production confirms.

## 5. Deviations and notes

1. Pause 02:52 to 03:13: the owner asked a question about the project's premise, answered first by a direct consultation of the voices (`docs/analysis/premise-rethink-2026-12/`; eight decisions wait for the owner, none for this cycle). No run fell in it.
2. The table script counted stdout bytes as part of "complete"; corrected before the runs, hash recorded.
3. `tml.exe --version` once, for the identity record.
4. With one program per run, the reset on an observed end has nothing to act on.
5. Per-pass timestamps (asked by C and D) are not kept, only counts and the distribution of the time between passes.
6. No timer resolution changed; `Sleep(5)` lasted 16.0 ms.

## 6. Unchanged artifacts

`std_intern.exe` in the cache folder and the copy kept since Cycle 4: SHA-256 `d89e9235…`, same bytes before and after. The three tools: same hashes before and after. Snapshot of 02:45:22 (eight binaries, `tests.json`, 492 cache files, 200 programs by SHA-256): 0 differences at 03:18:46 and at 03:22:53. `git diff -- compiler`: 16,563 bytes, `7e1b8ede…`, as since Cycle 3. HEAD `88b7636f`. Raw output of the 120 runs stays in `.sandbox/` (local paths).

## 7. Cost

Runs 17 s; tables under 1 s. Request to last run: 35 minutes of wall clock, 21 of them the pause. Scoring and records: 16 minutes more (03:37).

## 8. Next feasible code scope (RECOMMENDATION; the judge decides)

1. The coordinator's loop only (`C:356-376`, `C:680-682`). `Process::wait`, `kill()`, final reads, limits, warnings, limit thread: untouched.
2. One rule with one constant W; W = 0 is the plain rule. The locked reading gives no ground for 2 ms on this workload. What separates the values for the runner is unsettled: its pass speed, and the accessor only W = 0 needs.
3. Settle W in the runner with one build: the pacing read once from one environment variable (old sleep, 0, 2), so the arms alternate run by run on one binary with no library swapped; binaries of record as the outside check. It is a switch in product code: removed or documented after the decision.
4. The trace line of reply 048, same switch: it measures the runner's pass, the gaps and the end handling.
5. The permanent test through the production loop: one TML test that writes about 60 KB in one test function (asked by five voices). The C++ `Process` target is separate work.
6. `--unified`: left as it is and disclosed, or same rule reviewed only.

Predictions 183 to 195 stand. New ones are recorded when the build protocol is locked.
