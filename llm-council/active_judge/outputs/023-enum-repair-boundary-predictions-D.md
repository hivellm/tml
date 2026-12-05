**RECOMMENDATION:** Choose B’s shared recursive layout helper, called only from A1/A2, subject to matched baseline and reference gates before compiler replacement. Keep authorization limited to reservation repair; successful layout repair must not count as proof of crash cause.

### Choice and boundary

**FACT — file 14, G-190–G-192:** A1/A2 omit inter-field padding; tuple sizing also omits internal padding. Original probe’s constructor and matching layouts agree, while its reservation differs.

**RECOMMENDATION:** Prefer recursive helper over scalar arithmetic repair because tuple case already exposes need for nested layout. Do not defer this local repair solely to investigate imported producers. A3/A4/A5 remain explicit exclusions, not evidence that A1/A2 repair lacks value.

**RECOMMENDATION:** Change choice to targeted producer probes before patching if added baseline shows intended local or generic case bypassing A1/A2, or if helper cannot determine its field layout without changing other producers. Choose declaration-only arithmetic instead if recursive parsing cannot be reviewed within authorized time; mark tuple repair incomplete rather than silently approximate it.

### Helper acceptance conditions

**RECOMMENDATION:** Accept `max(old extent, padded extent)` as no-shrink policy, not correctness proof. Compute padded extent separately for every variant, then select maximum reservation. Competing `X`/`Y` case must catch calculating padding only for formerly largest variant.

**FACT — file 14, G-191:** Existing named-type sizing uses approximations; emitted enums can fall through to an assumed size. Existing helpers therefore cannot serve as trusted recursive-layout oracle.

**RECOMMENDATION:** Helper must distinguish known layout from unresolved layout. Review scalar alignment, nested delimiter parsing, array stride, struct field placement, tail padding, arithmetic overflow and recursion termination. Pointer layout must not require recursively sizing its pointee.

**RECOMMENDATION:** Resolve named types only from authoritative available representation. Do not interpret unknown names or unresolved recursive by-value types as proven pointer-sized objects. Preserve existing behavior for unsupported cases only with explicit coverage exclusion; do not claim helper established their safety. If tested input reaches unresolved layout, validation is incomplete.

**FACT — file 14, G-191:** Current carriers provide payload alignment of 4 or 8; emitted datalayout includes `i128` alignment of 16.

**RECOMMENDATION:** Reject any claim that greater reservation fixes alignment above carrier capacity. Keep such types unsupported by this repair. If tested case requires stronger alignment, stop that case as incomplete; do not expand carrier architecture.

**RECOMMENDATION:** Reject B’s stronger statement that every enlarged enum necessarily had field accesses outside its old representation. Increased padded extent can concern aggregate-copy padding rather than last scalar field access. Inspect allocation, access and copy separately.

### Predictions recorded before execution

**HYPOTHESIS:** Predictions below assume typed literals, AST generation, A1/A2 production and unchanged access code. Layout numbers come from file 14, G-190/G-194, and B’s predictions attachment, part 6 layout table. Runtime outcomes remain predictions, not measurements.

**RECOMMENDATION:** Use three builds and three runs per build per case, as judge requires. Any contrary observed result falsifies its corresponding universal prediction; compilation failure makes runtime prediction untested, not passed.

