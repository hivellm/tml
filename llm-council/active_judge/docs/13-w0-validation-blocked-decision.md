# Cycle 6: W0 validation blocked

## Decision

**Recommendation adopted:** Close Cycle 6 as incomplete validation. Retain W0 as measured drain-repair candidate, uncommitted and not production-approved. Do not mark runner task validated. Stop stages B2, C and D under current authorization; do not remove experimental switches or trace as if acceptance had passed.

**Fact:** Shared outcome-accounting defects violate locked false-pass gate. They do not establish a regression caused by W0. No acceptance threshold changes; no classification repair authorized by this cycle.

## Evidence

**Fact — measurement:** `llm-council/bench/2026-12-06-cycle6-b1-results.md`, request 061, records nine valid runs across O, old and W0. Every arm falsely passes `g217_exit3`, `retry_exit3` and `silent_exit0`. Every arm classes `unresolved_exit3` as the expected crash. No W0-only mismatch appears.

**Fact — measurement:** Same source and `docs/analysis/general-review-2026-12/25-found-in-the-blocker-measurement-2026-12-06.md` record G-221: report `exit_code` remains 0 even for crash. G-217 and G-220 are reproduced through real runner, not merely inferred from source.

**Fact — limits:** Byte counts and FNV diagnostics do not establish exact full capture. Concurrent live-program validation, warning-free burst replacement and cleaned production patch validation remain unfinished.

**Fact — prediction scores:** B1 prediction outcomes are recorded in request 061 results. Recorded positive B1 predictions held; predicted W0-only mismatch was absent. B2 predictions remain unscored because B2 was not run.

**Fact — prior evidence:** `11-runner-drain-decision.md` retains W0 on Cycle 5 measurements. Current shared blockers do not erase that evidence or clear its limits.

**Fact — calibrated judgment:** Jev response at step 124 assigns `close_incomplete` probability 0.82 versus `continue_b2_only` 0.18; acceptance blocked 0.97; W0 regression demonstrated 0.02; retention supported 0.91. These are judgments, not measured failure rates.

## Dissent

**Recommendation — A, C, F:** Separate bounded B2 producer smoke remains useful despite shared blocker. **Recommendation — D:** B2 may proceed after shared blocker is established. These positions preserve useful independent producer work, not production acceptance.

**Recommendation — B:** Stop B2/C/D under current authorization. Adopt this narrower stopping point, supported by Jev. Producer-only progress cannot satisfy failed outcome gate; expanding into classification repair requires separately bounded scope.

## Risks

**Fact:** Existing runner can report false passes independently of drain rule. Missing result is never accepted as pass.

**Hypothesis:** Local outcome-accounting repair may unblock validation, but repair boundary and interactions with retries require code review and matched tests.

**Recommendation:** Accept delay in burst and concurrency validation rather than weaken gate or merge unrelated fixes. Preserve W0 candidate and artifacts without treating experimental build as finished production patch.

**Fact:** Historical gate events, H12, enum acceptance and handle defect G-210 remain unresolved. No pass after caught heap corruption clears any gate.

## What would change this decision

**Recommendation:** Require bounded outcome-accounting repair, tested against unchanged baseline on same machine and same fixture inputs, with explicit expected file outcomes and process/report status. Establish missing-result and abnormal-exit behavior without hiding crashes behind earlier result records or retries.

**Recommendation:** After blocker clears, resume original W0 validation: warning-free burst regression, exact stream oracle, confirmed simultaneous live programs, old-versus-W0 comparison, then switch/trace removal and verification. Existing gates remain binding.

## Next step

**Recommendation:** Next cycle chooses and tests smallest reversible repair for measured outcome-accounting blockers G-217, G-220 and G-221. Independent proposals precede B's implementation reading; lock baseline, metrics, thresholds and predictions before execution. If repair cannot fit bounded scope, record exact missing decision and stop.

**Recommendation:** Keep enum and runner patches uncommitted. No enum edit, library repair, warning suppression, limit change, watchdog redesign, handle repair, commit or push. Preserve repository constraints and one-build-tree discipline.