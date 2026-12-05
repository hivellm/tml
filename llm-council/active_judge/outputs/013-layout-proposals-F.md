**Position:** **HYPOTHESIS** Duplicated AST layout reconstruction likely still produces observable disagreement, especially between packed LLVM type emission and `size_of`-style size calculation. **FACT** Historical inspection found packed handling in local declaration emission but no packed case in hand-written size calculation, plus separate imported emission logic. `07-active-generator-and-layout-authority.md`, G-111. **RECOMMENDATION** Run one three-case packed-layout probe, not broad tests or repairs.

**Reading chosen:** “computed layout” means layout reported by a verified language-level size facility, if one exists; “emitted layout” means emitted LLVM IR struct representation; “runtime field behavior” means construction, write/read, and assertion. These are separate observations. Matching LLVM generators alone would not prove runtime correctness.

## Preflight and baseline

1. **RECOMMENDATION** Record `git rev-parse HEAD`, `git status --short`, compiler executable path, and whether `scripts\build.bat` built current uncommitted compiler changes. Do not inspect `.env`. Build only with `scripts\build.bat` if rebuild needed.

2. **FACT** Current owner constraint says v0.3.92 routes declared/imported packed and narrowed-repr types to AST, and imported packed support was repaired. **RECOMMENDATION** Treat this as current premise, not proof that every later layout consumer agrees.

3. **FACT** AST selection historically depended on imports needing code or local generics; test/library use historically selected AST. `07-active-generator-and-layout-authority.md`, G-110. **RECOMMENDATION** Before each case, B must verify actual selected generator from current v0.3.92 source and generated artifact/log evidence. Source predicate alone is not enough.

4. **RECOMMENDATION** B must first find, from existing tests, verified syntax for:
   - `@packed` type declaration;
   - module import/export;
   - struct construction and field read;
   - test assertion;
   - `size_of`, if exposed;
   - retaining emitted `.ll` text from `tml test <file>` or `tml build --stage=parser:cpp`.

   Do not assume `print`, `size_of`, pointer arithmetic, compiler flags, or generator-forcing options work. If no verified `size_of` facility exists, omit computed-size assertion and report “not observable through supported surface,” rather than adding runtime C/C++.

5. **RECOMMENDATION** Put sources only under `.sandbox/`. Run each case three times with same built compiler and same command. Preserve command line, exit code, selected-generator evidence, generated IR, test output, and produced artifact path.

## Minimal cases

Use `I8` plus `I32`: distinguish packed layout from ordinary alignment layout. Explicitly type every literal, including constructor fields and assertion arguments.

### Case A: local packed type

```tml
@packed
type LocalPacked {
    tag: I8,
    value: I32,
}
```

Test body sketch, with exact test syntax copied from existing repository tests:

```tml
let x: LocalPacked = LocalPacked {
    tag: <typed I8 literal>,
    value: <typed I32 literal>,
};
assert_eq(x.tag, <same typed I8 literal>);
assert_eq(x.value, <same typed I32 literal>);
assert_eq(size_of[LocalPacked](), <typed expected size>);
```

**RECOMMENDATION** Do not use closure, tuple, or call syntax unless required by discovered test idiom. If used, type all literals explicitly across those boundaries.

**Measured observables:**
- Generated IR definition for `LocalPacked`.
- Reported `size_of`, if verified.
- Runtime field-read assertions.
- Generator evidence.

**Prediction:**  
- **EXTERNAL (unverified)** LLVM packed struct spelling is normally `<{ i8, i32 }>` and normal struct spelling is `{ i8, i32 }`; B must confirm LLVM 23 textual form in this tree.  
- **HYPOTHESIS** Emitted local packed IR will be packed, while reported size may be ordinary-layout size because historical size calculator had no packed branch. `07-active-generator-and-layout-authority.md`, G-111.  
- **EXTERNAL (unverified)** For conventional x64 LLVM layout, packed `i8,i32` size is `5`; ordinary aligned size is `8`. B must confirm target data layout and TML `I8`/`I32` lowering.  
- **Decision threshold:** If packed IR is emitted and verified `size_of` reports `8` rather than `5`, disagreement is proven. If packed IR and `size_of` both report `5`, Case A finds no disagreement.

