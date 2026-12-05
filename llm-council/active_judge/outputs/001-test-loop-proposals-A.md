**Position.** The owner's premise is falsified by the attached measurements: the linker is roughly 1% of a cold run (file 01, G-001), so a hybrid VM/interpreter or JIT-for-tests is the wrong intervention. The dominant cost is the compiler re-generating library IR text per test file in an unoptimised build, plus a fixed 2.3 s per invocation (file 01, G-003, G-004, G-007). I rank (1) optimised compiler build, (2) profiling/fixing IR generation, (3) library artifact reuse, (4) startup/hash fix far above every execution-path option, and I reject the hybrid proposal as a test-speed measure.

## Ranking (gain is against the cold baseline of file 01, G-003/G-005; all gains HYPOTHESIS unless a source is cited)

1. **Optimised compiler build.** Gain: factor 1.86-2.11 on cold compile time, measured July on one version (file 01, G-007, DOC); since 70-95% of cold time is compiler-internal (G-003), nearly all of that factor applies. Cost: one release build via `scripts\build.bat`; must then invalidate the stale-v0.3.67 release cache. Risk: low; codegen differences between debug/release could expose latent bugs, which is arguably desirable. Tests exercise shipping codegen: yes.
2. **Profiling/fixing IR generation.** Gain: unknown until a CPU profile exists; G-003 shows 8.1-8.5 s of 10.7 s in IR generation for a tiny file but the split between re-parsing, library bodies and text printing is unmeasured (FACT: file 01 "still being measured"). Cost: one profiler run. Risk: none. This is the prerequisite that ranks everything else; it could reveal a single hotspot (e.g. string formatting or the re-parse of 378 `.tml.meta`-adjacent sources) that makes option 3 unnecessary. Coverage: yes, unchanged.
3. **Library artifact reuse (file 02, option 2).** Gain: the largest structural one if the profile confirms library bodies dominate; the existing fast-path already cuts per-file IR from ~22,500 to 3,000-8,000 lines (file 02, G-023, DOC). Cost: external linkage for library code plus a persistent artefact; medium. Risk: generic instantiations still land per test file (G-023), so coverage of the shipping generator is *mostly* preserved but monomorphisation paths may shift; the claim that reuse preserves codegen coverage is a genuine uncertainty, not settled. Coverage: yes, with that caveat.
4. **Startup/hash overhead fix.** Gain: ~1.45 s of the 2.3 s fixed cost is a CRC over the 71 MB `tml_compiler.dll` per invocation (FACT: file 01, G-004); keying on mtime+size with a fallback hash removes nearly all of it. Cost: hours. Risk: a stale-cache false hit; mitigated by keeping the hash when mtime changed. Coverage: unchanged. This lifts result-cache hits (2.06-2.13 s floor) and every warm run.
5. **Existing fast-path.** Gain: large for full-suite runs (FACT: it exists and cuts IR lines, G-023) but the ~34 s per-process bootstrap makes it useless for the single-file edit loop. Cost: low to widen its trigger below 32 files only if the bootstrap is amortised across a process; otherwise irrelevant. Risk: low. Coverage: yes.
6. **Linker changes (file 02, option 1).** Gain: ~1% of cold time (FACT: G-001); pinning `lld-link` is worth doing for reproducibility (FACT: lookup prefers whatever `link.exe` sits near `cl.exe`, file 02, G-022) but not for speed. Cost: trivial. Risk: trivial. Coverage: yes.
7. **JIT (file 02, option 3).** Gain: removes link (0.10-0.42 s) and spawn (~0.014-0.16 s) per suite, i.e. tenths of a second (FACT: G-001/G-002; the April 37 s→2 s projection is measured false, file 01, G-008). Cost: `TML_USE_JIT` is OFF in both caches (FACT: G-024), symbol lookup is truncated, archives are unhandled, and Windows unwind registration for JIT-loaded code is unwritten with a predicted host crash on the first failing assertion (HYPOTHESIS: G-025, not reproduced). Risk: highest per unit gain of all options. Coverage: yes.
8. **Mega-binary (phase0l, file 02, G-030).** Gain: collapses ~176 links to one — again the 1% fraction. Cost: 1.5-2.5 weeks (DOC) plus TLS conversion of ~15 statics. Risk: loses the crash isolation the March decisions were made to keep (FACT: G-029). Coverage: yes.
9. **VM/interpreter (file 02, options 5/6).** Gain: removes IR generation entirely, but only by adding a third implementation of the language; the MIR gap is sized at ~8,000 lines (G-020, DOC) and 1,027 `@extern` plus 185 intrinsics demand a native FFI interpreter (FACT: G-027). Cost: months. Risk: tests stop exercising the shipping code generator — fatal during ERA 0, where the generator is the thing under stabilisation (FACT: G-005's two-loop reading). Reject for test speed.
10. **Alternate backend (Cranelift, option 8).** Accepts MIR only, inherits the interpreter's MIR gap, and still links (FACT: G-020 gate). Gain: none on the dominant term. Reject.

## The hybrid proposal

**RECOMMENDATION: reject as a test-speed intervention** (not merely postpone). Its JIT half buys tenths of a second against the measured baseline; its interpreter half removes the dominant cost only by no longer testing the code generator, which is the active work. This says nothing about the owner-reserved long-term architecture question (the "one semantic spine" D1, file 02); if an interpreter ever becomes the reference semantics, that is an architecture decision, not a test-speed one, and should not be smuggled in through test latency.

## Loop distinctions

- **Cold compiler-edit loop** (current situation): DLL rebuild resets every cache (FACT: G-005); cost = 10.7-59.2 s/file. Only options 1, 2, 3, 5 touch it.
- **TML-source edit loop**: warm runs are already 2.6-3.5 s (FACT: G-005), dominated by the 2.3 s fixed overhead; option 4 is the lever.
- **Warm execution**: link+spawn+run ≈ 0.2-0.8 s/suite; options 6-8 work here and only here.
- **Result-cache hits**: 2.06-2.13 s, almost entirely the DLL CRC (G-004).

## Cheapest discriminating experiment (fits one hour, runs on owner's machine inside the project folder)

Steps, in order:
1. Same-machine, same-input baseline: rerun the three G-003 files cold with the current debug build and the exact G-003 logging command; confirm 10.7/15.6/59.2 s reproduce within noise. Cache control: `--no-cache` with incremental and object caches deleted before each leg.
2. Force the stdlib fast-path on for the tiny file (override the 32-file threshold via the existing flag if present, else a temporary constant), same cache controls. Metric: wall, IR-generation time, lines of IR emitted. Correctness: identical test pass/fail counts and identical object-cache miss behaviour.
3. Rebuild the compiler release via `scripts\build.bat` only if steps 1-2 leave time; otherwise defer. If built, rerun the same three files cold.

Thresholds and predictions (all labelled PREDICTION): (a) fast-path on the tiny file cuts wall from ~10.7 s to under 5 s if library bodies dominate; if it stays above 8 s, the cost is re-parsing/startup instead and library reuse drops in my ranking while profile-driven IR fixes rise. (b) Release build delivers ≥1.5x on the same files; below 1.2x proves the July factor does not transfer today (the G-007 uncertainty). Correctness check for both legs: same pass counts, no `[X002]` timeout on `readable_stream`.

Evidence that changes my ranking: a CPU profile showing text printing/parse-back (G-021) dominates would move "fix IR emission mechanism" to rank 2 ahead of reuse; a profile showing library-body codegen dominates confirms reuse at rank 2; a release factor under 1.2x demotes option 1.

## Uncertainties I flag

Library reuse preserves codegen coverage only partially (generics, G-023); text emission explains CPU time is unproven without a profile (INFERRED in file 01); "JIT cannot help" is true for cold runs but JIT could shave the 0.2-0.8 s warm tail — still not worth the G-025 risk; the historical optimised-build factor is a DOC figure 55 commits stale (G-007, medium confidence).
