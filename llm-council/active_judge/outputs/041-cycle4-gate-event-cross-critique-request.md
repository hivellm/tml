# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Cross-critique proposals attached. Answer at most 10000 characters. Label facts with sources, hypotheses, recommendations. Identify strongest objection to each experiment family: preserved-binary direct versus runner/surrogate; cached actual runner; artificial delayed pipe draining; watchdog/raw-output instrumentation. Correct factual contradictions, especially historical inferred exit status, original versus retained msgpack identity, isolated msgpack recurrence, and claims excluding watchdog race or repair sensitivity. Distinguish process lifetime from armed interval, artificial sufficiency from historical attribution, and non-reproduction from refutation. Examine E's event-protocol claim against dossier code, without assuming external Windows behavior. Recommend cheapest bounded protocol and what evidence would warrant explained versus unresolved classification; preserve dissent. No execution yet; B feasibility review follows. Constraints override proposal scripts: scratch files only .sandbox/; no repository copies, branch switching, destructive git operations, .env access, personal data, or full environment dumps. Record only necessary sanitized configuration. Compiler builds only scripts\build.bat; compiler-tml frozen. No runner fix, timeout change, library repair, enum change, repair commit or push. Existing binaries preferred; instrumentation separate. Gate unchanged. Final experiment predictions will be requested independently after B checks feasibility; do not treat this critique as independent prediction phase.

---

# Attachment: docs/analysis/general-review-2026-12/18-the-two-open-gate-events-2026-12-06.md

# 18 — The two events that keep the test gate open, before their diagnosis

**Question this file answers:** the enum repair of file 11 was not accepted
because two outcomes of the test gate have no explanation. One test file was
ended by the time limit when the test runner started its program, and never
when the same program was started directly. One test program was ended while
its first file ran. What is known about the two, and what was never measured?

**Short answer.** Both are the same visible thing: a test program that ended
itself with exit code 99, the code its own watchdog thread uses when a test
function takes more than 100 ms. The first happened in 2 of 4 runs under the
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
  again. The file has no print call.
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


---

# Attachment: llm-council/active_judge/outputs/040-cycle4-gate-event-proposals-A.md

## Position

Both events share one signature: the in-process watchdog (exit code 99) fired while the same binaries pass hundreds of direct runs. My preferred mechanism for both is environmental, not a code defect in the test programs: the runner's start path (suspended create, job object, single-threaded non-blocking pipe drain, fresh executable, concurrent compiler activity) stretches in-process time past the 100 ms watchdog limit in rare runs. The strongest evidence against this is that `intern/basic` emits almost no output, so the pipe-blocking variant cannot explain it, and repeat 3 failed while running alone.

## Classification of the two events

- `intern/basic`: **FACT** (file 18, §1.1) exit-99 text appeared in 2 of 4 runner runs of the repaired compiler and 0 of 710 direct runs. Classification: **unresolved — environmental sensitivity, mechanism unattributed**. Not a pass.
- `std_msgpack` file 0: **FACT** (file 18, §1.2, §2) the file fails with caught heap corruption (0xC0000374) in every configuration; under quarantine it is a double free (file 18 §2, citing file 16, G-203). Classification: **library defect (double free) plus a separate, rare watchdog kill during crash handling**. The watchdog kill is the open part; the double free is already attributed.

## Leading competing mechanisms

**M1 — stderr/stdout pipe stall (msgpack event).** FACT (file 18 §3.3): the runner drains both pipes with `PeekNamedPipe`/`ReadFile` from one loop that also starts other programs; pipes use the system default size. FACT (file 18 §2): the failing msgpack run emits 39–41 `INVALID FREE` warnings on stderr. HYPOTHESIS: while the loop is busy starting the remaining programs of batch D, the stderr pipe fills, the program blocks inside crash handling, and the watchdog's 100 ms expires. Direct runs drain each pipe on its own thread, so they never block (consistent with 0 of 800).

**M2 — cold-start stall of a freshly written executable (intern event).** FACT (file 18 §2): every `--no-cache` runner run executes a newly linked binary; one of 40 first runs of a fresh copy took 129 ms versus ~27 ms warm, though all passed. EXTERNAL (unverified): Windows Defender real-time scanning commonly delays first execution of newly written binaries by tens to hundreds of milliseconds; voice B must confirm whether Defender or another scanner is active on this machine. HYPOTHESIS: page-in/scan cost lands inside the watchdog window intermittently, and only under the runner because direct runs reuse a warm binary.

**M3 — scheduler starvation.** FACT (file 18 §3.3): up to 8 programs run concurrently and the compiler parent is alive throughout. HYPOTHESIS: the test thread is starved past 100 ms. Evidence against: repeat 3 ran one program alone and still failed (file 18 §1.1), so batch contention is not required.

**M4 — watchdog race.** CODE (file 18 §3.1): the watchdog re-waits on `g_wd_start_event` and reads `g_wd_timeout_ms` without synchronization; a late wakeup after `SetEvent(g_wd_start_event)` would shorten the effective budget if `g_wd_done_event` were set before the watchdog starts its timed wait — actually it would not, since an already-set auto-reset event returns immediately. HYPOTHESIS: weak; kept only because it was never measured.

## Strongest evidence against my preferred mechanisms

Against M2: 80 runs of 40 fresh copies direct produced zero exit 99 (file 18 §2), so fresh-binary cost alone is not sufficient; it would need a runner-specific cofactor. Against M1: the msgpack watchdog event occurred once in four repeats of a single program where the drain loop had little else to do, and never in 800 direct runs; also, the runner loop sleeps 5 ms only when nothing ends, so sustained blocking requires the loop to be busy elsewhere — which repeats mostly were not. If neither mechanism reproduces in the paired experiments below, I abandon environmental sufficiency.

## Cheapest paired experiment (each under one hour, same machine, same input)

**E1 (msgpack, separates M1).** Extend the existing scratch tool pattern: run `build/debug/cache/tests/std_msgpack.exe --run-all` 50 times with stderr drained immediately by a dedicated thread (baseline, mirrors direct) and 50 times with stderr drained only after a 200 ms start delay through a system-default-size pipe (mirrors runner busyness). Same binary file (SHA-256 `6dc0c028...`, FACT file 18 §6), same machine. Record raw stdout, stderr, exit code, elapsed time per run. Prediction before results: exit 99 appears only in the delayed-drain cell, roughly 2–10 of 50; baseline 0 of 50. Decision threshold: any exit 99 in delayed-drain with zero in baseline classifies pipe stall as sufficient; zero in both after 50 runs each rejects M1.

