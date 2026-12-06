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

Propose bounded runner stdout/stderr drain repair and cheapest discriminating validation. Answer independently, within 10000 characters. Use attached factual dossier only for repository claims; label facts with source, hypotheses, recommendations. Question: can local prompt reading remove reproduced backpressure time-limit endings while preserving complete capture, exit status and genuine timeout detection? Compare plausible local approaches, including activity-aware fair polling and dedicated pipe readers; alternatives welcome. Choose preferred scope, explain starvation, idle CPU, concurrent noisy processes, final output, inherited handles, shutdown and other Process callers. Do not assume coordinator deadlines exist: dossier says stored timeout is never enforced. Do not repair that separate defect or watchdog here. Propose focused runnable regression coverage despite broken large C++ target, same-machine unchanged-executable baseline strategy despite DLL CRC cache invalidation, raw metrics, proposed decision thresholds and evidence that changes your choice. Proposed numerical thresholds are recommendations, not measured facts; final protocol and predictions come after B feasibility. Each experiment must fit one hour. No enum/library/timeout/watchdog/grouping changes, warning suppression, commit or push. Build only scripts\build.bat, one build tree, no repository copies or new temporary directories; scratch only existing .sandbox/. Frozen compiler-tml/ untouched. Historical gate events remain unresolved; improved runner cannot by itself clear enum gate. Owner directs filed repair tasks first; no new execution engine. B implementation interpretation withheld until critique.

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
