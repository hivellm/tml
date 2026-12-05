**Position.** Run three-case packed matrix first: ordinary control, local packed, imported packed. This isolates active AST reconstruction with least syntax and routing risk. Do not add AST/MIR, `Bool`, `@repr`, or `@simd` unless core matrix passes and time remains.

**FACT — file 07, G-110/G-111, quoted in proposals A/C/D/F.** Historical review found separate local/imported AST struct emission and handwritten size logic. It did not run probes. Current routing and imported-packed repair are premises from judge update, not measured results.

**FACT — `docs/specs/25-DECORATORS.md`, §8.2.3–8.2.5.** Specification claims `@packed` emits LLVM packed layout and routes affected files to AST. This is B-authored current-code claim, not evidence that current binary or active route does so.

**FACT — `.rulebook/.../tasks.md`, 1.6.** Task claims imported registry struct typedef sites ignore `is_simd`, except `runtime_modules`. This is an unverified review claim, not experiment result.

## Strongest objection by proposed scope

### Packed-only: local/imported/control

**RECOMMENDATION.** Choose this scope.

**FACT — file 07, G-111, quoted in A/C/D/F.** Local and imported struct emission historically had distinct reconstruction sites. Local-versus-imported packed therefore changes one relevant variable.

**Strongest objection.** Packed runtime reads alone may all pass while reachable language-visible size or internal allocation-size calculation disagrees with LLVM layout. A field round-trip tests accesses and values, not allocation extent, ABI alignment, or calculator use.

**RECOMMENDATION.** Fix objection with separate observations. Record language-visible `size_of` only if supported and trace its producer. Record internal calculator result only if B proves caller reachability. Derive LLVM allocation size, ABI alignment, and offsets from exact emitted type plus emitted data-layout string. Do not call these one “size.”

### Ordinary AST/MIR plus packed

**RECOMMENDATION.** Do not include in required matrix.

**FACT — `docs/specs/25-DECORATORS.md`, §8.2.5.** Packed types must route to AST, so packed cases cannot compare AST against MIR.

**FACT — file 07, G-110, quoted in C/D/E/F.** Historical AST-selection conditions included imports, generics, and test-library integration. They do not prove present routing.

**Strongest objection.** A proposed AST-routing marker, especially unused generic declaration or added import, changes source/module environment beyond generator choice. If routes differ, result may be routing/import reconstruction difference, not generator difference. If marker syntax or route cannot be verified quickly, this consumes hour without strengthening packed conclusion.

**RECOMMENDATION.** Make ordinary AST/MIR optional only after core matrix. Require same ordinary source body except one currently verified routing condition, actual branch-entry evidence for every compile, same target/data layout, and no test-only path. Otherwise report cross-generator comparison unobserved.

### Added `Bool` / `@repr` / `@simd`

**RECOMMENDATION.** Exclude from required matrix.

**FACT — file 07, G-111, quoted in A/E.** `Bool` machine representation across emission sites was not checked historically.

**FACT — `docs/specs/25-DECORATORS.md`, §8.2.2.** `@repr` applies to enums, not structs, and payload enum layout introduces tag, payload, match, and copy lowering.

**FACT — `.rulebook/.../tasks.md`, 1.6.** `@simd` registry emission is a recorded leftover claim.

**Strongest objection.** These cases each introduce separate type-class semantics. `Bool` tests scalar lowering; `@repr` tests enum/tag/payload behavior; `@simd` tests vector layout and possibly routing. A failure would not discriminate packed local/imported reconstruction. `@simd` is valuable later, but its task claim is not proof of reachable current-path defect.

**RECOMMENDATION.** Optional priority: imported `Bool` only after clean packed matrix and only if same source idiom works. Defer `@repr` and `@simd`.

## Smallest discriminating matrix

| Case | Change from baseline | Required route | Prediction | Falsifier |
|---|---|---|---|---|
| C0 ordinary control | `I8, I32` ordinary struct | observed supported route | LLVM ordinary type; field reads/mutation pass | Harness, route, IR capture, or scalar/aggregate behavior fails |
| C1 local packed | Add verified `@packed` | observed AST | packed emitted type; LLVM layout matches reachable size authority; fields pass | Plain emitted type, layout-authority mismatch, or layout-caused runtime failure |
| C2 imported packed | Move C1 declaration and helpers to local imported module | observed AST and imported reconstruction | Same packed LLVM layout and behavior as C1 | C1/C2 physical-layout difference, ABI/type mismatch, or layout-caused failure |

