**RECOMMENDATION.** Choose core ordinary/local-packed/imported-packed probes plus local Ha enum probe, `V(I32, I64, I32)`, within B’s existing hard stop. Ha earns budget because it tests whether enum payload reservation agrees with padded field access; Bool and ordinary MIR twin do not earn budget for this bounded question.

**HYPOTHESIS.** Ha will expose a reservation/access discrepancy, but immediate readback may still pass. Agreement across core probes alone would not change that prediction, because those probes cannot reach handwritten sizing.

## Scope and corrected premise

**FACT — attachment `015-reply.md`, §3.** Struct `size_of[T]()` uses LLVM `getelementptr` and `ptrtoint`; it never calls `compute_llvm_type_byte_size`. Earlier claims comparing struct `size_of` against that calculator were wrong. Ordinary, local-packed, and imported-packed struct probes cannot reach that calculator.

**FACT — `015-reply.md`, §3.** Local enum declaration reserves payload using an unpadded sum, while multi-field variant construction and matching use LLVM aggregate types with padding. Registry reconstruction has separate sizing rules.

**RECOMMENDATION.** Interpret “tests duplicated layout authority” as testing independent reservation and access rules, not necessarily executing `compute_llvm_type_byte_size`. Local Ha directly tests that disagreement. Do not report local Ha as coverage of registry calculator callers unless emitted evidence establishes that path.

**FACT — `015-reply.md`, §§1, 3.** Bool differences include `i8` versus `i1` struct fields, which occupy one byte either way; `align_of` returning a constant for structs is already a documented gap.

**RECOMMENDATION.** Spend no budget on Bool. Spend no budget on ordinary MIR twin: its different generator path would add coverage, but not resolve Ha’s reservation/access question. Keep known Bool representation differences and constant struct alignment labeled known, not newly discovered failures.

## Predictions recorded before execution

All predictions below are **HYPOTHESES**, not measurements. Numerical expectations follow B’s source readings in `015-reply.md`, §§3 and 6. Acceptance requires three repetitions, as specified in §§2 and 7.

| Case | Compilation feasibility | Requested physical layout | Runtime prediction | Result that falsifies prediction |
|---|---|---|---|---|
| Ordinary `Plain` | Compilation, link, and execution succeed after permitted syntax preflight. | Ordinary `{ i8, i32, i8 }`; size 12; offsets 0/4/8. | Construction, helper return, caller mutation, and helper mutation preserve expected fields and both sentinels in every repetition. | Different measured size/offsets or reproducible field/sentinel failure. Compile failure falsifies feasibility only, not layout expectation. |
| Local `PackedLocal` | Compilation, link, and execution succeed. | `<{ i8, i32, i8 }>`; size 6; offsets 0/1/5. | Same field and sentinel predicates pass in every repetition. | Ordinary declaration, different measured size/offsets, or reproducible field/sentinel failure. |
| Imported `PackedMod` | Sibling import and compilation succeed after permitted preflight. | Packed declaration; size 6; offsets 0/1/5. | Cross-helper construction and mutation preserve fields and sentinels in every repetition. | Lost packed declaration, different measured size/offsets, or reproducible field/sentinel failure. Unresolved import falsifies feasibility only. |
| Local Ha | Local enum construction and matching compile without compiler changes. Supported containment must also compile within preflight allowance. | Payload reservation is 16 bytes; access aggregate `{ i32, i64, i32 }` requires 24 bytes, with field offsets 0/8/16. | Immediate field readback passes, but IR exposes reservation/access disagreement. If construction writes directly into contained enum storage and trailing sentinel overlaps third-field destination, trailing sentinel changes. | Reservation accommodates access span, access uses a different safe representation, or actual access never exceeds reserved payload. Failure of immediate readback alone does not establish cause. |

**HYPOTHESIS.** Ha’s strongest prediction is structural: reserved payload is smaller than access aggregate. Sentinel corruption is conditional on actual destination and store sequence. A temporary allocation, copy, or sentinel rewrite can hide corruption in final wrapper state.

**RECOMMENDATION.** Do not substitute B’s predicted failed immediate readback for evidence. Reading back through identical out-of-bounds addresses can agree with preceding writes without proving storage was adequate.

## Containment and evidence

**RECOMMENDATION.** Put each tested value inside one aggregate with preceding and trailing `I64` sentinels. Initialize sentinels before tested writes, check every field after each operation, and recheck both sentinels. Use committed suffix syntax, including B’s core values `17i8`, `305419896i32`, and `51i8` (`015-reply.md`, §§1, 5).

**RECOMMENDATION.** For Ha, distinguish construction into final storage from construction into temporary storage followed by copying. Record actual enum type, enclosing aggregate type, allocation type, payload address calculation, field access types, stores, and copy operations. Establish reserved payload interval and each accessed byte interval from emitted IR under recorded `target datalayout`.

