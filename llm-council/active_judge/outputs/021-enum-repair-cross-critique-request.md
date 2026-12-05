# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Cross-critique attached proposals. Answer within 10000 characters. Label facts with sources, hypotheses, recommendations. Give strongest objection to declaration-only repair and shared AST helper; identify factual errors and unmeasured dependencies. Resolve minimum added regression coverage versus F's unchanged-probes-only position. Check E's prediction that only enum type/version IR lines change against changed size/offset constants; distinguish falsified prediction from rejected repair. Resolve persistent crash with passing layout: local layout result versus complete runnable-repair classification. Do not infer crash cause from disappearance or persistence alone. Check LLVM DataLayout feasibility against text-emitting architecture; external API claims remain hypotheses until B verifies actual toolchain. Task item 1.4 now available as B's reading, not independent evidence. Repository gate cannot be waived; recorded full run took 78 minutes, experiment cap is one hour. Recommend feasible bounded scheduling only conditionally on B verifying runner support and gate equivalence; do not assume separate gate label exempts cap. State exact inspections B needs, retained dissent, final conditional predictions and acceptance thresholds. No new architecture topic, no execution authorization.

---

# Attachment: llm-council/active_judge/outputs/020-enum-repair-proposals-A.md

**Position.** The smallest declaration-side repair is sufficient and should be attempted first: change only the payload reservation rule in `compiler/src/codegen/llvm/decl/enum.cpp:168-297` so it sizes each variant with the same per-field alignment the access side already assumes, rounding up to whole `i64` slots as it does today. A shared AST layout calculation is the better long-term shape but requires touching the access side, which is a larger boundary than the evidence demands. Repair direction: grow the reservation to match access, never shrink access to match reservation.

## Code facts versus hypotheses

**FACT (file 11, G-151; baseline file, section 4):** Declaration reserves 16 payload bytes (`[2 x i64]`, type size 24); every field access uses anonymous `{ i32, i64, i32 }` with fields at payload offsets 0, 8, 16, needing 24 payload bytes. Access and copy both go through the named `%struct.Three` for whole-value moves; field access goes through the anonymous aggregate.

**FACT (file 11, G-153):** The registry-rebuild rule (`llvm_types.cpp:864-909`) already computes the aligned layout — 20 payload bytes, `[3 x i64]`, 32-byte type — for this shape. So an aligned-accumulation implementation already exists in-tree to mirror.

**FACT (baseline, section 1):** On committed v0.3.95 the defect and the controls reproduce exactly as in Cycle 2; IR differs from Cycle 2 only in two version-string lines.

**HYPOTHESIS:** If `enum.cpp` computes per-variant payload size by aligning each field before adding (the same arithmetic as `llvm_types.cpp:864-909`), then declaration becomes `{ i32, [3 x i64] }` (32 bytes), every anonymous-struct access fits inside the reservation with 4 bytes slack, and whole-value copies of `%struct.Three` carry the third field. No access-side change is needed because the access side never consults a stored layout; it re-derives offsets from field types via LLVM.

**HYPOTHESIS:** The exit crash (G-152, cause unlocated) is a consequence of the out-of-bounds stores. This is not established.

## Required code inspection before editing (for voice B)

1. `enum.cpp:168-297` in full: confirm the summation loop, the rounding to `i64` slots, and that this function alone defines the local declaration payload size.
2. `llvm_types.cpp:864-909`: lift its alignment arithmetic verbatim for the declaration rule, so declaration and registry rebuild agree (incidentally removes the H3 size disagreement for this shape).
3. `llvm_struct_decl.cpp:186-222`: determine whether this third rule can ever declare a local non-generic enum on the tested path. If yes, it must receive the same fix or the boundary expands.
4. `call_enum.cpp:734-751` and `when.cpp:889-959`: confirm field access derives offsets solely from the anonymous aggregate of field types, so no access edit is required.
5. Confirm `size_of[Three]()` reads the declared type line (as structs do, G-150), so the intrinsic follows the repair automatically.

## Strongest risk

**HYPOTHESIS:** Some other consumer assumes the old 24-byte size or the unpadded packing for this enum — most plausibly the third sizing rule, the cache path, or precompiled-library code. Within the tested path (one unit, `--no-cache`, AST generator) this risk is small; the probe program would expose it as predicate or control failure. The cache/default-mode and precompiled-library paths are untested and stay deferred.

## Regression and validation

Minimal runnable regression: retain `layout_ha.tml` and `layout_probe.tml` byte-identical (hashes in baseline section 3), same commands, three builds, three runs each. Necessary additions, both cheap and both justified by G-153's inference: (a) a second affected shape `(I8, I64, I8)` in a copy of the enum driver, to show the repair is the rule and not a constant; (b) a non-affected shape `(I32, I64)` as a same-file enum control, to catch the repair breaking currently-correct enums. Deferred: generic, imported, reference-access, cache, test-runner and MIR paths, H3/H4/H5, and crash localisation.

## Metrics and thresholds (locked before execution)

