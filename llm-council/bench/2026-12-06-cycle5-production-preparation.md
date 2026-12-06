# Cycle 5, request 053: the coordinator repair prepared for the matched comparison (2026-12-06)

Voice B's record of the preparation the judge asked for in request 053
(`llm-council/active_judge/queue/053-claude.md`, recorded 03:41:20, one hour).
The locked contract is the judge's part of
`llm-council/active_judge/outputs/052-cycle5-production-predictions-request.md`.
The short form of this record is `llm-council/active_judge/queue/053-reply.md`;
sections 7 to 12 are in `2026-12-06-cycle5-production-preparation-2.md`; the exact
diff is in `...-preparation-diff-1.md` and `...-preparation-diff-2.md`.

**No comparison run was made.** No runner was started on the interning
program, on MessagePack, on the new output-burst test or on the silent
control, in any arm. What was executed is listed in section 11.

Labels: **FACT** (read in the code or in a log named here), **INFERRED**,
**NOT VERIFIED**, **READING** (how voice B reads a sentence of the contract),
**OPEN** (for the judge).

## 1. Order of the work

| Time | Step |
|---|---|
| 03:41:20 | request 053 recorded |
| 03:44 | the contract and Jev's answer 051 read; the five forecasts of the other voices hashed and not opened |
| 03:50:33 | the originals checked against snapshot `b0` (0 differences), `tests.json` set aside |
| 03:52 to 04:05 | three parallel workers: the runner change and its build; the fixtures target; the two TML tests |
| 03:53:44 | voice B's forecasts recorded (section 2), while the workers were writing code and before any of it was built, run or seen by voice B |
| 03:59:38 to 04:00:18 | the compiler built |
| 04:01:14 | snapshot `x1`; the two changed binaries kept as single files |
| 04:01:32 to 04:04:05 | the fixtures target built, run under the old rule, built again, run again |
| 04:07:02 | both TML files type-checked; the fixtures binary listed under `w0` and `w2` |
| 04:07:11 | instrument check: one runner run on an unrelated program, old rule, trace on |
| 04:07:26 | the binaries of record back in place |
| 04:11 | records and reply written |

## 2. Forecasts on record before any build or run

`llm-council/bench/2026-12-05-voice-b-predictions.md`, part 21, predictions
196 to 206, recorded at 03:53; the file's SHA-256 at that moment was
`6bc08acf519d2bfabc3bfe2d357916b382db47a4c8c00153f68e7d8ff9b3fdaa`, written
with its time to `.sandbox/c5_053_forecasts_recorded.txt`. The build log did
not exist yet. Predictions 183 to 195 stand as they were.

In short: baseline reproduced in O and in A, 75%; at least one exit code 99
in the 60 runs of W0, 60%; none in the 60 runs of W2, 92%; W0 retain-eligible,
15%; W2 retain-eligible as the contract is written, 6%, because of the
silent-polling gate (section 9, point O1).

The five files `052-cycle5-production-predictions-{A,C,D,E,F}.md` were hashed
at 03:44 and have not been opened by voice B:

| File | Bytes | SHA-256 |
|---|---|---|
| A | 6,172 | `2b5e8154279b3681c0e3ef8b095308d19ef266633d6053d06c8b579b11ed27fb` |
| C | 8,045 | `e62d000f3737b5ff8662d11a8a8134f095194cd84d240beb2681c6347c29a9f5` |
| D | 8,244 | `ba68c2cfaafc466602bfbf48490c1eab8748945a3f8c6446424ea1a06f038626` |
| E | 6,915 | `068883b5f46c271828ba9460b7854612aaf60d3c985860513b550668873bf0fb` |
| F | 7,487 | `7992a564c4fbcdf7724d9f80abb49dfac90c9901428e437cb281d79be99797e5` |

## 3. What was preserved before the build

FACT (`.sandbox/c5_053_preserve.txt`, 03:50:32 to 03:50:33):

- The present state against snapshot `b0` (taken 02:45:22: the eight binaries
  the build writes, `tests.json`, and the 492 files of the folder of test
  programs, of them 200 programs, 169,028,096 bytes, each by SHA-256): **0
  differences**.
