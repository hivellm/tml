**RECOMMENDATION:** Prefer declaration-side repair only after B verifies lowered layout, payload alignment, and every active local declaration producer. Require small added regression coverage; reject F’s unchanged-probes-only position. Keep layout success, runnable-repair acceptance, and repository-gate completion separate.

### Evidence and scope

**FACT — attached `020-enum-repair-proposals-D.md`, “Repair boundary,” citing file 11, G-151:** Reported defect is undersized declaration versus aggregate-based accesses; reported whole-value operations use `%struct.Three`. Underlying file 11 is not attached here, so these are proposal-reported findings, not independently inspected evidence.

**FACT — `tasks.md`, items 1.4–1.6; `06-next-cycle-plan.md`, “Question” and “Starting evidence”:** B’s task reading includes generic enums, shared reservation/offset authority, added shapes, and cross-unit/reference investigations. Council plan asks bounded local repair and warns against scope expansion.

**RECOMMENDATION:** Read item 1.4 as B’s proposed implementation scope, not independent evidence that generic lowering needs changes or that offset generation must be rewritten. Judge must reconcile broader task wording with bounded scope before completion can be claimed. Deferred task items remain open; local success cannot check them off.

### Strongest objections to both boundaries

**HYPOTHESIS:** Strongest objection to declaration-only repair is false confidence in existing size/alignment support. Aligning primitive field sizes can fix retained example while still disagreeing with actual lowered nested, packed, array, or special-representation types. Increasing capacity also cannot repair insufficient payload-base alignment.

**RECOMMENDATION:** Do not copy registry arithmetic “verbatim,” as A proposes, until B verifies its field-type mapping, size semantics, alignment semantics, tail padding, and fallback behavior. Agreement on retained primitive shape establishes neither general correctness nor safe reuse.

**HYPOTHESIS:** Another active declaration producer, cached declaration, intrinsic calculation, or explicit copy length could preserve old representation despite corrected `enum.cpp`. This dependency matters more than source-file count.

**HYPOTHESIS:** Strongest objection to shared AST helper is that sharing can centralize wrong arithmetic and enlarge affected paths without gaining layout authority. Registry callers may receive different type information or run before required definitions exist.

**RECOMMENDATION:** Reject E’s “barely larger” cost claim until caller/interface inspection establishes it. Reject F’s proposed fallback that makes construction and matching consume calculated offsets unless B finds actual access disagreement. Existing aggregate GEPs need no manual-offset replacement merely to make repair look shared.

**RECOMMENDATION:** Use narrow shared calculation only if verified local producers need it or trustworthy calculation cannot otherwise be reused. Do not migrate registry, generic, or imported behavior silently. Any newly affected path needs explicit scope and evidence.

### LLVM DataLayout feasibility

**FACT — project context, “The project”; E, “Options”:** Compiler emits LLVM IR as text. E proposes helper using module `DataLayout::getStructLayout`, conditional mainly on initialization order.

**HYPOTHESIS:** Text emission may mean AST emitter has no corresponding in-memory LLVM module, LLVM types, or accessible DataLayout object. Checking initialization order alone is insufficient.

**EXTERNAL (unverified):** LLVM DataLayout APIs can ordinarily calculate aggregate layout from LLVM type objects and target layout information. B must verify actual vendored API, linked libraries, headers, ownership/lifetime requirements, and representation of emitted types before treating this as available here.

**RECOMMENDATION:** B must inspect:
- Text-emitter interfaces and existing LLVM API dependencies.
- Source and consistency of emitted target datalayout.
- Whether exact lowered field types already exist as LLVM objects.
- Handling of named, recursive, unresolved, and packed types.
- Build configuration showing required API belongs to compiler artifact.

**RECOMMENDATION:** Do not introduce parallel text-to-LLVM type reconstruction for this repair. If existing machinery cannot support query narrowly, prefer verified existing layout support or report blocker.

### Factual and logical corrections

