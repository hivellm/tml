# Cycle 5, request 053: the coordinator repair prepared, part 2 of 2 (2026-12-06)

Sections 7 to 12 of `llm-council/bench/2026-12-06-cycle5-production-preparation.md`: the two TML tests,
the prepared measurement, the readings of the contract and the points for the judge, the end state,
what was executed and what was not, the cost.

## 7. The two TML tests

**The output-burst regression** (permanent, uncommitted):
`compiler/tests/runner_output_burst/output_burst.test.tml`, 3,013 bytes,
SHA-256 `a9ca4b51b875773e…`, alone in a new folder, so it is its own suite
(`compiler_runner_output_burst`) and its own program. One test function
writes 500 lines of 117 characters to stderr through `std::log::warn` and
asserts the count. It relies on no library defect and on no runtime warning;
the writer is the one the interning warnings went through (FACT, read in the
runtime source: two `fprintf` calls per line on stderr, which the runtime
neither buffers nor flushes).

- Expected from the test's own lines: 500 lines, **59,500 bytes** on Windows
  (119 a line with CR LF). INFERRED: the line end is CR LF, from the saved raw
  output of the screen, where the same writer's lines are 119 bytes; stderr is
  never switched to binary mode. NOT VERIFIED: whether the program adds a
  memory report to stderr after the test; the total for a complete run is to
  be read from arm A.
- "Output and outcome checked": the outcome is the runner's verdict and the
  raw exit code; the output is the stderr byte count in the trace line. The
  test cannot check its own captured output.
- FACT: it type-checks on the experimental compiler (`tml check`, exit 0,
  04:07). **It was not built and not run.** NOT VERIFIED: its failure rate
  under the old rule (expected near the interning test's).
- Selected by `--filter=runner_output_burst`.

**The silent control** (scratch, not for the tree):
`.sandbox/c5_silent_control.test.tml`: one test function that calls
`thread::sleep_ms(1000)` and writes nothing. It type-checks (exit 0). Not
built, not run.

FACT (read in the CLI and discovery code): `tml test` cannot run a file from
`.sandbox/`. A positional argument is a substring pattern, and discovery never
enters that folder. For the measurement the driver copies the control, as one
file, beside the burst test for the length of its step and removes it again;
`--no-suite` gives the copy a program of its own. No directory is created.
NOT VERIFIED: the program's name (the tool finds it by its text) and that
`--no-suite` runs through the same loop; each run's trace line shows it or
shows its absence.

A trap, FACT: with no `tests.json` in place a suite whose program is on disk
is started as it is. After an edit of either test its program file must be
removed by name first.

## 8. The measurement, prepared and not run

Three scratch tools in `.sandbox/` (no local path in what they print):
`c5_runner_series.py` (one series of runner runs; stops if the program on
disk was not simply started again), `c5_production_driver.py` (the order of
the contract), `c5_trace_summary.py` (the counts per arm from the trace
files).

```
python .sandbox/c5_production_driver.py check
python .sandbox/c5_production_driver.py interning
python .sandbox/c5_trace_summary.py std_intern
python .sandbox/c5_production_driver.py msgpack
python .sandbox/c5_production_driver.py burst
python .sandbox/c5_production_driver.py silent
python .sandbox/c5_production_driver.py target
python .sandbox/c5_production_driver.py restore
```

- `interning`: three blocks of O 10, A 10 and the two candidates 20 each
  (W0 then W2 in blocks 1 and 3, W2 then W0 in block 2): O 30, A 30, W0 60,
  W2 60. Before O the binaries of record are put in place, before A the
  experimental ones (copies checked by hash, file times kept). Each run is the
  command of Cycle 4, `build/debug/bin/tml.exe test
  --filter=lib/std/tests/intern/ --no-fail-fast --no-color`; arm O sets
  nothing; A, W0, W2 set `TML_EXPERIMENT_POLL_ARM` to `old`, `w0`, `w2` and
  `TML_EXPERIMENT_POLL_TRACE` to one file per run.
- Per run the series records: the runner's exit code, wall time and processor
  time (kernel plus user of the runner process), the "exe found on disk" line
  and the "need recompilation" count, the time-limit text, the duration the
  runner saves, the hash the runner writes, the program file's SHA-256 after
  the run, the folder's file count and bytes, the trace lines. It removes the
  `tests.json` a run wrote before the next run.
- `msgpack`, `burst`, `silent`: A, W0, W2, 10 runs each, experimental binaries.
  The first run of `burst` and of `silent` lets the runner build the program
  and is not counted.
- `target`: the fixtures binary once under `old`, three times under `w0`,
  three times under `w2`.
- `restore`: the binaries of record and the original `tests.json` back,
  checked against `b0`. The programs of the two new tests stay in the folder
  of test programs; the control's is then removed by name.

Estimated: 180 interning runs at about 3 s each, 9 minutes; the three other
series about 2 minutes each; seven target runs about 1 minute; in all about 20
minutes of running.

## 9. Readings of the contract, and points for the judge

**READING.**

- R1. A "time-limit ending" in arm O is the time-limit text of the report
  (O has no trace). In arm A it is the raw exit code 99 of the trace line, and
  the text is recorded beside it.
- R2. A candidate's 60 runs are judged on the trace line (raw exit code,
  stderr bytes) and the report; a run with no trace line is a missing outcome.
