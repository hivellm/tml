**RECOMMENDATION:** Choose core probes plus local enum Ha, `V(I32,I64,I32)`, within unchanged hard cap. **HYPOTHESIS:** Ha can expose disagreement between payload reservation and padded access that struct probes cannot expose, but local declaration alone does not establish execution of handwritten calculator.

**RECOMMENDATION:** Give neither Bool nor ordinary MIR twin budget. Prioritize complete core measurements, then Ha; record Ha as not measurable if time or supported syntax prevents completion.

## Scope and correction

**FACT — attachment `015-reply.md`, §3:** `size_of[T]()` does not invoke `compute_llvm_type_byte_size`. Struct allocation, access, and `size_of` in proposed core cases cannot reach that calculator. Earlier claims that packed struct `size_of` contradicts calculator were wrong.

**FACT — attachment `015-reply.md`, §3:** Local enum declaration reserves payload using field-size sums; variant access uses LLVM struct GEPs with padding. Calculator participates in registry-based enum reconstruction, not necessarily local enum declaration.

**RECOMMENDATION:** Describe Ha as testing **duplicated enum layout authority**, not as proven calculator coverage. Do not add imported enum or force registry reconstruction.

**FACT — attachment `015-reply.md`, §§1, 3, 8:** Bool declaration/reconstruction differs between `i8` and `i1`, without predicted byte-size difference. MIR `size_of` support was not found, and MIR enum storage was not checked.

**RECOMMENDATION:** Reject Bool because predicted textual difference does not meet physical-mismatch threshold. Reject MIR twin because it adds generator comparison rather than directly testing reservation/access disagreement. Core `Plain` inside packed driver supplies ordinary-layout control, but not MIR coverage.

## Predictions recorded before execution

**HYPOTHESIS:** Core driver and Ha compile and link after bounded probe-only syntax fixes. Sibling import is weakest feasibility assumption because supported-looking sibling form has no committed test evidence. A probe syntax failure disproves first-attempt feasibility, not compiler layout correctness.

**HYPOTHESIS:** Predictions below apply to each completed repetition. Requested counts follow attachment `015-reply.md`, §§2, 5–7: both build commands repeated three times, each resulting executable run three times.

| Case | Preregistered prediction | Result proving prediction wrong |
|---|---|---|
| **HYPOTHESIS — Plain** | Compilation succeeds. Ordinary `{ i8, i32, i8 }` layout has size **12**, offsets **0/4/8**. Construction, helper return, caller mutation, reference mutation, neighboring fields, and sentinels pass every execution. | Supported probe fails compilation, measured size/offset differs, or any runtime predicate fails. |
| **HYPOTHESIS — PackedLocal** | Compilation succeeds. `<{ i8, i32, i8 }>` has size **6**, offsets **0/1/5**. All field and sentinel predicates pass every execution. | Ordinary type emission, different physical layout, or failed field/sentinel predicate. |
| **HYPOTHESIS — PackedMod** | Sibling import and compilation succeed. Imported type remains packed, size **6**, offsets **0/1/5**. Helper return and reference mutation preserve fields and sentinels. | Import cannot be established within preflight, layout becomes ordinary, or runtime predicate fails. Import failure falsifies feasibility only. |
| **HYPOTHESIS — Ha** | Compilation succeeds through AST generator. Payload reservation is **16 bytes**, but access type `{ i32, i64, i32 }` requires **24 bytes**, with fields at **0/8/16** relative to payload. Immediate variant readback passes; guard occupying third-field write interval changes. | Reservation covers full access extent, access uses consistent nonpadded offsets, readback fails, or verified overlapping store leaves guard unchanged in every completed execution. |

**HYPOTHESIS:** Core physical predictions and Ha reservation/access predictions adopt B’s unmeasured candidates, not established results; their source is attachment `015-reply.md`, §§3 and 6. Ha readback and guard predictions are independent predictions here.

**RECOMMENDATION:** Separate falsification of each column. Correct reservation with successful execution disproves Ha mismatch prediction. Failed immediate readback disproves readback prediction but can still support mismatch if allocation/access evidence identifies cause. Unsupported import disproves feasibility, not packed-layout preservation.

## Ha containment and evidence

**RECOMMENDATION:** Do not use immediate readback failure as required evidence. Same out-of-bounds address can receive store and supply later load; successful readback alone cannot establish sufficient reservation.

**RECOMMENDATION:** Place enum inside aggregate containment object with guard storage after enum and outer `I64` sentinels. Put trailing `I32` guard immediately after enum if observed offsets permit; an `I64` guard alone can leave alignment padding over suspected write interval. Initialize guards before constructing or assigning variant in contained enum field. Use distinct suffixed field and guard values.

**RECOMMENDATION:** Inspect actual IR before interpreting guard result. Record:

- Enum type and payload slot type.
- Containment type and measured enum/guard offsets.
- Payload offset within enum.
- Allocation types and extents, including constructor temporaries.
- Variant stores and loads, including `{ i32, i64, i32 }` GEPs.
- Aggregate copies between temporary and contained enum.
- Store widths and resulting byte intervals relative to allocated enum.

**RECOMMENDATION:** Count unchanged guard as evidence against overlapping contained write only when IR shows store targets contained enum and guard occupies affected interval. If construction writes into separate temporary before aggregate copy, inspect that temporary’s allocation/access mismatch separately; unchanged wrapper guard does not clear it.

