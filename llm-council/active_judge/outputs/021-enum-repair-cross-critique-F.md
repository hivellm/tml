Declaration-only repair remains best first boundary only after B proves one corrected declaration controls tested allocation and copy sites. Shared helper has stronger drift prevention, but no evidence yet proves both rules share identical inputs, lifetime, or supported type domain.

**FACT — task file, 1.3–1.5:** Site verification remains unchecked. Task 1.4 requires one AST rule deciding reservation and field offsets for non-generic and generic enums. Task 1.5 requires Cycle 2 case, `(I8, I64, I8)`, and four-field mixed-width variant under `compiler/tests/compiler/regression/`. This overrides F’s unchanged-probes-only coverage position. `tasks.md`, 1.3–1.5.

**FACT — file 11, G-151:** Local declaration reserves `[2 x i64]` for `(I32, I64, I32)`, while constructor and matcher use literal `{ i32, i64, i32 }`; third field reaches enum bytes `[24,28)`, outside 24-byte named value. Whole-value operations use `%struct.Three`.

**FACT — file 11, G-153:** Registry rebuild has different aligned arithmetic and predicts 32-byte representation. Other sizing rules exist in `llvm_struct_decl.cpp` and MIR. Cross-unit disagreement remains unmeasured.

## Boundary decision

**RECOMMENDATION:** First inspect. Then choose declaration-only only if B proves all tested local non-generic declaration, allocation, return, parameter, assignment, and `when` temporary paths use corrected named LLVM type without independent extent or copy-size calculation.

**RECOMMENDATION:** Choose bounded shared AST helper if B finds:
1. `gen_enum_decl` and `gen_enum_instantiation` both active for required local/generic paths;
2. registry or another AST declaration producer can emit same tested type;
3. declaration and access separately calculate offsets from same semantic inputs;
4. private declaration arithmetic would duplicate known layout rule.

**RECOMMENDATION:** Helper scope must meet task 1.4: one rule returns variant field offsets, required payload extent, and required alignment. It must serve non-generic and generic enum AST lowering. Do not extend into MIR, imports, cache, or registry rebuild unless B proves active tested path.

### Strongest objection: declaration-only

**HYPOTHESIS:** Declaration-only can leave generic instantiation, alternate AST declaration, or explicit copy-size path using old calculation. It can make reproduced local IR fit while task 1.4 remains unmet. Existing evidence identifies multiple rules, not which rules execute together. B must inspect and trace this.

**HYPOTHESIS:** Declaration-only manual alignment can duplicate wrong type-lowering assumptions for nested, packed, named, array, or high-alignment fields. Primitive success cannot prove general supported enum layout.

### Strongest objection: shared helper

**HYPOTHESIS:** Shared helper can falsely unify rules with different inputs or phases: AST semantic types, lowered LLVM types, registry reconstruction, and module DataLayout availability may differ. It can spread one incorrect rule into currently unrelated paths. B must map callers, inputs, and emitted declarations before extraction.

**RECOMMENDATION:** Do not call shared helper “better” because two code blocks look similar. Require evidence both consume same lowered field types, same target layout, same empty-variant rules, same trailing padding rule, and same carrier alignment assumptions.

## Factual errors and unsupported dependencies

**FACT — task file, 1.4:** F recommends no shared rule unless declaration/access cannot share existing calculation. This conflicts with explicit required outcome: one rule decides reservation and field offsets for non-generic and generic enums. F’s proposed phase boundary is too narrow. `tasks.md`, 1.4.

**FACT — task file, 1.5:** F recommends no added semantic case. This conflicts with required regression shapes, including `(I8, I64, I8)` and four-field mixed-width variant. `tasks.md`, 1.5.

**RECOMMENDATION:** Minimum coverage is not A/C/D’s optional extra suite and not F’s unchanged probes only. Required minimum:
- retained byte-identical `layout_ha.tml`;
- retained `layout_probe.tml` control;
- committed regression Cycle 2 case;
- `(I8, I64, I8)`;
- four-field mixed-width variant;
- every field and both sentinels for task-required cases.

**HYPOTHESIS:** Add unaffected `(I32, I64)` only if it fits bounded experiment time after required coverage. It is useful control, not task-required minimum.

**FACT — task file, 1.4:** “Task item 1.4 now available as B’s reading” is B testimony, not independent measured evidence. It cannot establish helper correctness, actual generated IR, generic reachability, or runtime behavior. `tasks.md`, 1.4.

**RECOMMENDATION:** Record B’s reading separately from source-backed findings. Require code locations, caller chain, input types, and emitted IR evidence before treating it as verified.

## E’s IR prediction

**HYPOTHESIS:** E’s claim that repaired `layout_ha` IR changes only `%struct.Three` type line is too strong. Size and offset observables changing from 24/40/32 to predicted repaired values can change emitted integer constants, GEP indices, comparison constants, format-call arguments, globals, or debug/output code. E itself predicts changed `size_of[Three]`, `HaBox` size, and field offset. Those outputs likely require changed IR somewhere unless calculated at runtime through unchanged code.

**RECOMMENDATION:** Replace E P1 with:
- required enum declaration, allocation, access intervals, and copy representation must agree;
- `layout_probe` IR remains baseline-identical modulo approved version metadata;
- `layout_ha` IR differences must be enumerated and limited to consequences of corrected enum extent/layout plus approved version metadata;
- no unrelated function, generator marker, or control-path change.

