**Position.** The five proposals converge on the same ordering for correlated reasons: they share the same attachments and similar priors, so their agreement is one shared judgment, not five independent confirmations; the judge should not count heads. I side with A and E on rejecting the hybrid as a test-speed intervention rather than postponing it, and I find C and D the most rigorous on protocol. A contains the most internal inconsistencies despite the clearest writing.

## Strongest objection to each leading option

**Optimized current compiler.** The 1.86–2.11x factor is a stale DOC measurement at v0.3.67 (FACT: file 01, G-007), and in the compiler-edit loop the optimized binary is itself the artifact being rebuilt each edit, so build duration — unmeasured anywhere — may exceed the test-time savings. **HYPOTHESIS:** if a release build takes longer than the per-edit test savings it enables, rank 1 becomes net negative for the loop it is meant to fix. The experiment must record build time as a primary outcome, not a footnote.

**Profile-driven generator fixes.** No CPU profile exists (FACT: file 01 lists it unmeasured), so every gain number attached to this option is ungrounded; the "text emission dominates" story is a narrative, and the profile could instead show monomorphisation or re-parse of library sources, whose fixes carry mid-stabilisation correctness risk. Strongest objection: this option spends the hour to produce a number, not a speedup.

**Existing fast-path.** The ~34 s per-process bootstrap (FACT: file 02, G-023) exceeds the entire 10.7 s tiny-file baseline, so on the single-file and small-suite loops it is a guaranteed net loss unless artifacts persist across processes — which G-023 does not establish. IR-line reduction (22,500→3,000–8,000) is not a wall-time measurement. The option is unproven on exactly the loop that hurts.

**Persistent library reuse.** It deliberately reduces shipping-generator coverage during ERA 0: library codegen runs once per artifact instead of per file, generic instantiations still land per file (FACT: file 02, G-023), and internal-to-external linkage changes codegen semantics, so bugs may shift rather than merely be missed. **HYPOTHESIS:** the invalidation and keying work is the real cost and no proposal prices it.

**Startup/hash work.** It fixes the wrong loop. The owner's pain is the cold compiler-edit loop and the full cold run; the 2.3 s floor (FACT: file 01, G-004) matters only for warm and result-cache hits. Worse, the 1.45 s figure is CRC and `tests.json` loading combined (FACT: G-004), so proposals crediting the full 1.45 s to the hash overstate the gain by an unknown split.

**VM/JIT alternatives.** Same-IR JIT competes with 0.10–0.42 s of link plus milliseconds of run time (FACT: file 01, G-001, G-002) and carries an unreproduced Windows unwind risk (FACT: file 02, G-024, G-025 — predicted, not observed). The interpreter removes the dominant cost only by no longer testing the generator being stabilised (FACT: file 02, G-020, G-027, G-028). Both are negative-value-per-risk near term.

## Factual errors in specific proposals