**RECOMMENDATION:** If supported syntax cannot establish guard placement and mutation path within cap, retain available IR evidence and mark runtime containment not measurable. Do not claim containment succeeded because outer sentinels survived.

**FACT — attachment `015-reply.md`, §4:** IR describes requested layout, not independently observed linked-program behavior. No listed LLVM layout tools are available.

**RECOMMENDATION:** Require allocation/access IR plus runtime observations for strongest mismatch claim. Report reproducible IR reservation/access contradiction separately when executable symptom is absent. Do not report runtime corruption from IR alone.

## Execution, baseline, and identity

**FACT — attachment `015-reply.md`, §§2 and 7:** `.sandbox` is skipped by test discovery; empty test selection can exit successfully. Shared tree contains changing compiler edits. No compiler edit or rebuild belongs in this experiment.

**RECOMMENDATION:** Use following sequence, retaining all files inside project folder.

1. Wait until repair agent is not building. Record HEAD, compiler diff hash, untracked compiler files, `tml.exe` identity, and both plugin DLL identities. Use existing binary built through `scripts\build.bat`; do not rebuild.
2. Limit preflight to **15 minutes**, with at most **two rewrites per construct**, as specified in attachment `015-reply.md`, §7. Validate `println`, exit status, suffixed literals, local `size_of`, `field_offset`, and sibling import. Use `use layout_mod`, not `.sandbox` in import name.
3. Keep `Plain`, `PackedLocal`, and imported case in core driver. If import remains unsupported, remove dependency from local driver and label imported case not measurable. Add Ha locally without adding another generator path.
4. Run both supported build commands below for each repetition, preserving IR before overwrite. Run each successfully produced executable **three times**, using identical machine, binary identities, and inputs. Repeat build pair **three times**.
5. Check identities again. Stop at **60 minutes**, including analysis and retention. Do not repair compiler or spend remaining time on Bool or MIR twin.

```bat
build/debug/bin/tml.exe build .sandbox/layout_probe.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/layout_probe.tml --stage=parser:cpp --no-cache
build\debug\layout_probe.exe
```

**RECOMMENDATION:** If Ha uses separate driver, substitute its filename in same commands. Distinguish fresh successful executable build from stale artifact; never execute previous artifact after failed build.

**FACT — attachment `015-reply.md`, §§1, 2 and 5:** Supported literals include `17i8`, `305419896i32`, and `51i8`. IR command returns before object/link. `--no-cache` avoids partitioned re-emission discrepancy described by B; `--stage=parser:cpp` avoids frozen frontend.

**RECOMMENDATION:** Use suffixed `i32` and `i64` literals for Ha. Do not use colon-typed literals or unverified semicolon syntax.

**RECOMMENDATION:** Treat same-driver `Plain` as baseline/control. Use identical field values and mutation sequence across core structs. Preserve compile, link, execution statuses and each predicate separately; one failed assertion must not conceal later evidence.

## Metrics and categorical thresholds

**RECOMMENDATION:** Record per repetition: compiler identities, IR hash, `target datalayout`, first IR line, relevant type lines, allocation/access instructions, size, field offsets, containment offsets, field values, guards, exit status, and build/run duration. Measure alignment only through wrapper offsets.

**FACT — attachment `015-reply.md`, §3:** `align_of` returning **8** for every struct is documented gap. Do not use it as independent alignment oracle or relabel it new discovery.

**RECOMMENDATION:** Apply these categories:

- **Reproducible physical mismatch:** Same case shows same requested/observed layout contradiction across all completed build repetitions with unchanged binary identity. Examples include packed declaration producing ordinary size/offsets, or enum reservation smaller than actual access extent. State separately whether runtime corruption reproduced.
- **Tested agreement:** Every required build/run succeeds; requested sizes, offsets, fields, and guards agree throughout prescribed repetitions. This establishes agreement only for observed paths.
- **Unrelated failure:** Syntax, import, linking, or another failure prevents layout observation without evidence tying it to layout.
- **Instability:** Same fixed inputs and binary identity produce differing layout facts, predicates, or statuses. Hash differences alone are reported as IR variation, not semantic instability.
- **Not measurable:** Required supported form, placement, identity control, retained evidence, or repetitions cannot be obtained within cap. Preserve partial results without upgrading them to tested agreement.

**FACT — attachment `015-reply.md`, §§1–2:** `source_filename` is source-backed generator proxy, not direct branch trace. Current imported rebuild sites read `is_packed`; earlier claim that imported emission is always ordinary is outdated.

**RECOMMENDATION:** Report AST routing as proxy-supported, not directly traced. Record imported emission writer as **“site: not observed.”** Demand no rebuild in changing shared tree. Commands exercise ordinary user-program build interface, not test-only lowering, but packed driver does not cover ordinary MIR routing.

## Evidence changing position

**RECOMMENDATION:** Drop Ha during preflight if supported construction, containment, or access inspection threatens complete core repetitions within cap. Prefer completed core evidence over incomplete expanded evidence.

**HYPOTHESIS:** Ha earns budget if emitted IR exposes independent reservation and access rules, whether they agree or disagree. If actual local lowering reserves sufficient space, or cannot expose relevant accesses, predicted mismatch is falsified or unmeasurable; no calculator conclusion follows.

**RECOMMENDATION:** Accept complete core agreement as tested agreement, not proof of unified layout authority. Accept Ha agreement as local-path agreement, not registry-calculator coverage. Keep documented gaps, unobserved imported writer, and unsupported measurements explicit; make no architecture recommendation.
