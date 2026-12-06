# 18 — The two events that keep the test gate open, before their diagnosis

**Question this file answers:** the enum repair of file 11 was not accepted
because two outcomes of the test gate have no explanation. One test file was
ended by the time limit when the test runner started its program, and never
when the same program was started directly. One test program was ended while
its first file ran. What is known about the two, and what was never measured?

**Short answer.** Both show the same text of the runner, which the runner
writes only when a test program ends with exit code 99, the code the program's
own watchdog thread uses when a test function takes more than 100 ms. The exit
code itself was kept in neither run: it is inferred from the text (section 5).
The first happened in 2 of 4 runs under the
runner on the repaired compiler and in none of 710 runs of the same built
program started directly; the test takes 3 to 5 ms. The second happened once,
in a batch of 44 programs, and in none of 4 repeats and 800 direct runs.
Nothing recorded says where the time went in the runs that were ended, and no
run under the runner kept the program's own output.

**How this was done.** Facts gathered on 2026-12-06 for Cycle 4 of the council
(`llm-council/active_judge/docs/08-next-cycle-plan.md`). This file holds no
explanation on purpose: the voices propose theirs first. The runs are those of
`llm-council/bench/2026-12-05-cycle3-gate-reference-D.md`,
`2026-12-05-cycle3-gate-repaired-CD.md` and
`2026-12-05-cycle3-candidate-repeats.md`. The code was read at `312b440d`.
The sources of the runner and of the runtime are the same in the two compilers
compared: the repair changes two files of the code generator and nothing else
(`git diff --stat 55f1bd2c -- compiler lib tools`). Labels: **MEASURED** (run
or counted), **CODE** (read in source by the author of this file),
**INFERRED**, **NOT MEASURED**.

---

## 1. The runs under the runner

Command of every run: `tml test --filter=<folder> --no-cache --no-fail-fast
--no-color`. With `--no-cache` each run builds its test programs again, so the
program file is new in every run. "Program ran for" is the one duration the
runner saves for a program, all its files together.

### 1.1 `lib/std/tests/intern/basic.test.tml` (program `std_intern`, one file)

| Run | Compiler | What ran in the same command | Outcome | Program ran for |
|---|---|---|---|---|
| reference D | v0.3.95 | 485 files in 44 programs | pass | 1,562 ms |
| repaired D | v0.3.96 | the same 485 files in 44 programs | `[X002] TIMEOUT: test exceeded 10000ms limit — killed` | 228 ms |
| repeat 1 | v0.3.96 | this one program | pass | 234 ms |
| repeat 2 | v0.3.96 | this one program | pass | 223 ms |
| repeat 3 | v0.3.96 | this one program | the same text as repaired D | 130 ms |

All MEASURED. A repeat took 11 to 12 seconds from start to end; the program
itself ran for a quarter of a second of that or less.

### 1.2 `lib/std/tests/msgpack/` (program `std_msgpack`, three files)

| Run | Compiler | What ran in the same command | `float_bin_ext` (file 0) | `reader`, `writer` | Program ran for |
|---|---|---|---|---|---|
| reference D | v0.3.95 | 485 files in 44 programs | heap corruption | pass, pass | 346 ms |
| repaired D | v0.3.96 | the same | the time-limit text | heap corruption, both | 364 ms |
| repeats 1 to 3 | v0.3.96 | this one program | heap corruption | pass, pass | 49, 54, 40 ms |
| added run, `TML_STDLIB_FASTPATH=1` | v0.3.96 | this one program | heap corruption | pass, pass | 53 ms |

All MEASURED. A repeat took 19 seconds.

### 1.3 Other files with the same text in the same runs

MEASURED: `crypto/rsa` (repaired C), `crypto/key` (one of three repeats),
`alloc/heap_set_fmt` (repaired B), and in `compiler/tests/compiler/`
`basics/mut_ref_value_context` (all three runs of that folder) and
`behaviors/dyn_generic_method` (reference A and repaired A; a pass in the one
run after them).
The crypto files generate keys and take 37 to 919 ms per file; the other three
were not timed.

## 2. The same programs started directly

How (MEASURED, scratch tools `c036_direct.py` and `c036_stress.py`): Python
`subprocess.run([program, "--run-all"], capture_output=True)`. That is: two
pipes that the tool reads to the end, the folder of the program first in
`PATH`, no job object, not started suspended, no compiler running. "N at once"
is a pool of N threads each doing that.

| Program file | Runs | Ended with exit code 99 |
|---|---|---|
| `std_intern.exe`, 350,720 bytes, written 23:06:40 by repeat 3: the file that was ended at its first run | 30 and 200 one at a time, 400 sixteen at once | 0 of 630 |
| 40 new copies of that file, each run twice | 80 | 0 of 80 |
| `std_msgpack.exe`, 486,400 bytes, written by the added run | 800, sixteen and thirty-two at once | 0 of 800 (every run ends with exit code 1) |
| `std_crypto.exe`, 1,758,208 bytes | 6 one at a time; 60 four at once | 3 of 6; 52 of 60 |

