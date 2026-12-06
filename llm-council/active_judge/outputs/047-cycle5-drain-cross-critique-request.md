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

Cross-critique only; proposals attached in full. Answer within 10000 characters. Label facts with sources, hypotheses, recommendations. Give strongest objection to both bounded activity-aware polling and dedicated readers, correct factual overclaims, then state preferred first bounded patch and evidence that changes choice. Address F's forced sleep after active-pass cap versus recurring backpressure; E's claims that drain rate alone decides and threads cost nothing; inherited-writer EOF and cancellation/join ordering; preserving final output without new lifecycle policy; shared Process callers and coordinator parsing stalls. Do not assume unchanged API proves unchanged behavior. Distinguish Process capture from coordinator reporting, especially discarded status/stderr for code 99. Identify minimum feasible regression and matched real-runner validation, including safe unchanged-executable replay after DLL cache invalidation. Exact byte/hash equality needs deterministic fixtures or demonstrated stable reference, not assumed warning stability. Propose acceptance thresholds separately from predictions; final protocol/predictions follow B review. No historical-event closure, no enum gate clearance, no watchdog/deadline redesign. End with concise code questions B must settle. No second critique round.

---

# Attachment: docs/analysis/general-review-2026-12/20-how-the-runner-reads-a-test-program-2026-12-06.md

# 20 — How the test runner starts, reads and ends a test program

**Question this file answers:** the council's next code work is the way the
test runner reads the output of a test program (decision 09 and plan 10 of the
judge). What does the runner do today, what was measured about it, and what
does a rebuilt runner do to the test programs a comparison needs unchanged?

**Short answer.** The runner serves every running test program from one loop
in one thread. In each pass it takes from each of the two pipes of a program
what is there at that instant, at most three times in a row, and when no
program ended in the pass it sleeps 5 ms, which lasts 15.6 ms on this machine.
A pipe holds 4,096 bytes, so a program that writes more waits for a later
pass. The loop has no time limit of its own: only the limit inside the test
program ends a test that takes too long, which is the cause, read in the code,
of finding G-200. The runner is compiled into the same library file as the
code generator, and when that file changes the runner deletes every test
program it built before.

**How this was done.** Read on 2026-12-06 between 01:56 and 02:10 by voice B,
in the source of the work tree: v0.3.96, with the enum repair in it,
uncommitted. The files of the runner are the same as in v0.3.95 (no
difference under `compiler/src/testing/`, `compiler/include/testing/`,
`compiler/tests/testing/` and in `compiler/runtime/core/essential.c`).
Nothing was built or run for this file; the measurements are those of request
044 (`llm-council/bench/2026-12-06-cycle4-drain-experiment.md`). Facts only:
no proposal, and no reading of how the change should be made. Labels:
**CODE** (read in source by the author of this file), **MEASURED** (run or
counted, with its date), **DOC** (taken from another file of the repository),
**INFERRED**, **NOT MEASURED**.

---

## 1. Where the code is and what it is built into

- CODE. `compiler/src/testing/testing_process.cpp` (849 lines) is the process
  wrapper `Process`: start, read, wait, end. It was last changed on
  2026-02-27. `compiler/src/testing/testing_coordinator.cpp` (1,627 lines)
  holds the loop that starts the test programs and collects their results;
  last changed on 2026-07-18.
- CODE. Both are compiled into the static library `tml_cli`, which is linked
  into `plugins/tml_compiler.dll` (71.9 MB), the file that also holds the type
  checker and the IR generator. `tml.exe` is a small launcher that loads it
  (`compiler/CMakeLists.txt:1775-1785, 1875-1888, 1945-1951`).
- CODE. `Process` has other users: two call sites in
  `compiler/src/pipeline/tml_stage.cpp`, one in
  `compiler/src/query/query_core.cpp`, and a second loop of the coordinator
  for the mode that links all tests into one program (`--unified`,
  `testing_coordinator.cpp:886-916`).

## 2. How a test program is started (Windows)

- CODE (`testing_process.cpp:245-353`). Two anonymous pipes, one for standard
  output and one for standard error, each made with `CreatePipe` and size 0,
  which asks for the system's default. Standard input is the runner's own. A
  job object set to end its processes when it is closed holds the program and
  its descendants. The program is created suspended, put in the job, resumed.
- MEASURED 2026-12-06. Such a pipe holds 4,096 bytes on this machine. A write
  that does not fit waits until a reader takes data. `FlushFileBuffers` on the
  write end waits until the reader has read everything.
- CODE (`testing_coordinator.cpp:133-139, 232-246`). One program per group of
  test files, started with `--run-all`. One test alone is started with
  `--test-index=N`; that form reruns the tests that never started when a
  program ended early. At most `max_concurrent` programs run at once: the
  option `--test-threads`, by default the smaller of 8 and the hardware
  threads (8 here; the machine has 32).
- CODE (`:247-268`). A time limit `opts.timeout` is computed for each
  program: the option `--per-test-timeout` (10 s by default) times the number
  of tests, plus 2 s, for `--run-all`; the option plus 1 s for one test; at
  most 60 s per file. It is stored in the process object.

## 3. How the output is read

- CODE (`testing_process.cpp:194-236`). `read_pipe_nonblocking`: one
  `PeekNamedPipe`; if it reports bytes, one `ReadFile` of that count. There is
  no loop. `drain_pipes()`: one such read of standard output, then one of
  standard error, each appended to a buffer in memory.
- CODE (`:355-374, 427-443`). `read_stdout()`, `read_stderr()` and `is_done()`
  each call `drain_pipes()` once before their own work. The two readers hand
  over the buffer and empty it.
- CODE (`testing_coordinator.cpp:355-376, 680-682`). One pass of the loop, for
  each running program in turn: `read_stdout()`, `read_stderr()`, `is_done()`,
  which is three drains a few instructions apart. If the program has ended,
  its results are handled at once (section 4). After every program was
  visited, and only if none ended in this pass: `sleep_for(5 ms)`.
- MEASURED 2026-12-06. `Sleep(5)` on this machine, 60 times: median 15.6 ms,
  least 7.3 ms, most 17.0 ms.
- CODE. All of it is one thread: starting programs, reading, parsing the
  results of a program that ended, reading and deleting coverage files
  (`:379-674`). While the results of one program are handled, no other
  program is read.
- CODE (`:396-472`). The standard output of a test program is a stream of
  JSON lines, one event per test start and per outcome. It is parsed only
  after the program ended, from the whole text gathered until then.
- CODE (`testing_process.cpp:479-562`), other systems. `drain_pipes()` calls
  `poll` with a wait of 0 and reads each ready pipe until a read would wait,
  so it takes all that is there. The loop and its sleep of 5 ms are the same.

## 4. How the end is seen and named

- CODE (`testing_process.cpp:355-374`). `is_done()` asks
  `WaitForSingleObject(process, 0)`. Once the program has ended: the exit code
  is kept, one more drain, then each pipe is read to its end with blocking
  reads of 4,096 bytes. Such a read ends when every holder of the write end
  has closed it.
- CODE (`testing_coordinator.cpp:378-381`). Then `wait(100 ms)` is called. The
  program has ended, so it returns at once with the exit code and with
  `timed_out` false.
- CODE (`:480-523`). When a program ended with a code other than 0 and a test
  that had started has no outcome, that test gets: `[X002] TIMEOUT` if
  `timed_out`; `[X002] TIMEOUT: test exceeded <N>ms limit — killed` if the
  exit code is 99, where N is the runner's option (10000 by default) and not
  the limit that applied, 100 ms for a normal test (G-201); otherwise
  `[X003] CRASH: ` followed by all the program wrote on standard error. For
  exit code 99 the result keeps neither the code nor the standard error
  (G-207). Tests that never started are queued again, each alone.
- CODE (`compiler/runtime/core/essential.c:1259-1316`). Exit code 99 is the
  test program ending itself: a thread inside it waits for each test function
  for at most the limit, then prints `FATAL [test] TIMEOUT: test exceeded
  <limit>ms limit — killed` on standard error, flushes, and ends its own
  process with code 99.

## 5. G-200, the cause read in the code: the loop has no time limit of its own

