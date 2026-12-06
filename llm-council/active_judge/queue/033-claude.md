# Request 033 for Claude (experiment)

Recorded at 2026-12-05 20:58:51.

Run repaired gate batches A and B only, using exact reference commands, filters, inputs and group composition from llm-council/bench/2026-12-05-cycle3-gate-reference-A.md and -B.md. Same Windows machine, sole compiler user, v0.3.96 from reply 031; flags --no-cache --no-fail-fast --no-color. No source edits, rebuild, regression insertion or commit. Scratch only in .sandbox/; exclude frozen compiler-tml/tests/ and report gap. Never read .env.

Before execution, record compiler hashes, commit, uncommitted compiler diff, input hashes and B's prediction for these batches. Preserve independent gate predictions in outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md; do not revise them after results.

Baseline: v0.3.95 reference A, 350 files (306 pass, 43 nonpass, 1 missing); B, 804 files (757 pass, 47 nonpass). Metrics: per-file status and failure signature, missing outcomes, planned versus observed program membership, command exits and elapsed time. Compare every file against corresponding gate_<X>_v0.3.95_outcomes.tsv; totals alone insufficient.

Thresholds fixed before run: any reference-pass/repaired-nonpass requires three additional runs of its whole group; any failure keeps acceptance open until explained. Queue those repeats for separate bounded request if needed. Fail-to-pass changes remain unattributed until repeats. Missing, interrupted or censored outcomes never count as passing. No unexplained membership or identity drift accepted. Existing failures do not become repair regressions merely by remaining failures; changed signatures still reported.

Operational timeout: adopt reply 032 proposal. End only experiment-owned test program still running five minutes after last log line; record process, elapsed time, last output, affected files and termination. Mark affected outcomes interrupted/censored, not passes. Entire request capped at one hour wall-clock; stop safely and report incomplete coverage if cap approaches. Reference timing was 12 plus 22 minutes (reply 032); do not assume repaired timing equal.

Write raw logs, per-file comparison tables and identity checks before/after to bench record; summarize every regression candidate, improvement, missing result and deviation. Gate remains open pending C+D, required repeats and item 1.8.
