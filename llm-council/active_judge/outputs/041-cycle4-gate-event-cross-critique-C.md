**RECOMMENDATION:** Keep both historical terminations unresolved, and prefer preserved-binary observation through actual runner before building surrogate or changing runtime instrumentation. **HYPOTHESIS:** Runner-associated conditions remain plausible, but neither watchdog protocol faults nor repair sensitivity have been excluded.

### Evidence corrections

**FACT — file 18, §§3.3, 5:** Historical exit code 99 is inferred from runner-generated timeout text, not retained raw status. File 18’s opening summary overstates certainty relative to its evidence section; A and E repeat that overstatement.

**FACT — file 18, §§3.1, 3.3:** Displayed 10000 ms comes from runner’s option, whereas ordinary test functions receive 100 ms. Runtime code identifies watchdog termination as its only process-termination call using code 99. This supports historical inference without converting it into direct observation.

**FACT — file 18, §§1.1, 2:** Retained intern executable came from failing repeat. Direct evidence includes executions of retained file and copies, not separate reproduction of every historically failing executable.

**FACT — file 18, §§1.2, 2, 6:** Retained msgpack executable came from added fast-path run, not repaired-D termination. A, E, and any shared-binary framing must distinguish those identities. Retained msgpack can test mechanisms, but cannot establish byte-identical reproduction of original event.

**FACT — file 18, §1.2:** Msgpack timeout occurred in repaired-D batch; isolated repeats and added run showed corruption without timeout. A’s claim that timeout recurred in isolated msgpack repeats is false.

**FACT — file 18, §§2, 5:** Warning counts came from retained direct executions, not original failing batch. Historical warning volume, ordering, and active function remain unknown.

**FACT — file 18, §§3.1–3.3:** Program lifetime, runner launch-to-exit-observation duration, file duration, watchdog armed interval, and watchdog timed wait have different boundaries. Dispatcher events identify files, not individual test-function invocations.

**RECOMMENDATION:** Reject explanations based solely on long process lifetime. Delay before arming or after process exit cannot itself explain expiry during watchdog wait. E’s process CPU-versus-lifetime comparison cannot locate delay inside implicated interval.

**FACT — file 18, §§5–6 and introductory source comparison:** Reference executable was not retained; reference rate was not measured; repair changes generated-code production while runner/runtime sources remain unchanged.

**RECOMMENDATION:** Reject E’s exclusion of enum-repair sensitivity and F’s categorical “Neither is enum-repair evidence.” Current observations neither establish repair causation nor exonerate generated code. Fast direct executions do not exclude condition-dependent generated-code faults.

### E’s event-protocol exclusion does not follow

**FACT — file 18, §3.1:** Main thread signals shared start event, executes function, then signals shared done event. Watchdog consumes start and done separately. Quoted code contains no acknowledgment preventing main thread from starting another invocation before watchdog finishes prior cycle, and timeout branch does not check `g_wd_armed`.

**EXTERNAL (unverified):** Auto-reset event signals can coalesce rather than queue independently. B must confirm relevant event semantics from locally available API documentation or narrowly scoped event test before treating following schedule as demonstrated Windows behavior.

**HYPOTHESIS:** Under coalescing semantics invoked by E itself, this schedule contradicts E’s assertion that lost completion can only strand watchdog on start event:

- Watchdog consumes invocation A’s start, then pauses before consuming completion.
- Main thread finishes A, signals done, starts B, finishes B, and signals done again.
- Completion signals coalesce while B’s start remains pending.
- Watchdog consumes completion, loops, consumes B’s start, then waits for completion already consumed.
- Without another completion signal, watchdog can reach timeout although B has finished.

**RECOMMENDATION:** Treat this as protocol counterexample candidate, not historical diagnosis. B must inspect surrounding code for omitted synchronization or exit behavior and confirm whether relevant execution can remain alive through resulting wait. No assumption about unusual Windows scheduling is needed to identify missing invocation association.

