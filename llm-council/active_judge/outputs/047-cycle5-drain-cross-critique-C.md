**RECOMMENDATION:** Start with bounded, activity-aware polling, without F’s forced sleep after active-pass cap. **HYPOTHESIS:** This offers smaller first patch, but dedicated readers become preferred if coordinator parsing stalls still cause consequential capture gaps. **RECOMMENDATION:** Set final protocol and numerical predictions after B’s feasibility review, not from current proposals.

### Strongest objections

**FACT — file 20, §3:** Coordinator performs capture, completed-result parsing and coverage work on one thread; result handling stops pipe service for other children.

**HYPOTHESIS:** This is strongest objection to polling. Fair visits and larger drain budgets cannot service pipes while coordinator handles results. Output arriving immediately after idle pass also remains exposed to existing sleep. Polling therefore has structural latency limits, not merely poorly chosen constants.

**RECOMMENDATION:** C and D have strongest first-patch scope. Their preference must remain conditional on measured service gaps, not presumed sufficiency of removing sleep after activity.

**FACT — file 20, §§2,4:** Current completion waits for pipe EOF, which requires all writer handles to close; job object terminates its processes when closed.

**HYPOTHESIS:** Strongest objection to dedicated readers is lifecycle coupling. Joining readers after direct-child exit can wait for descendants; closing job first can terminate writers and change captured output. Thread creation, partial startup failure, cancellation, buffer transfer and destruction add obligations absent from experimental reader comparison.

**RECOMMENDATION:** Reject A’s “bounded join” and “capture-incomplete” escape as preservation claims. Existing EOF path provides no attachment-backed point at which such deadline would expire. Earlier job closure or newly truncated capture would introduce lifecycle policy.

### F’s active-pass cap

**FACT — proposal F, “Preferred repair”:** F proposes four immediate active passes followed by existing sleep or yield/sleep policy.

**HYPOTHESIS:** Forced sleep during recurring output can recreate recurring backpressure. Bounded service per pipe and process already prevents one writer monopolizing coordinator; active-pass cap addresses different concern and can undo prompt service.

**RECOMMENDATION:** Bound each visit, serve every live child, check completion every pass, and immediately repeat after actual progress or known budget exhaustion. Retain idle sleep only after whole pass finds no work. Do not treat `yield()` and existing sleep as interchangeable guarantees.

**HYPOTHESIS:** Continuous useful copying can consume substantial CPU. That is not identical to empty busy-polling, but still needs measurement against child runtime and runner CPU. If acceptable CPU requires recurring sleeps that restore failures, prefer readers rather than tuning around incompatible goals.

### E’s overclaims and other corrections

**FACT — file 20, §6, G-208:** Slow-reader trials sometimes exceeded test limits without watchdog termination. Dedicated-reader experiment and real runner also differed in implementation, not only nominal drain rate.

**RECOMMENDATION:** Reject E’s “drain rate alone decides” and categorical “local repair removes” conclusions. Evidence supports reader-sensitive outcomes; it does not establish exclusive cause or production implementation success. Measure service latency, burst timing and result-processing pauses, not throughput alone.

**EXTERNAL (unverified):** Blocking reader threads need not spin, but thread creation, stacks, scheduling, synchronization and buffer copying are not free. Threads still share CPU and memory resources with coordinator and children. B must measure idle CPU, active CPU, startup cost and concurrent behavior before accepting E’s “cost nothing” or “no cross-program coupling” claims.

**FACT — file 20, §3:** Current loop sleeps only when no child ended. E’s shorthand that every pass sleeps omits that condition.

**RECOMMENDATION:** Reject “API unchanged, callers untouched” as behavioral evidence. Changed capture timing, blocking, memory use, destruction and resource ownership can alter callers without changing signatures.

**EXTERNAL (unverified):** A’s claim that anonymous pipes support overlapped reads is not established by use of `CreatePipe`. B must check actual Windows API support and handle creation flags before considering that alternative. It is unnecessary for first patch.

**FACT — file 20, §8:** Small standalone test targets exist; attachment does not establish an existing small `Process` test target.  
**RECOMMENDATION:** A should not assume one can merely extend such target.

### Completion, inherited writers and shutdown

**RECOMMENDATION:** First polling patch should retain existing final EOF path explicitly. Preserve trailing output and per-stream ordering without promising prompt completion for retained writers. Do not replace EOF with “pipe empty now,” direct-child exit or capture grace period.

**HYPOTHESIS:** Retained sequential final reads can still block other stream or other children. Keeping that path limits patch scope; it does not prove complete capture under every descendant-writing pattern.

**RECOMMENDATION:** Distinguish exit observation, exit-code recording, final bytes captured and EOF. Test finite inherited-writer case where descendant writes after direct child exits, then closes. Any deliberately indefinite writer requires test-harness cleanup, not production deadline change.

**EXTERNAL (unverified):** Cancellation of blocking Windows reads requires mechanism appropriate to actual read/thread ownership. Cancellation can end capture before EOF. B must verify API, races and completion behavior before reader adoption; closing handle elsewhere must not be assumed sufficient.

**RECOMMENDATION:** For readers, review normal completion, explicit `wait(timeout)`, termination, startup failure and destruction separately. On normal completion, let finite writers reach EOF under existing lifecycle policy. On existing termination paths, first establish how reads will finish or be cancelled, then join before freeing buffers and read resources. Never join while holding append mutex. Do not close job earlier solely to make join succeed.

### Shared callers and reporting

