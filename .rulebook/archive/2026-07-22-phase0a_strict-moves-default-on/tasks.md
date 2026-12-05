# phase0a — Enforce move semantics by default (strict moves on)

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` findings L-020/L-021
> (02-memory-model-borrow.md). Part of the phase0 series — execute in
> alphabetical order. First because it is the highest soundness-per-effort item
> in the review: the check already exists, its blast radius was measured at
> **zero over 183 files** (ADR-009, v0.3.65), and it was simply never turned on.

## Motivation

With `TML_STRICT_MOVES` unset (the default), every move-derived diagnostic
(B001/B002/B005, assign-after-move) is suppressed. Probes proved the failure
modes users get instead: use-after-move dies in codegen with
`Unknown variable:` internal errors, double-consume produces "generated LLVM IR
is invalid", and on the MIR routing path `let b = a` **double-drops** at
runtime (prints `drop R` twice). The language's core ownership contract is
implemented but unenforced.

## 1. Implementation
- [x] 1.1 Flip the default: `strict_moves_` starts true
  (`read_strict_moves_env()` returns true when unset;
  `checker_core.cpp` + flag decl `checker.hpp`). `TML_STRICT_MOVES=0` is the
  deprecated opt-OUT; flag comment + CHANGELOG + v0.3.86 patch updated.
- [x] 1.2 Full quality gate. The flip's move-fallout was 16 test files (the
  tree drifted since the v0.3.65 zero-blast-radius measurement). Split into
  three groups after per-file triage (each verified pristine+strict-off):
  **Fixed & runtime-verified green (10 files):**
  - 5 user-test PODs re-used a value across two consuming calls → `impl Copy`
    (Point/Counter in structs_comprehensive, State in enums_comprehensive,
    Counter in dyn.test) or re-computed (option_result). Rust-faithful.
  - `RawPtr[T]`/`RawMutPtr[T]` `impl Copy` (const_ptr.tml/mut_ptr.tml) — fixed
    compiler memory/ptr.test (verified green).
  - 13 SIMD vector types `impl Copy` (POD, Rust-faithful `__m128i`) — fixed
    neon_bitwise/neon_horizontal (verified green).
  - `Uuid` `impl Copy` (128-bit POD) — AND fixed a latent bug it exposed:
    `impl Eq for Uuid {}` existed with NO `PartialEq`/`eq` (added). Fixed
    uuid_v3/v5 (verified green).
  - `choose_i64/i32/str` took `List` by value but only read → changed to
    `ref List` (read-only must borrow), updated call sites. Fixed choose/
    choose_str_i32 (verified green).
  - json_from_json: removed 10 redundant `json.drop()` (from_json consumes by
    value and drops internally — the extra drop was a double-free the flip
    caught). Verified green.
  - symbol: fresh `Nothing` per BacktraceSymbol::new call. Verified green.
  **Documented in known-failures.txt, root cause OUTSIDE phase0a scope (6 files):**
  - allocator_ref{,_methods}: `Ptr[U8]` (=`*Unit`) IS Copy but the borrow
    checker's `resolve_named_alias` GlobalModuleCache tier misses the alias
    unless core::ptr is DIRECTLY imported → false move error. Importing Ptr
    "fixes" the move but changes Ptr[U8] mangling → ptr_Unit/ptr_U8 K001, so
    it is NOT a valid workaround (reverted). Root = borrow-checker alias fix.
  - observable subject_basic/behavior_subject/replay_subject: List-backed
    subject reuse; the ref/mut-ref migration is blocked by an L-024 NLL gap
    (transient function-arg `mut ref` borrow not released before the next
    `ref` read). Attempted + reverted.
  - outcome_combinators, slice: also carry PRE-EXISTING codegen/runtime bugs
    that fail with strict OFF on a pristine checkout (phase27a) — the flip
    only let compilation reach them.
- [x] 1.3 MIR double-drop hole (L-021) — took option (b): route any module
  implementing `Drop` to the AST path (`query_core.cpp`, the ImplDecl branch
  of the has_local_generics scan). Chosen over (a) `mark_moved` wiring
  because (a) only covers `let b = a`; probes proved the MIR path ALSO
  double-drops a returned local (use-after-free) and a struct-literal
  capture — all three need the AST fact-suppression, and the routing gate
  closes the whole class in one 12-line diff. `--backend=cranelift` still
  forces MIR (experimental). Remove when MIR gets DropInst + move facts.
- [x] 1.4 Probe gate: `scripts/fixtures/moves/` + `compiler/tests/cli/strict_moves.sh`
  (5/5): 3 negatives reject with "use of moved value", opt-out suppresses,
  no-import Drop single-drop probe prints `drop R` exactly once (was twice
  on the MIR path before 1.3).

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation —
  `docs/specs/06-MEMORY.md` §11.1 enforcement note (moves enforced by
  default; `TML_STRICT_MOVES=0` deprecated) + `docs/patches/v0.3.86.md`.
- [x] 2.2 Write tests covering the new behavior —
  `compiler/tests/cli/strict_moves.sh` + 4 fixtures in `scripts/fixtures/moves/`.
- [x] 2.3 Run tests and confirm they pass — strict_moves.sh 5/5; the 10
  fixed fallout files pass individually (runtime-verified).

## Out-of-scope findings (recorded, not in phase0a's diff)
- **Transitive-alias Copy gap (borrow checker):** `resolve_named_alias`
  (`checker_core.cpp`) resolves `Ptr`/`RawPtr`-style aliases to their Copy
  underlying type only when the alias name is directly imported or in the
  module registry; the GlobalModuleCache tier misses aliases that are only
  transitively available, so `Ptr[U8]` reads as Move and valid pointer reuse
  becomes a false compile error. Repro: `.sandbox/ptr_copy_noimport.tml`
  (fails) vs `ptr_copy_probe.tml` with `use core::ptr::Ptr` (passes). Small
  follow-up: make the global-cache alias tier reachable without import.
- **Stdlib fast-path K001 + coordinator segfault** (auto-on ≥32 files):
  unsubstituted generic return types (`%struct.List__T`) in re-emitted
  library bodies; independent of this flip (reproduces with
  `TML_STRICT_MOVES=0`). Recorded in phase27a with a 70s repro. Consolidated
  suite gates for this release ran `TML_STDLIB_FASTPATH=0`.
