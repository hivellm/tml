# Reply 048 — voice B: the drain repair checked against the code

Nothing was implemented, built or run. Detail and sources: `llm-council/bench/2026-12-06-cycle5-feasibility.md`. Predictions 181 to 195 (02:36, before any execution): part 20 of `llm-council/bench/2026-12-05-voice-b-predictions.md`. Findings G-209 to G-211: review file 21. `P`, `C`, `T` = `testing_process.cpp`, `testing_coordinator.cpp`, `testing_test_cache.cpp` in `compiler/src/testing/`.

## 0. Challenge: polling needs one amendment

FACT (Cycle 4 record): read by one thread per pipe, the noisy test goes from start to pass in about 4 ms, so the writer refills the 4,096-byte pipe in about 0.3 ms. The imitation read each pipe three times in a row per pass, as `C:358-367` does, and still took one fill per pass.
HYPOTHESIS: "no sleep after progress" alone leaves the endings. The next pass comes microseconds later, before the writer has been woken; it reads nothing, counts as idle, and sleeps 15.6 ms. One fill per sleep remains.
RECOMMENDATION: after any byte, pass again without sleeping (yield) until W = 2 ms have gone by with no byte from any program; only then the idle sleep, unchanged. Cost: the coordinator thread is busy while output flows and for W after it. Support: a pass every 1.5 ms gave 0 of 20. Testable in 10 minutes with no compiler (step 0).

## 1. Patch sites

FACTS. A pass calls `read_stdout()`, `read_stderr()`, `is_done()` per program (`C:356-376`); each does one `PeekNamedPipe` and one `ReadFile` of all that is there, per pipe (`P:194-236`); then the sleep (`C:680-682`). Bytes drained inside `read_stderr()` and `is_done()` stay in `Process` until the next pass (`P:355-374`, `P:427-443`). The second loop (`C:893-903`, 10 ms) runs only with `--unified`. `wait(timeout)` reads once per wait of up to 50 ms (`P:385-411`; G-211). The other callers use `launch` and `wait()` only: `pipeline/tml_stage.cpp:146-151,213-219`, `query/query_core.cpp:279-285`.
RECOMMENDATION, smallest change:
1. `Process`: one read-only accessor "bytes drained and not yet taken". Read functions, final reads, job and `kill()` untouched.
2. `C:356-682`: progress = a returned chunk, that accessor, or an ended program; the sleep is replaced by the rule of section 0. Same rule in the `--unified` loop, reviewed only.
3. Optional, `wait(timeout)`: zero wait instead of 50 ms while bytes arrive; deadline, kill, final reads untouched. Fixtures then run at speed through `wait()`.
No inner read-until-empty loop and no byte budget: a visit takes what the pipe holds (about 4.2 KB a stream at most, measured) and programs are visited in turn.
Polling cannot fix (FACT, same thread): handling an ended program (`C:378-674`, coverage file included), starting one (`C:232-349`), `kill()` waiting up to 5 s (`P:458`), the final blocking reads (`P:370-371`). Durations unknown; the trace of section 4 measures them. The loop has no deadline to preserve (G-200); none is added.

## 2. Handles

FACTS (`P:245-353`): both pipe ends are created inheritable, the read ends then made non-inheritable; `CreateProcessA` inherits every inheritable handle (no handle list); the parent closes both write ends right after it (`P:318-319`). Programs are started one at a time, after compilation has returned (`C:1389-1390`, `C:1486-1488`), so one test program does not get another's write ends. Final capture: one drain, then blocking reads to EOF, stdout then stderr (`P:369-371`, `P:414-416`). `wait(timeout)` on expiry: `timed_out`, `kill()` (job terminated, wait up to 5 s, final reads, four handles closed, `P:445-475`), exit code -1.
NEW FACT (G-210): on a normal end nothing closes the four handles: the destructor calls `kill()` only when not done (`P:85-89`). The job stays open until the runner exits; kill-on-close does nothing for a program that ended by itself, and the EOF read waits for any process it left behind.
Finite descendant writer: feasible. The child starts a grandchild that inherits its standard handles and exits at once with a known code; the grandchild writes a tail under one pipe-fill per stream after 300 ms. Expected before and after: the child's code, both tails, return after about 300 ms. Reader cancellation: not needed.

## 3. Replay on unchanged programs

FACTS. `tests.json` holds no hash of a program file; reuse rests on presence and saved values (`T:336-445`, `T:493-554`). A loaded file whose `compiler_hash` differs from that of the library in place deletes the program of every entry (`C:1053-1058`, `T:560-585`). With no file nothing is deleted, and a suite with no entry whose program is on disk runs as it is: "exe found on disk (skip recompile)" (`C:1046-1061`, `C:1142-1151`).
MEASURED: the hash formula (`T:643-743`) is reproduced offline: `.sandbox/c5_compiler_hash.py` gives the saved `a0ede97400000031` for the library of record, 9 s (G-209).
METHOD:
1. Before the build: `tests.json` moved to `.sandbox/`; binaries of record and selected programs kept there as single files; SHA-256 of each and of every file of the cache folder.
2. No runner starts while a `tests.json` is in place: the series tool removes the one the previous trial wrote. The deleting state cannot occur.
3. Trial command of Cycle 4: `tml test --filter=<folder> --no-fail-fast --no-color`.
4. Proof per trial: program SHA-256 before and after = kept copy; log has "exe found on disk" and "0 need recompilation", no "Compiler/runtime changed", no compile line; cache folder unchanged per block.
5. Arms alternate by copying each build's libraries over `plugins/`. End state: binaries of record and original `tests.json` back, proved by hash; the other libraries kept in `.sandbox/`.
Limit: no second runnable compiler can be kept (it needs a `plugins/` folder), so arms alternate in blocks.

