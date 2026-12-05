**RECOMMENDATION:** Prefer declaration-side repair, provided inspection proves allocation and whole-value copies inherit corrected named enum type. Use bounded shared AST layout calculation only when declaration repair would duplicate missing layout logic or leave another producer active on tested local path inconsistent.

**RECOMMENDATION:** Treat local repair acceptance and repository gate completion separately. Neither successful payload readback nor disappearance of local crash establishes broader crash recovery.

## Repair boundary

**FACT — file 11, G-151:** `decl/enum.cpp:168-297` sums field sizes without padding. Construction in `expr/call_enum.cpp:734-751` and matching in `control/when.cpp:889-959` use `{ i32, i64, i32 }`. Whole-value loads, stores, returns and parameters use `%struct.Three`.

**HYPOTHESIS:** Correcting declaration payload extent can fix allocation, access containment and copy preservation without changing construction or matching. This depends on current source still emitting copies through corrected named type, without separate stale size constants.

**RECOMMENDATION:** Compute variant extent by aligning each field offset to its actual lowered alignment, adding its lowered size, then applying aggregate tail padding. Reserve maximum variant extent using existing payload representation. Preserve tag representation, field order and existing special cases. Do not hard-code extra slot for reproduced shape.

**RECOMMENDATION:** Keep existing aggregate GEPs unless inspection finds disagreement in lowered field types. Agreement means accesses fit allocated storage and copies preserve required fields; it does not require replacing LLVM aggregate GEPs with manually calculated offsets.

**FACT — file 11, G-153:** Other sizing rules exist in `core/llvm_types.cpp:864-909`, `decl/llvm_struct_decl.cpp:186-222`, and `mir_codegen.cpp:1735-1781`. Registry rule predicts different representation, but cross-unit disagreement was not measured.

**RECOMMENDATION:** Compare boundaries this way:

| Boundary | Decision |
|---|---|
| Declaration-side repair using existing trustworthy size/alignment support | Prefer when all tested local producers and copies consume corrected named type. |
| Shared AST variant-layout calculation | Prefer when existing support is absent, inconsistent, or another active local producer duplicates calculation. Keep helper limited to lowered variant layout and reservation requirements. |
| Migration of every AST producer and MIR | Defer. Existing evidence does not require this scope. |
| Access-side packing to fit old allocation | Reject. This changes established access layout instead of correcting demonstrated undersizing. |

**HYPOTHESIS:** Strongest risk is replacing visibly wrong summation with subtly wrong size/alignment lookup. Primitive reproducer could pass while nested, packed or special-representation payloads regress. Sharing wrong calculation would spread defect rather than remove it.

## Required inspection before patch

**RECOMMENDATION:** B should inspect current code, not rely on historical line numbers:

- Trace local declaration, constructor, `when`, assignment, parameter passing and return. Record actual emitted types and any explicit copy lengths.
- Identify size/alignment authority used for lowered field types. Check aggregate tail padding, nested types, packed types, variant maximum selection and payload-base alignment.
- Check empty variants, payload-free enums and special enum representations before changing common branch.
- Determine whether local declarations can be regenerated through registry or struct-declaration paths within same compilation.
- Inspect helper callers before extraction. Shared helper must not silently change unrelated producer behavior.
- Confirm current source and binary identities, shared-tree availability and absence of concurrent compiler edits.

**RECOMMENDATION:** If required payload alignment exceeds what current carrier guarantees, do not merely enlarge carrier. Record affected supported type and smallest separating probe; seek boundary decision before representation changes.

**FACT — `2026-12-05-cycle3-baseline.md`, sections “Result” and “Identity of the compiler” (no finding IDs assigned):** Committed baseline reproduces enum failures and unchanged struct controls. Compiler sources match `55f1bd2c`; recorded HEAD is `b8e5a5b5ddda5c12beed7c7e192be0480fb4be45`.

**RECOMMENDATION:** Reuse supplied baseline after verifying identities and retained artifacts. Rerun baseline only if identity or provenance differs. Do not substitute older uncommitted baseline.

## Runnable regression and matched validation

**RECOMMENDATION:** Preserve `layout_ha.tml`, `layout_probe.tml` and `layout_mod.tml` byte-for-byte. Original enum driver already exercises immediate matching, helper return, by-value parameter and boxed value with sentinels. Retain it as direct-build regression rather than replace it with smaller test that loses copy boundaries.

**RECOMMENDATION:** Add separate compact TML driver covering:

- Another affected primitive shape, `(I8, I64, I8)`.
- Unaffected enum shape `(I32, I64)`.
- Construction and matching of `Empty`.
- Competing payload variants, so reservation must select maximum padded extent rather than last variant or largest unpadded sum.

**FACT — file 11, G-153:** `(I8, I64, I8)` is predicted affected; `(I32, I64)` is predicted unaffected. Neither was run in recorded experiment.

**RECOMMENDATION:** Establish pre-patch results for added driver before rebuilding compiler. Use explicit integer types, helper return and by-value readback. Keep original drivers unchanged. If patch touches nested-layout handling, add corresponding nested case before accepting that expanded boundary; otherwise defer it.

**RECOMMENDATION:** Defer generic enums, imported enums, enum reference access, cache mode, precompiled libraries and MIR. Existing imported packed-struct and struct-reference controls remain mandatory; deferral concerns new enum paths, not removal of existing controls.