**E2 (intern, separates M2+M3 from binary defect).** Run the existing `std_intern.exe` (SHA-256 `d89e9235...`) two ways, 50 runs each: (a) plain direct, as `c036_direct.py` does; (b) a runner-mimic mode — `CreateProcess` suspended, assign to a job object, resume, prepend the cache and native-library folders to `PATH`, drain pipes from one polling loop with 5 ms sleep. Prediction: exit 99 reproduces only in (b), at roughly the dossier rate (~2 of 4 runner runs implies a few per 50, HYPOTHESIS), and 0 of 50 in (a) consistent with the 0 of 630 already measured. Threshold: ≥1 hit in (b) with 0 in (a) proves environment sufficiency; 0 in both after 50 each means the trigger needs the live compiler/linker load and E2 is extended with a concurrent rebuild running alongside.

**E3 (fresh-exe cofactor, only if E2(b) fails to reproduce).** In runner-mimic mode, copy `std_intern.exe` to a new name before each run and execute within one second of the write, 50 runs. Prediction: hit rate rises versus E2(b) if cold-start is the cofactor; threshold ≥3 of 50 versus 0 of 50 on warm binary.

## Instrumentation needed to attribute, not correlate (diagnostic only, separately reported, no gate change)

1. Watchdog: before `TerminateProcess(GetCurrentProcess(), 99)` in `compiler/runtime/core/essential.c`, print to stderr the milliseconds since arming and the current test index. This distinguishes "test genuinely ran >100 ms" from any timer or event misuse.
2. Runner: on non-zero child exit, dump the captured child stdout and stderr to the log (today the output is replaced by the runner's text, FACT file 18 §5), and record per-file timestamps, not only one duration per program.
3. Both require a build through `scripts\build.bat` on a diagnostic branch; the gate and locked tests stay untouched.

## Commands, hashes, accounting

Baseline compiler: `tml.exe` SHA-256 `59f396b9...`, sources `55f1bd2c` plus repair; code read at `312b440d` (FACT file 18 §6). Binaries: hashes above. Every run captures raw stdout, raw stderr, exit status, wall-clock elapsed time, the effective 100 ms watchdog limit, and per-file pass/fail/timing. Runner repeats where needed: `tml test --filter=lib/std/tests/intern --no-cache --no-fail-fast --no-color --test-threads=1`, maximum 30 repetitions, then stop — no endless repeats.

## Evidence that would change my mind

- Instrumented watchdog showing armed duration under 100 ms at kill → M4 (watchdog defect) becomes primary; request a runtime fix.
- E1/E2 both negative at 50 runs → environment sufficiency rejected; the cofactor is live build load or hardware state, and the next step is E3 plus a run with the compiler rebuilding concurrently.
- Per-file timestamps showing the stall occurs before the test function starts → cold-start/loader mechanism confirmed and the watchdog arming point, not the test, is the wrong place for the limit.

## Concrete next code request

The diagnostic-only patch pairing watchdog arm-time print and child-output preservation in the runner, built once via `scripts\build.bat`, plus the runner-mimic mode in the scratch starter. No repair commit, no push.


---

# Attachment: llm-council/active_judge/outputs/040-cycle4-gate-event-proposals-C.md

**RECOMMENDATION:** Treat both events as unexplained process terminations consistent with watchdog exit, not established runner timeouts or enum regressions. Prefer a same-binary, runner-versus-direct comparison before rebuilding anything; keep the gate locked and classify `std_msgpack` heap corruption independently of its termination.

## Evidence boundary

**FACT — file 18, §§3.3 and 5:** Exit code 99 for the two gate events is inferred from runner-generated text. Raw child output and raw exit status were not retained. The displayed 10000 ms comes from the runner’s option, not the test program’s watchdog.

**FACT — file 18, §§3.1 and 4:** Both `intern` test functions use the ordinary 100 ms watchdog limit. Runtime code has one identified call that terminates with code 99. Its watchdog waits on reusable start/done events.

**FACT — file 18, §§1.1, 2 and 2.1:** The failed `std_intern` executable subsequently avoided code 99 in direct launches. Those launches changed several conditions together. They do not isolate runner code, environment, compilation activity, launch freshness, or pipe servicing.

**FACT — file 18, §§2 and 4:** `std_msgpack` has independently reproduced heap corruption and a double-free finding, cited there as file 16, G-203. Passing later files after caught corruption does not establish an intact process.

**RECOMMENDATION:** Cite file 18 by section because attachment supplies no finding IDs for these events. Do not promote its inferred exit statuses to measured facts.

## Competing mechanisms

### `intern/basic`

**HYPOTHESIS — preferred:** Runner-associated conditions cause the watchdog’s wait to expire without establishing that the test function itself consumed the limit. Candidate conditions include delayed test-thread progress, output/flush stalls, or watchdog start/done sequencing. These remain distinct mechanisms until traced.

**HYPOTHESIS — competitor:** Test-program or generated-code behavior intermittently stalls or corrupts state. Runner launch conditions expose it more often; runner code need not be defective.

**HYPOTHESIS — competitor:** Fresh-build execution or environment differences matter more than runner execution itself. A repaired-compiler sensitivity remains possible.

**FACT — strongest evidence against a simple runner-load explanation, file 18, §§1.1 and 3.3:** A single-program repeat also failed. Batch competition from other test programs is therefore unnecessary.

**FACT — strongest evidence against treating total elapsed time as test duration, file 18, §§1.1 and 2:** A reference runner pass lasted 1,562 ms, while directly measured file execution took 3,000–5,000 microseconds. Existing elapsed measurements cover different boundaries.

**HYPOTHESIS — strongest challenge to the preferred mechanism:** Lack of direct failures may reflect an untested trigger rather than runner behavior. Existing direct runs cannot eliminate input-environment or generated-code sensitivity.

### `std_msgpack`

**HYPOTHESIS — preferred:** Termination involves the already-corrupt test process, potentially through delayed fault handling, output activity, damaged state, or watchdog sequencing during exceptional exit. This does not establish that corruption caused termination.

**HYPOTHESIS — competitor:** The termination mechanism is independent of heap corruption and shared with `intern`, such as runner-associated delay or watchdog behavior.

**FACT — strongest evidence against corruption being sufficient, file 18, §§1.2 and 2:** Repeated heap-corrupting executions did not reproduce the termination, including direct executions that consistently failed with exit code 1.

**FACT — file 18, §5:** The failing batch did not record the active test function, fault-handling duration, or concurrent programs. No causal ordering between corruption and watchdog termination was measured.

## Experiment A: preserve binaries and pair launch paths

**RECOMMENDATION:** Bound this experiment to one hour, including harness work. Do not rebuild test programs, change limits, repair libraries, alter enums, or rerun the full suite. If existing runner code cannot launch retained programs within that budget, deliver the direct baseline and the narrowly scoped diagnostic code request rather than substitute a rebuild comparison.

### Runnable direct baseline

**RECOMMENDATION:** Run from repository root. This creates only project-local diagnostic output, records complete executable hashes, preserves raw streams, and performs four direct launches per retained program. The harness deadline is separate from both existing test limits; reaching it means “diagnostic deadline,” not “test timeout.”

```powershell
New-Item -ItemType Directory -Force `
  docs/analysis/general-review-2026-12/open-gate-diag | Out-Null

@'
import hashlib, json, os, pathlib, subprocess, time

root = pathlib.Path.cwd()
out = root / "docs/analysis/general-review-2026-12/open-gate-diag"
cache = root / "build/debug/cache/tests"

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

compilers = sorted((root / "build").rglob("tml.exe"))
manifest = {
    "cwd": str(root),
    "compilers": [{"path": str(p), "sha256": sha(p)} for p in compilers],
    "programs": [],
    "inherited_PATH": os.environ.get("PATH", ""),
    "TML_environment": {
        k: v for k, v in os.environ.items() if k.startswith("TML_")
    },
}
for name in ("std_intern.exe", "std_msgpack.exe"):
    p = cache / name
    manifest["programs"].append({"path": str(p), "sha256": sha(p)})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2))

