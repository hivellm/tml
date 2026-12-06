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

Record independent predictions before execution. Reply <=10000 characters. Proposal and sole cross-critique already complete; do not reopen them. Attached B feasibility and protocol supply sources. Focus B1 and B2 only; C/D not authorized. Recommend blocker-first preparation separately from execution to keep each request within one hour. B1 baseline: original O three runs; matched x1 old/W0 three each, same machine, six identical child binaries and inputs, order and identities per protocol. Metrics: per-role reported outcome, event duration, retry count, raw status where traced, byte counts/FNV as diagnostics only. Locked reading: any false pass or missing outcome blocks production acceptance; same defect in O/old/W0 is not evidence W0 caused regression. Parsed-success control must report duration 1000; invalid identities, unexpected compilation, or failed parser control make affected comparison inconclusive. No exact-byte or confirmed-live concurrency claim from B1. B2 baseline is source/dispatcher-derived byte oracle on same machine with tracker enabled; three direct runs require exit0, zero stderr, exact stdout sequence except specified duration fields. Any stderr stops design without suppression or repair. Predict probabilities separately for: B1 valid route/parser controls; g217_exit3 falsely passing in all arms; retry_exit3 falsely passing in all arms; silent_exit0 falsely passing in all arms; unresolved_exit3 correctly classified with exact error; any W0-only outcome mismatch; B2 all smoke gates passing. State expected per-role outcomes and evidence that would falsify predictions. Distinguish facts with sources, hypotheses, recommendations. Flag only fatal protocol defects; no new critique round. Give position on proceeding with this bounded blocker-first experiment versus stopping on code evidence alone, preserving acceptance contract and current repair scope.

---

# Attachment: llm-council/bench/2026-12-06-cycle6-feasibility.md

# Cycle 6 feasibility: the source behind reply 058 (2026-12-06)

Voice B, request 058. Read-only: nothing was edited, built or run for it. The code is the
working tree at HEAD `078c4a5f` with the uncommitted runner change of Cycle 5 (the source of
build `x1`). Line numbers are of that tree. "File NN" means
`docs/analysis/general-review-2026-12/`. The runnable protocol is in
`2026-12-06-cycle6-protocol-proposal.md`; the predictions are part 22 of
`2026-12-05-voice-b-predictions.md`.

## 1. How the runner classes the end of a program

FACT, `compiler/src/testing/testing_coordinator.cpp`.

- Whole-file run (`ti < 0`), 631-633: `bool abnormal_end = proc_result.timed_out ||
  proc_result.exit_code == 99 || proc_result.exit_code != 0;` then
  `if (abnormal_end && resolved_indices.size() < sr.tests.size()) {`. Inside, a started test
  without a result is the offender: `timed_out` gives "[X002] TIMEOUT" (646-648), exit 99
  gives "[X002] TIMEOUT: test exceeded <per_test_timeout_us/1000>ms limit — killed"
  (649-653), anything else "[X003] CRASH: " + the captured standard error, or "Process
  crashed with exit code N" when it is empty (634-637, 654-656). A test never started is
  queued again as `--test-index=N` unless the run is stopping (658-662).
- 676-681: `} else if (resolved_indices.empty()) { // exit 0 but no events at all — treat all
  tests as passed`. Every test is marked passed and counted.
- No branch handles exit 0 with some but not all tests resolved: those tests are counted
  nowhere (the shape of G-198).
- One test per program (`ti >= 0`), 702-756: `got_event` is set by a pass, fail, crash or
  time-limit event (a start event does not set it). 759-785: only `if (!got_event)` reads the
  status: `timed_out` → "[X002] TIMEOUT"; exit != 0 → "[X003] " + standard error (or
  "Process crashed with exit code N"); else `// exit 0 but no events — treat as pass`.
- 684-695: a passed test whose event duration exceeds `per_test_timeout_us` keeps its pass and
  gets a "SLOW:" text.
- 566-575, 719-723: a pass event sets the duration from the event; a pass that comes from the
  no-event branches keeps duration 0.

So: once every test has a result the status is never read (G-217); a program that writes no
result and ends with 0 is a pass of every test (G-220, file 24). A passing control therefore
proves that its events were parsed only if the report shows its event's own duration.

## 2. What the runner gives a child, and how a child is chosen

FACT, `testing_coordinator.cpp`.

- 353-357: the only arguments: `opts.args = {"--run-all"}` or
  `{"--test-index=" + std::to_string(work.test_index)}`.
- 384-412: the only environment entry set: `PATH` (the program's folder and the
  `lib/<pkg>/native/win-x64` folders). `TML_COVERAGE_FILE` and `LLVM_PROFILE_FILE` only with
  coverage (416-439).
