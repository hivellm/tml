**RECOMMENDATION:** Test ordinary narrow-field structs across verified AST/MIR paths, then packed structs across local/imported AST reconstruction paths. Do not reuse historical H1 or treat generator agreement as correctness.

**HYPOTHESIS:** Runtime field behavior will agree in these cases, but packed or narrow-field size calculations remain plausible disagreement points. Evidence must connect each observed size to its actual calculator and emitted LLVM type.

## Scope and controls

**FACT — file 07, G-111:** Historical inspection found separate local and imported struct emission, a string-based size calculator, and separate MIR layout emission. Inspection did not execute layout probes.

**FACT — judge’s Cycle 2 update, no finding ID supplied:** Current routing sends declared/imported packed and narrowed-repr types to AST; imported packed support was repaired. Historical H1 is no longer valid as written.

**RECOMMENDATION:** Interpret “currently in use” as compilation through supported current commands, with generator identity observed rather than inferred. Keep experiment within owner’s approved layout scope.

**RECOMMENDATION:** Use `tml build --stage=parser:cpp` for executable probes, after B verifies complete command syntax and artifact location. Run produced executable directly. Use `tml test <file>` only if executable probes cannot supply a reliable result channel; label that substitution and reverify routing.

**FACT — file 07, G-110:** Historical test-library integration belonged to AST branch. Adding `use test` can therefore invalidate a proposed MIR control.

**RECOMMENDATION:** Keep sources, diagnostic files, logs, and outputs under `.sandbox/`. Do not inspect `.env`, modify `compiler-tml/`, create repository copies, or start unrelated repairs.

## Verification gate

**RECOMMENDATION:** B should complete these checks before interpreting any result:

1. Record commit, compiler executable path, executable timestamp or hash, relevant compiler working-tree changes, and whether those changes were built into this executable. If rebuilding is necessary, use only `scripts\build.bat`. If executable provenance remains unknown, stop rather than attribute results to current source.
2. Check current CLI implementation and nearby working examples for explicit C++ parser selection, output placement, retained LLVM IR, executable entry syntax, module imports, struct construction, field mutation, and typed literals.
3. Verify how generator selection can be observed. Use existing diagnostics if available. Otherwise, add a narrowly scoped diagnostic at actual branch entry, rebuild through `scripts\build.bat`, and use that same executable for every case. Record this change.
4. Verify whether `size_of` works for these types and trace its implementation. Separately locate callers of `compute_llvm_type_byte_size`. Do not assume either mechanism uses the other.
5. Verify a result channel with a successful executable and a deliberately failing executable. Prefer exit status over printing. Confirm that failure is distinguishable from compilation, linking, or launch failure.
6. Verify module imports resolve the intended `.sandbox/` file, not an existing module or cached artifact. Use current supported cache controls only after checking their implementation.

**RECOMMENDATION:** Cap this gate at roughly one quarter of the available hour. If parser, executable provenance, generator observation, or result-channel problems consume that budget, report a blocked experiment rather than begin repairs.

## Minimal source family

**RECOMMENDATION:** Use these structural sketches, not presumed executable TML syntax:

```text
Control {
    left: I32,
    right: I32
}

Narrow {
    head: Bool,
    value: I16,
    tail: Bool
}

@packed
Packed {
    head: U8,
    value: I64,
    tail: U8
}
```

**RECOMMENDATION:** Adapt syntax from current working examples. Give every integer expression an explicit type, including call arguments, constructors, field assignments, helper returns, indices, and exit statuses. Avoid tuples and closures.

**RECOMMENDATION:** Give fields distinct, nonzero, in-range typed values. For `Narrow`, use different Boolean values. Construct each value, pass it to a non-generic helper, return it where supported, mutate each field separately, and verify all fields after each mutation. Inspect retained IR to confirm which operations survived compilation; do not invent an optimization-disabling flag.

**RECOMMENDATION:** Run this bounded matrix:

| Case | Source variation | Required observation | Comparison |
|---|---|---|---|
| Ordinary MIR candidate | Local `Control` and `Narrow`; no imports, generics, or destructors | Actual MIR branch | Ordinary-type baseline |
| Ordinary AST candidate | Same definitions and checks; add one supported, unused generic declaration | Actual AST branch | Genuine AST/MIR comparison |
| Imported ordinary AST | Import identical definitions; retain same AST-routing declaration | Actual AST branch and imported-type reconstruction | Local/imported AST comparison |
| Local packed | Local `Control` and `Packed` | Actual AST branch | Packed baseline |
| Imported packed | Import identical definitions | Actual AST branch and imported-type reconstruction | Local/imported AST comparison |

**FACT — file 07, G-110:** Historical routing treated local generic declarations as an AST-selection condition.

**RECOMMENDATION:** B must confirm that unused generic declaration still selects AST now. If it does not, use another existing, supported AST-selecting source condition and document its semantic effect. Do not add a generator-forcing option.

**RECOMMENDATION:** Keep ordinary baseline identical between MIR and AST apart from verified routing declaration. Keep packed local/imported cases identical apart from declaration location. Do not count packed cases as AST/MIR comparisons.

