# Cycle 6: proposed runnable protocol for the validation of W0 (voice B, reply 058)

Recorded 2026-12-06. A proposal only: nothing here has been written, built or run. The
source for every statement about the code is `2026-12-06-cycle6-feasibility.md` (cited as
"feasibility §N"). Voice B's predictions for this protocol are part 22 of
`2026-12-05-voice-b-predictions.md`, recorded before any of it runs. Code work goes to
agents; builds only through `scripts\build.bat`; scratch only as single files in the
existing `.sandbox/` folder; no new folder anywhere, no repository copy, no commit, no push.

## 0. Arms, binaries and what stays fixed

- O: the binaries of record (v0.3.96): `tml.exe` `59f396b9…`, `plugins/tml_compiler.dll`
  `fa0fc7b3…`, `tml_test.dll` `6ff6cf1b…` (all under `build/debug/bin/`). Compatibility
  reference only: no trace, classification only.
- old and W0: one experimental build, the same files for both; `TML_EXPERIMENT_POLL_ARM=old`
  or `w0`, `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_<stage>_trace_<arm>_<n>.txt` in both.
  Stage B1 uses `x1` (kept as `.sandbox/c5_bin_x1__plugins__tml_compiler.dll` `d1f3d0d2…` and
  `.sandbox/c5_bin_x1__tml_test.dll` `a103c478…`). Stage C uses `x2` (section 3).
- The old arm makes the committed decision (feasibility §5); it differs from HEAD by one
  `pending_output_bytes()` call per running program per pass, by counters, and by the trace,
  which both arms carry.
- `build/debug/cache/tests.json` (in place now, SHA-256 `a3ddd6a3…`) is parked as
  `.sandbox/c6_tests_cache_original.json` for every stage and put back after, as in Cycle 5.
  A trial `tests.json` a run writes is removed before the next.
  With no `tests.json`, a program whose `build/debug/cache/tests/<name>.exe` exists is started
  as it is (feasibility §2).
- The cache folder holds 496 files, 201 programs, 193.9 MB; its limit is 512 MB
  (`TML_CACHE_TESTS_CAP_MB`), checked at the end of every `tml test`. Stop at 450 MB.

## 1. Stage B1: the blocker, through the real runner (no compiler build)

### 1.1 Preparation (agent; about 30 to 60 minutes)

1. `compiler/tests/testing/testing_process_drain_test.cpp`, in `main` before
   `InitGoogleTest`: if the file name of `self_path()` contains `_c6_`, the text after it is a
   role; `--run-all` or `--test-index=N` selects the mode. The role writes fixed bytes with
   `WriteFile` to the standard handles and returns its exit code. An unknown role or mode
   writes `C6-UNEXPECTED <role> <arguments>` CR LF to standard error and exits 97. Nothing
   else in the file changes. Build the target `tml_process_tests` (about 35 s); run it once as
   usual (its own cases green).
2. Placeholders: one file `compiler/tests/runner_output_burst/c6_<role>.test.tml` per role,
   a valid one-test file whose test prints `C6-PLACEHOLDER-COMPILED`. It exists only so that
   the runner finds a suite; if the runner ever builds it, the copy of section 1.3 is
   overwritten and the run stops (S1).
3. Copies: `build/debug/cache/tests/compiler_runner_output_burst_c6_<role>.exe`, byte copies
   of `build/debug/bin/tml_process_tests.exe`. The driver refuses an existing name.
4. Oracle: `.sandbox/c6_make_oracle.py` writes, from the table of 1.2 only, the expected
   bytes of each stream as single files `.sandbox/c6_oracle_<role>_<mode>.<out|err>`, their
   FNV-1a 64, and the expected report line per role.
5. Driver: `.sandbox/c6_runner_stage.py`, built from `.sandbox/c5_runner_series.py`
   (`c7160571…`): runs, identity checks, parking, restoration, a log per run.

### 1.2 The roles and their bytes

Lines end with CR LF, as the dispatcher's lines reach the pipe (feasibility §4).

