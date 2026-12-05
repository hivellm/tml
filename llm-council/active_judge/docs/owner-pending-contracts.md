## Decision

**Recommendation — owner pending:** Label contracts partial. Preserve existing support; defer commitment to full contracts until owner selects required semantics and acceptance workload. Neither removal nor subsystem expansion authorized.

Owner choice: retain explicitly partial support, fund bounded completion, or reconsider contract goals. Council recommends first option pending scope.

## Evidence

**Fact — source:** `queue/011-reply.md`, sections 3–4, correcting dossier G-040. `compiler/src/parser/parser_decl.cpp:370-417` parses `pre:` and `post(r):`; `compiler/src/types/checker/core.cpp:1189-1215` checks Bool conditions. `compiler/src/codegen/llvm/decl/func.cpp:868-883` emits runtime panic for preconditions.

**Fact — source:** Same review found emission only for `is_pre`, only within `gen_func_decl`; no other contract consumers in codegen, MIR, THIR or HIR. Existing `compiler/tests/compiler/contracts/pre_condition.test.tml` contains passing cases only. Review found no repository TML line beginning with a post clause. These findings establish limited implementation and coverage, not complete contract behavior.

**Fact — source:** `docs/specs/25-DECORATORS.md:316-318` specifies `@pre`, `@post`, `@invariant`; inspected parser uses clause syntax. Specification and inspected implementation differ.

## Dissent

**Fact — recorded positions:** A, E and F's cross-critiques reject inferring absent mechanisms from absent keywords. B explicitly retracts dossier claim that contracts were never built. Voices support separate pillar decisions; no verified evidence supports blanket removal or immediate full implementation.

**Recommendation — F:** Sequence contract expansion after test trust. Preserve this sequencing concern rather than treating partial support as acceptance.

## Risks

**Hypothesis:** Accepted but unenforced postconditions can create false confidence. Existing passing tests cannot establish failure behavior or coverage across methods, generics and generator paths.

**Recommendation:** Do not advertise full contracts, static proof, or uniform enforcement. Do not silently redefine accepted syntax through this recommendation.

## What would change this decision

**Recommendation:** Owner-defined contract semantics plus executable positive and negative cases, with generator identified, could justify bounded completion. Evidence must distinguish parsing, checking and runtime enforcement, including postconditions and relevant declaration forms.

## Next step

**Recommendation:** Claude presents this choice to owner at cycle close. No contract code change requested now. Any later implementation request must define expected failure behavior, same-machine baseline, thresholds and bounded scope before execution.