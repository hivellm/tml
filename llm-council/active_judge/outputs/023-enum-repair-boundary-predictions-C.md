**RECOMMENDATION:** Choose B’s shared recursive layout helper, called only from A1/A2, with explicit unsupported results rather than guessed layouts. Collect discriminating baseline first, and complete authorized reference gates before replacing sole compiler build. **HYPOTHESIS:** This repairs tested reservation/copy disagreement; it does not establish crash cause.

## Boundary and helper requirements

**FACT — file 14, G-190–G-192:** A1/A2 omit padding between fields; literal tuples also lack recursive padded sizing. Construction and matching agree on declared-width typed literals in original probe. This supports declaration-side repair without changing access code.

**RECOMMENDATION:** Reject scalar-only local arithmetic repair. It leaves supplied tuple case unresolved or requires duplicate recursive logic in A1/A2. Keep helper callers restricted to those sites; leave existing size functions and their other callers unchanged.

**RECOMMENDATION:** Treat helper as untrusted until its results agree with emitted layouts. Require explicit success/unsupported status, size, and alignment. Check nested literal structures, array element stride, tail padding, malformed type text, arithmetic overflow, and recursive named-type cycles. Do not introduce another silent fallback to pointer size.

**FACT — file 14, G-191:** Existing named-type sizing is approximate; emitted enum types can fall through to an assumed extent. Announced `i128` alignment exceeds alignment supplied by current carriers.

**RECOMMENDATION:** Resolve named types only from available, complete representation data whose layout helper can calculate recursively. Unknown names, incomplete definitions, unsupported type syntax, and cycles must remain explicit unsupported cases. Retaining old reservation for such cases may preserve existing behavior, but must not count as repaired or validated.

**RECOMMENDATION:** Do not claim helper supports fields requiring alignment above carrier capacity. Larger reservation alone cannot supply missing alignment. Record this boundary without changing carriers or expanding architecture.

### Assessment of `max(old extent, padded extent)`

**FACT — file 14, G-190–G-191:** Old calculations sometimes overestimate narrow-field layouts and disagree about primitive sizes.

**RECOMMENDATION:** Accept `max` as conservative compatibility policy for supported A1/A2 layouts. Calculate padded extent for every variant before taking enum maximum; otherwise competing variants can hide padding-sensitive variant.

**HYPOTHESIS:** This policy avoids shrinkage while covering reproduced under-reservation. It does not establish canonical layout, compatibility across producer sites, correct alignment, or correctness of named-type estimates. A guessed “padded extent” remains unsafe despite `max`.

**FACT — file 14, G-190:** A3/A4/A5 can emit different representations, and first producer wins.

**RECOMMENDATION:** Require artifact-backed A1/A2 attribution for new local/generic probes. Imported producer discovery need not block this restricted repair unless those producers actually win for intended validation cases. Do not describe outcome as general enum repair.

## Predictions recorded before execution

**HYPOTHESIS — prediction scope:** Predictions below apply to declared-width typed literals, AST path, ordinary named aggregate copies, and reference reads without intervening affected copies. Intrinsic byte-copy operations, drop behavior, and oversized `when` results are excluded.

**FACT — file 14, G-194:** Original probe’s copies use named aggregate types, not explicit enum byte counts. Expected repair changes enum type line; dependent extents follow symbolically.

### Allocation, access, and copy predictions

**HYPOTHESIS — baseline and post-repair predictions:** Expected carriers below follow source-derived layouts in `2026-12-05-voice-b-predictions.md`, part 6; underlying source findings are file 14, G-190–G-191. Any different carrier falsifies corresponding prediction and requires producer/layout investigation.