G-200 (file 15) recorded a test program that kept one processor busy for
6 min 52 s while the runner waited, until it was ended by hand. Why the limit
did not apply was not looked for then.

- CODE. The only code that compares the clock with a deadline, sets
  `timed_out` and ends the program is `Process::wait(timeout)`
  (`testing_process.cpp:376-425`; `:689-760` on other systems). `is_done()`
  has no such check on either system (`:355-374`, `:660-687`), and the file
  starts no timer and no thread.
- CODE. While a program runs the loop calls only `read_stdout()`,
  `read_stderr()` and `is_done()`; it calls `wait(100 ms)` only after
  `is_done()` returned true (`testing_coordinator.cpp:357-379`), and it never
  compares the time a program has run with anything. The `--unified` loop
  does the same with a sleep of 10 ms (`:893-912`).
- CODE. So `opts.timeout` of section 2 is computed, stored and never applied
  in a test run; `timed_out` cannot be true there; the two places that print
  `[X002] TIMEOUT` alone (`:495-497`, `:609-616`) cannot be reached.
- CODE. A comment gives "the in-EXE per-test watchdog still enforces per-test
  limits" as the reason the runner's own cap may be generous (`:260-263`).
  That cap is the one never applied.

INFERRED. A test program that neither ends nor is ended by its own limit
thread keeps the runner waiting until somebody stops it. The limit thread
covers a test function while it is watched; it does not cover a program that
spins outside a test function, and under hypothesis G-208 not every test
function is watched.

NOT MEASURED. No run was made with a program that hangs on purpose.

## 6. What was measured on 2026-12-06 (request 044)

Two test programs kept from the gate of 2026-12-05, unchanged, built by
v0.3.96. `std_intern.exe` writes 59,820 bytes on standard error in a complete
run (500 warning lines, G-206) within a few milliseconds. `std_msgpack.exe`
reports a caught heap corruption in its first file and ends with code 1.

| Who read the program | Program | Ended by its own limit (code 99) | Duration of the program |
|---|---|---|---|
| one thread per pipe, no wait | intern | 0 of 30 | 18 to 25 ms |
| the runner's way, `Sleep(5)` between passes | intern | 15 of 30 | ended: 131 to 146 ms; not ended: 217 to 248 ms |
| the same, wait of exactly 1 ms | intern | 0 of 20 | 36 to 46 ms |
| the same, wait of exactly 5 ms | intern | 0 of 20 | 89 to 185 ms |
| the same, wait of exactly 16 ms | intern | 11 of 20 | ended: 139 to 157 ms; not ended: 239 to 258 ms |
| nothing read for 250 ms, then `Sleep(5)` | intern | 6 of 10 | ended: 263 ms; not ended: 334 to 336 ms |
| **the real runner**, kept file, no compile | intern | 20 of 30 show the time-limit text | failing: 124 to 138 ms; passing: 217 to 240 ms |
| one thread per pipe, no wait | msgpack | 0 of 30 (30 times code 1) | 15 to 22 ms |
| nothing read for 50 ms | msgpack | 0 of 20 (20 times code 1) | 68 to 74 ms |
| nothing read for 250 ms | msgpack | 20 of 20, the crashed file left with no outcome | 262 to 265 ms |

- MEASURED. Each run that ended with code 99 carries the program's own
  time-limit line. One read never took more than 4,182 bytes. With
  `Sleep(5)` a complete run of the interning program needed 15 to 17 passes
  of the imitation, 15.5 ms apart: about 3.7 KB a pass, one pipe-fill,
  although each pass reads three times.
- MEASURED. In 28 runs of the slow readers the interning test took two to
  three times its limit, was not ended and printed no limit line (G-208).
- MEASURED. Under the real runner, the exit code of the program, its standard
  error and the pace of the loop could not be seen: the runner logs none.
- DOC (G-201, measured 2026-12-05). The test program of `lib/std/tests/crypto/`
  has files that take 37 to 919 ms against the limit of 100 ms; started the
  runner's way it ended with code 99 in 3 of 6 runs alone and in 52 of 60
  runs with four copies at once. A `std_crypto.exe` built later by v0.3.96 is
  in the cache folder.

The tools of request 044 are scratch files outside the repository: an
imitation of the runner's reading with a choice of paces, and a series tool
that starts the real runner on one folder and puts the saved results back
before each trial. 220 imitation runs took 42 s; 30 trials of the real runner
took 88 s.

## 7. What a rebuilt runner does to the test programs already built

- CODE (`compiler/src/testing/testing_test_cache.cpp:643-705`). The runner
  computes a "compiler hash": the version text plus a CRC-32C of the content
  of `plugins/tml_compiler.dll`.
- CODE (`testing_coordinator.cpp:1028-1060`,
  `testing_test_cache.cpp:560-585`). At the start of a test run that value is
  compared with the one saved in `build/debug/cache/tests.json`. If they
  differ, every cached test program is deleted together with its `.lib`,
  `.pdb`, `.exp` and `.ilk` files, and the saved results are cleared.
- INFERRED from the two points above and section 1: any change to the runner
  changes that library file, hence the value.
- MEASURED 2026-12-06 02:05. The cache folder holds 200 test programs, 197 of
  them built by v0.3.96 between 2026-12-05 21:02 and 2026-12-06 00:16. DOC:
  building them takes the four parts of the gate, 12 to 22 minutes of wall
  clock each in the reference runs of 2026-12-05.
- MEASURED 2026-12-06. A test run without `--no-cache` on a folder whose saved
  result is a failure starts the cached program again without compiling: 30
  of 30 trials on `lib/std/tests/intern`, about 3 s each. The runner rewrites
  `tests.json` in every trial.
- Single-file copies of the two kept programs and of `tests.json` are in the
  scratch folder; their hashes are in the bench record of request 044.

## 8. The tests of this code that exist

- CODE. `compiler/tests/testing/testing_process_test.cpp` has ten cases:
  start and capture standard output, exit code, standard error, an
  environment variable, `wait(2 s)` ending a program that sleeps 60 s,
  `is_done()` after `wait`, ten programs at once, descendants ended with the
  parent, elapsed time, a program that does not exist. None writes more than
  one line. `testing_coordinator_test.cpp` has thirteen cases about the
  option and result structures; none starts a program.
- DOC (file 06, G-100 and G-101). Both files belong to the large C++ test
  program `tml_tests`, which has not built since March 2026. INFERRED: none
  of these cases has run since.
- CODE and MEASURED. Three small C++ test programs do build and run. Each is
  one test file linked with `tml_cli`, the GoogleTest main and, under Zig CC,
  the `oldnames` library (`compiler/CMakeLists.txt:2131-2180`), built with
  `scripts\build.bat --tests --target <name>`. Their program files are dated
  2026-12-05.
- A search by file name under `compiler/tests/` found no test about the
  runner, a time limit or a noisy program.

## 9. Rules this cycle is under (DOC: plan 10 and the owner's rules)

- One build tree. No copy of the repository, no second tree, no new directory
  anywhere; scratch is single files in the existing scratch folder. A
  compiler that can be started needs its `plugins/` folder beside it, so a
  second runnable compiler cannot be kept; single program and library files
  can be copied out and copied back.
- Build only through `scripts\build.bat`. One user of the compiler at a time.
- The enum repair stays in the work tree, uncommitted. Any compiler built now
  holds the enum repair and whatever is changed in the runner; the library
  file of record holds the enum repair and the runner as it is today.
- No commit and no push in the cycle. No change to the enum code, the
  libraries, the time limits, the limit thread or the grouping of tests.
- Each experiment within one hour on the owner's machine.

## 10. Not measured, not known

- How many bytes the real runner takes per pass and how long a pass lasts,
  alone or with eight programs. "One pipe-fill per pass" comes from the
  imitation.
- How long `scripts\build.bat` takes after a change to the two runner files
  only. DOC: the log of the build of the enum repair, 130 source files
  compiled and the libraries linked, spans 60 s.
- Whether the large C++ test program builds today.
- The order of the signals of the limit thread (G-208).
- The runner with several noisy programs at once: the 30 trials ran one
  program at a time.
- Anything on a system other than this Windows machine.


---

# Attachment: llm-council/active_judge/outputs/046-cycle5-drain-proposals-A.md

