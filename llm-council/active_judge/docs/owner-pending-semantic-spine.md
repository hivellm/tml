## Decision

**Recommendation — owner pending:** Choose trace-first sequencing before committing to MIR unification or permanent AST consolidation. Keep current execution paths while gathering evidence. Neither migration nor subsystem retirement authorized.

Owner decision: whether to fund a long-term semantic-spine migration after bounded correctness probes identify concrete divergence and migration prerequisites.

## Evidence

**Fact — source: compiled state, G-020; December execution-path dossier:** User builds and nearly all test files use AST code generation. MIR cannot currently express library code. Historical migration size is a documented estimate, not measured delivery cost.

**Fact — source: voice B review, `queue/011-reply.md`:** Dispatch can vary per file; layout authority is duplicated. HIR MIR builder is excluded from CMake. Merely selecting MIR in a plan does not establish an executable replacement path.

**Hypothesis:** Separate semantic and layout authorities can diverge. Duplication alone does not prove incorrect native layout or wrong output.

**Fact — source: recorded Jev judgment following premise critique:** Trace-first was selected among architecture recommendations. This supports sequencing, not technical proof of soundness.

## Dissent

**Recommendation — F:** Preserve shared-authority concern as architectural debt even when tracing comes first. A passing narrow probe must not erase that concern.

**Recommendation — council synthesis:** Long-term consolidation remains open. Current AST coverage establishes practical dependence, not superiority as final architecture. MIR's existence establishes neither completeness nor readiness.

## Risks

**Hypothesis:** Trace-first can become indefinite delay if probes lack explicit scope and exit conditions. Conversely, immediate migration can consume substantial work while weakening coverage of code generation used by user programs.

**Recommendation:** Do not infer cross-generator acceptance from a suite result without recording actual dispatch.

## What would change this decision

**Recommendation:** Reconsider sequencing after reproducible semantic or layout divergence, verified shared-authority repair opportunities, or an executable migration slice with library coverage and matched native-output checks. Passing probes narrow only tested risks.

## Next step

**Recommendation:** Next cycle defines a bounded layout/semantic probe against current compiler, with actual generator identification, same-machine controls, independent predictions, metrics and decision thresholds recorded before execution. Keep parser regression registration debt visible. Owner receives long-term architecture choice separately; probe does not authorize migration.
