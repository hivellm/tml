**RECOMMENDATION —** Test ordinary mixed-width struct through verified AST and MIR routes, then test packed counterpart through local and imported AST reconstruction. Treat compiler-computed size, LLVM layout, and runtime field behavior as separate observables; generator agreement alone cannot establish correctness.

**HYPOTHESIS —** Packed local/imported emission now agrees, but handwritten size calculation remains stronger mismatch candidate than generator selection.

## Scope and evidence

**FACT —** Historical inspection found separate local and imported AST emission sites, handwritten size calculation, name-based field lookup, and separate MIR struct emission (file 07, G-111). Inspection did not execute layout probes (file 07, G-111, “HYPOTHESIS, never run”).

**RECOMMENDATION —** Apply judge’s current routing and imported-packed corrections as binding premises. Do not rerun historical H1 expecting packed MIR output. Local/imported packed comparison tests AST reconstruction, not AST/MIR agreement.

**FACT —** Historical routing selected AST for local generics and imports containing executable definitions; test-library imports commonly selected AST (file 07, G-110). Those historical rules do not prove any probe’s current generator.

**RECOMMENDATION —** Interpret “computed layout” as layout values actually available in current compiler, including reachable size calculation and any checker metadata. Do not assume checker owns complete size/alignment/offset records merely because it records struct definitions.

## Verification gate

**RECOMMENDATION —** B should perform this bounded sequence before interpreting results:

1. Record commit, working-tree changes affecting compiler, compiler executable path and hash, and available evidence identifying which changes were built. If binary provenance cannot be established, mark it unknown; rebuild only through `scripts\build.bat` if remaining time permits. Never silently treat current source as matching existing executable.
2. Keep every probe, log, and generated artifact under `.sandbox/`. Never read `.env`. Leave `compiler-tml/` untouched.
3. Verify current syntax from existing passing examples: struct declaration, `@packed`, explicit integer typing, construction, mutation, function calls, test assertions, and local-module import. Verify `U8` availability before using sketches below.
4. Verify exact supported invocation for `tml build --stage=parser:cpp` and executable launch. Alternatively use `tml test <file>` for AST probes. Do not use broken default build/run path.
5. Find existing generator diagnostics and IR-retention mechanism. Confirm actual selection per compilation from branch-specific diagnostics or debugger observation at selection site. Imports, command names, and output appearance alone are insufficient evidence.
6. Verify whether `size_of` exists, its syntax, its implementation on each route, and whether invoking it changes routing. Verify any LLVM inspection tool against vendored version and emitted target data layout.
7. Validate result reporting with scalar-only control: correct predicate must pass; deliberately false predicate must fail. Restore correct predicate before layout runs. Use existing assertion mechanism or verified executable exit status, not assumed printing support.

**RECOMMENDATION —** Prefer existing diagnostics and debugger observation over compiler edits. If no route evidence or retained IR can be obtained within owner’s time limit, report missing observables rather than invent flags or begin instrumentation campaign.

## Minimal cases

**RECOMMENDATION —** Use following declaration sketch after syntax verification:

```tml
type Probe {
    lead: U8,
    value: I32,
    tail: U8,
    live: Bool,
}
```

**RECOMMENDATION —** Use distinct named, explicitly typed scalar inputs for every integer initialization, constructor field, call argument, and comparison. Use representable values taken from verified examples; keep `lead`, `value`, and `tail` distinguishable. Avoid tuples and closures because they add unrelated typing and lowering dependencies.

**RECOMMENDATION —** Each driver should construct `Probe`, check every field, mutate `value`, then verify changed field and unchanged neighbors. Repeat with `live` changed while other fields remain unchanged. Pass aggregate through supported helper call and return, then recheck fields if this needs no new unsupported feature.

**RECOMMENDATION —** Use same compiler executable, target, build configuration, and substantive driver body throughout.

| Case | **RECOMMENDATION — Construction and supported control** | **HYPOTHESIS — Prediction** |
|---|---|---|
| Ordinary MIR | Declare `Probe` locally in import-free, nongeneric driver. Verify MIR selection. | Runtime checks pass; emitted layout agrees with independent LLVM interpretation. |
| Ordinary AST | Copy same declaration and driver into separate probe file. Add smallest verified local generic declaration that selects AST without affecting driver semantics. | Runtime checks pass; physical layout equals ordinary MIR layout. |
| Packed local AST | Add verified `@packed` spelling to ordinary AST declaration. Keep routing marker and driver unchanged. | Emission is packed and runtime checks pass. Reachable handwritten size calculation may disagree with LLVM allocation size. |
| Packed imported AST | Move packed declaration into local module and import it. Keep driver and AST routing marker unchanged. | Emitted layout and runtime behavior match packed local case. Any shared size mismatch persists rather than becoming import-specific. |

**FACT —** Historical source read decorator names during local struct emission, while imported emission reconstructed from checker definitions (file 07, G-111). This supports moving declaration location as discriminating change.

**RECOMMENDATION —** Verify imported probe actually reaches imported reconstruction site. If compilation emits declaration through another path, label result “local/import packaging comparison,” not successful coverage of historical second emission site.