- 85-103: a selection pattern keeps a test file when the normalised file path contains it
  (`norm_file.find(norm_pattern)`); a free argument of `tml test` is such a pattern
  (`cmd_test_args.cpp:269`), as is `--filter` (`cmd_test_args.cpp:88-91`).
- `testing_discovery.cpp:230`: with one file per program the program's name is
  `key + "_" + <test name of the file>`.
- 1363-1372: with no coverage, no changed compiler and no recorded transitive hashes, a suite
  whose `build/debug/cache/tests/<suite>.exe` exists is not built: `[cache] Suite <name> exe
  found on disk (skip recompile)`, and that file is started. With `tests.json` set aside
  nothing marks the compiler as changed (1253, 1279), and the runner deletes nothing (file
  20, section 6; measured in 270 runs, file 22).

A child can therefore tell what to do only from its own file name. The copies keep no other
identity: the runner passes the same two arguments and the same `PATH` to every child.

## 3. The fixture program as a child producer

FACT, `compiler/tests/testing/testing_process_drain_test.cpp`.

- 697-711: `main` runs a child mode when `run_child_mode` accepts the first argument, else
  `::testing::InitGoogleTest(&argc, argv)` and `RUN_ALL_TESTS()`.
- 302-311: a child mode needs a first argument starting with `--child=`; modes `burst`,
  `sleep`, `late-tail`, `spawn-tail` (312-324). 149-152: `self_path()` reads the program's own
  path with `GetModuleFileNameA`. 175: output is written with `WriteFile`.
- MEASURED (`.sandbox/c6_pe_imports.py`): `build/debug/bin/tml_process_tests.exe`, 1,959,936
  bytes, imports only `KERNEL32.dll` and `ntdll.dll`; a copy runs from any folder.

INFERRED: an unchanged copy started by the runner with `--run-all` runs its own test cases,
writes no result event, and if they pass is counted as passing (section 1, 676-681). The
child roles must be chosen by the file name before `InitGoogleTest`: a change of about 60
lines in this test file only. No runtime, library or compiler file is involved.

## 4. The event grammar

FACT, `compiler/src/testing/testing_dispatcher_gen.cpp`.

- 183-207, 289-303: the formats, each followed by `'\n'` and written with `printf`, then
  `fflush(NULL)` (353 and after each event): `{"event":"suite_start","name":"%s",
  "test_count":%d,"file_count":%d}`; `{"event":"test_start","index":%d,"name":"%s",
  "file":"%s"}`; `{"event":"test_pass","index":%d,"duration_us":%lld}`;
  `{"event":"suite_end","passed":%d,"failed":%d,"crashed":%d,"timed_out":0,"skipped":0,
  "duration_us":%lld}` (shown wrapped here; each is one line).
- 358-441: `run_single_test` (the `--test-index=N` path) writes `test_start` and `test_pass`
  only, no `suite_start` or `suite_end`.
- 681-736: no argument prints "ERROR: --run-all, --test-index=N, or --list required"; an
  invalid index ends with 99 (file 23, section 5).
- The test program's standard output is in text mode, so each `'\n'` reaches the pipe as
  CR LF; the runner removes a final CR before parsing (553-555, 706-708). The synthetic
  children write CR LF to match.

## 5. The old arm against the committed rule

FACT.

- HEAD `078c4a5f`, `testing_coordinator.cpp:680-681`: `if (!any_done && !running.empty()) {
  std::this_thread::sleep_for(std::chrono::milliseconds(5));`.
- `x1` source, 888-890: `const PollPause poll_pause = pacer.decide(progressed, any_done); if
  (!running.empty()) { pacer.pause(poll_pause); }`.
- `compiler/include/testing/testing_poll_pacer.hpp`: 68-77 an unset or unknown
  `TML_EXPERIMENT_POLL_ARM` gives `{false, 0, "old"}`; 92-93 for that rule
  `return any_ended ? PollPause::None : PollPause::Sleep;`; 111-113 `Sleep` is
  `sleep_for(IDLE_SLEEP)` with `IDLE_SLEEP{5}` ms (60); 80-84 `note_launch()` does nothing
  unless the rule is progress-aware.

The decision is the same: 5 ms after a pass in which no program ended, while programs run.
What differs in the old arm: each pass also calls `pending_output_bytes()` for every program
still running (870-874) and counts passes and sleeps; with the trace on, both arms read the
clock and write the trace identically. W0 is `{true, 0, "w0"}` (70-71): no pause after a pass
with progress or an end, else the same 5 ms sleep.

## 6. The literal `println` path

FACT, `compiler/runtime/core/essential.c` unless named.

