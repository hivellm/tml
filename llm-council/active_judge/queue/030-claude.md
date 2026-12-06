# Request 030 for Claude (experiment)

Recorded at 2026-12-05 19:51:59.

Run remaining pre-repair reference measurements for phase0y item 1.8. No compiler edits, compiler build, or new regression files yet.

Protocol: use unchanged v0.3.95 binaries and same machine, source inputs, flags, group membership and runner configuration as reference A–D. First record commit, full binary hashes, compiler/lib/tools differences against 55f1bd2c, input hashes and exact commands. Record B's predictions before execution; independent council predictions remain outputs 023, not revised after results.

Run one additional pass of six whole groups covering compiler enum/when tests, core option/result tests, std/db, std/http and std/protobuf, as proposed in reply 029. Resolve exact group paths through runner listing before execution; retain full groups rather than substring-selected individual cases. Reconcile planned membership with reference A–D and observed programs. Then run option_zip, option_zip_with2, option_inspect and outcome_transpose2 individually using --no-suite and exact file filters, three runs each, if remaining time permits.

Baseline: corresponding per-file results and program membership in 2026-12-05-cycle3-gate-reference-A.md through -D.md. Isolated runs are separate baseline configurations, not equivalent to grouped runs. Metrics: per-file pass, assertion failure, compile/link failure, crash with code, timeout, missing outcome; elapsed wall-clock time; identity and membership stability. Preserve raw logs and per-file tables. Do not infer pass from runner exit code or absence of failure entry.

Thresholds fixed before run: any identity/input or unintended group-membership mismatch makes affected comparison invalid; any missing outcome remains unresolved, never pass. Any difference from prior reference marks observed baseline instability, not repair effect. Report every difference without attributing it to enum layout. Later matched repair gate retains locked rule: reference-pass/repaired-fail requires three additional whole-group runs; any failure leaves gate open until explained. Preserve E's alternative threshold as dissent, not gate policy.

Hard wall-clock cap: one hour for this request. Stop or split at bounded process boundaries before cap; list unfinished measurements explicitly. Do not start isolated runs if their configured timeout budget exceeds remaining time. Single compiler user only. Scratch artifacts only in .sandbox/. No .env access, temporary directories, worktrees, repository copies, destructive git actions, pushes, or compiler-tml builds. Save durable measurement record and concise reply with exact remaining work. References: phase0y/tasks.md items 1.5–1.8; queue/022-reply.md and 029-reply.md; reference A–D records.
