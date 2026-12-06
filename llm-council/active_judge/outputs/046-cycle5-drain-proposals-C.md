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
