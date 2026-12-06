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
