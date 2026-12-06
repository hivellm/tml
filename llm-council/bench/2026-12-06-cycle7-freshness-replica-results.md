# Cycle 7, request 073: the freshness replica, run as locked (2026-12-06)

Voice B's record. Request: `llm-council/active_judge/queue/073-claude.md`. Lock:
`llm-council/active_judge/docs/16-cycle7-freshness-replica-lock.md`. Schedule: section 6 of
`llm-council/active_judge/queue/070-reply.md`. Nothing in the source tree changed, nothing was
built, nothing was committed. R1's gate stays failed as ruled; R2 to R8 and O1 to O5 were not
started. The raw files named here stay in `.sandbox/` and are not copied into the repository.

## 1. Outcome

- FACT: the locked reading gives **(d)**.
- FACT: 18 of 18 scheduled runs completed with exit 0. No original assertion failed in the 378
  executions of the 21 shared cases (21 x 18), and none of the 306 executions of P's 34
  contract cases failed (34 x 9). The locked flag (a `cmd.exe` timing and a drain-child timing
  above their saved maxima in the same run) held in 0 of 18 runs.
- FACT: not (a): no cycle had an affected run of either program. Not (c): no P run was
  affected. Not (b): three runs, all of P, had a compared timing strictly above its saved
  maximum, and (b) requires every run within the saved ranges:
  - cycle 1, slot 2: functional stderr 256 KiB, 68 ms against a maximum of 65;
  - cycle 1, slot 4: functional descendant tail, 331 ms against 330;
  - cycle 3, slot 4: `LaunchEchoAndCaptureStdout` 43 ms against 32 and `LaunchWithExitCode`
    31 ms against 26 (no drain timing above its maximum in that run).
- FACT, disclosed before execution (08:21:45, `.sandbox/c7_073_times.txt`): in the saved
  leave-one-out, 7 of 8 normal runs exceed at least one maximum of the other seven, and 3 of 8
  meet the locked flag; (b) was expected to be rare even on a normal machine. The categories
  were applied as locked; no threshold was changed.
