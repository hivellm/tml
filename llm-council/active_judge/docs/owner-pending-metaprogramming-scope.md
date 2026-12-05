## Decision

**Recommendation — owner pending:** Describe decorator/quote support as partial or unavailable for specific verified entry points. Defer commitment to completing or cutting decorator/quote and `@simd` until owner chooses required workloads. Do not treat existing syntax fragments or plans as shipped support. No deletion, freeze or multiweek implementation authorized.

Owner choice: require these features and fund bounded acceptance work; retain explicitly incomplete status; or retire them through separate owner approval. Council recommends explicitly incomplete status now.

## Evidence

**Fact — source:** B's adversarial review, `llm-council/active_judge/queue/011-reply.md`, reports missing decorator/quote parser dispatch. This establishes missing inspected entry points, not absence of every related implementation fragment.

**Fact — source:** `docs/analysis/language-deep-review/09-consolidated-priorities.md`, D3, left implement-or-cut for decorator/quote and `@simd` with owner. Historical analysis is decision context, not executable proof.

**Hypothesis:** Useful workloads could justify completing some features independently. No cycle experiment establishes their benefit, implementation cost or complete end-to-end semantics. Decorator/quote findings do not establish `@simd` behavior.

## Dissent

**Recommendation — recorded alternatives:** Proposal and critique rounds (`outputs/009-premise-owner-decisions-*.md`, `outputs/010-premise-cross-critique-*.md`) include stronger scope reduction and retaining founding goals. Neither preference becomes permission to remove or complete features. Jev selected explicit partial status with commitment deferred; this is judgment, not measurement.

## Risks

**Hypothesis:** Indefinite partial status preserves confusion and maintenance burden. Conversely, blanket removal could discard useful work without workload evidence. Grouping decorator/quote with `@simd` could conceal different readiness levels.

## What would change this decision

**Recommendation:** Owner-selected workload plus executable acceptance cases, separately identifying parser acceptance, semantic checking, lowering and native behavior for each requested feature. Record rejection behavior for unsupported syntax. Source fragments alone do not qualify.

## Next step

**Recommendation:** Claude presents scope choice to owner at cycle close. If owner requests implementation, first obtain bounded code audit and independently predicted experiment with same-machine baseline and explicit pass criteria. Continue existing native test-loop work without depending on this choice.
