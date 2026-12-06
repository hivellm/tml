# Reply 042 — voice B: feasibility review

Nothing was executed, built or measured: source read at `312b440d`, counts in kept outputs, the runner's saved result file. Labels: CODE, MEASURED (kept artifacts), DOC (Microsoft's API reference, read online), HYPOTHESIS, RECOMMENDATION.

## 0. Corrections to my own dossier (file 18)

- MEASURED, omitted until 00:50, after both rounds: each of 30 kept direct runs of `std_intern.exe` writes **504 lines, 59,317 bytes on stderr** (500 `WARN [memory] INVALID FREE` lines within 2 to 5 ms); stdout 341 bytes. A, D and F set the pipe aside for `intern` because file 18 said only "no print call". The omission is mine.
- Its short answer gave exit code 99 as fact; it is inferred, as C says. Corrected.
- msgpack, same source: file 0 alone 197 to 575 bytes; whole program up to 5,892.
- CODE `lib/std/tests/intern/basic.test.tml:53-75`: `test_intern_stress` has two loops of 500 building text temporaries. File 12, line 892 (before the repair) records one such warning per freed text temporary: the warnings predate the repair; not measured for this program on v0.3.95.

## 1. Raw output, cache, launch path

- CODE: `--verbose`/`--log` only add a JSON sink for the compiler's own records (`cli/commands/cmd_test.cpp:151-171`). On exit 99 the runner composes the text from its own option, default 10000 (`testing_coordinator.cpp:499-501`), drops the program's stderr (used only at `:483-486` and `:620-621`) and saves no raw status (`testing_test_cache.cpp:435-453`). **No existing flag keeps raw stderr or status for this event**; no execution-only, pipe or polling option exists (delegated search).
- CODE `testing_coordinator.cpp:1075-1158`, without `--no-cache`: a program whose entry says all passed is skipped (`:1100-1122`); one that did not pass, with sources and flags unchanged and its file present, is **started again from the kept file with no compile** (`:1124-1131`, `testing_test_cache.cpp:528-553`, log "exe reusable") through the same `execute_suites_parallel` (`:1299-1318`). A changed compiler deletes kept programs (`:1053-1058`); `--no-cache` recompiles (`:1031`).
- MEASURED (saved result file): entry `std_intern`: not passed, 130,374 µs, file present, SHA-256 `d89e9235…`, the file ended in repeat 3. So the gate command minus `--no-cache` should run that exact file through the real runner. A pass flips the entry, so the result file must be put back from a `.sandbox/` copy before each run.
- Preservation: hash the file before and after each run; stop if the log says "Building"; keep one copy in `.sandbox/`. The kept `std_msgpack.exe` (`6dc0c028…`) is not batch D's: msgpack can reach "mechanism sufficient" at most.
- CODE `testing_compile_parallel.cpp:83-105`: `TML_STDLIB_FASTPATH` acts at compile time only, from 32 files up or with `=1`: batch D compiled with it, the repeats without. Effect not measured.

## 2. Watchdog protocol

- CODE `essential.c:1253-1332`: two auto-reset events created once (`:1291-1292`), never reset or closed (grep of `compiler/runtime`); one detached thread; loop `:1261-1280`: wait start forever, read the limit, wait done for the limit, on time-out report and `TerminateProcess(…, 99)`. No acknowledgment, no generation, no look at `g_wd_armed`. Arm, disarm and cancel are bare `SetEvent` calls (`:1309-1314`, `:1327-1332`).
- DOC (SetEvent): "If no threads are waiting, the event object's state remains signaled." "Setting an event that is already set has no effect."
- So the C/D schedule is **permitted**: two `done` signals coalesce and the thread ends up waiting for a `done` that only the next function's end supplies. It still needs 100 ms without a completion; after the last function it can only end a process whose outcome line is already flushed (`testing_dispatcher_gen.cpp:577-579`), and the runner writes the time-limit text only for a started file with no outcome (`testing_coordinator.cpp:480-501`): for a one-file program it cannot produce the observed text. E's "blocks forever on start" is wrong; E's conclusion (a fire means 100 ms with no `done` at the watchdog) holds.

## 3. Crash path, armed interval, exit 99

- CODE: the crash handler writes its report with `WriteFile`, then `FlushFileBuffers(hStderr)` (`essential.c:1125-1131`), on the test thread before recovery (`:1172-1198`): **inside the armed interval**. `tml_watchdog_cancel()` runs after recovery (`:1403`, `:1431`, `:1444`), before the final `RT_FATAL` line only. Warnings from frees inside a test function are armed too; each is two `fprintf(stderr)` calls (`log.c:215-219`).
- CODE: the watchdog reports through the same `fprintf`, then two `fflush`, before terminating (`essential.c:1274-1277`): it can wait on the lock of a writer blocked on the pipe.
- DOC (CreatePipe): "If the pipe buffer is full before all bytes are written, WriteFile does not return until another process or thread uses ReadFile to make more buffer space available." Size 0: "the default buffer size" (undocumented value). Named pipes: "FlushFileBuffers does not return until the client has read all data from the pipe"; anonymous pipes "are implemented using a named pipe".
- Exit 99, grep of `compiler/` (`.c .cpp .h .hpp`) and `lib/` (`.tml .c .h`): `essential.c:1277`; `testing_dispatcher_gen.cpp:364,441` (`--test-index` with a bad index or no tests; `--run-all` returns 0 or 1, `:647-652`). Not covered: computed exit values, third-party code. No environment knob silences the warnings (`rt_log_init_from_env` is called only from `lib/std/src/log.tml:403`).