- Accept: enum IR type line reserves at least 24 payload bytes (predicted `[3 x i64]`); all `layout_ha` predicates pass in 9 of 9 runs with exit code 0 in 9 of 9; `layout_probe` passes 90 of 90 predicates with exit 0 in 9 of 9 and IR identical to baseline except the two version lines; the `(I32, I64)` control passes; the compiler builds only via `scripts\build.bat` with identity recorded before and after.
- Reject: any `layout_ha` or control predicate fails; probe IR changes beyond version lines; the fix needs edits outside the declaration rule plus regression sources; or the process still crashes after predicates pass (that last case means layout agreement achieved but exit criterion unmet — reject as a repair, record as evidence the crash has a separate cause).
- Incomplete: build blocked, baseline not reproducible, or path attribution uncertain.

**Predictions (falsifiable):** `size_of[Three]()` prints 32 and `HaBox` 48 with `g1` at 40 — any other values prove the rule inspection incomplete. Predicates 3, 6, 9, 10, 14, 15 flip to pass. Exit code 0 in 9 of 9 runs; one crash in any run refutes the hypothesis that the OOB stores caused it. The `(I8, I64, I8)` driver fails pre-repair and passes post-repair; if it passes pre-repair, G-153's shape inference is wrong.

## Scheduling

The full gate (78 minutes recorded) cannot fit a one-hour experiment. Run it as its own block after local acceptance, same session, with compiler identity recorded before and after; do not waive it and do not run it concurrently with probe builds.

**Evidence that would change my position:** inspection showing the access side reads a stored byte size anywhere (forcing the shared-calculation boundary); the third rule demonstrably reachable for local enums; or post-repair predicate failures with correct reservation — any of these moves the boundary outward.


---

# Attachment: llm-council/active_judge/outputs/020-enum-repair-proposals-C.md

**RECOMMENDATION:** Start with declaration-side repair, provided inspection proves existing AST layout utilities can size actual payload field types correctly. Use bounded shared AST calculation only if local repair otherwise duplicates faulty sizing logic or leaves another producer active on tested local path.

**HYPOTHESIS:** Bounded repair can fix allocation/access/copy disagreement and field loss without changing supported struct behavior. Successful local repair would not establish crash cause, cross-generator agreement, or broad suite recovery.

## Repair boundary

**FACT:** Declaration sums field sizes without internal padding, while construction and matching use `{ i32, i64, i32 }` field layout. Whole-value copies use declared `%struct.Three` type, so missing payload bytes are never copied (file 11, G-151).

**RECOMMENDATION:** Preserve field-access representation and whole-value copy mechanism. Fix payload reservation to accommodate actual field aggregate layout, including alignment and trailing padding. Compute maximum required payload storage across variants, then retain existing tag and storage conventions where sufficient.

**HYPOTHESIS:** Enlarging named enum representation will enlarge existing typed allocations, loads, stores, parameters and returns together. This remains conditional on inspection finding no independent hard-coded copy lengths or alternate local declarations.

**RECOMMENDATION:** Compare boundaries as follows.

| Boundary | Proposed change | Condition for choosing it |
|---|---|---|
| Declaration-side | Replace unpadded variant-size sum with existing reliable aggregate-layout calculation. | Existing utility handles actual field types and matches emitted payload aggregate. |
| Bounded shared AST calculation | Add or repair narrowly scoped enum payload calculation, then use it at AST declaration producers that inspection proves relevant. | Existing utilities disagree, lack required alignment information, or another active producer can recreate local enum differently. |
| Wider representation change | Change payload storage or access representation. | Inspection proves current storage cannot meet alignment of supported payload types. Stop and request scope decision before expansion. |

**RECOMMENDATION:** Do not rewrite constructor and matcher merely to make patch appear shared. They already express mutually consistent field aggregate in reproduced case; reservation disagrees with them (file 11, G-151).

**FACT:** Other sizing rules exist in `compiler/src/codegen/llvm/core/llvm_types.cpp`, `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp` and MIR code. Different imported/registry size remains code-derived prediction, not measured cross-unit disagreement (file 11, G-153).

**RECOMMENDATION:** Inventory those rules, but do not automatically unify all of them. Shared helper must serve bounded repair, not become unauthorized layout redesign.

## Required inspection and strongest risk

**RECOMMENDATION:** Before editing, B should inspect:

- `compiler/src/codegen/llvm/decl/enum.cpp:168-297`, including field type resolution, per-variant maximum, payload rounding, tag placement and empty variants.
- `compiler/src/codegen/llvm/expr/call_enum.cpp:734-751` and `compiler/src/codegen/llvm/control/when.cpp:889-959`, including their aggregate type construction.
- Actual allocation, assignment, match temporary, return and parameter sites for retained probe.
- Available AST size/alignment utilities and their handling of named aggregates, packed structs, arrays, nested enums and unresolved types.
- Whether emission order, type-name lookup or declaration memoization can substitute another declaration producer on same local path.
- Any explicit copy lengths, return lowering or parameter lowering that do not follow named enum type.

**HYPOTHESIS:** Strongest risk is replacing obvious unpadded sum with another approximate calculation that fixes primitive probe but mis-sizes supported aggregate payloads. Larger capacity also cannot fix insufficient payload alignment.

**RECOMMENDATION:** Require utility inspection, not merely successful `(I32, I64, I32)` output. Do not assume `[N x i64]` storage supports every permitted payload alignment. If supported types exceed its alignment, document concrete counterexample and request boundary decision; do not quietly claim general enum correctness.

## Baseline and matched validation

