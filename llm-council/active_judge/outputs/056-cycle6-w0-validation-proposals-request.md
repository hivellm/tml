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

Independent proposal, at most 10000 characters. Question: can retained W0 become isolated production patch with sound warning-free regression, exact output capture and correct outcomes under concurrent coordinator execution? Use attached factual dossier, not assumptions about external tooling. Known choices: validate pacing-only W0 then clean experimental machinery if gates pass; revise bounded scope if evidence requires it; retain candidate without production acceptance if adjacent defects block contract. Recommend smallest separating experiment and code scope. Specify same-machine old-rule baseline, identical fixture binaries/inputs, independent byte and outcome oracle, proof of overlapping child lifetimes, noisy/quiet mix, trailing bytes, nonzero exit both before and after complete result events, and genuine limit detection. Address G-217 explicitly: unchanged baseline defect must not silently count as correct outcome or justify unrelated repair. Propose warning-free fixture without disabling tracker or suppressing warnings; distinguish permanent regression from synthetic coordinator fixture. Specify metrics, proposed repetitions and thresholds as recommendations, not measured facts; preserve existing locked gates. Explain cleanup verification without leaving production arm switch or trace. Give strongest risk, facts with sources, evidence changing your position, and testable hypotheses for later forecast lock. No execution yet. Constraints: each experiment within one hour; no enum or library repairs, warning suppression, limit changes, watchdog redesign, handle repair, commits or pushes. Scratch only .sandbox/; build only scripts\build.bat; compiler-tml/ frozen. Historical gate events and enum acceptance remain open. Current cycle follows plan 12: proposal, sole cross-critique, B feasibility, locked predictions, bounded execution, Jev and synthesis.

---

# Attachment: docs/analysis/general-review-2026-12/23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md

# 23 — What a test can write, and how the runner runs several programs at once

**Question this file answers:** the council's next cycle checks the retained
way of reading a test program's output (rule W0: no pause after a pass that
read something) with a clean test and with several programs alive at once
(decision 11 and plan 12 of the judge). What is known, from the code and from
the runs already kept, about the warnings of the burst test, about what a test
program can write with content known in advance, about how the runner runs
several programs at once, about what it does with an exit status and with a
program's last bytes, and about what in the work tree is experimental?

**Short answer.** The warnings come from the memory tracker that `tml test`
builds into every test program by default; the burst test triggers one per
line by building a text for each line. No program run through the runner so
far has a standard error whose content is known in advance: every log line
starts with the time of day and every warning carries an address, so only the
length repeats. The runner starts up to 8 programs at once and nothing on the
command line changes that number; in the comparison of request 054 one
program was alive at a time, in all 270 runs. The trace of the experimental
build records how long each program lived, not when it started or ended. The
exit status of a program is looked at only when one of its tests has no
result. The reads the runner makes after a program ended returned nothing in
any of the 242 traced runs.

**How this was done.** Read on 2026-12-06 between 04:50 and 05:02 by voice B
in the work tree: v0.3.96 with the enum repair and the experimental runner
change, both uncommitted. Two read-only helpers located code. Nothing was
built or run for this file; the counts come from the traces and logs kept
from request 054 (04:16 to 04:29), counted again at 05:00. Facts only: no
proposal, and no reading of how the next change should be made. Labels:
**CODE** (read in source by the author of this file), **HELPER** (reported by
a read-only helper with file and line, not read again by the author),
**MEASURED** (counted, with its date), **INFERRED**, **NOT MEASURED**.

---

## 1. Where the "INVALID FREE" lines come from

- CODE (`compiler/runtime/memory/mem_track.c:207-241`). `tml_mem_track_free`
  looks the freed pointer up in the tracker's table. When it is not there it
  counts an invalid free and writes one warning through the runtime's log:
  `INVALID FREE: <address> (not tracked — double free or foreign alloc)
  test=<name>`.
- CODE (search over the C and C++ files under `compiler/`). The name after
  `test=` is set only by `tml_mem_track_set_test_context`
  (`mem_track.c:509`). Nothing calls it, so the text is always
  `test=unknown`.
- CODE (`compiler/runtime/memory/mem.c:66, 174, 192, 211, 436`;
  `compiler/src/cli/builder/builder_helpers_runtime.cpp:94`;
  `compiler/src/cli/commands/cmd_test_args.cpp:152-157`). The tracker is in a
  program only when the runtime is compiled with `TML_DEBUG_MEMORY`. The
  builder passes that flag when the leak check is on (HELPER:
  `builder_helpers_runtime.cpp:92-95`), and `tml test` has the leak check on
  by default (HELPER: `cmd_test.hpp:175`). `--no-check-leaks` turns it off.
  INFERRED: a program built without the tracker prints none of these lines
  and frees the same pointers.
- CODE (`compiler/tests/runner_output_burst/output_burst.test.tml:51-57`).
  The burst test builds each line as
  `"burst line " + number.to_string() + tail` and passes it to `log::warn`,
  500 times.
