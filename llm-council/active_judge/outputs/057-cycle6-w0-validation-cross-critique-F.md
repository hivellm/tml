W0 lacks proof for production acceptance. Exact capture, real overlap, timeout provenance, and G-217 contract status remain separate gates. Cheapest path starts blocker probes, not full matrix.

**FACT —** Real coordinator runs measured so far had one live program only. C++ drain fixtures run concurrent children but bypass coordinator loop. `docs/analysis/general-review-2026-12/23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md`, §3.

**FACT —** Coordinator has no deadline action. `opts.timeout` is unused; only test-program-side limit mechanism can terminate child. A child that exits with status 99 proves nothing about genuine limit enforcement. Judge request, compiled-state fact 47/G-200.

**FACT —** Existing generated watchdog may provide genuine timeout evidence, if it caused termination and retained evidence identifies watchdog action. Arbitrary exit 99 does not. Judge request, G-200.

**RECOMMENDATION —** Use three oracle classes:
1. Permanent normal TML regression: exact deterministic payload bytes, order, count, final marker; separately parse variable generated events. Require raw stderr has zero warnings with tracker enabled.
2. Synthetic real-coordinator fixture: byte-for-byte raw stdout/stderr files only where child protocol makes whole streams predetermined.
3. Outcome manifest: independently states expected events, exit, timeout provenance, retries, and coordinator disposition.

**FACT —** Generated event durations vary. Existing stdout hashes vary even where stderr length stays fixed. Whole normal TML stdout cannot presently be asserted byte-identical across runs. File 23, §2.

**RECOMMENDATION —** Do not normalize logs for warning-free claim. `log::warn`, timestamp stripping, address stripping, or “normalized warnings” fail warning-free gate. Warning-free means tracker enabled and raw stderr contains no warnings.

**FACT —** `log::warn` adds time-of-day content; tracker invalid-free lines include addresses. File 23, §§1–2.

**RECOMMENDATION —** Payload-only exact checks are valid for permanent normal TML regression because generated event fields vary. They are not substitute for raw-stream oracle in synthetic controlled child. Record full raw streams in both cases; permanent checker extracts deterministic payload under parser-verified framing.

### Route A

**RECOMMENDATION —** A has strongest overall separation: permanent TML regression differs from synthetic coordinator evidence; G-217 is not called correct; exact payload differs from variable event output.

**OBJECTION —** A’s limit fixture assumes silent child “is ended by limit,” but coordinator has no deadline and `opts.timeout` is unused. This fixture is infeasible unless B proves existing generated watchdog terminates it and records watchdog provenance. Judge request, G-200.

**OBJECTION —** A’s overlap predicate using start/end timestamps remains unsound if “end” means coordinator exit detection. Exit detection is later than actual exit. Require intersecting confirmed-live intervals instead: child A launch precedes child B confirmed-live observation, and child B launch precedes child A confirmed-live observation. Add noisy-byte progress inside overlap.

**OBJECTION —** A’s `post-end stdout bytes 0` acceptance gate is too strong. Nonzero post-end bytes are capture-risk evidence, not automatic corruption if final captured raw stream equals fixture oracle. Existing code discards stdout returned by `wait`, so any such bytes need separate failure classification. File 23, §5.

**RECOMMENDATION —** Keep A’s G-217 label. Remove its assumed limit path until G-200 probe passes.

### Route C

**RECOMMENDATION —** C gives best overlap rule: confirmed-live observations, not start-to-exit-detection intervals. C also correctly separates narrow pacing preservation from full outcome correctness.

**OBJECTION —** C requests coordinator limit-enforcement action, but current coordinator has none. Replace with: inspect whether generated watchdog exists, identify its observable action, and test only that existing route. No watchdog redesign, no limit change. Judge request, G-200.

**OBJECTION —** C’s synthetic raw-stream plan may be infeasible using ordinary TML fixtures. TML lacks declared stderr API; generated event bytes may vary; controlled nonzero exit after complete events may lack language support. File 23, §2; G-217.

**RECOMMENDATION —** B must first inspect parser format, existing watchdog route, fixture selection, and whether a controlled child can enter real coordinator path. If unavailable, record exact missing capability; do not invent runtime or library repair.

### Route D

**RECOMMENDATION —** D correctly puts G-217 blocker probe before broad concurrent matrix. This is cheapest decisive probe for full “correct process outcomes” claim.

**OBJECTION —** D’s genuine-limit child again assumes coordinator limit termination. That conflicts with G-200. A never-ending child may run forever unless existing generated watchdog owns termination.

**OBJECTION —** D’s “complete-result failure” expected abnormal outcome conflicts with current code contract. Current coordinator ignores nonzero exit after complete events. G-217. It is proper expected *desired* outcome, but current observed pass must be recorded as known contract failure, not fixture mismatch attributable to W0.

**RECOMMENDATION —** Run D’s blocker only after feasibility confirms controlled nonzero-after-complete behavior. If it reproduces G-217, stop full-production claim. Continue only if judge wants narrow pacing evidence.

### Route E

**RECOMMENDATION —** E correctly demands real runner concurrency and same experimental binary arm comparison.

**OBJECTION —** E proposes `log::warn` as noisy stderr fixture, then permits normalized warning noise after tracker failure. This directly violates warning-free requirement. Raw warning output, normalized warning output, or accepted tracker defect cannot satisfy warning-free gate.

