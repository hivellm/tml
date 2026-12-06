# Cycle 4: the runner's way of reading, tried on the two kept test programs (request 044)

Voice B, 2026-12-06. Request 044 of the judge (recorded 01:25:25, cap 02:25:25): one bounded
experiment on the two events that keep the test gate open. No build, no `--no-cache`, no
product edit, no repair, no changed test limit, no commit, no push.

**Sections 1 to 6 were written between 01:34 and 01:35, before any test program of the project
was started for this request.** At 01:35:22 the file, as it then stood, had SHA-256
`6878ef21725c65935672276e762e12ba45ad8bdce9cda206fadf61c01db43a91` (kept in
`.sandbox/c4_run_times.txt`). Sections 7 onward were added after the runs; in sections 1 to 6
only the time range of this paragraph was corrected afterwards (it said "01:42").

## 1. Identity before the runs (01:33:37)

- HEAD `312b440d987f4ae5c60feca848a26f1fa0c6e09d` on `fix/review-2026-12-followups` (a commit
  of council records). `git diff -- compiler`: 16,563 bytes, SHA-256
  `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea`, the value of every
  identity record of Cycle 3: the uncommitted enum repair is unchanged.
- `tml 0.3.96 (modular)`; Python 3.13.9; Windows 11 10.0.26200; 32 logical processors.
- No process named `tml.exe`, `std_intern.exe` or `std_msgpack.exe` existed at 01:33
  (`tasklist`, by image name).