**FACT:** Committed baseline retains same six enum predicate failures and exit status `139`, while struct controls pass all `90` predicates with exit status `0`. Compiler identity, source hashes, commands and repeated outcomes are recorded in `2026-12-05-cycle3-baseline.md`, sections “Result,” “Identity of the compiler,” “Inputs and commands” and “Runs.” That attachment has no finding IDs; section citations identify evidence without inventing IDs.

**RECOMMENDATION:** Treat that baseline as valid only after matching current source and binary identities to its records. Preserve original probe sources and failing artifacts. If compiler identity changed before repair, rerun baseline rather than treating older binaries as matched evidence.

**RECOMMENDATION:** Keep unchanged `layout_ha.tml`, `layout_probe.tml` and `layout_mod.tml` mandatory. Do not simplify original failing case or remove printing to obtain successful exit.

**RECOMMENDATION:** Use existing matched commands, with `F` replaced by each original driver name:

```text
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache
build/debug/F.exe
```

**RECOMMENDATION:** Match baseline build repetitions and run each executable three times, as approved plan requires (`06-next-cycle-plan.md`, “Validation contract to lock before execution”). Record raw output, normalized predicates, exit status, generated IR and compiler identities separately. Preserve memory-tracker warnings in raw logs.

**FACT:** AST attribution came from emitted section markers and first-line differences, not `source_filename`; that line was absent on tested build path (file 11, G-154).

**RECOMMENDATION:** Reconfirm attribution from repaired artifacts and current emitter sources. Parser selection alone does not establish generator identity.

## Minimal retained regression and added coverage

**RECOMMENDATION:** Retain original enum driver as runnable regression with its immediate match, helper return, by-value parameter and boxed sentinels. Its matching struct driver remains mandatory control. Store durable sources and invocation instructions in repository; use `.sandbox/` only for scratch execution and evidence.

**RECOMMENDATION:** Add separate small local enum driver covering:

- `(I8, I64, I8)`, to distinguish general alignment repair from special-casing reproduced shape.
- An unaffected ordering such as `(I32, I32, I64)`, to check unchanged supported layout and value-copy behavior.
- Successful construction, return, copy and matching of `Empty`.
- Multiple payload variants whose unpadded-size ordering differs from required aligned-storage ordering, to test maximum selection.
- One existing supported aggregate payload shape chosen after inspecting layout utility, if utility behavior for aggregates changes.

**HYPOTHESIS:** These cases separate internal-padding repair, unaffected-layout preservation, empty-variant behavior and maximum-selection correctness. Their baseline outcomes remain unknown until measured.

**RECOMMENDATION:** Run added driver before rebuilding compiler, then unchanged afterward. Use explicit integer types and field/sentinel checks patterned on original driver. Derive exact expected layouts from inspected datalayout and emitted field types before execution.

**RECOMMENDATION:** Defer new generic/imported enum, direct reference-access, cache, precompiled-library and MIR experiments. Imported packed struct control remains mandatory despite deferral of imported enums. Existing whole-repository tests still run; deferred paths receive no new correctness claim.

**RECOMMENDATION:** Keep direct-build regression authoritative for this repair. If adding `tml test` wrapper, disclose that test-runner path was not baseline-tested, verify generator attribution separately, and retain direct-build checks. A runner-only pass cannot replace matched user-program build.

## Conditional predictions locked before execution

**HYPOTHESIS:** If tag/storage convention remains unchanged and payload aggregate layout matches retained datalayout, repaired declaration will be:

```llvm
%struct.Three = type { i32, [3 x i64] }
```

Predicted enum extent is `32` bytes; payload starts at `8`, has capacity `24`, and field accesses occupy enum-relative ranges `[8,12)`, `[16,24)` and `[24,28)`. Typed whole-value copies will carry `32` bytes. These are derived predictions from file 11, G-151 and G-153, not repaired measurements. Any different declaration, access offset or copy extent disproves this exact prediction and requires explanation before acceptance.

**HYPOTHESIS:** Under that representation, `HaBox` will have extent `48`, enum offset `8`, and trailing sentinel offset `40`. These predictions follow retained box definition and alignment evidence in file 11, G-150/G-151. Any different measured result disproves prediction.

**HYPOTHESIS:** Original enum driver will pass all `16` predicates, read fields as `101`, `202`, `303` at every stage, retain both source sentinel values, and exit `0` on every repetition. Any failed predicate or nonzero exit disproves complete local runtime-repair prediction.

**HYPOTHESIS:** Unchanged struct driver will retain all `90` passing predicates, existing informational sizes/offsets and exit `0` on every repetition. Any changed expected result disproves control-preservation prediction.

**FACT:** Exit crash remains unlocated; observed corruption does not establish which instruction causes it (file 11, G-152; baseline attachment, “What this baseline is and is not”).

**RECOMMENDATION:** Record successful exit as separate outcome. Persistent crash rejects complete repair acceptance even if layout and fields improve, but does not alone prove layout arithmetic remains wrong. Successful exit does not locate original crash or support broad-suite crash-recovery claims.

## Metrics and decision thresholds

**RECOMMENDATION:** Before execution, record these metrics for baseline and repaired artifacts:

- Declared enum extent/alignment and payload offset/capacity.
- Per-field accessed byte intervals and alignment requirements.
- Copy extents at construction, assignment, match, return and parameter boundaries.
- Predicate counts, each field value, both sentinel values and process exit status.
- Control sizes, offsets, output differences and failures.
- Source/binary hashes, build inclusion evidence, generator attribution and elapsed time.