- 374-381: `println(const char* message)` returns if `tml_suppress_output`, else
  `printf("%s\n", message)`. 359-364: `print` the same without the line end. 627-631:
  `print_i64` is `printf("%lld", ...)`.
- 110, 121-126: `tml_suppress_output` starts at 0 and changes only through
  `tml_set_output_suppressed`. Outside the runtime that name appears only in
  `compiler/src/cli/builder/object_compiler.cpp:905`, an export flag for the dynamic-library
  output type. INFERRED: nothing sets it in a test program run by the runner.
- 391-409: `eprint`/`eprintln` exist in the runtime; no TML library or compiler source declares
  them (file 23, section 2).
- From the reads of file 23 and this review: a string literal is not a heap-producing
  expression (`llvm_ir_gen_stmt.cpp:53-111`); temporaries are registered for freeing only for
  results of interpolation, templates, concatenation and `@allocates` calls
  (`llvm_ir_gen_expr.cpp:160-212`); concatenation frees its right operand when that operand
  was produced on the heap (`binary_ops.cpp:777-802`); `tml_str_free` skips pointers into the
  program image (`str_free.c:135-155`).

So, by the code, a loop of literal `println` calls allocates and frees nothing, and writes
through the C library's buffer of the same program as the events. Not measured: whether the
tracker or the leak report writes anything for such a test, and the order of payload and
events in the pipe. The smoke of stage B2 measures both.

## 7. The watchdog, and why the runner has no deadline

FACT.

- `essential.c:1274`: `RT_FATAL("test", "TIMEOUT: test exceeded %dms limit — killed", tms);`
  then the program ends itself with 99 (1259-1316). It is the only place in
  `compiler/runtime/` that writes this text. MEASURED (Cycle 5, x1 trace): the silent control
  wrote 73 bytes of standard error in 31 of 31 runs, one line of that form with the time of
  day in front (file 23, section 2).
- `testing_coordinator.cpp:358-379` computes `opts.timeout`; `testing_process.cpp:254` and
  `580` store it; `testing_process.cpp:133-134` uses it only in `wait()` without argument. The
  coordinator calls `it->proc.wait(std::chrono::milliseconds(100))` once the program has
  ended (510). Nothing ends a program from outside (G-200).
- Exit 99 is also the dispatcher's status for an invalid index (section 4). A status of 99 is
  therefore evidence for the classification only.

What existing output can show a genuine watchdog end, with no change to the limit or the
watchdog: (a) the program's own standard error holds the watchdog line and nothing else
(byte count 73 in the x1 trace; the exact text through the export of stage C, or in a direct
run); (b) its standard output holds the start event of the test and no result for it; (c)
exit 99; (d) the time from start to end recorded by the runner is at least 100 ms.

## 8. Where the captured buffers are final, and what the trace already writes

FACT, `testing_coordinator.cpp`.

- 497-513: after `is_done()` returns true: one more `read_stdout()` and `read_stderr()`,
  then `wait(100 ms)`; only its standard error is appended (511-513), its standard output is
  not.
- 519-531: the trace takes the byte counts and FNV-1a of `it->accumulated_stdout` and
  `accumulated_stderr` there, before classification. This is the point where the buffers the
  classification reads are final, for every arm.
- 843-865: the trace writes one line per ended program and calls `poll_trace.flush()` inside
  the loop. Writing a whole buffer there would add file writes while other programs wait to be
  read; the export should keep a copy in memory and write it after the loop (after 892).

## 9. Confirmed-live observations

FACT, `compiler/src/testing/testing_process.cpp`.

- 361-380, `is_done()`: `drain_pipes()`, then `WaitForSingleObject(impl_->process, 0)`; when
  that reports the end: `GetExitCodeProcess`, `done = true`, one more drain, then
  `read_pipe_blocking` on standard output and then on standard error.
- 220-231, `read_pipe_blocking`: `ReadFile` until it fails or returns 0 bytes, which happens
  when every holder of the write end has closed it.
- 200-217: the ordinary read takes what `PeekNamedPipe` reports.

Semantics. `is_done()` returning false means the process had not ended when
`WaitForSingleObject` ran, an instant inside that call. A process that is alive at instant q
was alive throughout [creation, q]. With `t_launch` taken after `Process::launch` returns
(coordinator 441) and `b` taken just before the last `is_done()` call that returned false,
the child was alive throughout [t_launch, b]. That is the conservative interval. The call
that returns true bounds the end from above only; its time is not the time of the exit.
Two children overlapped if max(t_launch) <= min(b) for the pair. Bytes returned by a read
show the bytes were in the pipe by the end of that read, not when the child wrote them.

