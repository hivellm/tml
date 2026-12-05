Position: choose B's shared recursive layout helper, called only from `gen_enum_decl` (A1) and `gen_enum_instantiation` (A2), reservation = max(today's value, padded extent of declared fields). Declaration-only local arithmetic cannot fix tuple fields, because all three existing size functions count a literal struct unpadded (**FACT**, file 14, G-191), so the tuple case discriminates the two options and only the helper covers it. Deferring the patch buys nothing: max() never shrinks a reservation, so wherever A3/A4/A5 win the first-writer race (**FACT**, G-190), the patch cannot regress them; producer probes (H10) run on the baseline in parallel and gate only scope claims, not the patch.

## Assessment of the helper policy (not assumed correct)

- **max(old, padded) is monotone.** No enum shrinks, so no path that is correct today becomes under-reserved. Since matching reads through the literal struct of declared field types (**FACT**, G-192), reserving at least the padded extent of declared fields removes reservation < read for that path. **HYPOTHESIS**: it also removes the store overflow for typed-literal construction, because construction stores through the argument-value types (**FACT**, G-192) and typed literals equal declared types.
- **Unknown/named type text.** If the helper meets a type it cannot size (named struct defined later, `%dyn.`, an enum known only by its line), it must return "unknown" and the caller must keep today's value for that variant, and the case must be logged as unsupported. Precedent for the failure mode: `compute_llvm_type_byte_size` silently returns 8 for an enum known only by its line (**FACT**, G-191, empty branch 1157-1163; H11). A silent small number inside max() is harmless for reservation but hides the gap; a silent small number used as a field offset inside the recursion is harmful. **RECOMMENDATION**: unknown anywhere in a variant's fields → whole variant falls back to today's rule, case reported.
- **i1/i8/i16 sizing.** Helper must take sizes and alignments from the emitted datalayout line (i8 1, i16 2, i32 4, i64/ptr 8, i128 16; **FACT**, G-191). **EXTERNAL (unverified)**: LLVM's alloc size for `i1` in memory is 1 byte; voice B should confirm the datalayout line has no i1 entry and that LLVM treats i1 alloc size as 1 on this target, since the two lambdas say 4 and the third says 1 (G-191).
- **Alignment above carrier capacity.** Payload align is 4 or 8 (G-190); a field needing 16 (i128) stays misaligned after the repair, by B's own reading (**FACT**, G-191: "not served, repair or not"). max() reserves enough bytes but cannot fix placement. Stays an explicit unsupported case; no driver may contain i128 and no claim may cover it.

## Chosen action and order

**RECOMMENDATION**, each execution request separately under one hour: (1) R1 added baseline: write, hash, run `layout_hb`, `layout_hg` with `layout_hc/hd/he` on v0.3.95, three builds, three runs, IR kept. (2) R2 reference gate on v0.3.95, split into per-batch requests, before any patch build, because there is one build tree (**FACT**, file 14, G-197 constraint; judge constraint: gate reference precedes replacement of sole compiler build). (3) R3 patch + `scripts\build.bat`, verify produced binary. (4) R4 matched validation on both original probes and all drivers, baseline protocol: originals byte-identical, typed literals, stderr kept, tracker-warning-only normalization, same machine, same inputs, three builds and three runs per case. (5) R5 gate on repaired compiler, file-by-file against reference. (6) R6 regression tests into tree only after gate batches, then rerun their group (**FACT**, G-197: a new file moves the 25-file cut).

**Gate exclusion.** Batches must exclude `compiler-tml/tests/` explicitly; frozen tree cannot serve as validation anchor. **FACT** (G-197, MEASURED): that folder holds 69 of the 101 `other` files. Resulting coverage gap: those 69 files unexercised on both compilers; the report must say "suite minus compiler-tml tests", never "full suite".

## Baseline predictions (v0.3.95, before patch)

