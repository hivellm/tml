# Proposal: phase0y_enum-payload-reservation-matches-access

## Why
Council Cycle 2 (2026-12-05) reproduced a compiler defect on the AST generator: an enum variant with the fields (I32, I64, I32) is emitted as { i32, [2 x i64] } (16 bytes of payload) and accessed through { i32, i64, i32 } (24 bytes). The third field is stored and loaded at bytes [24,28) of a 24-byte value and no whole-value copy carries it. In the probe the third field never reads back, a neighbouring value is overwritten, and the program ends with a segmentation fault in 15 of 15 runs. The council's decision (llm-council/active_judge/docs/05-layout-experiment-decision.md) recommends a local repair with the reproducer kept as a regression. Facts: docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md (G-150 to G-154); probe sources: file 12 of the same folder.

## What Changes
Make the payload reservation of an enum agree with the way its variant fields are accessed in the AST generator, so that every field of a multi-field variant lies inside the value and survives copies, returns and matching. Keep the Cycle 2 enum probe as a regression test, with the struct controls. Run as council Cycle 3 (plan: llm-council/active_judge/docs/06-next-cycle-plan.md): proposals and predictions by the voices, the change and the matched before/after measurement by voice B. No architecture work: the other sizing rules (registry rebuild, MIR) are examined only as far as the repair needs, and what is not repaired is recorded as open.

## Impact
- Affected specs: docs/specs (enum layout section), docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md
- Affected code: compiler/src/codegen/llvm/decl/enum.cpp (declaration and generic instantiation), possibly expr/call_enum.cpp, control/when.cpp, core/llvm_types.cpp and decl/llvm_struct_decl.cpp; new regression tests
- Breaking change: NO
- User benefit: Removes an out-of-bounds write and read for every enum variant whose padded field layout extends past the unpadded sum of its field sizes; a candidate cause of memory-error crashes in the test suite