Clocks: the coordinator's `now_us` uses `Clock = std::chrono::high_resolution_clock` (59),
whose monotonicity the standard does not promise; the pacer uses `steady_clock` (63, 95).
New stamps should use `steady_clock`.

## 10. What a cleaned build can show

FACT.

- The report (`--output json:<path>`, `testing_reporter.cpp:287-329`) writes per test: name,
  passed, exit code, duration and the error text, in full and JSON-escaped.
- From section 1, the error text carries: for a crash of a started test, the whole captured
  standard error; for an end with 99 in a whole-file run, a fixed text (the status is
  inferable, the bytes are not); in a one-test run, any non-zero status without a result,
  99 included, is reported as a crash with the whole standard error (768-779); for a failed
  test, the error of its event. Nothing carries non-event standard output,
  the standard error of a passing program, or the status of a program whose tests all
  reported.
- `config.verbose` reaches only the compile settings in the coordinator (1033, 1549); no code
  prints the captured buffers (this answers the open point of G-215).

## 11. The locked gates, quoted

From `llm-council/active_judge/outputs/052-cycle5-production-predictions-request.md`, the
judge's part (lines 62-70):

- 64: "O/A each require >=10/30 time-limit endings. Each candidate requires 0/60 code99, raw
  exit0 and 59820 stderr bytes throughout."
- 66: "Baseline functional cases must pass; candidate target green three times. Add
  permanent output-burst TML regression through actual coordinator, with output and outcome
  checked; no reliance on broken library warnings. Missing outcomes never pass."
- 68: "Silent one-second test under existing internal limit: A and each candidate must yield
  raw99 and time-limit classification 10/10. MessagePack 10 runs per instrumented arm: never
  treated as clean pass after heap corruption; candidate raw exit code and stderr byte counts
  must not fall below A [...]. CPU gate: candidate median runner CPU per interning run <= A
  median +100 ms; silent passes/second <=1.5 times A."
- 70: "Per candidate: retain-eligible only all gates pass; revise for 1..9/60 code99,
  CPU-only failure, or one timing failure across three target runs; reject for >=10/60, new
  capture/status mismatch against passing baseline, or silent-control failure. Invalid
  identity, missing result, weak baseline, incomplete fixtures or disturbed machine means
  inconclusive, not pass. [...] Each code/experiment request capped at one hour; split
  preparation and validation, stop with artifacts if cap reached."

From `llm-council/active_judge/docs/11-runner-drain-decision.md`, 49: "revise or reject W0 if
matched coordinator tests show missing or changed output, lost status, impaired
genuine-limit detection, unfair service, or failure of locked cost gates. Treat identity
failure or missing results as inconclusive, never pass."

From `llm-council/active_judge/docs/12-next-cycle-plan.md`: 31 "Missing outcomes, corruption
warnings, lost or duplicated bytes, and incorrect statuses block acceptance."; 33 "Carry
forward applicable locked Cycle 5 gates; explicitly preregister any additional concurrency or
load thresholds and repetitions before runs. No retrospective relaxation."; 35 "do not equate
x1 measurements with validation of a changed binary"; 45 "Also close if bounded work cannot
separate alternatives: record exact blocker and missing decision."

From the compiled state (decided): a lost reference pass needs three runs of its whole group;
any failure keeps acceptance open until explained; a missing outcome is never a pass; a pass
after a caught heap corruption clears nothing.


---

# Attachment: llm-council/bench/2026-12-06-cycle6-protocol-proposal.md

# Cycle 6: proposed runnable protocol for the validation of W0 (voice B, reply 058)

Recorded 2026-12-06. A proposal only: nothing here has been written, built or run. The
source for every statement about the code is `2026-12-06-cycle6-feasibility.md` (cited as
"feasibility §N"). Voice B's predictions for this protocol are part 22 of
`2026-12-05-voice-b-predictions.md`, recorded before any of it runs. Code work goes to
agents; builds only through `scripts\build.bat`; scratch only as single files in the
existing `.sandbox/` folder; no new folder anywhere, no repository copy, no commit, no push.

## 0. Arms, binaries and what stays fixed

- O: the binaries of record (v0.3.96): `tml.exe` `59f396b9…`, `plugins/tml_compiler.dll`
  `fa0fc7b3…`, `tml_test.dll` `6ff6cf1b…` (all under `build/debug/bin/`). Compatibility
  reference only: no trace, classification only.
- old and W0: one experimental build, the same files for both; `TML_EXPERIMENT_POLL_ARM=old`
  or `w0`, `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_<stage>_trace_<arm>_<n>.txt` in both.
  Stage B1 uses `x1` (kept as `.sandbox/c5_bin_x1__plugins__tml_compiler.dll` `d1f3d0d2…` and
  `.sandbox/c5_bin_x1__tml_test.dll` `a103c478…`). Stage C uses `x2` (section 3).