**RECOMMENDATION:** Accept **verified local repair** only when every observed access fits storage, required payload survives every observed copy, alignment requirements hold, every required runtime predicate passes on every repetition, all processes exit `0`, and unchanged controls retain expected behavior.

**RECOMMENDATION:** Reject candidate on any layout/copy mismatch, failed required predicate, supported-control regression or nonzero required-process exit. Mark validation **incomplete**, not successful, when identity, baseline, build inclusion, path attribution or required evidence is missing.

**RECOMMENDATION:** Keep repository full gate mandatory for final acceptance. Local success alone permits only “verified local repair; full gate pending.”

## Bounded scheduling and evidence that changes position

**RECOMMENDATION:** Separate inspection/added baseline, patch/build, matched validation and full-gate batches into bounded experiments. Build compiler only through `scripts\build.bat`; verify produced binaries and edited-source compilation. Keep scratch under `.sandbox/`, leave `compiler-tml/` frozen, and add no runtime code.

**RECOMMENDATION:** Do not schedule previously reported full-gate duration inside one-hour experiment. B should inspect actual gate commands and available partitioning, then run supported subsets in bounded batches against identical repaired compiler/tree identities. Record complete membership, exclusions and aggregate results. If partitioning changes test semantics or cannot preserve full coverage, report exact scheduling blocker and leave full gate pending; do not waive it.

**RECOMMENDATION:** Change position toward shared AST calculation if inspection finds multiple producers active for same local type or no reliable existing aggregate-layout utility. Change position toward wider boundary only on concrete supported alignment/representation counterexample. If allocation/access/copy agreement is achieved but fields or sentinels still fail, investigate next separating cause rather than enlarging layout patch by assumption.


---

# Attachment: llm-council/active_judge/outputs/020-enum-repair-proposals-D.md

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


---

# Attachment: llm-council/active_judge/outputs/020-enum-repair-proposals-E.md

**Position.** Bounded repair can make allocation, access and copy extent agree, and the sufficient boundary is the AST generator's enum payload sizing: replace the unpadded-sum rule in `enum.cpp` with the aligned per-field rule the access GEPs already follow, shared as one helper with the registry-rebuild rule in `llvm_types.cpp`. A private arithmetic fix in `enum.cpp` alone is nearly the same cost but leaves the demonstrated drift mechanism (two copies of one rule) in place. No wider boundary is justified by current evidence.

**Code facts.**
- F1: `%struct.Three = type { i32, [2 x i64] }`, 24 bytes; payload sized by unpadded field-sum (4+8+4) rounded to i64 slots in `compiler/src/codegen/llvm/decl/enum.cpp:168-297` (file 11, G-151).
- F2: construction and `when` address fields via GEP on literal `{ i32, i64, i32 }`; under the emitted datalayout fields sit at 0/8/16, so third-field accesses hit [24,28), outside the value (`call_enum.cpp:734-751`, `when.cpp:889-959`; file 11, G-151).
- F3: whole-value copies are `load/store %struct.Three`; copy extent follows the type line automatically (file 11, G-151). Fixing the declaration fixes copies without touching copy sites.
- F4: the registry-rebuild rule already aligns each field: payload 20, `[3 x i64]`, 32-byte type (`llvm_types.cpp:864-909`; file 11, G-153). Third rule `llvm_struct_decl.cpp:186-222`, fourth in MIR `mir_codegen.cpp:1735-1781`.
- F5: baseline v0.3.95 committed reproduces everything: controls 90/90 ×9, exit 0; enum predicates 3/6/9/10/14/15 fail ×9, exit 139 ×9; IR differs from Cycle 2 only in version lines (bench baseline §1, §4, §5).
- F6: crash unlocated; no debugger or frame inspection used (file 11, G-152).