- HELPER (`compiler/src/codegen/llvm/expr/binary_ops.cpp:777-798`,
  `compiler/src/codegen/llvm/core/runtime.cpp:566-617`,
  `compiler/runtime/memory/str_free.c:135-179`). `+` on two texts becomes a
  call that appends in place, reallocates or allocates. The right operand is
  freed at once; the temporaries of a statement are freed at its end.
- NOT MEASURED. Which of those frees meets a pointer the tracker does not
  hold. The interning program (G-206) and this test (G-212) show the same
  count: 500 warnings for 500 built texts.

## 2. What a test program can write, and what of it is known in advance

- CODE (`compiler/runtime/core/essential.c:359-381`). `print` and `println`
  write with `printf` to standard output; nothing is flushed there. They
  write nothing while the flag `tml_suppress_output` is set.
- CODE (`essential.c:110-126`; `compiler/src/cli/builder/object_compiler.cpp:905`;
  search over `compiler/`). The flag is set only through
  `tml_set_output_suppressed`. A test program exports that function; no C or
  C++ source of the compiler or of the runtime calls it. INFERRED: in a test
  program started by the runner the flag stays 0, and a test's `println`
  goes into the same pipe as the result events.
- CODE (`compiler/src/testing/testing_coordinator.cpp:550-562, 703-715`).
  The runner splits the standard output it captured into lines and skips
  every line that does not parse as an event.
- CODE (`essential.c:391-409`; search over `lib/` and `compiler/`). The
  runtime has `eprint` and `eprintln`: `fprintf` to standard error, never
  suppressed. No TML library file and no compiler source names them: TML code
  has no declared way to call them today.
- CODE (`compiler/runtime/diagnostics/log.c:151-221, 224-262`). `log::warn`
  ends in `fprintf(stderr, "%s %s [%s] %s", time, level, module, message)`
  and a second `fprintf` for the line end. Every line starts with the time of
  day.
- MEASURED (traces of request 054, counted again 2026-12-06 05:00). What the
  runner captured differs from run to run even where its length does not:
  - interning program, rule W0, 60 runs: standard error always 59,820 bytes,
    60 different content hashes; standard output 345 or 347 bytes, 20
    different hashes;
  - burst test, rule W0, 10 runs: standard error always 119,000 bytes, 10
    hashes; standard output 390 or 392 bytes, 7 hashes;
  - the silent control (a test that never ends and is ended by its limit), 31
    runs over the three rules: standard output always 264 bytes with one
    single hash; standard error always 73 bytes, a different hash in every
    run.
- INFERRED. What varies is the time of day in each log line, the address in
  each warning and the duration in each result event. The only content that
  repeated is the standard output of a program that wrote no result event.
- NOT MEASURED, and not settled by reading: whether `println` of a literal
  text allocates or frees anything; how the C library buffers standard output
  into a pipe. HELPER: the result events themselves are written with `printf`
  by the generated dispatcher (`compiler/src/testing/testing_dispatcher_gen.cpp`).

## 3. How the runner runs several programs at once

- CODE (`testing_coordinator.cpp:341-461`). One loop in one thread. Each pass
  first starts programs, one after another, while fewer than the maximum are
  running and work is waiting; then it visits each running program once (read
  standard output, read standard error, check for the end); then it applies
  the pacing rule.
- CODE (`testing_coordinator.cpp:146-151`, `cmd_test.cpp:187-190`,
  `cmd_test_args.cpp:102-104`). The maximum is the smaller of 8 and the
  number of logical processors (32 on this machine, so 8), or 2 with
  `--coverage`. No option changes it: `--test-threads=N` sets the number of
  compile workers only (finding G-216 below).
- CODE (`compiler/include/testing/testing_coordinator.hpp:60`,
  `testing_coordinator.cpp:200-214`, `cmd_test.cpp:186`,
  `cmd_test_args.cpp:82-93`). By default there is one program per suite,
  with up to 25 test files in a suite, started with `--run-all`. `--no-suite`
  gives one program per test file. `--filter` and `--suite` can be given
  several times, so one command can select several programs.
- CODE (`testing_coordinator.cpp:625-675`). When a program ends abnormally
  with tests it never reached, each of those tests is queued again as a
  program of its own (`--test-index=N`): more starts during the run.
- MEASURED (request 054). In each of the 270 counted runs one program was
  alive in the runner. The pass that started it was the longest pass in every
  arm: median 9.2 to 9.5 ms, at most 22.6 ms. During a start the loop reads
  nothing.
- NOT MEASURED. A pass that starts several programs; how long a program
  already started stays unread while others are started; any run of the real
  runner with two or more programs alive.
- CODE (`compiler/tests/testing/testing_process_drain_test.cpp`,
  uncommitted). The C++ fixtures (target `tml_process_tests`, 21 tests) do
  run eight children at once, with content known in advance, through the
  helper `Process` and the shared pacing piece. They do not go through the
  runner's loop.