- The old arm makes the committed decision (feasibility §5); it differs from HEAD by one
  `pending_output_bytes()` call per running program per pass, by counters, and by the trace,
  which both arms carry.
- `build/debug/cache/tests.json` (in place now, SHA-256 `a3ddd6a3…`) is parked as
  `.sandbox/c6_tests_cache_original.json` for every stage and put back after, as in Cycle 5.
  A trial `tests.json` a run writes is removed before the next.
  With no `tests.json`, a program whose `build/debug/cache/tests/<name>.exe` exists is started
  as it is (feasibility §2).
- The cache folder holds 496 files, 201 programs, 193.9 MB; its limit is 512 MB
  (`TML_CACHE_TESTS_CAP_MB`), checked at the end of every `tml test`. Stop at 450 MB.

## 1. Stage B1: the blocker, through the real runner (no compiler build)

### 1.1 Preparation (agent; about 30 to 60 minutes)

1. `compiler/tests/testing/testing_process_drain_test.cpp`, in `main` before
   `InitGoogleTest`: if the file name of `self_path()` contains `_c6_`, the text after it is a
   role; `--run-all` or `--test-index=N` selects the mode. The role writes fixed bytes with
   `WriteFile` to the standard handles and returns its exit code. An unknown role or mode
   writes `C6-UNEXPECTED <role> <arguments>` CR LF to standard error and exits 97. Nothing
   else in the file changes. Build the target `tml_process_tests` (about 35 s); run it once as
   usual (its own cases green).
2. Placeholders: one file `compiler/tests/runner_output_burst/c6_<role>.test.tml` per role,
   a valid one-test file whose test prints `C6-PLACEHOLDER-COMPILED`. It exists only so that
   the runner finds a suite; if the runner ever builds it, the copy of section 1.3 is
   overwritten and the run stops (S1).
3. Copies: `build/debug/cache/tests/compiler_runner_output_burst_c6_<role>.exe`, byte copies
   of `build/debug/bin/tml_process_tests.exe`. The driver refuses an existing name.
4. Oracle: `.sandbox/c6_make_oracle.py` writes, from the table of 1.2 only, the expected
   bytes of each stream as single files `.sandbox/c6_oracle_<role>_<mode>.<out|err>`, their
   FNV-1a 64, and the expected report line per role.
5. Driver: `.sandbox/c6_runner_stage.py`, built from `.sandbox/c5_runner_series.py`
   (`c7160571…`): runs, identity checks, parking, restoration, a log per run.

### 1.2 The roles and their bytes

Lines end with CR LF, as the dispatcher's lines reach the pipe (feasibility §4).

- SS `{"event":"suite_start","name":"c6","test_count":1,"file_count":1}`
- TS `{"event":"test_start","index":0,"name":"c6_case","file":"c6_case.test.tml"}`
- TP `{"event":"test_pass","index":0,"duration_us":1000}`
- SE `{"event":"suite_end","passed":1,"failed":0,"crashed":0,"timed_out":0,"skipped":0,"duration_us":1000}`
- OUT(k), ERR(k): `c6 out <role> line <k, 4 digits> ` (or `err`) filled with `.` to 98
  characters, then CR LF: 100 bytes.
- TAIL_OUT `c6-tail-out <role>`, TAIL_ERR `c6-tail-err <role>`: no line end.

| Role | `--run-all` | `--test-index=0` | Correct outcome | Outcome the code gives |
|---|---|---|---|---|
| `g217_ok` | out SS TS OUT1-3 TP SE TAIL_OUT; err ERR1-2 TAIL_ERR; exit 0 | unexpected (97) | pass | pass, duration 1000 |
| `g217_exit3` | the same bytes; exit 3 | unexpected (97) | not a pass | pass, duration 1000; status unreported (G-217) |
| `retry_ok` | out SS; err ERR1; exit 3 | out TS TP; exit 0 | pass | started again once, pass |
| `retry_exit3` | as `retry_ok` | out TS TP; exit 3 | not a pass | started again once, pass (G-217, one-test path) |
| `silent_exit0` | nothing; exit 0 | unexpected (97) | not a pass (no outcome) | pass, duration 0 (G-220) |
| `unresolved_exit3` | out SS TS; err ERR1-2 TAIL_ERR; exit 3 | unexpected (97) | crash | crash, error "[X003] CRASH: " + the exact standard error |

The pass of `g217_ok` with duration 1000 is the proof that the runner parsed the synthetic
events; a pass with duration 0 would come from the no-event branch (feasibility §1).

