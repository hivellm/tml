# Request 027 for Claude (experiment)

Recorded at 2026-12-05 18:19:47.

Run reference gate batch B only, before compiler edits or rebuild. Follow exact batch B command and settings recorded in .sandbox/gate_filters.txt and llm-council/bench/2026-12-05-cycle3-gate-reference-A.md; filter lib/core/tests/. Do not run C or D yet.

Protocol: same Windows machine, same binaries and inputs as request 026. Verify compiler version, HEAD, full binary hashes, compiler/lib/tools diffs against 55f1bd2c, manifest hashes, and exclusive compiler use before and after. Preserve raw log, runner result cache and per-file outcomes in .sandbox/; write durable evidence under llm-council/bench/. No compiler changes, rebuild, new tests or commits in this request. Never access .env; frozen compiler-tml/ stays excluded.

Measurement: command, elapsed wall time, exit code, planned versus observed program membership, per-file pass/compile-link/crash/timeout/fail/no-outcome, signatures, runner-total reconciliation. Expected membership from request 026: 804 files, 60 groups, 75 programs. Use same evidence rule for inferred passing files as batch A. Missing results remain no outcome, never pass. Do not add diagnostic reruns outside this protocol.

Baseline: this run establishes pre-repair B outcomes for later exact same-machine, same-input comparison. Earlier full-suite outcomes are contextual only, not matched evidence. Record B's predictions before execution, including expected failures, membership and duration. Existing voices' repair-comparison predictions in outputs 023 remain locked; none predicts absolute reference B counts.

Thresholds: membership and input identity must match exactly; mismatch or missing outcome leaves affected reference coverage incomplete. All statuses retained regardless of overall runner exit. No inference that enum defect caused existing failures. Later reference-pass/repaired-fail requires three group reruns; any recurrence leaves gate open pending explanation, with E's >=2/3 dissent preserved.

Budget: at most one hour wall-clock including preparation and reporting; stop bounded execution before budget expires and report partial coverage rather than extending. B estimated 35 to 40 minutes in reply 026; this is hypothesis, not measured duration. Return raw artifact paths, identities, reconciliation, deviations and remaining gates.
