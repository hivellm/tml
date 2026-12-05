# Owner pending: bounded acceptance workload

## Decision

**Recommendation — owner approval pending.** Choose bounded acceptance workload and stopping condition before committing to extended stabilization. Name intended user programs, required semantics, library dependencies, generator exercised, and tolerated known failures. Do not turn this recommendation into indefinite feature freeze.

Separate this scope decision from automated-gate placement, architecture migration and project identity. No workload execution or multi-week line of work authorized here.

## Evidence

**Fact —** `queue/011-reply.md`, section 1: ordinary build, run and test share `provide_codegen_unit`, but generator selection occurs per file. Imports needing code generation, local generics and Drop-related conditions affect selection. Shared entry point does not establish shared generator coverage.

**Fact —** Same review, sections 2–3: aggregate layout has separate reconstruction sites; contracts have partial enforcement. These code observations identify candidate acceptance obligations, not measured failures of every path.

**Fact —** Parser repair remains uncommitted; full C++ test build fails on unrelated files, and repair acceptance gate remains incomplete (`queue/011-reply.md`, section 7; `queue/008-reply.md`). Passing standalone regression is not full compiler acceptance.

## Dissent

**Recommendation —** A and E favor stronger application-led stabilization restrictions. C and D oppose exclusive direction around unpriced workload. F favors stronger stabilization gating. B asks owner to name programs, suites and generators before new features. Preserve distinction between choosing acceptance evidence and freezing development.

## Risks

**Hypothesis —** Narrow workload can miss ownership, layout or library defects; broad workload can become unbounded gate. AST-only acceptance can leave MIR behavior untested. Known-failure exclusions can hide regressions unless explicit.

## What would change this decision

**Recommendation —** Revise scope when intended consumer needs missing semantics, measured execution cost exceeds available budget, or generator tracing shows claimed coverage absent. Do not infer completeness from checkbox status or test counts.

## Next step

**Recommendation —** Owner names acceptance slice and stopping condition. Meanwhile, local bounded regression work may continue without adopting feature freeze. Next-cycle plan must retain parser acceptance debt and require generator identification for any layout probe.