**RECOMMENDATION —** Ordinary AST versus ordinary MIR is genuine cross-generator comparison only after both routes are observed. If generic marker does not select AST, inspect current routing and use smallest supported alternative. Do not assume generator-forcing option exists.

**RECOMMENDATION —** Prefer explicit-parser builds for all cases if executable reporting is supported. If packed cases use `tml test`, disclose harness and import difference. Confirm they still use user-program codegen entry and AST branch; do not present test-only lowering as equivalent to user compilation.

## Measurements

**RECOMMENDATION —** Record following for every case and every repeat:

- Exact command, input hash, compiler hash, actual generator, exit status, and diagnostics.
- Selected type definition in LLVM IR, including packed status and actual field types.
- LLVM allocation size, ABI alignment, and field offsets when independently obtainable.
- Compiler-computed size and any available compiler-computed alignment or offsets, with producing function identified.
- Runtime results for construction, reads, mutation, unchanged neighbors, and supported aggregate call/return.
- Relevant field-address operations, allocation operands, and load/store alignments.

**EXTERNAL (unverified) —** LLVM target data layout determines allocation sizes and offsets; summing field widths is insufficient for ordinary structs. B must confirm emitted data-layout string, actual field types, and compatible vendored LLVM tooling before using LLVM interpretation as oracle.

**RECOMMENDATION —** Prefer existing LLVM inspection support. If absent, use small `.sandbox/` LLVM IR companion with exact emitted target triple, data layout, and struct definition. Obtain allocation stride and field offsets through LLVM constant GEP expressions, then expose comparisons through verified exit-status mechanism. First validate this measurement path against scalar control. Use only already-supported vendored tool invocation; abandon companion if setup threatens time bound.

**EXTERNAL (unverified) —** LLVM can represent type stride and field offsets through constant GEP expressions. B must verify acceptance and evaluation with installed LLVM version. Such companion measures LLVM interpretation, not TML runtime behavior, and does not exercise TML generator.

**RECOMMENDATION —** If `size_of` is supported, record its result and inspect emitted IR to establish whether it comes from handwritten compiler computation or LLVM-derived expression. Compare like quantities: allocation size against allocation size, not bit width or store size.

**RECOMMENDATION —** If `size_of` changes generator selection, keep original case intact and label added size probe separately. If computed layout cannot be observed, report “computed layout unavailable”; passing runtime checks must not fill that gap.

**RECOMMENDATION —** Do not add TML pointer arithmetic merely to measure offsets. Prefer IR evidence and LLVM interpretation. If existing examples establish safe supported address comparison, runtime field offsets can supplement results, but are not prerequisite.

**EXTERNAL (unverified) —** Successful packed-field reads do not prove emitted load/store alignment promises are valid. B must compare actual field offsets and enclosing allocation alignment against emitted access alignment, using LLVM semantics verified for vendored version.

## Repetition, thresholds, and interpretation

**RECOMMENDATION —** Repeat each case three times before interpretation, as judge requires. Verify generator for every compilation. Use supported clean-output or cache-bypass mechanism only after checking it; otherwise disclose cached compilation and distinguish repeated execution from repeated lowering.

**HYPOTHESIS —** Predicted ordinary AST/MIR emitted-layout differences: **zero**. Predicted packed local/imported emitted-layout differences: **zero**. Any reproducible allocation-size, alignment, or offset difference falsifies corresponding prediction.

**HYPOTHESIS —** Predicted runtime predicate failures: **zero** across cases. Any reproducible failure with valid scalar control falsifies prediction, but does not by itself establish layout as cause.

**HYPOTHESIS —** If current reachable size helper retains historical ordinary-struct treatment for packed input, packed compiler-computed size will differ from LLVM allocation size. Exact agreement for both packed cases falsifies that prediction for exercised helper; failure to reach helper leaves it untested.

**RECOMMENDATION —** Call observable layout disagreement established when repeated results show either:

- Compiler-computed layout disagrees with independently interpreted emitted LLVM layout for same type and target.
- Equivalent ordinary AST/MIR cases disagree on physical layout.
- Equivalent packed local/imported AST cases disagree on physical layout.
- Runtime field failure is traced to wrong offsets, allocation extent, field indexing, or access alignment.

**RECOMMENDATION —** Require discrepancy to recur in all judge-required repetitions before calling it stable. Report inconsistent repeats separately with provenance and cache evidence.

**RECOMMENDATION —** Separate layout discrepancy from demonstrated user-program misbehavior. Wrong size exposed by supported language operation is observable even if direct field reads pass; dormant helper discrepancy found only by debugger is internal disagreement, not yet demonstrated user-visible failure.

**RECOMMENDATION —** Classify parser errors, unsupported syntax, import-resolution failures, and unrelated linker failures as blocked probes, not layout mismatches. Do not expand into repairs or broad suite.

## Evidence that changes position

**RECOMMENDATION —** Agreement among reachable compiler calculations, independent LLVM layout, access-alignment checks, and runtime predicates would support “no disagreement observed on these current paths.” It would weaken priority of suspected size-calculator defect, not prove duplicated logic harmless.

**RECOMMENDATION —** Any stable mismatch on verified production route would support narrowly scoped defect report containing minimal source, compiler provenance, actual route, emitted type, expected layout evidence, and runtime consequence if observed. Neither outcome warrants architecture migration from this experiment alone.