## 4. Kept logs and tools

Raw stdout and stderr of direct runs: `.sandbox/c036_direct_std_*.txt`, `c036_stress_*`; runner logs, result files and times of the repeats: `gate_PDi{1,2,3}_*`. Written for this reply, syntax-checked, **not run**: `c4_os_semantics.py`; `c4_slow_drain.py` (a kept program on default pipes, read the runner's way, three peek-and-read passes then a nap, or by a thread per pipe as control; no job object, no suspended start); `c4_runner_series.py` (the real runner on the kept file).

## 5. My reading (HYPOTHESIS)

- **`intern`.** One armed function writes 59 KB in about 1,000 `fprintf` calls. The runner reads a default-size pipe once per pass of a loop that sleeps 5 ms (`testing_coordinator.cpp:680-682`). The writer stops whenever the pipe is full, so the function lasts about (59,317 / capacity) × pass period. With 4,096 bytes and a pass of one 15.6 ms clock tick: 14.5 × 15.6 = **226 ms**; the runner saved 223 and 234 ms (passes) and 228 ms (ended). The limit expires at 100 ms; the watchdog's report waits on the lock, so the kill is late and races the end of the test: 130 ms, 228 ms, or the test wins. Against: with a true 5 ms pass the function lasts about 75 ms; capacity and pass period are unmeasured; the reference pass at 1,562 ms is outside this arithmetic.
- **`msgpack`.** File 0's caught heap corruption makes the handler write and flush inside the armed interval; the flush waits for the runner's next read; in a batch the same loop launches and collects eight programs between reads, so a pass can exceed 100 ms. Fits 346 and 364 ms in batches against 40 to 54 ms alone. Against: no pass of batch D was timed.
- Repair sensitivity: no evidence; not excludable without a v0.3.95 binary.

## 6. Protocol (about 10 minutes; compiler from step 4 on)

Inputs: `std_intern.exe` `d89e9235…`, `std_msgpack.exe` `6dc0c028…`, `tml.exe` `59f396b9…`; tool hashes recorded first. No build.

0. `python .sandbox/c4_os_semantics.py`: event set twice, size-0 pipe capacity, flush, real `Sleep(5)`.
1. Controls: `c4_slow_drain.py std_intern 30 threads`; the same for `std_msgpack`.
2. `intern`: `sleep:5` ×30; `exact:1`, `exact:5`, `exact:16` ×20 each; `hold:5:250` ×10 (no read for 250 ms).
3. `msgpack`: `exact:5`, `hold:5:50`, `hold:5:250`, ×20 each.
4. `python .sandbox/c4_runner_series.py lib/std/tests/intern/ std_intern 30`: the gate command minus `--no-cache`, about 3 s a run.
5. Only if step 4 shows no time-limit text: 10 gate-command runs with `--no-cache`, the same-session reference.

Counts fixed, no extension; a run ended by a tool deadline is "not passed". Python's sleep may differ from the runner's, hence `exact` and step 4. Thresholds, fixed now:

- **Mechanism sufficient, `intern`:** control 0/30 exit 99; `hold:5:250` ≥ 8/10 exit 99 with the program's own "exceeded 100ms" line.
- **Kind of event explained (measured):** the above; a natural arm (`sleep:5`, `exact:N`) ≥ 3 exit 99 with `basic` lacking its outcome; step 4 ≥ 3/30 time-limit text on the unchanged file with "exe reusable", durations within the range of the arm of matching period. The four historical runs stay inferred.
- **Fresh link not needed:** step 4 ≥ 1.
- **Refuted:** any control exit 99, or no arm reaching exit 99; `intern` stays unresolved and an instrumentation proposal follows.
- **Mechanism sufficient, `msgpack`:** `hold:5:250` ≥ 15/20 exit 99 with `float_bin_ext` open; `hold:5:50` and `exact:5` 0/20. Never "historical event explained".
- Nothing here counts as a gate pass.

## 7. My predictions

Step 0: waits return 0 then 258: 0.97; a size-0 pipe blocks at 4,096 bytes: 0.8; the flush waits for the reader: 0.75. Step 1: no exit 99: 0.93. Step 2: `hold:5:250` ≥ 8/10: 0.8; `exact:16` ≥ 10/20: 0.65; `exact:1` 0/20: 0.75. Step 3: `hold:5:250` ≥ 15/20: 0.6; `hold:5:50` 0/20: 0.85. Step 4: ≥ 3/30: 0.6; 0/30: 0.2.

## 8. Unresolved decisions

1. Put the result file back between runs, or stop the series at its first pass?
2. Step 5 and any instrumented build replace artifacts of record. RECOMMENDATION: instrument (runner keeps raw stderr and status; watchdog time stamps) only on "refuted", reported apart.
3. A batch-level msgpack run does not fit one hour.
4. If the thresholds hold, next code request (not this cycle): the runner reads each pipe continuously and prints the program's own message; the watchdog terminates before it writes; the 500 invalid frees become finding G-206.
