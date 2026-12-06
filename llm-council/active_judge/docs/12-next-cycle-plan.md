# Next cycle: bounded W0 production validation

## Question

Recommendation: determine whether retained W0 runner candidate can become an isolated production patch with sound regression coverage, exact output capture and correct process outcomes when multiple programs run concurrently.

## Starting evidence

Fact: Cycle 5 matched results support W0 on measured single-program workloads; W2 fails locked silent-polling gate. Sources: `llm-council/bench/2026-12-06-cycle5-production-results.md` and `-2.md`; decision `11-runner-drain-decision.md`.

Fact: output-burst regression emits INVALID FREE warnings. Actual coordinator concurrency and exact runner-captured content remain unvalidated. Source: same result records.

Hypothesis: W0 preserves capture and process status under concurrent output without starving quiet programs. Not established by single-program measurements.

## Voices and sequence

1. Consult A, C, D, E and F independently on smallest validation and cleanup scope. Supply factual results and owner constraints, not B's new implementation proposal.
2. Hold one cross-critique, then obtain B's feasibility review against current code.
3. Lock experiment protocol and independent predictions before requesting execution. Use Jev for discrete choices, including choices depending on D's proposals.
4. Request bounded code work and matched measurements from B. Prioritize clean regression and actual coordinator concurrency over broader benchmarking.
5. Score predictions, obtain Jev's final classification, write retain, revise or reject synthesis.

## Expected product

Recommendation: sound output-burst regression; matched raw evidence for concurrent coordinator operation; isolated W0 patch without experimental arm selection or tracing if validation supports cleanup; explicit acceptance boundary and unresolved risks.

## Validation contract to lock before execution

Recommendation: compare old pacing and W0 on same machine, same fixture binaries and inputs. Preserve binary identities and raw outputs. Verify overlapping child lifetimes rather than infer concurrency from command options.

Recommendation: use deterministic, warning-free producers with independently known stdout and stderr content. Cover noisy and quiet children together, trailing output at process exit, nonzero exit status and genuine limit detection. Compare captured bytes and process outcomes against fixture oracle, not merely runner summaries. Missing outcomes, corruption warnings, lost or duplicated bytes, and incorrect statuses block acceptance.

Recommendation: record elapsed time, parent CPU, polling activity and per-child completion. Carry forward applicable locked Cycle 5 gates; explicitly preregister any additional concurrency or load thresholds and repetitions before runs. No retrospective relaxation. If bounded load testing is infeasible, state exclusion rather than claim coverage.

Recommendation: preserve old and experimental artifacts before cleanup. After removing experimental machinery, verify cleaned patch with focused tests and matched checks; do not equate x1 measurements with validation of a changed binary.

## Boundaries

Each experiment must fit within one hour. No enum edits, library repairs, warning suppression, limit changes or watchdog redesign. No commit or push. Build compiler only through `scripts\build.bat`; scratch files only in `.sandbox/`; no repository copies, worktrees, destructive git operations or access to `.env`. Keep `compiler-tml/` frozen. Preserve unrelated uncommitted work and cached test artifacts under recorded restoration procedure.

Recommendation: do not repair adjacent handle lifecycle defects unless separately authorized through evidence and bounded scope. Historical gate events, H12 and enum acceptance remain separate unresolved questions; this cycle cannot clear them by implication.

## Completion criterion

Recommendation: close when measured evidence supports retain, revise or reject for cleaned W0 patch within stated coverage, with sound regression tests, scored predictions and recorded dissent. Also close if bounded work cannot separate alternatives: record exact blocker and missing decision. Do not continue document-only refinement.