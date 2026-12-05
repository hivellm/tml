**Position.** The five proposals converge because all read the same two dossier files; that agreement is one evidence source, not five, and I weight it accordingly. The shared ranking (optimized build, profile, fast-path/reuse, startup) is defensible, but every load-bearing number is stale (G-007), a line count instead of wall time (G-023), or an inference across dates (G-001), so the only deliverable now is the discriminating measurement. On the hybrid I side with A's substance: operationally all five voices say "no hybrid work now," and the reject/postpone split matters only for protecting the owner's D1 architecture question from a latency debate.

**Strongest objection to each leading option.**

1. **Optimized current compiler.** Loop mismatch. The pain is the compiler-edit loop (file 01, G-005), where the DLL is rebuilt every edit; nobody has measured the release build time of `scripts\build.bat`. If build cost per edit exceeds the 1.86–2.11× saving (file 01, G-007, v0.3.67, 55 commits stale) across that edit's test runs, "adopt first" worsens the actual loop. C and D budget for this; A, E, F never measure it. HYPOTHESIS: for many small compiler edits, debug build plus fast-path may beat release build plus default path.

2. **Profile-driven generator fixes.** A profile of the debug compiler finds debug-build hotspots. EXTERNAL (unverified): MSVC debug/release profiles routinely diverge; B must check whether the profiler can attach to the release binary, else the profile points at code release optimizes away. Second objection: the generator is the ERA 0 stabilization target (file 01, G-005), so every fix here is a correctness risk in the component under repair; "profile then fix" really means "profile then queue fixes behind ERA 0 gates."

3. **Existing fast-path.** Its entire evidence is an IR line count and a ~34 s bootstrap from July (file 02, G-023); no wall-time measurement exists on any current compiler, and lines do not convert to time (C's point, correct). Strongest objection: the bootstrap is per process, so the path is structurally useless for the single-file edit loop regardless of suite-level results (A's point, correct), capping its value to full-suite runs.

4. **Persistent library reuse.** Coverage loss is real and unquantified: today every test file regenerates library bodies with internal linkage (file 02, G-023); reuse stops that exercise and changes linkage semantics, during ERA 0, on the exact component under repair. Only E proposes the settling test (audit whether past codegen bugs were per-instantiation); until it runs, A's "mostly preserved" and C/D's "partial" are unevidenced adjectives. Second objection: artifact invalidation keys are the same problem class as DLL identity, which the judge just barred solving with metadata alone.

5. **Startup work.** The 1.45 s bundles DLL CRC with `tests.json` loading (file 01, G-004); A and E credit "nearly all" to CRC with no split measurement, so the fix's ceiling is unknown. A's and E's mtime+size key is exactly the unsafe metadata-only compiler identity the judge excluded; the safe design keeps the stored content hash authoritative, using mtime+size only to gate recomputation, with the residual false-hit window stated, not hidden.

6. **VM/JIT.** JIT's maximum prize is link+spawn+run, 0.2–0.8 s per suite (file 01, G-001/G-002) — the bound, not the un-reproduced G-025 crash prediction, is the disqualifier. VM: ~8,000-line MIR gap plus 1,027 externs and 185 intrinsics (file 02, G-020, G-027) means months of work whose payoff is tests that stop exercising the shipping generator.

**Factual errors and mislabels in other proposals.**

- A and E state "linker ≈1% of a cold run" as FACT from G-001. C and D correctly note G-001 combines current per-link times with a historical full-run duration; the 1% and E's "18–75 s of 62 min" are cross-date inferences and must be relabeled INFERRED.
- A attributes G-004's 1.45 s to "a CRC over the 71 MB dll"; C, D, F read G-004 as CRC plus `tests.json` combined. A's attribution and E's "2.06 s → ~0.6 s" projection are unsupported absent a split nobody has.
- A's experiment forces the fast-path on one tiny file. With ~34 s per-process bootstrap (file 02, G-023), that arm cannot satisfy the include-bootstrap rule; A's "under 5 s" prediction is coherent only with bootstrap excluded, which the protocol forbids.
- E's step-2 fallback ("select a ≥32-file suite and rerun step 1 on it for symmetry") changes input between arms; the comparison is invalid and symmetry rhetoric does not repair it.
- E labels G-025 "FACT/CODE" and asserts the first failing assertion "likely crashes the host." Missing unwind registration is a code fact; the crash is an un-reproduced prediction (file 02, G-025). A, D, F label this correctly.
- E's rank-4 reasoning ("≥30% of IR-gen time is string building, given 8.1 s to emit text LLVM compiles in 0.086 s") misuses G-003: LLVM's 0.086 s bounds parse-plus-object time, not the generator's internal split. The hypothesis label stands; the "given" is not evidence.

