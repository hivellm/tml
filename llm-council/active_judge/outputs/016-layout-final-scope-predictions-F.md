I choose core ordinary, local-packed, imported-packed probes plus local enum Ha. Ha earns bounded extra budget because it reaches handwritten enum payload sizing; core structs cannot reach that calculator. **FACT** file `015-reply.md`, §3.

I do not choose Bool or ordinary MIR twin. Bool changes IR spelling but stays one byte, while MIR twin does not test packed-layout authority or calculator reach. **FACT** file `015-reply.md`, §§1, 3, 6.

## Scope and predictions

### Core Plain: `Plain { a: I8, b: I32, c: I8 }`

**HYPOTHESIS (prediction):** Compilation, link, and execution succeed in all 3 repetitions. Requested IR type is `{ i8, i32, i8 }`; `size_of[Plain]()` is 12; offsets are 0, 4, 8. All field, helper-return, mutation, and sentinel predicates pass in all 3 executions.

**FACT:** These are B’s pre-run predictions, with 95% confidence for size, offsets, and 3/3 passing. File `015-reply.md`, §6.

**RECOMMENDATION:** Use Plain inside `layout_probe.tml` as baseline/control. Same source driver, compiler binary, machine, literals, commands, and repetitions as packed cases. This controls ordinary struct behavior under AST routing, not MIR routing.

**Outcome changing position:** Any stable Plain layout or access failure means packed conclusions are contaminated by broader struct/codegen failure. Classify later packed results as inconclusive until Plain is understood.

### Core local packed: `@packed PackedLocal { a: I8, b: I32, c: I8 }`

**HYPOTHESIS (prediction):** Compilation, link, and execution succeed in all 3 repetitions. Requested IR type is `<{ i8, i32, i8 }>`; `size_of[PackedLocal]()` is 6; offsets are 0, 1, 5. All field and sentinel predicates pass in all 3 executions.

**FACT:** B predicts packed type, size 6, offsets 0/1/5, and 3/3 passing with 85% confidence. File `015-reply.md`, §6.

**FACT:** Local `@packed` forces AST generator selection by reading source. File `015-reply.md`, §1.

**Outcome changing position:** A stable ordinary type line, size 12, or offsets 0/4/8 is reproducible physical loss of local packedness. Passing runtime alone does not overturn this: a consistent wrong layout can still read and write itself correctly. **FACT** file `015-reply.md`, §4.

### Core imported packed: `layout_mod.tml` exporting `@packed PackedMod`

**HYPOTHESIS (prediction):** First-attempt sibling import succeeds with 60% probability. If import resolves, all 3 repetitions compile, link, and run; requested type is packed, `size_of[PackedMod]()` is 6, offsets are 0/1/5, and predicates pass 3/3.

**FACT:** B assigns 60% probability to first-attempt sibling import. File `015-reply.md`, §6. Existing module-loading evidence does not establish this sibling-import form. File `015-reply.md`, §1.

**FACT:** Current rebuild emission sites read `is_packed`; prior claim that imported emission is always ordinary is obsolete. File `015-reply.md`, §1.

**HYPOTHESIS:** Imported packedness remains lower-confidence than local packedness because several emission sites can write imported structs, and IR cannot identify writer. **FACT** Five possible sites exist and writer is unobservable without logs and rebuild. File `015-reply.md`, §§4–5.

**Outcome changing position:** Stable imported ordinary type, size 12, or offsets 0/4/8, while Plain and PackedLocal meet predictions, is reproducible imported physical mismatch. If import cannot be expressed after bounded preflight, classify imported case “not measurable: no supported import form,” not failure of packed layout.

### Ha: local `enum` variant `V(I32, I64, I32)`

**RECOMMENDATION:** Run Ha after core cases, only if preflight and core leave time inside hard 60-minute cap. It is better than Bool or MIR twin for duplicated layout authority because enum declaration reserves payload using handwritten size rules, while variant access uses LLVM-padded aggregate GEPs. **FACT** file `015-reply.md`, §3.

**FACT:** Core struct `size_of` does not call `compute_llvm_type_byte_size`; it emits LLVM GEP plus `ptrtoint`. Struct probes cannot reach handwritten calculator. File `015-reply.md`, §3.

**HYPOTHESIS (prediction):** Ha compiles, links, and runs in all 3 repetitions. Enum declaration reserves 16-byte payload from plain sum `4 + 8 + 4`; access IR uses `{ i32, i64, i32 }`, whose padded physical layout needs 24 bytes and places third field at offset 16. B predicts third-field readback failure in 3/3 runs with 70% confidence. File `015-reply.md`, §§3, 6.