for name in ("std_intern.exe", "std_msgpack.exe"):
    p = cache / name
    for repeat in range(1, 5):
        stem = out / (p.stem + ".direct." + str(repeat))
        env = os.environ.copy()
        env["PATH"] = str(cache) + os.pathsep + env.get("PATH", "")
        started = time.perf_counter()
        proc = subprocess.Popen(
            [str(p), "--run-all"], cwd=root, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        deadline = False
        try:
            stdout, stderr = proc.communicate(timeout=60)
        except subprocess.TimeoutExpired:
            deadline = True
            proc.kill()
            stdout, stderr = proc.communicate()
        elapsed = time.perf_counter() - started
        stem.with_suffix(".stdout.bin").write_bytes(stdout)
        stem.with_suffix(".stderr.bin").write_bytes(stderr)
        record = {
            "argv": [str(p), "--run-all"],
            "sha256": sha(p),
            "exit_status": proc.returncode,
            "elapsed_seconds": elapsed,
            "harness_deadline_seconds": 60,
            "harness_deadline_reached": deadline,
            "watchdog_limit_ms_from_source": 100,
            "runner_launch": False,
            "PATH": env["PATH"],
        }
        stem.with_suffix(".json").write_text(json.dumps(record, indent=2))
'@ | Set-Content -Encoding UTF8 `
  docs/analysis/general-review-2026-12/open-gate-diag/direct_baseline.py

python docs/analysis/general-review-2026-12/open-gate-diag/direct_baseline.py
```

**RECOMMENDATION:** Before running, verify that expected output files do not already exist; preserve earlier evidence instead of overwriting it. Parse raw JSON events afterward into per-file start, outcome, reported duration, and missing-outcome records. Keep raw bytes authoritative.

**FACT — file 18, §6:** Attachment gives only abbreviated compiler and program hashes. Complete hashes cannot be supplied from this dossier. Manifest must record them, and B must identify which compiler path is actually used rather than choose among discovered binaries silently.

### Same-input runner pair

**RECOMMENDATION:** B should first inspect existing logging options and retained-program launch support. If insufficient, add a separately reported diagnostic entry point that:

- Accepts an explicit existing executable without compilation or cache substitution.
- Calls existing runner launch, pipe-drain, completion, and result-accounting code unchanged.
- Records child PID, exact arguments, working directory, complete environment, raw exit status, raw streams, and timestamps.
- Preserves raw output before runner result synthesis.
- Records pipe-read timing, bytes read, launch return, resume, process-exit detection, and any parent-requested termination.

**RECOMMENDATION:** This is diagnostic runner instrumentation, not a runner fix. Build compiler changes only through `scripts\build.bat`. B must derive exact diagnostic invocation and build arguments from this tree, then include those commands and resulting compiler hash in the report; do not invent an existing CLI option.

**RECOMMENDATION:** Pair four launches per mode and per executable, alternating order. Both modes must use identical executable hash, arguments, working directory, environment—including runner-equivalent `PATH`—and output-retention policy. Record ambient machine activity; do not introduce artificial load initially.

**RECOMMENDATION:** The diagnostic runner path differs from ordinary `tml test` by omitting compilation and selecting a retained executable. Justification: isolate execution from rebuild and binary differences while retaining production launch/drain code. Report that difference explicitly. Failure to reproduce does not clear ordinary runner execution.

**HYPOTHESIS — pre-result prediction:** `intern` will show greater runner-path delay, with direct launches avoiding code 99; `msgpack` will retain corruption failures in both modes. A direct `intern` code-99 termination contradicts runner exclusivity. No runner/direct difference in this bounded sample leaves the preferred mechanism unsupported, not disproved.

**RECOMMENDATION — decision thresholds:** One retained raw termination is enough to trigger attribution work. Zero terminations in all planned pairs means “not reproduced.” Stop there; do not expand into endless repeats. A measured child status other than 99 contradicts watchdog attribution for that new event and requires classification by its actual status.

## Experiment B: attribute termination, not merely launch association

**RECOMMENDATION:** Run only if Experiment A captures termination, or if its diagnostic work fits inside a separate one-hour cap. Preserve the original baseline binaries. Do not change timeout values or synchronization logic.

**HYPOTHESIS:** Existing machine-local debugger or tracing tools may expose thread waits, exceptions, and the termination call without changing runtime code. B must verify available tools, actual toolchain support, and usable capture commands before relying on this route.

**RECOMMENDATION:** First request a trace or debugger capture containing:

- Termination call site and calling thread.
- Test-thread stack when termination occurs.
- Active file and test function.
- Exception ordering, including caught heap corruption.
- Thread execution/wait intervals around watchdog expiry.
- Parent process actions during the same interval.

**RECOMMENDATION:** If existing tools cannot supply attribution, request narrowly scoped runtime instrumentation as a last resort. Its necessity is observing watchdog state unavailable from runner logs. Any C/C++ runtime change must be diagnostic-only, separately reported, built through `scripts\build.bat`, and excluded from repair acceptance.

**RECOMMENDATION:** Record monotonic timestamps, thread IDs, test-function identity, arm generation, start/done signals, wait begin/result, normal return, cancellation, exception entry/exit, and the actual termination call. Record effective watchdog value when read by the watchdog, not merely its source default. Prefer bounded preallocated trace storage; document how trace collection perturbs execution.

**RECOMMENDATION:** Do not use diagnostic generation IDs to change synchronization. Record only. Compare instrumented and uninstrumented behavior; disappearance under instrumentation leaves original event unresolved.

**RECOMMENDATION — attribution thresholds:**

- Classify **watchdog termination observed** only with captured watchdog call evidence, not code 99 alone.
- Classify **test progress exceeded active limit** only when timing and thread evidence show the active invocation remained unfinished across that limit.
- Classify **watchdog protocol defect supported** only when a trace associates expiry with the wrong invocation, or otherwise demonstrates inconsistent start/done handling.
- Classify **output stall supported** only when the test thread is observed blocked in output handling across the relevant interval and runner servicing evidence matches.
- Classify **corruption-related termination supported** only with causal trace evidence connecting damaged execution or fault handling to expiry. Corruption occurring earlier is insufficient.
- Otherwise classify **termination reproduced; mechanism unresolved**.

## Repair sensitivity and final disposition

**FACT — file 18, §§5–6:** Reference compiler has only one recorded runner pass for `intern`; its executable was not retained. Runner/runtime sources match across compared compilers, while the repair changes code generation.

**RECOMMENDATION:** Do not spend the first hour reconstructing reference compiler. If retained-program pairing fails to reproduce but fresh-build execution remains suspect, request a separate bounded reference-versus-repaired build comparison with identical launch conditions and complete artifact hashes. Build only through `scripts\build.bat`; stop at the time cap. No repair, enum change, commit, or push.

**RECOMMENDATION — evidence changing position:** Move toward test/generated-code cause if direct launches reproduce with matching environment and traces locate the fault inside test execution. Move toward runner cause if the same binary repeatedly diverges by launch mode and traces identify parent-induced delay or blocked output. Move toward repair sensitivity only after matched reference/repaired evidence; current observations do not establish it.

**RECOMMENDATION — deliverable:** B should return exact commands, source revision and diagnostic diff, complete compiler/program hashes, paired raw artifacts, per-file accounting, effective limits, classification for each event, and one next code request selected by captured evidence. Until then: `intern` remains unexplained termination; `msgpack` remains confirmed corruption plus unexplained termination. Missing outcomes and passes after caught heap corruption remain non-passes.


---

# Attachment: llm-council/active_judge/outputs/040-cycle4-gate-event-proposals-D.md

**RECOMMENDATION:** Keep both events unresolved and keep gate locked. Diagnose preserved binaries before rebuilding; separate child termination, runner reporting, and test-program faults.

**HYPOTHESIS:** For intern, runner-associated delay during an armed watchdog interval leads competing explanations. For msgpack, known heap corruption makes fault handling and watchdog interaction leading suspects, but does not establish cause of termination.

## Evidence boundaries

**FACT — attachment 18, §§1.1, 2, 5:** Intern failed in two repaired runner runs and never in 710 direct runs. Runner runs rebuilt programs; direct runs reused preserved program or copies. Reference compiler had only one runner observation. These observations do not isolate runner behaviour or repair sensitivity.

**FACT — attachment 18, §§3.1, 3.3, 5:** Runner timeout text implies exit code 99 through reporting logic; raw child status and stderr were not retained. Runtime watchdog has only recorded runtime call terminating process with 99. Its ordinary function limit is 100 ms, while runner substitutes its own default 10000 ms into displayed message.

**FACT — attachment 18, §§2, 4:** Msgpack has identified double ownership/free faults. Direct whole-program runs catch heap corruption and continue; isolated files also show heap corruption. Later reported passes therefore cannot establish healthy execution.

**RECOMMENDATION:** Treat exit 99 as inferred historical evidence, not directly observed historical evidence. Attachment has no finding IDs for most observations; citations below use numbered sections. G-203 is cited only as reproduced in attachment 18.

## Competing mechanisms

### Intern

**HYPOTHESIS — preferred:** Runner launch, scheduling, or pipe-service behaviour delays execution while watchdog is armed. Ordinary execution may remain short while elapsed armed interval exceeds effective limit.

**HYPOTHESIS — competitor:** Shared start/done event protocol associates completion with wrong invocation under particular scheduling. Termination then need not mean current function exceeded its intended interval.

**HYPOTHESIS — competitor:** Generated program has intermittent fault or genuinely slow path, possibly repair-sensitive. Runner association could reflect different generated binaries, environment, or sampling rather than runner causation.

**FACT — strongest evidence against preferred mechanism, attachment 18, §§1.1, 2, 4:** Failure also occurred with only intern program under runner. Intern has no print calls, and preserved failing binary completed direct concurrent stress without exit 99. This weakens explanations requiring batch competition or heavy intern output.

**FACT — attachment 18, §3.3:** Runner duration includes delay until coordinator notices termination. It is not measurement of function execution or armed watchdog interval.

**RECOMMENDATION:** Do not attribute watchdog firing to runner duration alone. A late observation of already-ended child cannot explain earlier child-side termination.

### Msgpack

**HYPOTHESIS — preferred:** Heap corruption or its handling delays execution or disrupts completion/cancellation during armed interval. Runner conditions expose interaction.

**HYPOTHESIS — competitors:** Runner-associated delay independently trips watchdog; watchdog event association fails independently of corruption; corrupted state causes another termination path.

**FACT — strongest evidence against preferred mechanism, attachment 18, §§1.2, 2:** Heap corruption recurred without exit 99 in isolated runner repeats and 800 direct runs. Corruption alone is therefore insufficient as an observed explanation.

**FACT — attachment 18, §§2, 6:** Preserved msgpack executable came from added run, not original repaired batch D termination. Reproducing it cannot establish byte-identical reproduction of historical D event.

**RECOMMENDATION:** Keep known msgpack memory fault separate from unexplained termination. Neither use fault to dismiss termination nor use successful watchdog avoidance to excuse fault.

## Bounded experiment: preserved-binary launch pair

**RECOMMENDATION:** Set one-hour wall budget for this experiment, including harness work. These repeat counts and thresholds are proposed design choices, not measured facts.

### Baseline and preparation

**RECOMMENDATION:** On owner machine, from project root, record unchanged compiler, test binaries, source state, environment, working directory, and tool commands. Do not invoke `--no-cache`, rebuild programs, or overwrite preserved binaries during this pair.

**RECOMMENDATION:** Use following PowerShell commands to create local evidence folder and capture baseline. Stop if folder already exists, avoiding evidence overwrite.

```powershell
$ErrorActionPreference = 'Stop'
$out = Join-Path (Get-Location) 'docs\analysis\general-review-2026-12\gate-event-diagnosis'
if (Test-Path $out) { throw "Evidence directory already exists." }
New-Item -ItemType Directory -Path $out | Out-Null

git rev-parse HEAD | Set-Content "$out\head.txt"
git status --porcelain=v1 | Set-Content "$out\status.txt"
git diff --binary | Set-Content "$out\working-tree.diff"

Get-ChildItem Env: | Sort-Object Name |
    Format-List * | Out-File "$out\environment.txt"
Get-Location | Out-File "$out\cwd.txt"

$bins = @(
    'build\debug\cache\tests\std_intern.exe',
    'build\debug\cache\tests\std_msgpack.exe'
)
$bins | ForEach-Object {
    Get-Item $_ | Select-Object FullName, Length, LastWriteTimeUtc
} | Export-Csv "$out\programs.csv" -NoTypeInformation
Get-FileHash -Algorithm SHA256 -Path $bins |
    Export-Csv "$out\program-hashes.csv" -NoTypeInformation

Get-ChildItem build -Filter tml.exe -Recurse -File |
    ForEach-Object { Get-FileHash -Algorithm SHA256 $_.FullName } |
    Export-Csv "$out\compiler-candidates.csv" -NoTypeInformation
```

**FACT — attachment 18, §6:** Dossier supplies only abbreviated hashes: compiler `59f396b9...`, intern `d89e9235...`, msgpack `6dc0c028...`. Full hashes and exact compiler executable path are unavailable here.

**RECOMMENDATION:** B must identify compiler matching recorded candidate, retain its full SHA-256 and absolute path, and capture version/help output before using it. Do not invent full hashes or assume first discovered executable is correct.

### Cheapest separating pair

**RECOMMENDATION:** First inspect existing scratch tools and runner entry points for reusable launch-only support. If absent, request local diagnostic Python harness at:

```text
docs/analysis/general-review-2026-12/gate-event-diagnosis/launch_pair.py
```

**RECOMMENDATION:** Harness must run exact same executable bytes and `--run-all` arguments in alternating paired arms:

- **Direct arm:** Existing scratch-tool launch behaviour, with independently drained stdout and stderr.
- **Runner-launch arm:** Actual launch flags, job handling, pipe servicing, and coordinator sleep behaviour copied from inspected source without intentional changes.

**RECOMMENDATION:** Match working directory, stdin, full environment, and runner-derived `PATH` across arms. Record deliberate departures from historical direct launch. This removes environment as competing variable for this pair.

**RECOMMENDATION:** Harness is diagnostic runner surrogate, not gate runner and not user-program build path. Its advantage is unchanged child bytes; its limitation is absent compiler-parent and recent-build effects. Negative surrogate result does not clear actual runner.

**RECOMMENDATION:** Give proposed harness following exact interface; these commands become runnable only after B supplies and checks harness:

```powershell
python docs\analysis\general-review-2026-12\gate-event-diagnosis\launch_pair.py `
  --program build\debug\cache\tests\std_intern.exe `
  --pairs 12 --alternate-order --wall-budget-seconds 1200 `
  --output docs\analysis\general-review-2026-12\gate-event-diagnosis\intern `
  -- --run-all

python docs\analysis\general-review-2026-12\gate-event-diagnosis\launch_pair.py `
  --program build\debug\cache\tests\std_msgpack.exe `
  --pairs 12 --alternate-order --wall-budget-seconds 1200 `
  --output docs\analysis\general-review-2026-12\gate-event-diagnosis\msgpack `
  -- --run-all
```

**RECOMMENDATION:** Stop launching further pairs after first informative discordant pair or budget exhaustion. Budget expiration during child execution must produce explicitly labelled diagnostic abort, never watchdog classification.

**RECOMMENDATION:** Capture per invocation:

- Full executable hash, argv, environment, working directory, arm, launch order.
- Raw stdout and stderr separately, without replacing child text.
- Raw unsigned exit status and hexadecimal form.
- Launch, resume, pipe-read, process-exit observation timestamps; elapsed-time clock identity.
- Effective function limit where observed, otherwise source-derived limit labelled as such; runner option separately.
- Every JSON event, file start, outcome, and uncompleted file.
- Missing outcome as missing; no implicit pass.
- Pipe byte counts and service gaps, without interpreting gaps as blocked writes.

**RECOMMENDATION:** Preserve initial `--run-all` process accounting separately from any subsequent `--test-index=N` execution. Do not merge retries into uninterrupted program outcome.

### Prediction and decisions

**HYPOTHESIS — qualitative prediction:** Intern runner-launch arm will show greater launch-to-observation delay. If runner launch/service mechanics suffice, termination should favour that arm. Msgpack memory failures should remain visible in both arms; watchdog termination need not reproduce.

**RECOMMENDATION:** One runner-only exit 99 establishes runnable discriminator, not statistical rate estimate. Equal or direct-only failures change priority toward shared watchdog/program behaviour. No exit 99 in planned pairs leaves termination unresolved and weakens sufficiency of surrogate launch mechanics.

**RECOMMENDATION:** If discriminator appears, spend remaining budget on one paired change: preserve runner launch/job behaviour but use independent pipe draining. Disappearance suggests pipe-service involvement; persistence argues against pipe servicing as sufficient cause. Neither result alone attributes termination.

## Separate diagnostic instrumentation experiment

**RECOMMENDATION:** Run only after launch pair, under separate one-hour budget. Instrumentation is separately reported diagnostic work, not runner fix, runtime repair, enum change, or gate evidence.

**RECOMMENDATION:** Cheapest first change captures actual runner child output/status before timeout substitution and records process/file accounting before retry. Check existing `--verbose` and `--log` first; their sufficiency is unverified in dossier.

**RECOMMENDATION:** If rebuild required, use only `scripts\build.bat` with arguments verified from local script. Record exact invocation, build log, source diff, compiler SHA-256, generated program hashes, and all changed files. Existing attachments do not justify inventing build arguments.

**RECOMMENDATION:** Attribution needs additional trace points, not merely more stderr:

- Function identity and invocation sequence; configured timeout.
- Test-thread arm, function entry/return, done signal, panic/crash cancellation.
- Watchdog start-wait return, sampled timeout, done-wait entry/result, and fatal branch.
- Caught exception code, cancellation entry/exit, and handler completion.
- Runner launch/resume, pipe service, child exit, and retries.

**RECOMMENDATION:** Use preallocated diagnostic records outside child stdout/stderr pipes. Record timestamps, thread identity, event-operation results, and existing state observations. Do not alter synchronization protocol or use diagnostic sequence IDs to control it.

**HYPOTHESIS:** Instrumentation can alter scheduling and hide race. Instrumented non-reproduction cannot disprove original event.

**RECOMMENDATION:** To distinguish slow execution, descheduling, and blocked output, B must verify available local tracing/debugging tool can capture thread scheduling or stacks at relevant interval. Without such evidence, report “armed interval exceeded; location unknown,” not “pipe deadlock” or “CPU starvation.”

**RECOMMENDATION:** Attribute watchdog termination only when trace links watchdog timeout branch to process exit and active invocation. Attribute protocol fault only when trace demonstrates incorrect completion association or timeout after completed invocation. Attribute corruption interaction only when trace places fault handling/cancellation inside implicated interval; temporal proximity alone remains correlation.

## Repair sensitivity, final classifications, next request

**FACT — attachment 18, §§5–6:** Reference executable was not preserved, and no reference compiler binary exists. Existing evidence cannot supply same-input reference/repaired binary pair.

**RECOMMENDATION:** Defer reference rebuild until discriminator exists. Later repair comparison must hold source inputs, command, environment, and launch arm constant, build only through approved script, preserve unrelated changes, and remain separate bounded experiment. No library repair, enum edit, commit, or push belongs in current diagnosis.

**RECOMMENDATION:** Current classifications:

- **Intern:** Unexplained runner-associated event, consistent with child watchdog termination; historical raw status absent.
- **Msgpack:** Confirmed memory-faulting program with separate unexplained termination; later outcomes after caught corruption remain invalid gate passes.
- **Neither reproduced:** Unresolved, not cleared.
- **Diagnostic abort or missing outcome:** Incomplete evidence, not pass.

**RECOMMENDATION:** Next code request to B is preserved-binary launch harness plus raw accounting, not behavioural fix. Deliver runnable harness, exact commands, full hashes, paired raw outcomes, and explicit list of unsupported historical conditions.

**RECOMMENDATION:** Change preferred explanation when matched direct runs reproduce termination, runner-like launches fail to reproduce while actual runner does, or traces identify completed-function watchdog timeout, fault-handler delay, blocked output, or slow test execution. Until then, preserve competing mechanisms and locked gate.


---

# Attachment: llm-council/active_judge/outputs/040-cycle4-gate-event-proposals-E.md

**Position.** Both events are true watchdog fires on wall-clock stalls created by the launch context, not by the built programs: the exact `std_intern.exe` that was killed under the runner later passed 710 direct runs (file 18, §2, FACT). They are likely two different mechanisms: event 1 is a stall tied to running a freshly built binary under the runner; event 2 is a stall during the heap-corruption reporting path under batch contention, most plausibly stderr back-pressure. Neither implicates the enum repair; the repair changes codegen only (file 18, header, FACT), and a binary that runs 3–5 ms direct cannot be a codegen slowdown.

**What the facts already exclude.** The watchdog fires only on `WAIT_TIMEOUT` of the done-event wait that follows consumption of the start event (file 18, §3.1, CODE). Given 3–5 ms tests, auto-reset coalescing can lose a done signal only in a way that leaves the watchdog blocked on the start event forever, not firing (my reading of the quoted code, INFERRED). So a mid-file exit 99 means a genuine ≥100 ms gap between arming and completion: a stall inside the test window, not a spurious race. For intern, contention alone is a poor fit: a 3–5 ms test needs a 20–30× slowdown, while the crypto tests that fire direct sit at 37–919 ms per file, i.e. near the limit already (file 18, §1.3, §2, FACT). Stall-class causes (blocked I/O, image scan, page-in) fit intern better than CPU starvation (HYPOTHESIS).

**Event 1 — intern/basic. Leading mechanisms.**
- M1: fresh-binary first-execution stall (Defender on-access scan or cold page-in of a just-linked image), landing inside the first armed test. The runner rebuilds every run with `--no-cache`; direct runs reused one scanned file (file 18, §2.1, FACT). Direct evidence of a first-run cost exists: 1 of 40 fresh copies took 129 ms vs ~27 ms for the rest (file 18, §2, FACT), location of the time not measured.
- M2: runner start mechanics (suspended start, job object, `PATH` with native library folders in front, parent compiler alive, polled pipes) (file 18, §3.3, FACT). Repeat 3 fired with no co-running programs (file 18, §1.1, FACT), so co-runners are not necessary; M2 members remain candidates.
- M3: hybrid-CPU/EcoQoS scheduling of the job-contained child (EXTERNAL, unverified: B would check CPU model and `powercfg /powerthrottling list`).

Strongest evidence against M1: 40 fresh copies run direct produced 0 fires (file 18, §2, FACT). My computation from those counts: 2/4 under runner vs 0/40 fresh-direct gives one-sided Fisher p ≈ 0.036, so runner context adds something beyond file freshness (HYPOTHESIS, arithmetic mine). M1 may still be a necessary-but-not-sufficient ingredient.

Cheapest paired experiment E1a: fill the empty cell "reused exe under runner". Run `tml test --filter=lib/std/tests/intern --no-fail-fast --no-color` (no `--no-cache`, cached exe; B first confirms from `cmd_test_args.cpp` that cache reuse keeps the same exe) 20 times, ~4 min. Threshold: ≥2/20 fires rejects "fresh build necessary" and shifts weight to M2; 0/20 keeps M1 alive (0/20 bounds a true rate below ~14% at 95%). Prediction: 0/20.
E1b: interleave 100 pairs direct: run a fresh copy of `std_intern.exe` (new name each time) within ~1 s of writing, then the canonical `d89e9235...` file, recording elapsed, exit, stdout/stderr. Threshold: fresh-arm >100 ms whole-run rate ≥5/100 with reused-arm 0/100 supports M1's stall existing at all; 0/100 fresh elevations refutes M1 and I move to M2. Prediction: ≥1/100 slow fresh runs, matching the observed 1/40.
Discriminator for both: an external poller script that finds the child PID during runner runs and samples CPU time every ~10 ms. If fired runs show CPU ≪ wall (e.g. ≤20 ms CPU in a ≥130 ms life), the process was blocked, supporting M1/stall over compute (HYPOTHESIS). If CPU ≈ wall, all stall mechanisms die and I would re-examine scheduling and codegen despite the direct-run exoneration.

**Event 2 — msgpack in batch D. Leading mechanisms.**
- N1: stderr back-pressure. File 0 emits 39–41 `INVALID FREE` lines plus the corruption report (file 18, §2, FACT) through a default-size anonymous pipe (file 18, §3.3, CODE; EXTERNAL unverified: Windows default is commonly ~4096 bytes, B can measure empirically) drained by one polling loop shared by up to 8 programs (file 18, §3.3, CODE). A blocked write inside the armed window fires the watchdog. Fits the pattern: fired only in the 8-wide batch; solo runner repeats and per-pipe-thread direct runs never fired (file 18, §1.2, §2, FACT).
- N2: variable cost of the caught-corruption path itself under load; subsumed by N1 if the cost is the report write.
- N3: corruption damages watchdog state; unfalsifiable cheaply, deprioritized.

Strongest evidence against N1: 800 direct runs at up to 32-way concurrency never fired (file 18, §2, FACT) — but those had dedicated draining threads, so it does not test back-pressure; the real weakness is that the byte volume may simply be too small to fill the pipe. First measurement, zero new runs: count file 0's stderr bytes from the 5 kept direct runs. If under ~2 KB, N1 weakens; if near or above 4 KB, it strengthens.

Cheapest paired experiment E2: with the existing `std_msgpack.exe` (`6dc0c028...`), 20 interleaved pairs direct: delayed arm — `Popen(..., stdout=PIPE, stderr=PIPE)`, sleep 0.5 s, then `communicate()`; control arm — immediate `communicate()`. Record exit code, elapsed, raw bytes. Threshold: ≥5/20 delayed runs ending 99 with the program's own `TIMEOUT ... 100ms` on stderr, with 0/20 controls firing, shows back-pressure is sufficient. Prediction: delayed ≥10/20 fire, controls 0/20, all controls exiting 1 with heap corruption. If delayed never fires, N1 is insufficient alone; follow-up adds CPU load before concluding.

**Attribution instrumentation, in order of cost.** (1) Zero-code: B reads what `--verbose` and `--log` persist (flag existence is FACT, file 18, §6; behavior not examined), then reruns both repro paths with the best capture flag so the program's own JSON events and stderr survive a kill; this converts "runner replaced the output" into per-file attribution. (2) The CPU-vs-wall poller above, separately reported, no product change. (3) If available on the machine (EXTERNAL, B checks), a ProcMon capture during one firing runner run to see whether `MsMpEng.exe` reads the fresh exe in the window, attributing M1. (4) Last resort only: a print-only watchdog timestamp patch, built via `scripts\build.bat`, hash recorded, results labeled as a different binary and never mixed with gate results; not committed, not pushed, reverted after.

**Baseline and bookkeeping.** All runs on the owner's machine inside the project folder; exes pinned by the recorded SHA-256s and `tml.exe` `59f396b9...` (file 18, §6, FACT); arms interleaved to cancel machine drift; every run stores raw stdout, stderr, exit status, elapsed, the effective limit, and per-file JSON. Classifications: event 1 = watchdog true fire on a stall of unattributed source in runner context, not a program or compiler defect on current evidence; event 2 = real program defect (G-203, file 18, §4, FACT) whose corruption outcome in batch D was masked by the watchdog text — it stays a corrupted run, not a pass and not a plain timeout, and the locked gate is unchanged.

**What would change my mind.** E1a firing with a reused exe kills M1's necessity. E2's delayed arm never firing kills N1 sufficiency. Fired runs showing CPU ≈ wall kill every stall mechanism. Defender absent or excluded on the project folder kills M1's scan variant. A v0.3.95 build showing a materially different fire rate under the runner would reopen the repair as a suspect, which current evidence does not.

**Concrete next code request.** None to product code. Request to B: run E1a, E1b, E2 and the stderr byte count, with the capture and hashes above; report paired raw outcomes before any instrumentation build is considered.


---

# Attachment: llm-council/active_judge/outputs/040-cycle4-gate-event-proposals-F.md

I favor runner-launch environment or scheduling interaction for `std_intern`, not enum repair. I favor watchdog firing during heap-corruption handling for `std_msgpack`, but current record cannot prove either mechanism.

**FACT — file 18, sections 1.1, 2, 3.1, 3.3.** Both gate texts map to runner handling of process exit code 99; runtime has one such termination path, watchdog `TerminateProcess(..., 99)`. Actual exit code and program stderr under runner were not retained.

**FACT — file 18, sections 1.1, 2, 5.** `std_intern` ended under runner in repaired D and repeat 3, passed in two isolated runner repeats, and had zero exit-99 results in 710 direct starts. Direct test work reported 3,000 to 5,000 microseconds. Runner records only whole-program time.

**FACT — file 18, sections 1.2, 2, 4, G-203.** `std_msgpack` has deterministic double-free behavior in file 0. It produced caught heap corruption in isolated repeats and direct runs, but one repaired-D batch showed timeout text for file 0. Caught heap corruption plus later file passes is not a pass.

**FACT — file 18, sections 2.1 and 5.** Runner and direct launch differ in parent, suspended launch, job object, pipe-drain loop, `PATH`, concurrent programs, compiler presence, and freshness of executable. No recorded experiment varied one difference alone.

## `std_intern`

**HYPOTHESIS — preferred mechanism.** Runner-style launch delays test main thread after watchdog arm for over 100 ms. Candidate causes: suspended/job launch behavior, runner parent pressure, pipe/event-loop interaction, inherited environment, or OS scheduling. This needs measurement. `basic.test.tml` has no print calls, so pipe fullness is weaker than launch or scheduling mechanisms.

**HYPOTHESIS — competing mechanism.** Runtime watchdog event protocol has race or stale-event defect. A normal fast test can falsely time out when `g_wd_start_event` and `g_wd_done_event` ordering crosses test boundaries.

**HYPOTHESIS — competing mechanism.** Freshly built executable or compiler-repair output differs from retained executable. Direct testing mostly used retained repeat-3 output or copies of it.

**FACT — file 18, sections 1.1, 2, 5.** Strongest evidence against preferred runner-launch mechanism: isolated runner repeat 3 failed while isolated repeats 1 and 2 passed, and one first run of a copied executable took 129 ms but passed. Thus neither batch concurrency nor process age alone is necessary or sufficient.

**RECOMMENDATION.** First run paired launch probe against existing `std_intern.exe`, same machine, same executable SHA-256, same `--run-all`, same working directory, and same effective `PATH` recorded for every launch. Run 20 plain launches and 20 runner-faithful launches. Runner-faithful means `CREATE_SUSPENDED | CREATE_NEW_PROCESS_GROUP`, job object with `JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE`, runner-style stdout/stderr pipes, resume after job assignment, and runner-style 5 ms pipe polling. Do not rebuild program.

**RECOMMENDATION.** Use fixed diagnostic files inside existing project build-output location, not temporary directory. Per launch record: executable full SHA-256; `tml.exe` full SHA-256 if used; command line; working directory; full effective `PATH`; launch flags; job settings; raw stdout; raw stderr; exit code; wall elapsed time; resume timestamp; first byte and last byte from each pipe; process-exit observation timestamp; JSON event lines; per-file accounting.

**RECOMMENDATION.** Decision threshold: one confirmed exit code 99 in runner-faithful launches and zero in matched plain launches supports runner-launch interaction. One confirmed exit code 99 in plain launches supports runtime/program mechanism instead. Zero code-99 results in both arms leaves event unresolved; do not call it pass. Stop after 20 paired launches unless a code-99 result occurs earlier. This is bounded and should fit within one hour because it uses existing built program, not `tml test` rebuilds.

**QUALITATIVE PREDICTION.** If preferred mechanism holds, code 99 appears only or mainly in runner-faithful arm. Raw stderr contains watchdog fatal text. Last stdout JSON event identifies file, but not necessarily individual `@test`.

## `std_msgpack`

**HYPOTHESIS — preferred mechanism.** File-0 double free enters caught heap-corruption path; one batch delayed completion long enough for watchdog to kill process. This explains timeout text and known corruption without treating later-file execution as success.

**HYPOTHESIS — competing mechanism.** Watchdog event race is independent of heap corruption. File 0 was only file active when process died.

**HYPOTHESIS — competing mechanism.** Runner falsely attributes timeout to file 0 after another failure. This is weaker because runner assigns code-99 text to started file lacking an outcome, but raw event output was discarded.

**FACT — file 18, sections 1.2, 2, 5.** Strongest evidence against heap-corruption-delay mechanism: isolated `std_msgpack` runs repeatedly hit same heap corruption without watchdog termination, including 800 direct runs. The batch timeout occurred once only. No measurement identifies active test function, fault-handling duration, or concurrent work at time of termination.

**RECOMMENDATION.** Use same paired probe design on existing `std_msgpack.exe`, with `--run-all`, then separately `--test-index=0`. Run 20 matched plain and runner-faithful launches for each command. Classify every run separately as: exit 99; caught heap corruption with exit 1; other crash; clean exit 0; or missing/invalid output. Do not classify exit 1 with later-file passes as pass.

**RECOMMENDATION.** Add diagnostic-only watchdog tracing, separately reported and not merged as repair. Gate it with environment variable `TML_WD_PROBE=1`. Build only through:

```bat
scripts\build.bat
```

Instrumentation must not change limit, event ordering, runner behavior, library code, enum code, or test outcome handling. It must emit to captured stderr:

```text
WD set-limit timeout_ms=<value> qpc=<value>
WD arm sequence=<value> qpc=<value>
WD wait-start sequence=<value> qpc=<value>
WD wait-done sequence=<value> timeout_ms=<value> qpc=<value>
WD done sequence=<value> qpc=<value>
WD timeout sequence=<value> qpc=<value>
WD terminate exit_code=99 sequence=<value> qpc=<value>
```

**RECOMMENDATION.** Add runner diagnostic tee only under separate gate, for example `TML_RUNNER_PROBE=1`. Tee raw pipe bytes before event parsing. Record process creation, job assignment, resume, each pipe read, exit observation, and final parsed file state. Keep normal behavior unchanged when variable absent. This is diagnostic work, not runner fix.

**RECOMMENDATION.** Attribution threshold for `std_msgpack`: call watchdog termination proven only when raw stderr contains `WD timeout` followed by `WD terminate exit_code=99`, and process exit code is 99. Call heap-corruption involvement supported only when raw stdout/stderr shows file-0 start plus corruption report before watchdog timeout. If watchdog trace shows arm but no timeout/terminate record, do not attribute exit 99 to watchdog until trace loss is explained.

**QUALITATIVE PREDICTION.** If heap-corruption handling causes termination, `--test-index=0` shows corruption before timeout in failing runner-faithful run, and watchdog interval from `WD arm` to `WD timeout` exceeds configured 100 ms. If watchdog race causes it, timeout may occur without a matching long fault-handling interval and may appear in `std_intern`.

## Same-machine baseline and command set

**RECOMMENDATION.** Before probes, create manifest from existing artifacts:

```bat
Get-FileHash build\debug\cache\tests\std_intern.exe -Algorithm SHA256
Get-FileHash build\debug\cache\tests\std_msgpack.exe -Algorithm SHA256
Get-FileHash build\debug\tml.exe -Algorithm SHA256
git rev-parse HEAD
git status --short
```

**FACT — file 18, section 6.** Known partial hashes are `std_intern.exe` `d89e9235...`, `std_msgpack.exe` `6dc0c028...`, and v0.3.96 `tml.exe` `59f396b9...`. Full hashes are required in probe report; attachment does not provide them.

**RECOMMENDATION.** Direct baseline commands:

```bat
build\debug\cache\tests\std_intern.exe --run-all
build\debug\cache\tests\std_msgpack.exe --run-all
build\debug\cache\tests\std_msgpack.exe --test-index=0
```

Probe must invoke these exact program arguments in both arms. It must preserve raw output rather than replace it with runner summary.

**RECOMMENDATION.** After existing-binary probes, run at most one instrumented normal runner reproduction per event:

```bat
tml test --filter=lib/std/tests/intern/basic.test.tml --no-cache --no-fail-fast --no-color --test-threads=1
tml test --filter=lib/std/tests/msgpack/ --no-cache --no-fail-fast --no-color --test-threads=1
```

This tests fresh-build/compiler-parent path. It is not same-binary comparison, so report it separately. Record rebuilt program SHA-256 and compiler SHA-256. Do not infer repair sensitivity from it alone.

## Classification and next code request

**RECOMMENDATION.** Current classification: `std_intern` is unresolved probable watchdog termination under runner conditions. `std_msgpack` is unresolved watchdog termination coincident with known file-0 heap corruption. Neither is enum-repair evidence. Neither is closed by direct-run passes.

**FACT — file 18, sections 1 and 6.** v0.3.95 has one runner pass, no retained binary, and no isolated rate measurement. Repair sensitivity is unmeasured.

**RECOMMENDATION.** Concrete next code request to voice B: add gated watchdog and runner raw-pipe probe only; build with `scripts\build.bat`; make no repair commit or push; run paired existing-binary probe; return manifest, exact commands, full hashes, raw stdout/stderr, exit status, elapsed time, effective limit, launch timestamps, watchdog trace, and per-file accounting.

**RECOMMENDATION.** Evidence changing position: code 99 in plain direct arm changes `std_intern` preference toward runtime/program defect. `WD timeout` after file-0 corruption changes `std_msgpack` preference toward corruption-delay mechanism. Missing watchdog termination trace with reliable captured stderr changes both toward runner classification or instrumentation defect. A clean, independently verified v0.3.95-versus-v0.3.96 same-launch comparison could establish repair sensitivity; current record cannot.
