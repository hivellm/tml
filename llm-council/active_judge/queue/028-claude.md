# Request 028 for Claude (experiment)

Recorded at 2026-12-05 18:53:06.

Run reference batch C only under existing Cycle 3 gate protocol. Sources: replies 026 and 027; llm-council/bench/2026-12-05-cycle3-gate-reference-A.md and -B.md; .sandbox/gate_filters.txt; task phase0y item 1.8. No compiler edits, compiler build, test additions, batch D, or unrelated probes. Preserve sole baseline compiler.

Protocol: same Windows machine, unchanged inputs and binaries as A/B, exclusive compiler use. Execute exact recorded C command from .sandbox/gate_filters.txt with existing no-cache/no-fail-fast/no-color flags. Record command, timestamps, exit code, raw log, cache snapshot, file outcomes, planned and observed membership, source commit, uncommitted compiler changes, and full binary/input hashes before and after. Scratch only .sandbox/. Never read .env or touch frozen compiler-tml/ tree. Stop within one hour including reporting; incomplete run remains incomplete.

Measurement: C's 397 planned files, their program membership, per-file pass/compile-link error/crash/timeout/fail/missing-or-unresolved status, elapsed time. Baseline for later causal comparison is this unchanged v0.3.95 run; earlier full-run comparison is context only, not matched evidence. Before execution, append B's independent predictions for membership, outcomes and duration. Other voices' repair-comparison predictions in outputs 023 remain locked; they did not predict this reference-only batch.

Thresholds: exact membership and input/binary identity required for matched reference. Any mismatch invalidates affected comparison. Pass requires successful build plus reconciled cache/pass counts and no failure entry; missing or ambiguous outcomes never pass. If cache counts cannot identify individual passing files, mark affected files unresolved. No attribution of baseline failures to enum defect. Later reference-pass/repaired-fail comparison triggers three matched group reruns; any repeated failure leaves gate open, preserving E's differing >=2/3 threshold as dissent.

Local records-only commit permitted after measurements if repository rules allow: stage explicitly named council records only, inspect staged diff, exclude code, tests, scratch and unrelated changes; no push, branch switch or destructive git operation. Report commit and exact paths, or leave uncommitted if hooks would require unplanned execution. This permission does not authorize publishing. Return measured C results and remaining gate work.