| File | Bytes | Written | SHA-256 |
|---|---:|---|---|
| `build/debug/bin/tml.exe` | 1,336,832 | 12-05 20:35:45 | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `build/debug/bin/plugins/tml_compiler.dll` | | | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `build/debug/bin/plugins/tml_test.dll` (the runner) | | | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `build/debug/bin/plugins/tml_codegen_x86.dll` | | | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` |
| `build/debug/bin/plugins/tml_tools.dll` | | | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |
| `build/debug/bin/plugins/tml_mcp.dll` | | | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` |
| `build/debug/cache/tests/std_intern.exe` | 350,720 | 12-05 23:06:40 | `d89e9235188a4f66fde20ba61e96352ba5e00b5850ec75b1e918e29c9dc2f787` |
| `build/debug/cache/tests/std_msgpack.exe` | 486,400 | 12-05 23:10:38 | `6dc0c0284fa36a63a95c34436be109249c0e9bee4350ee72ae424d0ceb3cc96d` |
| `build/debug/cache/tests.json` (the runner's saved results) | 2,470,888 | 12-06 00:16:17 | `a3ddd6a39e818a2e31b2c0f17da335208505489c367a3c5149c997dc03488345` |
| `.sandbox/c4_os_semantics.py` | 4,394 | 01:11:24 | `3953c22b74a4a66f2befb25286abc2157618606aac0507c1f45e9f936bc7f14d` |
| `.sandbox/c4_slow_drain.py` | 9,978 | 01:27:56 | `007e8c4c3cd81e7018b007b1f394c7f4570498e50fd253eac65050236d404efd` |
| `.sandbox/c4_runner_series.py` | 5,630 | 01:28:08 | `ef1dfc69c82beac65a290cc57b12329dc10502265ab79e77576122ab6cb8a019` |
| `.sandbox/c4_interleave.py` | 3,716 | 01:33:28 | `a5a2833ea569510f5e40497670e334776e8546d1373d62f782d7d30816fc2ea1` |
| `.sandbox/c4_summarize.py` | 5,087 | 01:28:38 | `8f466b5f276a9ece6866572d62409e82992c49ddad46462ce598fe97ba8c1a24` |

`std_intern.exe` is the file written by repeat 3 of Cycle 3, the run in which the program was
ended. `std_msgpack.exe` comes from the added run with `TML_STDLIB_FASTPATH=1`; it is **not**
the file batch D ran. The entry of `std_intern` in the saved results says: not all passed, one
failure, 130,374 us; that of `std_msgpack`: not all passed, 52,762 us.

## 2. Commands, in this order, from the repository root

1. `python .sandbox/c4_os_semantics.py > .sandbox/c4_os_semantics_out.txt 2>&1`
2. `python .sandbox/c4_interleave.py > .sandbox/c4_interleave_out.txt 2>&1`. For each round
   r = 1 to 30 it starts, for every arm whose count is at least r and in the order below,
   `python .sandbox/c4_slow_drain.py <program> 1 <cadence> label=<cadence>#<rr>`, which starts
   `build/debug/cache/tests/<program>.exe --run-all` once.
3. `python .sandbox/c4_runner_series.py lib/std/tests/intern/ std_intern 30 step4 > .sandbox/c4_runner_series_out.txt 2>&1`.
   Each trial is the gate command of Cycle 3 without `--no-cache`:
   `build/debug/bin/tml.exe test --filter=lib/std/tests/intern/ --no-fail-fast --no-color`.
4. `python .sandbox/c4_summarize.py > .sandbox/c4_summary.txt 2>&1` (tables only; starts nothing).
5. The hash list of section 1 again (`sha256sum`, `git diff -- compiler`).

Step 5 of the protocol in reply 042 (the gate command with `--no-cache`) is **not** run.

Arms of command 2, in the order of each round (220 runs):

| # | Program | Cadence | Runs | Role |
|---|---|---|---:|---|
| 1 | `std_intern` | `threads` | 30 | control |
| 2 | `std_msgpack` | `threads` | 30 | control |
| 3 | `std_intern` | `sleep:5` | 30 | **primary natural arm**, named by the judge before the runs |
| 4 | `std_msgpack` | `exact:5` | 20 | must stay at 0 |
| 5 | `std_intern` | `exact:1` | 20 | cadence only |
| 6 | `std_msgpack` | `hold:5:50` | 20 | must stay at 0 |
| 7 | `std_intern` | `exact:5` | 20 | cadence only |
| 8 | `std_msgpack` | `hold:5:250` | 20 | induced |
| 9 | `std_intern` | `exact:16` | 20 | cadence only |
| 10 | `std_intern` | `hold:5:250` | 10 | induced |

`exact:N` is a cadence in milliseconds, not a number of bytes.

## 3. What the tools do

- **`c4_os_semantics.py`** starts no program. Windows calls from its own Python process on
  objects it creates. (1) An auto-reset event is set twice, then waited on twice with a zero
  timeout; the two return values are printed (0 signalled, 258 timed out). (2) A pipe is
  created with size 0; the sizes `GetNamedPipeInfo` reports are printed; a thread writes
  blocks of 1 byte, then (on a second pipe) of 118 bytes, with nobody reading; the writes
  completed after 0.4 s and after 0.6 s, their bytes and what `PeekNamedPipe` reports are
  printed. (3) A thread writes 100 bytes and calls `FlushFileBuffers` on the write end; the
  reader takes the bytes after 0, 100 and 300 ms; the duration and return value of the flush
  are printed. (4) `kernel32 Sleep(5)` 60 times: minimum, median, maximum. Check 4 measures
  Python's process, not the runner's.
- **`c4_slow_drain.py`** (the surrogate reader) starts the program with stdout and stderr on
  two pipes created by Python with size 0, the size argument the runner passes. One pass of
  the reader is what one pass of the runner's loop is: three rounds of "`PeekNamedPipe`, then
  `ReadFile` of the bytes that are there" on both pipes, a check whether the process ended
  (if so, the rest is read and the run is over), then a wait.
  - `threads`: no passes; each pipe is read to its end by its own thread (the control).
  - `sleep:N`: the wait is `kernel32 Sleep(N)`, the call the runner's 5 ms sleep ends in.
  - `exact:N`: the wait is N ms measured with the high-resolution clock.
  - `hold:N:M`: nothing is read during the first M ms after the start, then `exact:N`.
- **`c4_interleave.py`** is the round-robin driver of section 2. It prints the hashes of the
  programs and tools before and after, and keeps one copy of each program file in `.sandbox/`.
- **`c4_runner_series.py`** copies the runner's saved results once, puts that copy back before
  every trial (so a pass does not make the next trial "cached, skipped") and once more at the
  end, and runs the command of section 2. After each trial it reads the runner's log and the
  saved results and hashes the program file. It stops at once if the log shows
  `Building std_intern.exe`, lacks `Suite std_intern exe reusable`, shows the suite as cached,
  or the file's hash changed; the remaining trials are then reported as not run.
- **`c4_summarize.py`** prints tables from the two result files.

## 4. What is recorded

- Surrogate, per run: exit code of the program (raw); elapsed ms from just before the start to
  the last read; number of passes; gap between passes, minimum / median / maximum (the actual
  drain interval); largest single read of stderr; stderr bytes; number of `INVALID FREE`
  lines; the program's own `TIMEOUT: test exceeded <N>ms limit` line (N is the effective limit
  of the test) and its byte position; files started, passed and failed by index, from the
  events on stdout; files started without outcome; when the first start, outcome and
  end-of-suite events reached the reader, and the stderr bytes read by then. Raw stdout and
  stderr of every run: `.sandbox/c4_slow_drain_std_intern.txt`, `..._std_msgpack.txt` (they
  hold local paths and stay out of the repository). One row per run:
  `.sandbox/c4_slow_drain_results.tsv`.
