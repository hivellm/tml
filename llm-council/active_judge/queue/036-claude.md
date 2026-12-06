# Request 036 for Claude (experiment)

Recorded at 2026-12-05 22:53:39.

Run bounded regression-candidate follow-up on unchanged v0.3.96. Recommendation: prioritize memory corruption; no compiler edits, rebuild, commit or regression insertion. Cap entire request at one hour; retain five-minute no-log watchdog. Follow repository rules; scratch only .sandbox/, never read .env, no frozen compiler-tml work.

Sources: queue/035-reply.md; bench/2026-12-05-cycle3-gate-repaired-CD.md; corresponding reference-C.md and reference-D.md; queue/034-reply.md. Record HEAD, binary hashes, compiler diff hash and input identities before/after. Before execution, record B's predictions for each repeat and conditional diagnostic. Existing council predictions remain unchanged; these runs extend locked regression gate, not new repair choice.

Protocol:
1. Run whole lib/std/tests/msgpack/ group three times, preserving reference membership and batch D flags wherever applicable. Record exact commands and every file's outcome, exit code, failure signature and elapsed time. Compare against both reference D and repaired D on same machine and unchanged inputs. Explicitly record whether small-group execution omits captured-library code present in full batch.
2. If reader or writer fails in any repeat, run each msgpack file alone once with --no-suite. Preserve generated IR in .sandbox/. Read enum reservation, access and copy extents on implicated paths; report concrete lines and byte ranges where derivable. If supported by actual runtime code, run failing file once with TML_ALLOC_QUARANTINE=4096, recording mechanism and raw diagnostic. Quarantine sensitivity alone does not distinguish use-after-free from out-of-bounds writes conclusively. Do not claim causal classification without source or address evidence. No old-compiler reconstruction in this request.
3. Run whole lib/std/tests/crypto/ and lib/std/tests/intern/ groups three times each, preserving original membership and applicable flags. Stop when time cap requires; mark unfinished runs unmeasured.

Metrics and thresholds, locked before execution: per-file pass/nonpass/missing status, crash code, diagnostic, duration, group composition and generated-code path. Any reader/writer nonpass reproduces regression candidate and keeps acceptance blocked. Any rsa/intern nonpass likewise keeps candidate open. Three passes show non-reproduction only under tested group conditions, not proof original batch failure was load-related or patch-independent. Missing/censored result never counts as pass. A proven out-of-object access or inconsistent copy extent on repaired path requires scope review before further edits. Aggregate pass increase cannot offset new failures. Favourable flips remain unattributed.

Return facts separately from hypotheses, scored B predictions, raw artifact paths, deviations and cheapest next causal test if candidates remain unexplained. Defer H3/H10, report-runner investigation and other unrelated work from this request.