- SS `{"event":"suite_start","name":"c6","test_count":1,"file_count":1}`
- TS `{"event":"test_start","index":0,"name":"c6_case","file":"c6_case.test.tml"}`
- TP `{"event":"test_pass","index":0,"duration_us":1000}`
- SE `{"event":"suite_end","passed":1,"failed":0,"crashed":0,"timed_out":0,"skipped":0,"duration_us":1000}`
- OUT(k), ERR(k): `c6 out <role> line <k, 4 digits> ` (or `err`) filled with `.` to 98
  characters, then CR LF: 100 bytes.
- TAIL_OUT `c6-tail-out <role>`, TAIL_ERR `c6-tail-err <role>`: no line end.

| Role | `--run-all` | `--test-index=0` | Correct outcome | Outcome the code gives |
|---|---|---|---|---|
| `g217_ok` | out SS TS OUT1-3 TP SE TAIL_OUT; err ERR1-2 TAIL_ERR; exit 0 | unexpected (97) | pass | pass, duration 1000 |
| `g217_exit3` | the same bytes; exit 3 | unexpected (97) | not a pass | pass, duration 1000; status unreported (G-217) |
| `retry_ok` | out SS; err ERR1; exit 3 | out TS TP; exit 0 | pass | started again once, pass |
| `retry_exit3` | as `retry_ok` | out TS TP; exit 3 | not a pass | started again once, pass (G-217, one-test path) |
| `silent_exit0` | nothing; exit 0 | unexpected (97) | not a pass (no outcome) | pass, duration 0 (G-220) |
| `unresolved_exit3` | out SS TS; err ERR1-2 TAIL_ERR; exit 3 | unexpected (97) | crash | crash, error "[X003] CRASH: " + the exact standard error |

The pass of `g217_ok` with duration 1000 is the proof that the runner parsed the synthetic
events; a pass with duration 0 would come from the no-event branch (feasibility §1).

### 1.3 Runs

Command, from the project folder, console to `.sandbox/c6_b1_<arm>_<n>.log`:

    build/debug/bin/tml.exe test --filter=runner_output_burst/c6_ --no-suite --no-fail-fast --no-color --output json:.sandbox/c6_b1_<arm>_<n>.json

Order: O three times (binaries of record in place); then the two `x1` libraries copied into
place and checked by hash; then old, W0, old, W0, old, W0; then the libraries of record
copied back and checked. Nine runs; each starts the six programs at once and re-runs the two
`retry_` roles.

Per run, before and after: SHA-256 of `tml.exe`, both libraries and every copy; no
`tests.json` in place; for each of the six names the log line `Suite <name> exe found on disk
(skip recompile)`; no build line. Read from the report: passed, duration, error and exit code
per role; from the trace (old and W0): `exit`, `class`, `requeued`, byte counts and FNV per
program; compared with the oracle. FNV equality is a diagnostic; the byte verdict needs the
export of stage C.

### 1.4 Restoration

Delete exactly the six copies (after checking their hash) and the six placeholders; put the
parked `tests.json` back and check `a3ddd6a3…`; check the libraries of record in place; the
cache folder has its file count, size and newest file time of before the stage.

Cost: about 15 minutes with swaps and restoration.

## 2. Stage B2: the permanent burst test, warning-free with the tracker on

1. Agent: rewrite `compiler/tests/runner_output_burst/output_burst.test.tml` (uncommitted, of
   Cycle 5) to one test function that runs 100 rounds of ten `println` calls with ten
   different literals of 98 characters each: 1,000 lines, 100,000 bytes, about 25 pipe-fills.
   No concatenation, interpolation, number formatting, logging or library call; the docs are
   consulted before the file is written.
2. Build it once with the binaries of record and `tests.json` parked:
   `tml test compiler/tests/runner_output_burst/output_burst.test.tml --no-suite --no-fail-fast
   --no-color` (a setup run, not counted). Record the program's SHA-256
   (`compiler_runner_output_burst_output_burst.exe`, by feasibility §2) and remove the trial
   `tests.json`.
