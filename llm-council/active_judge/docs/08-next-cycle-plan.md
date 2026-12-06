# Next cycle: bounded gate-blocker diagnosis

## Question

Recommendation: determine whether unexplained `intern/basic` runner failure and batch D termination can be attributed to runner behavior or test-program faults, without changing enum repair or weakening its locked acceptance gate.

## Starting evidence

Fact: Cycle 3 ends with incomplete validation, recorded in `07-enum-repair-decision.md`. Local enum probes pass; suite gate remains uncleared.

Fact: request 036 and `llm-council/bench/2026-12-05-cycle3-candidate-repeats.md` record a 100 ms effective timeout reported as 10000 ms, enum-free msgpack double frees, an unexplained runner-only `intern/basic` failure, and unexplained batch D termination. These findings do not establish that every lost pass is independent of enum repair.

Hypothesis: runner behavior explains remaining gate blockers. Competing hypothesis: test-program faults or repair-sensitive behavior remain. Neither receives acceptance by default.

## Voices and sequence

1. Consult A, C, D, E and F independently. Supply owner text and factual dossier; exclude B's proposed interpretation from proposal materials. Request smallest discriminating experiment and explicit predictions.
2. Conduct one cross-critique round. Hear B's adversarial feasibility review against current code and preserved artifacts.
3. Before execution, record exact inputs, compiler identity, same-machine baseline, metrics, repeat counts, thresholds and each participating voice's prediction. Prefer existing built programs and runner-versus-direct comparisons. Preserve process membership and order where relevant; report changed composition as a separate experiment.
4. Request bounded measurement from B. Each experiment must fit within one hour. Capture raw output, process exit, elapsed time, effective timeout and per-file accounting. Missing results never count as passes; passes after caught heap corruption do not clear a file.
5. Use Jev for discrete classification. Record evidence, dissent, risks and unresolved attribution. A proposal from D receives no privileged weight.

## Expected product

Recommendation: runnable diagnostic reproducer or instrumentation, exact commands and compiler hashes, raw paired outcomes, and a classification of each targeted blocker: explained with code or measured evidence, repair-sensitive, or unresolved. Instrumentation changes must be reported separately from baseline behavior.

No runner fix, timeout policy change, library ownership repair or enum expansion is authorized by this plan. Any such code request needs its own bounded protocol after diagnosis.

## Completion criterion

Recommendation: close when targeted blockers have evidence-backed classifications and a concrete next code request, or when bounded measurement cannot separate hypotheses. In latter case, record missing evidence and stop; do not repeat suite runs indefinitely. Do not retroactively relax Cycle 3 thresholds or claim its gate passed.

## Constraints

Repository rules remain binding: scratch files only in `.sandbox/`; no repository copies, worktrees, temporary directories or destructive git operations; build compiler only through `scripts\build.bat`; leave `compiler-tml/` frozen; never read `.env`. Preserve current uncommitted enum patch and regression tests. No publication, push or architecture decision. Uncovered A4/MIR/A5 behavior remains separate from this diagnostic question.