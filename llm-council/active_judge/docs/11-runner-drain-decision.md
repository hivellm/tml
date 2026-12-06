# Cycle 5: bounded runner-drain decision

## Decision

**Recommendation adopted:** retain W0, sleep skipped after progress, as measured repair candidate. Close this bounded comparison; production validation remains incomplete. Keep patch uncommitted. Do not mark runner task fully validated.

**Recommendation adopted:** W2 requires revision under locked processor/polling gate; do not select it. No further W2 tuning authorized by this decision.

Contract reading R5: candidate eligibility applies independently; W0 qualifying alone permits bounded retention. R4: W2 passes genuine silent-limit detection but fails polling-cost gate, hence revise rather than reject for broken limit detection. Neither reading relaxes any threshold.

No historical gate event is closed. Enum acceptance and `phase0y` item 1.8 stay open. No commit or push authorized.

## Evidence

**Fact — sources:** `llm-council/bench/2026-12-06-cycle5-production-results.md` and `-2.md`, request 054. Matched comparison used unchanged experimental build x1, same machine and kept programs; 270 counted runner runs. Identity and no-recompilation checks held. B restored binaries of record and original `tests.json`.

**Fact:** baseline O reported time-limit endings in 21/30 runs; traced old-rule A in 15/30. Both clear locked baseline threshold. W0 and W2 each produced raw exit 0, complete outcomes and 59,820 captured stderr bytes in 60/60 interning runs. No claim that warning-bearing program is memory-safe.

**Fact:** W0 median processor cost was A +16 ms; W2 A +31 ms, against +100 ms gate. Silent polling was 1.09 times A for W0, 28 times A for W2, against 1.5 gate. W0 passes every measured candidate gate; W2 fails polling gate.

**Fact:** helper fixtures passed three times per candidate. Silent control retained raw exit 99 and time-limit classification in 10/10 runs per arm. MessagePack retained failure reporting; caught heap corruption persisted, so reported passes clear nothing.

**Fact:** proposed burst regression emits 500 runtime INVALID FREE warnings. It is not sound permanent regression coverage. Runner measurements establish captured byte counts, not exact content. Helper exact-content checks do not establish coordinator coverage.

**Fact — recorded Jev judgment, step 109:** bounded W0 retention probability 1.0; measured W0 support 0.95; production completion 0.09; historical gate clearance 0.04. W2 classification: revise 0.63, reject 0.37. These are judgments, not measured failure rates.

**Fact — forecast scoring, results part 2 section 14:** ten-event mean squared errors: F 0.062, C 0.097, E 0.098, D 0.101, A 0.120, B 0.171. All voices rated W2 eligibility at least as likely as W0; measured ordering reversed. Agreement did not establish mechanism.

## Dissent

**Fact — recorded B objection:** silent-polling gate counts W2 yields during short post-output windows; B questioned its value as processor-cost proxy. Preserve objection; gate remains binding. B alone priced W2 polling failure correctly among recorded numerical forecasts, but B's predicted W0 refill-gap failure was refuted by measured sleeps and outcomes.

**Fact — forecast disagreement:** F was closest on W0. A, C, D and E assigned high probabilities to W2 passing silent-polling gate; result contradicted them. Same-family agreement provides no substitute for measurements.

**Recommendation:** preserve stricter alternative reading of R4 as reject; practical outcome unchanged: W2 not retained. Jev's minority probability remains recorded above.

## Risks

**Fact:** every measured coordinator run launched only one program. Helper multi-child coverage is not concurrent coordinator coverage. Machine load was not instrumented. Byte equality is not content equality. Experimental arm switch and trace remain in source; restored binaries still use old rule.

**Hypothesis:** launch delays or concurrent producers could expose fairness or capture defects absent from measured single-program case.

**Fact:** H12 remains unmeasured; watchdog correctness, wrong reported timeout, stderr report omission and normal-end handle leak are not repaired here. Historical interning and MessagePack events remain unresolved under their original thresholds.

**Recommendation:** accepted risk is retaining reversible experimental code pending focused validation, not deploying proven-general repair. Do not silence warnings or repair libraries to manufacture passes.

## What would change this decision

**Recommendation:** revise or reject W0 if matched coordinator tests show missing or changed output, lost status, impaired genuine-limit detection, unfair service, or failure of locked cost gates. Treat identity failure or missing results as inconclusive, never pass.

**Recommendation:** production acceptance requires clean regression, actual simultaneous-program coordinator coverage, exact capture checks, and validation after experimental scaffolding removal. Historical gate closure needs its own locked evidence; this comparison cannot supply it retroactively.

## Next step

**Recommendation:** next bounded cycle replaces warning-dependent burst fixture with clean output producer, validates W0 against old rule through actual coordinator with simultaneous programs, then requests minimal cleanup only after gates pass. Lock same-machine inputs, metrics, thresholds and independent forecasts before execution. Each experiment stays within one hour. Preserve enum patch, library code, limits and watchdog thread; build only through `scripts\build.bat`; scratch only in `.sandbox/`; `compiler-tml/` remains frozen. Next-cycle plan records sequence and stopping rule.