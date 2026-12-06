**RECOMMENDATION:** Prefer bounded, activity-aware polling first, without F’s forced sleep after active-pass cap. **HYPOTHESIS:** Smaller patch can remove reproduced sleep-after-output penalty, but cannot protect capture during coordinator parsing stalls. **RECOMMENDATION:** Choose dedicated readers instead if B finds those stalls decisive or polling needs persistent empty spinning.

**RECOMMENDATION:** Use file 20 section citations where attachment supplies no finding ID. Treat proposals as proposals, not measured implementation results.

### Strongest objections

**FACT — file 20, §3:** Coordinator stops reading other programs while parsing completed results and processing coverage files.

**HYPOTHESIS:** This is strongest objection to polling: bounded visits ensure fairness only while coordinator services pipes. Rotation and activity detection cannot bound service gaps during synchronous completion work. Output arriving immediately after idle observation also remains exposed to existing sleep.

**RECOMMENDATION:** C/D/F must not present bounded drain work as bounded pipe-service latency. Measure completion-processing gaps separately from drain duration. Do not expand first patch into result-processing redesign.

**FACT — file 20, §§4,6:** Dedicated-reader measurements used experimental readers; production completion currently blocks until pipe EOF.

**HYPOTHESIS:** Strongest objection to dedicated readers is lifecycle compatibility, not thread count. Readers introduce ownership and synchronization across normal completion, direct `wait(timeout)`, termination, destruction, partial launch failure and possible moves. Successful standalone reading does not establish correctness across those paths.

**RECOMMENDATION:** Reject E’s global threaded replacement until those paths have explicit review. A’s opt-in capture narrows exposure but creates distinct capture modes requiring separate validation; unchanged default callers do not validate threaded mode.

### F’s cap and E’s overclaims

**RECOMMENDATION — proposal F, preferred repair:** Remove mandatory sleep after active-pass cap. Bound work per visit; revisit peers before returning. Continuous useful reading is not empty polling.

**HYPOTHESIS:** Forced sleep while output remains pending recreates recurring backpressure. Larger read budget might hide this for finite bursts, not establish prompt service under sustained output.

**EXTERNAL (unverified):** Yield and timed sleep have different scheduling effects; yield does not guarantee useful producer execution or prompt reader resumption. B must check actual chosen operation and measure service gaps under concurrent load. F’s “sleep/yield” cannot remain interchangeable wording.

**RECOMMENDATION:** If useful draining consumes unacceptable CPU, measure copying, syscall and fairness costs first. Do not suppress that cost through unmeasured sleeps while writers remain blocked.

**FACT — file 20, §6, G-208:** Slow-reader trials sometimes exceeded test limits without termination. Recorded prompt-reader trials removed code-99 endings in those samples, not universally.

**HYPOTHESIS:** E’s “drain rate alone decides” is unsupported. Burst timing, maximum service gap, scheduler contention and watchdog state can matter even when average throughput matches. E’s categorical opening overstates experimental evidence; F’s “watchdog misfire” also assumes more than measurements establish.

**EXTERNAL (unverified):** Blocking readers avoid deliberate polling while blocked, but thread creation, stacks, scheduling, buffer allocation and locks carry costs. B must measure runner CPU and inspect locking before claiming negligible overhead. Threads remove direct dependence on coordinator execution, not all cross-program resource coupling.

**FACT — file 20, §3:** Each Windows `drain_pipes()` visits both pipes. E’s description of “three syscalls per program” does not follow from three drain calls; each drain can perform peeks and reads.

**EXTERNAL (unverified):** A’s claim that anonymous pipes support overlapped reads is incorrect for ordinary `CreatePipe` handles: documented API does not provide overlapped operation. B must confirm vendored SDK documentation and actual creation path before considering asynchronous alternatives.

### EOF, cancellation and final output

**FACT — file 20, §§2,4:** Job closes kill descendants; direct-child exit triggers final blocking pipe reads, which finish only when every writer closes.

