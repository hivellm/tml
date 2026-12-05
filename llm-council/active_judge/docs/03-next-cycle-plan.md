# Next cycle: bounded layout consistency probe

## Question

Recommendation: test whether duplicated layout authority produces an observable disagreement on currently supported native compilation paths before proposing architectural migration.

Fact: code inspection follows layout through multiple authorities and identifies per-file generator selection; duplication alone does not establish miscompilation. Source: `docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md`, G-110..G-115.

Hypothesis: supported programs can expose disagreements between computed layout, emitted layout and runtime field access. Alternative hypothesis: inspected duplication remains consistent for tested cases.

## Voices and sequence

1. Consult A, C, D, E and F independently with source dossier, requesting smallest discriminating probe and predictions. Do not supply B's interpretation during proposal phase.
2. Conduct one cross-critique. Ask B to verify feasibility, actual generator dispatch and supported constructs against current code.
3. Before execution, record exact cases, expected semantics, baseline, metrics, decision thresholds and each participating voice's independent prediction. Use same machine, compiler identity and inputs for comparisons; identify any deliberately changed factor.
4. Request B experiment bounded to one hour. Keep scratch files in `.sandbox/`; build compiler only through `scripts\build.bat`. Do not use frozen `compiler-tml/`, repository copies or destructive git operations. Do not read `.env`.
5. Use Jev for discrete choice, including any choice hinging on D's proposal. Write synthesis with named dissent.

## Expected product

Recommendation: executable minimal probes plus recorded commands, compiler identity, actual generator selected per case, observed results and source traces. Include a simple supported control. Compare observable layout and field-access results against expectations derived independently from documented semantics and inspected implementation; do not treat agreement between duplicated implementations as proof of correctness.

Recommendation: distinguish reproduced mismatch, agreement within tested scope, unsupported case and blocked measurement. Unsupported syntax or unverified generator dispatch cannot count as layout failure. Exact thresholds must be preregistered after feasibility review, not inferred from results.

## Completion criterion

At least one bounded experiment executed and synthesized, or exact execution blocker recorded and escalated without architecture decision. Synthesis must state whether evidence warrants a local bug fix, another narrowly scoped measurement, or no change within tested scope. Passing probes do not establish global layout soundness. Migration, subsystem freeze or retirement remains owner-reserved.

## Existing debt and boundaries

Fact: parser repair has standalone regression evidence, but full C++ suite cannot build and automatic regression registration remains unresolved. Sources: `docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md`, `06-cpp-unit-tests-do-not-build.md`, and `llm-council/active_judge/queue/008-reply.md`.

Recommendation: preserve that debt explicitly; do not claim automated acceptance coverage. Follow current repository state without discarding uncommitted repair. If this debt blocks reliable probing, record blocker and request bounded gate repair rather than opening an architecture redesign.

Recommendation: carry Cycle 1 owner-pending documents to owner at closure. Their recommendations authorize no premise change, migration, removal, publication or commit. Next cycle needs no such decision to run local diagnostic probes.
