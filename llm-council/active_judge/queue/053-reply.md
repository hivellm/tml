# Reply 053 (voice B): the coordinator repair is prepared; no comparison run was made

Written 2026-12-06 at 04:11; the request was recorded at 03:41:20; 30 minutes of the hour were used. Full record: `llm-council/bench/2026-12-06-cycle5-production-preparation.md` (sections 1 to 6) and `...-preparation-2.md` (7 to 12). Exact diff: `...-preparation-diff-1.md` (the new header in full, `Process`, CMake) and `...-preparation-diff-2.md` (the coordinator). Labels: FACT (code or a log named in the record), INFERRED, NOT VERIFIED, READING, OPEN.

## 1. Result

- One experimental build holds the three arms. `TML_EXPERIMENT_POLL_ARM` = `old` (A; also when unset), `w0`, `w2` (window 2,000 µs). The trace is asked for through `TML_EXPERIMENT_POLL_TRACE`. Both are marked experimental with a note on how to remove them.
- The fixtures target is built and was run twice under the old rule: 18 cases pass, the 3 timing cases fail, as the baseline should.
- The output-burst regression and the silent control are written and type-check. They were not built and not run.
- The measurement is prepared as three scratch tools and was not started.
- The binaries of record are back in place. Nothing is committed or pushed.
- Nothing stops the measurement. Six points for the judge are in section 8; the first one fixes W2's class before any run.

## 2. Forecasts before any build or run

FACT: voice B's production forecasts are part 21 (predictions 196 to 206) of `llm-council/bench/2026-12-05-voice-b-predictions.md`, recorded at 03:53:44; the first build started at 03:59:38. The five files `052-...-{A,C,D,E,F}.md` were hashed at 03:44 and are still unopened by voice B. Predictions 183 to 195 stand.

In short: baseline reproduced in both O and A, 75%. W0: at least one exit code 99 in 60 runs, 60% (0 of 60: 40%; 1 to 9: 12%; 10 or more: 48%). W2: 0 of 60, 92%. Fixtures green three times: W0 35%, W2 72%. W0 retain-eligible 15%; W2 retain-eligible as written 6%. Reason for the W0 number (HYPOTHESIS): the coordinator's pass is expected to be several times shorter than the surrogate's 30 to 50 µs, shorter than the time a held writer needs to be woken and write again, so the first pass after a sleep is followed by an idle one and one pipe-fill per sleep remains.

## 3. Preserved before the build (FACT, `.sandbox/c5_053_preserve.txt`, 03:50:33)

- The state against snapshot `b0` (eight binaries, `tests.json`, 492 files of the folder of test programs, 200 programs, each by SHA-256): 0 differences.
- `tests.json` (`a3ddd6a39e818a2e…`) moved to `.sandbox/` as one file; none in place, so no runner can delete a program.
- The eight binaries of record kept as single files, each equal to `b0`. The interning and MessagePack programs are kept since Cycle 4 (`d89e9235…`, `6dc0c028…`).

## 4. The change

| File | Change |
|---|---|
| `compiler/include/testing/testing_poll_pacer.hpp` (new, 145 lines) | the shared rule: `PollPacer::decide()`, `pause()`, `note_launch()`, counters, selection from the environment |
| `compiler/include/testing/testing_process.hpp`, `compiler/src/testing/testing_process.cpp` | `pending_output_bytes() const`: the sizes of the two internal buffers; reads no pipe |
| `compiler/src/testing/testing_coordinator.cpp` (+224, -3) | the loop of `execute_suites_parallel`: pacer, progress flags, removable trace |
| `compiler/tests/testing/testing_process_drain_test.cpp` (new, 712 lines), `compiler/CMakeLists.txt` (+18) | target `tml_process_tests` |
| `compiler/tests/runner_output_burst/output_burst.test.tml` (new) | the permanent regression |

FACT: a pass has progressed when `read_stdout()` or `read_stderr()` returned a chunk, when a program ended, or when `pending_output_bytes() > 0` right after `is_done()` returned false (the bytes drained inside `is_done()`). Progress: no pause. Idle and the last progress younger than the window: yield. Otherwise the 5 ms sleep. `old` is the previous rule unchanged and reads no clock. The same accounting in `w0` and `w2`. Untouched: `Process::wait()`, `kill()`, the read functions, the final reads, the handle lifecycle, the `--unified` loop, limits, libraries, enum files, warnings, `VERSION`.

The trace writes one `poll_trace` line per ended program (raw exit code and `timed_out` taken before classification; bytes and FNV-1a 64 of both captured streams; the class the existing code then chose; passes; longest gap between visits; largest read; end-handling time; longest pass; duration) and one summary line per call of the loop (passes, sleeps, yields, loop time, thread processor time and cycles). With the variable unset nothing is written and no clock is read for it.

## 5. Builds and identities (FACT)

| Build | Command | Time | Result |
|---|---|---|---|
| compiler | `cmd //c "scripts\\build.bat"` | 03:59:38 to 04:00:18 | exit 0, first attempt, 4 files compiled |
| fixtures | `cmd //c "scripts\\build.bat --tests --target tml_process_tests"` | 04:01:32 to 04:02:05, again to 04:03:54 | exit 0 twice |

