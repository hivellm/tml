Local declaration repair now. A1 produced original probe type line, and A2 repeats same unaligned rule; bounded helper used only by A1/A2 fixes reproduced reservation defect without claiming access, copy, crash, imported-enum, or MIR correctness. **FACT** file 14, G-190, G-192, G-194, G-195.

**RECOMMENDATION:** Add shared recursive LLVM-type-text layout helper. Call only from A1 and A2. Variant reservation = `max(old_extent, padded_declared_field_extent)`. Do not alter A3, A4, A5, access code, drop code, `when` slot, MIR, or existing size functions.

**FACT:** Original local non-generic probe line came from A1 by source/IR inference. A1 gives 16 field bytes for `(I32, I64, I32)` while LLVM field layout occupies 24 bytes. **FACT** file 14, G-190.  
**FACT:** Constructor and matcher use literal field structs; original probe uses same `{ i32, i64, i32 }` shape for both. **FACT** file 14, G-192.  
**HYPOTHESIS:** A1/A2-only repair meets local allocation/access agreement for declared, locally emitted enums and generic instances. It does not establish same claim for A3/A4/A5 producer paths.

## Helper policy

**RECOMMENDATION:** Helper returns `(size, alignment)` for supported emitted LLVM type text: scalar integers, floats if emitted, pointers, arrays, literal structs, and safely resolved named types already represented in available generator metadata. Literal structs: recursively align each member, add member size, round final extent to max member alignment.

**RECOMMENDATION:** Keep `max(old_extent, padded_extent)`. This is conservative: no payload reservation shrinks, including shapes where old approximation over-reserves narrow fields.

**FACT:** A3 currently over-aligns `i8` and `i16` to 8, while A1/A2/A4 do not align fields. **FACT** file 14, G-190, G-191.  
**HYPOTHESIS:** `max` avoids new ABI/layout shrinkage for types accidentally depending on old over-reservation. It does not make all producer rules consistent.

**RECOMMENDATION:** Unknown or unresolved named types must not receive guessed recursive layout. Return “unsupported” and retain old extent, with diagnostic test coverage gap recorded. Do not silently treat unknown named type as 8 unless existing A1/A2 behavior already does so and test shows it is required.

**FACT:** Existing text-size functions disagree and one falls through to 8 bytes for an enum known only by emitted type line. **FACT** file 14, G-191.  
**RECOMMENDATION:** Named type resolution must distinguish known emitted layout from unresolved name. If helper cannot establish size and alignment, no repair claim for that case.

**RECOMMENDATION:** Reject helper support for field alignment above payload carrier capacity unless representation is separately changed. `i128` needs alignment 16, while enum carriers provide payload alignment 4 or 8. Keep such cases unsupported, or prove emitted representation has sufficient alignment before accepting them.

**FACT:** Target datalayout gives `i128` alignment 16; enum payload carriers align only to 4 or 8. **FACT** file 14, G-191.  
**HYPOTHESIS:** Increasing reserved bytes alone cannot correct misalignment of a 16-aligned payload field.

## Minimal pre-patch baseline

**RECOMMENDATION:** Before patch, run three builds and three runs each, same machine and typed literals, for:

1. Original enum corruption probe and unchanged struct controls.
2. `layout_hb`: non-generic affected mixed-width cases plus `(I32, I64)` control and competing-largest-variant case.
3. `layout_hg`: generic affected `G[I64](I32, T, I32)` plus generic control `G2[I64](I32, T)`.
4. `layout_he`: tuple field and `(I8, I16, I8)`.
5. One explicit `ref` access variant for affected non-generic case, preserving direct-read case too.

Keep originals byte-identical. New drivers stay in `.sandbox/`. Capture IR, allocation extent, literal access layout, copy operation if present, predicates, sentinels, stderr, and exit status.

**RECOMMENDATION:** This is minimal discriminator. It distinguishes A1 versus A2, plain mixed-width versus tuple recursion, small-width carrier transition, and direct versus reference access. Do not defer patch for imported producer probes: they test A3/A4/A5 boundary, not whether A1/A2 local repair is warranted.

**FACT:** A1 and A2 use same unaligned field-sum rule; original probe is A1. **FACT** file 14, G-190.  
**FACT:** Tuple fields are counted without padding by current functions. **FACT** file 14, G-191.  
**FACT:** Imported/named producer selection remains unmeasured among A3/A4/A5. **FACT** file 14, G-190.

## Predictions recorded before execution

“Baseline” means current v0.3.95 source/binary identity after required identity check. “Post-repair” means only bounded A1/A2 helper patch.

### Original enum and unchanged struct controls

**HYPOTHESIS — baseline allocation/access/copy:** Original enum reserves `{ i32, [2 x i64] }`; field access uses `{ i32, i64, i32 }`; no enum-sized `memcpy` appears in original probe IR. Struct controls retain baseline IR/layout.  
**FACT:** This is established for original probe IR, except runtime behavior. **FACT** file 14, G-194.

**HYPOTHESIS — baseline runtime/sentinels/exit:** Original enum loses or corrupts payload/sentinel predicate on every repeated run; unchanged controls pass. Crash remains possible but is not attributed to reservation defect.

**HYPOTHESIS — post allocation/access/copy:** Original enum line becomes `{ i32, [3 x i64] }`; field access remains `{ i32, i64, i32 }`; symbolic dependent uses remain unchanged except version lines.  
**FACT:** Derived expected line and symbolic-use property. **FACT** file 14, G-194.

