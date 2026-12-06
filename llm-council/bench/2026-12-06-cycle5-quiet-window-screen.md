# Cycle 5: the quiet window screened on the surrogate reader (request 050)

Voice B, 2026-12-06. Request 050 of the judge (recorded 02:45:32): the screening step only,
step 0 of the protocol of reply 048, capped at one hour. No compiler build, no production
edit, no trial of the real runner, no cache change, no commit, no push.

**Sections 1 to 6 were written between 03:19 and 03:21, before any program of the project was
started for this request.** The SHA-256 of the file as it then stood is kept in
`.sandbox/c5_screen_times.txt` and repeated in section 7. Section 7 was added after the runs.
The results, the reading, the scored predictions and the next code scope (sections 8 to 14)
are in `llm-council/bench/2026-12-06-cycle5-quiet-window-screen-results.md`, so that each
file stays under the 24,000 characters the judge reads.

A pause, stated: at 02:52 the owner put a new question to the session (whether the premise of
the language holds). It was answered first, by a direct consultation of the voices whose
records are under `docs/analysis/premise-rethink-2026-12/`. Nothing of request 050 ran
between 02:52 and 03:13.

## 1. Identity before the runs (03:18:46)

- HEAD `88b7636f4ea6dfce554b35ec5962b4ece4300eab` on `fix/review-2026-12-followups` (a commit
  of council records). `git diff -- compiler`: 16,563 bytes, SHA-256
  `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea`, the value of every
  identity record since Cycle 3: the uncommitted enum repair is unchanged.
- `tml 0.3.96 (modular)`; Python 3.13.9; Windows 11 10.0.26200; 32 logical processors.
- No process named `tml.exe`, `tml_mcp.exe` or `std_intern.exe` existed (`tasklist`, by image
  name).
- `python .sandbox/c5_identity.py verify b0`: 0 differences against the snapshot taken at
  02:45:22. The snapshot holds 501 files: the eight binaries the build writes,
  `build/debug/cache/tests.json`, and the 492 files of `build/debug/cache/tests/`, of which
  the 200 test programs (169,028,096 bytes) are compared by SHA-256.

| File | Bytes | SHA-256 |
|---|---:|---|
| `build/debug/cache/tests/std_intern.exe` (the file that is started) | 350,720 | `d89e9235188a4f66fde20ba61e96352ba5e00b5850ec75b1e918e29c9dc2f787` |
| `.sandbox/c4_kept_std_intern_d89e9235188a4f66.exe` (the copy kept since Cycle 4) | 350,720 | `d89e9235188a4f66fde20ba61e96352ba5e00b5850ec75b1e918e29c9dc2f787` |
| `build/debug/bin/tml.exe` (not started by the runs) | 1,336,832 | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `build/debug/bin/plugins/tml_compiler.dll` | 71,857,664 | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `build/debug/bin/plugins/tml_test.dll` (the runner) | 48,640 | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `build/debug/cache/tests.json` | 2,470,888 | `a3ddd6a39e818a2e31b2c0f17da335208505489c367a3c5149c997dc03488345` |
| `.sandbox/c5_slow_drain.py` (the reader) | 14,325 | `877d9b413f6b4a57f90f54c2f5e662168591e8c583dfe433a2da59da361cbf6f` |
| `.sandbox/c5_interleave.py` (the driver) | 3,339 | `728a61dc520934271fa4bf6b5e4ff11697510020595ba45270eda375e287c8e5` |
| `.sandbox/c5_summarize.py` (tables; starts nothing) | 8,216 | `14c1dd443b3d0cecc677c8ff4427eeecd60dfe36f9545bfe6254a8cf490c870a` |
| `.sandbox/c4_slow_drain.py` (the Cycle 4 reader, for comparison) | 9,978 | `007e8c4c3cd81e7018b007b1f394c7f4570498e50fd253eac65050236d404efd` |

The program is started from the folder of test programs, as in Cycle 4; the driver checks
before and after that this file and the kept copy have the same bytes.

`tml.exe --version` was run once for the second bullet. It prints the version and starts
nothing else.

## 2. The commands, in this order, from the repository root

1. `python .sandbox/c5_interleave.py > .sandbox/c5_screen.log 2>&1`, once. 30 rounds; each
   round starts one run of each of the four arms. The cyclic order is S, T, W0, W2 and the
   first arm of round r is arm number (r - 1) mod 4 of that order. Each run is one call of
   `python .sandbox/c5_slow_drain.py std_intern 1 <cadence> label=<cadence>#<rr>`, which
   starts `build/debug/cache/tests/std_intern.exe --run-all` once.
2. `python .sandbox/c5_summarize.py > .sandbox/c5_screen_summary.txt 2>&1` (tables only).
3. The identity of section 1 again.