- **Struct controls (Cycle 2 originals).** IR byte-identical across rebuilds; all predicates pass; exit 0, 9/9. Wrong if any predicate fails.
- **Original enum probe `Three`.** Type line `{ i32, [2 x i64] }` (A1's; **FACT**, G-190 INFERRED). Allocation/access disagreement: third field (offset 16, extent 24 > 16 reserved) fails readback wherever a copy lies between store and load. Sentinel integrity: trailing sentinel unchanged; leading sentinel's low bytes corrupted (60%, stack-layout dependent). Exit: crash in the majority of runs, as in Cycle 2 (**FACT**, 06-next-cycle-plan). Copy agreement: no memcpy carries the enum in this IR (**FACT**, G-194), so loss appears only where an enum value is stored between two named-type operations.
- **S1 `(I8,I64,I8)`, S2 `(I8,I64,I16,I32)`.** Both `{ i32, [2 x i64] }`; S1's third field, S2's third and fourth fields fail readback. Sentinels as for `Three`.
- **S3 `(I32,I64)` and S6 generic control.** Unchanged line, all predicates pass; they run first in their drivers.
- **S5 generic `V(I32,T,I32)` as `G[I64]`.** `[2 x i64]` (85%; A2 is a copy of A1's rule, **FACT**, G-190); fails as `Three`.
- **`Wrap` (tuple field).** `{ i32, [2 x i64] }`; third tuple element does not read 303. This is the discriminator between helper and local arithmetic.
- **`Small` `(I8,I16,I8)`.** `{ i32, i32 }`, 8 bytes; third field at byte 8 of an 8-byte value fails readback (70%).
- **`ref` access (B's H4 addition).** Read through `ref` shows the same corruption as direct read, because both go through declared-type GEPs (**FACT**, G-192). Wrong if `ref` and direct reads disagree on the same compiler: that is an access-path defect (H9 class), separate from reservation.

## Post-repair predictions

- **Allocation/access/copy agreement.** `Three`, S1, S2, S5, `Wrap` become `{ i32, [3 x i64] }` (32 bytes); `Small` becomes `{ i32, i64 }` (16 bytes) (**HYPOTHESIS**, derivation matches B's part 6 table). `S3`, `S6`, struct controls: IR identical except version lines. Any other changed IR line requires explanation before acceptance (G-194).
- **Runtime predicates.** All drivers: every predicate passes, 9/9 runs. Box size 48, trailing sentinel at offset 40 for the 32-byte shapes.
- **Sentinel integrity.** Leading and trailing sentinels intact in every run of every repaired driver.
- **Exit status.** Original probe exits 0 in 9/9 runs at 70% — lower than B's 85% (part 6, #14) because the crashing instruction was never located (**FACT**, 06-next-cycle-plan). If layouts agree and the crash persists: layout fix is verified, crash cause is not, and locating the crash precedes any further layout work. Layout fix is not crash-cause proof either way.
- **`ref` post-repair.** `ref` readback correct; disagreement with direct read rejects.
- **Hc/Hd (width-mismatched construction).** Keep part 5 predictions; if the checker accepts them, corruption persists post-repair, because construction stores through argument types (**FACT**, G-192) and the patch does not touch that. H6 stays explicit unsupported.

## Gate regression prediction (qualitative)

Reservations only grow; non-enum layouts untouched. Expect per-file results identical to reference in all batches, zero confirmed pass→fail flips. Possible flips in the favourable direction only (currently failing or crashing files exercising affected enum shapes; the four crashing `lib/core/tests` files are candidates — **HYPOTHESIS**). **EXTERNAL (unverified)**: stack growth from larger `alloca`s could perturb stack-layout-sensitive undefined behaviour elsewhere; B would check any pass→fail flip's IR for an affected enum before attributing.

## Thresholds

- **Pass**: driver IR diffs limited to predicted lines; all predicates and sentinels 9/9; exit 0 9/9; gate zero confirmed pass→fail flips (a flip rerun 3 times with its group, failing ≥2, is confirmed — matches B's threshold, file 14 reply C.4); controls byte-identical.
- **Reject**: any confirmed pass→fail flip; any control IR change beyond version lines; any driver predicate failure; `Small` still 8 bytes and passing (helper misapplied).
- **Incomplete**: reference gate unfinished before patch build (then do not build the patch); crash persists with layouts agreeing (record verified-local-repair, crash open); `layout_he` rejected by the checker (tuple case stays unsupported, coverage gap stated); any silent fallback to today's rule triggered in a driver (helper gap, reported).

## Evidence that changes my choice

- `layout_hi` baseline shows imported payload enums getting A5's `{ tag }` or A3/A4 lines in paths the drivers exercise (H10): widen boundary or defer for those paths before claiming imported enums fixed.
- Reference gate cannot complete first: defer patch, no exceptions.
- Helper cannot stay out of access code: fall back to declaration-only arithmetic, accept the tuple gap explicitly.
- Baseline `Wrap` or `Small` passes unexpectedly: defect model wrong; stop and re-derive before patching.
- H6 compiles and corrupts post-repair: construction path needs its own bounded repair; do not claim it here.