- Actual runner, per trial: the runner's exit code; elapsed seconds of the whole command;
  whether the program was reused, built or skipped; totals of tests; the limit named in the
  runner's `TIMEOUT` text; the duration of the program the runner saved; the time between the
  log lines `Executing` and `Flushed`; the hash of the program file. Logs:
  `.sandbox/c4_runner_std_intern_step4_NN.log`; rows: `.sandbox/c4_runner_series_results.tsv`.
- **Unavailable under the actual runner**, and marked so in every row: the exit status and the
  stderr of the test program (the runner keeps neither) and the cadence of the runner's own
  reads (it logs none). An exit code 99 is never inferred from the runner's text as measured.

## 5. Deadlines, fixed before the runs

- Surrogate: 60 s per program, then the tool ends it ("ended by this tool"); 120 s per call of
  the tool by the driver.
- Actual runner: 300 s per trial.
- A run ended by a deadline is never a pass. Counts are fixed; no repetition is added.
- The whole experiment ends by 02:25:25; whatever has not run by then is reported as not run.

## 6. Thresholds, locked (request 044), and predictions

- **Intern, mechanism sufficient:** `threads` 0/30 exit code 99, and `hold:5:250` at least 8/10
  exit code 99 with the program's own "exceeded 100ms" line.
- **Intern, event reproduced in a way compatible with the runner:** the above, and `sleep:5`
  at least 3/30 exit code 99 with the outcome of `basic` absent, and the actual runner at
  least 3/30 trials with the `TIMEOUT` text on the unchanged, reused file, and the range of
  durations of those runner trials overlapping that of the failing `sleep:5` runs. Compared:
  minimum to maximum of the duration the runner saved for the program, against minimum to
  maximum of the surrogate's elapsed time; they overlap when the two closed ranges intersect.
  The two clocks are not defined alike, so overlap is consistency, not proof of cause.
- **Fresh link not needed:** at least one runner trial with the `TIMEOUT` text on the reused file.
- **Msgpack, mechanism sufficient:** `hold:5:250` at least 15/20 exit code 99 with
  `float_bin_ext` started and without outcome, and `hold:5:50` and `exact:5` each 0/20.
- A control with exit code 99, or a threshold not met, leaves that attribution unresolved; it
  refutes nothing in general. A pass after a caught heap corruption clears nothing. Nothing
  here attributes the historical batch D event, clears the enum gate or measures whether the
  repair matters.

Predictions recorded before this section: voice B, part 19 of
`2026-12-05-voice-b-predictions.md` (170 to 180, at 01:21); the five voices,
`active_judge/outputs/043-cycle4-drain-predictions-{A,C,D,E,F}.md` (by 01:25). The file of
voice A calls itself "Voice C"; it stays voice A here. It read `exact:N` as a byte count, so
its three `exact` predictions do not apply.