- `build/debug/cache/tests.json` (2,470,888 bytes, `a3ddd6a39e818a2e…`) moved
  to `.sandbox/c5_tests_cache_original.json`; none is in place. With none in
  place the runner deletes no program (feasibility record, section 6).
- Single-file copies of the eight binaries of record in `.sandbox/`
  (`c5_bin_b0__<name>`), each equal by SHA-256 to its row in `b0`:
  `tml.exe` `59f396b9c1681dc3…`, `tml_compiler.dll` `fa0fc7b35179be36…`
  (71,857,664 bytes), `tml_codegen_x86.dll` `51140784905a4927…`,
  `tml_test.dll` `6ff6cf1bc9ff44e7…`, `tml_mcp.exe` `c98c7739c9f1b9e1…`,
  `tml_daemon.exe` `2155950c9933c0fe…`, `tml_mcp.dll` `03e4a660e82a90ed…`,
  `tml_tools.dll` `3387709a4095801d…`.
- The two programs of the comparison are kept as single files since Cycle 4:
  `std_intern.exe` `d89e9235188a4f66…` (350,720 bytes) and `std_msgpack.exe`
  `6dc0c0284fa36a63…`.
- The compiler diff before the work (the enum repair alone): 16,563 bytes,
  SHA-256 `7e1b8ede5ee2e562…`.

## 4. The change

Scope as locked: the loop of `execute_suites_parallel` only, one read-only
accessor in `Process`, one shared header. FACT (the diff): nothing was changed
in `Process::wait()`, `kill()`, the read functions, the final reads, the
handle lifecycle, the `--unified` loop, the limits, the libraries, the enum
files, the warnings, `VERSION` or `CHANGELOG.md`.

| File | Change |
|---|---|
| `compiler/include/testing/testing_poll_pacer.hpp` (new, 145 lines, header only) | `PollPacingRule`, `PollPacer`: `decide()`, `pause()`, `note_launch()`, counters, and the experimental selection of the rule from the environment |
| `compiler/include/testing/testing_process.hpp`, `compiler/src/testing/testing_process.cpp` | `pending_output_bytes() const`: the sizes of the two internal buffers added; it reads no pipe |
| `compiler/src/testing/testing_coordinator.cpp` | the pacer in the loop, the progress flags, the removable trace |
| `compiler/tests/testing/testing_process_drain_test.cpp` (new, 712 lines) and one block in `compiler/CMakeLists.txt` | the fixtures target (section 6) |
| `compiler/tests/runner_output_burst/output_burst.test.tml` (new) | the output-burst regression (section 7) |

The rule, as built (`testing_poll_pacer.hpp`):

```cpp
PollPause decide(bool progressed, bool any_ended) {
    ++passes_;
    if (!rule_.progress_aware) {
        return any_ended ? PollPause::None : PollPause::Sleep;   // the rule in use before
    }
    const auto now = std::chrono::steady_clock::now();
    if (progressed || any_ended) {
        last_activity_ = now;
        return PollPause::None;
    }
    if (now - last_activity_ < rule_.quiet_window) {
        return PollPause::Yield;                                  // std::this_thread::yield()
    }
    return PollPause::Sleep;                                      // sleep_for(5 ms), as before
}
```

In the coordinator a pass sets `progressed` when `read_stdout()` or
`read_stderr()` returned a chunk, when a program ended, or when
`pending_output_bytes() > 0` right after `is_done()` returned false: that is
the progress made inside `is_done()`, and the stdout bytes drained during
`read_stderr()`. `note_launch()` is called after each start. The old
`if (!any_done && !running.empty()) sleep 5 ms` is replaced by
`decide(progressed, any_done)` followed by `pause()` when a program is still
running.

Arms of the one build, chosen by `TML_EXPERIMENT_POLL_ARM`: `old` (also when
the variable is unset or unknown: exactly the pacing in use before), `w0`
(progress-aware, window 0), `w2` (progress-aware, window 2,000 µs). The same
accounting of progress in `w0` and `w2`. INFERRED from the code: with the
variable unset the build paces as the binaries of record do; the clock is not
read by the old rule.

