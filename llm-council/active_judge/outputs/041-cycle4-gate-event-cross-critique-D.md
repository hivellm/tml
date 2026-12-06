**RECOMMENDATION:** Keep both historical terminations unresolved and gate unchanged. Prefer preserved binaries through actual runner, if B can verify cache reuse and raw capture without rebuilding; use surrogate only as explicitly limited fallback.

**HYPOTHESIS:** Runner-associated delay, watchdog protocol failure, and generated-program sensitivity remain live alternatives. E excludes alternatives without supporting evidence; A also turns non-reproduction into refutation too readily.

## Corrections to shared evidence

**FACT — file 18, §§3.3, 5:** Historical exit status 99 is inferred from runner-generated text, not directly retained. Runtime watchdog attribution is strongly consistent with inspected reporting code, but historical watchdog stderr and termination call were not captured. A’s and E’s opening claims overstate observation.

**FACT — file 18, §§2, 6:** Retained intern executable came from failed repeat 3. Retained msgpack executable came from added fast-path run, not failed repaired-D batch. A’s “same binaries” premise does not hold for historical msgpack event.

**FACT — file 18, §§1.2, 2:** Msgpack watchdog-like event occurred in repaired-D batch. Isolated runner repeats reproduced heap corruption, not watchdog termination. A’s claim that msgpack watchdog event occurred during isolated repeat contradicts dossier.

**FACT — file 18, §§2, 4:** Recorded whole-program msgpack runs produced 39–41 `INVALID FREE` warnings. Dossier does not assign all those warnings to file 0 or historical failed run. A and E cannot use that count as measured historical file-0 output volume.

**FACT — file 18, §§3.1–3.3:** Runner duration spans launch-call return through exit detection. JSON timing spans file entry, while watchdog operates around individual test functions. Watchdog timed wait begins after consuming start event, not necessarily when test thread arms.

**RECOMMENDATION:** Keep process lifetime, file duration, armed interval, and watchdog wait interval separate. Slow startup before arming and late parent observation after exit cannot themselves explain expiration inside watchdog wait.

**FACT — file 18, header, §§5–6:** Compared runner/runtime sources match, but repair changes code generation. Reference intern executable was not retained; reference frequency was not measured.

**RECOMMENDATION:** Reject E’s repair exoneration. Fast direct execution does not exclude context-sensitive generated-code behavior. F’s “neither is enum-repair evidence” should mean “neither establishes repair causation,” not “repair sensitivity excluded.”

## E’s event-protocol exclusion fails

**FACT — file 18, §3.1:** Quoted code reuses start/done event handles across invocations. Test thread signals start, executes function, then signals done; watchdog consumes start and waits for done. Quoted code contains no invocation acknowledgment or generation matching. Watchdog does not check `g_wd_armed` before termination.

**HYPOTHESIS — conditional protocol counterexample:** Under coalescing binary-event semantics invoked by E, this schedule permits timeout after completed functions:

1. The watchdog consumes the first invocation’s start signal, then pauses before waiting for done.
2. The test thread completes that invocation and signals done.
3. The test thread starts and completes the next invocation. Its start signal remains pending; its done signal coalesces with the pending done signal.
4. The watchdog resumes and consumes the pending done signal.
5. The watchdog consumes the pending start signal, then waits for a done signal that has already coalesced and been consumed.
6. If the process remains alive without another done signal, that wait can expire despite both invocations having completed.

**EXTERNAL (unverified):** Whether actual Windows event operations permit precisely this pending-signal behavior requires B to verify relevant event semantics and actual call results. This is conditional reasoning, not measured Windows behavior or historical reproduction.

**RECOMMENDATION:** Reject E’s assertion that coalescing can only strand watchdog on start wait. Its own event model admits different outcome. Keep protocol defect as hypothesis, not diagnosis: process survival through unmatched wait and corresponding historical schedule remain unmeasured.

**FACT — file 18, §3.1:** Fatal branch prints and flushes before `TerminateProcess`.

**HYPOTHESIS:** Output blockage can therefore delay termination itself, not merely test completion. Exit-observation time and final printed arm timestamp cannot alone identify when timeout occurred.

## Strongest objection to each experiment family

### Preserved-binary direct versus actual runner or surrogate

**RECOMMENDATION:** Strongest objection: surrogate changes several factors together while omitting actual compiler parent, build history, and coordinator workload. It tests surrogate sufficiency, not historical runner causation. “Runner-faithful” in D and F must not imply demonstrated equivalence.

**FACT — file 18, §2:** Existing direct stress already produced no intern or msgpack exit-99 events. Additional direct-only runs mainly validate capture and current artifact behavior; they do not fill missing actual-runner cell.

**RECOMMENDATION:** Prefer C’s reuse of production launch/drain/accounting code over copied implementation if feasible without substantial diagnostic work. Do not spend most bounded session building surrogate. Report any diagnostic launch-only entry point as different from normal test/build path, justified solely by holding child bytes fixed.

**RECOMMENDATION:** Runner-only termination gives discriminator, not proof of faulty runner. Direct termination disproves strict runner necessity for that new event, but does not distinguish program defect, shared watchdog defect, or shared environmental trigger.

### Cached actual runner

**RECOMMENDATION:** E’s cached-runner experiment is cheapest promising option, conditional on verification. Strongest objection: removing `--no-cache` does not establish that actual runner executes retained executable. Cache lookup, substitution, rebuilding, or execution skipping would invalidate intended comparison.

**FACT — file 18, §6:** Existing logging flags are listed, but their retention behavior was not inspected.

**RECOMMENDATION:** B must inspect cache and logging behavior, verify actual child path and arguments, and establish unchanged executable hash across launch. Existing hash alone does not prove which executable ran.

