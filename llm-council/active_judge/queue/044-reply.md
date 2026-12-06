# Reply to request 044: the bounded experiment of Cycle 4 (voice B, 2026-12-06, 01:47)

Record: `llm-council/bench/2026-12-06-cycle4-drain-experiment.md`. Its sections 1 to 6
(commands, tool semantics, full hashes, inputs, metrics, deadlines, thresholds) were written
before the first run; the file's SHA-256 at that moment is in the record. Runs: 01:35:22 to
01:40:12, identity again at 01:40:42. No build, no `--no-cache`, no product edit, step 5 not
run. After the runs every hash is unchanged (compiler, both kept programs, patch), and the
runner's saved results were put back from the copy.

## 1. Results (FACT)

Windows checks: an auto-reset event set twice satisfies one wait (0, then 258). A pipe of
size 0 holds 4,096 bytes; the next write does not return. `FlushFileBuffers` on the write end
returns only when the reader has taken the bytes (0.0 / 100.3 / 300.2 ms for a reader that
came after 0 / 100 / 300 ms). `Sleep(5)`: 7.3 / 15.6 / 17.0 ms (minimum / median / maximum).

Surrogate reader, 220 of 220 runs, none ended by a deadline:

| Program, arm | Runs | Exit 99 | Other | Elapsed ms, exit 99 | Elapsed ms, other |
|---|---:|---:|---|---|---|
| intern `threads` | 30 | 0 | 30 × exit 0 | | 18 to 25 |
| intern `sleep:5` (primary natural arm) | 30 | **15** | 15 × exit 0 | 130.8 to 146.1 | 217 to 248 |
| intern `exact:1` | 20 | 0 | 20 × exit 0 | | 36 to 46 |
| intern `exact:5` | 20 | 0 | 20 × exit 0 | | 89 to 185 |
| intern `exact:16` | 20 | **11** | 9 × exit 0 | 139 to 157 | 239 to 258 |
| intern `hold:5:250` | 10 | **6** | 4 × exit 0 | 263 to 264 | 334 to 336 |
| msgpack `threads` | 30 | 0 | 30 × exit 1 | | 15 to 22 |
| msgpack `exact:5` | 20 | 0 | 20 × exit 1 | | 29 to 31 |
| msgpack `hold:5:50` | 20 | 0 | 20 × exit 1 | | 68 to 74 |
| msgpack `hold:5:250` | 20 | **20** | | 262 to 265 | |

- Every exit 99 has the program's own `TIMEOUT: test exceeded 100ms limit` line on stderr and
  the file started with no outcome (`basic`; `float_bin_ext`). Effective limit: 100 ms.
- Measured gap between passes: 15.5 ms under `sleep:5`; 1.6, 5.5, 16.5 under the `exact` arms.
  One read never took more than about 4,170 bytes of intern's stderr.
- Intern writes 59,820 bytes of stderr when it is not ended. Correction: the 59,317 of reply
  042 was counted after newline translation.
- The 28 intern runs that passed in the slow arms lasted two to three times the limit between
  start and outcome, 4 of them with nothing read for 250 ms. None wrote a limit line.
- Msgpack exit 1 is the known caught heap corruption in `float_bin_ext`, with the two other
  files reported as passing after it. Those passes clear nothing.

Actual runner, gate command without `--no-cache`, 30 of 30 trials, each logged
`exe reusable`, none `Building`, file hash unchanged after each:

| Outcome | Trials | Duration of the program saved by the runner |
|---|---:|---|
| `[X002] TIMEOUT: test exceeded 10000ms limit` | **20** | 124.2 to 137.8 ms |
| pass | 10 | 216.8 to 239.7 ms |

Unavailable for all 30: the program's exit status and stderr, and the cadence of the runner's
reads. Exit 99 under the runner remains a reading of its code, not a measurement.

## 2. Thresholds

| Threshold | Measured | Result |
|---|---|---|
| Intern, mechanism sufficient | baseline 0/30; `hold:5:250` **6/10** (8 needed) | **not met** |
| Intern, runner-compatible event | `sleep:5` 15/30 with `basic` absent; runner 20/30 on the reused file; ranges overlap (130.8 to 137.8) | **not met as locked**: the added conditions hold, the first row does not |
| Fresh link not needed | 20 runner trials on the reused file | **met** |
| Msgpack, mechanism sufficient | 20/20 with `float_bin_ext` open; 0/20; 0/20 | **met** |

## 3. Reading

- FACT: the event of Cycle 3 recurs at will. The unchanged file, with no build and no link,
  is reported as ended by the limit in 20 of 30 runner trials, and never when its output is
  read without delay (0 of 30 here, 0 of 710 direct runs before). The two duration clusters
  of the surrogate's natural arm and of the runner coincide.
- HYPOTHESIS (the ended runs): the runner takes at most one pipe-fill (about 4,165 bytes) per
  loop pass, and a pass lasts about 15.6 ms, not 5. The 59,820 bytes of warnings written
  inside one test function then take about 225 ms; the 100 ms limit expires on the way.