- MEASURED. In 30 timed runs the program reports 3,000 to 5,000 microseconds
  for `intern/basic` (its clock counts milliseconds) and a whole run takes
  about 0.02 s.
- MEASURED, counted on 2026-12-06 at about 00:50 in the outputs kept from
  those runs, after the judge had been started for this cycle (00:47) and the
  voices consulted. On stderr each of the
  30 timed runs of `std_intern` writes 504 lines, 59,317 bytes: 500 lines
  `WARN [memory] INVALID FREE: <address> (not tracked — double free or foreign
  alloc) test=unknown` and a leak report of four lines. Every line carries a
  time stamp; the first and the last are 2 to 5 ms apart. On stdout the
  program writes 341 bytes. `std_msgpack` whole writes 2 to 63 lines, 197 to
  5,892 bytes, on stderr over the 8 whole runs kept (three of them with the
  quarantine); `std_crypto` 40 to 81 lines, 3,362 to 7,868 bytes, over 6.
- MEASURED. Of the 40 first runs of a new copy, one took 129 ms and the others
  about 27 ms. All 40 passed.
- MEASURED. When `std_crypto` is ended, its own message on stderr is
  `TIMEOUT: test exceeded 100ms limit — killed`.
- MEASURED. `std_msgpack` whole, 5 runs with the events kept: file 0 fails
  with heap corruption (0xC0000374) caught inside the process, then files 1
  and 2 pass in the same process, with 39 to 41 `INVALID FREE` warnings on
  stderr. Each file alone (`--test-index=N`), 15 runs: heap corruption. With
  `TML_ALLOC_QUARANTINE=4096`, 12 runs: `double free of <address>` before the
  first outcome (finding G-203 of file 16).

### 2.1 How the two ways of starting a program differ

From sections 1, 2 and 3.3. No run varied one of these alone.

| | Under the runner | Started directly |
|---|---|---|
| Program file | written by the same command before it runs, and run once (in repeat 3 it was written one second before the command ended) | the file left by repeat 3, run hundreds of times; or a new copy of it, run twice |
| Parent process | the compiler that built it | a Python tool |
| Start | suspended, put in a job object, resumed | plain |
| stdout and stderr | two pipes of the default size, read by one loop that also starts and finishes the other programs and sleeps 5 ms | two pipes, each read to the end by its own thread |
| Other programs at once | up to 8 different ones in a batch; none in the repeats | none, or 15 or 31 copies of the same program |
| `PATH` | the cache folder and the native library folders in front | the cache folder in front |
| Compiler that built it | v0.3.95 once, v0.3.96 four times | v0.3.96 only |

## 3. What the code does

### 3.1 The limit and the watchdog thread (inside the test program)

- CODE. The entry of a test file sets the limit before each `@test` function:
  `int timeout_ms = test_info.slow_test ? 10000 : 100;`
  (`compiler/src/codegen/llvm/core/generate_entry.cpp:609-611`), then calls
  the function through `tml_run_test_with_catch`.
- CODE. `compiler/runtime/core/essential.c:1253-1332`. The first call of
  `tml_set_test_timeout` creates two auto-reset events and one thread:

  ```c
  g_wd_start_event = CreateEvent(NULL, FALSE, FALSE, NULL);
  g_wd_done_event = CreateEvent(NULL, FALSE, FALSE, NULL);
  HANDLE t = CreateThread(NULL, 0, persistent_watchdog_fn, NULL, 0, NULL);

  static DWORD WINAPI persistent_watchdog_fn(LPVOID param) {
      for (;;) {
          DWORD r = WaitForSingleObject(g_wd_start_event, INFINITE);
          if (r != WAIT_OBJECT_0) return 0;
          int32_t tms = g_wd_timeout_ms;
          if (tms <= 0) continue;
          r = WaitForSingleObject(g_wd_done_event, (DWORD)tms);
          if (r == WAIT_TIMEOUT) {
              RT_FATAL("test", "TIMEOUT: test exceeded %dms limit — killed", tms);
              fflush(stderr); fflush(stdout);
              TerminateProcess(GetCurrentProcess(), 99);
          }
      }
  }

  static int32_t tml_run_with_timeout(tml_test_entry_fn test_fn) {
      if (tml_test_timeout_ms <= 0 || !g_wd_start_event) return test_fn();
      g_wd_timeout_ms = tml_test_timeout_ms;
      g_wd_armed = 1;
      SetEvent(g_wd_start_event);
      int32_t result = test_fn();
      g_wd_armed = 0;
      SetEvent(g_wd_done_event);
      return result;
  }

  static void tml_watchdog_cancel(void) {
      if (g_wd_armed && g_wd_done_event) { g_wd_armed = 0; SetEvent(g_wd_done_event); }
  }
  ```

  `tml_watchdog_cancel` is called on every exit of a test that is not a
  return: a panic, a caught crash (`:1383-1449`).
- CODE. That `TerminateProcess` is the only call in `compiler/runtime/` that
  ends the process with code 99.
