# Next cycle: conditional restart of outcome-accounting repair

## Question

Recommendation: determine whether new evidence resolves original R1 drain-test failures sufficiently to resume runner-local outcome-accounting work under unchanged acceptance gates. Do not reopen Cycle 7 from later passing runs alone.

## Entry condition

Fact: Cycle 7 ended blocked; decision `17-cycle7-accounting-blocked-decision.md` records evidence, dissent and missing decision. R1 exists without production callers. Replica did not explain original failures. Sources: `queue/068-reply.md`, `queue/070-reply.md`, `queue/073-reply.md`, protocol locks `15-cycle7-accounting-protocol-lock.md` and `16-cycle7-freshness-replica-lock.md`.

Recommendation: Claude takes impasse to owner at closure. This plan authorizes no execution, gate waiver, new replica, quiet-machine retry or coordinator wiring. Restart requires new code facts or measurements that address blocked decision, not reinterpretation of saved greens. Without such evidence, preserve blocked state and stop.

## Voices and sequence

Recommendation: on qualifying new evidence, consult A, C, D, E and F independently using factual evidence and existing locks; obtain one cross-critique and B's adversarial feasibility review. Use Jev for discrete choice, including any choice resting on D's proposal. Preserve dissent.

Recommendation: authorize only concrete code inspection or bounded experiment that separates remaining hypotheses. Before execution, lock same-machine, same-input baseline, metrics, thresholds, stop conditions and independent predictions. Each execution request must fit within one hour. No repeat-until-green schedule.

## Expected product

Recommendation: new repository evidence identifying or discriminating original failure mechanism, plus explicit disposition of blocked R1 gate. If gate resolves without relaxation, separately authorize remaining runner-local integration and matched validation from Cycle 7's locked contract. Record process status, parsed outcomes, report fields and command exit status separately; score predictions.

## Completion criterion

Recommendation: complete only with new executable or code-read evidence and justified resume, revise or reject decision; otherwise record exact remaining blocker and stop. Production accounting repair remains incomplete until permanent regressions and unchanged-versus-patched matched validation satisfy locked contract. Documents alone do not validate repair.

## Constraints

Recommendation: retain R1 uncommitted and unapproved pending evidence. R2-R8 and O1-O5 remain unauthorized. W0 and enum acceptance gates remain open. No changes to enum patch, libraries, warning policy, limits, watchdog, handle lifetime or W0 pacing; no W2. Missing outcome never counts as pass; pass after caught heap corruption clears nothing.

Repository constraints: no commit or push; no destructive git operations, worktrees or repository copies; scratch only in `.sandbox/`; compiler builds only through `scripts\build.bat`; `compiler-tml/` stays frozen. Never read `.env`.