**RECOMMENDATION:** Use unchanged direct-build commands for original drivers:

```text
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache
build/debug/F.exe
```

**RECOMMENDATION:** Match baseline’s three build pairs and three runtime repetitions per executable. Preserve pre-repair artifacts before outputs are regenerated. Keep scratch under `.sandbox/`; retain regression source and exact invocation durably in project.

**FACT — file 11, G-154:** AST attribution came from emitted section comments and first-line form, not `source_filename`. Executable hashes varied despite identical IR.

**RECOMMENDATION:** Attribute repaired artifacts using same source-backed markers. Record hashes for provenance, not as executable determinism criterion. Direct-build regression uses user-program build path; any additional `tml test` adaptation is separate evidence until B establishes its routing. Do not use test-only layout workaround.

## Preregistered predictions

**HYPOTHESIS:** With existing carrier retained and allocation corrected, declaration becomes:

```llvm
%struct.Three = type { i32, [3 x i64] }
```

Predicted enum allocation and whole-value copy extent become **32 bytes**. Payload starts at **8**; field ranges relative to enum remain **[8,12)**, **[16,24)** and **[24,28)**. These predictions derive from recorded datalayout and field layout in file 11, G-151, and corrected carrier shape already predicted in G-153. Any shorter copy, out-of-range access or different representation falsifies this specific prediction and requires explanation before acceptance.

**HYPOTHESIS:** Under that representation, `HaBox` becomes **48 bytes**, enum stays at offset **8**, trailing sentinel moves to **40**. These are derived predictions from file 12’s `HaBox` definition and file 11, G-151—not measurements.

**HYPOTHESIS:** Original enum’s **16 predicates** will pass in every repetition: fields read **101, 202, 303**, and sentinels retain source values **1229782938247303441** and **2459565876494606882**. Any differing predicate falsifies prediction. Expected values and predicate count come from file 12, `layout_ha` source and output; underlying defect is file 11, G-152.

**HYPOTHESIS:** Struct controls retain **90 passing predicates**, unchanged reported sizes/offsets and exit **0** in every repetition. Any difference falsifies prediction. Baseline: file 11, G-150, and Cycle 3 baseline “Result.”

**HYPOTHESIS:** Local enum executable exits **0** after repair. Any nonzero exit falsifies exit prediction, even if all field checks pass. This is separate from layout prediction; crash cause remains unlocated according to file 11, G-152, and Cycle 3 baseline “What this baseline is and is not.”

## Metrics and decision thresholds

**RECOMMENDATION:** Record per case:

- Compiler commit, source diff, loaded binary identities, input hashes and exact commands.
- Build duration, build status, emitted datalayout and generator evidence.
- Enum allocation extent/alignment, payload start, field access ranges and access alignment.
- Copy representation or explicit length at each tested copy boundary.
- Every predicate, sentinel value, process exit, timeout and raw output.
- Changed source files, changed producer sites and deferred paths.

**RECOMMENDATION:** Accept local repair only with no out-of-bounds field intervals, no violated access alignment, no missing payload bytes across copies, all expected predicates passing on every repetition, successful exits and no supported-control regression. This follows plan 06, “Validation contract to lock before execution.”

**RECOMMENDATION:** Reject candidate for any measured layout mismatch, field loss, sentinel corruption, control regression or nonzero probe exit. If layout passes but crash persists, report “layout agreement verified; runnable repair rejected.” Do not hide useful layout result or claim complete repair.

**RECOMMENDATION:** Mark validation incomplete for missing baseline artifacts, blocked build, uncertain generator attribution, stale executable risk, missing repetitions or elapsed experiment budget. Preserve partial evidence; do not convert incomplete into pass.

**RECOMMENDATION:** Preserve raw memory-tracker output. Normalize only documented warning lines for matched comparison, and record warning counts separately. New warning behavior requires explanation; filtered output is not clean-runtime proof.

## Full gate and stopping boundary

**RECOMMENDATION:** Keep inspection/build, matched validation and full-gate batches as separately bounded experiments under owner’s hour limit. Build compiler only through `scripts\build.bat`; verify rebuilt binary contents or compile/link evidence, not wrapper status alone.

**RECOMMENDATION:** Treat request’s prior full-run duration as scheduling warning. B should inspect actual gate enumeration, filtering and resume support before choosing commands. Partition full gate into supported bounded batches only if their combined manifest preserves every required test, gate check, configuration and relevant shared setup. Freeze compiler identity across batches and reconcile scheduled versus completed cases.

**RECOMMENDATION:** If batching changes required suite semantics, or actual runner cannot complete gate under bounded scheduling, report exact blocker and leave repository gate incomplete. Do not waive gate, silently omit cases or declare project stabilization from local success.

## Evidence that changes position

**RECOMMENDATION:** Move from declaration-only repair to shared AST helper if inspection finds another producer active on local path, inconsistent field-size support, or copy constants independent of declaration.

**RECOMMENDATION:** Widen boundary only after concrete supported case demonstrates inadequate payload alignment or conflicting representations. Stop for new decision if safe repair exceeds local scope.

**RECOMMENDATION:** Retain declaration-only preference if corrected declaration automatically changes allocation and copies, emitted accesses remain contained, added cases pass, and controls remain unchanged. Broader suite crash attribution still requires separately located failing instruction and causal evidence.