## Measurements

**RECOMMENDATION:** For every case, record:

- Compiler identity, complete command, source identity, and actual generator.
- Compilation, linking, launch, and program exit results separately.
- Exact LLVM struct definition, target triple, and data-layout string.
- Emitted field indices, allocation types, and field-address operations.
- Language-visible size, if verified available.
- Relevant internal size-calculator result, including input LLVM type string and caller.
- Runtime field-check results.

**RECOMMENDATION:** Compare three distinct authorities:

**Computed layout.** Record language-visible size and relevant internal calculator output separately. If calculator executes, capture its caller and result using existing diagnostics or a narrowly scoped logging change. A calculator that never executes is an untested risk, not an observed mismatch.

**Emitted layout.** Derive allocation size, ABI alignment, and field offsets from exact emitted type and target data layout, independently of TML’s calculator.

**Runtime behavior.** Require distinct field values to survive construction, call boundaries, returns where supported, and isolated mutation. This tests field indexing and access behavior, not merely generator text agreement.

**EXTERNAL (unverified):** LLVM’s `DataLayout` facilities can determine allocation sizes and field offsets for LLVM types. B must check vendored LLVM APIs or installed tools and confirm that any chosen facility uses this module’s exact data layout.

**RECOMMENDATION:** Prefer an existing LLVM inspection tool. If unavailable, use a small diagnostic-only LLVM IR derivative under `.sandbox/`, with offset and size expressions folded by an existing vendored LLVM tool after verifying supported syntax and options. Keep original TML-emitted IR unchanged for runtime tests.

**RECOMMENDATION:** Label that derivative as an emitted-layout oracle, not another TML compilation path. Do not introduce new C/C++ runtime code for this experiment. If no independent oracle can be established within budget, report emitted type text without claiming measured byte offsets.

**RECOMMENDATION:** Do not use pointer subtraction, raw-byte reads, or `size_of` as interchangeable evidence. Add runtime stride or field-address measurements only if B first verifies those operations’ typing and implementation. Otherwise, retain field-behavior checks and state that runtime physical offsets were not measured.

## Baseline, repetition, and thresholds

**RECOMMENDATION:** Use one compiler executable and one machine throughout. Run `Control` first to establish that typed construction, field mutation, function calls, result reporting, and any size query work independently of packed or narrow-field handling.

**RECOMMENDATION:** Compile and execute every case three times before interpretation, as required by judge. Retain run-specific logs and actual generator observations. B must establish whether repeated commands compile or reuse cached results; cached repetition checks stability but is not independent code generation.

**RECOMMENDATION:** Apply these decision rules:

- **Confirmed internal disagreement:** A computed size, alignment, or offset differs from independent emitted-layout oracle, and disagreement repeats across all required runs.
- **Confirmed runtime layout defect:** Field checks fail repeatably while `Control` passes, and emitted operations or physical-layout evidence identify layout as cause.
- **Confirmed local/imported reconstruction disagreement:** Equivalent local/imported types produce different layout properties under verified AST generation.
- **Confirmed AST/MIR disagreement:** Equivalent ordinary types produce different layout properties or field behavior under verified different generators.
- **No disagreement observed:** Every available comparison agrees and field checks pass. Report unmeasured properties explicitly.
- **Inconclusive:** Generator identity, executable provenance, calculator execution, result channel, or unrelated compilation failures prevent comparison.

**RECOMMENDATION:** Any repeatable layout mismatch is sufficient to answer “yes” within its demonstrated scope. No mismatch across this matrix supports only “not observed in tested paths,” not global correctness.

## Predictions and falsification

**HYPOTHESIS:** Predictions below use a zero-disagreement threshold; they are predictions, not measurements.

| Case | Predicted outcome | Result that disproves prediction |
|---|---|---|
| `Control`, wherever included | Computed/emitted properties agree where measured; field checks pass | Any repeatable disagreement after harness validation |
| Ordinary MIR versus AST | `Narrow` has equal emitted layout and passing field checks | Any repeatable emitted-layout difference or layout-caused field failure |
| Ordinary local versus imported AST | Layout and field behavior agree | Any repeatable reconstruction difference |
| Packed local versus imported AST | Both preserve packed emission and passing field behavior | Missing packed emission, different physical layout, or layout-caused field failure |
| Executed size queries/calculators | Returned size matches emitted allocation size | Any repeatable mismatch against independent oracle |

**FACT — file 07, G-111:** Historical string-based calculator assigned special alignment handling to `i1`, `i32`, and `float`, assigned another alignment to remaining types, and lacked a packed case.

**HYPOTHESIS:** If that implementation remains unchanged and executes for these aggregates, size agreement is the weakest prediction. `Narrow` probes narrow scalar handling; `Packed` probes omission of packing.

**RECOMMENDATION:** Change position toward a concrete layout defect only after repeatable disagreement has identified its generator, reconstruction path, and consumer. Change position toward lower immediate risk if current source shows repaired calculations and measured callers agree with independent emitted-layout results. Neither outcome warrants architecture migration from this experiment alone.