**RECOMMENDATION.** Use `I8` plus `I32`, not `U8`, unless B verifies current accepted spelling. Use syntax copied from passing repository examples. Type every integer literal, including constructors, assignments, helper calls, comparison values, and return values.

**RECOMMENDATION.** C2 needs construction, field reads, and isolated field mutation inside same ownership model as C1. Do not use A’s `write_a(p: IP, v: I8)` as evidence that caller’s `x` mutated. `p` is by-value in sketch; helper mutation may affect only callee copy. It can test callee field access, not caller mutation. Either return modified aggregate and rebind caller, or test mutation directly in caller, only after B verifies supported value semantics.

**RECOMMENDATION.** Avoid C’s unused-generic marker, E’s `impl Drop` marker, `print`, pointer casts, pointer arithmetic, tuples, closures, unknown decorators, and hand-written “sketch” syntax. `decorator` declarations and `quote` are explicitly unsupported. **FACT — `docs/specs/25-DECORATORS.md`, status block.**

## Baseline and metrics

**RECOMMENDATION.** Before C0, record commit, `git status --porcelain`, compiler executable path/hash or timestamp, and evidence that executable includes recorded working-tree state. Rebuild only with `scripts\build.bat`. Use `.sandbox/` only. No `.env`; no `compiler-tml/`.

**RECOMMENDATION.** Verify exact supported explicit-C++ parser command and artifact location before probes. If `tml test` is only supported result channel, prove it uses same user-program codegen entry and record actual generator. Do not infer generator from imports, IR resemblance, type spelling, or command name.

**RECOMMENDATION.** Per case, three repeats with same compiler and machine. Record:

1. Actual generator, from current branch-entry evidence or existing diagnostics.
2. Exact LLVM definition, target triple, data-layout string, allocation type, GEP indices, load/store alignments.
3. LLVM allocation size, ABI alignment, field offsets, derived from exact emitted type and emitted data layout.
4. Language-visible size, only if facility compiles and implementation is identified.
5. Internal size calculator output, only if B proves specific caller reaches it.
6. Runtime construction/read/mutation checks.

**EXTERNAL (unverified).** LLVM textual `<{ ... }>` normally denotes packed aggregate, but textual form alone does not measure offsets or prove generator identity. B must confirm LLVM 23 syntax and evaluate layout against emitted module data layout.

**RECOMMENDATION.** Treat these as distinct:
- Checker metadata or source intent: not computed layout.
- Language-visible `size_of`: language-visible size only.
- LLVM allocation size: LLVM layout only.
- Runtime fields: access behavior only.
- Internal calculator: measured only when reachable caller/result is shown.

## Thresholds and stop rules

**HYPOTHESIS.** C0, C1, and C2 will pass all runtime checks in all three repeats.

**HYPOTHESIS.** C1 and C2 will have equal packed LLVM allocation size, alignment, offsets, field order, and field types.

**HYPOTHESIS.** If reachable language-visible or internal size logic handles packed correctly, it equals LLVM allocation size for same emitted type and target.

**RECOMMENDATION.** Call observable layout disagreement only after same mismatch appears in all three repeats:
- C1/C2 differ in LLVM physical layout; or
- reachable compiler-reported size/alignment/offset differs from LLVM equivalent quantity; or
- runtime failure has causal evidence in wrong allocation size, offset, field index, ABI type, or invalid access alignment.

**RECOMMENDATION.** Do not call these defects alone: LLVM renamed type names, harmless IR textual/naming differences, IR resemblance, nondeterministic output without stable layout evidence, verifier failure without mixed-layout evidence, or runtime assertion failure without causal layout evidence.

**RECOMMENDATION.** Stop immediately and report blocked/inconclusive if C0 fails, compiler provenance is unknown, generator cannot be verified, supported syntax cannot be established, or no usable IR/result channel exists. Stop C1/C2 after three clean repeats and defer optional cases. Run optional imported-`Bool` only if at least meaningful time remains and C0–C2 complete.

**Evidence changing position.** Three-repeat C1/C2 equality across LLVM layout, every reachable size authority, and runtime behavior changes position to “no packed local/imported disagreement observed on tested current AST path.” A three-repeat mismatch with identified authority/caller or causal runtime layout evidence changes position to “bounded current-path layout defect.”