**RECOMMENDATION:** Reject A’s proposed early job close, bounded join and capture-incomplete outcome as presumed behavior preservation. Killing descendants before existing close point can remove their trailing output. Existing final path has no supplied finite return bound against which “before existing final path would have returned” can be implemented.

**HYPOTHESIS:** E’s join-after-child-exit can wait indefinitely when descendant retains writer. Parent closing its own write handles would not eliminate descendant-held writers. Observed successful runs do not prove inheritance configuration safe across all callers.

**RECOMMENDATION:** For first polling patch, retain existing post-exit drain and job-close order. Preserve its inherited-writer blocking risk explicitly; do not claim bounded shutdown. Final-drain redesign is not required to test running-state scheduling repair.

**RECOMMENDATION:** If dedicated readers become necessary, review this ordering:

1. Record direct-child exit independently of pipe EOF.
2. Keep normal capture active until established completion condition; do not cancel merely because direct child exited.
3. On existing termination or destruction paths, use only termination and cancellation authorized by current contract. Verify how blocked reads are released before attempting joins.
4. Join readers without holding their buffer locks. Release buffers and reader-owned handles only after readers have stopped.
5. Preserve bytes already captured and report read failures distinctly from clean EOF.

**EXTERNAL (unverified):** Cancelling synchronous Windows I/O requires correct API, thread/handle ownership and race handling; request completion cannot be assumed from cancellation request alone. B must verify available cancellation mechanism and its behavior when read completes concurrently.

**RECOMMENDATION:** If safe joining requires new deadline, earlier descendant killing or truncation policy, stop threaded patch at scope blocker. Do not disguise lifecycle policy change as capture implementation detail.

### Shared callers and reporting

**FACT — file 20, §1:** Shared `Process` callers include pipeline, query and unified coordinator.

**RECOMMENDATION:** Inspect each call sequence for capture consumption, direct waiting, repeated completion checks, destruction and movement. Unchanged signatures do not prove unchanged behavior. Even polling changes can increase time spent inside shared read calls; coordinator-local sleep changes do not automatically fix unified loop.

**RECOMMENDATION:** Preferred patch consists of bounded per-stream reads, aggregate progress reporting from every drain—including implicit drains—and fair coordinator passes without sleep after useful progress. Keep idle sleep initially. Preserve non-Windows path and existing final capture behavior. Confirm unified-loop scope explicitly.

**FACT — file 20, §4, G-207:** Coordinator discards exit code and stderr when classifying code 99. **FACT — file 20, §6:** Real-runner trials did not expose raw child exit status, stderr or loop pace.

**RECOMMENDATION:** Separate assertions:
- Production `Process` must retain captured bytes and raw exit status.
- Coordinator must retain existing classification behavior for this patch.
- Experimental observation must record raw status and capture before classification discards them.

**RECOMMENDATION:** E’s external series tool cannot be presumed to recover information runner never exposes. Use matched, low-overhead observation in baseline and patched arms if B confirms feasible. Otherwise report runner time-limit text separately from directly observed code 99. Better capture alone does not repair G-207 reporting.

**RECOMMENDATION:** Failure of E’s watchdog positive control does not by itself prove capture ate output. Distinguish raw process ending, captured bytes, coordinator classification and watchdog behavior before attribution.

### Minimum feasible validation

**FACT — file 20, §8; referenced G-100/G-101:** Existing Process tests belong to documented broken large target. Buildable small-target pattern exists; attachment does not establish existing small Process target. A’s “extend existing small Process test target” is unsupported.

**RECOMMENDATION:** B should wire focused target through existing small-target pattern, built only with `scripts\build.bat`. Use production `Process`, not imitation reader. Prefer feasible TML fixture; self-invoking test-only helper is acceptable without adding production runtime code.

