**Position.** The smallest declaration-side repair is sufficient and should be attempted first: change only the payload reservation rule in `compiler/src/codegen/llvm/decl/enum.cpp:168-297` so it sizes each variant with the same per-field alignment the access side already assumes, rounding up to whole `i64` slots as it does today. A shared AST layout calculation is the better long-term shape but requires touching the access side, which is a larger boundary than the evidence demands. Repair direction: grow the reservation to match access, never shrink access to match reservation.

## Code facts versus hypotheses

**FACT (file 11, G-151; baseline file, section 4):** Declaration reserves 16 payload bytes (`[2 x i64]`, type size 24); every field access uses anonymous `{ i32, i64, i32 }` with fields at payload offsets 0, 8, 16, needing 24 payload bytes. Access and copy both go through the named `%struct.Three` for whole-value moves; field access goes through the anonymous aggregate.

**FACT (file 11, G-153):** The registry-rebuild rule (`llvm_types.cpp:864-909`) already computes the aligned layout — 20 payload bytes, `[3 x i64]`, 32-byte type — for this shape. So an aligned-accumulation implementation already exists in-tree to mirror.

**FACT (baseline, section 1):** On committed v0.3.95 the defect and the controls reproduce exactly as in Cycle 2; IR differs from Cycle 2 only in two version-string lines.

**HYPOTHESIS:** If `enum.cpp` computes per-variant payload size by aligning each field before adding (the same arithmetic as `llvm_types.cpp:864-909`), then declaration becomes `{ i32, [3 x i64] }` (32 bytes), every anonymous-struct access fits inside the reservation with 4 bytes slack, and whole-value copies of `%struct.Three` carry the third field. No access-side change is needed because the access side never consults a stored layout; it re-derives offsets from field types via LLVM.

**HYPOTHESIS:** The exit crash (G-152, cause unlocated) is a consequence of the out-of-bounds stores. This is not established.

## Required code inspection before editing (for voice B)

1. `enum.cpp:168-297` in full: confirm the summation loop, the rounding to `i64` slots, and that this function alone defines the local declaration payload size.
2. `llvm_types.cpp:864-909`: lift its alignment arithmetic verbatim for the declaration rule, so declaration and registry rebuild agree (incidentally removes the H3 size disagreement for this shape).
3. `llvm_struct_decl.cpp:186-222`: determine whether this third rule can ever declare a local non-generic enum on the tested path. If yes, it must receive the same fix or the boundary expands.
4. `call_enum.cpp:734-751` and `when.cpp:889-959`: confirm field access derives offsets solely from the anonymous aggregate of field types, so no access edit is required.
5. Confirm `size_of[Three]()` reads the declared type line (as structs do, G-150), so the intrinsic follows the repair automatically.

## Strongest risk

**HYPOTHESIS:** Some other consumer assumes the old 24-byte size or the unpadded packing for this enum — most plausibly the third sizing rule, the cache path, or precompiled-library code. Within the tested path (one unit, `--no-cache`, AST generator) this risk is small; the probe program would expose it as predicate or control failure. The cache/default-mode and precompiled-library paths are untested and stay deferred.

## Regression and validation

Minimal runnable regression: retain `layout_ha.tml` and `layout_probe.tml` byte-identical (hashes in baseline section 3), same commands, three builds, three runs each. Necessary additions, both cheap and both justified by G-153's inference: (a) a second affected shape `(I8, I64, I8)` in a copy of the enum driver, to show the repair is the rule and not a constant; (b) a non-affected shape `(I32, I64)` as a same-file enum control, to catch the repair breaking currently-correct enums. Deferred: generic, imported, reference-access, cache, test-runner and MIR paths, H3/H4/H5, and crash localisation.

## Metrics and thresholds (locked before execution)

- Accept: enum IR type line reserves at least 24 payload bytes (predicted `[3 x i64]`); all `layout_ha` predicates pass in 9 of 9 runs with exit code 0 in 9 of 9; `layout_probe` passes 90 of 90 predicates with exit 0 in 9 of 9 and IR identical to baseline except the two version lines; the `(I32, I64)` control passes; the compiler builds only via `scripts\build.bat` with identity recorded before and after.
- Reject: any `layout_ha` or control predicate fails; probe IR changes beyond version lines; the fix needs edits outside the declaration rule plus regression sources; or the process still crashes after predicates pass (that last case means layout agreement achieved but exit criterion unmet — reject as a repair, record as evidence the crash has a separate cause).
- Incomplete: build blocked, baseline not reproducible, or path attribution uncertain.

**Predictions (falsifiable):** `size_of[Three]()` prints 32 and `HaBox` 48 with `g1` at 40 — any other values prove the rule inspection incomplete. Predicates 3, 6, 9, 10, 14, 15 flip to pass. Exit code 0 in 9 of 9 runs; one crash in any run refutes the hypothesis that the OOB stores caused it. The `(I8, I64, I8)` driver fails pre-repair and passes post-repair; if it passes pre-repair, G-153's shape inference is wrong.

## Scheduling

The full gate (78 minutes recorded) cannot fit a one-hour experiment. Run it as its own block after local acceptance, same session, with compiler identity recorded before and after; do not waive it and do not run it concurrently with probe builds.

**Evidence that would change my position:** inspection showing the access side reads a stored byte size anywhere (forcing the shared-calculation boundary); the third rule demonstrably reachable for local enums; or post-repair predicate failures with correct reservation — any of these moves the boundary outward.
