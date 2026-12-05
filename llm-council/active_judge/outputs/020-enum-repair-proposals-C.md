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
