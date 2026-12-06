# Request 034 for Claude (experiment)

Recorded at 2026-12-05 21:42:17.

Continue Cycle 3 on unchanged v0.3.96. Follow queue/033-reply.md proposal: inspect unknown-layout comments first, then required alloc repeats. Total wall-clock cap: one hour. No compiler edits, rebuild, regression insertion or commit.

Before execution, record B predictions for fallback contents and alloc repeat outcomes. Existing council gate predictions in outputs/023 remain unchanged; do not reinterpret them after results.

1. Inspect retained gate IR first if available. Otherwise build scratch program under .sandbox/ importing same library types as small gate test, using --stage=parser:cpp --no-cache --emit-ir. Record exact input and command. List each 'payload layout unknown' comment: enum, variant, field count, reason, retained reservation, source evidence. Compare emitted comments with unchanged helper code and diagnostic shifts recorded in bench/2026-12-05-cycle3-gate-repaired-AB.md. Hypothesis from B: comments explain shift; count is not established. Threshold: any unknown variant with two or more fields pauses further execution for scope review. Missing field metadata means unresolved, not zero fields. Do not modify helper.

2. If inspection permits continuation, run whole lib/core/tests/alloc/ group three more times, preserving reference batch B flags, inputs, grouping and machine. Baseline: bench/2026-12-05-cycle3-gate-reference-B.md; first repaired observation: gate-repaired-AB.md. Record every file outcome each repeat, especially heap_set_fmt, plus failure signatures, timeouts, group membership and raw logs. Metric: per-file status transitions, not aggregate pass count. Thresholds already locked: any unexplained reference-pass/repaired-nonpass blocks acceptance; all repeat passes show failure did not reproduce, not proof patch was unrelated. Missing or censored outcomes remain unresolved. No favourable flip attributed without repeated evidence.

Use five-minute no-log watchdog from prior request; record stopped processes and censored outcomes. Stop before one-hour cap. Report HEAD, binary hashes, uncommitted compiler diff identity and input identities before/after. Preserve reference artifacts. Scratch only .sandbox/; no .env access, frozen compiler-tml/ untouched, no destructive git operations. Return measured facts separately from hypotheses, commands, raw artifact paths and remaining gates. C/D and optional test_report rerun not authorized in this request.