### Case B: imported packed type

Create tiny imported module:

```tml
@packed
pub type ImportedPacked {
    tag: I8,
    value: I32,
}
```

Main/test module imports it, constructs it, reads both fields, and applies same verified `size_of` check.

**FACT** Historical inspection found imported structs emitted through separate checker-definition reconstruction that always produced ordinary structs, while local declaration emission separately read `@packed`. `07-active-generator-and-layout-authority.md`, G-111.  
**FACT** Owner constraint says imported packed support was repaired in v0.3.92.  
**HYPOTHESIS** This case is most likely to expose an incomplete repair, if one remains.

**Decision threshold:**  
- Imported IR ordinary while Case A IR packed: imported/local emission disagreement proven.  
- Imported IR packed but `size_of` is `8`: emission/computed-layout disagreement proven.  
- Imported IR packed, `size_of` is `5`, and fields pass: no disagreement found for this shape.

### Case C: ordinary-layout supported control

```tml
type PlainControl {
    tag: I8,
    value: I32,
}
```

Same constructor, field reads, assertion form, compiler, command, and repetitions.

**RECOMMENDATION** Expected control result: ordinary LLVM struct syntax and `size_of == 8`, if `size_of` is verified. This control checks that test syntax, assertion machinery, IR capture, and ordinary layout baseline work on same machine and compiler.

**Decision threshold:** If Case C does not yield ordinary IR or expected ordinary size, stop interpreting A/B as packed-specific evidence. Fix only probe setup or classify failure as unrelated to layout.

## Interpretation matrix

| Result | Conclusion |
|---|---|
| A packed IR, A size `8`, C ordinary IR/size `8` | Computed layout disagrees with emitted packed layout. |
| A packed IR, B ordinary IR | Local/imported AST reconstruction disagrees. |
| A/B packed IR and size `5`, fields pass; C ordinary IR/size `8` | No disagreement found for this minimal packed shape. |
| IR and size agree, but field assertion fails | Runtime field behavior disagrees; save IR and classify separately. |
| Compile failure unrelated to struct layout | Not evidence of mismatch. Record and stop that case. |
| Generator cannot be verified | Result does not answer current-path question. |

**FACT** Field access historically recovers struct identity from text and name lookup, with unknown-field fallback behavior; this is separate from declaration and imported-type layout reconstruction. `07-active-generator-and-layout-authority.md`, G-111. **RECOMMENDATION** Therefore field-read assertions matter even if IR and size agree.

## AST/MIR boundary

**FACT** Historical source inspection found MIR struct representation had no packed/repr flag and always emitted ordinary structs. `07-active-generator-and-layout-authority.md`, G-111.  
**FACT** Owner constraint supersedes historical H1: v0.3.92 routes relevant packed/narrowed types to AST.  
**RECOMMENDATION** Do not call source-route inspection an AST/MIR comparison. This probe compares runtime-visible results of current AST compilation paths. A genuine AST/MIR comparison would require same accepted program compiled through both generators, verified generator selection, same target layout, and comparable IR/runtime outputs. That is outside approved bounded experiment and risks using unsupported path.

## Evidence that changes position

**HYPOTHESIS** Position changes to “no observable disagreement shown” if all three repetitions of A and B show packed IR, size `5`, passing field reads, while C shows ordinary IR, size `8`, and all cases have verified AST selection.

**RECOMMENDATION** Position strengthens to “duplicated layout logic causes current-path disagreement” on first reproducible three-run mismatch in one of: packed-vs-ordinary IR form, emitted layout vs verified size, or field behavior. One mismatch is enough; no repair campaign follows from this cycle.