| Case | Baseline prediction | Post-repair prediction |
|---|---|---|
| Original struct controls | Allocation, access, and named copies agree. | Representation and agreement remain unchanged. |
| Original `Three(I32, I64, I32)` | `[2 x i64]` payload under-reserves fields; named copies omit required trailing payload. | `[3 x i64]` payload covers fields and named copies. |
| Non-generic `(I8, I64, I8)` | Same reservation/copy defect. | `[3 x i64]` payload covers fields and copies. |
| Non-generic `(I8, I64, I16, I32)` | Same reservation/copy defect. | `[3 x i64]` payload covers fields and copies. |
| Competing `X(I64, I64)` / `Y(I8, I64, I8)` | `X` fits; `Y` does not. | Both fit `[3 x i64]` payload. |
| Generic `V(I32, T, I32)` with `I64` | A2 emits same deficient representation as original. | `[3 x i64]` payload covers fields and copies. |
| Non-generic and generic `(I32, I64)` controls | `[2 x i64]` payload already suffices. | Representation remains unchanged. |
| Tuple field `(I32, I64, I32)` | Tuple’s padded extent exceeds reserved payload. | Recursive layout produces `[3 x i64]` payload. |
| Small-width `(I8, I16, I8)` | `{ i32, i32 }` cannot contain final accessed field. | `{ i32, i64 }` contains fields and copies. |

**HYPOTHESIS — original numeric predictions:** Repaired `Three` occupies 32 bytes, `HaBox` occupies 48 bytes, and trailing sentinel starts at offset 40. These are predictions derived in file 14, G-194, not measurements.

**HYPOTHESIS — reference prediction:** A direct read through `ref` uses same field layout as matching. Before repair, it can recover stored fields without proving reservation safety; after repair, required access range fits allocation. A different reference access layout falsifies this prediction and reopens access-side investigation.

### Runtime, sentinels, and exit predictions

**HYPOTHESIS — baseline controls:** Original struct controls and added non-generic/generic controls pass every field and sentinel predicate and exit successfully. Any failure falsifies control prediction and blocks treating subsequent driver stages as clean evidence.

**HYPOTHESIS — baseline affected cases:** Original enum, added mixed-width cases, generic affected case, tuple case, and small-width case each fail at least one field predicate after an intervening named copy. Competing-variant driver preserves `X` but loses required data from `Y`. Universal success across repeated copy stages falsifies these runtime predictions, even if IR still proves under-reservation.

**HYPOTHESIS — baseline reference reads:** Direct reference reads before affected copies recover fields. Reference reads after copies expose same lost fields as ordinary matching. Failure before copying would falsify this prediction and distinguish additional access or construction defect.

**HYPOTHESIS — baseline sentinels:** Original enum reproduces sentinel corruption. For added boxed cases, trailing sentinel remains intact; no fixed replacement value or fixed leading-sentinel corruption pattern is predicted. Any changed trailing sentinel falsifies that narrower prediction. Leading-sentinel outcomes must still be reported separately, not absorbed into field-predicate totals.

**HYPOTHESIS — baseline exit:** Original enum exits unsuccessfully; controls exit successfully. Added affected drivers also exit unsuccessfully. Successful exit falsifies affected-driver exit prediction but does not establish memory safety or predicate success.

**HYPOTHESIS — post-repair runtime:** Every supported typed-literal case passes every field predicate, including copy and reference stages; both sentinels remain intact; every process exits with status 0. Any contrary result falsifies corresponding prediction. Expected local threshold is no failures across three builds and three runs per build, as required by judge’s protocol.

**RECOMMENDATION:** Record layout agreement, field predicates, sentinel predicates, stderr, and exit status as separate columns. A surviving crash with corrected layout rejects runnable completion; it does not disprove measured reservation repair. Crash disappearance does not locate crashing instruction.

## Minimal added baseline

**RECOMMENDATION:** Before patching, collect these separating observations:

- Attribute winning producer for local non-generic and generic affected cases.
- Compare allocation, accessed range, and named-copy extent for affected cases and unchanged controls.
- Include competing variants, tuple field, and small-width carrier transition.
- Read through `ref` both before and after named copy.
- Keep field and sentinel observations distinct from exit status.