**Protocol rulings.**

1. Fast-path timing: end-to-end suite wall including bootstrap, same suite both arms. A's tiny-file design and E's suite-switch fallback are ruled out.
2. A negative fast-path result falsifies "lower the threshold on the existing per-process path," not persistent reuse, because the artifact design amortizes the bootstrap the existing path pays per process. E's "<15% → demote reuse generally" overreaches; the demotion target is threshold-lowering.
3. Suite size and file list fixed across arms.
4. Source-edit latency is unmeasured (file 01, G-005 gap); adopt D's arm: one reversible passing-assertion edit for timing, one deliberately failing assertion for status verification, restore exact original bytes.
5. Split the 1.45 s into CRC vs manifest load before any startup ranking; until then A/E's projections are void.
6. No current full-run linker percentage exists; report link share on the measured suite today and nothing else.
7. G-025 is prediction, not observation; it may inform JIT cost accounting but must not be cited as an observed failure, and any future JIT test must include a failing assertion under the harness.

**Cheapest discriminating experiment (≤60 min, owner's machine, project folder, logs under `.sandbox/`).**

Phase 0, provenance (≤5 min): record source revision, compiler DLL hash, build flags, supported release invocation of `scripts\build.bat`, and supported per-entry cache invalidation for the chosen suite. No wholesale cache deletion; if only wholesale deletion exists, use a fresh result-cache namespace if supported, else abort the cold arms rather than destroy shared state.

Phase 1, baseline (≤10 min): debug build, `--suite=std/json` (23 files, matching G-003), cold via per-entry invalidation plus `--no-cache`, verified cold by logged misses (G-005 shows `--no-cache` alone leaves warm objects). Record wall, stage times, IR lines, link total, test IDs, pass/fail counts. Then one warm run with result cache bypassed, one result-cache hit; in the hit run capture any log timing that splits CRC vs manifest (ruling 5), or record the split as unmeasurable today.

Phase 2, fast-path (≤15 min): force the existing fast-path on the same 23-file suite via an existing flag, same controls, identical metrics. Fallback if no flag forces it without rebuilding: do not edit a threshold constant inside this hour — a rebuilt compiler is a different binary and breaks same-compiler comparability. Record "no supported force" as the finding, move the time to Phase 3, and label any later constant-edit run as a different-compiler comparison.

Phase 3, release build (≤25 min): build release via `scripts\build.bat`, timing the build itself — the judge asked for comparison including build cost, so build wall time is a required output. If the build exceeds budget, abort and report build cost as the datum; that alone answers whether release-per-edit is viable in the compiler-edit loop. If it completes, rerun Phase 1 cold and warm on release, same inputs, same controls.

Correctness gate, all arms: identical discovered test IDs, identical pass/fail counts, nonzero exit on the deliberately failing assertion, no new crashes or timeouts; any deviation voids that arm's timing.

Thresholds and independent predictions, stated before results:
- Fast-path arm: I predict 60–90 s end-to-end including bootstrap (HYPOTHESIS; ~34 s bootstrap per G-023 plus reduced per-file generation). ≥25% reduction vs Phase 1 promotes threshold-lowering and reuse; <10% demotes threshold-lowering only (ruling 2). Falsifier: <50 s or >100 s.
- Release arm: I predict 30–50% cold reduction (HYPOTHESIS; partial transfer of the G-007 factor). ≥25% with build cost tolerable per edit adopts release for the test loop; <10% demotes it below profiling. Falsifier: <15% or any gate failure.
- Link share: I predict <5% of cold suite wall today; ≥10% falsifies and reopens linker/JIT ranking (D's threshold).
- If the split becomes measurable: I predict CRC ≥1.0 s of the 1.45 s; a manifest-dominated split kills the hash fix and promotes manifest work instead.

**Dissent preserved.** A says reject the hybrid, C/D/F say postpone; operationally identical today, but A is right that accepting it as a speed measure smuggles the owner-reserved D1 decision into a latency debate. F's "keep subprocess isolation" and E's "adapt JIT later for `tml run --jit`" are compatible with rejecting the speed rationale and should not be lost. On coverage, "mostly preserved" (A) versus "deliberate reduction" (E) over reuse is unresolved and not votable; E's audit of past codegen bugs for per-instantiation sensitivity is the only proposed evidence and should gate reuse adoption, not follow it.

**What changes my position.** A release-build CPU profile showing one fixable hotspot moves profiling to rank 1. A fast-path result ≥40% end-to-end moves reuse to rank 1 pending the coverage audit. A release build cost exceeding roughly 2× the per-edit test saving kills option 1 for the compiler-edit loop regardless of its test-side factor.