| Cases | Baseline allocation/access/copy prediction | Post-repair allocation/access/copy prediction |
|---|---|---|
| Original struct controls | **HYPOTHESIS:** Allocation contains accesses; ordinary copies preserve fields. | **HYPOTHESIS:** Same layouts and copy behavior; IR unchanged except permitted version lines. |
| Original `Three` | **HYPOTHESIS:** `[2 x i64]` carrier remains too short for declared payload accesses; ordinary typed copies omit required final field bytes. | **HYPOTHESIS:** Carrier becomes `[3 x i64]`; enum size 32, box size 48, trailing sentinel offset 40. Accesses fit and typed copies preserve payload. |
| Non-generic `(I32, I64)` and generic `V(I32, T)` with `I64` controls | **HYPOTHESIS:** Existing `[2 x i64]` carrier suffices despite inaccurate intermediate size sum. | **HYPOTHESIS:** Carrier and observable layout remain unchanged. |
| `(I8, I64, I8)` and `(I8, I64, I16, I32)` | **HYPOTHESIS:** `[2 x i64]` omits required trailing field bytes from ordinary copies. | **HYPOTHESIS:** `[3 x i64]` contains accesses and required copied bytes. |
| Competing `X(I64, I64)` / `Y(I8, I64, I8)` | **HYPOTHESIS:** `X` fits; `Y` does not. | **HYPOTHESIS:** Whole enum grows to `[3 x i64]`; both variants fit. |
| Generic `V(I32, T, I32)` with `I64` | **HYPOTHESIS:** Same disagreement as original `Three`. | **HYPOTHESIS:** Same repaired layout as `Three`. |
| Single tuple field `(I32, I64, I32)` | **HYPOTHESIS:** Tuple needs 24 bytes but carrier reserves 16. | **HYPOTHESIS:** Recursive layout selects `[3 x i64]`; aggregate store and ordinary copy fit. |
| `(I8, I16, I8)` | **HYPOTHESIS:** Payload extent 6 exceeds `i32` carrier; final field lies outside enum allocation. | **HYPOTHESIS:** Representation becomes `{ i32, i64 }`, enum size 16; required payload accesses fit. |

**FACT — file 14, G-194:** Original probe uses named aggregate loads/stores rather than enum-carrying `memcpy`; symbolic size and offset calculations follow emitted type.

**RECOMMENDATION:** For added cases, verify their actual copy instructions. Do not transfer original probe’s copy finding without inspecting new IR.

#### Runtime predicates

**HYPOTHESIS:** Baseline struct controls, scalar enum controls and `X` variant pass every reached field predicate. Baseline original `Three`, mixed-width affected variants, generic affected variant and tuple case each fail at least one trailing-field predicate after ordinary value copy. Baseline small-width case also fails at least one copied-field predicate. These predictions fail if every copied-field predicate for corresponding case passes across all repetitions.

**HYPOTHESIS:** Post-repair every field predicate passes in every supported case and repetition. Any failed predicate falsifies that prediction even if layout inspection passes.

#### Reference access

**HYPOTHESIS:** Baseline reference read of original storage can preserve trailing values despite undersized allocation; reference read after ordinary value copy exposes field loss. Prediction: at least one affected case differs between those stages. Uniform agreement across all affected stages falsifies this stage-difference prediction.

**HYPOTHESIS:** Post-repair reference reads and value reads agree at every tested stage. Any disagreement falsifies prediction and leaves access semantics unresolved.

**RECOMMENDATION:** Add reference reads in new drivers, not originals. Separate “reference to original storage” from “reference to copied value”; otherwise reference results cannot distinguish allocation defect from copy loss.

#### Sentinel integrity

**HYPOTHESIS:** Baseline controls preserve both sentinels. At least one affected boxed case corrupts a sentinel across repetitions; all affected sentinels remaining intact falsifies this prediction.

**RECOMMENDATION:** Do not predict B’s specific leading-sentinel byte overwrite. Available source facts establish out-of-bounds extent, not actual stack placement or direction of visible corruption. An intact sentinel does not establish absence of out-of-bounds access.

**HYPOTHESIS:** Post-repair both sentinels remain intact for every supported case and repetition. Any change falsifies prediction independently of field predicates.

#### Exit status

**HYPOTHESIS:** Baseline controls exit 0. Original enum probe and each driver containing affected cases have at least one nonzero exit across repetitions, whether from explicit failure reporting or crash. All-zero exits falsify corresponding exit prediction; they do not falsify IR layout disagreement.

**HYPOTHESIS:** Post-repair all supported probes exit 0 in every repetition. Any nonzero exit falsifies prediction. Passing predicates followed by crash establish neither runnable repair nor crash-cause proof.