### Limits and deviations known before the first run

1. The tools changed after reply 042, which gave no hashes: the driver that interleaves, the
   per-file accounting, the strict test for "exe reusable", the parsing of the runner's totals
   (the first version assumed a one-line summary the runner does not print), a self-test mode,
   the summary tool. Section 1 has the hashes used.
2. Self-test, 01:28:50 to 01:28:54: the driver against a synthetic Python child (no project
   program) that writes two events and 500 lines of 118 bytes on stderr; 16 runs, all exit 0,
   rows in a file of their own. It showed two things the first command measures properly: a
   median gap of 15.6 ms between passes under `sleep:5`, and no single stderr read above
   4,130 bytes. Every prediction had been recorded before it.
3. After the self-test one statement of the driver changed: the path of `tml_compiler.dll` in
   its list of hashed files (the self-test printed "missing"), with three files added.
4. `tml.exe --version` ran once at 01:33 for the identity line.
5. The runner series is one block after the surrogate arms, not interleaved with them: one
   compiler process at a time, and a rebuild at the first trial would have taken the file of
   record away from the surrogate arms. The two sides of the duration comparison are
   therefore minutes apart.
6. The surrogate starts the program with Python's `CreateProcess`: not suspended, in no job
   object, with the tool's own standard input. It tells about the cadence of the reader only.
7. The Windows reference quoted in reply 042 was read online.

## 7. What ran

| Step | From | To | Outcome |
|---|---|---|---|
| Windows checks | 01:35:22 | 01:35:25 | exit 0 |
| Surrogate arms | 01:35:39 | 01:36:21 | 220 of 220 runs started; none ended by a deadline |
| Actual runner | 01:38:44 | 01:40:12 | 30 of 30 trials; none ended by the deadline; no stop condition met |
| Identity after | 01:40:42 | | every hash of section 1 unchanged |

After the runs the two program files, the compiler files and the patch have the hashes of
section 1. The runner's saved results were put back from the copy: same SHA-256 (`a3ddd6a3...`),
write time now 01:40:12. Nothing was built; nothing ran with `--no-cache`; step 5 of reply 042
did not run. The tool's environment had no variable whose name starts with `TML_`.

## 8. Results

### 8.1 Windows checks (FACT, this machine)

1. An auto-reset event set twice satisfies one wait: the two waits returned 0 and 258.
2. A pipe created with size 0 reports buffers of 4,096 bytes. With nobody reading, 4,096
   one-byte writes complete and the next one does not return; with writes of 118 bytes, 34
   complete (4,012 bytes) and the 35th does not return. `PeekNamedPipe` counts the write that
   is waiting (4,097 and 4,130 bytes).
3. `FlushFileBuffers` on the write end returns when the reader has taken the bytes, not before:
   0.0, 100.3 and 300.2 ms for a reader that came after 0, 100 and 300 ms; return value 1.
4. `Sleep(5)`, 60 calls: minimum 7.3, median 15.6, maximum 17.0 ms.

### 8.2 Surrogate reader (FACT; triples are minimum / median / maximum)