Position: local runner-side prompt reading can remove the reproduced backpressure time-limit endings, if “prompt” means bytes are taken from both pipes before a 4,096-byte pipe stays full across a 15.6 ms sleep. It cannot fix G-200, because the stored timeout is never enforced; do not touch that here. Preferred scope: opt-in dedicated pipe-reader capture for test-runner child processes only, not a global `Process` behavior change.

Reading chosen: “local prompt reading” means changes inside `compiler/src/testing/testing_process.cpp` / `testing_coordinator.cpp` drain and end handling only. No enum, library, timeout, watchdog, grouping, warning, commit, push, or new engine work.

**FACT** file 20 §3: Windows drain is one `PeekNamedPipe`, one `ReadFile`, no loop; coordinator does `read_stdout()`, `read_stderr()`, `is_done()` per program, three drains, then `sleep_for(5 ms)` only when none ended. **FACT** file 20 §3: `Sleep(5)` measured median 15.6 ms. **FACT** file 20 §2/§6: pipe holds 4,096 bytes; `std_intern.exe` writes 59,820 stderr bytes; real runner showed time-limit text in 20 of 30, while thread-per-pipe showed 0 of 30. **HYPOTHESIS:** that is causal: intermittent pipe fill stalls stderr writer long enough for in-EXE limit thread to fire or to distort which tests are watched; G-208 order stays unresolved.

Comparison:

- **RECOMMENDATION preferred: dedicated pipe readers, opt-in.** Two reader threads per child, blocking `ReadFile` until EOF, append into mutex-protected stdout/stderr buffers. `is_done()` stays process-handle wait only. After process exit, join readers after job-object close has terminated descendants; bounded join must preserve current behavior, so if EOF never arrives, report capture-incomplete rather than invent success. Pros: removes scheduler quantum from drain path, preserves byte completeness and exit status, keeps genuine `wait(timeout)` semantics. Cons: threads, shutdown ordering, inherited-handle EOF risk.
- Activity-aware fair polling: smaller diff. Drain until empty per pipe; never sleep after progress; sleep only when all running children had empty pipes and none exited; round-robin start index rotates. **EXTERNAL (unverified):** `Sleep(1)` may still exceed 1 ms unless timer resolution changes; B must measure `Sleep(1)`, `PeekNamedPipe` cost, and whether overlapped pipe I/O is available. Risk: under eight noisy processes it still serializes readers and can starve stderr while stdout has data unless fairness is explicit.
- Overlapped I/O + events: likely best long-term, **EXTERNAL (unverified)**: anonymous pipes support overlapped reads on Windows; B must verify in this SDK and handle `ERROR_IO_PENDING`, partial reads, cancellation. Reject now: too much new C++ for this cycle.
- Do nothing in `Process`, buffer in coordinator only: insufficient; pipes still fill between passes.
- New execution engine: rejected by owner constraint.

Why starvation happens: **FACT** file 20 §3 one thread starts programs, drains, parses ended programs, reads/deletes coverage files; while one result is handled no other program is read. **HYPOTHESIS:** a JSON-heavy ended program plus seven noisy children makes later children wait whole result-handling bursts. Dedicated readers decouple capture from parse; fair polling only shortens average wait and still has parse-induced gaps.

Idle CPU: reader threads block in `ReadFile`, so near-zero when idle. **EXTERNAL (unverified):** blocked pipe reads do not spin; B confirms with CPU sampling during 60 s sleeper. Fair polling with no-sleep-after-progress can spin only while bytes arrive; require exponential backoff 0.5→4 ms capped below measured badness, threshold REC: idle runner CPU <1% with one sleeping child.

Concurrent noisy processes: dedicated readers scale per pipe; global mutex must be per-process buffer or short lock only. **RECOMMENDATION:** metric: max observed single `ReadFile` byte count, count of passes, per-pipe high-water pending from periodic `PeekNamedPipe` in a debug-only build if cheap; no warning suppression. Threshold REC: intern stderr complete 59,820 bytes in 30/30; code 99 in 0/30; eight concurrent intern-like children no lost outcomes and no child exceeds 2× its thread-per-pipe median from backpressure alone.

Final output: **FACT** file 20 §4 after `is_done()` true, runner does one drain then blocking 4,096 reads to EOF; blocking read ends only when every write-end holder closes. Preserve exact ordering: exit code stored first, final capture completed second, parse only whole text. **FACT** file 20 §3 stdout parsed only after program ended. Reader design must keep that: parse from completed buffer only after EOF join/capture-complete flag.

Inherited handles: hazard pre-exists because final EOF already waits for all writers. **RECOMMENDATION:** no new guarantee. Record `capture_eof=false` if readers do not EOF before existing final path would have returned; never mark passed from partial stdout. Job object still kills descendants on close per file 20 §2; external inherited writers outside job can hold pipe open, same as today.

Shutdown: normal path: process exit observed → wait job close semantics unchanged → readers see EOF → buffers sealed. Timeout path unchanged because `Process::wait(timeout)` remains only timeout enforcement and is not repaired. Kill path must close handles/job so blocked readers exit; no detached threads. Add assertion-free failure result, not crash.

Other `Process` callers: **FACT** file 20 §1 two `tml_stage.cpp` calls, one `query_core.cpp`, unified loop. **RECOMMENDATION:** make threaded capture opt-in constructor/flag used by coordinator and `--unified` only after parity evidence; default `Process` remains byte-compatible for pipeline/query callers this cycle. If flag is impossible without touching callers, fall back to fair polling.

Regression coverage despite broken large C++ target: **FACT** file 20 §8/G-100/G-101 `tml_tests` not built since March; three small C++ test programs build via `scripts\build.bat --tests --target <name>`. **RECOMMENDATION:** extend only existing small Process test target with cases: >4,096 stderr burst, interleaved stdout/stderr, exit 99 line preserved, descendants closed with parent, nonexistent program, `wait(2 s)` kills 60 s sleeper. Keep all inside existing tree; scratch single files only in `.sandbox`.

Baseline despite DLL CRC invalidation: **FACT** file 20 §7 any runner change changes `tml_compiler.dll`, compiler hash, deletes cached test programs and saved results; cache has 200 programs; gate builds 12–22 min each part. Strategy: before rebuild, run current runner on kept `std_intern.exe`/`std_msgpack.exe` and existing cached folders; store raw JSON/logs and copied `tests.json` as single files in `.sandbox`. After rebuild, use `--no-cache` or already-restored folder state so same unchanged executables run, not newly compiled ones. Compare executable path, hash, command line, exit code, stdout/stderr bytes, wall time.

Raw metrics to emit: child path hash; start/end timestamps; exit code; `timed_out`; stdout bytes; stderr bytes; stderr hash; first/last stderr line; code-99 count; per-run wall; runner wall; peak pipe pending if measurable; number of drain passes; number of reader wakeups; capture EOF flags; inherited-handle EOF timeout count; CPU during sleeper.

Decision thresholds, **RECOMMENDATION not measured:** intern code-99/time-limit text: baseline 20/30 from file 20 §6; repaired target 0/30. Complete capture: stderr exactly 59,820 bytes and same hash as thread-per-pipe reference in 30/30. Exit status: msgpack code 1 in 30/30, crashed-file outcome absent exactly as baseline unless capture changes it, then report separately. Wall: intern median ≤60 ms and p90 ≤100 ms under one child; falsify if >150 ms or any complete-output run still ends 99. Genuine timeout: existing `wait(2 s)` sleeper still `timed_out=true` within REC 2.0–2.5 s. Idle CPU: <1% during 60 s sleeper. Concurrency: eight noisy children, no test left outcomeless due runner, per-run stderr complete 30/30 aggregate.

One-hour experiments: E1 baseline current runner 30 intern +30 msgpack using kept exes, save raw. E2 build one tree via `scripts\build.bat`; DOC file 20 §10 enum-repair build log spanned 60 s, but runner-only rebuild time NOT MEASURED; abort if build exceeds 45 min. E3 repaired runner same exes 30/30. E4 sleeper/exit-status small C++ target. E5 eight concurrent noisy children if E3 passes.