**FACT — `015-reply.md`, §4.** Available tools do not include LLVM layout inspection tools. IR shows requested layout, not independent measurement of linked execution.

**RECOMMENDATION.** Use runtime size and offset intrinsics where supported, plus sentinel behavior, as complementary evidence. Do not assume enum reflection support: B established struct intrinsic behavior, not every enum use. If Ha cannot provide runtime allocation size, retain exact allocation/access IR and label runtime size unavailable.

**RECOMMENDATION.** Count unchanged sentinels as meaningful containment evidence only after IR establishes that tested writes targeted bounded contained storage with sentinels already initialized. Otherwise report “sentinels unchanged; relevant containment not established.” Do not add raw-memory machinery or new runtime code to rescue Ha.

## Baseline, execution, and limits

**FACT — `015-reply.md`, §§2, 7.** Shared tree contains changing compiler edits. `.sandbox` is skipped by test discovery, and a filter matching nothing can exit successfully. Supported direct build commands retain needed IR and avoid frozen frontend routing.

**RECOMMENDATION.** Use this ordered protocol:

1. Wait until repair agent is not building. Record HEAD, compiler diff hash, untracked compiler files, and executable/plugin identities. Keep compiler binaries, machine, source inputs, and commands fixed throughout.
2. Use at most 15 minutes for preflight: output and exit status, suffixed literals, local struct intrinsics, sibling import, and minimal Ha syntax/containment. Respect B’s rewrite limits. Do not edit or build compiler.
3. Keep `Plain` inside packed/importing driver as same-generator control. Run Ha separately, so enum syntax or lowering failures cannot suppress core measurements.
4. For each driver, repeat both commands three times. Retain each IR result before replacement, its hash, all command exit codes, and executable output. Execute each resulting executable three times.
5. Stop at 60 minutes total. If Ha containment cannot be established within remaining time, classify Ha as not measurable rather than adding probes.

For core driver, use:

```text
build/debug/bin/tml.exe build .sandbox/layout_probe.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/layout_probe.tml --stage=parser:cpp --no-cache
build/debug/layout_probe.exe
```

For separate Ha driver, use:

```text
build/debug/bin/tml.exe build .sandbox/layout_ha.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/layout_ha.tml --stage=parser:cpp --no-cache
build/debug/layout_ha.exe
```

**FACT — `015-reply.md`, §2.** IR-only command returns before object generation and linking. `--no-cache` avoids partition re-emission described by B and makes executable compilation use corresponding generated IR string.

**RECOMMENDATION.** Retain files inside project folder. Do not use `tml test`, temporary directories, repository copies, worktrees, compiler edits, or compiler builds. Record this as direct build-path testing of user programs, not test-runner coverage.

**FACT — `015-reply.md`, §2.** `source_filename` presence distinguishes source-backed generator preambles by source inspection, but no direct generator-selection log exists. Imported type emission has multiple possible writers, with no writer trace in retained IR.

**RECOMMENDATION.** Record `source_filename` as generator proxy only. Record imported writer as “site: not observed.” Do not demand rebuild instrumentation or claim coverage of every imported emission site.

## Metrics and categorical thresholds

**RECOMMENDATION.** Record compilation/link/run status; every field and sentinel predicate; runtime size and offsets where supported; first IR line; relevant declarations, allocations, accesses, and copies; `target datalayout`; and IR hashes. Record compiler identity again after runs. Identity changes invalidate fixed-baseline comparison.

**RECOMMENDATION.** Apply these categories:

- **Reproducible physical mismatch:** Same layout contradiction or field/sentinel corruption appears in every repetition under fixed identity and inputs. Attribute corruption to layout only when allocation/access evidence supports that attribution. Ha reservation/access disagreement can establish mismatch even when immediate readback passes.
- **Tested agreement:** All repetitions meet recorded size, offset, field, and containment predicates, and inspected IR agrees for reached paths. This is bounded agreement, not compiler-wide validation.
- **Unrelated failure:** Probe syntax, import resolution, link, or another failure prevents relevant operation without evidence of layout contradiction. Do not count it as layout failure.
- **Instability:** Relevant outcomes or layout evidence differ across repetitions. Report IR hash differences separately; hash variation alone does not prove layout instability.
- **Not measurable:** Supported syntax, containment, needed evidence, or time budget is unavailable. Preserve partial observations without converting them into agreement.

## What changes position

**RECOMMENDATION.** Retain Ha if preflight establishes bounded containment and relevant allocation/access IR. Drop it rather than core measurements if preflight cannot establish those conditions.

**HYPOTHESIS.** Ha offers more evidence about duplicated layout authority than Bool or ordinary MIR twin within this cap. That position changes if Ha emits reservation sufficient for padded accesses, cannot reach relevant reservation/access paths, or cannot be measured without extra compiler work. Core agreement alone would support only reached struct layouts; it would not rebut enum sizing disagreement or validate unobserved imported emission sites.