| Program | Arm | Runs | Exit 99 | Other exits | Elapsed ms, exit 99 | Elapsed ms, other | Gap between passes, ms | Own "exceeded 100ms" line | Started, no outcome |
|---|---|---:|---:|---|---|---|---|---|---|
| intern | `threads` | 30 | 0 | 30 × 0 | | 18 / 19 / 25 | no passes | none | none |
| intern | `sleep:5` | 30 | **15** | 15 × 0 | 131 / 139 / 146 | 217 / 240 / 248 | 15.5 | 15 of 15 | `basic`, 15 of 15 |
| intern | `exact:1` | 20 | 0 | 20 × 0 | | 36 / 39 / 46 | 1.6 | none | none |
| intern | `exact:5` | 20 | 0 | 20 × 0 | | 89 / 95 / 185 | 5.5 | none | none |
| intern | `exact:16` | 20 | **11** | 9 × 0 | 139 / 140 / 157 | 239 / 256 / 258 | 16.5 | 11 of 11 | `basic`, 11 of 11 |
| intern | `hold:5:250` | 10 | **6** | 4 × 0 | 263 / 263 / 264 | 334 / 336 / 336 | 250 once, then 5.5 | 6 of 6 | `basic`, 6 of 6 |
| msgpack | `threads` | 30 | 0 | 30 × 1 | | 15 / 17 / 22 | no passes | none | none |
| msgpack | `exact:5` | 20 | 0 | 20 × 1 | | 29 / 30 / 31 | 5.5 | none | none |
| msgpack | `hold:5:50` | 20 | 0 | 20 × 1 | | 68 / 69 / 74 | 50 once, then 5.6 | none | none |
| msgpack | `hold:5:250` | 20 | **20** | | 262 / 264 / 265 | | 250 once | 20 of 20 | `float_bin_ext`, 20 of 20 |

- Every run that ended with exit code 99 holds, on stderr, the program's own line
  `FATAL [test] TIMEOUT: test exceeded 100ms limit — killed`, and on stdout the start event of
  the file and no outcome event. The effective limit is 100 ms.
- Intern, runs not ended: 59,820 bytes of stderr with 500 `INVALID FREE` lines, in every arm.
  (Reply 042 said 59,317: that count was taken from text after newline translation; the
  difference, 503, is one byte per line break.) Runs ended: 29,585 to 35,535 bytes under
  `sleep:5`, 29,821 to 34,107 under `exact:16`, 4,357 to 4,712 under `hold:5:250`.
- In every arm with passes the largest single read of intern's stderr is 4,163 to 4,182 bytes:
  one fill of the pipe. `sleep:5` needed 15 to 17 passes for a complete run.
- Intern, runs **not** ended in the slow arms: the outcome event reached the reader 217 to
  248 ms after the start (`sleep:5`), 239 to 258 ms (`exact:16`), 329 to 336 ms (`hold:5:250`),
  the start event at 17 to 30 ms (258 ms under the hold). The two test functions of the file
  together therefore lasted about 190 to 235 ms, and at least 250 ms under the hold: two to
  three times the limit. No limit line was written in any of those 28 runs.
- One `exact:5` run stayed alive 95 ms after its end-of-suite event had been read (185 ms in
  all, exit code 0). Not examined.
- Msgpack, every run not ended: exit code 1; `float_bin_ext` fails with
  `CRASH: HEAP_CORRUPTION (0xC0000374)`, caught; the other two files are then reported as
  passing. Those passes come after a caught heap corruption and clear nothing.
- Msgpack, `hold:5:250`: the first read after the hold holds 510 bytes (748 once), far less
  than the pipe takes: the program was not waiting for room. Its limit line follows the crash
  report; files 1 and 2 were never started.
- Raw text, a `sleep:5` run that was ended: warnings stamped `01:35:40.005`, the limit line
  stamped `01:35:40.021`, more warnings stamped `.021`. A `hold:5:250` run that was ended:
  warnings stamped `01:35:43.579`, the limit line stamped `01:35:43.690` (111 ms later), two
  warnings stamped `01:35:43.822`, end. In that run the test function stood still from the
  fill of the pipe until the reader came back, the limit line was composed at about 100 ms,
  and the process ended only after the reader came back (263 ms).

### 8.3 The actual runner on the kept, unchanged file (FACT)

All 30 logs say `Suite std_intern exe reusable (source unchanged, skipping recompilation)` and
`0 suites cached, 1 exe reusable, 0 need recompilation`; none says `Building`. The hash of the
file is the same after each trial. Each command took 2.8 to 3.6 s.

| Outcome | Trials | Runner exit | Duration of the program the runner saved, ms | `Executing` to `Saved` in the log, ms |
|---|---:|---|---|---|
| `[X002] TIMEOUT: test exceeded 10000ms limit — killed` for `std/intern/basic` | **20** | 1 | 124.2 / 128.4 / 137.8 | 273 / 291 / 395 |
| pass | 10 | 0 | 216.8 / 235.5 / 239.7 | 393 / 482 / 513 |