**Hypotheses.** H-A: the segfault is caused by the out-of-bounds frame store and disappears once accesses fit the allocation (G-152's temp-placement inference). Untested. H-B: no other AST-generator site recomputes enum extent on the probe path; supported indirectly because HaBox offsets (8, 32) and `size_of` (24) match the type line (baseline §1), but unchecked at source level.

**Options.** Option A, smallest declaration-side repair: edit `enum.cpp` arithmetic to align each field offset to the field's ABI alignment, then round the payload to whole i64 slots. For `(I32, I64, I32)`: payload 24, `%struct.Three = type { i32, [3 x i64] }`, 32 bytes; accesses at payload+0/8/16 land at [8,28) inside [8,32); copies carry 32 bytes. Option B, bounded shared calculation: one helper taking the variant's field LLVM types and returning the literal payload struct plus offsets and extent, ideally via the module DataLayout (`getStructLayout`) so allocation agrees with GEP semantics by construction; called from both `enum.cpp` and `llvm_types.cpp:864-909`. **EXTERNAL (unverified):** LLVM 23 `DataLayout::getStructLayout` gives offsets 0/8/16, alloc size 24 for `{ i32, i64, i32 }`; B must confirm the module's DataLayout is set before enum declaration emission (the datalayout line is emitted, G-151, but set-order is unchecked). If unavailable there, the helper replicates align-then-round manually — same code, weaker guarantee.

**RECOMMENDATION:** Option B. Both sites sit under `compiler/src/codegen/llvm/`; the diff is barely larger than A and removes the drift mechanism inside the AST generator without touching access sites, MIR, generics or imports. Fall back to A if inspection shows the two sites cannot share a helper without interface churn. Do not repair by shrinking access to the unpadded layout: it misaligns the I64 field and moves the declaring unit away from the registry rule, worsening H3 (file 11, G-153). A third boundary — typing the payload as the literal struct instead of `[N x i64]` — becomes necessary only if a legal payload field can have alignment > 8 (SIMD); the slot representation cannot honor that. B must check what field types enums admit before ruling it out.

**Required inspection (B, before editing).** 1. `enum.cpp:168-297`: exact arithmetic, type info available, DataLayout reachability. 2. `llvm_types.cpp:864-909`: confirm the aligned rule, its rounding, and identical field-type mapping. 3. Search the AST generator for any other reader of a computed payload extent — byte-count memcpy/memset, hardcoded payload offsets — in `call_enum.cpp`, `when.cpp`, `llvm_struct_decl.cpp:186-222`; confirm none fires on the probe path. 4. Source of `size_of`/`field_offset` for enums: type line or recomputation. 5. Enumerate legal payload field types; flag any with alignment > 8. 6. Confirm both files land in the same binary artifact.

**Strongest risk.** A third AST site recomputes enum extent and is missed; growing the type line then creates a fresh disagreement the probe cannot see because it exercises only the declaration path. Mitigations: inspection item 3, the unaffected-shape control below, and prediction P1 — any unexpected IR diff line falsifies "declaration-only" before runtime results are trusted. Secondary risk: H-A false, crash persists after predicates pass; the locked contract lists exit success as acceptance, so this must be pre-classified (P5) to avoid a verdict negotiated after the fact.

**Regression and coverage.** Necessary now: (1) `layout_ha` retained verbatim as the regression, run via `tml build --stage=parser:cpp --no-cache` plus execution — the same path that builds user programs; do not move it to `tml test`, whose path is untested here, and if it later enters the committed suite under `tml test`, record that it then runs on a different code path; (2) one unaffected enum control, a `(I32, I64)` variant (G-153: padded equals unpadded there), asserting its extent is unchanged — catches over-repair; (3) `layout_probe` unchanged as struct controls. Deferred, explicitly not claimed: generic enums, imported enums, H3 cross-unit, H4 access in place through references, default cache mode, pre-compiled library path, MIR pipeline, test-runner path, the `llvm_struct_decl` path, crash root cause, non-Windows platforms.

**Predictions (conditional on A or B landing as scoped; 3 builds × 3 runs, matching protocol).**
- P1 IR: repaired `layout_ha` IR differs from baseline `e49c998c…` only in the Three type line, now `{ i32, [3 x i64] }` (plus version lines if the version changed); `layout_probe` IR byte-identical to `84363e51…` modulo version lines. Falsifier: any other differing line.
- P2 allocation: `size_of[Three]` = 32; HaBox size 48; `field_offset[HaBox](1)` = 8, `(2)` = 40, in 9/9. Falsifier: 24/40/8/32 means stale binary; any other value means another rule fired.
- P3 fields and copies: all 16 predicates ok in 9/9; predicate 9 prints 303 in 9/9 (baseline: 12 distinct wrong values in 18 runs, F5); predicates 6 and 14 (returned, boxed third field) = 303, proving copy extent.
- P4 sentinels: predicates 10 and 15 ok in 9/9; g0 reads 1229782938247303441.
- P5 exit: 0 in 9/9 (H-A). Falsifier: any exit 139 with 16/16 ok ⇒ crash has an independent cause; layout repair stands, crash item reopens, and the run is classified incomplete, not accepted — recorded now so it is not renegotiated later.
- P6 controls: `layout_probe` 90/90, exit 0, 9/9, cleaned-output SHA-256 prefix `c4635ba3f0eb21d7` unchanged.

**Metrics and thresholds (lock before execution).** Accept: P1–P4 and P6 hold on all 9 runs each, and the full repository gate passes with no new failures against its recorded prior state. Reject: any predicate or sentinel failure, any control drift, IR diff beyond P1, or inspection finding an unshared extent computation on the probe path. Incomplete: build failure; compiler identity mismatch (record commit, diff hash, binary hashes as in baseline §2); probe source hash mismatch against baseline §3; exit 139 with all predicates green (P5 split); time cap reached.

**Scheduling.** The one-hour cap binds experiments, not the mandatory gate. Session 1 (≤1 h): inspection, patch, `scripts\build.bat`, identity record, probe matrix — Cycle 2 ran both drivers in about 8 minutes and the baseline lowerings in about 1 (file 12; baseline §4), leaving ample margin. Session 2: full gate as its own recorded run (~78 minutes per the compiled-state record); acceptance withheld until it passes. No waiving; no sharding proposed, since nothing shows the runner supports it.

**What changes my position.** Access sites doing manual byte arithmetic ⇒ the boundary must include them. Shared helper infeasible ⇒ Option A. A legal >8-aligned payload field ⇒ slot representation unsound; then payload-as-literal-struct becomes the proposal — still local, still no redesign. Crash persisting after P3/P4 pass ⇒ H-A dead; attribute nothing further to this defect. Either way, no inference about broad suite crash recovery: H5 stays untouched (file 11, G-153), and any change in gate crash counts is unattributed without matching stacks.


---

# Attachment: llm-council/active_judge/outputs/020-enum-repair-proposals-F.md

**RECOMMENDATION:** Use smallest declaration-side repair first. Make AST enum payload reservation match existing payload access aggregate layout for local non-generic enums. Evidence shows one declaration rule reserves payload differently while construction and `when` access use same `{ i32, i64, i32 }` layout.  
**RECOMMENDATION:** Do not add shared layout machinery unless code inspection finds declaration and access cannot share one existing layout computation without touching unrelated paths. Local defect needs one rule changed, not generator redesign.

**FACT:** Local enum declaration computes payload from unpadded field-size sum, rounded to `i64` slots, in `compiler/src/codegen/llvm/decl/enum.cpp:168-297`. For `(I32, I64, I32)`, result is payload `[2 x i64]`, or sixteen payload bytes. File 11, G-151.  
**FACT:** Construction and pattern access use LLVM aggregate `{ i32, i64, i32 }`, whose third field reaches payload bytes `[16,20)`, hence enum bytes `[24,28)`. File 11, G-151.  
**FACT:** Whole-value loads, stores, returns, parameters, and `when` temporaries use `%struct.Three`, whose current extent is twenty-four bytes. They cannot carry third-field bytes at `[24,28)`. File 11, G-151.  
**FACT:** Baseline v0.3.95 reproduces same enum type, twenty-four aggregate-access GEPs, six failed predicates, exit `139`, and unchanged struct controls. `llm-council/bench/2026-12-05-cycle3-baseline.md`, sections 1 and 5.

## Repair boundary comparison

**RECOMMENDATION:** First choice: change only AST declaration payload reservation in `compiler/src/codegen/llvm/decl/enum.cpp`. Compute reservation from field offsets and final aggregate extent equivalent to access aggregate, then retain existing `[N x i64]` representation. For `V(I32, I64, I32)`, payload must reserve twenty-four bytes, yielding `%struct.Three = type { i32, [3 x i64] }`, total extent thirty-two bytes.

**HYPOTHESIS:** This makes allocation, all `%struct.Three` copies, and `{ i32, i64, i32 }` access agree: third-field access reaches enum bytes `[24,28)`, inside thirty-two-byte value; copies carry those bytes.

**RECOMMENDATION:** Do not change construction or `when.cpp` for phase0y. Those sites already agree with each other on tested path. File 11, G-151.

**RECOMMENDATION:** Second choice only if inspection disproves first: add small AST-only helper returning payload field offsets, payload extent, and payload alignment. Declaration uses extent; construction and `when` use offsets or generated aggregate from same helper. Keep helper private to AST LLVM enum lowering. Do not touch registry rebuild, generic, imported, MIR, cache, or self-hosted paths.

**FACT:** Registry rebuilding, `llvm_struct_decl.cpp`, and MIR contain other enum sizing rules. File 11, G-153.  
**RECOMMENDATION:** Do not unify those rules in phase0y. They were not executed by baseline, and changing them exceeds local repair scope.

## Required inspection before edit

**RECOMMENDATION:** Voice B must inspect:

1. `compiler/src/codegen/llvm/decl/enum.cpp:168-297`. Identify exact reservation formula, tag placement, payload alignment, and emitted `[N x i64]` calculation.
2. `compiler/src/codegen/llvm/expr/call_enum.cpp:734-751`. Confirm every tested constructor derives field addresses from same field aggregate shape.
3. `compiler/src/codegen/llvm/control/when.cpp:889-959`. Confirm every tested extraction derives same shape.
4. All direct callers and declarations of any candidate local helper. Confirm no generic/imported/registry/MIR caller becomes affected.
5. Existing test-source conventions. Put retained regression where normal compiler direct-build tests compile user code through same AST path, or retain explicit direct-build probe if no such test exists.

**FACT:** Existing probe uses AST generator under `tml build ... --stage=parser:cpp --no-cache`; test runner, cache path, precompiled library, MIR, generic enums, imported enums, and reference access were not tested. File 11, “Not checked”; baseline, section 6.

**HYPOTHESIS:** A declaration-only change may be insufficient if declaration uses an ABI layout rule not exactly equal to LLVM layout of aggregate generated by access sites. Generated IR decides this, not source reasoning.

## Strongest risk

**HYPOTHESIS:** Fixing reservation to twenty-four payload bytes changes `size_of[Three]()` from twenty-four to thirty-two. This is intended representation correction on local path, but could expose assumptions about prior wrong enum size in untested paths.

**FACT:** Another registry sizing rule predicts a thirty-two-byte enum for same shape, while local declaration emits twenty-four-byte enum. File 11, G-153.  
**RECOMMENDATION:** Treat this as risk evidence, not authorization to repair registry path. Record any changed direct-path layout only.

## Minimal regression

**RECOMMENDATION:** Retain `layout_ha.tml` unchanged as defect regression. It already tests construction in caller, helper return, pass by value, `when` copies, boxed value, both sentinels, field readback, and process exit. File 12, `layout_ha.tml`.  
**RECOMMENDATION:** Add no new semantic case for phase0y unless inspection shows existing probe fails to expose changed declaration output. Existing case is necessary and sufficient for allocation/access/copy agreement.

**RECOMMENDATION:** Keep `layout_probe.tml` unchanged as mandatory matched struct control. It covers ordinary struct, local `@packed`, imported `@packed`, returns, mutable-reference writes, boxes, size, offsets, and sentinels. File 11, G-150; baseline, section 1.

**RECOMMENDATION:** Defer generic, imported enum, reference-in-place enum, cache, test runner, registry rebuild, and MIR cases. They answer H3/H4 or broader architecture questions, not whether phase0y fixes reproduced local defect. File 11, G-153 and “Not checked.”

## Pre-execution predictions and thresholds

**HYPOTHESIS:** Repaired enum IR contains `%struct.Three = type { i32, [3 x i64] }`, or an exactly equivalent thirty-two-byte representation. Third-field GEP through `{ i32, i64, i32 }` remains at enum bytes `[24,28)`.  
**HYPOTHESIS:** Repaired whole-value loads/stores, return, parameter, and `when` copies use same thirty-two-byte `%struct.Three` extent.  
**HYPOTHESIS:** All sixteen `layout_ha` predicates pass, both sentinels retain expected values, and process exits `0` in every run. Crash may disappear, but exit success measures it; no crash cause claim follows.  
**HYPOTHESIS:** `layout_probe` retains ninety passing predicates and exit `0` in every run.

**RECOMMENDATION:** Run three fresh IR-plus-executable builds per driver and three executions per executable, matching baseline protocol: nine executions for `layout_ha`, nine for `layout_probe`. Use existing direct-build commands and `--no-cache`. File 12; baseline, section 3.

**RECOMMENDATION:** Record before/after HEAD, compiler diff hash, binary hashes, `tml --version`, source hashes, IR hashes, cleaned outputs, allocation type line, all enum field GEPs, value-copy instructions, predicate counts, sentinel lines, and exits.

**RECOMMENDATION:** Accept only if all conditions hold:

- Enum allocation covers every accessed byte interval.
- Enum copy extent equals allocated representation extent.
- `layout_ha`: zero failures, all field predicates pass, both sentinel predicates pass, exit `0`, nine of nine runs.
- `layout_probe`: ninety of ninety predicates pass, exit `0`, nine of nine runs.
- IR proves tested code remains AST direct-build path.

**RECOMMENDATION:** Reject if any enum access remains outside allocated extent, any copy omits third-field bytes, any sentinel or control fails, any run crashes, or any process exits nonzero.

**RECOMMENDATION:** Mark incomplete if build fails, binary identity cannot be established, emitted IR cannot be retained, tested path differs from baseline, or time prevents all repetitions.

## Scheduling

**FACT:** Baseline probe sequence completed quickly enough for repeated direct builds and runs; full gate previously took seventy-eight minutes, per request.  
**RECOMMENDATION:** Run patch build plus both matched probe sets as one bounded experiment under one hour. Then schedule mandatory full gate as separate recorded gate, not as proof of local repair and not waived. If one-hour rule applies to every command batch without exception, full gate cannot satisfy that cap from known prior duration; record constraint conflict and obtain owner/judge scheduling decision before starting it.

**RECOMMENDATION:** Evidence changing position: choose shared AST helper if inspection finds multiple local AST access shapes not represented by declaration-only correction, or if repaired IR still has any out-of-range third-field access. Expand scope only if direct local regression passes and separately measured imported/generic/reference/registry/MIR case proves another concrete mismatch.


---

# Attachment: .rulebook/tasks/phase0y_enum-payload-reservation-matches-access/tasks.md

## 1. Implementation
- [x] 1.1 Commit baseline: the three repairs in the tree (phase0w, phase0p, phase0o) are committed first, so the pre-repair compiler is a commit; record its identity and re-run the Cycle 2 probes on it (three builds, three runs each) as the baseline
  - Done 2026-12-05, 16:15 to 16:17. The three repairs and phase0x are committed (v0.3.93, v0.3.94, v0.3.95); the baseline compiler is v0.3.95, sources of `55f1bd2c`, nothing uncommitted under `compiler/`, same binary hashes before and after. Record: `llm-council/bench/2026-12-05-cycle3-baseline.md`. Struct controls: 90 of 90 predicates, exit code 0, 9 of 9 runs. Enum case: predicates 3, 6, 9, 10, 14 and 15 fail and the program ends with a segmentation fault, 9 of 9 runs. The IR of each probe differs from the IR of Cycle 2 only in the two lines that carry the version string
- [x] 1.2 Open council Cycle 3 per 06-next-cycle-plan.md: dossier pointer in fixed-index.md, current-cycle section of 00-compiled.md, launch with --new-cycle; answer the judge's requests
  - Opened 2026-12-05 at 16:26. `fixed-index.md` has the baseline pointer and a Cycle 3 section; `00-compiled.md` is rewritten (current cycle, facts 5, 12, 13 and 14 brought up to date, facts 20 to 25 added; 17,000 of the 24,000 characters the judge can read); the five voices and Jev answered a test call; the loop was launched with `--new-cycle`. The judge's requests are answered under items 1.3 to 1.8 as they come
- [ ] 1.3 Verify the sites for the judge: declaration rule (compiler/src/codegen/llvm/decl/enum.cpp gen_enum_decl and gen_enum_instantiation), construction (expr/call_enum.cpp), matching (control/when.cpp), whole-value copies, the registry rebuild rules (core/llvm_types.cpp:864-909, decl/llvm_struct_decl.cpp:186-222) and the MIR rule (codegen/mir_codegen.cpp emit_enum_def); state which of them the repair must change
- [ ] 1.4 Repair in the AST generator: one rule decides both the reserved payload and the field offsets of a variant, for non-generic and generic enums; no field access outside the value
- [ ] 1.5 Regression tests under compiler/tests/compiler/regression/: the Cycle 2 enum case (construction, read where built, helper return, by-value argument, value held between two sentinels) plus the shapes (I8, I64, I8) and a four-field mixed-width variant; each asserts every field and both sentinels
- [ ] 1.6 Run hypothesis H3 of file 11 (an enum declared in one module and rebuilt from the registry in another unit: same size and offsets on both sides) and H4 (access in place through a reference to an enum held in a struct); repair what they show or record it as open with the evidence
- [ ] 1.7 Matched validation: Cycle 2 probes before and after on the same machine, three builds and three runs each: accesses fit the allocation, copies preserve the payload, every field and sentinel predicate passes, exit code 0, struct controls unchanged; report the crash at exit separately if it remains
- [ ] 1.8 Gate: the enum, option, result and when suites of compiler/tests and lib/core, the suites that crashed in the full run of 2026-12-05 for memory errors (std/db, std/http, std/protobuf) compared with that baseline, repeated before reading. Read four files of lib/core/tests on their own, three runs each: option_zip, option_zip_with2, option_inspect, outcome_transpose2. They still crash on v0.3.94 (0xC0000409, 0xC00000FF) after the number repair made the rest of their folders pass. Not traced; they are candidates only because they build tuple or nested enum payloads
- [ ] 1.9 Update or create documentation covering the implementation (docs/specs for enum layout, file 11 of the general review with the outcome, patch note, CHANGELOG, VERSION)
- [ ] 1.10 Write tests covering the new behavior
- [ ] 1.11 Run tests and confirm they pass

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass


---

# Attachment: llm-council/active_judge/docs/06-next-cycle-plan.md

# Next cycle: bounded enum layout repair

## Question

Can local enum allocation, payload field access and value-copy extent agree after bounded repair, without breaking supported controls?

## Starting evidence

**Fact:** Cycle 2 reproduced allocation/access disagreement and runtime corruption on tested AST path. Sources: `05-layout-experiment-decision.md`, experiment reply `018`, recorded findings G-150 through G-152.

**Fact:** Crashing instruction remains unlocated. Current evidence does not attribute broader suite crashes to this defect or demonstrate disagreement between generators.

**Recommendation:** Repair reproduced local defect before expanding architecture scope. `owner-pending-semantic-spine.md` remains owner recommendation, not authorization for redesign.

## Voices and sequence

1. Consult A, C, D, E and F independently on smallest repair boundary and regression protocol. Supply Cycle 2 evidence and relevant code facts; withhold B's proposed repair interpretation during proposals.
2. Hold one cross-critique. Ask B to verify actual allocation, access and copy sites, current compiler identity, shared-tree availability and bounded repair feasibility.
3. Record predictions before execution. Use Jev for disputed discrete choices, including any choice depending on D's proposal.
4. Request bounded code change and matched validation from B. If safe repair exceeds available scope, request smallest separating experiment instead; do not launch architecture work.

## Expected product

**Recommendation:** Local patch plus runnable regression retaining original failing enum case and supported controls. Record exact commands, source changes, compiler identities, generated layout/access/copy evidence, raw outcomes and limitations. No commit or publication required.

## Validation contract to lock before execution

**Recommendation:** Compare pre-repair and repaired compiler on same machine and same probe inputs. Preserve original failing artifacts; use only `.sandbox/` for scratch. Revalidate baseline if compiler identity changed.

**Recommendation:** Measure allocated extent, accessed byte ranges, copy extent, field readback, sentinel integrity and process exit. Repeat each runtime case three times, following Cycle 2 constraint.

**Recommendation:** Accept repair only when accesses fit allocated representation, copies preserve required payload, all tested field and sentinel predicates pass on every repetition, processes exit successfully, and supported controls retain expected behavior. Any mismatch or control regression rejects repair. Missing baseline, blocked build or uncertain path attribution yields incomplete validation, not success.

**Hypothesis:** Aligning allocation and copy extent with actual field layout removes reproduced field loss and sentinel corruption. Crash removal remains separately measured; crashes may have another cause.

## Constraints

**Recommendation:** Each experiment fits one hour wall-clock. Build compiler only through `scripts\build.bat`; verify produced binary rather than trusting wrapper success. Use `tml test <file>` or `tml build --stage=parser:cpp`, explicit integer types, and artifact-backed generator attribution. Record commit, binary identity and built uncommitted changes. No temporary directories, repository copies, worktrees, destructive git operations or branch switching. Leave `compiler-tml/` frozen. Never read `.env`.

## Completion criterion

**Recommendation:** Close with measured repair outcome and regression artifacts, or exact blocker and missing decision. Distinguish verified local repair, rejected repair and incomplete validation. Do not infer architecture correctness, MIR correctness or broad suite recovery from local success.
