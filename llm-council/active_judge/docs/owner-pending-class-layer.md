## Decision

**Recommendation — owner pending:** Retain class layer provisionally. Do not authorize freezing, lowering or removing it from current evidence. Decide intended class workload before committing to architectural work. This recommendation changes no language semantics.

## Evidence

**Fact — carried decision:** July D2 left freezing or lowering C#-style class layer unresolved. Source: `docs/analysis/language-deep-review/09-consolidated-priorities.md`, as recorded in `00-compiled.md`.

**Fact — code review:** B found duplicated layout authority and per-file AST/MIR dispatch. Source: `llm-council/active_judge/queue/011-reply.md`; council review recorded in `00-compiled.md` and `owner-pending-semantic-spine.md`.

**Hypothesis:** Separate layout authorities could disagree on relevant programs. Neither duplication alone nor historical dossier claims establish observed miscompilation, class-layer cost, or benefit from removal.

**Recommendation:** Use trace-first architecture recommendation before selecting class lowering. Jev selected `retain_pending_workload` after independent proposals, cross-critique and B review; this is judgment, not measurement.

## Dissent

**Recommendation — A and E:** Favor class restrictions rather than provisional unrestricted retention.

**Recommendation — C, D and B:** Oppose automatic restrictions without workload and code evidence.

**Recommendation — F:** Preserve concern about shared semantic authority while accepting trace-first sequencing. Sources: proposal and critique outputs `009-premise-*`, `010-premise-*`, and B review.

## Risks

**Hypothesis:** Provisional retention may preserve complexity and inconsistent behavior. Restriction or lowering may break useful programs without fixing underlying layout authority. Current evidence does not quantify either risk.

## What would change this decision

**Recommendation:** Reconsider after representative class workloads, confirmed generator routes, and reproducible failures establish what must remain supported and where semantics diverge. Costed lowering proposal must explain compatibility and test coverage before owner approval.

## Next step

**Recommendation:** Owner chooses intended class support scope. Council may gather bounded layout evidence without freezing classes or starting migration. No subsystem deletion, freeze or multi-week rewrite authorized.