**Position.** Declaration-side repair in `enum.cpp:168-297` is correct first move; E's shared AST helper is premature — second consumer (`llvm_types.cpp:864-909`) was never executed by any baseline run, so sharing now edits untested path without evidence. Two real threats: unproven single-producer assumption on probe path, and E's P1 worded too strictly — folded size/offset constants in IR will falsify P1's literal wording without invalidating repair.

## Strongest objection: declaration-only repair

FACT (file 11, G-153): four sizing rules exist — `enum.cpp:168-297`, `core/llvm_types.cpp:864-909`, `decl/llvm_struct_decl.cpp:186-222`, `mir_codegen.cpp:1735-1781`. Declaration-only patch assumes `enum.cpp` is sole producer of local non-generic enum declarations on probe path. HYPOTHESIS (all five voices, unmeasured): no other AST site recomputes extent. If `llvm_struct_decl.cpp:186-222` is reachable for local enums (A's inspection 3), patch creates two disagreeing declarations of same type — worse than current defect, and retained probe may not expose it, since it exercises one declaration route. Objection stands until B's inspections 1–2 below pass. Secondary objection: repair duplicates alignment arithmetic already present in `llvm_types.cpp:864-909`, leaving third copy of one rule — E's drift-mechanism point is valid. Accepted cost for bounded scope, not refutation.

## Strongest objection: shared AST helper (E Option B)

FACT (C, citing G-153): cross-unit disagreement is code-derived prediction, not measurement. Registry-rebuild path unexecuted by baseline. Editing it under label "shared helper" changes untested behavior — scope expansion smuggled into bounded repair. Also EXTERNAL (unverified): project emits LLVM IR as text; if codegen writes text and only invokes vendored LLVM 23 tools for object emission, no in-process `llvm::Module` or `DataLayout` exists at declaration time, and E's `DataLayout::getStructLayout` "agreement by construction" is void — helper must replicate arithmetic against emitted datalayout string. B must verify: does codegen link LLVM and build a Module, or write text only? Until verified, Option B feasibility is hypothesis. EXTERNAL (unverified): x86-64-windows datalayout gives i64 ABI alignment 8, hence `{ i32, i64, i32 }` offsets 0/8/16, size 24 — matches G-151, but B should confirm from emitted datalayout line in baseline IR, not from my claim.

## Factual errors and unmeasured dependencies

- A's accept threshold "reserves **at least** 24 payload bytes" is too loose: `[4 x i64]` passes it while proving wrong rule fired. Require exact `[3 x i64]`.
- E's F3 "copy extent follows the type line automatically" — HYPOTHESIS until B confirms no explicit byte-count memcpy/memset or stored size constant exists (E's own inspection 3; C, D concur). This is unmeasured dependency of every voice's copy predictions.
- E's IR/output hashes and "8 minutes / 1 minute" timings cite file 12 and baseline sections not in my attachments — unverifiable here, not necessarily wrong. Within provided attachments, FACT (tasks.md 1.1): controls 90/90 ×9, six failing predicates, exit crash 9/9, IR diff limited to two version lines.
- D's and E's HaBox numbers (48, offsets 8/40) derive from file 12 definitions not attached; arithmetic is consistent with baseline offsets (8, 32) and size 24. Derived, not measured.
- FACT (tasks.md 1.4): "one rule decides both the reserved payload and the field offsets of a variant, **for non-generic and generic enums**." All five proposals scope to non-generic local path only. Per judge, 1.4 is B's reading, not independent evidence — but locked task text is broader than every proposal. Owner/judge must reconcile scope or record 1.4 as partially satisfied.

## E's P1 versus changed size/offset constants

FACT (A, citing G-150): struct `size_of` reads declared type line. If enum `size_of`/`field_offset` lower as folded integer constants, repaired IR contains changed constant lines (24→32, 32→40) beyond the Three type line. Then P1 "differs only in the Three type line" is falsified — but falsified prediction is not rejected repair. P1 tests "no other rule fired"; a diff line traceable to same type line via constant folding is same rule, benign. RECOMMENDATION: restate P1 before execution — every differing IR line must be the Three type line, a version line, or an integer constant whose old/new values equal old/new extent or offsets derived from it; any other line rejects. B's inspection 4 decides which P1 form is testable.

## Persistent crash with passing layout

Contract (06 plan, "Validation contract"): acceptance requires processes exit successfully. If predicates go 16/16 and exit 139 persists: layout axis verified, runnable-repair axis fails. Correct status: "layout agreement verified; repair not accepted; crash item reopened" — D's phrasing is closest. E's "incomplete" is wrong label: incomplete means evidence missing; here evidence is complete, outcome negative on exit axis. On causation: persistence refutes only "these OOB stores are the sole cause"; it does not locate cause or prove independent mechanism. Disappearance is equally weak: consistent with H-A but also with timing or masking change. No cause inference either direction. FACT (file 11, G-152): crash unlocated.

