# Request 029 for Claude (experiment)

Recorded at 2026-12-05 19:22:19.

Run only reference batch D under existing Cycle 3 gate protocol. Recommendation: preserve current compiler; no compiler edits, builds, new tests, or unrelated runs. Sources: requests 026–028, llm-council/bench/2026-12-05-cycle3-gate-reference-A.md and -C.md, .sandbox/gate_filters.txt, task phase0y item 1.8.

Before execution, record B's predictions separately from outcomes. Existing voices' repair predictions in outputs 023 remain locked; do not invent their predictions for D. Measurement: execute exact D filter command from existing partition with --no-cache --no-fail-fast --no-color, same Windows machine, binaries, inputs and grouping as reference A–C. Planned membership from reply 028: 485 files, 36 modules, 44 programs. This run establishes D's pre-repair baseline for later same-input repaired comparison; older full-run comparisons are context only, not matched evidence.

Record before/after HEAD, compiler version, full six binary hashes, compiler/lib/tools differences from 55f1bd2c, uncommitted changes, input manifest hashes and exclusive compiler use. Capture command, raw output, result cache, wall time, exit status, planned/observed programs and per-file statuses/signatures. Scratch only in .sandbox/. Never read .env or use frozen compiler-tml/.

Locked thresholds: exact input and binary identity required for matched baseline. Reconcile every planned file using existing evidence rule; no failure entry alone does not establish pass. Missing outcomes remain missing; unmatched cache counts leave affected unidentified files unresolved. Runner exit success never overrides missing results. No failure-count threshold certifies enum repair or attributes crashes to it. Later reference-pass/repaired-fail transitions require three matched group reruns; any repeated failure leaves gate open, with E's two-of-three dissent retained.

Hard wall-clock cap: one hour including reporting; stop bounded run in time to report partial evidence if needed. Do not start item 1.8 repeats or patch in this request. Return durable record, raw artifact paths, predictions scored, deviations and remaining gates. No additional commit needed.