Evidence that changes my choice: if fair polling reaches 0/30 code 99, complete 59,820 bytes, p90 ≤100 ms, and eight-child no-starvation without threads, choose it as smaller scope. If dedicated readers alter inherited-handle EOF, break pipeline/query callers, make idle CPU >1%, or fail shutdown after job kill, revert to fair polling or stop. If complete capture still shows code 99, backpressure is necessary not sufficient; next suspect is G-208 watchdog coverage, not drain.


---

# Attachment: llm-council/active_judge/outputs/046-cycle5-drain-proposals-C.md

**RECOMMENDATION:** Repair runner drain scheduling first, using activity-aware, fair polling with bounded service per pipe and process. **HYPOTHESIS:** This can remove reproduced backpressure-induced time-limit endings without changing executable bytes, capture contents, exit status or existing timeout behavior. **RECOMMENDATION:** Do not claim universally bounded completion while inherited write handles can keep pipes open.

### Evidence and scope

- **FACT — file 20, §§3–6, G-200:** Coordinator sleeps when no process ended, even when processes produced output; its stored process timeout is never enforced. Current completion includes blocking reads until every writer closes.
- **FACT — file 20, §6:** Prompt dedicated readers eliminated interning program’s code-99 endings in recorded trials, while real runner reproduced time-limit text. Delaying reads also changed msgpack’s observed ending.
- **HYPOTHESIS:** Pipe-service latency, rather than capture throughput alone, causes reproduced endings. Replacing single reads with unlimited draining would not necessarily fix scheduler sleep or time spent handling completed results.
- **RECOMMENDATION:** Change only drain service and its scheduling, with focused regression coverage. Leave enum, libraries, timeout calculation, watchdog, grouping and failure classification untouched. Do not suppress warnings or introduce another execution engine.
- **FACT — file 20, §6, G-208:** Some slow-reader runs exceeded their test limit without ending. Therefore, successful draining cannot establish watchdog correctness.
- **RECOMMENDATION:** Historical gate events remain unresolved. Runner improvement cannot clear enum gate.

### Preferred repair: activity-aware fair polling

**RECOMMENDATION:** Make drain progress visible through internal service results. Distinguish bytes read, no data, pipe closure and read failure; do not confuse “no data now” with EOF. Preserve public capture and exit-status behavior.

**RECOMMENDATION:** Service stdout and stderr in bounded chunks, rotate first-served process between passes, and alternate first-served pipe. Apply both byte and elapsed-service budgets so continuously noisy children cannot monopolize coordinator.

**RECOMMENDATION:** Treat exhausted service budget as pending work. Revisit other children before servicing that pipe again. Avoid unbounded “read until empty” loops.

**RECOMMENDATION:** After actual read progress, immediately perform another fair pass rather than unconditional sleep. After a complete pass without progress, use existing idle sleep initially. Observe child completion during every pass.

**HYPOTHESIS:** This removes deliberate sleeps while producers are demonstrably active, but retains vulnerability to output arriving immediately after an empty pass. It also cannot service pipes while coordinator performs synchronous result processing.

**RECOMMENDATION:** Measure those gaps before adding short busy-poll windows or changing idle backoff. Do not replace current sleep with permanent spinning or assume shorter requested sleeps provide precise wakeups.

**FACT — file 20, §3:** Completed-result parsing and coverage processing happen on drain thread and suspend service to other programs.

**RECOMMENDATION:** If measurements show these pauses cause remaining failures, prefer dedicated readers over broad result-processing redesign. Keep first repair local rather than silently expanding scope.

### Alternatives

**RECOMMENDATION — Dedicated pipe readers:** Keep this as next choice, not default first patch. Independent readers directly address coordinator stalls and already have positive experimental evidence from unchanged programs.

**FACT — file 20, §6:** Experimental dedicated readers were not production `Process` implementation; their success does not validate production ownership, shutdown or capture synchronization.

**EXTERNAL (unverified):** Separate blocking readers can drain stdout and stderr without coordinator polling, but introduce synchronization, reader lifetime and cancellation obligations. B must confirm available Windows cancellation operations, handle ownership and existing `Process` destruction paths before choosing this design.

**RECOMMENDATION:** If selected, use independent service for both pipes, preserve per-stream byte order, and serialize buffer transfer against appends. Capture snapshots must not lose bytes during concurrent `read_stdout()` or `read_stderr()` calls. Join readers before freeing buffers or handles.

**HYPOTHESIS:** Dedicated readers better tolerate concurrent noisy programs and expensive completion handling. Their idle CPU could remain low with blocking reads, but thread overhead and shutdown correctness remain unmeasured.

**RECOMMENDATION — Larger pipes:** Do not choose this as repair. Extra capacity can postpone backpressure without establishing prompt service.

**RECOMMENDATION — Faster fixed polling:** Use only as diagnostic comparator if cheap. It does not address coordinator stalls, fairness or unlimited final reads.

**RECOMMENDATION — Overlapped/event-driven replacement:** Exclude from initial scope. Added process-I/O machinery needs separate justification; current evidence supports testing smaller repair first.

### Completion, inherited handles and timeout preservation

**FACT — file 20, §§2,4:** Child and descendants occupy a job object. Current `is_done()` reads pipes to EOF after direct child exits; EOF requires every writer to close.

**EXTERNAL (unverified):** Direct-child exit alone does not establish pipe EOF when descendants retain write handles. B must verify actual inheritance configuration and reproduce this with focused helper.

**RECOMMENDATION:** Separate these conditions explicitly in implementation review: child exited, exit code recorded, buffered bytes captured, and pipe EOF observed. Do not substitute any one for another.

**RECOMMENDATION:** For finite writers that close handles, capture must include trailing output after child exit. Read stdout and stderr fairly through completion; sequential blocking EOF reads must not leave another live writer blocked on other pipe.

**HYPOTHESIS:** Unrestricted descendant output makes universally bounded shutdown and complete capture incompatible: writer can retain pipe indefinitely or continue writing indefinitely.

**RECOMMENDATION:** Do not resolve that conflict by silently discarding output, inventing EOF grace deadline, killing descendants earlier, or adding coordinator timeout. Those would change lifecycle policy beyond requested repair.

**RECOMMENDATION:** B must establish existing descendant/cleanup contract before changing final-drain behavior. If bounded, complete final capture requires new lifecycle policy, report scope blocker. A polling-only patch may still proceed for reproduced backpressure case, but must explicitly retain—not claim to solve—existing inherited-handle completion risk.

**FACT — file 20, §§5,8, G-200:** Coordinator does not enforce stored timeout; direct `Process::wait(timeout)` has timeout enforcement and existing regression coverage.

**RECOMMENDATION:** Verify existing `wait(timeout)` still terminates controlled hanging child and reports timeout. Verify controlled self-exit with code 99 retains exit code and captured stderr at `Process` layer. Do not describe either check as validating missing coordinator deadline or proving watchdog reliability.

### Other callers

**FACT — file 20, §1:** `Process` also serves pipeline, query and unified-runner callers.

**RECOMMENDATION:** Preserve their method signatures and buffering semantics wherever possible. Inspect each call sequence for assumptions about blocking, buffer consumption, repeated `is_done()`, `wait()`, destruction and moves.

**RECOMMENDATION:** Prefer coordinator-local scheduling plus narrow internal progress reporting over replacing every caller’s lifecycle. Test mixed capture calls, direct `wait()` without coordinator polling, repeated completion queries and destruction after partial consumption. Unified runner needs explicit check; do not assume main-loop change reaches it.

### Cheapest discriminating validation

**RECOMMENDATION:** B should first confirm target wiring, saved artifacts, replay feasibility and current final-drain behavior. Final protocol and performance predictions should follow that feasibility report; thresholds below are proposed acceptance rules, not measurements.

1. **Establish replay without rebuilding test programs.**  
   **RECOMMENDATION:** Save relevant executable bytes, cache metadata, current DLL and hashes as individual files in existing `.sandbox/`. Record exact commands and loaded DLL hash. Use one build tree and no runnable compiler copy.

2. **Capture unchanged-runner baseline before patch.**  
   **RECOMMENDATION:** Reuse saved interning and msgpack executables through real runner where possible. Record executable hashes before and after each launch. Add a baseline focused `Process` harness only if build wiring permits.