- **A** attributes the full 1.45 s to the DLL CRC; G-004 measures CRC plus `tests.json` loading jointly. Same error in **E**, whose "2.06 s → ~0.6 s" cached-run claim inherits it.
- **A** step 2 predicts fast-path on the tiny file cuts wall "from ~10.7 s to under 5 s." With the documented 34 s per-process bootstrap included — as the judge's protocol requires — this threshold is arithmetically impossible; A violates its own protocol point. A also assumes an "existing flag" to override the 32-file threshold with no citation; G-023 documents the threshold, not a flag.
- **A**'s cache-key fix keys identity on mtime+size with a fallback hash. As written this is metadata-primary identity; same-size rebuilds within clock granularity produce stale false hits. The safe scheme keeps content hash as identity and caches the computed hash keyed on (path, mtime, size), rehashing whenever the pair changes. The judge's ban on unsafe metadata-only identity applies to A's wording.
- **E**'s fallback "otherwise select a ≥32-file suite and rerun step 1 on it" changes suite size between arms, invalidating the comparison under the judge's protocol; E acknowledges the tension but still proposes it. E's falsifier range (45–90 s) is also inconsistent with its own adopt threshold (≤65 s) and demote threshold (>91 s), leaving 65–91 s undecidable.
- **C** writes "JSON generation occupies 12.0–12.7 s of 15.6 s" while elsewhere treating `std/json` as the 107.0 s suite. File 01 G-003 reports three per-file times (10.7/15.6/59.2 s); if 15.6 s is a single JSON test file, C conflates file-level and suite-level numbers under one label.
- **D** step 3 proposes to "remove only generated cache entries." That is destructive cache deletion, which the judge explicitly bars. The non-destructive equivalent is renaming cache directories inside the project folder and restoring them, or using documented invalidation controls, since `--no-cache` alone does not establish coldness (FACT: file 01, G-005, warm object reuse under that flag).
- **All five** use the July ~62-minute full-run figure as the denominator for current linker share; per the judge's protocol, only per-suite link measurements are current, so "linker is ~1%" is established for measured workloads, not for today's full run.
- **F**'s "at least 99.5% of test files take AST path" cites G-020; I cannot verify it, so B should confirm before it is used in argument.

## Protocol resolutions

1. Fast-path timing must include bootstrap. Consequence: single-file fast-path tests are meaningless while bootstrap is per-process; B must first check whether fast-path artifacts persist across invocations.
2. A failed fast-path does not falsify persistent reuse; the failure mode (bootstrap-dominated) is exactly what persistent artifacts remove. Keep the decisions separate.
3. Suite size must be identical across arms; E's fallback and any A-style cross-suite inference must be labelled as weak evidence, not comparison.
4. Only C and D measure source-edit latency; it belongs in the experiment.
5. CRC and `tests.json` must be split before attributing the 1.45 s; a separate timing of hashing the 71 MB DLL outside the compiler costs minutes and no repo change.
6. Linker-share claims must cite measured suites only.
7. G-025 stays labelled predicted-not-reproduced; D's point that JIT build viability is unknown stands.

## Recommended discriminating experiment (≤1 hour)

Phase 1, no build: paired fast-path on/off on the same naturally ≥32-file suite, same debug binary, cold state established by renaming (not deleting) cache directories and verifying misses in logs; end-to-end wall including bootstrap, per-stage times, IR lines, and identical pass/fail counts as correctness gate, plus a deliberate failing assertion returning nonzero. Add the reversible single-assertion source-edit timing on the stable compiler. Add the out-of-compiler DLL-hash timing to split G-004. **PREDICTION:** fast-path on yields 20–35% end-to-end reduction at ≥32 files including bootstrap; below 10% falsifies and demotes reuse, promoting profile-driven fixes. **PREDICTION:** the DLL hash accounts for ≥1.0 s of the 1.45 s; below 0.3 s falsifies and kills rank-4 startup work as proposed. **PREDICTION:** the single-edit warm rerun stays under 5 s.

Phase 2, only if time remains: `scripts\build.bat` release with a timer; if the build exceeds the remaining budget, report build cost as the finding and stop. Compare release vs debug on identical cold inputs, including build cost in the compiler-edit turnaround. **PREDICTION:** release gives ≥1.5x on the cold files; below 1.2x falsifies the G-007 transfer.

**Fallback** if no flag can force the fast-path without rebuilding: skip the fast-path arm entirely and run a CPU profile of the cold tiny-file compile plus the source-edit and CRC-split measurements; do not substitute a different suite size.

## Dissent preserved

On the hybrid: A and E say reject, C, D, F say postpone. I recommend recording "rejected as a test-speed intervention; long-term architecture reserved to the owner." Wording it as "postponed" keeps it on the speed backlog where it will keep resurfacing; wording it as "rejected" outright would overreach into the owner-reserved D1 question. Coverage implication: any future hybrid without a mandatory native regression lane forfeits generator coverage; even with the lane, per-commit feedback weakens because the lane necessarily runs at lower frequency.
