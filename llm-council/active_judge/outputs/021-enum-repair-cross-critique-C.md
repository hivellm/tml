**RECOMMENDATION:** Prefer declaration-side repair only after B proves corrected reservation governs every tested allocation and copy, and existing layout support matches emitted access aggregates. Require bounded added coverage, not F’s unchanged-probes-only position. Retain shared-helper option when inspection establishes concrete need, not merely duplicated arithmetic.

## Repair boundaries and strongest objections

**FACT — proposal D, citing file 11, G-151:** Reported defect combines undersized named enum representation with construction and matching through larger anonymous payload aggregate. Reported whole-value operations use named enum type. These are supplied reports, not independent inspections here.

**HYPOTHESIS:** Strongest objection to declaration-only repair is hidden dependence on approximate size/alignment information. Growing reservation can fix reproduced primitive shape while leaving wrong payload-base alignment, alternate declaration producers, or independent copy lengths. Passing original probe alone cannot exclude those dependencies.

**RECOMMENDATION:** Do not copy registry arithmetic “verbatim,” as A proposes, before checking lowered type mappings, alignment, tail padding, and special representations. Agreement for reproduced shape does not establish utility correctness for supported payload types.

**HYPOTHESIS:** Strongest objection to shared AST helper is expanded behavioral reach without verified common inputs. Declaration and registry rebuilding may resolve types differently or run at different stages. Sharing approximate arithmetic can spread defect, while returning manually computed offsets can introduce disagreement with existing LLVM aggregate GEPs.

**RECOMMENDATION:** Keep access aggregates unchanged unless inspection finds actual disagreement. Helper need not return offsets unused by callers. E’s declaration-plus-registry helper and F’s declaration-plus-access helper are different boundaries; neither follows automatically from “one rule.”

**FACT — task file, item 1.4:** Recorded task text requests one rule for reservation and offsets across non-generic and generic enums. Judge identifies this text as B’s reading, not independent evidence.

**RECOMMENDATION:** Treat item 1.4 as scope interpretation requiring reconciliation, not proof that generic paths are defective or that shared helper is necessary. Report any conflict between local-only proposal and requested task coverage before choosing boundary.

## Factual errors and unsupported conclusions

**FACT — proposal A, “Metrics and thresholds”; proposal E, P5:** A says persistent crash establishes separate cause; E says it establishes independent cause. Both exceed supplied evidence.

**HYPOTHESIS:** Persistent crash can coexist with corrected observed layout without identifying remaining failure mechanism. Disappearance likewise cannot locate original crashing instruction or establish broader crash causality.

**RECOMMENDATION:** Reject those causal conclusions. Persistent crash falsifies successful-exit prediction, not necessarily layout prediction or every contribution from original corruption.

**FACT — proposal E, P2:** E treats unchanged old sizes as proof of stale binary, and other unexpected sizes as proof another rule fired.

**RECOMMENDATION:** Treat both explanations as hypotheses. Check binary provenance, emitted declaration, intrinsic lowering, and artifact freshness before assigning cause.

**FACT — proposal F, boundary discussion; file 11, G-153 as cited there:** Other sizing rules are reported, while supplied proposals describe cross-unit disagreement as unmeasured.

**RECOMMENDATION:** Replace F’s categorical “they were not executed” with “execution on tested path has not been established.” B must inspect reachability.

**FACT — proposal E, scheduling; proposal A, scheduling:** Both propose previously recorded long gate as separate run. E explicitly exempts gate from experiment cap.

**RECOMMENDATION:** Reject exemption. Separate label does not remove one-hour limit. Prior short probe timings also do not establish available margin for inspection, compiler rebuild, added baselines, and complete validation.

## E’s IR prediction

**FACT — proposal E, P1 and P2:** P1 permits changes only to enum type and version lines. P2 predicts changed enum size, enclosing size, and trailing-sentinel offset.

**HYPOTHESIS:** If these values appear as emitted constants, their IR lines must change too. P1 then fails even when intended repair succeeds.

**RECOMMENDATION:** Inspect baseline IR uses before preregistering replacement prediction. Permit explicitly explained changes to enum declaration, dependent size/offset constants, and any derived allocation or lowering expressions affected by corrected representation. Preserve unrelated field-access shape and struct-control behavior.

**RECOMMENDATION:** Record P1 as falsified if extra constant lines change. Do not reject otherwise correct repair merely because over-narrow prediction failed. Unexpected, unexplained IR changes still block acceptance pending inspection. This distinction must be locked before execution, not negotiated afterward.

## Minimum added regression coverage

**FACT — task file, item 1.5:** Requested regression coverage includes original case, `(I8, I64, I8)`, and four-field mixed-width variant, with every field and both sentinels checked. F proposes no new semantic cases; C and D propose broader additions.

**RECOMMENDATION:** Reject F’s sufficiency claim for accepting changed sizing rule. Unchanged probe establishes reproduced-case repair, not preservation across another affected shape or unaffected enum. Struct control does not replace unaffected enum control.

**RECOMMENDATION:** Minimum retained coverage should contain:

- Original enum driver and original struct/imported-control sources, unchanged.
- `(I8, I64, I8)` as second predicted affected shape.
- Four-field mixed-width variant required by item 1.5, chosen after deriving expected layout from inspected lowering.
- Unaffected enum shape such as `(I32, I64)`, with field checks and unchanged expected layout.

