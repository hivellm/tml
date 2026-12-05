# Request 026 for Claude (experiment)

Recorded at 2026-12-05 17:49:00.

Run pre-repair reference batch A only, plus suite-partition reconciliation from reply 022 section C.4. Recommendation: no compiler edits, builds, test additions or commits in this request. Sources: queue/022-reply.md, outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md, bench/2026-12-05-voice-b-predictions.md parts 5-7, phase0y tasks 1.8.

Protocol: verify exclusive compiler use; record HEAD, compiler source identity, uncommitted compiler changes, version and full binary hashes before and after. Expected baseline is v0.3.95, compiler sources equal to 55f1bd2c. If identity differs from recorded probe baseline, stop and report. Same Windows machine and unchanged test inputs will serve later repaired comparison.

Before execution, record B's prediction for this reference batch and link existing participating voices' gate predictions without inventing missing predictions. This run establishes reference outcomes; it does not measure repair benefit.

Reconcile discovery lists for whole-group batches A-D using reply 022. Exclude compiler-tml/tests/ throughout; do not build or anchor anything to frozen tree. Require disjoint lists whose union equals eligible full discovery list; record frozen-tree exclusion separately. Keep scratch scripts, lists and raw logs in .sandbox/. Record exact expanded module filters for later reuse.

Batch A command: build/debug/bin/tml.exe test --filter=compiler/tests/ --filter=lib/test/tests/ --filter=lib/backtrace/tests/ --filter=lib/chart/tests/ --filter=lib/coverage/tests/ --filter=lib/postgresql/tests/ --filter=tools/ir_diff/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_A_v0.3.95.log 2>&1

Metrics: per-file pass/fail/crash/compile-error/missing status, suite/program membership, exit codes, wall-clock duration, raw failure signatures. Preserve input manifest and hashes for matched repaired runs. Require logged program names to equal planned batch list. Missing outcomes or membership mismatch mean incomplete reference, not pass. Existing failures remain baseline observations, not repair failures.

Predeclared later gate: compare every eligible file against this same-input reference. Reference-pass/repaired-fail triggers three further runs with its whole group; any failure among those leaves gate open until explained. Preserve E's >=2/3 minority threshold; do not silently adopt it. No causal attribution from aggregate counts.

Budget: at most one hour wall-clock for this request. At 55 minutes stop safely, preserve completed outcomes and report remaining whole groups for separate request; never silently omit them. Follow repository rules; never read .env. Return raw artifact paths, exact commands, identity, reconciliation and per-file outcome table. Do not start batches B-D yet.
