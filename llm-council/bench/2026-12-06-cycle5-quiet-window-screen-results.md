# Cycle 5: the quiet window screened on the surrogate reader (request 050) — results

Voice B, 2026-12-06. Sections 8 to 14 of the record of request 050. Sections 1 to 7 (the
identity, the commands, the reader, what is recorded, the locked reading, the predictions on
record, the runs and the identity after) are in
`llm-council/bench/2026-12-06-cycle5-quiet-window-screen.md`, whose sections 1 to 6 were
written and hashed before the first run. Everything below was written after the runs. The
record is in two files so that each stays under the 24,000 characters the judge reads.

## 8. Results

Triples are minimum / median / maximum. Times are in milliseconds.

**Table 1, by arm.**

| | S, `Sleep(5)` | T, threads | W = 0 | W = 2 ms |
|---|---|---|---|---|
| Runs | 30 | 30 | 30 | 30 |
| Raw exit code 0 | 8 | 30 | 30 | 30 |
| Raw exit code 99 | **22** | 0 | **0** | **0** |
| Other code, ended by a deadline, no result | 0 | 0 | 0 | 0 |
| Complete (section 5) | 8 of the 8 with code 0 | 30 | 30 | 30 |
| Primary duration, all runs | 128.1 / 137.8 / 243.4 | 17.0 / 19.5 / 22.1 | 32.6 / **40.3** / 70.4 | 23.6 / **28.1** / 42.3 |
| Primary duration, code 0 | 216.8 / 236.7 / 243.4 | the same | the same | the same |
| Primary duration, code 99 | 128.1 / 134.9 / 145.1 | | | |
| Start event received at | 14.3 / 19.5 / 27.1 | 11.9 / 13.1 / 15.6 | 13.4 / 24.0 / 38.7 | 18.6 / 22.7 / 29.7 |
| Outcome event received at | 216.8 / 232.9 / 242.8 | 15.7 / 17.7 / 20.2 | 32.6 / 40.3 / 70.3 | 22.1 / 26.2 / 32.9 |
| Start to outcome, as received | 202.3 / 215.9 / 220.4 | 3.7 / 4.3 / 6.1 | 14.6 / 15.6 / 45.7 | 2.5 / 3.3 / 4.1 |
| stderr bytes, code 0 | 59,820 in all | 59,820 in all | 59,820 in all | 59,820 in all |
| `INVALID FREE` lines, code 0 | 500 in all | 500 in all | 500 in all | 500 in all |
| stderr bytes, code 99 | 29,585 / 31,071 / 36,128 | | | |
| `INVALID FREE` lines, code 99 | 248 / 260 / 303 | | | |
| The program's limit line | `100` in the 22, at byte 28,925 / 30,270 / 35,009; in no run with code 0 | none | none | none |
| Files started without outcome | `basic` in the 22 | none | none | none |
| End-of-suite counts, code 0 | 1 passed, 0 failed | the same | the same | the same |
| stdout bytes | 349 (code 0), 191 (code 99) | 345 | 345 in 8, 347 in 22 | 345 in 4, 347 in 26 |
| Passes | 15 / 16 / 16 (code 0); 9 / 9 / 10 (code 99) | | 71 / 87.5 / 131 | 257 / 302 / 333 |
| Sleeps | 14 / 15 / 15; 8 / 8 / 9 | | 2 / 2 / 4 | 1 / 1 / 2 |
| Sleeps while stderr was partly read | 13 / 14 / 14; 7 / 7 / 8 | | 1 / 1 / 3, **never 0** | **0 in all** |
| `SwitchToThread` calls (returned non-zero) | | | | 177 / 207 / 230 (0 / 1 / 3) |
| Empty pass right after a pass with bytes | 0 / 0 / 0; 0 / 0 / 1 | | 1 / 1 / 3 | 2 / 2 / 5 |
| Largest single read of stderr | 4,163 / 4,165 / 4,165 | | 4,163 / 4,163 / 4,165 | 4,163 in all |
| Largest single read of stdout | 191 | | 191 | 191 |
| Time between passes, 90th percentile | 15.983 / 16.042 / 16.247 | | 0.030 / 0.045 / 0.148 | 0.027 / 0.033 / 0.039 |
| Time between passes, 99th percentile | 16.019 / 16.331 / 18.951 | | 11.504 / 13.742 / 20.072 | 0.058 / 0.114 / 0.184 |
| Time between passes, maximum | 16.019 / 16.331 / 18.951 | | 12.090 / 15.865 / 20.496 | 9.185 / 13.075 / 20.175 |
| Passes more than 1 ms apart | 14 / 15 / 15 | | 2 / 2 / 4 | 1 / 1 / 2 |
| Reader's processor time, values seen | 0 in 19, 15.6 in 10, 62.5 in 1 | 0 in 19, 15.6 in 7, 31.2 in 4 | 0 in 21, 15.6 in 8, 31.2 in 1 | 0 in 16, 15.6 in 11, 31.2 in 3 |
| Reader's processor time, mean | 7.3 | 7.8 | 5.2 | 8.8 |
| Distinct SHA-256 among runs with code 0: stdout, stderr | 8, 8 | 4, 30 | 16, 30 | 12, 30 |