### 1.3 Runs

Command, from the project folder, console to `.sandbox/c6_b1_<arm>_<n>.log`:

    build/debug/bin/tml.exe test --filter=runner_output_burst/c6_ --no-suite --no-fail-fast --no-color --output json:.sandbox/c6_b1_<arm>_<n>.json

Order: O three times (binaries of record in place); then the two `x1` libraries copied into
place and checked by hash; then old, W0, old, W0, old, W0; then the libraries of record
copied back and checked. Nine runs; each starts the six programs at once and re-runs the two
`retry_` roles.

Per run, before and after: SHA-256 of `tml.exe`, both libraries and every copy; no
`tests.json` in place; for each of the six names the log line `Suite <name> exe found on disk
(skip recompile)`; no build line. Read from the report: passed, duration, error and exit code
per role; from the trace (old and W0): `exit`, `class`, `requeued`, byte counts and FNV per
program; compared with the oracle. FNV equality is a diagnostic; the byte verdict needs the
export of stage C.

### 1.4 Restoration

Delete exactly the six copies (after checking their hash) and the six placeholders; put the
parked `tests.json` back and check `a3ddd6a3…`; check the libraries of record in place; the
cache folder has its file count, size and newest file time of before the stage.

Cost: about 15 minutes with swaps and restoration.

## 2. Stage B2: the permanent burst test, warning-free with the tracker on

1. Agent: rewrite `compiler/tests/runner_output_burst/output_burst.test.tml` (uncommitted, of
   Cycle 5) to one test function that runs 100 rounds of ten `println` calls with ten
   different literals of 98 characters each: 1,000 lines, 100,000 bytes, about 25 pipe-fills.
   No concatenation, interpolation, number formatting, logging or library call; the docs are
   consulted before the file is written.
2. Build it once with the binaries of record and `tests.json` parked:
   `tml test compiler/tests/runner_output_burst/output_burst.test.tml --no-suite --no-fail-fast
   --no-color` (a setup run, not counted). Record the program's SHA-256
   (`compiler_runner_output_burst_output_burst.exe`, by feasibility §2) and remove the trial
   `tests.json`.
3. Smoke: three direct runs of that program with `--run-all`, both pipes read by threads of a
   Python script. Pass: exit 0; standard error 0 bytes; standard output is exactly SS, TS, the
   1,000 payload lines, a `test_pass` line and a `suite_end` line, where only the two
   `duration_us` numbers are free (the expected SS and TS are built from the source and the
   dispatcher's formats; the agent reads how the dispatcher writes the `file` field before
   writing the oracle). Any byte on standard error stops the design of the test: no
   suppression, no tracker change, no library repair.

Cost: about 15 minutes including the agent's edit.

## 3. Stage C: several programs at once, old rule against W0 (build `x2`)

### 3.1 The additions to the trace (agent; `testing_coordinator.cpp`, inside `if (tracing)`)

- Stamps on `std::chrono::steady_clock`, relative to one stamp at the start of the loop:
  `t_launch` right after `Process::launch` returns (441); for each `is_done()` call (497) one
  stamp before and one after; kept per program: first false, last false, the true call; for
  `read_stdout`/`read_stderr` calls that return bytes (483-492): first and last bracket per
  stream, and every bracket of the quiet child (section 3.2, child a); after an `is_done()`
  that returned false, whether `pending_output_bytes()` was above 0.
- Export: at 519-531, where the buffers are final, copy `accumulated_stdout` and
  `accumulated_stderr` with the program's launch number, name and test index into memory;
  after the loop (after 892) write them to one file `<trace>.raw` per run (a header line, then
  the bytes, per stream). No file write is added inside the loop.
- No change to reads, waits, the pacer, launch order or classification. Build `x2` through
  `scripts\build.bat` (about 40 s); keep its two libraries as
  `.sandbox/c6_bin_x2__plugins__tml_compiler.dll` and `.sandbox/c6_bin_x2__tml_test.dll`;
  put the libraries of record back after the stage.

### 3.2 The children (eight per run, launch order fixed by name)

Programs start in the order of their names (suites are sorted), at about 9 ms each, and
nothing is read until all are started (G-219, file 24).