3. Smoke: three direct runs of that program with `--run-all`, both pipes read by threads of a
   Python script. Pass: exit 0; standard error 0 bytes; standard output is exactly SS, TS, the
   1,000 payload lines, a `test_pass` line and a `suite_end` line, where only the two
   `duration_us` numbers are free (the expected SS and TS are built from the source and the
   dispatcher's formats; the agent reads how the dispatcher writes the `file` field before
   writing the oracle). Any byte on standard error stops the design of the test: no
   suppression, no tracker change, no library repair.

Cost: about 15 minutes including the agent's edit.

## 3. Stage C: several programs at once, old rule against W0 (build `x2`)

### 3.1 The additions to the trace (agent; `testing_coordinator.cpp`, inside `if (tracing)`)

- Stamps on `std::chrono::steady_clock`, relative to one stamp at the start of the loop:
  `t_launch` right after `Process::launch` returns (441); for each `is_done()` call (497) one
  stamp before and one after; kept per program: first false, last false, the true call; for
  `read_stdout`/`read_stderr` calls that return bytes (483-492): first and last bracket per
  stream, and every bracket of the quiet child (section 3.2, child a); after an `is_done()`
  that returned false, whether `pending_output_bytes()` was above 0.
- Export: at 519-531, where the buffers are final, copy `accumulated_stdout` and
  `accumulated_stderr` with the program's launch number, name and test index into memory;
  after the loop (after 892) write them to one file `<trace>.raw` per run (a header line, then
  the bytes, per stream). No file write is added inside the loop.
- No change to reads, waits, the pacer, launch order or classification. Build `x2` through
  `scripts\build.bat` (about 40 s); keep its two libraries as
  `.sandbox/c6_bin_x2__plugins__tml_compiler.dll` and `.sandbox/c6_bin_x2__tml_test.dll`;
  put the libraries of record back after the stage.

### 3.2 The children (eight per run, launch order fixed by name)

Programs start in the order of their names (suites are sorted), at about 9 ms each, and
nothing is read until all are started (G-219, file 24).

| Name | Child | Bytes; exit |
|---|---|---|
| `c6_cc_a_quiet` | fixture role | out SS TS; then ERR1-10, one every 40 ms; out OUT1 TP SE; exit 0 |
| `c6_cc_b_noisy_out` | fixture role | out SS TS OUT1-2621 TP SE; exit 0 |
| `c6_cc_c_noisy_err` | fixture role | out SS TS; err ERR1-2621; out TP SE; exit 0 |
| `c6_cc_d_noisy_both` | fixture role | out SS TS; OUT k and ERR k alternately, k = 1-1311; out TP SE; exit 0 |
| `c6_cc_e_tail` | fixture role | out SS TS TP SE TAIL_OUT; err TAIL_ERR; exit 0 |
| `c6_cc_f_crash` | fixture role | out SS TS; err ERR1-3 TAIL_ERR; exit 3 |
| `c6_cc_g_limit` | a TML test, built once: one function that sleeps 1 s and writes nothing | its own SS and TS; the watchdog line; exit 99 |
| `c6_cc_h_tmlburst` | a copy of the B2 program | as B2; pass, or ended by the limit |

The TML burst child goes last so that G-219 cannot starve it; the quiet child goes first.
The limit child's source is a real test file (built in one setup run, then started from the
cache); the others have placeholders and copies as in stage B1.

### 3.3 Runs

- Burst test alone, 10 runs per arm, interleaved:
  `tml test --filter=runner_output_burst/output_burst --no-suite --no-fail-fast --no-color --output json:...`
- Batch, 20 runs per arm, interleaved old, W0, old, W0:
  `tml test --filter=runner_output_burst/c6_cc_ --no-suite --no-fail-fast --no-color --output json:...`
- Identity and route checks as in 1.3, for all eight names.

### 3.4 What each run must show (all preregistered; zero tolerance)

- Bytes: each fixture child's exported streams equal its oracle files byte for byte. The burst
  child: standard output equal line for line, the two durations free; standard error empty.
  The limit child: standard output equal to its own SS and TS; standard error one line of the
  form `HH:MM:SS.mmm FATAL [test] TIMEOUT: test exceeded 100ms limit — killed` CR LF (73
  bytes); this is a check of origin, not of equality.