**HYPOTHESIS:** Immediate third-field readback may pass despite overflow. Write may land beyond enum storage yet remain readable before reuse. Therefore immediate readback is not acceptance evidence.

**RECOMMENDATION:** Put enum between distinct `I64` sentinels in one enclosing local aggregate or allocation. Construct `V`, consume fields through normal `when`/variant access, then check all fields and both sentinels. Inspect emitted IR for:

- enum type declaration and payload reservation;
- enclosing allocation or `alloca` size/type;
- GEP/access aggregate `{ i32, i64, i32 }`;
- addresses or GEPs of enum and both sentinels;
- all stores and loads around third field.

A changed trailing sentinel plus 16-byte reservation and padded third-field access is physical containment evidence. It identifies storage/access mismatch even if immediate variant readback passes.

**Outcome changing position:** A payload reservation adequate for padded access, or access IR using layout compatible with actual reservation, disproves Ha mismatch prediction. A failed readback without allocation/access IR is insufficient; classify as unrelated or unlocated failure until IR identifies boundary and access layout.

## Protocol

**RECOMMENDATION:** Use only supported commands, three repetitions each, from project root:

```bat
build\debug\bin\tml.exe build .sandbox\layout_probe.tml --stage=parser:cpp --no-cache --emit-ir
build\debug\bin\tml.exe build .sandbox\layout_probe.tml --stage=parser:cpp --no-cache
build\debug\bin\tml.exe build .sandbox\layout_probe.tml
```

Use equivalent separate source only for Ha if needed. Use committed suffix syntax such as `17i8`, `305419896i32`, and `51i8`; do not use colon typed literals. **FACT** file `015-reply.md`, §1.

**FACT:** `--emit-ir` preserves `build/debug/<name>.ll`; `--no-cache` makes preserved IR match object compilation; `--stage=parser:cpp` avoids frozen frontend executable. File `015-reply.md`, §2.

**RECOMMENDATION:** Preflight for no more than 15 minutes: suffixed literals, `println`, local `size_of`, local `field_offset`, packed `field_offset`, and sibling `use`. Allow at most two source rewrites per construct. Stop all work at 60 minutes. No compiler edit, compiler rebuild, test harness, `.sandbox` discovery, temp directory, worktree, or repository copy.

**FACT:** `.sandbox` is skipped by test discovery; `tml test` cannot supply retained IR or reliable probe execution. File `015-reply.md`, §2.

## Metrics and acceptance

Record per case and repetition:

- compile, link, and run exit status;
- printed size and offsets;
- every field, helper-return, mutation, enum-access, and sentinel predicate;
- `.ll` SHA-256;
- `target datalayout`;
- relevant type line;
- relevant `alloca`, `getelementptr`, load, and store types;
- compiler/tree identity specified by B: `git rev-parse HEAD`, compiler diff hash, untracked compiler files, and plugin DLL metadata. **FACT** file `015-reply.md`, §§5, 7.

**RECOMMENDATION:** Categorical thresholds:

1. **Tested agreement:** all 3 IR hashes identical; requested type/size/offsets match prediction; all 3 executions pass every predicate.
2. **Reproducible physical mismatch:** same contrary type/size/offset evidence in all 3 IR runs. Runtime pass does not cancel this category.
3. **Runtime containment mismatch:** Ha has allocation/access IR showing insufficient reservation and sentinel corruption in all 3 executions.
4. **Unrelated failure:** syntax, import, link, or execution failure with no layout evidence. Fix probe only within preflight rewrite limit; never change compiler.
5. **Instability:** any differing IR hash, result, or predicate across repetitions. Report, do not interpret as layout result.
6. **Not measurable:** import form remains unsupported, required intrinsic cannot compile, or relevant IR/allocation cannot be isolated.

**FACT:** `source_filename` distinguishes AST-style output from MIR preamble only as a source-backed generator proxy. It does not trace a branch or imported emission site. File `015-reply.md`, §2.

**RECOMMENDATION:** Record generator evidence as “AST proxy observed” or “MIR proxy observed,” never “branch proven.” Do not demand compiler logging or rebuild in shared changing tree.

## Known limits

**FACT:** `align_of[T]()` returns 8 for every struct and is a documented gap; do not use it as layout acceptance metric. File `015-reply.md`, §3.

**FACT:** Imported emission writer remains unobserved. Alignment is only indirectly observable through offsets. File `015-reply.md`, §§4, 7.

Evidence changing scope choice: proof that a struct allocation/access path calls `compute_llvm_type_byte_size` would make Ha less uniquely valuable. Proof that Bool causes a non-one-byte physical layout divergence would make Bool competitive. Current review says neither is established.