**OBJECTION —** E’s overlap proof is unsound. Duration plus sequential starts does not prove actual concurrent child liveness; duration ends at detection, not actual exit. Timestamped log lines also show writes, not continued liveness between lines.

**OBJECTION —** E’s silent hang assumes coordinator-enforced limit. No such coordinator deadline exists. Judge request, G-200.

**OBJECTION —** E says G-217 “does not block W0 acceptance.” This weakens completion claim unless judge explicitly narrows acceptance to pacing-only. Existing plan requires correct process outcomes and unchanged locked gates. `12-next-cycle-plan.md`, validation contract and completion criterion.

**RECOMMENDATION —** Reject E’s normalized-log fallback, 3-second duration inference, and production-acceptance conclusion.

### Route F

**RECOMMENDATION —** F correctly requires raw byte files, independent expected protocol, tracker-enabled warning-free fixture, and real coordinator path.

**OBJECTION —** F’s demand for original pre-W0 executable as primary baseline is wrong for instrumented A/B attribution. Original binary lacks identical diagnostics and possibly differs in unrelated experimental state. Same experimental binary, OLD arm versus W0 arm, gives instrumentation parity and only pacing-arm difference. File 23, §6.

**RECOMMENDATION —** Keep original v0.3.96 binary only as optional historical calibration. Label it “original baseline binary,” not matched causal comparison. Primary comparison: one experimental binary, OLD/W0 arm selection, same instrumentation, same fixture binaries, same commands, same environment except arm variable.

**OBJECTION —** F’s timestamp overlap condition repeats A’s defect: end timestamp is exit-detection time unless instrumentation records a confirmed-live observation. Require conservative live intervals.

**OBJECTION —** F’s silent limit fixture is infeasible absent existing watchdog evidence. Judge request, G-200.

### G-217 decision

**FACT —** Current coordinator examines abnormal exit only when result events are missing. Complete passing events followed by nonzero exit are ignored. File 23, G-217.

**RECOMMENDATION —** Unchanged G-217 cannot count as correct outcome, cannot pass independent outcome oracle, and cannot be recast as “known-good parity.”

**RECOMMENDATION —** Current completion contract requires retain candidate and explicit missing decision if G-217 reproduces. Production acceptance remains blocked because plan asks for correct process outcomes, not only unchanged pacing behavior. `12-next-cycle-plan.md`, validation contract.

**RECOMMENDATION —** Judge or owner may later authorize narrower “pacing-only production acceptance.” That requires explicit written exclusion: G-217 remains open, full correct-outcome claim is prohibited, locked gates remain unchanged, and acceptance does not imply coordinator outcome correctness. No proposal may silently obtain this narrowing through OLD/W0 parity.

### Cheapest executable validation sequence

1. **RECOMMENDATION —** B performs bounded source feasibility review. Verify: G-200 watchdog path and retained evidence; controlled nonzero-after-complete fixture route; real-coordinator synthetic-child route; parser-valid fixed events; raw-buffer dump location; confirmed-live instrumentation point; `.sandbox/` fixture selection. Stop if any required route needs runtime, library, watchdog, limit, handle, enum, or `compiler-tml/` change.

2. **RECOMMENDATION —** Build one instrumented experimental binary through `scripts\build.bat`. OLD and W0 use this same binary. Preserve original baseline binary only for optional calibration. Record fixture hashes before and after each paired run.

3. **RECOMMENDATION —** Run one permanent literal-payload TML smoke. Tracker enabled. Stop on any warning. This decides whether warning-free normal TML regression is feasible.

4. **RECOMMENDATION —** Run one G-217 blocker pair, OLD then W0, only if controlled fixture is feasible. Stop full-production acceptance if either arm passes complete-events/nonzero-exit case.

5. **RECOMMENDATION —** Run one mixed noisy/quiet real-coordinator cohort. Require confirmed-live overlap plus noisy progress during overlap. Require raw payload/oracle success. Do not start repetition matrix unless this cohort passes.

6. **RECOMMENDATION —** Run genuine-limit probe only if step 1 identified existing generated watchdog route. Require watchdog action, child termination, missing completion, and timeout classification. Never accept exit 99 alone.

7. **RECOMMENDATION —** Only after all blocker probes pass, lock forecasts and bounded repetition counts. Existing locked gates remain unchanged; new thresholds remain recommendations pending feasibility and forecast lock.

**HYPOTHESIS —** G-217 blocker will reproduce under OLD and W0 if fixture can produce complete events followed by nonzero exit. A coordinator outcome exposing abnormal termination disproves this hypothesis.

**HYPOTHESIS —** Literal-only permanent TML fixture may still trigger tracker warnings. Any raw warning disproves warning-free regression feasibility.

**HYPOTHESIS —** Real coordinator overlap may fail despite selecting several programs. No pair of intersecting confirmed-live intervals disproves concurrency coverage, though it does not prove W0 bad.

Evidence changing position: verified watchdog provenance could enable genuine-limit coverage; verified controlled child protocol could enable exact synthetic full-stream oracle; a written judge decision narrowing acceptance to pacing-only could permit narrower W0 decision after G-217, but not claim full outcome correctness.