**RECOMMENDATION:** A failed “only enum type/version lines changed” prediction falsifies E’s narrow prediction. It does not itself reject repair. Reject repair only if extra IR change is unexplained, changes unrelated semantics, masks path attribution, causes control regression, or indicates another producer/calculation must join repair.

## Crash classification

**FACT — file 11, G-152:** Exit crash is unlocated. Corruption does not identify crashing instruction or cause.

**RECOMMENDATION:** If post-repair accesses fit allocation, copy extents preserve payload, and field/sentinel predicates pass, classify result as **layout agreement verified**.

**RECOMMENDATION:** If any required executable still exits nonzero, classify **complete runnable repair rejected** under validation contract. Do not call result “incomplete” merely because predicates passed; required exit criterion was measured and failed. Preserve separate layout result.

**RECOMMENDATION:** Do not infer crash cause from either outcome:
- crash disappearance does not prove prior out-of-bounds store caused crash;
- crash persistence does not prove layout repair wrong;
- causal claim needs located failing instruction plus evidence linking it to pre/post change.

## LLVM DataLayout

**EXTERNAL (unverified):** LLVM `DataLayout`/`StructLayout` APIs can compute ABI offsets and allocation size for LLVM `StructType` in normal LLVM C++ APIs. Text LLVM IR emission alone does not prove compiler has usable in-process LLVM module/DataLayout at enum-lowering time. B must inspect vendored LLVM 23 interfaces, project linkage, module construction, target DataLayout initialization order, and whether enum lowering has access to same target layout used by emitted IR.

**RECOMMENDATION:** Do not make DataLayout API helper mandatory yet. If unavailable or initialized too late, use inspected existing arithmetic only after proving it matches emitted target datalayout for required field classes. If available, still verify carrier `[N x i64]` provides required payload alignment; extent alone does not prove alignment.

**RECOMMENDATION:** B must enumerate legal enum payload LLVM types and maximum required alignment. Any supported type needing alignment greater than carrier guarantee stops this repair boundary for owner decision.

## Exact B inspections

**RECOMMENDATION:** B must inspect and record:
1. Current `gen_enum_decl` and `gen_enum_instantiation` bodies in `compiler/src/codegen/llvm/decl/enum.cpp`; all reservation, offset, max-variant, empty-variant, generic, tag, carrier, and tail-padding branches.
2. `call_enum.cpp` and `when.cpp`; exact lowered aggregate types, GEPs, alignment operands, and whether offsets are LLVM-derived or manual.
3. Local declaration producer call graph; registry rebuild, `llvm_struct_decl.cpp`, MIR, memoization, type cache, and emission-order paths. State which execute for each required regression.
4. All `memcpy`, `memset`, loads, stores, allocas, return lowering, parameter lowering, assignment, boxing, and temporary creation on retained path. Record explicit byte sizes if any.
5. Existing aligned rule in `llvm_types.cpp`; compare field-type source, alignment lookup, tail padding, rounding, and variant selection against declaration code.
6. `size_of` and `field_offset` lowering. Determine whether changed results require changed IR constants.
7. B’s task-1.4 reading. Quote exact functions and caller evidence. Treat no claim as independently verified until artifact-backed.
8. LLVM module/DataLayout construction, setup order, and API availability in vendored LLVM 23.
9. Test runner support: filtering, sharding, resumability, shared setup, per-batch manifest, and whether partitions preserve gate semantics.

## Gate and schedule

**FACT — request:** Recorded full repository run took 78 minutes. Experiment cap is about one hour. Repository gate cannot be waived.

**RECOMMENDATION:** Do not accept E’s separate-session claim that cap does not bind gate. No supplied rule grants gate exemption. Do not schedule one known 78-minute run as compliant experiment.

**RECOMMENDATION:** Conditional schedule only: B verifies runner-supported partitioning and proves aggregate batches preserve identical gate membership, configurations, setup, ordering dependencies, compiler/tree identity, and result semantics. Each batch stays within cap. Record manifest, exclusions, commands, identities, and aggregate outcome.

**RECOMMENDATION:** If runner lacks such support, or partition changes gate semantics, report gate scheduling blocker. Keep repository acceptance pending. Do not waive gate and do not invent separate “gate” label as exemption.

## Final conditional predictions

**HYPOTHESIS:** If B confirms one authoritative AST layout rule, carrier alignment sufficiency, and corrected declaration feeds all required local copies, `(I32, I64, I32)` declaration will reserve at least 24 payload bytes; expected existing carrier form is `[3 x i64]`, total extent 32 bytes. A different valid representation does not fail repair if measured capacity, alignment, offsets, and copies satisfy contract.

**HYPOTHESIS:** Required affected shapes will fail before repair or expose mismatch, then pass every field/sentinel check after repair. Pre-repair success of `(I8, I64, I8)` falsifies current shape inference, not automatically repair direction.

**HYPOTHESIS:** Repaired local executable exits 0 in every required repetition. One nonzero exit falsifies complete runnable-repair prediction, while not falsifying separately measured layout agreement.

**RECOMMENDATION:** Local acceptance threshold: all required access intervals inside allocation; required alignment holds; all observed copy extents preserve payload; all required predicates and sentinels pass in every repetition; all required exits are 0; struct control unchanged; generated artifacts prove same AST direct-build path.

**RECOMMENDATION:** Final repository acceptance threshold: local threshold plus semantically equivalent full mandatory gate completion. Evidence changing position: B finds active alternate producer, independent copy length, unsupported carrier alignment, or unavailable equivalent gate partitioning.