3. **Build focused coverage through supported entry point.**  
   **FACT — file 20, §8:** Existing small GoogleTest targets link `tml_cli`; large `tml_tests` target has documented build failure.  
   **RECOMMENDATION:** Add analogous small target for focused `Process` regressions and build only through `scripts\build.bat`. Do not fix large target. Keep scratch output in existing `.sandbox/`; do not touch frozen `compiler-tml/`.

4. **Preserve same executable after runner rebuild.**  
   **FACT — file 20, §7:** Changed DLL CRC invalidates cached executables; runner also rewrites cache metadata.  
   **RECOMMENDATION:** B must verify metadata schema before any replay adjustment. Restore saved executable bytes and isolated replay metadata after normal invalidation, before launching runner, using narrowly controlled cache preparation. Record any compiler-hash substitution explicitly; never present adjusted metadata as normal cache behavior. Restore saved cache state after trials without rolling back unrelated work.

5. **Reject silent recompilation.**  
   **RECOMMENDATION:** Check executable hash and build/launch evidence on every measured trial. If production runner cannot replay without recompiling or production-code bypass, stop that comparison. Focused harness may discriminate drain behavior, but cannot alone establish production-runner result.

**RECOMMENDATION:** New C++ should be test-only or existing compiler drain code, not new runtime support. Prefer TML helper for controlled output if feasible; a self-invoking C++ test helper is acceptable if B confirms it is cheapest reliable test fixture.

**RECOMMENDATION:** Keep every experiment within hour limit, using preliminary timing to cap repetitions. Build time is part of feasibility, not assumed free.

### Focused coverage and raw evidence

**RECOMMENDATION:** Focused harness should instantiate production `Process`, not duplicate pipe reader. This differs from production coordinator scheduling; state that limitation and require real-runner replay for integration evidence.

**RECOMMENDATION:** Cover these cases:

- Finite output exceeding measured pipe capacity on stdout, stderr and both together.
- Continuous noisy child alongside quiet short child, plus several concurrent noisy children.
- Exact trailing output followed immediately by normal or nonzero exit.
- Idle child, direct `wait(timeout)`, and partial capture followed by completion.
- Descendant retaining writer, both eventually closing and deliberately remaining open.

**RECOMMENDATION:** Use exact byte counts and hashes per stream, independently defined expected output, and expected exit status. Preserve stream order separately; do not assert total ordering across stdout and stderr.

**RECOMMENDATION:** Deliberately retained-handle fixture needs external test-harness cleanup and hard experiment stop. This safety mechanism must not become production coordinator timeout or watchdog change.

**RECOMMENDATION:** Record raw child/runner wall times, exit codes, timeout flags, stderr time-limit text, stream byte counts/hashes, runner CPU time, service gaps, per-process/per-stream bytes per pass, sleep counts, and result-handling pauses. Keep trace writing outside hot drain path. Distinguish raw `Process` evidence from runner’s lossy result classification.

### Provisional decision rules

- **RECOMMENDATION:** Require zero byte mismatches and zero incorrect exit-status or controlled-timeout outcomes.
- **RECOMMENDATION:** If budget permits, repeat unchanged interning replay for 30 trials per variant, matching recorded real-runner trial count in file 20, §6. Require zero reproduced backpressure time-limit endings in repaired arm and reproduction in unchanged baseline; otherwise result is inconclusive or repair fails.
- **RECOMMENDATION:** Test concurrency at configured default maximum, sourced from file 20, §2, rather than only serial launches.
- **RECOMMENDATION:** Reject sustained idle spinning. Proposed idle-CPU ceiling is one percentage point above unchanged baseline, measured over same idle fixture and duration.
- **RECOMMENDATION:** Prefer dedicated readers if fair polling still produces backpressure endings, starvation, or long service gaps correlated with result processing. Do not tune thresholds after seeing variant outcomes without recording revision.

**RECOMMENDATION:** Change position if baseline no longer reproduces, replay changes executable bytes, polling loses final output, idle CPU rises materially, or inherited-handle safety requires wider lifecycle changes. Successful reader harness alone would justify implementation investigation, not clear historical failures or prove production runner fixed.


---

# Attachment: llm-council/active_judge/outputs/046-cycle5-drain-proposals-D.md

**RECOMMENDATION —** Start with bounded, activity-aware fair polling in existing `Process` and coordinator paths, not dedicated readers. **HYPOTHESIS —** Prompt reading can remove reproduced backpressure endings, but polling cannot guarantee prompt service during synchronous result handling; dedicated readers become preferred if that gap remains consequential.

**RECOMMENDATION —** Interpret “preserving genuine timeout detection” as preserving existing child watchdog outcomes and explicit `Process::wait(timeout)` behavior, not adding coordinator deadline enforcement. Citation convention below uses attachment 20 sections where no finding ID exists.

### Evidence and scope

**FACT —** Real runner reproduced time-limit text in 20 of 30 unchanged interning-program trials; immediate dedicated readers produced no code-99 endings in 30 trials. Slow reading also changed msgpack’s observed ending from code 1 to watchdog termination. These establish reader-sensitive outcomes, not correctness of every watchdog decision. [Attachment 20, §6; G-206, G-208.]

**FACT —** Coordinator never enforces stored timeout; `wait(100 ms)` runs only after process completion. [Attachment 20, §5; G-200.] Historical watchdog behavior includes tests exceeding limits without termination. [Attachment 20, §6; G-208.]

**RECOMMENDATION —** Limit repair to output collection, activity reporting, fair scheduling and associated regression coverage. Leave enum, libraries, timeout values, watchdog, grouping and execution architecture unchanged. Preserve warnings. Do not commit or push. Improved draining does not resolve historical enum gate events.

### Preferred repair

**RECOMMENDATION —** Make each drain return bytes consumed and pipe state, with independent bounded service for stdout and stderr. Bound individual reads and total work per pipe visit. Continue reading while data exists within that budget; do not drain an endlessly replenished pipe until empty.

**RECOMMENDATION —** Across coordinator passes, visit every live process before returning to one already served. Rotate first process and first pipe where practical. Aggregate activity from every drain, including drains invoked indirectly by `is_done()`; activity must not disappear when capture buffers are handed to callers.

**RECOMMENDATION —** After a pass that consumed output, start another fair pass without unconditional sleep. After a fully idle pass, retain existing idle sleep initially. Check process completion during each pass regardless of output volume. Do not introduce new timeout decisions.

**HYPOTHESIS —** This removes dominant sleep-after-output penalty while keeping quiet runs inexpensive. It can still fail when producer output arrives immediately after an idle observation or when completed-result processing occupies coordinator.

**FACT —** Reading, parsing completed results and coverage-file work share one thread. No other process is read during that work. [Attachment 20, §3.]

**RECOMMENDATION —** Instrument that service gap before moving result processing. If it causes failures, prefer dedicated readers over expanding this task into coordinator scheduling redesign.

### Alternatives and tradeoffs

**RECOMMENDATION — Activity-aware polling.** Prefer initially because repair remains local and avoids new reader-thread ownership. Per-pipe budgets prevent stdout starvation of stderr; per-process budgets prevent noisy children starving peers. Continuous output legitimately keeps polling active; idle sleeping prevents continuous empty polling.

**HYPOTHESIS —** Concurrent noisy children may make fair polling effective because each pass finds work. Conversely, aggregate copying and parsing may consume enough CPU to perturb watched tests. Measure both, rather than treating elimination of sleep as automatically safe.

**RECOMMENDATION — Dedicated pipe readers.** Choose if polling leaves consequential read gaps during coordinator work or requires aggressive idle spinning. Give each pipe its own blocking reader, append under narrowly scoped synchronization, and let caller transfer captured bytes safely. Never hold buffer lock across blocking read or thread join.

**EXTERNAL (unverified) —** Blocking pipe readers can wait without continuous polling, but cancellation, handle closure and joining require explicit Windows lifecycle design. Voice B must check exact available APIs, handle ownership and error handling before choosing shutdown mechanism.