The time-between-passes rows for S are those of its runs with code 0; for code 99 the
maximum was 15.866 / 16.221 / 19.830. The stderr of two complete runs never had the same
checksum (98 distinct among 98): the warnings carry addresses. Equal counts are therefore the
only capture check this program allows.

**Table 2, by round, in the order run.** Each cell: raw exit code / primary duration / start
to outcome as received.

| Round | Order run | S | T | W0 | W2 |
|---:|---|---|---|---|---|
| 1 | S T W0 W2 | 99 / 137.6 / - | 0 / 19.6 / 5.2 | 0 / 56.2 / 31.0 | 0 / 33.7 / 3.5 |
| 2 | T W0 W2 S | 99 / 128.6 / - | 0 / 17.0 / 3.7 | 0 / 32.7 / 15.5 | 0 / 29.1 / 3.4 |
| 3 | W0 W2 S T | 99 / 142.8 / - | 0 / 18.4 / 4.0 | 0 / 34.2 / 14.6 | 0 / 34.0 / 3.4 |
| 4 | W2 S T W0 | 99 / 130.3 / - | 0 / 19.2 / 4.8 | 0 / 39.8 / 15.6 | 0 / 25.6 / 2.5 |
| 5 | S T W0 W2 | 99 / 137.6 / - | 0 / 18.8 / 4.1 | 0 / 40.5 / 15.4 | 0 / 30.5 / 2.7 |
| 6 | T W0 W2 S | 99 / 142.6 / - | 0 / 18.3 / 4.3 | 0 / 40.3 / 15.1 | 0 / 28.6 / 3.0 |
| 7 | W0 W2 S T | 99 / 128.4 / - | 0 / 19.9 / 4.2 | 0 / 41.3 / 15.0 | 0 / 28.5 / 2.9 |
| 8 | W2 S T W0 | 99 / 140.4 / - | 0 / 22.1 / 4.6 | 0 / 46.2 / 31.0 | 0 / 24.7 / 2.8 |
| 9 | S T W0 W2 | 99 / 132.0 / - | 0 / 20.7 / 5.0 | 0 / 44.9 / 31.5 | 0 / 26.9 / 3.5 |
| 10 | T W0 W2 S | 99 / 138.0 / - | 0 / 20.2 / 4.7 | 0 / 34.9 / 15.2 | 0 / 28.2 / 3.5 |
| 11 | W0 W2 S T | 99 / 129.1 / - | 0 / 20.7 / 4.2 | 0 / 40.4 / 15.9 | 0 / 28.3 / 2.8 |
| 12 | W2 S T W0 | 99 / 134.2 / - | 0 / 18.6 / 4.3 | 0 / 43.0 / 15.1 | 0 / 23.6 / 3.4 |
| 13 | S T W0 W2 | 0 / 242.8 / 220.4 | 0 / 22.0 / 4.7 | 0 / 35.5 / 15.6 | 0 / 25.8 / 3.0 |
| 14 | T W0 W2 S | 99 / 132.4 / - | 0 / 19.7 / 6.1 | 0 / 32.6 / 15.6 | 0 / 28.0 / 3.2 |
| 15 | W0 W2 S T | 99 / 139.1 / - | 0 / 18.4 / 3.9 | 0 / 69.1 / 30.4 | 0 / 27.2 / 3.1 |
| 16 | W2 S T W0 | 0 / 220.0 / 202.3 | 0 / 19.3 / 4.5 | 0 / 45.0 / 16.0 | 0 / 33.8 / 3.4 |
| 17 | S T W0 W2 | 99 / 132.4 / - | 0 / 19.6 / 4.5 | 0 / 40.5 / 16.0 | 0 / 26.3 / 3.2 |
| 18 | T W0 W2 S | 99 / 131.1 / - | 0 / 19.7 / 4.4 | 0 / 34.0 / 14.8 | 0 / 25.8 / 3.3 |
| 19 | W0 W2 S T | 99 / 143.9 / - | 0 / 21.4 / 4.0 | 0 / 39.5 / 15.7 | 0 / 27.2 / 3.5 |
| 20 | W2 S T W0 | 0 / 243.4 / 204.1 | 0 / 20.3 / 4.2 | 0 / 42.3 / 14.9 | 0 / 26.7 / 3.0 |
| 21 | S T W0 W2 | 99 / 131.7 / - | 0 / 19.3 / 5.3 | 0 / 41.7 / 15.5 | 0 / 24.0 / 3.5 |
| 22 | T W0 W2 S | 0 / 216.8 / 202.3 | 0 / 20.7 / 4.6 | 0 / 38.8 / 15.4 | 0 / 24.3 / 3.7 |
| 23 | W0 W2 S T | 0 / 230.6 / 215.8 | 0 / 17.9 / 4.3 | 0 / 70.4 / 45.7 | 0 / 42.3 / 2.7 |
| 24 | W2 S T W0 | 0 / 238.0 / 217.1 | 0 / 17.7 / 4.1 | 0 / 32.9 / 14.9 | 0 / 34.8 / 3.2 |
| 25 | S T W0 W2 | 99 / 137.5 / - | 0 / 19.1 / 3.9 | 0 / 43.7 / 16.0 | 0 / 25.3 / 3.2 |
| 26 | T W0 W2 S | 99 / 128.1 / - | 0 / 20.5 / 5.4 | 0 / 34.0 / 15.6 | 0 / 28.4 / 3.9 |
| 27 | W0 W2 S T | 99 / 145.1 / - | 0 / 18.3 / 4.0 | 0 / 36.2 / 15.0 | 0 / 30.0 / 3.6 |
| 28 | W2 S T W0 | 0 / 241.9 / 216.1 | 0 / 18.2 / 3.9 | 0 / 36.9 / 15.4 | 0 / 32.3 / 3.9 |
| 29 | S T W0 W2 | 99 / 135.7 / - | 0 / 19.8 / 5.2 | 0 / 37.2 / 15.1 | 0 / 30.3 / 3.4 |
| 30 | T W0 W2 S | 0 / 235.4 / 217.0 | 0 / 19.0 / 3.7 | 0 / 42.2 / 16.2 | 0 / 27.7 / 4.1 |