## 4. Matched observation

RECOMMENDATION: a trace behind one environment variable, the same code in both builds, one line per ended program, written at `C:378` before classification: suite, arguments, raw exit code, `timed_out`, bytes and checksum per stream, classification chosen, passes, longest gap between two visits, largest read, time spent handling the end, longest pass. The printed report is unchanged: for code 99 it still drops the status and the output; the trace line holds both.
Overhead: two clock reads per visit, one buffered line per ended program. Check: arm O (binaries of record, no trace) against arm A (trace, old pacing), alternating; A is a baseline only if both show at least 10 of 30 endings.

## 5. Permanent regression target

FACT: `tml_tests` holds the ten `Process` cases and does not build (G-100, G-101); three small one-file targets do (`compiler/CMakeLists.txt:2134-2149`).
RECOMMENDATION: a fourth, `tml_process_tests`: the existing `tests/testing/testing_process_test.cpp` plus one new file with its own `main` (child modes), built by `scripts\build.bat --tests --target tml_process_tests`. Children write unbuffered pieces of about 100 bytes (one large write is not held by the pipe). Cases through production `Process`:
a. 256 KiB on stdout, on stderr, on both; every byte compared with the generated pattern.
b. Bulk, then an unterminated tail, exit codes 3 and 99: tail and code exact.
c. Existing `TimeoutKillsProcess` plus a silent sleeper: `timed_out`, -1, return within T to T + 1 s.
d. The descendant of section 2.
e. Eight at once in one thread, two noisy, six quiet: all complete, quiet ones not delayed.
f. Timing: case a under 600 ms (today 64 fills: about 1 s polled, 3.2 s through `wait()`); the only cases that tell old from new.
It covers `Process` and the pacing rule, not `execute_suites_parallel`: that is the real-runner replay, plus one TML test in the tree writing about 60 KB in one test function (INFERRED: fails about half the time today).

## 6. Protocol to lock

Builds: 0 of record; 1 = trace and new target, old pacing; 2 = 1 plus the change. Arms O, A, B. One machine, one session, nothing else running, same command, concurrency and program files.
- Step 0 (no compiler, 10 min): imitation on the kept interning program, 30 runs each: `Sleep(5)`, threads, the rule with W = 0, with W = 2 ms. An ending or a median above 60 ms with W = 0 confirms the window. An ending with W = 2 sends the design back before any C++.
- Step 1 (at most 60 min): build 1; target once (a to e pass, f fail); a silent control test built once (one function, 1 s, no output); sanity O 10, A 10.
- Step 2 (at most 60 min): build 2; target three times; interning replay in blocks O 10, A 10, B 20, three times (O 30, A 30, B 60); MessagePack and silent control 10 each in A and B; restore.
RETAIN: O and A each at least 10 of 30 code 99; B 0 of 60 with exit 0 and 59,820 stderr bytes in all (checksum recorded, not required); target green 3 of 3 on build 2, a to e green on build 1; silent control raw 99 with the time-limit text 10 of 10 in A and B; MessagePack never a pass, its raw exit and stderr bytes in B not below A; runner processor time per trial in B at most A's median + 100 ms, passes per second in the silent control at most 1.5 times A's.
REVISE: B 1 to 9 of 60; or only the processor limits fail; or a timing case fails once in three.
REJECT: B 10 or more; or a byte or exit mismatch on build 2 in a case build 1 passes; or a silent control not ended or not classified in B.
INCONCLUSIVE: O or A below 10 of 30; a trial without the proof of section 3; a missing outcome; the machine not quiet.
0 of 60 bounds the rate below 5% (95%). No verdict speaks of the limit thread, of the historical events or of the enum gate.

## 7. Cost, predictions, limits

Build after a two-file runner change: not measured, estimate 3 to 6 min; 30 real-runner trials 88 s (measured). With implementation, step 1 about 45 min, step 2 about 40 min. Optional step 3, descriptive: the whole gate on the 200 unchanged programs, one run per arm, 12 to 22 min each.
May be left out: step 3; the `--unified` loop; checksums of real programs' output; arm O beyond 10 once A reproduces.
Limits: the UNIX half of `Process` is neither built nor run here; one build tree.
Voice B predicts: imitation with W = 0 shows an ending 50%, with the window none 85%; O and A each 12 to 26 of 30 (85%, 80%); B 0 of 60, 80% (built with W = 0: at least one, 60%); target on build 1 as stated 70%, green on build 2 75%; silent control 85%; each step within its hour 70%.