## Minimum added coverage versus F

F: retained probes sufficient; added shapes test G-153 generalization, not local defect. FACT (tasks.md 1.5): regression must include `(I8, I64, I8)` and a four-field mixed-width variant — locked task overrides F for closure. Resolution, two tiers. Tier 1, acceptance gate: retained `layout_ha`/`layout_probe` byte-identical, matched protocol — F is correct here. Tier 2, classification: two-shape driver run pre-repair and post-repair; tests rule-versus-special-case and over-repair. Pre-repair `(I8, I64, I8)` passing falsifies G-153 shape inference — pause and re-inspect before patching. Post-repair `(I32, I64)` failure rejects patch as over-repair. Tier 2 failure does not block local acceptance on retained-probe axis but blocks generalization claims and 1.5 closure. F's dissent recorded.

## Scheduling and gate

FACT (request): full run recorded 78 minutes; experiment cap one hour; gate cannot be waived. E's claim that cap "binds experiments, not the gate" is rejected — separate gate label grants no exemption. F's handling is correct: record constraint conflict. RECOMMENDATION, conditional only: if B verifies runner supports partitioning that preserves full membership, all gate checks, and identical compiler identity across batches, run gate as bounded ≤1-hour batches with manifest reconciliation of scheduled versus completed cases. If B cannot verify equivalence, report exact blocker and leave gate pending; acceptance withheld. This authorizes nothing; it states the condition under which scheduling is feasible.

## Inspections B needs, in order

1. Read `compiler/src/codegen/llvm/decl/enum.cpp:168-297` in full. Confirm the summation loop, i64-slot rounding, tag placement, per-variant maximum selection, and whether this function alone emits local non-generic enum declarations on the probe path.
2. Read `decl/llvm_struct_decl.cpp:186-222`. Determine whether it can declare a local non-generic enum under `tml build --stage=parser:cpp --no-cache`. If yes, single-producer assumption fails; return boundary question to council before editing.
3. Read `expr/call_enum.cpp:734-751` and `control/when.cpp:889-959`. Confirm field offsets derive only from the literal aggregate `{ i32, i64, i32 }` and that no explicit byte-count copy or memset uses a stored enum size.
4. Determine how `size_of` and `field_offset` lower for enums: folded constants or GEP on the named type. This fixes the final P1 wording.
5. Determine the architecture fact: does the compiler construct `llvm::Module`/`DataLayout` in-process via vendored LLVM 23, or emit IR text only? Record whether `getStructLayout` is reachable at the enum declaration point.
6. Read `core/llvm_types.cpp:864-909` and record its arithmetic for H3 (task 1.6). Do not edit it in this phase.
7. Inspect the gate runner: exact commands, filtering, sharding, resume support, and suite membership listing. Report whether ≤1-hour batches with full membership and frozen compiler identity are supported.

## Retained dissent

From E: no shared helper this phase; gate cap not exempt; P5 "incomplete" label rejected. From F: zero added coverage overruled by 1.5; agreement retained on acceptance tier. From A: "at least 24 bytes" replaced by exact equality.

## Conditional predictions and acceptance thresholds

- P-A: type line exactly `%struct.Three = type { i32, [3 x i64] }`. Any other form: wrong rule fired, reject.
- P-B: `size_of[Three]` 32, HaBox 48, `field_offset[HaBox]` 8 and 40, in 9/9. Old values 24/40/8/32 mean stale binary; any other value means a third rule fired — investigate before verdict.
- P-C: 16/16 `layout_ha` predicates in 9/9; predicates 3, 6, 9, 10, 14, 15 flip. Any failure: reject.
- P-D: `layout_probe` 90/90, exit 0, 9/9, cleaned output unchanged. Any drift: reject.
- P-E: exit 0 in 9/9. Any 139 with 16/16 predicates: layout verified, repair not accepted, crash reopened; no cause inference.
- P-F: every IR diff line traceable to type line, version lines, or derived constants. Any other line: reject single-rule claim.
- P-G (pre-repair): `(I8, I64, I8)` fails baseline, `(I32, I64)` passes. `(I8, I64, I8)` passing pre-repair falsifies G-153 shape inference — pause.

Acceptance: P-A through P-D plus P-F plus P-E, and gate completed via verified-equivalent bounded batches, yields "verified local repair." P-E failing yields "layout verified; repair not accepted." Gate pending yields "verified local repair; gate pending" — 1.7/1.8 stay open.

**Evidence changing my position:** second producer found on probe path moves boundary to shared helper; in-process DataLayout confirmed lowers Option B's cost and makes it the right shape for H3 work; `(I8, I64, I8)` passing pre-repair invalidates the shape table and forces re-derivation before any patch.
