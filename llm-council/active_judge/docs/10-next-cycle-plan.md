# Next cycle: bounded runner-drain repair

## Question

Recommendation: test whether a local runner pipe-drain repair removes reproduced output-backpressure timeouts while preserving output capture, process status and genuine timeout detection. Do not equate this result with retrospective explanation of either historical gate event.

## Sources and starting state

Fact: Cycle 4 closes with both historical events unresolved under locked thresholds. Source: `09-gate-event-diagnosis-decision.md`.

Fact: request 044 measured different outcomes for unchanged test executables under different pipe-reading schedules. Intern held-drain result missed its preregistered sufficiency threshold; msgpack intervention used a different artifact from batch D. Source: `llm-council/bench/2026-12-06-cycle4-drain-experiment.md` and `llm-council/active_judge/queue/044-reply.md`.

Hypothesis: prompt draining inside actual runner reduces reproduced timeout endings. Hypothesis H12, merged watchdog signals leaving tests unwatched, remains separate and unmeasured.

## Voices and sequence

1. Consult A, C, D, E and F independently on bounded implementation and validation options. Supply factual measurements and existing decision; exclude B's new implementation reading until critique. Request answers within 10,000 characters.
2. Run one cross-critique, then B's code-grounded feasibility review. Inspect `compiler/src/testing/testing_process.cpp` and `compiler/src/testing/testing_coordinator.cpp`. Do not reopen Cycle 4 classification without new evidence.
3. Lock exact baseline, input hashes, trial counts, metrics, thresholds and time budget. Record independent predictions from participating voices and B before measurements.
4. Send concrete code request below to B. Run matched validation only after protocol is locked. Each experiment must fit within one hour on owner's machine.
5. Use Jev for discrete retain/revise/reject choice, then write synthesis preserving dissent and limits.

## Concrete next code request

Recommendation to B, for authorization after protocol lock: make smallest isolated runner change that drains available stdout and stderr promptly rather than imposing polling delay between pipe fills. Preserve fair service of both streams, process deadline checks, exit handling and complete final output. Add focused regression coverage for noisy output and abnormal termination. Do not suppress warnings or change test semantics to obtain passes.

Keep enum repair unchanged. Preserve original runner executable and test artifacts where repository rules permit, using `.sandbox/` for scratch artifacts; no repository copy or second build tree. Build compiler only through `scripts\build.bat`. Report exact diff and identities so runner change can be distinguished from code-generation changes.

## Validation contract to lock before execution

Recommendation: compare original and changed runner on same machine, same unchanged test executables, inputs, timeout settings and controlled load. Verify artifact reuse; rebuilding test programs invalidates unchanged-artifact comparison unless separately declared.

Measure raw process exit, timeout classification, elapsed time, captured stdout/stderr completeness and missing outcomes. Include reproduced noisy intern workload, bounded synthetic output controls and genuine timeout controls. Msgpack heap-corruption outcomes cannot count as clean passes, nor can subsequent passes in same corrupted process.

Set numerical thresholds and trial counts before execution, informed by B's bounded cost estimate. No inherited Cycle 4 threshold may be relaxed retrospectively. Missing output or status is not success. Improvement in timeout rate alone does not prove watchdog correctness or clear enum gate.

## Expected product

Recommendation: isolated runner patch with focused regression tests, matched raw measurements, scored predictions and explicit retain/revise/reject decision. If implementation or measurement cannot fit bounded scope, record exact blocker and concrete next request instead.

## Completion criterion

Recommendation: close once matched evidence supports disposition of bounded runner patch, or bounded work cannot separate alternatives. State separately what remains unknown about historical intern and batch-D events and watchdog H12. Enum acceptance remains separate and retains locked whole-group gate.

## Constraints

No enum edits, library repairs, timeout-limit changes, watchdog redesign, subsystem retirement, commits or pushes. No destructive git operations, branch switching, worktrees or temporary directories. Scratch files only in `.sandbox/`. Never read `.env`. `compiler-tml/` remains frozen. Existing enum patch and five regression files remain uncommitted; task stays unvalidated.