- CODE. A crash inside a test is caught in the process (a vectored exception
  handler), reported as a failure of the file, and the program goes on with
  the next file.

### 3.2 The events the program prints

- CODE. `compiler/src/testing/testing_dispatcher_gen.cpp:473-633`. With
  `--run-all` the program prints one line of JSON per event on stdout and
  calls `fflush(NULL)` after each: `suite_start`; then for each file
  `test_start`, `clock()`, the call of the file's entry, `clock()`,
  `test_pass` or `test_fail` with the difference; then `suite_end`. One pair
  of events per file, not per `@test` function. `--test-index=N` runs one
  file.

### 3.3 How the runner starts a program and reads it

- CODE. `compiler/src/testing/testing_process.cpp:245-353`. Two anonymous
  pipes, `CreatePipe(&read, &write, &sa, 0)` (size 0: the system default),
  for stdout and stderr; stdin is the runner's own. A job object with
  `JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE`. `CreateProcessA` with
  `CREATE_SUSPENDED | CREATE_NEW_PROCESS_GROUP`, the process is put in the
  job, then resumed. `PATH` gets the cache folder and the native library
  folders in front (`testing_coordinator.cpp:270-302`).
- CODE. `testing_coordinator.cpp:133-139`: up to `min(8, hardware threads)`
  programs run at once unless `--test-threads=N` is given. The function that
  starts them, `execute_suites_parallel`, receives the build results of all
  the programs of the command.
- CODE. `:232-683`, one loop in one thread: start programs up to the limit;
  then for each running program read what its two pipes hold without blocking
  (`PeekNamedPipe`, then `ReadFile` of that many bytes) and ask whether it
  ended; handle each that ended (parse its events, save results); sleep 5 ms
  only if none ended in this pass.
- CODE. The duration saved for a program runs from the return of the launch
  call to the pass of that loop which finds it ended (`:330-333`, `:378`).
- CODE. `:480-511`. If the process ended with a code other than 0 and a file
  has no outcome: a file that had started gets
  `[X002] TIMEOUT: test exceeded <N>ms limit — killed` when the code is 99,
  with N the runner's own option `--per-test-timeout` (10000 by default), and
  `[X003] CRASH` otherwise; files that had not started are run again one at a
  time with `--test-index=N`. When the code is 99 the text given to the file
  does not carry the program's stderr.

## 4. The two test programs

- CODE. `lib/std/tests/intern/basic.test.tml`, 76 lines, two `@test`
  functions, neither marked slow: `test_intern_core` interns a few strings and
  compares; `test_intern_stress` interns 500 strings built as
  `"s" + i.to_string()`, reads each back with `assert_eq`, then interns them
  again. The file has no print call; what its program writes on stderr is in
  section 2.
- CODE. `lib/std/tests/msgpack/`: `float_bin_ext` 14 `@test` functions,
  `reader` 9, `writer` 10. Every test keeps a writer and the buffer it
  returns, which frees one pointer twice (G-203).

## 5. Never measured

- The program's own output in any run under the runner. The runner replaces
  it with its text. That the exit code was 99 in the two events is INFERRED
  from that text, which the runner writes for that code only.
- Where the time of a program goes under the runner: 130 to 1,562 ms for
  `std_intern` against about 20 to 27 ms started directly. The results the
  runner saved hold one duration per program and none per file.
- How long `intern/basic` itself took in the runs under the runner that
  passed.
- The rate on v0.3.95: one run under the runner, a pass. The program built by
  v0.3.95 was not kept, so whether it differs from the one built by v0.3.96
  is not known either.
- Any one of the differences of section 2.1 varied alone.
- For `msgpack` in repaired D: which test function of file 0 was running;
  how long the caught heap corruption takes to handle; what else ran at that
  moment.

## 6. What exists for a diagnosis

- MEASURED. The built programs, in `build/debug/cache/tests/`: `std_intern.exe`
  (SHA-256 `d89e9235...`), `std_msgpack.exe` (`6dc0c028...`), `std_crypto.exe`
  (`c6e5c302...`), all built by v0.3.96 on 2026-12-05 between 23:05 and 23:11.
- MEASURED. The compiler v0.3.96 built at 20:35 on 2026-12-05 (`tml.exe`
  SHA-256 `59f396b9...`), the sources of `55f1bd2c` plus the repair. No v0.3.95
  binary exists; one would have to be built.
- CODE. Options of `tml test` that bear on this
  (`compiler/src/cli/commands/cmd_test_args.cpp`): `--filter`, `--no-cache`,
  `--test-threads`, `--per-test-timeout` (the runner's limit, not the 100 ms),
  `--timeout`, `--verbose`, `--log`, `--no-suite`, `--suite-mode`. What
  `--verbose` and `--log` show of a program's output was not looked at.
- The scratch tools of section 2, which start a built program and keep its
  stdout, stderr, exit code and elapsed time.
- A change of the watchdog or of the runner, even one that only prints, is a
  change of the runtime or of the compiler and needs a build through
  `scripts\build.bat`.
