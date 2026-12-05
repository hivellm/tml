## Decision

**Recommendation — owner pending:** Choose required local acceptance gate and whether to restore hosted CI. Prefer executable checks over prose-only completion claims. Start with manifest-parser regression registration and explicit reporting of skipped or blocked checks; scope broader C++ build repair separately. No hosted execution, push, publication, or broad repair authorized here.

## Evidence

**Fact:** Parser repair remains uncommitted. Standalone regression passed, but full C++ test build fails on unrelated files; existing-test acceptance gate remains unrun. Automatic registration through `gtest_discover_tests(tml_manifest_tests)` remains unresolved. Sources: `queue/007-reply.md`, `queue/008-reply.md`, `queue/011-reply.md`, relative to `llm-council/active_judge/`.

**Fact:** `scripts\build.bat` defaults C++ tests off. Historical `.github/workflows/ci.yml` ran C++ tests and a `test-tml` job until commit `d105a640`; repository inspection did not establish whether those runs passed. Source: `queue/011-reply.md`, sections 1 and 4. Claim that no automated TML gate ever ran is withdrawn.

**Fact:** Compiler generator selection happens per file. Passing library-heavy AST-path tests does not establish MIR-path coverage. Source: `queue/011-reply.md`, sections 1 and 4.

## Dissent

**Recommendation:** E favors a trusted baseline marker after verified evidence. F accepts its operational value but rejects inferring absent bisectable history from absent tags. Neither tagging nor committing is authorized. C/D favor bounded executable acceptance rather than another unbounded process mandate; E warns prose rules alone will not enforce it. Sources: `outputs/010-premise-cross-critique-E.md` and `outputs/010-premise-cross-critique-F.md`.

## Risks

**Hypothesis:** Broad build-system repair could consume more effort than narrow parser regression registration. Silent skipping could make a nominally green gate misleading. Hosted execution introduces an owner-reserved machine boundary.

## What would change this decision

**Recommendation:** Reconsider scope after a reproducible local invocation discovers and runs intended tests, reports skips and failures explicitly, and records which generator each TML acceptance case exercises. Do not require unrelated suite repair to be called complete before its cost is known.

## Next step

**Recommendation:** Owner chooses required gate scope and hosting policy. Until then, preserve standalone parser evidence and blocked-gate status. A later bounded local code request may address registration, with independent predictions, baseline, acceptance thresholds and build cost recorded first; this document does not authorize execution.