- FACT: the window's pattern did not appear. The slowest single `cmd.exe` launch was 43 ms
  (the window's were 69 to 725 ms, reply 070 section 3); the slowest drain-timing end was 84
  ms against the bound of 600.

## 2. Commands and times

All from the project root. Each run: the driver starts the program by absolute path with the
driver's environment plus `TML_EXPERIMENT_POLL_ARM=w0`, no arguments, working directory the
project root, standard input null, standard output and error to one log, killed at 120 s.

| Step | Command | Time |
|---|---|---|
| start | (note in `.sandbox/c7_073_times.txt`) | 08:12:49 |
| bounds | `python .sandbox/c7_073_bounds.py` | saved 08:14:19 |
| pre-execution note | appended to the times file | 08:21:45 |
| validation | `python .sandbox/c7_073_run.py sac` | 08:21:45 to 08:21:55 |
| preflight and cycles | `python .sandbox/c7_073_run.py schedule` | 08:22:04 to 08:26:23 |
| analysis | `python .sandbox/c7_073_analyze.py` | 08:27:38 |

Execution took 13 min 34 s of the 40-minute cap. Hashes (SHA-256): bounds file `152e386f...`,
parser `7f2ba9bb...` (both checked by the analysis before reading), driver `237adf27...`,
analysis script `81bdf2ea...`.

## 3. Sacrificial validation

- Copies, written then read back: `.sandbox/c7_sac_u.exe` = U plus `c7-sacrificial-u`
  (1,968,656 bytes, `13c87f37...`, written 08:21:46.314); `.sandbox/c7_sac_p.exe` = P plus
  `c7-sacrificial-p` (2,216,464 bytes, `38532fd4...`, written 08:21:46.319). Prefix identical
  to the source, tail exactly 16 bytes, no name holds `_c6_`.
- Runs: U copy 08:21:46.321 to 08:21:50.761, exit 0, 21 of 21; P copy 08:21:50.762 to
  08:21:55.135, exit 0, 55 of 55. Pacing line `w0`; case inventories identical, in order, to
  `.sandbox/c7_r1_base_w0.log` (U) and `.sandbox/c7_r1_second_w0_1.log` (P); all 18 compared
  timings present; no error line. Loading, structure and routing checks passed: the drain
  children start from the running file, and every exact-bytes and exit-code assertion held.
- Process checks before and after: no fixture process, no build or test, no `tml.exe`. The
  copies were deleted at 08:21:55.95.
- Warming risk, recorded: the two runs executed the same code as U and P from other files
  shortly before cycle 1 (they ended at 08:21:55, 16 s before cycle 1's writes and 63 s
  before its first run); they may warm shared state (`cmd.exe` and system libraries, the file
  cache of the sources, any scanner state not keyed to a file's content), so cycle 1 was not
  cold in that sense. The scheduled files had other tails, hence other content hashes.
- FACT outside the locked design: the U copy ran 7 ms after its write and the P copy 4.4 s
  after its; both were normal, except the U copy's descendant tail at 333 ms (maximum 330).

## 4. Preflight (08:22:04 to 08:22:05)

- U `.sandbox/c7_fixture_before_r1.exe`: 1,968,640 bytes, `e248d91e...`, matches.
- P `build/debug/bin/tml_process_tests.exe`: 2,216,448 bytes, `2ede8939...`, matches; written
  07:46:01.375.
- Archive `build/debug/lib/libtml_cli.a`: 202,625,222 bytes, written 07:46:00.164, SHA-256
  `f80e64d03a19b9ed...` (first hash taken; size and write time match the R1 record).
- Free space 555 GB. No fixture process, no build or test, no `tml.exe`.

## 5. The three cycles

Files per cycle k, written in this order: `.sandbox/c7_rep_<k>.a` (archive plus
`c7-073-replicaa<k>`), `.sandbox/c7_rep_u<k>.exe` (U plus `c7-073-replicau<k>`),
`.sandbox/c7_rep_p<k>.exe` (P plus `c7-073-replicap<k>`). After the six runs each file was read
back; every hash equalled the expected one; then the three were deleted.

| Cycle | Writes (archive, U, P) | First run (after last write) | Order | Runs | Load before / after (%) | Deleted |
|---|---|---|---|---|---|---|
| 1 | 08:22:11.679, .681, .684 | 08:22:58.684 (47.000 s) | U P U P U P | to 08:23:25.216 | 64 74 51 / 60 65 62 | 08:23:31.57 |
| 2 | 08:23:37.690, .692, .694 | 08:24:24.695 (47.001 s) | P U P U P U | to 08:24:51.294 | 54 49 69 / 60 73 65 | 08:24:57.68 |
| 3 | 08:25:03.782, .784, .786 | 08:25:50.787 (47.001 s) | U P U P U P | to 08:26:16.999 | 72 56 55 / 68 62 56 | 08:26:23.39 |

Hashes (expected = on disk after the cycle): cycle 1 archive `fdcb5e57...`, U `bc476eb6...`,
P `4343b2bd...`; cycle 2 `38a5b0ad...`, `efb21d64...`, `5a8a2888...`; cycle 3 `5817d0fe...`,
`a0c1876f...`, `e524cb4a...`. Process check after each cycle: none found.

## 6. The 18 runs

Logs: `.sandbox/c7_073_c<k>_r<slot>_<u|p>.log`. Every run: exit 0, every case passed, pacing
`w0`, run time 4.28 to 4.59 s, fixture total 4,254 to 4,530 ms.

| Cycle | Slot | Program | Start | Total (ms) | Above a saved maximum | Flag |
|---|---|---|---|---|---|---|
| 1 | 1 | U | 08:22:58.684 | 4,301 | none | no |
| 1 | 2 | P | 08:23:03.033 | 4,468 | stderr 256 KiB 68 / 65 | no |
| 1 | 3 | U | 08:23:07.550 | 4,471 | none | no |
| 1 | 4 | P | 08:23:12.137 | 4,347 | descendant tail 331 / 330 | no |
| 1 | 5 | U | 08:23:16.501 | 4,303 | none | no |
| 1 | 6 | P | 08:23:20.821 | 4,378 | none | no |
| 2 | 1 | P | 08:24:24.695 | 4,308 | none | no |
| 2 | 2 | U | 08:24:29.151 | 4,530 | none | no |
| 2 | 3 | P | 08:24:33.730 | 4,255 | none | no |
| 2 | 4 | U | 08:24:38.008 | 4,351 | none | no |
| 2 | 5 | P | 08:24:42.376 | 4,254 | none | no |
| 2 | 6 | U | 08:24:46.749 | 4,527 | none | no |
| 3 | 1 | U | 08:25:50.787 | 4,383 | none | no |
| 3 | 2 | P | 08:25:55.223 | 4,364 | none | no |
| 3 | 3 | U | 08:25:59.635 | 4,290 | none | no |
| 3 | 4 | P | 08:26:03.942 | 4,347 | `cmd.exe` 43 / 32 and 31 / 26 | no |
| 3 | 5 | U | 08:26:08.310 | 4,263 | none | no |
| 3 | 6 | P | 08:26:12.590 | 4,392 | none | no |

Ranges over the 18 runs:

- Values behind the original assertions: drain-timing ends (bound under 600 ms) stdout 28 to
  65, stderr 20 to 60, both 20 to 84; descendant tail (bound 250 to 1,800 ms) 319 to 331;
  slowest quiet child of eight (bound 600 ms) 131 to 135; the silent-sleeper case 512 to 613
  ms and the time-out case 2,011 to 2,024 ms (case durations; the asserted elapsed times are
  inside them).
- `cmd.exe` controls (ms): echo 25 to 43, exit code 20 to 31, stderr 19 to 23, environment
  23 to 30, not-done check 24 to 31, concurrent launches 112 to 133, elapsed 24 to 28.
- Below a saved minimum: 15 of 18 runs had at least one value under the lowest saved one
  (reported only; it changes no category).

## 7. Forecasts scored

Observed category (d). Brier score over the four categories (0 is perfect, lower is better)
and the natural log of the probability given to (d):

| Voice | (a) | (b) | (c) | (d) | Brier | ln p(d) |
|---|---|---|---|---|---|---|
| E | .20 | .55 | .03 | .22 | 0.952 | -1.51 |
| C | .23 | .57 | .04 | .16 | 1.085 | -1.83 |
| A | .20 | .60 | .03 | .17 | 1.090 | -1.77 |
| D | .24 | .56 | .05 | .15 | 1.096 | -1.90 |
| F | .22 | .60 | .03 | .15 | 1.132 | -1.90 |
| B | .30 | .55 | .03 | .12 | 1.168 | -2.12 |

Every voice's modal forecast was (b). The (d) mass of A, D and F named stops and invalid runs
as its main source; A also named "one cycle producing out-of-range values but not two". None
of the stop rules fired; (d) came from the strictness of reading (b).

Coupling forecasts ("`cmd.exe` inflates in every run where children inflate"), on the locked
operational reading (above the saved maximum): a drain child was above in 2 runs (cycle 1,
slots 2 and 4, by 3 and 1 ms), and the `cmd.exe` controls were above in neither, so the
statement fails. Squared error: A (.55) 0.30, D (.70) 0.49, C (.72) 0.52, E (.75) 0.56,
F (.78) 0.61, B (.80) 0.64. Voice B's 245 also fails on the wider reading (outside the range,
above or below): children outside in 13 runs, `cmd.exe` outside in 8 of them. FACT: no child
or launch slowed at the window's scale (several times normal), so the coupling at that scale
was not tested.

## 8. Deviations

1. The runs were started by a Python driver (absolute path, standard input null) instead of
   Git Bash with a relative path; the variable, the absence of arguments, the working
   directory and the single log are as in the original command.
2. Load: three samples per cycle before the writes, so that the 47 s interval stayed free of
   extra work, and three after the six runs; one PowerShell process per set, about 2 s apart.
3. The process check used `tasklist`, plus the command line through CIM for any `tml.exe`;
   none was present.
4. After each cycle the three files were read back and hashed before deletion, for the
   hash-mismatch stop; this ran after the runs, outside the 47 s interval.
5. The sacrificial copies were read back right after their writes and deleted after the
   validation; neither belongs to the schedule.
6. The archive had no saved hash; its first hash was taken in the preflight, with its size
   and write time matched to the R1 record.
7. The 47 s were measured from the close of the last write (the P copy) to the first launch.

## 9. Facts and hypotheses apart

Facts: under the replica as run, no run of either program came near the window's values, and
every original assertion held in all 18 runs. The replica differs from the window in ways
this record cannot remove: the build itself (compiler, archiver and linker processes, the
build script's later steps) did not run; the archive was copied by a script; the scanner's
configuration was not inspected; the load of the window was not reproduced.

Not claimed: sufficiency, historical cause, or any clearance. With (d), the locked reading
licenses no statement about the freshness branch. Hypotheses that remain open, untested
here: a machine-wide transient unrelated to file freshness (consistent with the slow
`cmd.exe` launches inside the window, not established); freshness at another delay or with
the real build processes.

## 10. Raw files (`.sandbox/`)

`c7_073_times.txt`; `c7_073_bounds.json`, `c7_073_bounds.txt`, `c7_073_bounds.py`,
`c7_073_lib.py`; `c7_073_run.py`, `c7_073_sac.json`, `c7_073_sac_u.log`, `c7_073_sac_p.log`,
`c7_073_sac_driver.log`; `c7_073_schedule.json`, `c7_073_schedule_driver.log`, the 18 run
logs; `c7_073_analyze.py`, `c7_073_analysis.json`, `c7_073_analysis.txt`;
`c7_073_script_hashes.txt`.
