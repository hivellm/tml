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