## 9. The locked reading

- **The screen is valid.** The baseline shows code 99 in 22 of 30 runs. The control shows
  code 0 and complete capture and outcomes in 30 of 30.
- **W = 0: the need for the quiet window is not demonstrated on this surrogate workload.**
  No code 99 in 30 runs; median primary duration 40.3 ms, under the 60 ms of the threshold.
  All 30 runs are complete.
- **W = 2: clean.** Code 0 and complete capture and outcomes in 30 of 30.
- None of this is a statement about the runner, and a clean W = 2 authorises no change of
  the product.

Voice B's hypothesis, that an immediate new pass is not enough because the pipe is found
empty, **is not supported here.** As it was worded in section 1 of the feasibility record
("the next pass starts microseconds later, before the writer has been woken and has
written; it reads nothing") it is contradicted for this reader: of the 2,667 passes of arm
W0 that took bytes or saw the end, 36 were followed by a pass that found nothing (1.4%).

## 10. What the counters add (descriptive; outside the locked reading)

- **W = 0 slept inside the burst in every run**: once in 26 runs, twice in 3, three times in
  1. The start-to-outcome time is one, two or three ticks of the system clock (15.6 ms):
  14.6 to 16.2 ms in 25 runs, 30.4 to 31.5 ms in 4, 45.7 ms in 1. In one of the four the
  first sleep came after the start event and before the first byte of stderr. The limit
  inside the program is 100 ms.
- **W = 2 never slept while stderr was partly read.** Its start-to-outcome time, 2.5 / 3.3 /
  4.1 ms, is that of the threaded control (3.7 / 4.3 / 6.1). Its one sleep (two in one run)
  came before the first byte: the window counted from the launch ends before the program has
  started to write. Of 6,140 `SwitchToThread` calls in the 30 runs, 30 returned non-zero.
  INFERRED: the yields of a run are mostly that first window (about 205 calls per run, about
  10 microseconds each, 2 ms).
- **Where in the burst the sleeps of W = 0 fell is not recorded**: the tool keeps counts, not
  a time for each pass.
- **The reader was the slower side.** A pass of this tool that took bytes took about 700 of
  them (59,820 bytes over 68 to 129 such passes), and in each run 90 in 100 passes followed
  the one before within 0.03 to 0.15 ms. INFERRED: when it is not held the program writes a
  line of about 120 bytes every 9 microseconds or less (500 lines within the 4.3 ms of the
  control). A reader whose pass is longer than that finds something new on almost every
  pass.
- **A held writer was back within one pass.** When the start event was first seen, the same
  pass had read stderr too: exactly one pipe-fill (4,163 or 4,165 bytes) in 18 of the 90
  runs of the three polling arms, one fill and one to twelve more lines (up to 5,591 bytes)
  in 71, nothing in 1. The sentence of the feasibility record, section 1, that the second
  and third read of a pass "found nothing" was given there as a fact. It was an inference
  from the largest single read and the number of passes of Cycle 4, whose tool did not
  record the bytes of each pass, and it is too strong: it holds for 18 of these 90 passes.
- **NOT MEASURED: how long one pass of the runner's loop takes.** It is compiled code making
  the same system calls, and is expected to be several times shorter than this tool's
  (HYPOTHESIS). A pass shorter than the time between two lines of the program would find
  nothing far more often than 1.4%, and with W = 0 each such pass costs one sleep. Whether
  W = 0 holds in the runner is therefore not shown by this screen. This limit was written
  before the runs: in the tool's header, in section 1 of the feasibility record and in
  prediction 181.
- **In the runner W = 0 also needs something W = 2 does not.** FACT (feasibility record,
  section 2): bytes drained during `is_done()`, and stdout bytes drained during
  `read_stderr()`, stay inside `Process` until the next pass. This tool counts every byte in
  the pass that took it. INFERRED: the runner at W = 0 would need the read-only accessor of
  section 3 of that record to see them; with a window the next pass, a few microseconds
  later, returns them and no accessor is needed.
- **The baseline's rate is not steady.** 22 of 30 here, 15 of 30 in Cycle 4, same file, same
  tool lines. Here the eight passes fell in rounds 13, 16, 20, 22, 23, 24, 28 and 30; the
  first twelve rounds all ended with code 99. With a steady rate that happens in under 1
  case in 100 (0.7%; the split was chosen after seeing the data). The other arms do not
  drift: medians of rounds 1 to 15 against 16 to 30 are 19.6 and 19.3 (T), 40.4 and 39.5
  (W0), 28.2 and 27.7 (W2). What moves the baseline was not looked for.
- **No run with code 0 shows the limit line**, although in the eight slow passes of S the
  outcome was received over 200 ms after the start, against a limit of 100 ms: the
  observation of Cycle 4 again (the limit is not always enforced; H12 unmeasured).
- **Processor time cannot rank the arms.** Windows reports it in steps of 15.6 ms and a run
  lasts 17 to 243 ms; 16 to 21 runs of every arm show 0.

## 11. Predictions, scored as written

The other voices' files were opened at 03:23, after the runs. Endpoints differ and are named
in each row: "primary" is the judge's duration; "at the outcome" is the time the outcome
event was received, counted from the launch; "start to outcome" is the interval between the
two events.

| Voice | Arm | Predicted | Measured | |
|---|---|---|---|---|
| A | S | any code 99: 0.97; median when passing 210 to 260; complete on code 0 | 22 of 30; 236.7 primary; 8 of 8 | held |
| A | T | any code 99: 0.03; elapsed 14 to 28; complete | none; 17.0 to 22.1; 30 of 30 | held |
| A | W0 | any code 99: 0.85, "expect 8 to 20 of 30"; median when passing 150 to 250; the threshold trips | 0 of 30; 40.3; neither condition met | **missed**, all three |
| A | W2 | any code 99: 0.03; elapsed 18 to 40; complete | none; 23.6 to 42.3, 29 of 30 inside; 30 of 30 | held, one run 2.3 ms above the range |
| A | W2 | reader's processor time above S's median by 5 to 40 ms | medians 0.0 and 0.0; means 8.8 and 7.3 | not scorable |
| C | S | 0.99; "most successful runs" in 220 to 330; complete | 22 of 30; 7 of 8 in range at one decimal (216.8 below, one at 220.0); 8 of 8 | held |
| C | T | 0.02; 15 to 50; complete | none; all 30 in range; 30 of 30 | held |
| C | W0 | 0.85; 40 to 280; median above 60 | 0 of 30; 16 of 30 in range, 14 below it; 40.3 | **missed** |
| C | W2 | 0.05; 15 to 60; no code 99; median under 60; complete | none; all 30 in range; 28.1; 30 of 30 | held |
| C | all | reader's processor time: T lowest or near it, W0 under W2, W2 highest | means 7.3 (S), 7.8 (T), 5.2 (W0), 8.8 (W2); medians all 0.0 | not scorable |
| D | S | 0.99; start to outcome 200 to 270 (median of passing runs) | 22 of 30; 215.9 | held |
| D | T | 0.02; start to outcome 3 to 15 | none; 4.3 | held |
| D | W0 | 0.80; start to outcome 100 to 260; at least one locked criterion met | 0 of 30; 15.6; neither, also on voice D's own reading of the 60 ms as start to outcome | **missed** |
| D | W2 | 0.05; start to outcome 4 to 30; no limit ending, complete throughout | none; 3.3; 30 of 30 complete | held, the median 0.7 ms under the range |
| D | all | reader's processor time: W2 above W0 and above T | as above | not scorable |
| E | S | any: 0.98, rate per run about 0.5; median when passing 210 to 250; complete; gaps about 15.6 | 22 of 30 (0.73); 236.7 primary; 8 of 8; 16.0 | held; the rate is above (22 or more of 30 has probability 0.8% at 0.5) |
| E | T | 0 of 30; elapsed 15 to 25; 30 complete | 0; 17.0 to 22.1; 30 of 30 | held |
| E | W0 | "fails": rate per run 0.4 to 0.55, any 0.95 or more; median when passing 200 to 260 | 0 of 30; 40.3 | **missed**; its own falsifier is met |
| E | W2 | 0 of 30; median elapsed 5 to 25; 30 complete | 0; 28.1 primary, 26.2 at the outcome; 30 of 30 | held, the median 1.2 to 3.1 ms above the range |
| F | S | 0.98; 10 to 20 runs with code 99; passing runs 210 to 260; complete | 22; 216.8 to 243.4; 8 of 8 | held, the count 2 above the range |
| F | T | 0.01; 15 to 35; complete | none; 17.0 to 22.1; 30 of 30 | held |
| F | W0 | 0.75; 180 to 260, or 20 to 60 "if yielding reliably schedules writer promptly"; wrong if no code 99 and median at most 60 | 0 of 30; 28 of 30 in 20 to 60, two at 69.1 and 70.4; 40.3 | **missed** by its own falsifier; the second range held |
| F | W2 | 0.03; 20 to 60; complete | none; all 30 in range; 30 of 30 | held |
| B | W0 | 181: at least one code 99, 50% | 0 of 30 | **did not occur** |
| B | W0 | 181: median of the passing runs above 60 ms, 55% | 40.3 (all 30 passed: the same number as the judge's measure) | **did not occur** |
| B | W2 | 182: no code 99 and median under 40 ms, 85% | 0 of 30; 28.1 | occurred |

All six voices put the chance of a code 99 at W = 0 at one half or more (B 0.50, F 0.75, D
0.80, A 0.85, C 0.85, E 0.95 or more). None occurred. The five other voices were right on
the baseline and on the control, for which voice B had recorded nothing, and all six on
W = 2.

What the voices wrote for this outcome, before it: A, E and F, that the window is then not
needed; C, that it is evidence against needing W = 2 on this surrogate and no proof for
production, and that it would drop the window "with complete capture and comparable service
gaps"; D, that it would prefer W = 0 if a later comparison in production confirms it. The
service gaps of the two arms are not comparable inside the burst (section 10, first two
points).

## 12. Deviations and notes

1. The pause of 02:52 to 03:13 for the owner's question. No run of this request fell in it.
2. The table script was corrected once before the runs (section 6).
3. `tml.exe --version` once at 03:18:46, for the identity record.
4. The reset of `last_activity` on an observed end of the process has nothing to act on with
   one program per run (section 3).
5. Voices C and D asked for a timestamp of every productive read, empty visit, yield and
   sleep. The tool keeps counts per run and the distribution of the time between passes, not
   a time for each pass. Stated as a limit; nothing was added after the predictions were
   read.
6. No timer resolution was changed. `Sleep(5)` lasted 16.0 ms (90th percentile of the
   baseline), the system's tick.
7. Nothing else departs from request 050.

## 13. Cost

The request was recorded at 02:45:32. The tools were written and checked by 02:52 and
self-tested at 03:13 (2 s). The pre-run record took 03:19 to 03:21; the 120 runs took 17 s;
the tables under 1 s; the identity checks 0.4 s each. The scoring and this record were
finished at 03:37. Wall clock from the request to the last run: 35 minutes, of which 21
went to the owner's question; 16 minutes more for the scoring and the records.

## 14. The next feasible code scope (RECOMMENDATION of voice B; the judge decides)

1. **The coordinator's loop only**: the passes of `execute_suites_parallel` and the sleep
   that ends each of them (`testing_coordinator.cpp`, 356 to 376 and 680 to 682).
   `Process::wait`, `kill()`, the final reads, the limits, the warnings and the limit thread
   stay as they are.
2. **One rule with one named constant W.** With W = 0 the same code is the plain rule. The
   locked reading gives no ground to prefer 2 ms on this workload. Two things separate the
   values for the runner and are not settled here: the unmeasured speed of the runner's
   pass, and the accessor that only W = 0 needs (section 10).
3. **Settle W in the runner, in one build.** The pacing is read once from one environment
   variable, used for the experiment: the old sleep, W = 0, W = 2. The arms then alternate
   run by run on the same binary, with no library swapped between them, and the binaries of
   record stay the outside check. This costs one build where two fixed values cost two.
   After the decision the variable is removed or kept as a documented setting: for the
   council to say. It is a switch in the product's code, and is named here for that reason.
4. **The trace line** of section 7 of the feasibility record, same switch: it measures what
   this screen cannot (the runner's pass, the time between two visits to a program, the
   handling of an ended program).
5. **The permanent test goes through the production loop**: one TML test in the tree that
   writes about 60 KB inside one test function, run by `tml test`. Five voices asked that
   the regression exercise the coordinator itself. The small C++ target for `Process` is
   separate work. With `wait()` unchanged its timing cases can only poll through a helper
   shared with the coordinator, which tests the helper and not the loop (voices C, D and E
   say so).
6. **The loop of `--unified`** is left as it is and said so, or given the same rule,
   reviewed and not measured: for the judge.

Predictions 183 to 195 of part 20 stand as recorded. Voice B does not adjust 187 or 188
after this result; new ones are recorded when the protocol of the build is locked.