**RECOMMENDATION —** Reject unbounded drain-until-empty loops: continuously replenished output can monopolize coordinator. Reject fixed shorter sleeps as primary repair: they retain latency sensitivity. Reject larger pipe capacity as primary repair: buffering cannot establish prompt drainage for sustained output. Reject global timer-resolution changes for this local task.

### Completion, descendants and other callers

**FACT —** Current completion path records exit code, then performs blocking reads until every writer closes. Descendants belong to kill-on-close job. [Attachment 20, §§2, 4.] Other callers exist in pipeline, query and unified coordinator. [Attachment 20, §1.]

**RECOMMENDATION —** Preserve stdout and stderr separately, byte-for-byte and in per-stream order. Do not promise cross-stream ordering. Preserve exit code independently of pipe state. Drain final output before publishing capture as complete; record read errors rather than interpreting them as clean EOF.

**HYPOTHESIS —** Descendant retaining inherited writer can delay EOF after direct child exits. Polling repair must not newly claim that parent exit implies complete output.

**RECOMMENDATION —** Test finite inherited-writer lifetime and explicit shutdown. Keep existing process/job policy unchanged. An indefinitely retained writer cannot simultaneously provide guaranteed finite shutdown and unlimited complete capture without an additional lifecycle policy; flag that limitation rather than silently truncating output or adding timeout.

**RECOMMENDATION —** For dedicated readers, require reviewed handling of normal EOF, partial start failure, explicit timeout, termination and destruction before adoption. Join readers only after their reads can finish or be cancelled under established policy. Capture bytes already read before releasing buffers.

**RECOMMENDATION —** Preserve existing public reader/wait semantics for other `Process` callers. Inspect every listed caller and exercise unified mode. Coordinator-only activity scheduling leaves those callers unchanged; shared drain changes still require their smoke coverage. Do not alter non-Windows behavior without evidence and runnable validation.

### Cheapest runnable regression path

**FACT —** Existing process tests write at most one line and belong to broken large target. Small standalone GoogleTest targets linked with `tml_cli` already build through `scripts\build.bat --tests --target <name>`. [Attachment 20, §8; referenced file 06, G-100/G-101.]

**RECOMMENDATION —** Ask B to establish feasibility of focused target using existing small-target pattern and existing process tests, without repairing large target. Build only through `scripts\build.bat`, in existing build tree. Add test-only child modes to focused executable if practical; this needs no new production C++ runtime.

**RECOMMENDATION —** Cover:

- Deterministic output larger than pipe capacity on each stream, with exact byte comparison and distinct final markers.
- Sustained stdout alongside sparse stderr, then reversed roles.
- Several noisy processes alongside quiet short-lived process.
- Immediate exit after final burst, including nonzero exit.
- Explicit `wait(timeout)` termination with captured prefix preserved.
- Parent exit followed by descendant’s delayed final write and handle closure.
- Quiet child behavior and repeated start/capture/destruction.
- Existing genuine child-watchdog outcome, without changing watchdog or treating historical crypto timings as deterministic oracle.

**RECOMMENDATION —** Use deterministic fixtures for capture equality; use preserved intern and msgpack executables for reproduced failure behavior. Focused target exercises production `Process`, but not automatically production coordinator. Declare that limitation and require unchanged-executable trials through real runner as separate acceptance evidence.

### Same-machine baseline without rebuilding fixtures

**FACT —** Runner DLL changes invalidate cache through CRC and delete cached executables. Cached failed result can trigger rerun without compilation, and cache metadata changes each trial. [Attachment 20, §7.]

**RECOMMENDATION —** Use this sequence only after B confirms cache schema and restoration feasibility:

1. Preserve selected executable files, cache metadata and baseline DLL as individual files in existing `.sandbox/`. Record hashes and fixture provenance. Do not copy repository or create directories.
2. Run baseline real-runner trials before rebuilding. Restore required cache state before each trial and verify that selected executable hash remains unchanged.
3. Build repair through `scripts\build.bat`. Save repaired DLL as another individual scratch file if needed.
4. For repaired real-runner trials, prepare narrowly scoped scratch cache metadata containing current compiler hash but original selected fixture records. Restore unchanged selected executables into expected locations. This deliberately bypasses cache invalidation for the experiment, not in production code.
5. Verify no compile occurred and hashes remained unchanged. Stop on unexpected deletion, rebuild or unrelated cache reuse. Keep unmatched cached entries out of experimental metadata.
6. If baseline confirmation is needed afterward, restore baseline DLL at original location while compiler is stopped, with matching metadata. Never run two compiler instances.

**RECOMMENDATION —** If controlled metadata substitution cannot be made safe, use focused production-`Process` harness for paired unchanged-binary measurements and explicitly withhold real-coordinator acceptance. Existing external scratch tools cannot be assumed available under current folder rule.

### Raw evidence and provisional decisions

**RECOMMENDATION —** Record executable/DLL hashes, command, concurrency, child exit code, watchdog text, raw stdout/stderr files, byte counts and capture hashes. Record wall time, runner CPU time, pass count, idle sleeps, per-stream bytes, longest inter-read gap and time spent processing completed results. Keep detailed tracing buffered to avoid creating another I/O bottleneck.

**RECOMMENDATION —** After B confirms feasibility, proposed acceptance threshold is zero capture mismatches, wrong exit codes or lost expected timeout outcomes. Proposed initial reproduction batch is 30 intern runs per implementation, both alone and at concurrency 8; these are proposed sample sizes, not measured repair results. Require zero backpressure endings in repaired batch, with baseline reproducing failure before claiming discrimination.

**RECOMMENDATION —** For quiet workloads, proposed investigation threshold is runner CPU-time increase exceeding one percentage point of one CPU over matched wall duration. Measure rather than infer idle cost from elapsed time. Final budgets, protocol and prediction should follow B’s feasibility report.

**RECOMMENDATION —** Keep feasibility/build, focused regressions and paired runner trials separately bounded to one hour each. Stop rather than expand into cache reconstruction, large-target repair or execution-engine work.

**RECOMMENDATION —** Switch preference to dedicated readers if fair polling retains backpressure endings, loses fairness under concurrency, or requires unacceptable idle CPU. Reject either repair if capture, exit status or genuine timeout coverage regresses. If neither reproduces baseline failure on unchanged binaries, report inconclusive evidence—not successful repair.


---

# Attachment: llm-council/active_judge/outputs/046-cycle5-drain-proposals-E.md

**Position.** Yes — local drain repair removes the reproduced time-limit endings. Already measured: one blocking thread per pipe gave 0 of 30 code-99 endings on the interning program versus 20 of 30 under the real runner (file 20, §6). Preferred scope: blocking reader thread per pipe inside `Process` (`testing_process.cpp` only), coordinator untouched, `opts.timeout` left unenforced — G-200's missing deadline is a separate defect and stays out of scope here (file 20, §5).

**Cause, restated as evidence.** FACT: pipe holds 4,096 bytes; a write that does not fit waits for a reader (file 20, §2). FACT: one pass takes at most one `ReadFile` per `drain_pipes()` call, three calls per program per pass, then `sleep_for(5 ms)` which lasts median 15.6 ms here (§3). FACT: complete intern run writes 59,820 stderr bytes in a few ms; measured throughput of the runner's way was about 3.7 KB per pass, one pipe-fill, 15 to 17 passes (§6). FACT: slowing the reader causes code 99 (16 ms wait: 11 of 20; 250 ms blind: 20 of 20 on msgpack, crashed file left with no outcome); speeding it up removes code 99 entirely (thread-per-pipe: 0 of 30, 18–25 ms; 1 ms wait: 0 of 20) (§6). HYPOTHESIS: mechanism is writer stalls against full pipe push a watched test past its 100 ms in-EXE limit; drain rate alone decides. Fits every row of the §6 table.

**Approaches compared.**

1. RECOMMENDED — dedicated blocking reader threads. One thread per pipe per process, `ReadFile` loop until broken pipe, append to mutex-guarded buffer. `read_stdout()`/`read_stderr()` keep today's contract: hand over buffer, empty it. On exit detection, join threads, then hand over remainder.
2. Activity-aware fair polling. Keep one loop; drain each pipe until `PeekNamedPipe` reports zero; sleep only when a whole pass read nothing and no program ended. FACT: exact 1 ms and 5 ms waits gave 0 of 20 (§6), so this plausibly works. HYPOTHESIS: fails under load — FACT: the same thread parses results and reads coverage files, and while that happens no program is read (§3). Eight noisy programs plus one finishing program's parse stall recreates backpressure. Threads are immune to loop stalls.
3. Overlapped I/O / IOCP. EXTERNAL (unverified): works, more code, no gain at 16 pipes. Rejected.