- R3. MessagePack: each run's raw exit code, class and stderr bytes are kept
  as observed. "Not below A" is read as: the same set of raw exit codes as A,
  and no run with fewer stderr bytes than A's smallest.

**OPEN, none of them stops the measurement.**

- O1. **The silent-polling gate decides W2 before any run.** The window lets
  the loop pass and yield for 2 ms after a launch and after each output of the
  program. A silent control lasts a fraction of a second and writes a few
  lines, so its passes per second under W2 will be several times A's about 64,
  by construction and not by a defect. As written, W2 can at best be "revise,
  processor-only". Voice B proposed that gate (feasibility record, section 9)
  and did not see this then; it is on record in prediction 203 before any run.
  The judge may keep the gate as it is; voice B only reports that its result
  for W2 is known in advance. The processor-time gate (A plus 100 ms) measures
  the cost the passes-per-second gate was meant to bound.
- O2. Two or three timing failures in the three target runs of a candidate
  have no class in the contract ("revise" names one failure).
- O3. The contract gives the output-burst regression no sample count and no
  gate. Prepared: 10 runs in each of A, W0, W2, reported without a verdict.
- O4. The default of the experimental build is the old rule, so the
  output-burst regression is expected to fail about half the time until a rule
  is retained and made the default. It must not be committed, and no gate may
  count it, before that.
- O5. The processor time of the runner process for one run was 2,234 ms in
  the instrument check (discovery and hashing dominate). A limit of plus
  100 ms is about 4% of that; the spread between O and A will show whether the
  measure can carry it.
- O6. The silent control runs with `--no-suite` (section 7), a different
  command from the interning runs, the same in its three arms.

## 10. End state

- FACT (04:07:26): the binaries of record are in place again; against `b0` the
  only difference is `tests.json`, which stays set aside on purpose until the
  measurement: with none in place no runner deletes a program. The folder of
  test programs holds the same 492 files.
- The experimental library exists as the two kept files and is put in place by
  the driver. The source tree holds the change; INFERRED: the next
  `scripts\build.bat` links it in place again, so nothing is built between now
  and the measurement.
- The enum repair is untouched: the diff of its two files is the same 16,563
  bytes, `7e1b8ede5ee2e562…`. The whole compiler diff is now 33,764 bytes,
  `e21ac078f2cbf300…`. The five enum regression files are unchanged and
  uncommitted. Nothing was committed or pushed; no branch, worktree, copy or
  temporary directory was made; `.env` was not read; `compiler-tml/` was not
  touched.
- New in the tree, all uncommitted: the header, the fixtures file, the folder
  `compiler/tests/runner_output_burst/` with one file. Changed: three runner
  files and `compiler/CMakeLists.txt`.

## 11. What was executed, and what was not

Executed:

- `scripts\build.bat` three times (the compiler once, the fixtures target
  twice). Each call starts the compiler it built once for `ir-diff` (section 5).
- The fixtures binary twice under the old rule (21 cases each), and twice with
  `--gtest_list_tests` under `w0` and `w2`, which prints the rule and runs no
  case.
- `tml check` on the two TML files.
- **One runner run as an instrument check** (04:07:11): the experimental
  build, old rule, trace on, on the unrelated program `std_events`
  (`--filter=lib/std/tests/events/`), through the series tool. Result: 9 tests
  passed; the program was started from disk, nothing was built, program file
  and folder unchanged; the runner wrote the compiler hash `7e44175400000031`,
  equal to the offline value; the trace file holds one `poll_trace` line
  (exit 0, class passed, 1,853 stdout and 1,147 stderr bytes, 2 passes) and
  one summary line (2 passes, 1 sleep, 0 yields). It is no comparison run and
  says nothing about any candidate.

**Not run:** the interning program in any arm (0 of 180); MessagePack (0 of
30); the output-burst regression (not built); the silent control (not built);
the fixtures under `w0` or `w2` (0 of 6); the driver's steps other than
`check`; the full test suite; `/verify`. The series tool was extended after
the instrument check (`extra-arg`, `auto:`) and has not run in that form.

NOT VERIFIED besides: the UNIX half; the trace under `w0` and `w2` (the
same code, a different rule); the runner's behaviour with two calls of the
loop in one run (the summarizer adds their summary lines up).

## 12. Cost

From 03:41:20 to 04:11: about 30 minutes of the hour. Three parallel
workers wrote the code (about 9, 12 and 13 minutes each); the compiler build
took 40 s and each fixtures build about 30 s.
