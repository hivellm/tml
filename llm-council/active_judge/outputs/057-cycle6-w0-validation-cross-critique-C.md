**RECOMMENDATION —** Retain W0 as candidate until independent capture, outcome, overlap, warning-free regression, and cleaned-build gates pass. Current completion contract does not permit pacing-only production acceptance when G-217 remains demonstrated outcome failure; record missing scope decision rather than weaken gates.

## Corrections that bind every route

**FACT —** Coordinator applies no deadline, and `opts.timeout` is unused. Only limit inside test program terminates test. Source: judge’s compiled-state correction, fact 47/G-200; underlying file was not supplied.

**RECOMMENDATION —** Correct A, C, D, E, and F wherever they request coordinator limit enforcement or child that never terminates itself. Such child has no bounded termination path under stated implementation. Use existing generated watchdog unchanged, after B verifies its termination path and provenance. Arbitrary exit status 99 can test classification, but cannot establish genuine timeout detection.

**FACT —** Complete result events bypass exit-status classification in both suite and single-test paths. Reproduction remains absent from retained evidence. Source: file 23, G-217.

**RECOMMENDATION —** Keep separate verdicts for expected current behavior and correct behavior. “Both arms falsely pass” establishes unchanged defect, not successful outcome oracle. Known-defect assertion may detect behavioral changes, but must remain failed correctness requirement.

**FACT —** Literal `println` allocation/free behavior remains unmeasured. Source: file 23, §2, NOT MEASURED.

**RECOMMENDATION —** Infer nothing about allocation from literal syntax. Measure warning freedom with tracker enabled. `log::warn` emits warning output by design; removing timestamps or normalizing tracker warnings cannot make fixture warning-free.

## Strongest objection to each route

### A

**RECOMMENDATION —** Reject A’s overlap formula when “end” means exit-detection time. Child may have exited before another child starts, while coordinator detects first exit later. Shared timestamps alone do not fix this.

**RECOMMENDATION —** Reject A’s G-217 parity exception as production acceptance gate. It conflicts with unchanged correct-outcome requirement. Preserve A’s dissent that synthetic fixtures cannot replace permanent normal-path TML regression.

**RECOMMENDATION —** Do not require post-end stdout reads to contain zero bytes. Exact delivery matters; legitimate bytes captured correctly after exit detection are not failure. Separately report unexercised or lossy `wait` stdout path.

### C

**RECOMMENDATION —** Prefer C’s confirmed-live overlap proof and same-binary comparison. Strongest objection is nonexistent coordinator limit action, compounded by explicit prohibition on fixture self-timeout. That combination cannot produce bounded genuine timeout under G-200.

**RECOMMENDATION —** Treat fixture-local runtime declarations as feasibility option, not prerequisite. B must verify syntax, ABI, availability, and flushing without library or runtime edits. Stop that route if verification expands scope.

**RECOMMENDATION —** Do not begin full concurrent cohort before cheap G-217 blocker probe. C’s broader first pair spends work before resolving likely production blocker.

### D

**RECOMMENDATION —** Prefer D’s blocker-first ordering and distinction between permanent TML coverage and synthetic full-stream oracle. Strongest objection is another nonexistent runner-limit branch; replace it with unchanged generated watchdog evidence.

**RECOMMENDATION —** Extending existing C++ fixture executable is acceptable only as test-only child producer routed through real coordinator. Existing direct `Process` test invocation does not become coordinator validation merely because fixture executable changes.

**FACT —** Existing concurrent C++ fixtures bypass coordinator loop. Source: file 23, §3.

### E

**RECOMMENDATION —** Reject E’s production acceptance argument. Unchanged classification code does not establish correct outcomes, and G-217 exclusion would change current acceptance boundary.

**RECOMMENDATION —** Reject normalized logging as exact-stream oracle and `log::warn` as warning-free producer. Reject fallback that accepts tracker warnings as normalized noise. It abandons requested fixture property.

**RECOMMENDATION —** Reject overlap proof extrapolated from earlier start-pass timings and presumed child durations. Earlier measurements do not bound new concurrent launches, and coordinator-observed durations can include exit-detection delay. Log timestamps require verified clock semantics and actual marker-emission timing; captured warning prefixes alone provide no confirmed-live observation.

**RECOMMENDATION —** Reject claimed hour feasibility until B checks unchanged watchdog duration, build cost, fixture selection, and retry amplification. Reject full-suite cleanup run unless bounded cost is established.

### F