**FACT — A, “Hypothesis”; C, “Conditional predictions”:** A reports aligned field accumulation of 20 bytes and calls remaining capacity “4 bytes slack”; C distinguishes padded aggregate extent of 24 bytes. These numbers come from proposal-reported G-151/G-153.

**RECOMMENDATION:** Distinguish field-data end from aggregate allocation extent. Remaining bytes are tail padding relative to reported aggregate layout, not evidence that full aggregate needs only 20 bytes.

**FACT — E, P1 and P2:** E predicts IR changes only in enum type/version lines while also predicting changed `size_of` and enclosing-field offsets.

**HYPOTHESIS:** If those intrinsics emit numeric constants, corrected enum size and enclosing offsets necessarily change corresponding IR constants. Further size-dependent lowering may change too. If intrinsics remain symbolic expressions, some textual operands may remain unchanged; B must inspect actual baseline IR.

**RECOMMENDATION:** Reject P1 as justified acceptance whitelist. Replace it before execution with source-backed expected differences: enum declaration, dependent size/offset constants, and verified size-dependent operations. Preserve access aggregate shape unless inspection requires otherwise.

**RECOMMENDATION:** An additional IR difference falsifies E’s exact P1 prediction. It does not reject repair unless difference exposes incorrect layout, unexplained behavior, or forbidden scope expansion. Conversely, few changed lines do not prove correct repair.

**FACT — E, P2:** E assigns unchanged values to stale binary and other unexpected values to another sizing rule.

**RECOMMENDATION:** Treat those as possible explanations, not diagnoses. Wrong arithmetic, intrinsic lowering, stale artifacts, or another producer require separating evidence.

**FACT — E, “Options” and “What changes my position”:** E presents literal-struct payload representation as necessary response to excessive payload alignment.

**RECOMMENDATION:** Insufficient carrier alignment would establish representation blocker, not uniquely establish literal-struct solution. Multiple variants still require common representation. Stop for scope decision rather than preselecting replacement.

### Minimum added regression coverage

**RECOMMENDATION:** Retain original enum, struct, and imported-control sources unchanged. Reject F’s sufficiency claim for changed rule: original example validates reproduced instance, not maximum selection or preservation of unaffected enums.

**RECOMMENDATION:** Use compact separate driver covering:
- Another affected primitive shape, `(I8, I64, I8)`.
- Unaffected shape, `(I32, I64)`.
- Four-field mixed-width variant required by B’s item 1.5.
- Competing variants chosen so maximum required padded storage cannot be selected correctly from unpadded sums alone.

**RECOMMENDATION:** Combine mixed-width and maximum-selection coverage where inspected layouts permit it. Assert every field and both sentinels, including return and by-value readback. Establish baseline first; do not assume proposed affected shape necessarily fails observably.

**FACT — `tasks.md`, item 1.5:** B’s regression task explicitly includes additional narrow/wide/narrow and four-field shapes.

**RECOMMENDATION:** This supports task reconciliation, not independent technical proof that cases suffice. Add empty-variant coverage if touched branch handles empty variants; add supported aggregate coverage if utility changes aggregate behavior. Otherwise defer broader cases explicitly.

**RECOMMENDATION:** Keep direct user-program build path authoritative. Placement under `compiler/tests/compiler/regression/` does not prove runner uses same path. Any `tml test` integration requires separate routing inspection and cannot replace matched direct builds.

### Persistent crash and acceptance classification

**FACT — `06-next-cycle-plan.md`, “Validation contract”; D, “Metrics and decision thresholds”:** Successful process exit is required for repair acceptance. D explicitly separates verified layout agreement from rejected runnable repair.

**RECOMMENDATION:** Adopt D’s classification. If storage, alignment, copies, fields, and sentinels pass but crash persists, report **“local layout agreement verified; complete runnable repair rejected.”** Reserve incomplete validation for missing evidence, blocked build, attribution uncertainty, or unfinished runs.