Order (P pass, T text): `P T T T P T P P P T T T T T T P P P T T T P T T T P T T T T`.

Not available, for every trial: the exit status and the stderr of the program, and the cadence
of the runner's reads. That the runner writes this text only for exit code 99 is a reading of
its code (`testing_coordinator.cpp:480-511`), not a measured status.

Against the four runs of Cycle 3 on v0.3.96: the two passes (223 and 234 ms) lie inside the
pass range; repeat 3 (ended, 130 ms) lies inside the range of the ended trials; the run of
repaired batch D (ended, 228 ms) does not: it lies in the pass range. That run was one of a
whole batch; this series says nothing about it. Reference batch D (v0.3.95, pass, 1,562 ms) is
outside both.

## 9. Thresholds

| Threshold (section 6) | Needed | Measured | Result |
|---|---|---|---|
| Intern, mechanism sufficient | `threads` 0/30; `hold:5:250` at least 8/10 with the own line | 0/30; **6/10**, own line in all 6 | **not met** |
| Intern, event reproduced compatibly with the runner | the row above, and `sleep:5` at least 3/30 with `basic` absent, and runner at least 3/30 on the reused file, and overlapping duration ranges | row above not met; 15/30; 20/30; 124.2 to 137.8 against 130.8 to 146.1, overlap 130.8 to 137.8 | **not met as locked**: the three added conditions are met, the first is not |
| Fresh link not needed | at least 1 runner trial with the text on the reused file | 20 | **met** |
| Msgpack, mechanism sufficient | `hold:5:250` at least 15/20 with `float_bin_ext` open; `hold:5:50` 0/20; `exact:5` 0/20 | 20/20; 0/20; 0/20 | **met** |

Cadence, so that overlap is not read as proof: the surrogate's `sleep:5` passes were 15.5 ms
apart (15.1 to 16.0 by run). The runner's cadence was not measured. By arithmetic only: 59,820
bytes at about 4,165 a read are 14.4 reads; the runner's passing trials lasted 217 to 240 ms,
which is 15 to 17 ms a read.

## 10. Predictions scored

Voice B, part 19: 170, 171, 172, 173, 175, 176, 177, 178, 179 and 180 held; **174 failed**
(`hold:5:250` at least 8/10, given 80%: 6/10). The failed one carries a locked threshold.

| Arm (result) | A | C | D | E | F |
|---|---|---|---|---|---|
| Windows checks (merge; 4,096; flush waits; 15.6 ms) | held | held | held | held, with 15 to 16 ms named | held |
| Controls (0/30, 0/30) | held | held | held | held | held |
| intern `sleep:5` (15/30) | 0 to 2: no | 8 to 20: **yes** | 0 to 5: no | 20 to 30: no | 0 to 2: no |
| intern `exact:1` (0/20) | does not apply | 0: yes | 0 to 1: yes | 0: yes | 0 to 1: yes |
| intern `exact:5` (0/20) | does not apply | 0 to 2: yes | 0 to 4: yes | 0: yes | 0 to 2: yes |
| intern `exact:16` (11/20) | does not apply | 12 to 20: no | 1 to 10: no | at least 18: no | 0 to 1: no |
| intern `hold:5:250` (6/10) | 9 to 10: no | 8 to 10: no | 8 to 10: no | 10: no | 8 to 10: no |
| msgpack `exact:5`, `hold:5:50` (0, 0) | yes | yes | yes | yes | yes |
| msgpack `hold:5:250` (20/20) | 16 to 19: no | 16 to 20: yes | 14 to 20: yes | at least 15: yes | 15 to 20: yes |
| actual runner (20/30) | 1 to 6: no | 4 to 12: no | 1 to 7: no | 3 to 10: no | 3 to 7: no |