**RECOMMENDATION —** Reject original-baseline executable as sole required paired control. It changes more than pacing arm and may lack matched instrumentation. Preserve F’s useful dissent: experimental OLD must not be mislabeled historical unchanged baseline.

**RECOMMENDATION —** Reject start-to-exit-detection overlap formula and nonexistent coordinator limit action. Reject payload-marker checks as proof of complete raw-stream equality.

**RECOMMENDATION —** Keep requirement for normal TML integration coverage, but do not require synthetic adversarial child to use generated dispatcher when that prevents deterministic event bytes or controlled post-event exit. State bypass explicitly and cover integration separately.

## Resolve oracle scope

**FACT —** Generated events and logging can vary across runs; equal captured lengths have not implied equal content. Source: file 23, §2, MEASURED and INFERRED.

**RECOMMENDATION —** Use distinct evidence layers:

- **Synthetic coordinator fixtures:** Specify complete deterministic stdout and stderr bytes before execution, including fixed parser-valid events, line endings, and trailing suffixes. Export final coordinator-captured buffers verbatim and compare byte-for-byte against independent expected files. Do not normalize. Do not derive expected files from first runner capture.
- **Permanent normal TML regression:** Use fixed literal payload through ordinary generated dispatcher and normal test path, with tracker enabled. Check deterministic payload bytes, order, multiplicity, final marker, parsed events, and absence of warnings. Label this payload-and-integration coverage, not predetermined whole-stream equality.
- **Diagnostic normalization:** Use only to explain differences in variable generated fields. Never substitute normalized equality for synthetic raw-stream gate.

**RECOMMENDATION —** Compare stdout and stderr independently. Do not invent total ordering across separate pipes. Hashes identify artifacts and aid diagnosis; retain raw files for actual equality checks.

**RECOMMENDATION —** Synthetic children may bypass TML code generation and generated dispatcher to control events, bytes, and exit disposition. They must still exercise unchanged production coordinator spawn, polling, drain, parser, classification, and retry paths. Permanent TML regression covers bypassed integration; neither layer substitutes for other.

**FACT —** Coordinator appends stderr returned by `wait`, but not stdout returned there; retained post-end reads returned no bytes. Source: file 23, §5.

**RECOMMENDATION —** Gate on complete captured streams, not drain stage. Record final-drain contributions when available. Successful suffix capture does not clear unexercised `wait` stdout handling.

## Resolve genuine overlap

**RECOMMENDATION —** Require confirmed-live evidence, not launch-to-exit-detection intervals. Record successful launch and bracket existing process-state queries on shared monotonic clock. B must verify which query result guarantees child remained alive during query.

**RECOMMENDATION —** Accept pairwise proof when later child has successfully launched before earlier child’s subsequent confirmed-live query begins. Both launch identities must match retained process handles. This establishes actual overlap without treating delayed exit detection as actual exit.

**RECOMMENDATION —** For noisy/quiet claim, require confirmed-live noisy/quiet pair and output progress associated with overlapping period. An all-running snapshot assembled from stale observations is insufficient. Reuse existing liveness checks where possible; add bounded diagnostic queries only if necessary, with identical instrumentation in both arms.

**FACT —** Selection controls available programs, not exact live count; `--test-threads` controls compile workers. Source: file 23, G-216.

**RECOMMENDATION —** Report demonstrated overlap, not nominal selection count. Missing overlap makes concurrency evidence inconclusive, not capture failure or successful concurrency validation.

## Resolve G-217 acceptance boundary

**FACT —** Plan requires correct process outcomes and treats incorrect statuses as blockers; completion also permits closure with exact blocker and missing decision. Source: file 12, “Validation contract to lock before execution” and “Completion criterion”; no finding IDs supplied.

**RECOMMENDATION —** Current contract requires retained candidate plus explicit missing decision if G-217 reproduces unchanged. Narrow pacing-preservation evidence may still be useful, but cannot authorize production acceptance. Judge or owner would need explicit contract revision before pacing-only acceptance; council must not silently enact it.

**RECOMMENDATION —** Do not repair outcome classification this cycle. If verified probe instead exposes abnormal termination correctly, investigate discrepancy with G-217 source finding before declaring gate passed.

## Resolve comparison and cleanup

**RECOMMENDATION —** Use same experimental executable and identical instrumentation for primary OLD/W0 pair. B must verify OLD reproduces pre-change pacing semantics and identify common experimental changes that affect both arms. This isolates arm effect but cannot detect shared defects; independent oracle supplies correctness evidence.