## 4. What the trace of the experimental build records

- CODE (`testing_coordinator.cpp:825-866, 894-904`). One line per ended
  program: rule, suite, test index, exit code, timeout flag, bytes and
  FNV-1a hash of the captured standard output and standard error, the class
  the runner gave, the tests passed, failed, crashed and timed out in that
  program, the tests queued again, the passes, the longest gap between two
  visits, the largest single read, the bytes of the reads made after the
  end, and the time from start to end. One summary line per call: passes,
  sleeps, yields, loop time, processor time and cycles of the loop thread.
- CODE (same lines). It records no instant of start and no instant of end on
  a shared clock. Whether two programs were alive at the same time cannot be
  read from it directly; the order of the starts and each program's time
  from start to end only bound it.
- The trace exists only in the experimental build.

## 5. Exit status and last bytes

- CODE (`testing_coordinator.cpp:631-682`). With `--run-all` the exit status
  is looked at only when at least one test of the program has no result
  event. Then a test that started and has no result becomes a time-limit
  ending (status 99, or the timeout flag of `wait`) or a crash (any other
  non-zero status). When every test has a result event the status changes
  nothing (finding G-217 below).
- CODE (`testing_coordinator.cpp:758-785`). With one test per program the
  same holds: the status counts only when no event came.
- CODE (`testing_coordinator.cpp:497-513`). When the loop sees that a program
  ended it reads each pipe once more and calls `wait`. What `wait` returns
  for standard error is appended to what was captured; what it returns for
  standard output is not.
- MEASURED (the kept traces: 241 ended programs of request 054 and one of
  request 053, counted 05:00). Those
  reads after the end returned 0 bytes in every run, on both pipes, and
  `wait` returned no standard output in any. INFERRED: everything had been
  taken before the end was seen (the check for the end drains both pipes
  itself, file 20). Bytes that arrive through the reads after the end have
  not been observed.

## 6. What in the work tree is experimental

- CODE (`compiler/include/testing/testing_poll_pacer.hpp`, 145 lines, new).
  The pacing piece holds the old rule, the progress-aware rule with a quiet
  window (0 is W0; 2,000 microseconds is W2), the choice of the rule from
  `TML_EXPERIMENT_POLL_ARM`, and three counters the trace prints.
- CODE (`testing_coordinator.cpp:232-240, 250, 256-339, 473-481, 493-495,
  519-537, 825-866, 879-884, 894-904`). The trace, switched on by
  `TML_EXPERIMENT_POLL_TRACE`, and the `<windows.h>` include it needs.
- CODE. Part of the same change and read by the retained rule itself:
  `Process::pending_output_bytes()` and the `progressed` flag of the loop.
- With no variable set the experimental build runs the old rule. A build
  whose default is W0 does not exist, and neither does one without the
  switch and the trace.
- The binaries in place are those of record (v0.3.96 without the runner
  change). The experimental build is kept as two library files.

## 7. Starting a program that is already on disk

- MEASURED (request 054). With no result file (`tests.json`) in place the
  runner starts a program it finds on disk under the suite's name without
  building it. Every counted run of 054 was made so, and the program file was
  checked unchanged after each run.
- CODE (file 20, section 6). A result file whose compiler mark differs from
  the library in place makes the runner delete every program the file lists.
  The file is therefore set aside for such runs and put back after.

---

## G-216 — The number of test programs alive at once cannot be set, and a comment says it can

**Evidence.**

- CODE. `testing_coordinator.cpp:146-151` takes the maximum from
  `exec_concurrent` and, when that is 0, uses the smaller of 8 and the number
  of logical processors. Its comment reads "Users can override with
  --test-threads=N".
- CODE. `cmd_test.cpp:187` gives `--test-threads` to the compile workers;
  `cmd_test.cpp:190` sets `exec_concurrent` to 2 with `--coverage` and to 0
  otherwise. The help text of `--test-threads` says "Parallel compile
  workers".

**What it means.** A run with exactly one, two or four programs alive cannot
be asked for. The number follows from how many programs the selection gives,
up to 8. The comment misleads a reader of the loop.

**Not measured.** Nothing was run for this finding.

## G-217 — A test program's exit status is ignored once every test has reported

**Evidence.**

- CODE. `testing_coordinator.cpp:631-682`: the branch that turns an abnormal
  end into a time-limit ending or a crash is taken only when the number of
  tests with a result is smaller than the number of tests. The only other
  branch handles a program that wrote no event at all.
- CODE. `testing_coordinator.cpp:758-785`: with one test per program, the
  exit status is read only inside `if (!got_event)`.

**What it means.** INFERRED: a program that reports every test as passed and
then ends with a non-zero status, for example by failing while it shuts down,
is counted as passed. Its status reaches no report.

**Not measured.** Not reproduced: no kept run has a non-zero status together
with every test reported as passed (the MessagePack program ends with status
1 and reports one failed test, so its status adds nothing). Whether any
existing test program ends so.