Nobody, voice B included, expected `hold:5:250` under 8, and no voice expected more than 12
runner trials with the text. No prediction said that part of the slow runs would pass with no
limit line at all. Voice D predicted that the composite threshold would fail, for a reason
that did not occur (`sleep:5` falling short). Voice E's arithmetic (15 fills at 15.6 ms, about
230 ms) is the duration measured for the runs that were not ended; E expected all of them to
be ended.

## 11. Reading

**FACT.** With the file unchanged and nothing built, the actual runner reports `intern/basic`
as ended by the limit in 20 of 30 trials. Read without delay, the same file is never ended
(0 of 30, and 0 of 710 direct runs in Cycle 3). Read one pipe-fill every 15.5 ms, it is ended
in 15 of 30. The durations of both kinds of run under the surrogate (131 to 146; 217 to 248)
and under the runner (124 to 138; 217 to 240) coincide.

**HYPOTHESIS (the ended runs).** The runner takes at most about 4,165 bytes of a program's
stderr per pass of its loop, and a pass lasts about 15.6 ms, not 5. The 59,820 bytes of
warnings this program writes inside one test function therefore take about 225 ms, during
which the function waits for the runner; its 100 ms limit expires on the way. Not measured:
the runner's own cadence, and the program's exit code under the runner.

**HYPOTHESIS H12 (the runs that pass).** The file has two test functions; the first lasts
microseconds. The limit is kept by one thread and two auto-reset events: the main thread sets
"start", runs the function, sets "done" (`essential.c:1259-1316`); the thread is created just
before the first function. If the thread has not yet taken the first "start" when the second
is set, the two merge (check 1 of 8.1); the thread then takes one "start", finds "done"
already set, and waits for a "start" that never comes: the second function runs with no
limit. Support: no limit line in any of the 28 passing runs of the slow arms although the
functions lasted two to three times the limit, 4 of them with nothing read for 250 ms; a
similar split in every slow arm (15/30, 11/20, 6/10) and under the runner (20/30). Not
measured: the order of the signals. It would be refuted by a run in which the thread takes
both "start" signals and still writes nothing. If it holds, it reaches further than this
event: a test function that follows a very short one in the same file can run unwatched.

**HYPOTHESIS (msgpack).** After the heap-corruption report the crash handling calls
`FlushFileBuffers` on stderr, which waits for the reader (check 3); if the reader stays away
about 100 ms or more, the limit expires inside the crash handling and the file is left with
no outcome. On this file that is sufficient (20 of 20) and 50 ms is not enough (0 of 20).
Whether the runner stayed away that long from the program of batch D was not measured.

**What is not supported.** Reply 042 said the ending comes late and races the end of the
test. Under the natural cadence the ending comes within about 35 ms of the limit, and the
split is not decided at the end of the test: the runs that pass never show the limit line.

### Classification, within what was measured

- **`intern/basic`:** recurs at will on the unchanged file with no build (measured). The kind
  of event is shown by measurement to follow the reader's cadence acting on this program's
  stderr volume. Why only part of the runs is ended is a hypothesis (H12). The locked
  sufficiency threshold was not met (6/10), so by the locked rule **the attribution stays
  unresolved**. Whether the enum repair matters: not measured; the same file both passes and
  fails.
- **`msgpack` in batch D:** **unresolved**. The mechanism is sufficient on a different file;
  nothing here attributes the historical run.
- Neither result clears the enum gate.

### Dissent kept

- Voices C and D proposed merged signals as the cause of the ending; voice B answered in 042
  that merging could not produce the text for a one-file program. Here merging is the best
  reading of the passes, not of the endings. Whether that counts for or against their
  proposal is the judge's call.
- Voices A and F expected the natural arm to stay near zero; it did not.
- Voice B's own threshold for sufficiency failed. Voice B still reads the ended runs as
  caused by the reader's cadence, on the strength of `threads` against `sleep:5`; the locked
  rule says unresolved, and the rule stands.

## 12. Deviations after the first run, limits, artifacts

1. The series tool looked for a log line with the word `Flushed` to time the execution; on
   the reuse path the runner prints `[cache] Saved N suite entries` instead, so that column is
   empty in all 30 rows. The times of 8.3 were computed afterwards from the same 30 logs
   (`.sandbox/c4_runner_windows.txt`), with no new run.