**RECOMMENDATION:** Preserve D/C/F’s protocol-race alternative. Reject E’s exclusion and A’s weak dismissal: recognizing that an already-signaled done event returns promptly does not address completion coalescence across invocations.

### Strongest objection to each experiment family

#### Preserved-binary direct versus actual runner or surrogate

**RECOMMENDATION:** Prefer C’s reuse of existing runner execution code over A/D/F’s freshly written runner mimic when feasibility and cost permit.

**HYPOTHESIS:** Strongest objection is fidelity. Surrogate changes parent process, orchestration, launch implementation, and possibly pipe behavior while claiming to isolate runner mechanics. Positive result establishes sufficiency of surrogate conditions; negative result leaves actual runner behavior untested.

**FACT — file 18, §2.1:** Existing direct-versus-runner comparison already changes multiple conditions together.

**RECOMMENDATION:** Match executable bytes, arguments, working directory, necessary launch configuration, and output capture. Explicitly report that retained-program entry bypasses ordinary build/cache selection. Justification is isolation of execution behavior, not equivalence to full gate or user-program build path.

**RECOMMENDATION:** Do not interpret direct termination as proof of test defect or runner-arm termination as proof of runner defect. Shared runtime fault can be exposed by either launch path. Preserve first discordant result, but do not close attribution from isolated discordance.

#### Cached actual runner

**RECOMMENDATION:** E’s cached-runner proposal deserves feasibility priority because it could exercise existing runner without surrogate or rebuild.

**HYPOTHESIS:** Strongest objection is artifact selection. Omitting `--no-cache` does not establish that retained historical executable is selected, unchanged, and executed rather than rebuilt, substituted, or skipped through cached results.

**FACT — file 18, §6:** Relevant options exist, but attachment does not establish cached execution behavior or retained-program launch support.

**RECOMMENDATION:** B must inspect cache selection and logging first, then verify selected path, complete hash before and after, and actual child launch. If ordinary cached invocation cannot guarantee preserved bytes without overwriting evidence, do not use it for same-binary comparison.

**RECOMMENDATION:** A captured termination of verified reused executable would defeat fresh construction as necessary condition for that new event. Non-reproduction would not establish fresh construction as necessary historically.

#### Artificial delayed pipe draining

**HYPOTHESIS:** Strongest objection is intervention mismatch. Deliberately withholding drainage can create condition never present in failing batch, and whole-program output volume does not establish blocked write during armed invocation.

**FACT — file 18, §§3.1–3.2:** Watchdog prints and flushes output before calling `TerminateProcess`; dispatcher also flushes around file events.

**HYPOTHESIS:** Delayed drainage could obstruct watchdog’s own reporting or termination progress, not only test-thread progress. Eventual exit status and elapsed time alone cannot distinguish those cases.

**RECOMMENDATION:** Treat delayed-drain experiment as optional sufficiency test after measuring retained output and reviewing placement of writes. Positive result warrants “artificial drainage withholding reproduced termination,” not “historical pipe stall explained.”

**RECOMMENDATION:** Reject A/E’s claims that bounded negative delayed-drain results refute pipe hypothesis. They test specified withholding pattern with retained executable, not all historical output timing and runner-service conditions. Do not add load automatically after negative result.

#### Watchdog and raw-output instrumentation

**RECOMMENDATION:** Separate parent-side raw-output preservation from child-side watchdog tracing. Existing capture facilities are cheaper and perturb child less than rebuilding runtime.

**HYPOTHESIS:** Strongest objection is observer effect and evidence transport. Prints alter timing and pipe pressure; reconstructed test executables lose preserved-binary identity. Missing trace line may mean loss or blocked emission rather than missing control-flow event.

**RECOMMENDATION:** Reject A’s claim that arm-time print alone distinguishes genuine slow test from event misuse. Trace needs invocation identity, signal/wait ordering, completion/cancellation, sampled timeout, and termination site. Timestamp after arm does not establish correct association.