### Minimal added baseline

**RECOMMENDATION:** Run new non-generic and generic drivers, tuple/small-width driver, and staged reference reads. Include controls before affected constructions. These cases distinguish scalar-only repair from recursive helper and expose A2 coverage without architecture expansion.

**RECOMMENDATION:** Identify producer from source ordering and retained IR; do not infer producer solely from a type line when multiple sites can emit it. Add no permanent instrumentation. If attribution remains ambiguous, request bounded producer probe before editing.

**RECOMMENDATION:** Imported-enum producer probe is optional unless local attribution fails. Width-mismatched argument probes are separate diagnostics, not acceptance cases for typed-literal reservation repair.

**FACT — file 14, G-192–G-196:** Argument-width conversion, drop mapping, oversized `when` results, MIR representation and several alternate access forms remain separate or unverified problems.

**RECOMMENDATION:** Keep explicit exclusions for A3/A4/A5, unresolved named types, alignment above carrier capacity, width-mismatched arguments, unverified tuple-pattern lowering, intrinsic enum copies, drop-layout discrepancies, oversized `when` results and MIR. Tuple construction succeeding does not prove tuple-pattern lowering correct.

### Execution and matched gates

**RECOMMENDATION:** Use this sequence. Each execution request must stop within one hour; unfinished work gets a separate request.

1. Verify current source and binary identity, hash original probes, and save baseline artifacts under `.sandbox/`. Run added baseline with typed literals, retained IR, stdout, stderr and exit status. Keep originals byte-identical.
2. Before replacing the sole compiler build, run the authorized reference gate in separate bounded batches. Explicitly exclude all `compiler-tml/` inputs and reject any selected program containing them.
3. Reconcile selected program membership and files before execution. Record the excluded coverage and altered grouping.
4. Review and apply only the A1/A2 helper patch. Build only through `scripts\build.bat`; verify resulting binaries rather than trusting wrapper exit alone.
5. Run matched probes using the same machine, files, flags and repetition protocol. Inspect layout, access and copy evidence separately from runtime output.
6. Run matched post-repair gate batches, then add regression tests and rerun their affected group. Keep each batch and rerun request separately bounded.

**FACT — file 14, G-197:** `compiler-tml/tests/` shares `other` grouping with permitted folders. Filtering happens before sorted files are divided into programs.

**RECOMMENDATION:** Excluding frozen files changes `other` program membership relative to historical full run. Match reference and repaired runs against identical authorized reduced membership. Report both frozen-test coverage gap and regrouping; do not call this full-suite validation. Verify dependencies do not pull frozen compiler into builds.

**RECOMMENDATION:** Retain raw logs. Normalize tracker-warning text only for runtime comparison; do not strip other stderr. Explain permitted version-line changes separately in IR review. Probe execution must use normal user-program code generation, not test-only layout logic.

### Decision thresholds

**RECOMMENDATION — pass:** Require every supported case to have contained accesses, adequate ordinary copies, all field predicates true, both sentinels intact and exit 0 across all prescribed repetitions. Require controls unchanged and no unexplained matched gate regression.

**RECOMMENDATION — reject:** Any demonstrated allocation/access/copy mismatch, supported control regression or post-repair runtime failure rejects runnable repair. An unexpected original-probe IR change requires explanation before acceptance; it is not automatically proof of failure.

**RECOMMENDATION — incomplete:** Missing baseline, ambiguous producer, blocked build, unresolved helper input, truncated batch or unreconciled program membership yields incomplete validation.

**HYPOTHESIS:** Matched gates show no new reproducible failures, but existing broader crashes need not disappear. Any new reproducible passing-to-failing transition falsifies this prediction; no performance improvement is predicted.

**RECOMMENDATION:** Rerun each reference-pass/post-fail case with its matched group three more times. Any failure keeps gate open until explained. Evidence of constructor/matcher disagreement in typed cases, different producer ownership, or unsupported alignment changes repair choice; persistent crash after verified layout agreement changes crash investigation, not established layout finding.