**RECOMMENDATION:** These observations discriminate scalar-only repair from recursive repair and expose whether intended local/generic boundary is wrong. An imported-producer probe is necessary only if producer attribution remains unresolved or named imported layout becomes required for helper’s supported scope. Otherwise leave imported behavior open.

**RECOMMENDATION:** Keep originals byte-identical and hash them. Put added drivers and artifacts in `.sandbox/`; use explicit typed literals. Preserve raw stdout and stderr. Normalize only tracker warnings in derived comparisons; retain raw logs and explain every other difference.

## Bounded execution requests

**RECOMMENDATION:** Execute sequentially, with each request capped at one hour. Stop and report incomplete work at cap; do not bundle B’s reference-gate proposal into one request.

1. **Baseline request:** Verify compiler identity, preserve original hashes, create added drivers, and collect baseline IR and runtime records. Use three builds and three runs per build for each case. Split into further requests if needed.
2. **Reference-gate requests:** Run authorized matched batches on existing compiler before patch build. Each batch and each repeat is separately bounded. Preserve exact membership, flags, inputs, results, and compiler identities.
3. **Patch request:** Add bounded helper and A1/A2 calls only. Build exclusively through `scripts\build.bat`; verify produced executable and DLL identities rather than wrapper status.
4. **Matched-probe requests:** Repeat baseline protocol on same machine and byte-identical inputs. Review original IR diff against file 14, G-194; explain every additional changed line.
5. **Matched-gate requests:** Repeat reference batches with same membership and flags. Add permanent regression files only afterward, then rerun affected group in another bounded request.

### Frozen-tree exclusion and coverage

**RECOMMENDATION:** Explicitly exclude `compiler-tml/` from discovery selections, compilation, execution, and validation anchors. B’s proposed inclusion of `compiler-tml/tests/` is unauthorized.

**FACT — file 14, G-197:** Frozen-tree tests share `other` group with permitted tests. Filtering changes membership before programs are partitioned.

**RECOMMENDATION:** Reconcile suite lists against authorized universe, not full discovered suite. Excluding frozen files changes `other` program composition; preserve that same authorized composition before and after repair. Report resulting frozen-tree coverage gap and regrouping difference. Do not claim full-suite equivalence.

**FACT — file 14, G-197:** Whole-group batching otherwise preserves program membership, but changes concurrent workloads.

**RECOMMENDATION:** Use same grouping and concurrency settings for matched gates. Probe commands must retain user-program code path through `tml build --stage=parser:cpp` or authorized `tml test` route with artifact-backed attribution. Batch scheduling differs from monolithic suite execution; disclose that distinction.

## Decision thresholds and position changes

**RECOMMENDATION — pass:** Require allocation/access/copy agreement for supported cases, every field and sentinel predicate passing, successful exits throughout required repetitions, unchanged controls, and no unexplained matched-gate regression.

**RECOMMENDATION — reject:** Reject candidate for any supported layout mismatch, control regression, failed predicate, changed sentinel, unsuccessful post-repair exit, or explained patch-caused gate regression.

**RECOMMENDATION — incomplete:** Missing baseline, unsupported layout, uncertain producer, blocked build, uncompleted repeats, unexplained gate difference, or time-cap interruption means incomplete validation—not success. Frozen-tree exclusion remains declared coverage limit even when authorized gate passes.

**HYPOTHESIS — matched gates:** Existing passing controls remain passing; enum-sensitive tests may improve; unrelated existing failures persist. No new reproducible regression is predicted. Any newly failing previously passing file falsifies that prediction. Follow B’s proposed group rerun rule: any failure in three additional matched runs keeps gate open.

**RECOMMENDATION:** Change choice to targeted producer probes if A3/A4/A5 wins intended local/generic cases, or necessary named layout cannot be resolved safely. Narrow support rather than guess if helper cannot handle supplied recursive cases within bound. Access-type disagreement, surviving corruption with sufficient reservation, or unexpected copy sizing would reopen diagnosis without authorizing architecture expansion.