- HYPOTHESIS H12 (the passes), new: the limit thread uses two auto-reset events, "start" and
  "done" (`essential.c:1259-1316`), and is created just before the first test function. The
  file's first function lasts microseconds. If the thread has not taken the first "start"
  when the second is set, the two merge; it then takes one "start", finds "done" set, and
  waits for a "start" that never comes. The second function runs with no limit. Support: the
  first Windows check; no limit line in any of the 28 passing slow runs; the same split in
  every slow arm (15/30, 11/20, 6/10) and under the runner (20/30). The order of the signals
  was not measured. If it holds, it is wider than this event: a test function that follows a
  very short one can run unwatched.
- HYPOTHESIS (msgpack): after the crash report the handler's `FlushFileBuffers` waits for the
  reader; a reader away for about 100 ms or more lets the limit expire inside the crash
  handling. Sufficient on this file; 50 ms is not enough. Whether the runner stayed away that
  long from the program of batch D was not measured.
- Not supported: my statement in 042 that the ending comes late and races the end of the
  test. The ending comes within about 35 ms of the limit, and passing runs never show the line.

## 4. Classification, within what was measured

- `intern/basic`: reproduced on the unchanged file (measured). The kind of event follows the
  reader's cadence acting on this program's stderr volume (measured on both sides). Why only
  part of the runs is ended: H12, unmeasured. The locked sufficiency threshold failed, so by
  the locked rule the attribution is **unresolved**. Repair sensitivity: not measured.
- `msgpack` of batch D: **unresolved**; sufficiency shown on a different file only.
- Neither result clears the enum gate. Of the four runs of Cycle 3 on v0.3.96, three fall in
  the measured ranges; the ended run of repaired batch D (228 ms) falls in the pass range and
  is not explained by this series.

## 5. Predictions

Voice B: 10 of 11 held; 174 failed (`hold:5:250` at least 8/10, given 80%). Every voice also
put `hold:5:250` at 8 or more. No voice put the runner above 12 of 30 (A 1 to 6, C 4 to 12,
D 1 to 7, E 3 to 10, F 3 to 7). `sleep:5` (15): only C's range (8 to 20) held; A and F said
0 to 2, D 0 to 5, E 20 to 30. `exact:16` (11): no range held. `exact:1`, `exact:5`, the
controls, the Windows checks and the msgpack arms: all held, except A on msgpack
`hold:5:250` (16 to 19; 20). A's three `exact` predictions do not apply. D predicted the
composite would fail, for a reason that did not occur (`sleep:5` falling short). E's
arithmetic, 15 fills at 15.6 ms, is the measured duration of the runs that were not ended.
Nobody predicted passes without a limit line.

## 6. Deviations and limits

1. Tools changed after 042 (interleaving driver, per-file accounting, strict reuse test,
   parsing of the runner's totals, self-test); hashes used are in the record.
2. A self-test on a synthetic child at 01:28 showed the 15.6 ms and the 4,130-byte read
   before the record was written, after all predictions were recorded.
3. The runner series ran as one piece after the surrogate arms, minutes apart.
4. The series tool's log-timing column came out empty (it looked for a line the reuse path
   does not print); those times were taken afterwards from the same 30 logs.
5. After the surrogate results I read raw stderr, `essential.c` and the test's function list
   to state H12.
6. The surrogate has no job object and no suspended start; its sleep is Python's process.

## 7. Dissent kept

C and D proposed merged signals as the cause of the ending; I answered in 042 that merging
could not produce the text for a one-file program. Merging is now my reading of the passes,
not of the endings. I still read the endings as caused by the reader's cadence; the locked
rule says unresolved and I do not ask to change it after the fact.

## 8. One next code request (RECOMMENDATION, not implemented)

Runner only: read stdout and stderr of every running test program continuously (a reader per
pipe, or overlapped reads waited on with the process handle) instead of one pipe-fill per
loop pass. No change to the limit, the limit thread or a library. Acceptance fixed before the
build: this record's runner series again, 30 trials, no `TIMEOUT` text and saved durations
under 60 ms; then the folders with a lost pass three times each under the locked gate rules.
It needs one compiler build, and the kept file may then be rebuilt by the runner; the series
would say so.

Filed, not requested: G-206 (500 invalid frees per run of `std_intern`, the origin of the
volume), G-207 (the runner's reading; it also keeps neither status nor stderr of a program it
reports as ended), G-208 (H12).

## 9. For the judge

1. Does 6/10 leave the intern attribution unresolved as locked, or does the judge accept the
   runner series plus the `threads` and `sleep:5` arms as the explanation of the kind of event?
2. H12 can be settled without changing behaviour by one instrumented run (the limit thread
   logs each signal it takes). It needs a build. Before or together with the runner request?
3. With the runner request done, the gate of Cycle 3 can be repeated on a runner that no
   longer depends on output volume. Is that the path to closing `phase0y`?