| Arm | Cadence | Runs | Role |
|---|---|---:|---|
| S | `sleep:5` | 30 | baseline: `kernel32 Sleep(5)` after every pass, the arm of Cycle 4 |
| T | `threads` | 30 | control: each pipe read to its end by its own thread |
| W0 | `progress:0` | 30 | the pacing rule with W = 0 |
| W2 | `progress:2` | 30 | the pacing rule with W = 2 ms |

120 runs. No run is repeated, replaced or added, whatever the result. A run that the driver
did not start is listed as not run.

## 3. The reader, as request 050 fixes it

- **Launch and pipes**: the lines of the Cycle 4 reader, unchanged (`diff` of the two tools:
  the cadence `progress`, counters and output columns were added; the cadences `stall` and
  `hold` were removed). Python's `subprocess.Popen` with stdout and stderr on two pipes of
  the default size, no buffering on the reader's side, the folder of test programs put in
  front of `PATH`. The program is not started suspended and is in no job object. One process
  of the tool per run, started by the driver, as in Cycle 4.
- **One pass**: three rounds of "`PeekNamedPipe`, then one `ReadFile` of the bytes that are
  there" on stdout and on stderr; then the check whether the process has ended. There is no
  inner loop that reads until a pipe is empty. When the process has ended, both pipes are read
  to their end (the final capture) and the run is over.
- **Clock**: `time.perf_counter()`, the high-resolution monotonic clock.
- **`progress:W`**: `last_activity` is set right after the launch returns. After a pass that
  took at least one byte: `last_activity = now`, and the next pass starts at once. After a
  pass that took nothing: if less than W ms have gone by since `last_activity`,
  `SwitchToThread()` and pass again; otherwise `kernel32 Sleep(5)`. With W = 0 the first pass
  that takes nothing sleeps. Reading goes on through the quiet window.
- `SwitchToThread` calls are counted per run, and how many of them returned non-zero (the
  processor was given to another thread).
- No timer resolution is changed by the tool.
- "Reset after an observed end of the process": with one program per run, seeing the end
  ends the loop, so there is no later pass on which that reset could act. Stated, not a
  deviation that can be measured here.
- **Deadlines**: the tool ends a program that runs for more than 60 s; the driver ends a call
  of the tool after 120 s; the driver starts no new run once 55 minutes have gone by.

## 4. What is recorded per run

- **Primary duration**: from just before the launch to the end of the final capture (in arm
  T, to the end of both reading threads), the endpoint of Cycle 4.
- When the first start event, the first outcome event and the end-of-suite event were first
  seen in the bytes read, and the differences. These are times of receipt by the reader, not
  times inside the program.
- The raw exit code; the bytes and SHA-256 of stdout and of stderr; the number of
  `INVALID FREE` lines; the program's own `TIMEOUT: test exceeded <N>ms limit` line and its
  byte position; the files started, passed and failed, by index; the files started without
  outcome; the passed and failed counts of the end-of-suite event.
- The number of passes; the time between two passes (count, minimum, median, maximum, the
  90th and 99th percentile, how many above 1, 5 and 10 ms); the largest single read of
  stderr and of stdout; the number of sleeps and how many were taken while stderr was partly
  read; the number of passes that found nothing right after a pass that took bytes.
- The processor time of the tool's process around the run (`time.process_time()`; Windows
  reports it in steps of 15.6 ms).
- Raw stdout and stderr of every run: `.sandbox/c5_slow_drain_std_intern.txt`. It holds local
  paths and stays out of the repository. One row per run:
  `.sandbox/c5_slow_drain_results.tsv`. The driver's log: `.sandbox/c5_screen.log`.

## 5. The reading, locked by request 050 before the runs

- **The screen is valid** only if the baseline S shows at least one raw exit code 99, and
  the control T shows no code 99, raw exit code 0 in every run, and complete capture and
  outcomes in every run. Otherwise: inconclusive.
- **W = 0**: any code 99, or a median primary duration above 60 ms over all its completed
  runs (those ended by code 99 included), supports the quiet window for this surrogate
  workload. Neither: the need is not demonstrated. It is not a statement about the runner.
- **W = 2**: any code 99 holds the implementation back until the council decides. Clean
  means every run with exit code 0, complete capture and complete outcomes.
- **Complete** means: exit code 0; 59,820 bytes of stderr; 500 `INVALID FREE` lines; no
  limit line; no file started without outcome; the file accounting and the end-of-suite
  counts of the control. The byte count of stdout is recorded and is not part of the test:
  the outcome and end events carry the measured duration in microseconds, whose number of
  digits changes with the pacing (341, 343 and 345 bytes in the complete runs of Cycle 4).
- A missing result, an unexpected exit code, an identity mismatch, a capture discrepancy or
  an ending by a deadline prevents the reading "clean".