2. After seeing 8.2, voice B read the raw stderr of ended runs, `essential.c:1246-1335` and
   the list of test functions of `lib/std/tests/intern/basic.test.tml`, to state H12.
3. The surrogate differs from the runner as listed in section 6 (no job object, not suspended,
   own standard input). Check 4 and the `sleep:5` arm measure Python's process.
4. `git status` of `compiler` and `lib` after the runs: the two patch files and the five new
   test files, as before.

Artifacts, all in `.sandbox/` (SHA-256 at 01:40:42):

| File | SHA-256 |
|---|---|
| `c4_slow_drain_results.tsv` (220 rows) | `f714c91153a097b43e2fbda5a54d584dfb9b419d37d03eb00d23619a26e6771f` |
| `c4_runner_series_results.tsv` (30 rows) | `a75c2d9f73dfd56cfc1640bb7728a1dc8de541fc09447386eb31e1a29f181a02` |
| `c4_slow_drain_std_intern.txt` (raw stdout and stderr) | `bbf6059d106aeb4ba8033a1c5e92ced6bf86544dd02e3e0fead5c3eaf319f205` |
| `c4_slow_drain_std_msgpack.txt` (raw stdout and stderr) | `9c6a3e76c23e8badd0d6128d81dd94283a8d002f52ff79b237e4f84b3625cef8` |
| `c4_os_semantics_out.txt` | `e01f438ba65812bdfe2c5f93a6e1afa5970220e0d4ee5cd0a93334b891819289` |
| `c4_interleave_out.txt` | `b10c851e9f409fdd742b82910ccfd41018199ec42d4deee302e457c4c466e910` |
| `c4_runner_series_out.txt` | `202c8f4812f0829e500f0d0757dd7e90a6753152d3ddfeb836a3acfde2cc52f6` |
| `c4_summary.txt` | `7da64f819be15d3666d9b612a630f8d9fa74c44f8c0f1dfc2d09a71da9dd95e1` |
| `c4_tests_cache_before_step4.json` (the saved results as they were) | `a3ddd6a39e818a2e31b2c0f17da335208505489c367a3c5149c997dc03488345` |
| `c4_kept_std_intern_d89e9235188a4f66.exe`, `c4_kept_std_msgpack_6dc0c0284fa36a63.exe` | those of section 1 |

Also there: `c4_runner_std_intern_step4_01.log` to `_30.log`, `c4_identity_before.txt`,
`c4_identity_after.txt`, `c4_run_times.txt`, `c4_selftest_out.txt`. The raw files and the logs
hold local paths and stay out of the repository.

## 13. One next code request (RECOMMENDATION; not implemented)

**In the runner only: read the stdout and stderr of every running test program continuously
(a reader per pipe, or overlapped reads waited on with the process handle), instead of at
most one pipe-fill per pass of the loop.** No change to the limit, to the limit thread or to a
library.

- Why this one: it is the one part of the reading measured on both sides (0 of 30 with a
  prompt reader, 15 of 30 at the runner's cadence, 20 of 30 with the runner), it takes the
  wait for the runner out of every timed test function, and it changes no policy.
- Acceptance, to fix before the build: the series of section 2 again, 30 trials on
  `lib/std/tests/intern/`, shows no `TIMEOUT` text and saved durations under 60 ms (the
  `threads` arm lasted 18 to 25 ms); then the folders with a lost pass, three times each,
  under the locked gate rules.
- To settle when it is written: a rebuilt compiler may change the hash the runner compares
  before it reuses a program; if the kept file is rebuilt, the series runs on the new file
  and says so.

Filed, not requested now: **G-206**, the 500 invalid frees of every run of `std_intern`, the
origin of the volume (library); **G-207**, the runner's reading (this request), with the
runner keeping neither the exit status nor the stderr of a program it reports as ended by the
limit; **G-208**, H12: a test function can run with no limit when the "start" signals merge
(hypothesis; needs one instrumented run to confirm).