The trace, the same code in the three arms, active only when
`TML_EXPERIMENT_POLL_TRACE` names a file (appended to; the printed report of
`tml test` is unchanged; with the variable unset no clock is read for it).
One line `poll_trace` per ended program, tab-separated `key=value`: `arm`,
`window_us`, `suite` (the name, no path), `test_index`, `exit` (raw),
`timed_out`, `stdout_bytes`, `stdout_fnv`, `stderr_bytes`, `stderr_fnv`
(FNV-1a 64 of what the coordinator captured, final reads included), `class`
(`timeout`, `crashed`, `failed`, `passed` or `none`, read from the counters
the existing code changed for this program, with the four differences
`d_passed`, `d_failed`, `d_crashed`, `d_timeout`), `requeued`, `passes`,
`max_gap_us` (the first gap is counted from the launch), `max_read`,
`final_stdout_bytes`, `final_stderr_bytes`, `wait_stdout_bytes`,
`end_handling_us`, `max_pass_us` (launches included, the pause excluded, the
program's own last pass excluded), `exec_us`. The raw values are taken before
the existing code classifies the end; the line is written after it. One line
`poll_trace_summary` per call: `passes`, `sleeps`, `yields`, `loop_us`,
`thread_cpu_us` and `thread_cycles` of the coordinator thread.

Everything experimental is marked `EXPERIMENTAL (council Cycle 5)` with a note
on how to remove it: the selection from the environment, the counters, the
trace block and the `<windows.h>` include it needs for the thread's processor
time. Not approved as a permanent interface.

NOT VERIFIED: the UNIX half of `Process` is not built on this machine; the
accessor reads two members that both halves share.

## 5. Builds and identities

FACT (`.sandbox/c5_053_build_main.log`, `.sandbox/c5_053_build_target.log`,
`.sandbox/c5_053_identity_x1.txt`):

| Build | Command | Start to end | Result |
|---|---|---|---|
| the compiler | `cmd //c "scripts\\build.bat"` | 03:59:38 to 04:00:18 | exit 0, first attempt; 4 files compiled, 9 steps; `tml_test.dll` and `tml_compiler.dll` linked again |
| the fixtures | `cmd //c "scripts\\build.bat --tests --target tml_process_tests"` | 04:01:32 to 04:02:05; again 04:03:23 to 04:03:54 after two log lines were added to the new file | exit 0 both times; `build/debug/bin/tml_process_tests.exe`, 1,959,936 bytes, `39a39936f9fcbcc0…`; nothing of the compiler was linked again |

Snapshot `x1` (04:01:14) against `b0`:

| Binary | `b0` (of record) | `x1` (experimental) |
|---|---|---|
| `plugins/tml_compiler.dll` | 71,857,664 bytes `fa0fc7b35179be36…` | 71,865,344 bytes `d1f3d0d2609475055b2505755b50f64d75f52cae5abcc2571f708d3242d1b9dd` |
| `plugins/tml_test.dll` | 48,640 bytes `6ff6cf1bc9ff44e7…` | 48,640 bytes `a103c47877cc1e1bcb219b841cf8e77629f1cc3414cabdd31290ab71e2aedd07` |
| `tml.exe` and the five others | unchanged | unchanged |
| folder of test programs | 492 files, 200 programs | the same 492 files, each hash equal |

The two changed binaries are kept as single files
`.sandbox/c5_bin_x1__plugins__tml_compiler.dll` and
`.sandbox/c5_bin_x1__plugins__tml_test.dll`. The compiler hash the
experimental library will write into a `tests.json`, computed offline:
`7e44175400000031` (of record: `a0ede97400000031`); the version text stays
`0.3.96`.

FACT, to be known: `scripts\build.bat` itself starts the compiler it has just
built, once per call, to build the workspace tool `ir-diff`; that step ends
with "SKIP ir-diff (build failed, non-fatal)", as in every earlier build log
kept in `.sandbox/`. It is a `tml build`, not a test run, and it left the
folder of test programs unchanged (the comparison above was taken after it).

Scored against part 21: prediction 206 held in its first two parts (the build
took 40 s; `tml.exe` kept its hash).

## 6. The fixtures target

`compiler/tests/testing/testing_process_drain_test.cpp` (new, 712 lines,
28,016 bytes, SHA-256 `a92efbf152fea37f…`; longer than one read of the
judge, which takes the first 24,000 characters) and one block in
`compiler/CMakeLists.txt`: target `tml_process_tests` = the existing
`tests/testing/testing_process_test.cpp` plus the new file, linked with
`tml_cli` and `GTest::gtest`; the new file has its own `main` because the
binary starts itself in child modes; no `gtest_discover_tests`, so nothing
runs at build time.

**What it covers: the production `Process` and the shared `PollPacer`, with
the rule taken from the same environment variable. What it does not cover:
`execute_suites_parallel`.** Its polling helper repeats the coordinator's
pass (`read_stdout()`, `read_stderr()`, `is_done()`, the accessor, the final
reads, `wait(100 ms)` for the exit code) in the test file; it is a copy of
that pass, not the coordinator's code. `Process::wait()` is used unchanged.

Child modes: a burst of a generated pattern in pieces of about 100 bytes,
unbuffered, to stdout, stderr or both, with an optional unterminated tail and
a chosen exit code; a silent sleep; a child that starts a grandchild
inheriting its standard handles and exits at once, the grandchild writing a
short tail 300 ms later.

| Suite | Cases |
|---|---|
| `ProcessTest` (existing, 10) | unchanged, among them `TimeoutKillsProcess` |
| `ProcessDrainFunctional` (8) | 256 KiB exact on stdout, on stderr, on both; bulk then tail with exit code 3 and with 99; a silent sleeper under the unchanged `wait(T)`; the finite descendant tail; eight children, two noisy and six quiet |
| `ProcessDrainTiming` (3) | each 256 KiB shape ends in under 600 ms, coordinator-style polling only |

Runs, old rule only (the variable unset), after the forecasts were on record;
21 cases each; logs `.sandbox/c5_053_target_old_run1.log` and `_run2.log`:

| Case | Run 1 (04:02:19) | Run 2 (04:03:54, the final binary) |
|---|---|---|
| the ten existing cases | pass | pass |
| 256 KiB exact: stdout, stderr, both | pass; 973, 964, 934 ms; 60 to 63 passes | pass; 936, 937, 874 ms |
| bulk then tail, exit code 3 and 99 | pass; 238 and 247 ms | pass; 244 and 250 ms |
| silent sleeper under `wait(500 ms)` | pass; 518 ms | pass; 528 ms |
| finite descendant tail | pass; 328 ms | pass; 373 ms |
| eight children | pass; 933 ms | pass; 930 ms; the slowest quiet child seen ended at 139 ms |
| timing, the three shapes, limit 600 ms | **fail**: 963, 935, 942 ms | **fail**: 917, 965, 926 ms |

In every polled case the sleeps were one fewer than the passes and no yield
was taken: one pipe-fill per sleep, about 62 sleeps for 256 KiB. The three
timing failures are the baseline the fixture was built to show; the 18 others
pass, so "baseline functional cases must pass" holds in two runs of two. **Not
run under `w0` or `w2`.**

Choices the contract left open, made by the worker and reported here: the
tail cases send 64 KiB per stream before the tail; the sleeper case uses
T = 500 ms and accepts a return from T minus 1 ms (the unchanged `wait()`
rounds down to whole milliseconds) to T plus 1 s; the descendant case accepts
an end between 250 and 1,800 ms; in the eight-children case each quiet child
(one line, 100 ms of sleep) must be seen ended within 600 ms of its launch.
The polling helper has two things the coordinator has not: a give-up after
60 s (one clock read per pass) and a check that `wait()` returned no stdout.

Scored against parts 20 and 21: the ten existing cases compile and pass
(prediction 191, 60%: held); under the old rule the functional cases pass and
the three timing cases fail (prediction 200, first two parts: held).
