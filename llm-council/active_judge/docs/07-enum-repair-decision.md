# Cycle 3: enum payload reservation repair

## Decision

**Recommendation:** Close Cycle 3 as **incomplete validation**, not rejected repair and not verified task acceptance. Preserve local patch and runnable regressions for follow-up. Do not mark `phase0y_enum-payload-reservation-matches-access` fully validated.

**Fact:** Tested AST allocation, payload access and value-copy extents agree after bounded A1/A2 repair. Broader locked gate remains open. This cycle makes no architecture decision and authorizes no commit, publication or additional subsystem repair.

## Evidence

- **Fact — repair:** `queue/031-reply.md` records v0.3.96, two changed compiler files, helper computing padded variant layout, and A1/A2 reservation using larger of old sum and computed extent. Unknown layouts retain old reservation with IR comment. Compiler source baseline is `55f1bd2c` plus recorded uncommitted patch; identity details and hashes reside in measurement records.
- **Fact — matched test:** `llm-council/bench/2026-12-05-cycle3-matched-validation.md` records five probes, 45 passing runs, no measured out-of-object load/store, unchanged supported controls, and seven changed enum type lines. Baselines: `2026-12-05-cycle3-baseline.md` and `2026-12-05-cycle3-added-baseline.md` in same directory. Commands, inputs, binary identities and raw outcomes are recorded there.
- **Fact — suite:** `2026-12-05-cycle3-gate-repaired-AB.md` and `-CD.md` record 1816 passing files of 2036, versus 1810 reference passes. Five reference passes were lost; eleven files changed to pass. Aggregate gain does not satisfy per-file acceptance.
- **Fact — repeats:** `2026-12-05-cycle3-candidate-repeats.md`, `queue/036-reply.md`, and review findings G-201 through G-203 identify timeout mismatch and enum-free msgpack double free. Effective normal-test timeout is 100 ms; message reports 10000 ms. Msgpack passes after caught heap corruption cannot establish correctness. `intern/basic` runner-only failure and batch D process termination remain unresolved. Old-compiler standalone msgpack comparison was not collected.
- **Fact — additional paths:** `2026-12-05-cycle3-imported-layout-probes.md` records 126 runs supporting tested imported AST forms. A5 form refuses build; MIR controls refuse compilation, so MIR layout remains unmeasured. A4 remains unmeasured.
- **Fact — permanent tests:** `llm-council/bench/2026-12-06-cycle3-regression-tests.md` records five regression files, 270 assertions, standalone and grouped success, AST attribution from objects, and retention of all 226 earlier group passes. New regression files were not run against unrepaired compiler; original probes provide before/after evidence.
- **Fact — calibration:** Final Jev response selects `incomplete_validation` with probability 1.0; reported support is 0.92 for local repair, 0.33 for gate clearance and 0.07 for causal rejection. These are judgments, not additional measurements.

## Dissent

**Recommendation — E:** Require two failures in three candidate repeats rather than adopted any-failure rule. Council retains stricter preregistered rule: any failure keeps gate open until explained. No post-result threshold relaxation.

**Recommendation — B:** Optional old-compiler rebuild and further MIR probes could add evidence. Neither directly resolves unexplained runner-only `intern/basic` outcome. Defer these rather than expand this bounded cycle.

## Risks

**Hypothesis:** Local repair may be safe beyond measured shapes, but current evidence does not establish that claim. No failure has been traced to patch; absence of attribution does not prove absence of regression.

**Fact:** Unknown-layout fallback, unmeasured emission paths, separate drop/access rules, and fixed `when` result storage remain outside demonstrated repair coverage; code inventory is in review file 14. Frozen `compiler-tml/tests/` was excluded. Imported probes lack permanent fixtures. Original crash cause was not located.

**Recommendation:** Accept only preservation of measured local progress. Do not treat suite pass gains, passes following heap corruption, or compilation refusals as validation of untested behavior.

## What would change this decision

**Recommendation:** Verified acceptance requires evidence resolving remaining locked gate blockers, with matched inputs, compiler identities, raw outcomes and thresholds fixed before execution. A reproducible patch-caused regression would instead support repair rejection or revision. New path-specific measurements may extend scope, but cannot retroactively turn unmeasured paths into passing controls.

## Next step

**Recommendation:** End this cycle with exact missing decision recorded: whether remaining runner failures are independent of enum repair and whether locked gate can therefore clear. Next-cycle plan should target bounded diagnosis of unresolved runner-only failure, not another broad layout redesign. Each experiment must fit owner-machine wall-clock limit and preserve repository constraints. No further experiment is needed merely to report this cycle's permitted incomplete-validation outcome.
