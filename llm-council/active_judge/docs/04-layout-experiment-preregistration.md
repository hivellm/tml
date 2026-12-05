## Decision

RECOMMENDATION: Run ordinary/local-packed/imported-packed core plus separate local Ha enum probe, V(I32, I64, I32). No Bool probe or MIR twin. No compiler edits or builds. No architecture decision.

RECOMMENDATION: Adopt bounded protocol below before execution. Sources: queue/015-reply.md; outputs/016-layout-final-scope-predictions-{A,C,D,E,F}.md. Jev step46 selected core_plus_ha with probability 0.93 and confidence 0.89; judgment is not measurement.

## Evidence

FACT — B review015: struct size_of uses LLVM GEP, not compute_llvm_type_byte_size. Core cannot test that calculator. Local Ha tests reservation versus access rules; registry calculator coverage remains unproved. Imported packed routing uses AST. Source_filename is source-backed generator proxy, not direct routing trace. Imported emission writer remains unobserved.

HYPOTHESES — independent predictions retained in outputs016 and B review015: Plain size12, offsets0/4/8; PackedLocal and PackedMod size6, offsets0/1/5. C predicts core field/sentinel checks pass. Ha reserves16 payload bytes while access aggregate requires24, offsets0/8/16. These are predictions, not results. B predicts failed third-field readback with probability70%; C predicts immediate readback can pass despite discrepancy. Score structural and runtime predictions separately.

RECOMMENDATION — execution protocol, bounds from B review015:

1. Wait for shared tree to be free. Record HEAD, compiler diff hash, untracked compiler files, executable and plugin hashes, sizes and timestamps, and whether uncommitted compiler changes were built in. Record identity again after execution. Do not infer binary provenance solely from current working tree.
2. Spend at most15 minutes on syntax/intrinsic/import/Ha preflight, with at most two rewrites per construct. Hard stop60 minutes total. No compiler repair. Scratch files only in .sandbox/. Never read .env; never invoke frozen compiler-tml frontend.
3. Use .sandbox/layout_mod.tml and .sandbox/layout_probe.tml for core. Plain is same-driver, same-generator supported control. Fields a:I8, b:I32, c:I8; initial values17i8,305419896i32,51i8, per B015. Type every integer literal passed through calls, aggregates or closures. Check construction, helper return, caller mutation, helper mutation, all fields and both I64 sentinels. Initialize sentinels before tested writes. Record actual changed values. If sibling import cannot resolve within preflight, mark imported case unmeasured and retain local core without that import.
4. Use .sandbox/layout_ha.tml separately so Ha failure cannot suppress core. Inspect actual generator proxy rather than assuming AST. Retain enum and enclosing types, allocation, payload address, field access, stores and copies. Establish accessed byte intervals against reserved payload under emitted target datalayout. Do not rescue containment using new raw-memory machinery. If containment is unsupported, runtime containment remains unmeasured; independently conclusive allocation/access IR may still establish structural mismatch.
5. For each driver, repeat both commands three times: build/debug/bin/tml.exe build .sandbox/NAME.tml --stage=parser:cpp --no-cache --emit-ir ; build/debug/bin/tml.exe build .sandbox/NAME.tml --stage=parser:cpp --no-cache . Run each successfully produced build/debug/NAME.exe three times. Never execute stale output after failed build. Retain each IR before replacement, commands, statuses and outputs in .sandbox/.
6. Baseline: same Windows machine, fixed binaries, fixed final inputs and commands; Plain within core driver. Compare runtime sizes/offsets and field/sentinel predicates against recorded expectations and emitted allocation/access representation. No speed comparison. Record runtime size and offsets where supported, relevant type/alloca/GEP/store/copy lines, target datalayout, generator proxy, and IR hashes. Unsupported enum reflection is not layout failure. Document every deviation.

RECOMMENDATION — thresholds:

- Reproducible physical mismatch: same contradiction in every repeated lowering, or same field/sentinel failure across all repeated executions under fixed inputs and identity. Layout attribution requires supporting allocation/access evidence. IR-only mismatch must be labeled structural, not observed runtime corruption. Aggregate-size difference alone is insufficient: prove actual accessed interval exceeds available storage.
- Tested agreement: every repetition meets supported size, offset, field and verified containment predicates, with consistent relevant IR. Scope limited to reached paths; unmet containment cannot become agreement.
- Unrelated failure: syntax/import/link/other failure blocks relevant operation without layout contradiction.
- Instability: relevant outcomes differ across repetitions. Hash differences alone do not prove layout instability.
- Not measurable: required evidence, supported syntax or budget unavailable. Changed binary identity invalidates fixed-baseline comparison. Preserve partial observations.

FACT — B015: unchanged sentinels can miss temporary overflow and copy effects. RECOMMENDATION: count sentinel silence only when IR establishes writes into bounded contained storage after sentinel initialization; otherwise report containment not established. Core agreement cannot validate untested enum or registry paths. Known align_of and MIR size_of gaps remain known, not discoveries.

## Dissent

FACT — predictions016: A retained interest in optional MIR twin; E retained fallback scope. Selected scope excludes both within budget. A/B expect stronger runtime failure from Ha; C/D/E warn matching out-of-bounds reads can pass. Preserve predictions when scoring results, not replace them with consensus.

## Risks

FACT — B015: tree contains concurrent repair work; imported writer lacks trace; toolchain lacks proposed standalone LLVM layout tools. RECOMMENDATION: accept limited site coverage and generator proxy, not compiler rebuild instrumentation. Distinguish emitted layout from linked runtime behavior. No claim about all generators or suite crashes.

## What would change this decision

RECOMMENDATION: Stop affected case if preflight, fixed identity or budget fails. Safe Ha allocation/access falsifies structural prediction. Reproducible mismatch supports local bug follow-up; bounded agreement supports only measured scope. Neither authorizes semantic-spine work.

## Next step

RECOMMENDATION: B runs this preregistered experiment within hard cap, returns runnable probes, exact commands, compiler provenance, per-case generator evidence, repeated results, IR intervals, deviations and scored predictions. Report mismatch without repair. Council then writes result synthesis and next-cycle plan.