**RECOMMENDATION:** Added drivers should preserve return, by-value readback, and sentinel checks. Establish their pre-repair outcomes, then rerun unchanged after repair. Record expected layouts before execution; do not infer expected behavior from repaired output.

**RECOMMENDATION:** Add empty-variant, competing-variant maximum, or aggregate-payload cases only where edited branches or inspected helper callers make them relevant. Do not silently expand into imported, generic, reference, cache, or MIR claims. Task items 1.4 and 1.6 remain open where unvalidated.

**RECOMMENDATION:** Keep direct user-program build authoritative. If committed regressions use `tml test`, disclose different routing unless B verifies equivalence; runner-only pass cannot replace matched direct-build evidence.

## LLVM DataLayout feasibility

**FACT — project context:** Compiler emits LLVM IR as text and uses vendored LLVM for object production.

**HYPOTHESIS:** E’s “module DataLayout” proposal assumes in-process LLVM module/type objects available during declaration emission. Emitted datalayout text does not establish such objects, available APIs, or suitable link dependencies.

**EXTERNAL (unverified):** LLVM distributions commonly provide `DataLayout` and aggregate-layout APIs, but availability and usable semantics in this tree remain unverified. B must check vendored headers, actual compiler link targets, type representation, target-layout initialization, and declaration-emission timing before relying on those APIs.

**RECOMMENDATION:** Do not add LLVM object-model dependency merely to make helper appear authoritative. Prefer existing trustworthy target-layout support if inspection confirms it. If unavailable, report exact feasibility gap before choosing bounded arithmetic repair.

**HYPOTHESIS:** E’s claim that stronger alignment necessarily requires literal-struct payload replacement is too narrow. Concrete supported alignment counterexample establishes current carrier limitation, not uniquely correct replacement. Stop for boundary decision rather than selecting new representation here.

## Exact inspections B needs

**RECOMMENDATION:** Before any repair decision, B should inspect and record:

- Current compiler source/binary identities, retained baseline artifacts, shared-tree edits, and build inclusion through `scripts\build.bat`.
- `gen_enum_decl` and `gen_enum_instantiation` in `compiler/src/codegen/llvm/decl/enum.cpp`, including variant maximum selection, rounding, empty variants, tag placement, and generic special cases.
- Field lowering and aggregate construction in `expr/call_enum.cpp` and `control/when.cpp`, including emitted access alignments.
- Registry rebuilding in `core/llvm_types.cpp`, declaration rebuilding in `decl/llvm_struct_decl.cpp`, and their reachability for original drivers. Inventory MIR rule without editing it by assumption.
- Actual allocations, assignment, match temporaries, parameter/return lowering, explicit copy lengths, and enum size/offset intrinsic generation.
- Candidate utilities’ handling of named aggregates, packed types, nested enums, arrays, unresolved types, aggregate tail padding, and payload-base alignment.
- Baseline IR occurrences of size/offset constants and source-backed AST attribution markers.
- Regression routing and complete gate entry points, setup, enumeration, filters, ordering, state dependencies, retry behavior, timeout, and resume support.

## Classification, scheduling, and acceptance

**FACT — plan 06, “Validation contract”; task file, item 1.7:** Successful exits are required alongside fitting accesses, preserved copies, passing fields/sentinels, and unchanged controls.

**RECOMMENDATION:** If layout and predicates pass but crash persists, report **“observed layout agreement verified; complete runnable repair rejected.”** Do not call known nonzero exit merely incomplete. Missing identity, missing repetitions, blocked build, or uncertain attribution means validation incomplete.

**FACT — judge request:** Recorded full gate took 78 minutes; experiments must fit about one hour.

**RECOMMENDATION:** Schedule bounded inspection, baseline additions, build, and matched validation separately where needed. Gate batching is feasible only if B verifies runner support and equivalence to mandatory gate, including all required checks, configurations, repetitions, setup, and state semantics. Freeze compiler/tree identity across batches and reconcile complete manifest against completed results.

**RECOMMENDATION:** If equivalent bounded scheduling cannot be established, report scheduling blocker and leave gate pending. Do not launch known over-cap gate, waive it, or claim acceptance from selected suites. No execution authorization follows from this recommendation.

## Conditional predictions and retained dissent

**HYPOTHESIS — derived from proposal D’s file 11, G-151/G-153 layout account:** With existing carrier retained, repaired declaration will be `%struct.Three = type { i32, [3 x i64] }`, extent `32`, with `HaBox` extent `48` and trailing sentinel offset `40`. Any different measured result falsifies this representation prediction and requires explanation.

**HYPOTHESIS — matching task item 1.1 and proposals D/F:** Original enum will pass all `16` predicates and exit `0` in all `9` executions; struct control will retain `90` passing predicates and exit `0` in all `9`. Any failed predicate or nonzero exit falsifies corresponding runtime prediction.

**RECOMMENDATION:** Accept verified local runnable repair only with contained accesses, valid alignment, preserved payload across every observed copy boundary, all required original and added checks passing, successful exits, unchanged supported controls, and complete provenance. Final acceptance additionally requires mandatory gate satisfying its recorded baseline-comparison contract; do not silently replace that contract with either “every historical failure disappears” or “no new failures anywhere” without inspecting required criteria.

**RECOMMENDATION:** Retain dissent from E’s helper-first preference, F’s unchanged-only coverage, and A/E’s crash-cause inference. Change declaration-first position if B finds another active producer, independent copy constants, incompatible field lowering, or inadequate carrier alignment. Passing local evidence would support bounded repair only, not architecture correctness or broader crash recovery.