**RECOMMENDATION:** Correct A’s and E’s causal conclusions. Persistent crash refutes predicted successful exit, not necessarily every causal contribution from old out-of-bounds accesses. Disappearance likewise does not identify crashing instruction or prove original cause. Multiple faults and changed memory placement remain unmeasured possibilities.

**FACT — E, P5 and “Metrics and thresholds”:** E calls persistent crash incomplete, while acceptance list omits P5.

**RECOMMENDATION:** Remove ambiguity by requiring successful exits explicitly. No full runnable-repair acceptance with observed crash.

### Exact remaining inspections

**RECOMMENDATION:** Before boundary selection, B must inspect current versions of:
- `enum.cpp` functions `gen_enum_decl` and `gen_enum_instantiation`, including variant maximum, tag placement, carrier alignment, empty/special branches, and field lowering.
- `call_enum.cpp` and `when.cpp`, tracing every retained construction/extraction form.
- `llvm_types.cpp:864-909` and `llvm_struct_decl.cpp:186-222`, tracing reachability, memoization, and declaration replacement on tested path.
- Actual allocation, assignment, match temporary, return, and parameter IR; explicit copy lengths and alignment operands.
- `size_of` and field-offset lowering, including dependent constants in original driver.
- Existing layout utilities and all callers affected by proposed helper.
- Compiler identity, baseline source hashes, edited-source inclusion, binary provenance, generator markers, and concurrent-tree activity.

**RECOMMENDATION:** MIR requires inventory for boundary confirmation, not modification. Keep `compiler-tml/` frozen; use only `scripts\build.bat` for compiler builds. No runtime addition is justified by supplied evidence.

### Gate scheduling

**FACT — judge request; `06-next-cycle-plan.md`, “Constraints”:** Recorded full gate took 78 minutes; each experiment must fit about one hour. Separate gate label supplies no exemption.

**RECOMMENDATION:** Reject A’s and E’s standalone over-cap gate scheduling. F’s conditional request for exemption does not resolve binding constraint.

**RECOMMENDATION:** B must inspect actual runner enumeration, filtering, resume support, setup/teardown, ordering, shared state, configuration matrix, failure accounting, and duration records. B must establish whether bounded batches preserve required full-gate semantics, not merely aggregate test count.

**RECOMMENDATION:** Only conditionally recommend batches with frozen compiler/tree identities, complete manifest reconciliation, retained raw outcomes, and budget for setup plus execution. Preserve required repeated cases and baseline comparisons from item 1.8. If runner lacks equivalent bounded scheduling, report exact blocker and leave gate pending. No waiver and no execution authorization follow this critique.

### Final conditional predictions and thresholds

**HYPOTHESIS — derived from D’s reported G-151/G-153 layout:** If existing carrier remains and verified lowered layout matches reports, `%struct.Three` becomes `{ i32, [3 x i64] }`, extent becomes 32 bytes, payload begins at 8, and final field occupies enum bytes `[24,28)`. `HaBox` becomes 48 bytes with trailing sentinel at 40. Any different measured layout falsifies this exact prediction and requires explanation, not automatic repair rejection.

**HYPOTHESIS — protocol and counts from `tasks.md`, items 1.1 and 1.7; D, “Preregistered predictions”:** Original enum will pass all 16 predicates and exit 0 across nine executions; struct control will retain 90 passing predicates and exit 0 across nine executions. Any failed predicate or nonzero exit falsifies corresponding prediction.

**RECOMMENDATION:** Accept local runnable repair only with contained accesses, valid alignment, complete payload copies, every required predicate and sentinel passing, successful exits on every required repetition, unchanged supported controls, passing added cases, and verified provenance. Final acceptance additionally requires completed mandatory repository gate under agreed baseline-comparison criteria.

**RECOMMENDATION:** Retain dissent from E’s immediate shared-helper preference and F’s unchanged-only coverage. Change position toward shared helper upon verified multiple active local producers or unusable existing layout support. Change position against declaration-only sufficiency upon concrete alignment failure, independent copy-size dependency, or failing fields despite verified corrected storage. None of those findings authorizes broader architecture work.