| Name | Child | Bytes; exit |
|---|---|---|
| `c6_cc_a_quiet` | fixture role | out SS TS; then ERR1-10, one every 40 ms; out OUT1 TP SE; exit 0 |
| `c6_cc_b_noisy_out` | fixture role | out SS TS OUT1-2621 TP SE; exit 0 |
| `c6_cc_c_noisy_err` | fixture role | out SS TS; err ERR1-2621; out TP SE; exit 0 |
| `c6_cc_d_noisy_both` | fixture role | out SS TS; OUT k and ERR k alternately, k = 1-1311; out TP SE; exit 0 |
| `c6_cc_e_tail` | fixture role | out SS TS TP SE TAIL_OUT; err TAIL_ERR; exit 0 |
| `c6_cc_f_crash` | fixture role | out SS TS; err ERR1-3 TAIL_ERR; exit 3 |
| `c6_cc_g_limit` | a TML test, built once: one function that sleeps 1 s and writes nothing | its own SS and TS; the watchdog line; exit 99 |
| `c6_cc_h_tmlburst` | a copy of the B2 program | as B2; pass, or ended by the limit |

The TML burst child goes last so that G-219 cannot starve it; the quiet child goes first.
The limit child's source is a real test file (built in one setup run, then started from the
cache); the others have placeholders and copies as in stage B1.

### 3.3 Runs

- Burst test alone, 10 runs per arm, interleaved:
  `tml test --filter=runner_output_burst/output_burst --no-suite --no-fail-fast --no-color --output json:...`
- Batch, 20 runs per arm, interleaved old, W0, old, W0:
  `tml test --filter=runner_output_burst/c6_cc_ --no-suite --no-fail-fast --no-color --output json:...`
- Identity and route checks as in 1.3, for all eight names.

### 3.4 What each run must show (all preregistered; zero tolerance)

- Bytes: each fixture child's exported streams equal its oracle files byte for byte. The burst
  child: standard output equal line for line, the two durations free; standard error empty.
  The limit child: standard output equal to its own SS and TS; standard error one line of the
  form `HH:MM:SS.mmm FATAL [test] TIMEOUT: test exceeded 100ms limit — killed` CR LF (73
  bytes); this is a check of origin, not of equality.
- Outcomes (report): a, b, c, d, e pass with duration 1000; f crash with the exact standard
  error; g the exit-99 text, from the watchdog by the four signs of feasibility §7; h pass
  under W0; no unexpected re-run; no pass counted twice.
- Overlap: for each pair of the quiet child with b, c and d, max(`t_launch`) <= min(stamp
  before the last `is_done()` that returned false) (feasibility §9). Reported: the largest
  number of children shown alive at one instant.
- Service: at least one bracket of a delivery of the quiet child's standard error lies inside
  its overlap with a noisy child. It shows draining while both lived, not when the bytes were
  written.
- Recorded, not gated: elapsed time, runner thread time, passes, sleeps, the longest gap per
  child, the largest read, end handling. No load threshold is proposed for the batch.

### 3.5 Stop rules

- S1 an identity changes, something is built, or the cache folder passes 450 MB: stop,
  restore, report.
- S2 any byte or outcome mismatch of a fixture child in the old arm: the route or the export
  is wrong, not W0; stop.
- S3 a mismatch in W0 only: complete the 20 runs; the verdict follows the locked rule (a new
  capture or status mismatch against a passing baseline is a reject).
- S4 overlap not shown in at least 3 of the first 5 runs: stop; the concurrency coverage is
  reported as not obtained; no limit or watchdog change to force it.
- S5 50 minutes elapsed: stop with all artifacts.
- S6 a run longer than 5 minutes is ended; two such runs: stop.

Cost: agent about 40 to 60 minutes; build 40 s; runs about 60 x 6 s plus checks, about 20 to
30 minutes. Zero mismatches in 20 runs bound the per-run rate of a mismatch below about 14%
(95%); 30 runs would bound it below 10%.

## 4. Stage D: the cleaned patch (build `x3`)

1. Agent: remove `rule_from_environment`, the old and W2 rules, the counters, `note_launch`,
   the whole trace with the stamps and the export, and the `<windows.h>` include if only the
   trace uses it; keep the progress flag, `pending_output_bytes()` and the W0 decision (no
   pause after a pass with progress or an end; else the 5 ms sleep). Adapt the fixture file,
   which reads `rule_from_environment()` in `main` (706); remove the `_c6_` roles (test
   machinery of this cycle only). Keep the literal burst test.
2. Build `x3` (compiler and fixtures, about 75 s).
3. Check: no source line names `TML_EXPERIMENT_POLL_ARM` or `TML_EXPERIMENT_POLL_TRACE`; one
   run with both set writes no trace; the fixture target green three times; the B1 roles and
   the batch through `x3` with the `x2` copies, classification equal to `x2` under W0 in 3 and
   10 runs, crash text exact; the burst test alone 10 times; interning 20, silent control 10,
   MessagePack 10, by classification.

