# phase0m — Consolidate std::Arc and core::Sync into one implementation

> Follow-up filed from **phase0c** (v0.3.88). phase0c unified the ATOMIC
> FOUNDATION — both `std::Arc` and `core::alloc::sync::Sync[T]` now sit on the
> one real LLVM-atomic mechanism (zero FFI, atomic by construction). What
> remains is the PHYSICAL type consolidation: two smart-pointer types with
> divergent public APIs still coexist.

## Motivation

phase0c's item 1.3 asked to "delete the other" so there is one Arc. That was
deferred because on a stabilization branch it is a breaking API reconciliation
with real regression risk (the F-016/F-023 refcount-correctness fixes). Now
that both sit on one sound atomic foundation, do the consolidation deliberately.

## Constraints (why it's non-trivial)

- **Layering:** `core::alloc::sync::Sync[T]` cannot depend on `std::Arc`
  (`std` is above `core`). The single implementation must live in `core`;
  `std::Arc` becomes a facade/re-export over `core::Sync`.
- **Divergent public APIs:** `std::Arc` exposes `Deref`/`Weak`/`make_mut`/
  `try_unwrap`/`get_mut`; `core::Sync` exposes `get`/`get_ref`/`SyncWeak`.
  Both have independent passing suites — the facade must preserve every method
  and its semantics, or migrate call sites.

## 1. Implementation
- [ ] 1.1 Decide the direction: `std::Arc` becomes a thin facade/type-alias
  over `core::Sync[T]` (recommended — keeps the sound `core` implementation),
  OR fold `core::Sync`'s API into `std::Arc` and re-export. Record the choice.
- [ ] 1.2 Reconcile the API surface: every `std::Arc` method
  (Deref/Weak/make_mut/try_unwrap/get_mut/…) provided by or forwarded to the
  single `core` type; `SyncWeak`/`Weak` unified. No behavior change to the
  F-016/F-023 refcount fixes.
- [ ] 1.3 Delete the redundant type; update all call sites in `lib/std`,
  `lib/core`, compiler-tml (if any), and tests.
- [ ] 1.4 Gate: all Arc + Sync suites green per-file (arc, arc_weak, arc_extra,
  arc_methods, arc_make_mut, arc_ptr_eq, arc_weak_upgrade, sync, sync_refcount,
  sync_weak) + the phase0c `atomic_stress` 20/20 clone/drop still exact.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation (one Arc
  type; migration note for the removed API)
- [ ] 2.2 Write tests covering the new behavior (unified type)
- [ ] 2.3 Run tests and confirm they pass