**HYPOTHESIS — post runtime/sentinels/exit:** All original enum field, size, offset, copy-stage if any, and sentinel predicates pass in all three runs; exit status is 0 in all three. A surviving crash disproves crash-removal prediction, not allocation repair.

**HYPOTHESIS — post controls:** Unchanged struct controls retain allocation/access/copy agreement, all predicates, sentinel integrity, stderr behavior after tracker-warning-only normalization, and exit 0 in all three runs.

### Added non-generic mixed-width cases

**HYPOTHESIS — baseline allocation/access/copy:** `(I8, I64, I8)`, `(I8, I64, I16, I32)`, and competing `Y(I8, I64, I8)` reserve `[2 x i64]`, while declared-field access reaches a 24-byte literal layout. `(I32, I64)` and competing `X(I64, I64)` fit current reservation.

**HYPOTHESIS — baseline runtime/sentinels/exit:** Affected final fields fail readback or corrupt leading sentinel in at least one stage; trailing-sentinel behavior remains uncertain; process exit may crash. Controls pass.

**HYPOTHESIS — post allocation/access/copy:** Affected cases reserve `[3 x i64]`; controls retain `[2 x i64]`; accesses fit reservation. If explicit enum copy exists, copied value preserves all fields.

**HYPOTHESIS — post runtime/sentinels/exit:** Every field predicate and both sentinels pass, stderr matches baseline apart from tracker warnings, and exit is 0 in all three runs.

### Added generic mixed-width cases

**HYPOTHESIS — baseline allocation/access/copy:** `G[I64](I32, T, I32)` is emitted by A2 as `[2 x i64]`; `G2[I64](I32, T)` is control `[2 x i64]`. Affected generic access reaches 24-byte field layout.

**HYPOTHESIS — baseline runtime/sentinels/exit:** Affected generic case reproduces missing/corrupt final field; generic control passes. Exit remains uncertain.

**HYPOTHESIS — post allocation/access/copy:** A2 changes affected instance to `[3 x i64]`; generic control unchanged. Access and any tested copy fit extent.

**HYPOTHESIS — post runtime/sentinels/exit:** Affected generic predicates and sentinels pass in every run; exit 0 in every run.

### Tuple and small-width cases

**HYPOTHESIS — baseline allocation/access/copy:** Tuple `(I32, I64, I32)` field reserves `[2 x i64]` despite 24-byte inner extent. `(I8, I16, I8)` reserves `i32`, while field access has extent 6 bytes.  
**FACT:** Current calculation rules support these emitted-shape predictions. **FACT** file 14, G-190, G-191.

**HYPOTHESIS — baseline runtime/sentinels/exit:** Tuple final element and small-width third field fail in at least one runtime stage; sentinel and crash outcomes remain uncertain.

**HYPOTHESIS — post allocation/access/copy:** Tuple becomes `[3 x i64]`; small-width becomes `i64`; all accessed bytes fit allocation.  
**HYPOTHESIS — post runtime/sentinels/exit:** All tested values and sentinels pass, exit 0, all three runs.

### Reference access

**HYPOTHESIS — baseline:** `ref` read uses same declared-field layout as direct match/read, or compiler rejects driver. If accepted, affected reference case exposes same reservation shortfall.  
**HYPOTHESIS — post:** If accepted and access remains declared-layout based, all reference predicates and sentinels pass in all three runs, exit 0.

**RECOMMENDATION:** Rejection by checker is “unsupported reference probe,” not patch failure. Record emitted IR or checker diagnostic.

## Pass/reject/incomplete

**RECOMMENDATION:** Pass local repair only if all apply:

- Every supported affected A1/A2 case shows allocated payload extent at least accessed field extent.
- Every tested copy preserves required payload fields.
- All runtime predicates and sentinel checks pass in all three runs per case.
- Every run exits 0.
- Unchanged controls preserve expected IR/layout and runtime behavior.
- Original and new inputs, compiler identities, commands, IR, stdout/stderr, and hashes are retained.
- No unexplained IR diff outside changed enum type lines and permitted version lines.

**RECOMMENDATION:** Reject if any supported affected case retains allocation/access mismatch, corrupts copy/readback/sentinel, has nonzero exit, or any unchanged control regresses.

**RECOMMENDATION:** Mark incomplete if build fails, a probe is rejected before target path, producer attribution differs from A1/A2, unknown/named or >8-alignment fields are involved, reference case cannot reach codegen, or crash persists despite passing layout predicates. Incomplete is not success.

## Gate

**RECOMMENDATION:** Run reference gate before replacing sole compiler build. Explicitly exclude `compiler-tml/tests/` because `compiler-tml/` is frozen and cannot be built or used as validation anchor. Report resulting coverage gap: no self-hosted compiler test coverage and no claim of full-suite validation.

**FACT:** Most tests use AST generator, but `compiler-tml/tests/` belongs to `other` group. **FACT** file 14, G-195, G-197.

**RECOMMENDATION:** Reference and repaired gates use same authorized AST-path groups, same test files, same flags, same machine, and file-by-file comparison. Each command stays under one hour. Add regression files only after matched reference/repaired gate, then rerun changed group.

**HYPOTHESIS:** Matched gate regressions, if any, likely concentrate in enum-heavy AST-path cases; no predicted broad regression claim. Any file passing reference and failing repaired is gate failure until reproduced and explained.

Evidence changing position: A targeted baseline showing original local probe is not A1, A2 generic control/affected case emitted by another producer, helper cannot safely resolve emitted type text, or affected A1/A2 layouts already agree with accesses. Any of these changes choice to defer patch until producer/layout boundary probe resolves it.