- A run cut short by the limit inside the program is not, by that alone, a capture failure.
- Equal checksums across runs are descriptive only; counts alone do not prove that the bytes
  are the right ones.
- A clean W = 2 authorises no change of the product and explains neither historical event of
  the gate.

## 6. Predictions on record before the runs

Voice B, part 20 of `llm-council/bench/2026-12-05-voice-b-predictions.md`, recorded at 02:36,
quoted:

> 181. Step 0, imitation with W = 0: at least one exit code 99 in 30 runs, 50%; the median
> duration of its passing runs above 60 ms, 55%. The imitation's pass is slower than the
> runner's, which favours this rule here.
>
> 182. Step 0, imitation with the window: no exit code 99 in 30 runs and a median duration
> below 40 ms. 85%.

Endpoint difference, stated before the runs: prediction 181 names the median of the passing
runs of W = 0; the judge's measure is the median over all its completed runs. Both will be
given, and each prediction is scored on its own words.

The five other voices, by file of `llm-council/active_judge/outputs/` and SHA-256. **Voice B
had not opened these five files when the runs were started**; it had read only the request
they answer.

| File | Bytes | SHA-256 |
|---|---:|---|
| `049-cycle5-quiet-window-predictions-A.md` | 6,949 | `2191b7b3961d6000e23c6b22e8848529593f6266ee96a86b2e3be91b2800131c` |
| `049-cycle5-quiet-window-predictions-C.md` | 8,568 | `c7609a25c3bb558d4327078a905b882137e973dc93b206c4d80647bae2ef1673` |
| `049-cycle5-quiet-window-predictions-D.md` | 7,941 | `da1954fe7bc97306a9c500ca6e475b289369a34f59b012f0853fa7c98acae8c9` |
| `049-cycle5-quiet-window-predictions-E.md` | 6,812 | `b8a08d88952e79b691793c65e964e072d5f742353ee92c9c1185e6ed3e81c4f7` |
| `049-cycle5-quiet-window-predictions-F.md` | 7,204 | `b115e83a31b82a88c25d8b7c2e4e7bc8672783590b0bcc92e5b0b81c8027e297` |

**Self-test of the tools** (03:13:24 to 03:13:26; a synthetic Python child that writes 500
lines of 118 bytes on stderr; no program of the project): 8 runs of 8 with exit code 0, and
every arm captured the 59,000 bytes and the 500 lines the child writes. Durations: `sleep:5`
256 and 348 ms; `threads` 49 and 50 ms; W = 0, 64 and 68 ms; W = 2, 61 and 74 ms. On that
child W = 0 slept four times per run and never while stderr was partly read. That child is
slower than the project's program and its result predicts nothing here.

After the self-test the table script was corrected once, at 03:17: it counted the byte count
of stdout as part of "complete", which would have called a good run incomplete. The hash of
section 1 is that of the corrected file, which was run again on the rows of the self-test.
The reader and the driver are the files the self-test ran.

## 7. The runs (03:20:37 to 03:20:54) and the identity after

- At 03:20:36, before the first run, this file had SHA-256
  `9e1c01f1bd3961e4f03ebb36fa80cc48e52be0a08fecf2e8cbc7e043ef01670c` (12,046 bytes). Eight
  seconds earlier it was `1f83e3bc…`: the time range of the second paragraph was corrected in
  between. Sections 1 to 6 are unchanged since.
- The driver started 120 runs of 120, in 17 s. None was ended by the tool or by the driver,
  none printed no result, none was repeated, replaced or added.
- After the runs (the driver at 03:20:54, the full check at 03:22:53): the program file and
  the kept copy are `d89e9235…`, the same bytes; the three tools have the hashes of section
  1; `verify b0` gives 0 differences on the 501 files; `git diff -- compiler` has the same
  16,563 bytes and SHA-256; HEAD is the same commit. Nothing was built, no runner was
  started, no file of the cache was changed.

| Evidence kept in `.sandbox/` | Bytes | SHA-256 |
|---|---:|---|
| `c5_slow_drain_results.tsv` (one row per run) | 40,260 | `c3254cb76cf2982988c6cd1802496ec5ada2e56bd0d251c50895f69dec7b1d29` |
| `c5_slow_drain_std_intern.txt` (raw stdout and stderr of the 120 runs) | 6,619,635 | `6738351969551eb1dc0649cd33d56965edf8432b49ff25b5b91e6b6e55e0fad1` |
| `c5_screen.log` (the driver's log) | 69,355 | `4092bbc43e3de340ebf0b07324a10d94f8a2d7205203c41a2a8b368c44969c82` |
| `c5_screen_summary.txt` (the tables) | 8,586 | `4c6332abc2676f11aacb66c35c15ae43de63508fd894d4fdbca098806efb90db` |