**FACT — file 20, §1:** `Process` serves pipeline, query, ordinary coordinator and unified coordinator.

**RECOMMENDATION:** Inspect every caller’s capture/wait/destruction sequence. Coordinator-local scheduling avoids changing all callers’ scheduling, but shared drain changes still alter timing and require smoke coverage. Unified loop needs explicit treatment; ordinary-loop patch does not automatically fix it.

**FACT — file 20, §4, G-207:** Coordinator discards exit code and stderr from reported code-99 result. **FACT — file 20, §6:** Existing real-runner measurements could not observe raw child exit code or stderr.

**RECOMMENDATION:** Separate three claims: `Process` captured bytes, coordinator consumed captured bytes, and report retained information. Successful capture cannot establish preserved crash diagnostics in final code-99 report. Conversely, absent stderr there does not establish capture loss.

**RECOMMENDATION:** Use same minimal, buffered observation at `Process`/coordinator boundary for both comparison arms, recording raw status and stream data without changing classification. Report watchdog text separately from measured exit code. External invocation logs alone cannot recover data coordinator discards.

### Minimum feasible regression and matched validation

**RECOMMENDATION:** B should establish one focused buildable target following existing small-target pattern, built only through `scripts\build.bat`. Use production `Process`, not duplicated pipe reader. Self-invoking test executable may provide deterministic child modes without new runtime support; prefer existing feasible TML fixture if equally reliable.

**RECOMMENDATION:** Minimum useful focused coverage comprises:
- Deterministic output exceeding measured pipe capacity on both streams, distinct trailing markers, and expected nonzero exit.
- Mixed capture calls followed by completion, repeated completion query and direct `wait(timeout)` positive control.
- Finite inherited-writer output after direct-child exit.
- Noisy child beside quiet child, checking both capture and completion.

**RECOMMENDATION:** Check full expected stream content, not merely first/last markers. Preserve order within each stream; require no total ordering between streams. This target exercises production `Process`, but not coordinator scheduling or user-program compilation. That difference is justified for capture regression only; matched real-runner evidence remains required.

**FACT — file 20, §7:** DLL-content hash mismatch deletes cached executables and clears saved results. Existing cached-failure replay rewrites metadata.

**RECOMMENDATION:** Reject A’s `--no-cache` suggestion as unverified replay solution and F’s implication that restoring old files alone survives new DLL hash. E’s recompilation fallback is valid only if resulting executable is proven byte-identical; “near” equality is insufficient.

**RECOMMENDATION:** B must verify safe replay before rebuilding:

1. Preserve selected executable files, required metadata and baseline DLL as individual files in existing permitted scratch folder. Record hashes and commands before baseline trials.
2. Confirm baseline trials use selected executable without compilation. Preserve fresh per-trial metadata as needed.
3. Before any patched runner invocation, prepare verified, narrowly scoped metadata with current compiler hash and selected unchanged fixture entries. Restore selected executable files and exclude unrelated cache entries. Disclose this experimental cache adjustment.
4. Verify executable hashes and absence of compilation for every measured trial. Stop on unexpected deletion or rebuild. Do not launch runner with stale full-cache metadata merely to trigger invalidation.
5. Restore state only while compiler is stopped, preserving unrelated work. If safe metadata preparation is unavailable, withhold matched real-runner conclusion.

**RECOMMENDATION:** Match commands, concurrency, fixtures, observation and cache preparation between arms. Include production coordinator under configured concurrency and measure result-processing pauses, not only standalone child runs. Keep work local, within existing tree and hour limit; do not repair large test target.

### Acceptance, predictions and changed choice

**RECOMMENDATION — provisional acceptance thresholds:** Require zero deterministic capture mismatches, wrong expected exit statuses or failed controlled timeout outcomes. Require zero reproduced interning watchdog endings in repaired arm, with baseline reproducing problem. Use 30 serial trials if B confirms feasibility, matching file 20, §6; include concurrency at configured maximum of eight from file 20, §2. Final CPU and service-gap limits require B review before treatment runs.

**RECOMMENDATION:** Exact real-program byte/hash equality requires demonstrated stable reference. File 20, §6 records 59,820 stderr bytes for complete interning run; that does not establish invariant warning content across trials. Use deterministic fixtures for mandatory exact equality; retain raw real-program streams and explain variation.

**HYPOTHESIS:** Polling will reduce interning watchdog endings but may retain failures during coordinator stalls. No numerical performance prediction is justified before B settles replay and instrumentation feasibility. Final numerical prediction and falsification threshold should follow that review; acceptance thresholds above are not predictions.

**RECOMMENDATION:** Switch to readers if matched polling trials retain watchdog endings correlated with service gaps, concurrency starvation, or require unacceptable idle spinning. Reject either patch for deterministic capture loss or changed lifecycle behavior. If baseline fails to reproduce or executable bytes change, classify comparison as inconclusive.

### Code questions B must settle

- **RECOMMENDATION:** Identify how activity from all implicit drains reaches coordinator without loss.
- **RECOMMENDATION:** Locate actual result-processing stalls and unified-loop integration points.
- **RECOMMENDATION:** Confirm writer inheritance, job-close timing, termination/destruction ordering and final-buffer handoff.
- **RECOMMENDATION:** Confirm smallest buildable production-`Process` target and shared-caller smoke path.
- **RECOMMENDATION:** Confirm raw status/stderr observation before code-99 reporting discards them.
- **RECOMMENDATION:** Confirm cache schema permits safe unchanged-executable replay before any invalidating runner launch.
