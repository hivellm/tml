## Decision

**FACT — reproduced mismatch:** duplicated enum reservation and access rules produce observable wrong behavior on tested AST compilation path. Cycle 2 question answered; bounded experiment complete.

**RECOMMENDATION:** fix local enum payload reservation/access inconsistency and retain reproducer as regression. Do not start semantic-spine redesign, retire generators, or infer general ABI correctness. `owner-pending-semantic-spine.md` remains owner decision.

## Evidence

**FACT — sources:** preregistration `04-layout-experiment-preregistration.md`; B execution reply `queue/018-reply.md`; durable reports `docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md` and `12-layout-experiment-probes-2026-12-05.md`. Report 12 preserves runnable sources, commands, hashes and outputs.

**FACT — G-151:** `Three.V(I32, I64, I32)` emits `%struct.Three = type { i32, [2 x i64] }`: total storage 24 bytes, payload 16 bytes. Construction and matching use `{ i32, i64, i32 }`, whose third field occupies payload bytes [16,20). Its actual store/read therefore covers value bytes [24,28), outside allocation. Whole-value copies carry only 24 bytes. Contradiction repeats in retained lowerings; this is not merely different aggregate-size estimates.

**FACT — G-152:** all 12 output-bearing enum runs fail third-field checks and show leading sentinel corruption. All 15 enum runs exit 139. Crash location and causal chain remain unlocated; observed wrong values and sentinel corruption do not depend on explaining crash. Unchanged trailing sentinel does not establish containment: overflow occurs in temporary before copy into enclosing struct.

**FACT — G-150:** supported ordinary and packed controls pass 90 predicates and exit 0 in 12 of 12 runs. Ordinary struct size 12, offsets 0/4/8; local and imported packed structs size 6, offsets 0/1/5. Agreement covers tested construction, field changes, helper return and sentinel checks within one emitted unit, not separately compiled units.

**FACT — G-154:** both drivers show AST-only emitted section markers. This is artifact evidence, not direct routing trace. Proposed `source_filename` proxy failed because this build path supplies no filename.

**FACT — report 12:** same Windows machine and fixed binaries; `tml build --stage=parser:cpp --no-cache`, with separate IR builds. Compiler reports `tml 0.3.92 (modular)`, HEAD `83cb96c54253b87c7d9eef748266b5e8627d32c8`, dirty compiler repair tree. Recorded binary identities unchanged. Inclusion of every working-tree edit was not independently verified. No compiler edit or compiler rebuild during experiment.

**FACT — recorded Jev judgment, not measurement:** final classification assigns reproduced mismatch probability 1.0; physical mismatch and runtime corruption claims 0.94 each; scope limitation 0.96.

## Dissent

**FACT — preregistration and predictions016:** A retained optional MIR-twin interest; E retained fallback scope. Neither entered selected bounded experiment. No MIR comparison was obtained.

**FACT — prediction scoring:** A/B expectation of enum runtime failure supported. C/D/E concern that matching out-of-bounds accesses could permit immediate readback did not describe this reproducer: copies intervene before reads. Their general warning remains valid; passing readback alone would not prove safe layout. Original predictions remain recorded, not replaced by consensus.

## Risks

**FACT — G-153/G-154:** imported enum registry writer, handwritten size calculator, MIR path, test runner, precompiled libraries and default cache behavior were not exercised. Imported packed writer site was not identified. Memory tracker warnings occurred in both drivers and remain unexplained.

**HYPOTHESIS:** separately compiled units may disagree on enum representation. **HYPOTHESIS:** this defect contributes to existing suite crashes. Neither tested here.

**RECOMMENDATION:** accept narrow path coverage and imperfect dirty-build provenance for this local finding because fixed emitted artifacts directly establish contradiction. Do not generalize passing struct controls to all layouts or attribute unrelated crashes.

## What would change this decision

**RECOMMENDATION:** repaired emitted IR must reserve enough correctly aligned storage for every actual field access and preserve fields across copies, returns and matching. Matched reruns must preserve sentinels and eliminate relevant failures. Such evidence closes local defect; it does not erase historical reproduction or validate untested paths. Any challenge to current attribution must reconcile exact allocation, access and copy lines in report 12.

## Next step

**RECOMMENDATION:** next cycle performs bounded local repair and regression validation, with independent repair proposals and predictions before execution. Keep original sources as baseline; verify compiler identity and actual generator. Compare pre/post on same machine and inputs, retain ordinary/packed controls, and report remaining crash or warning separately. Freeze thresholds before requesting B execution; compiler builds only through `scripts\build.bat`, scratch only in `.sandbox/`, no frozen `compiler-tml/` work. Broader architecture work remains unauthorized.