**RECOMMENDATION —** Preserve original baseline executable separately. Use bounded historical-baseline check only where needed to detect shared experimental behavior changes or satisfy locked gates. Do not compare instrumented W0 CPU directly with uninstrumented original baseline and attribute difference solely to pacing.

**RECOMMENDATION —** After cleanup, compare cleaned W0 against retained experimental W0 using identical fixture binaries, inputs, commands, and external measurements. Recheck correctness and applicable locked gates. Removing tracing changes measured workload; do not demand identical trace counters or treat earlier measurements as validation of changed executable.

## Cheapest executable validation sequence

**RECOMMENDATION —** Execute nothing until B completes feasibility review and judge locks protocol, forecasts, and applicable gates. Use this ordered sequence:

1. **Inventory and bound preparation.** Record existing diff, binary identities, cached artifacts, result metadata, restoration procedure, and locked gates. Verify fixture selection under `.sandbox/`, parser protocol, controlled exit mechanism, unchanged generated watchdog, liveness-query semantics, and capture-export cost. Confirm each experiment fits hour budget before execution.
2. **Validate fixture protocol, then probe blocker.** Use minimal valid synthetic success control before complete-pass-events/nonzero-exit probe. Compare experimental OLD and W0 through real coordinator. Check raw streams, actual exit status, per-test disposition, and overall result. Start with minimal paired probe; expand to other classification path only if decision remains useful.
3. **Stop production acceptance if G-217 reproduces.** Record whether both arms fail or W0 alone fails. Request explicit decision before further candidate-retention measurements. Do not launch full matrix automatically.
4. **Validate permanent regression cheaply.** Run literal-payload normal TML fixture with tracker enabled. Any warning stops warning-free proposal. Do not suppress, normalize, or repair.
5. **Run bounded concurrent pilot only if authorized.** Use noisy and quiet deterministic synthetic children, complete and incomplete nonzero exits, and trailing suffixes. Require raw-byte oracle and confirmed-live overlap before expanding repetitions.
6. **Validate genuine timeout separately first.** Use existing generated watchdog unchanged. Retain evidence of configured limit, watchdog firing, termination, missing completion event, and coordinator timeout classification. Include mixed concurrent watchdog case only after isolated feasibility is established.
7. **Expand only within locked budget.** Lock additional repetition counts and load thresholds after feasibility review, before measured comparison. Preserve existing gates unchanged.
8. **Clean only after acceptance prerequisites pass.** Remove arm selection, tracing, raw exporters, and measurement-only dependencies. Build compiler only through `scripts\build.bat`. Run focused regression, concurrent oracle checks, and applicable locked checks against cleaned executable. Restore metadata and verify artifact identities.

## Scope, forecasts, and stop conditions

**RECOMMENDATION —** Bound production changes to W0 pacing and demonstrably required progress accounting. Bound temporary diagnostics to launch identity, confirmed-live observations, raw-buffer export, and missing outcome evidence in existing experimental sites. Avoid per-read trace expansion unless pilot exposes diagnostic need.

**RECOMMENDATION —** Keep all scratch in `.sandbox/`. Preserve unrelated work. No enum, library, runtime, handle, or watchdog repair; no limit changes, commit, push, repository copies, worktrees, or `compiler-tml/` work.

**HYPOTHESIS —** Candidate forecast: valid complete-pass/nonzero-exit probe produces at least one false successful coordinator outcome in each arm. Correct abnormal disposition in either arm falsifies prediction for that arm.

**HYPOTHESIS —** Candidate forecast: literal-only normal regression emits zero warnings with tracker enabled. Any warning falsifies prediction; allocation behavior remains unknown.

**RECOMMENDATION —** Proposed new correctness thresholds are zero raw-byte mismatches, zero warnings in permanent fixture, and zero incorrect outcomes. These are recommendations pending feasibility and forecast lock, not replacements for locked gates.

**RECOMMENDATION —** Stop on invalid fixture protocol, unbounded watchdog duration, artifact mutation, missing raw evidence, absent overlap, or preparation exceeding budget. Stop production acceptance on any incorrect outcome, including unchanged G-217. W0-only corruption or outcome regression rejects current candidate; common baseline defect preserves attribution but blocks full acceptance.

**RECOMMENDATION —** Change position only after independent oracles pass, genuine overlap and watchdog provenance are established, permanent regression stays warning-free, locked gates hold, and cleaned build reproduces required coverage. If bounded work cannot establish those conditions, close with exact blocker and missing decision rather than broaden scope.