**RECOMMENDATION:** Verified termination of reused binary rejects fresh rebuild as necessary for that new event. No termination leaves historical freshness hypothesis unresolved. Do not carry E’s proposed rate bounds forward without justified sampling assumptions.

### Artificial delayed pipe draining

**RECOMMENDATION:** Strongest objection: deliberately withholding reads establishes artificial sufficiency at best. It does not show historical runner withheld reads, pipe filled, or blockage overlapped relevant watchdog interval.

**FACT — file 18, §3.2:** Dispatcher flushes after file-level JSON events. Those events do not expose individual function arming.

**HYPOTHESIS:** Delaying both streams can stall execution outside armed interval; delaying stderr alone can affect different code. A’s stderr-only treatment and E’s both-stream treatment are different experiments.

**RECOMMENDATION:** Capture actual read-service gaps, output volume, and blocked-write location before attributing pipe mechanism. Aggregate stderr byte count cannot locate output within file or armed interval, especially when streams were captured independently.

**RECOMMENDATION:** Negative delayed-drain result means “not reproduced under this treatment,” not “pipe hypothesis refuted.” Positive result means “artificial treatment can produce termination” unless causal trace identifies output blockage. Reject A’s and E’s automatic escalation to concurrent rebuild or added load after negative result.

### Watchdog and raw-output instrumentation

**RECOMMENDATION:** Strongest objection: instrumentation changes timing and child bytes; stderr logging also perturbs suspected blocking channel. A’s arm timestamp plus current test index cannot establish correct event association or distinguish scheduling from execution.

**RECOMMENDATION:** Prefer existing raw capture first. If instrumentation becomes necessary, separate parent raw-output preservation from runtime tracing. Runtime trace needs invocation identity, arm, function completion/cancellation, start consumption, done-wait entry/result, and fatal branch. Diagnostic identifiers must not alter synchronization.

**RECOMMENDATION:** Prefer bounded records outside tested stdout/stderr pipes if B verifies feasible collection. Treat tracing loss explicitly. F’s requirement for printed timeout and terminate records is useful positive evidence, but missing records cannot exclude watchdog unless trace completeness is established.

**RECOMMENDATION:** Reject F’s corruption-before-timeout threshold as causal attribution. Ordering supports investigation; explaining termination requires showing fault handling, damaged state, or cancellation behavior caused relevant delay or protocol failure.

**RECOMMENDATION:** Reject E’s process-wide CPU-versus-lifetime discriminator as decisive. It does not isolate test-thread armed interval. Scanner access overlapping process lifetime likewise does not establish scanner-induced armed delay.

## Cheapest bounded protocol for B’s feasibility review

**RECOMMENDATION:** Review feasibility only now. Do not execute proposal scripts. Final counts and predictions remain deferred as requested.

1. **RECOMMENDATION:** Inspect existing cache selection, actual launch path, logging retention, and scratch capture tools. Check whether actual runner can execute retained binaries while preserving raw child status and streams without compilation or cache replacement.
2. **RECOMMENDATION:** Plan a minimal manifest containing selected compiler/program hashes, relative paths, arguments, launch mode, working-directory relation, and necessary sanitized configuration. Put all scratch tools and artifacts under `.sandbox/`. Do not capture full environment, unrestricted working-tree diffs, personal paths, or `.env` contents.
3. **RECOMMENDATION:** If verified cached execution exists, propose alternating matched direct and actual-runner launches, using unchanged binaries and matched necessary configuration. Capture raw streams/status, child identity, process boundaries, parsed file events, and retry identity. Keep original whole-program execution separate from runner retries.
4. **RECOMMENDATION:** If cached reuse or raw capture cannot be verified cheaply, stop with precise missing capability. Propose smallest separate diagnostic capture change rather than substitute silent rebuilding or large surrogate implementation.
5. **RECOMMENDATION:** Reserve artificial draining and watchdog tracing for follow-up chosen from captured evidence. Keep total approved experiment within owner’s hour-scale cap, including setup. Build compiler changes only through `scripts\build.bat`; leave `compiler-tml/` frozen.

**RECOMMENDATION:** No branch switching, repository copies, destructive git operations, timeout changes, runner fixes, library repairs, enum edits, repair commits, or pushes. Diagnostic deadline must be recorded as diagnostic abort, never watchdog outcome or pass.

## Classification and preserved dissent

**RECOMMENDATION:** Use explicit evidence ladder:

- **Not reproduced:** Planned bounded comparison shows no matching termination. Historical events remain unresolved.
- **Termination reproduced; mechanism unresolved:** Raw status and output establish new event, but no causal interval is identified.
- **New termination explained:** Trace links termination to watchdog branch and demonstrates mechanism—wrong invocation association, unfinished invocation across timed wait, or blocked output/fault handling causing that interval.
- **Historical event explained:** New mechanism also has credible bridge to historical artifact and conditions, with competing explanations addressed. Retained intern supports stronger identity bridge than retained msgpack. Otherwise report “reproduced analogue explained; historical attribution unresolved.”

**RECOMMENDATION:** Preserve C/D’s uncertainty discipline, but prefer verified cached actual runner over mandatory new harness. Preserve A/E’s pipe and freshness hypotheses as testable alternatives; reject their exclusions and negative-result rules. Preserve F’s watchdog-race alternative while rejecting corruption chronology as sufficient attribution.

**RECOMMENDATION:** Change priority toward protocol defect if trace shows expiry after corresponding invocation completed; toward output handling if blocked write spans relevant interval; toward generated-program sensitivity if matched launch conditions expose artifact-dependent failure. None of those outcomes alone changes gate or retrospectively measures missing historical evidence.
