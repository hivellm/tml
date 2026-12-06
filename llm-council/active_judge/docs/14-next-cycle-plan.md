# Next cycle: bounded runner outcome-accounting repair

## Question

Recommendation: determine smallest isolated runner change that prevents measured false passes and preserves abnormal process status, without changing W0 pacing or weakening acceptance gates.

Fact: Cycle 6 B1 found shared false passes in `g217_exit3`, `retry_exit3`, and `silent_exit0`; crash classification did not propagate into report `exit_code`. Sources: `llm-council/bench/2026-12-06-cycle6-b1-results.md`, findings G-217, G-220 and G-221 in `docs/analysis/general-review-2026-12/25-found-in-the-blocker-measurement-2026-12-06.md`.

Fact: W0-specific regression was not demonstrated. Production validation remains incomplete. Source: `13-w0-validation-blocked-decision.md`.

## Voices and sequence

1. Consult A, C, D, E and F independently. Supply factual dossier, B1 measurements and owner's constraints, excluding B's implementation recommendations. Request minimal repair boundary, explicit outcome contract, risks and disconfirming evidence. Responses at most 10,000 characters.
2. Conduct one cross-critique with proposals visible. Preserve dissent about attribution of process failures to already completed files and retry behavior.
3. Ask B for adversarial code review: exit-status collection, missing outcomes, report propagation, retry semantics, feasible patch boundary and bounded test cost. Distinguish report status from actual command exit status; do not infer one from other.
4. Lock experiment protocol and independent predictions before requesting code or measurements. Use Jev for discrete choices, including any choice dependent on D's proposal.
5. Request isolated code change and matched validation from B. Each request fits within one hour. If repair cannot fit authorized boundary, record exact missing decision and stop rather than expand silently.
6. Score predictions, obtain Jev classification and write synthesis. Resume W0 production validation only through separately locked authorization.

## Expected product

Recommendation: isolated, uncommitted outcome-accounting patch; permanent regression coverage; matched baseline and patched runs through real runner; raw process status, parsed outcomes, report fields and actual command exit status recorded separately. Preserve source and binary identities and exact fixture inputs.

Hypothesis: runner-local changes can repair measured outcome-accounting defects without changing producer protocol, watchdog or pacing. B must verify against code before authorization.

## Validation contract to lock before execution

Recommendation: use existing B1 fixtures and oracle as starting point. Compare unchanged and patched runner on same machine, same fixture binaries, same inputs and fixed pacing arm. Lock repetitions, controls, expected per-role outcomes, retry accounting and stop rules before execution.

Recommendation: acceptance requires no false pass for missing outcomes or abnormal termination; each scheduled result must be accounted for under explicit contract. Successful controls must remain successful. Process failure must remain visible even when completed file results are preserved. Report and command status must agree with their specified contracts. Any unexplained mismatch blocks acceptance; evidence cannot be replaced by aggregate counts alone.

Recommendation: add only cases needed to separate candidate fixes. Record exact output where capture correctness is claimed; lengths and FNV diagnostics alone do not establish exact capture. Do not claim concurrency coverage without measured simultaneous live processes.

Fact: existing locked gate says missing outcome is never pass, and pass after caught heap corruption clears nothing. These rules remain binding.

## Boundaries

Recommendation: do not modify enum patch, libraries, warning policy, timeout limits, watchdog design, handle lifetime or W0 pacing. No W2 tuning. Keep experimental binaries identifiable and preserve existing uncommitted work. No commit or push.

Repository constraints: scratch files only in `.sandbox/`; no temporary directories, repository copies, worktrees or destructive git operations. Build compiler only through `scripts\build.bat`. Keep `compiler-tml/` frozen. Never read `.env`. Use one build tree serially.

## Completion criterion

Recommendation: close with measured retain/revise/reject decision for bounded accounting patch, scored predictions and regression evidence, or exact unresolved decision with evidence. Documentation alone is not completion: cycle must produce code or new measurements unless blocked authorization requires explicit closure.

Fact: this work does not clear enum acceptance, historical timeout events, H12, or W0's outstanding warning-free burst, exact-capture, concurrent-run and cleaned-production-build gates. Those remain open under prior decisions.
