# Owner pending: stable identity

## Decision

**RECOMMENDATION — owner approval pending:** Defer commitment to restoring stable IDs as a language pillar. Require concrete consumer, identity lifetime and acceptance example before choosing implementation scope. Internal compiler identity and persistent language-level identity are separate requirements; neither implies the other. No implementation, removal or goal change authorized.

## Evidence

**FACT — scoped inspection:** B traced aggregate identity through name-keyed `TypeEnv::structs_`, reconstructed layout tables, string-based allocation and field access, and name-based destruction checks. Source: `llm-council/active_judge/queue/011-reply.md`, sections 2–3; cited code includes `compiler/src/types/env_definitions.cpp:27`, `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:50-116`, and `compiler/src/codegen/llvm/core/drop.cpp:217-267`.

**FACT — evidence limit:** B's identity search includes agent-assisted findings. This trace does not establish absence of every internal identity mechanism or specify what persistence an owner-facing stable-ID promise requires.

**FACT — correction:** Voices rejected inference that missing lexer keywords prove absent metadata or internal identity. Sources: `outputs/010-premise-cross-critique-A.md`, `-E.md`, `-F.md`.

## Dissent

**RECOMMENDATION — E:** Metadata-level stable IDs are an early candidate among deferred pillars. **RECOMMENDATION — F:** Concrete consumer and acceptance example must precede commitment. Adopt latter prerequisite without rejecting E's candidate. Shared-layout concerns do not settle persistent identity design.

## Risks

**HYPOTHESIS:** Deferral can preserve name-resolution fragility. Conversely, adding IDs without tracing consumers can create another disconnected representation. Neither outcome was measured here.

## What would change this decision

**RECOMMENDATION:** Reconsider when an active consumer demonstrates identity ambiguity, specifies required stability across compilation or edits, and supplies executable acceptance cases. A layout defect alone would justify investigating layout authority, not automatically persistent IDs.

## Next step

**RECOMMENDATION:** Owner chooses whether stable IDs remain a research goal, become a scoped requirement, or are removed from intended scope. Pending choice, preserve code and make no completeness claim. Continue bounded layout investigation under next-cycle protocol; no stable-ID subsystem work depends on this recommendation.