What `x3` cannot show (feasibility §10): non-event standard output; the standard error of a
passing, failing or exit-99 program; the status of a program whose tests all reported;
passes, sleeps and thread time. So these locked gates cannot be measured on the cleaned build
as worded: "raw exit0 and 59820 stderr bytes", "stderr byte counts must not fall below A",
"silent passes/second <=1.5 times A", the CPU gate against A (there is no A in `x3`). "raw99"
can be read from the exit-99 text. Their last measurement is on `x1`, and plan 12 forbids
taking it for `x3`. No replacement is proposed; the judge or the owner decides between
recording the gap and authorising a permanent observation in the report (new scope).

## 5. Staging

Blocker first: B1 and B2 in one request (preparation, then the nine runs and the smoke).
Then a decision point. If B1 shows G-217 in O and in both arms, the contract blocks
production acceptance, and nothing in this cycle may repair it or narrow the contract; stage C
is then retention evidence only: run it if the judge wants the concurrent coverage the
retained candidate lacks, not to reach acceptance. Stage D only after a decision that makes
acceptance possible. The full matrix at once would spend about two hours on a result B1 can
decide in fifteen minutes.


---

# Attachment: llm-council/active_judge/docs/12-next-cycle-plan.md

# Next cycle: bounded W0 production validation

## Question

Recommendation: determine whether retained W0 runner candidate can become an isolated production patch with sound regression coverage, exact output capture and correct process outcomes when multiple programs run concurrently.

## Starting evidence

Fact: Cycle 5 matched results support W0 on measured single-program workloads; W2 fails locked silent-polling gate. Sources: `llm-council/bench/2026-12-06-cycle5-production-results.md` and `-2.md`; decision `11-runner-drain-decision.md`.

Fact: output-burst regression emits INVALID FREE warnings. Actual coordinator concurrency and exact runner-captured content remain unvalidated. Source: same result records.

Hypothesis: W0 preserves capture and process status under concurrent output without starving quiet programs. Not established by single-program measurements.

## Voices and sequence

1. Consult A, C, D, E and F independently on smallest validation and cleanup scope. Supply factual results and owner constraints, not B's new implementation proposal.
2. Hold one cross-critique, then obtain B's feasibility review against current code.
3. Lock experiment protocol and independent predictions before requesting execution. Use Jev for discrete choices, including choices depending on D's proposals.
4. Request bounded code work and matched measurements from B. Prioritize clean regression and actual coordinator concurrency over broader benchmarking.
5. Score predictions, obtain Jev's final classification, write retain, revise or reject synthesis.

## Expected product

Recommendation: sound output-burst regression; matched raw evidence for concurrent coordinator operation; isolated W0 patch without experimental arm selection or tracing if validation supports cleanup; explicit acceptance boundary and unresolved risks.

## Validation contract to lock before execution

Recommendation: compare old pacing and W0 on same machine, same fixture binaries and inputs. Preserve binary identities and raw outputs. Verify overlapping child lifetimes rather than infer concurrency from command options.

Recommendation: use deterministic, warning-free producers with independently known stdout and stderr content. Cover noisy and quiet children together, trailing output at process exit, nonzero exit status and genuine limit detection. Compare captured bytes and process outcomes against fixture oracle, not merely runner summaries. Missing outcomes, corruption warnings, lost or duplicated bytes, and incorrect statuses block acceptance.

Recommendation: record elapsed time, parent CPU, polling activity and per-child completion. Carry forward applicable locked Cycle 5 gates; explicitly preregister any additional concurrency or load thresholds and repetitions before runs. No retrospective relaxation. If bounded load testing is infeasible, state exclusion rather than claim coverage.

Recommendation: preserve old and experimental artifacts before cleanup. After removing experimental machinery, verify cleaned patch with focused tests and matched checks; do not equate x1 measurements with validation of a changed binary.

## Boundaries

Each experiment must fit within one hour. No enum edits, library repairs, warning suppression, limit changes or watchdog redesign. No commit or push. Build compiler only through `scripts\build.bat`; scratch files only in `.sandbox/`; no repository copies, worktrees, destructive git operations or access to `.env`. Keep `compiler-tml/` frozen. Preserve unrelated uncommitted work and cached test artifacts under recorded restoration procedure.

Recommendation: do not repair adjacent handle lifecycle defects unless separately authorized through evidence and bounded scope. Historical gate events, H12 and enum acceptance remain separate unresolved questions; this cycle cannot clear them by implication.

## Completion criterion

Recommendation: close when measured evidence supports retain, revise or reject for cleaned W0 patch within stated coverage, with sound regression tests, scored predictions and recorded dissent. Also close if bounded work cannot separate alternatives: record exact blocker and missing decision. Do not continue document-only refinement.