RECOMMENDATION: approach 1 on Windows path; leave POSIX `poll` drain as is — FACT: it already reads all that is there (§3). Windows-only `#ifdef` keeps diff small.

**Starvation.** Today: one noisy program plus one parsing stall starves all others; single thread, no fairness (file 20, §3). Threads: each pipe drained at kernel speed, no cross-program coupling. FACT: NOT MEASURED with several noisy programs at once (§10) — cover in validation.

**Idle CPU.** EXTERNAL (unverified): blocked `ReadFile` on anonymous pipe waits in kernel, zero CPU; 16 threads at default `max_concurrent` 8 (file 20, §2) cost nothing measurable. B checks: runner process CPU time during a 60 s idle-child trial, before and after. Current loop burns a wakeup every 15.6 ms doing three syscalls per program (§3).

**Final output and exit status.** Threads must be joined before buffers are consumed after `WaitForSingleObject` signals, else tail bytes lost. Equivalent to today's post-exit blocking read (§4). Exit code path (`GetExitCodeProcess`) untouched. `timed_out` stays false on this path — FACT: it cannot be true today (§5); not repaired here.

**Inherited handles.** HYPOTHESIS: parent already closes its copies of child write ends, else today's post-exit blocking read-to-EOF would hang; it does not (§4). B confirms in `testing_process.cpp:245-353`. New code adds no inheritance; read ends closed after join.

**Shutdown.** FACT: job object kills program and descendants when handle closes (§2). Runner killed: threads die with it. Child hangs forever: reader threads block forever, runner waits forever — same as today; that is G-200's missing deadline, explicitly not repaired here.

**Other `Process` callers.** FACT: `tml_stage.cpp` two sites, `query_core.cpp` one, unified loop `testing_coordinator.cpp:886-916` (§1). API unchanged, so callers untouched. HYPOTHESIS: unified loop gains same fix for free since repair sits in `Process`. B greps callers for any reliance on `drain_pipes()` side timing; none expected — contract is buffer handover only.

**Regression coverage despite broken `tml_tests`.** FACT: big C++ test program unbuilt since March 2026; three small single-file gtest targets linked with `tml_cli` do build via `scripts\build.bat --tests --target <name>` (§8). RECOMMENDATION: (a) add cases to `testing_process_test.cpp` for future — child writing >4,096 bytes both pipes interleaved then exit 0, assert full byte counts and exit code; child sleeping past `wait(2 s)` (pattern exists, §8); (b) runnable now: one new small target `testing_process_drain_test` same pattern, plus real-runner trials on kept `std_intern.exe` / `std_msgpack.exe` as behavioral regression. Imitation harness is a different code path from the one building user programs; justified only as baseline ruler — decision counts come from the real runner, which is the user path.

**Baseline despite DLL CRC invalidation.** FACT: compiler hash = version text + CRC-32C of `tml_compiler.dll`; mismatch deletes all 200 cached programs and saved results (§7). FACT: any runner change changes that DLL (§1, §7). Protocol: Phase 0, pre-rebuild, current DLL: rerun 30 real-runner trials on intern folder with kept exes (reproduces the 20-of-30 baseline, 88 s per 30 trials, §6) and copy exes plus `tests.json` into `.sandbox`. Phase 1, post-rebuild: cache wipes. HYPOTHESIS: cache validates by file presence and `tests.json` entries, not per-exe content hash — B verifies in `testing_test_cache.cpp:560-585, 643-705`. If true: let one compile of the intern folder happen (folder small; 12–22 min DOC figure is per gate part, not per folder — B measures), then overwrite cache exes with kept pre-rebuild exes, run 30 trials; per-trial pattern reruns cached program without compiling (FACT, §6). If per-exe hashing blocks restore: fallback — use post-rebuild exes for both arms is impossible, so instead compare exe bytes across rebuild. HYPOTHESIS: test executables do not link runner code, so recompiled intern exes are byte-identical or near; B compares CRC. Identical bytes satisfy unchanged-executable directly.

**Raw metrics per trial.** Wall duration; exit code; presence of program's own limit line; captured stderr byte count versus 59,820 (§6); trial count ending code 99. Runner logs none of this today (FACT, §6) — harness records externally, same series-tool pattern as request 044.

**Thresholds (recommendations, not measured).** Success: 0 of 30 code-99 on intern under new runner; stderr capture 59,820 bytes in 30 of 30; msgpack keeps exit code 1 in 30 of 30 with stderr fully captured; median intern duration under 50 ms (threads measured 18–25 ms standalone, margin for runner overhead). Genuine-timeout positive control: one trial with a test spinning past its 100 ms in-EXE limit must still end code 99 with the FATAL line — repair touches no limit code (FACT: limit thread lives in `essential.c:1259-1316`, §4), so control must pass; if it does not, capture logic ate the ending and the design is wrong.

**Falsifiers.** Any code-99 on intern in 30 thread-reader trials: backpressure theory incomplete, look at G-208 watchdog signal order instead (FACT: 28 slow-reader runs took two to three times the limit with no limit line, §6). B finds parent holds write-end copies: threads hang at join, switch to approach 2. Eight-concurrent noisy trial shows capture loss under threads: reconsider. Per-exe cache hashing plus non-identical rebuilt exes: unchanged-executable arm collapses, renegotiate protocol before any decision.

**Budget.** DOC: 130-file build 60 s (§9-adjacent, §10); runner-only change compiles fewer files, HYPOTHESIS under 5 min. 60 baseline trials plus 60 treatment trials at 88 s per 30, one folder compile, one small-target build: inside one hour. One build tree, `scripts\build.bat` only, scratch single files in `.sandbox`, no commit, no enum/library/timeout/watchdog/grouping change. Improved runner does not clear the enum gate; historical gate events stay unresolved.


---

# Attachment: llm-council/active_judge/outputs/046-cycle5-drain-proposals-F.md

**RECOMMENDATION:** Repair Windows `Process` drain locally. Use bounded, fair read rounds inside `drain_pipes()`, then make coordinator poll again without sleeping only after recent drain activity. This can remove reproduced pipe-backpressure code-99 endings while keeping capture and exit handling, but cannot fix genuine hangs because stored coordinator timeout is never enforced.

**FACT** (`20-how-the-runner-reads-a-test-program-2026-12-06.md`, §3, §5): Current Windows drain does one `PeekNamedPipe` plus one `ReadFile` per pipe. Coordinator calls three drains per process, then sleeps `5 ms`; measured sleeps commonly last `15.6 ms`. Stored process timeout never runs during active coordinator polling.

**FACT** (`file 20`, §6): Same noisy executable had no code-99 endings with dedicated reader threads, no-wait. Real runner showed time-limit text in `20/30` trials. This is direct evidence that prompt pipe service can remove reproduced false time-limit endings.

**HYPOTHESIS:** Full available-data draining per pipe, bounded per visit, will match no-wait reader outcome for `std_intern.exe`. It should prevent writer blockage long enough for in-EXE watchdog to misfire.

## Preferred repair: bounded fair local drain plus activity-aware polling

**RECOMMENDATION:** Change Windows `Process::drain_pipes()` semantics from “one read per pipe” to:

1. Poll stdout and stderr.
2. Read at most one fixed quantum from each ready pipe, alternating first pipe between visits or rounds.
3. Repeat round while both:
   - prior round made progress;
   - per-call byte/read budget remains.
4. Return bytes drained, or boolean activity, to caller.
5. Preserve existing buffers. Do not parse JSON during drain.
6. On no activity across whole coordinator pass, retain existing sleep.
7. On activity, immediately begin next fair coordinator pass, but enforce a bounded count of immediate passes before one sleep/yield.

