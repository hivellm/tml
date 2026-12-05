## Decision

**Recommendation — owner pending:** Defer commitment to effects and capabilities. Retain them as unverified design goals only if owner wants them; do not describe current `lowlevel` handling as enforced effect or capability safety. No subsystem implementation, abandonment or freeze authorized.

Owner choice: retain deferred goal, fund scoped design after acceptance needs are known, or explicitly drop goal. Recommend deferred goal pending concrete consumer and acceptance case.

## Evidence

**Fact — code inspection:** B reports `in_lowlevel_` changes `&` and `&mut` into raw-pointer types in `compiler/src/types/checker/expr_ops.cpp:233-253`. B found no reads of `is_lowlevel` or `is_unsafe` under type checker or borrow checker, and no rejection site for calls outside `lowlevel`. Broader absence of effects/capabilities is an agent-assisted search finding, not exhaustive proof. Source: `llm-council/active_judge/queue/011-reply.md`, section 3.

**Fact — recorded critique:** Missing lexer keywords cannot establish absence of metadata, compiler-generated mechanisms or library facilities. A, E and F explicitly correct that inference in `outputs/010-premise-cross-critique-*.md`.

**Hypothesis:** Existing boundary syntax may suggest stronger enforcement than inspected checks provide. No exploit or failing boundary example measured this cycle.

## Dissent

**Recommendation — F:** Sequence effects after memory stability, with concrete consumer and acceptance example. A and E also favor deferral; no recorded voice establishes implementation priority from current evidence. Their shared deferral does not decide whether owner should retain founding goal permanently.

## Risks

**Hypothesis:** Deferral leaves intended safety boundaries unspecified. Starting implementation now could add another semantic authority before active-path ownership and layout are understood.

**Recommendation:** Treat absence claims as bounded by inspected paths. Do not infer that raw-pointer syntax alone enforces safety.

## What would change this decision

**Recommendation:** Reconsider when owner supplies required effect or capability boundary and executable positive/negative acceptance examples, or when code inspection locates existing enforcement missed by this review. Any experiment needs independent predictions, controls, metrics and thresholds before execution.

## Next step

**Recommendation:** Claude presents this separate goal decision to owner at cycle close. Continue bounded compiler validation without depending on effects implementation. No new effects experiment authorized here.
