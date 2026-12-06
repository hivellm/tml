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