**RECOMMENDATION:** Initial constants for feasibility only:
- Per-pipe read quantum: `4096` bytes.
- Per-`drain_pipes()` budget: `16384` bytes total.
- Immediate active coordinator passes: `4`, then existing sleep/yield if processes remain active.

These are proposed thresholds, not measured facts. They need tuning only if baseline experiment shows failure or CPU starvation.

**Why bounded.** **FACT** (`file 20`, §6): Pipe capacity is `4096` bytes on machine. One full-pipe read lets blocked writer resume. Repeated bounded rounds drain bursts promptly without allowing one forever-noisy pipe to own coordinator thread.

**Why fair.** **HYPOTHESIS:** Draining stdout to empty before stderr can starve stderr when stdout remains continuously writable. Per-pipe quantum and rotating order prevent one stream from monopolizing a process visit. Per-process coordinator rotation prevents one noisy process from monopolizing all programs.

**Why activity-aware.** **FACT** (`file 20`, §3): Current loop sleeps only when no process ended, even if it drained output. **HYPOTHESIS:** Skipping sleep after meaningful drain removes measured multi-millisecond service gaps that let `std_intern.exe` block repeatedly. Bounded immediate passes prevent continuous-output CPU spin.

**Idle CPU.** **RECOMMENDATION:** Keep existing sleep when no bytes drained and no process ended. Add bounded active-pass limit, then call existing sleep or `std::this_thread::yield()` followed by sleep policy. Do not busy-spin on `PeekNamedPipe`.

**Concurrent noisy processes.** **RECOMMENDATION:** Coordinator must retain round-robin process order. Each process gets bounded service before next process. Do not add an inner “drain this process until empty” loop without byte/time budget. Test with four concurrent saved noisy executables if existing scratch mechanism supports it; dossier says concurrent noisy runner behavior remains unmeasured.

## Why not dedicated pipe-reader threads now

**RECOMMENDATION:** Do not choose dedicated reader threads for first repair.

**FACT** (`file 20`, §6): Dedicated reader threads gave `0/30` code-99 endings for intern executable. They are strongest candidate for prompt capture.

**HYPOTHESIS:** They add more shutdown and lifetime risk than bounded polling:
- Two readers per `Process` need thread creation, synchronization, buffer locking, error propagation, and joins.
- `Process` has non-test callers in pipeline and query code. Thread lifecycle changes affect them too.
- Child or descendant processes can inherit write handles. A reader blocked awaiting EOF may not finish after direct child exits.
- Existing final blocking drain already waits for every write-handle holder to close. Thread joins can reproduce same wait in harder-to-debug form.

**FACT** (`file 20`, §1, §3): `Process` has pipeline, query, unified-mode, and normal coordinator callers. After process exit, current code drains each pipe to EOF with blocking reads; EOF requires every write-end holder to close.

**RECOMMENDATION:** Keep existing post-exit final drain behavior in first patch. It preserves current complete-capture semantics. Do not claim “complete capture” means prompt completion when inherited writers remain alive; current semantics can block in that case too.

**Evidence changing position:** Choose dedicated readers only if bounded fair polling still reproduces code-99 endings under unchanged executable trials, while reader-thread prototype removes them without regressions in exit status, complete output, and inherited-handle shutdown tests.

## Other local approaches

**RECOMMENDATION:** Reject one unbounded `while (PeekNamedPipe(...)) ReadFile(...)` loop. It likely fixes pipe filling but can never return under continuous writer output, starving stderr, other processes, completion processing, coverage handling, and new launches.

**RECOMMENDATION:** Reject reducing sleep alone. **FACT** (`file 20`, §6): Exact `1 ms` imitation had no code-99 endings, but Windows `Sleep(5)` measured much longer than request. Sleep-only remains scheduler-dependent and still drains only limited data per pass.

**RECOMMENDATION:** Reject changing pipe size as primary repair. **EXTERNAL (unverified):** `CreatePipe` requested size can be advisory and system-dependent on Windows. Voice B must check actual Windows behavior and whether larger buffers alter reproducibility. Bigger pipe delays blockage; it does not provide fairness or prompt draining.

**RECOMMENDATION:** Do not add coordinator timeout, watchdog, groups, enum changes, or execution engine work. **FACT** (`file 20`, §5): Coordinator deadline defect is separate; this repair cannot detect or terminate genuine hangs.

## Shutdown, final output, exit status

**RECOMMENDATION:** Preserve order:
1. During running state: bounded nonblocking drain only.
2. Detect process signaled.
3. Record exit code.
4. Final drain to EOF using existing semantics.
5. Return accumulated stdout/stderr unchanged.

**FACT** (`file 20`, §3): Existing code already records exit code, then final-drains to EOF. Coordinator parses stdout only after program exit.

**HYPOTHESIS:** This scope preserves JSON capture and exit status because it changes only cadence and read chunking, not buffers, parsing, process creation, job ownership, or result classification.

**RECOMMENDATION:** Add explicit instrumentation only in temporary local feasibility patch or existing debug logging path if one exists; do not leave warning suppression or noisy permanent logs. Needed raw metrics: process ID or test executable, bytes read per stdout/stderr visit, active-pass count, sleep count/duration, exit code, elapsed wall time, and final captured byte counts.

## Cheapest discriminating validation

**RECOMMENDATION:** First establish unchanged-executable baseline before build. Use saved `std_intern.exe`, saved `std_msgpack.exe`, and saved cache/result files already permitted in `.sandbox/`; restore same files before each trial. Run real runner against cached failure path, without compilation.

**FACT** (`file 20`, §7): DLL CRC cache invalidation deletes cached test programs after runner rebuild. Saved single-file copies and `tests.json` exist in scratch; restoring saved files permits unchanged-executable trials. Real cached intern trials ran about three seconds each.

**RECOMMENDATION:** Baseline protocol, then patched protocol:
1. Run `std_intern.exe` through real runner for `30` trials, unchanged executable each time.
2. Record code-99/time-limit-text count, pass/fail result, wall time, final stderr bytes if observable.
3. Run `std_msgpack.exe` for `20` trials. Record exit code/result and whether crash stderr remains captured.
4. Run four concurrent intern instances for `20` trials, if existing runner invocation and scratch files permit without copying repository files.
5. Build once with `scripts\build.bat`; no alternate tree, no copied repository, no compiler-tml changes.
6. Repeat same restored-executable trials after rebuild.
7. Run one existing small buildable C++ target, if it can exercise `Process`; do not depend on broken `tml_tests`.

**FACT** (`file 20`, §8): Existing Process unit tests are in broken large `tml_tests`; none cover large output. Three small C++ targets build through `scripts\build.bat --tests --target <name>`.

**RECOMMENDATION:** Add focused regression coverage in one small buildable C++ target, not `tml_tests`. Test program should emit more than measured pipe capacity to both stdout and stderr, exit with nonzero chosen code, and verify:
- complete byte counts or exact sentinel first/last lines;
- exit code unchanged;
- `is_done()` plus final drain returns both streams;
- no deadlock under concurrent processes.

Use existing test target/file structure only; no new directories. This tests `Process` directly, same path used by coordinator. It does not prove coordinator scheduling; retained-executable real-runner trial does that.

## Decision thresholds and prediction

**RECOMMENDATION:** Prediction after bounded fair drain plus active polling: `0/30` intern trials show code-99/time-limit text, with complete final stderr matching unchanged executable reference capture; `0/20` msgpack trials lose crash stderr or change exit outcome; `0/20` four-way trials show code-99. These are decision thresholds, not facts.

**RECOMMENDATION:** Treat any code-99 intern result as failure of chosen constants or design. Treat any missing sentinel/output-byte mismatch, changed exit status, blocked shutdown, or sustained idle busy-loop as correctness failure.

**RECOMMENDATION:** If only concurrent trials fail, increase fairness across processes before increasing drain budget. If single-process trials fail despite activity polling, prototype dedicated readers as bounded comparison. If final drain blocks because inherited write handles remain open, classify separately from backpressure; do not weaken complete-capture behavior without owner decision.

**Evidence changing position:** Measured patched real-runner results showing zero false code-99 endings, preserved msgpack crash capture, and fair four-way behavior support bounded polling. Any reproducible failure against unchanged executables moves choice toward dedicated readers or exposes a cause outside drain cadence.