**RECOMMENDATION:** Minimum useful regression covers:
- Deterministic payload exceeding measured pipe capacity on both streams, sparse markers amid sustained opposite-stream output, and immediate nonzero exit.
- Mixed capture calls followed by completion, with exact per-stream expected bytes and exit status.
- Direct `wait(timeout)` with captured prefix.
- Finite descendant-held writer that emits trailing output and closes.
- Quiet child beside noisy children.

**RECOMMENDATION:** First/last sentinels alone cannot detect missing middle bytes. Exact equality belongs to deterministic fixture output or demonstrated stable reference—not presumed stability of interning warnings.

**RECOMMENDATION:** Focused target exercises production capture but bypasses production coordinator scheduling. Require matched real-runner replay for integration acceptance, including configured concurrency and observation of completion-processing stalls. Keep fixtures finite or provide external experiment cleanup; do not add production deadlines.

### Safe unchanged-executable replay

**FACT — file 20, §7:** Changed DLL hash invalidates cache and deletes cached executables. Restoring old `tests.json` alone does not defeat next mismatch. Failed-result cache replay was measured without `--no-cache`.

**RECOMMENDATION:** Reject A’s unsupported `--no-cache` shortcut, F’s assumption that restoration alone suffices, and E’s “near-identical” fallback. Near-identical is not unchanged. Baseline DLL can potentially run preserved later-built executable bytes after controlled restoration; E’s claim that this is impossible is unsupported.

**RECOMMENDATION:** B must approve this preparation before rebuilding:

1. Preserve selected executable bytes, required metadata and baseline DLL as individual files inside existing project scratch folder. Record hashes and baseline launch evidence. Do not rely on tools currently outside project folder.
2. Verify invalidation and cache-schema behavior before any destructive launch. Do not trigger broad deletion as replay preparation.
3. For patched arm, prepare narrowly scoped metadata accepting current DLL while referencing only preserved selected fixtures. Document experimental compiler-hash substitution. Exclude unrelated cached results.
4. Restore selected bytes at expected paths and verify actual launches, executable hashes and absence of compilation on every trial.
5. Keep baseline and patched instrumentation matched. Restore consistent original state while compiler is stopped; do not pair old cache metadata with new DLL and assume safety.

**RECOMMENDATION:** If this cannot be done safely within permitted time, withhold real-runner acceptance. Do not spend cycle rebuilding whole cache or repairing cache architecture.

### Acceptance, prediction and choice changes

**RECOMMENDATION:** Proposed acceptance thresholds: zero deterministic capture mismatches, wrong fixture exit statuses, lost expected timeout outcomes or new finite-fixture shutdown failures. Require zero reproduced interning backpressure endings in matched patched batch, with baseline reproducing issue. Match recorded serial batch size from file 20, §6, and concurrency from §2 only after B confirms feasible budget.

**RECOMMENDATION:** Measure idle CPU against matched baseline; reject persistent empty spinning. Do not import standalone child-duration ceilings into whole-runner wall-time acceptance. Final numeric performance thresholds, repetition counts and predictions follow B review; no performance prediction asserted here.

**RECOMMENDATION:** Switch to dedicated readers if measured parsing/coverage stalls correlate with remaining backpressure, or polling cannot pass concurrent fixtures without unacceptable empty polling. Stop either patch on capture or lifecycle regression. Treat nonreproducing baseline, changed executable bytes or unavailable raw observations as inconclusive evidence—not successful repair.

### Questions B must settle

- **RECOMMENDATION:** Where do write ends and job handles close on normal exit, timeout, failed start and destruction?
- **RECOMMENDATION:** Can progress aggregate across all implicit drains without changing buffer consumption?
- **RECOMMENDATION:** Which shared callers depend on current blocking, move or wait behavior?
- **RECOMMENDATION:** Where can matched raw capture/status observation occur before code-99 classification?
- **RECOMMENDATION:** Can focused target build through supported script without repairing large target?
- **RECOMMENDATION:** Which exact metadata checks permit isolated unchanged-executable replay without cache deletion or compilation?
- **RECOMMENDATION:** How large are real coordinator service gaps during completion handling, and does unified loop need same scheduling patch?