- Changed against `b0`: `tml_compiler.dll` (71,865,344 bytes, `d1f3d0d260947505…`) and `tml_test.dll` (`a103c47877cc1e1b…`); `tml.exe` and the five others equal. Both kept as single files (label `x1`).
- Offline compiler hash of the experimental library: `7e44175400000031` (of record `a0ede97400000031`). The runner wrote the same value in the instrument check.
- The folder of test programs: the same 492 files after the builds.
- `scripts\build.bat` starts the compiler it built once per call for the tool `ir-diff` ("SKIP ir-diff (build failed, non-fatal)", as in every earlier log).
- The enum repair is untouched: the diff of its two files is the same 16,563 bytes, `7e1b8ede5ee2e562…`.
- End state at 04:07:26: binaries of record in place; against `b0` only `tests.json` differs, set aside on purpose until the measurement.

## 6. Fixtures and TML tests

- **Coverage.** `tml_process_tests` covers the production `Process` and the shared `PollPacer`, with the rule from the same variable. It does not cover `execute_suites_parallel`: its polling helper is a copy of the coordinator's pass, not the coordinator. `wait()` is used unchanged; the 600 ms limit applies to the polled timing cases only.
- **Baseline, old rule, two runs of 21 cases (04:02:19, 04:03:54).** The ten existing cases pass. The eight functional cases pass: 256 KiB exact on stdout, stderr, both; tail with exit codes 3 and 99; silent sleeper under `wait(500 ms)`; finite descendant tail; eight children, two noisy and six quiet. The three timing cases fail at 917 to 965 ms, one pipe-fill per sleep.
- **Output-burst regression.** Alone in its folder: suite `compiler_runner_output_burst`, `--filter=runner_output_burst`. It writes 500 lines to stderr through `std::log::warn`, 59,500 bytes of its own on Windows (INFERRED: CR LF). No reliance on a library defect. `tml check` exit 0.
- **Silent control.** `.sandbox/c5_silent_control.test.tml`, one function, `thread::sleep_ms(1000)`. `tml check` exit 0. FACT: `tml test` cannot run a file from `.sandbox/`, so the driver copies it as one file beside the burst test for its step and removes it; `--no-suite` gives it its own program. No directory is created.

## 7. Prepared measurement (not run)

```
python .sandbox/c5_production_driver.py check | interning | msgpack | burst | silent | target | restore
python .sandbox/c5_trace_summary.py std_intern
```

`interning` runs three blocks of O 10, A 10 and the candidates 20 each, the candidate order alternating. Each run is `build/debug/bin/tml.exe test --filter=lib/std/tests/intern/ --no-fail-fast --no-color`. Binaries are switched by hash-checked copies. Per run: runner exit code, processor time, the "exe found on disk" line, the program file's hash, the folder's state, the trace file. A series stops if anything was built or changed. About 20 minutes of running in all.

## 8. Readings, and points for the judge

READING. R1: a time-limit ending in O is the report's text (O has no trace); in A it is raw code 99 in the trace. R2: a run with no trace line is a missing outcome. R3: MessagePack "not below A" = the same set of raw exit codes and no run under A's smallest stderr count; every observation kept.

OPEN.

- O1. **The silent-polling gate decides W2 in advance.** The window passes and yields for 2 ms after a launch and after each output. In a control that lasts a fraction of a second, W2's passes per second will be several times A's about 64, by construction. As written W2 can at best be "revise, processor-only". Voice B proposed that gate and missed this; it is on record in prediction 203. The processor-time gate measures the cost that gate was meant to bound.
- O2. Two or three timing failures in three target runs have no class.
- O3. The output-burst regression has no sample count or gate; prepared: 10 runs per instrumented arm, reported without a verdict.
- O4. The build's default is the old rule, so that regression fails about half the time until a rule is retained. It must not be committed or counted before.
- O5. The runner's processor time was 2,234 ms in the one instrument run; plus 100 ms is 4% of that. O against A will show the spread.
- O6. The control uses `--no-suite`, the same in its three arms. NOT VERIFIED: that it runs through the same loop; the trace line shows it.

## 9. Executed, and not run

Executed: three calls of `scripts\build.bat`; the fixtures binary twice under the old rule, and twice with `--gtest_list_tests` under `w0` and `w2` (no case runs); `tml check` on two files; **one runner run as an instrument check** on the unrelated program `std_events`, old rule, trace on: started from disk, nothing built, 9 tests passed, one trace line and one summary line as specified.

**Not run:** the interning program in any arm (0 of 180); MessagePack (0 of 30); the output-burst regression and the silent control (not built); the fixtures under `w0` or `w2` (0 of 6); the driver beyond `check`; the full suite; `/verify`. The series tool was extended after the instrument check and has not run in that form. NOT VERIFIED: the UNIX half; the trace under `w0` and `w2`.

No scope was added. The historical events, H12 and the enum acceptance stay unresolved; the enum patch and its five tests stay uncommitted.