- Outcomes (report): a, b, c, d, e pass with duration 1000; f crash with the exact standard
  error; g the exit-99 text, from the watchdog by the four signs of feasibility §7; h pass
  under W0; no unexpected re-run; no pass counted twice.
- Overlap: for each pair of the quiet child with b, c and d, max(`t_launch`) <= min(stamp
  before the last `is_done()` that returned false) (feasibility §9). Reported: the largest
  number of children shown alive at one instant.
- Service: at least one bracket of a delivery of the quiet child's standard error lies inside
  its overlap with a noisy child. It shows draining while both lived, not when the bytes were
  written.
- Recorded, not gated: elapsed time, runner thread time, passes, sleeps, the longest gap per
  child, the largest read, end handling. No load threshold is proposed for the batch.

### 3.5 Stop rules

- S1 an identity changes, something is built, or the cache folder passes 450 MB: stop,
  restore, report.
- S2 any byte or outcome mismatch of a fixture child in the old arm: the route or the export
  is wrong, not W0; stop.
- S3 a mismatch in W0 only: complete the 20 runs; the verdict follows the locked rule (a new
  capture or status mismatch against a passing baseline is a reject).
- S4 overlap not shown in at least 3 of the first 5 runs: stop; the concurrency coverage is
  reported as not obtained; no limit or watchdog change to force it.
- S5 50 minutes elapsed: stop with all artifacts.
- S6 a run longer than 5 minutes is ended; two such runs: stop.

Cost: agent about 40 to 60 minutes; build 40 s; runs about 60 x 6 s plus checks, about 20 to
30 minutes. Zero mismatches in 20 runs bound the per-run rate of a mismatch below about 14%
(95%); 30 runs would bound it below 10%.

## 4. Stage D: the cleaned patch (build `x3`)

1. Agent: remove `rule_from_environment`, the old and W2 rules, the counters, `note_launch`,
   the whole trace with the stamps and the export, and the `<windows.h>` include if only the
   trace uses it; keep the progress flag, `pending_output_bytes()` and the W0 decision (no
   pause after a pass with progress or an end; else the 5 ms sleep). Adapt the fixture file,
   which reads `rule_from_environment()` in `main` (706); remove the `_c6_` roles (test
   machinery of this cycle only). Keep the literal burst test.
2. Build `x3` (compiler and fixtures, about 75 s).
3. Check: no source line names `TML_EXPERIMENT_POLL_ARM` or `TML_EXPERIMENT_POLL_TRACE`; one
   run with both set writes no trace; the fixture target green three times; the B1 roles and
   the batch through `x3` with the `x2` copies, classification equal to `x2` under W0 in 3 and
   10 runs, crash text exact; the burst test alone 10 times; interning 20, silent control 10,
   MessagePack 10, by classification.

What `x3` cannot show (feasibility §10): non-event standard output; the standard error of a
passing, failing or exit-99 program; the status of a program whose tests all reported;
passes, sleeps and thread time. So these locked gates cannot be measured on the cleaned build
as worded: "raw exit0 and 59820 stderr bytes", "stderr byte counts must not fall below A",
"silent passes/second <=1.5 times A", the CPU gate against A (there is no A in `x3`). "raw99"
can be read from the exit-99 text. Their last measurement is on `x1`, and plan 12 forbids
taking it for `x3`. No replacement is proposed; the judge or the owner decides between
recording the gap and authorising a permanent observation in the report (new scope).

## 5. Staging

Blocker first: B1 and B2 in one request (preparation, then the nine runs and the smoke).
Then a decision point. If B1 shows G-217 in O and in both arms, the contract blocks
production acceptance, and nothing in this cycle may repair it or narrow the contract; stage C
is then retention evidence only: run it if the judge wants the concurrent coverage the
retained candidate lacks, not to reach acceptance. Stage D only after a decision that makes
acceptance possible. The full matrix at once would spend about two hours on a result B1 can
decide in fifteen minutes.
