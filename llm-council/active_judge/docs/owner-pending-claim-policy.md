# Owner pending: claim policy

## Decision

**Recommendation — owner decides:** Require implementation claims to name supported scope and current evidence. Mark unverified comparative advantages as goals or hypotheses. Replace blanket completeness claims with scoped status; do not change project goals or publish anything through this decision.

## Evidence

**Fact — `queue/011-reply.md`, README.md:10:** README claims all language features, standard library and tooling are fully implemented and test-covered.

**Fact — same review, `compiler/src/parser/parser_decl.cpp:281-286`:** Declaration dispatch has no decorator or quote case. Their lexer tokens do not establish implementation. This contradicts native user-defined decorator and quote/splice claims in `docs/specs/25-DECORATORS.md`.

**Fact — same review:** Preconditions have parser, checker and limited AST codegen support; postconditions lack enforcement in inspected codegen. Type-level `@simd` has consumers; specified function-level `@simd` has no located consumer. Status must distinguish these cases.

**Fact — same review:** Historical CI included TML tests; repository inspection does not establish whether those runs passed. Earlier blanket claims that no automated gate ever ran were wrong.

## Dissent

**Recommendation — A, C, D and F:** Do not replace unsupported claims with stale counterclaims. A requested current verification before wording changes. B supplied direct parser evidence for these specific gaps, but did not verify every historical performance counter-citation.

**Recommendation — E:** Recheck historical counter-citations. This remains useful for any future performance wording, not prerequisite to acknowledging directly verified parser gaps.

## Risks

**Hypothesis:** Broad negative wording could erase working partial features. A claim ledger could become another document loop unless tied to executable acceptance evidence.

## What would change this decision

**Recommendation:** Current, reproducible acceptance results may support stronger claims, restricted to tested features, generator, compiler identity and workload. Comparative speed or model-accuracy claims need separately preregistered comparisons.

## Next step

**Recommendation:** Claude presents policy choice to owner. After authorization, make narrow local claim corrections using verified code facts; retain designed features as explicitly designed, not implemented. No publication, benchmark campaign or external model study authorized.