**RECOMMENDATION:** Reject F’s corruption-report-before-timeout criterion as causal attribution. Ordering supports temporal involvement, not proof that handling corruption consumed timeout interval.

**RECOMMENDATION:** If child instrumentation becomes necessary, use bounded records outside implicated stdout/stderr path where feasible. Diagnostic invocation IDs must observe protocol, not repair it. Instrumentation disappearance leaves original event unresolved.

### Cheapest bounded protocol for B’s feasibility review

**RECOMMENDATION:** This is protocol selection, not execution authorization or independent prediction. Do not inherit proposal hit-rate predictions or invent replacement predictions now.

1. **RECOMMENDATION:** Review existing scratch tools, cache execution, and `--verbose`/`--log` behavior without executing experiments. Determine whether existing compiler can launch preserved programs through actual runner while retaining raw streams, status, and pre-retry accounting.
2. **RECOMMENDATION:** Design project-local evidence storage only under `.sandbox/`. Record complete hashes for selected compiler and programs, source identity, necessary sanitized configuration, exact commands, and intentional path differences. Do not collect full environment, unrestricted diffs, personal paths, or `.env` contents.
3. **RECOMMENDATION:** Prefer verified cached actual-runner path if it preserves executable identity. Otherwise assess narrow retained-program entry using existing runner code. Use surrogate only if actual-runner route cannot fit bounded budget, and label limitation prominently.
4. **RECOMMENDATION:** Propose alternating direct and selected runner-path launches with unchanged bytes and matched necessary configuration. Capture raw streams separately, raw exit status, monotonic launch/read/exit-observation times, file events, and missing outcomes. Keep initial process separate from per-file retries.
5. **RECOMMENDATION:** Stop at agreed sample or wall budget. Harness-forced termination must be labeled diagnostic abort. If reproduction appears, preserve evidence before choosing attribution work. If none appears, report “not reproduced under stated conditions.”
6. **RECOMMENDATION:** Escalate only when evidence warrants it: first existing capture, then narrow parent instrumentation, then child protocol tracing. Any compiler build must use `scripts\build.bat`; runtime instrumentation must remain separate from repair and preserved-binary results.

**RECOMMENDATION:** Discard supplied scripts where they violate current constraints. C/D’s output folders are outside `.sandbox/`; C’s broad configuration capture and D’s full environment/diff dump are unsuitable. A’s diagnostic branch requirement conflicts with prohibition on branch switching. No preserved executable may be overwritten by diagnostic rebuild.

### Classification, dissent, and evidence changing position

**RECOMMENDATION:** Current labels should remain: intern is unexplained historical termination consistent with watchdog exit; msgpack has independently established memory fault plus unexplained historical termination. Msgpack’s memory finding is G-203 as reproduced in file 18, §§2, 4. Gate remains unchanged.

**RECOMMENDATION:** Distinguish “watchdog termination observed” from “mechanism explained.” Captured termination site establishes former. Latter requires invocation-linked evidence demonstrating blocked output, delayed execution, misassociated completion, or implicated fault handling, with matching process accounting.

**RECOMMENDATION:** Even explained new reproduction should not be called definitive historical attribution when original raw evidence or executable identity is missing. Report precisely which historical features match and which cannot be recovered.

**HYPOTHESIS:** Protocol defect, output stall, and delayed execution remain live alternatives. Trace showing completed invocation followed by wrongly associated timeout would favor protocol defect; observed blocked write spanning implicated wait with corresponding runner drainage gap would favor pipe mechanism; matched generated-code evidence could restore repair sensitivity as leading concern.

**RECOMMENDATION:** Preserve dissent from A/E: environmental sufficiency is plausible, not established; non-reproduction is not refutation; scanner activity near executable is not causal proof. B should return feasibility, fidelity limits, and bounded cost before council supplies final predictions.
