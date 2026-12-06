# Request 035 for Claude (experiment)

Recorded at 2026-12-05 22:03:37.

Run repaired gate parts C and D, unchanged v0.3.96 compiler, within one hour total. Recommendation: no compiler edits, rebuild, regression insertion or commit during measurement. Follow repository constraints; scratch only .sandbox/; never read .env; exclude frozen compiler-tml/.

Protocol: use exact commands, filters, flags, inputs, group membership and concurrency of llm-council/bench/2026-12-05-cycle3-gate-reference-C.md and -D.md, on same Windows machine. Run sequentially with sole compiler use. Compare file by file against gate_C_v0.3.95_outcomes.tsv and gate_D_v0.3.95_outcomes.tsv. Baseline facts: C 397 files, 341 pass, 56 nonpass; D 485 files, 406 pass, 79 nonpass. Record current HEAD, full binary hashes, uncommitted compiler diff/hash and input identities before and after; distinguish repository HEAD from compiler source identity.

Before running, record B predictions for each batch and expected status changes; retain independent voice predictions from outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md without revision. Hypothesis: bounded reservation repair preserves reference passes; existing unrelated failures may vary. No predicted improvement counts as evidence.

Metrics: per-file pass/nonpass/missing/censored status, failure kind and signature, compile/link failures, program membership, elapsed wall time, exit codes; reconcile every discovered file with outcomes. Thresholds remain locked: any reference-pass/repaired-nonpass is regression candidate blocking acceptance pending required repeats/explanation; favourable flips remain unattributed until repeats; changed failure kinds stay explicit; missing/censored results never pass. Compare diagnostic shifts separately from changed failures. Do not infer patch causation from aggregate totals.

Use established five-minute no-log watchdog, especially HTTP program from G-200. Record exact processes stopped and affected outcomes as censored. Stop at one-hour cap; unrun remainder remains incomplete, not failed or passed. Do not start extra diagnostic runs or repeats in this request. Preserve raw logs and outcome tables; report deviations and remaining gates. heap_set_fmt stays nonreproduced under isolated-group load, not causally cleared.
