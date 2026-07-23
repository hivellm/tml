# phase0c — Real atomics (all widths, honored Ordering) + one Arc

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` finding L-102
> (06-runtime-concurrency.md). HARD prerequisite for phase0l (in-process
> parallel tests): running TML code on threads with fake atomics is unsound by
> library design.

## Motivation

The entire `std::sync::atomic` family is not atomic: `load`/`store`/`swap`/
`compare_exchange`/`fetch_add` on `AtomicI64`/`AtomicU64` are plain reads,
writes and RMWs inside `lowlevel` blocks, and the `Ordering` parameter is never
used (`lib/std/src/sync/atomic/i64.tml:25-85`, `u64.tml:25-58`). `std` Arc
builds its strong/weak counts on these (`lib/std/src/sync/arc.tml:227,391,433,458`)
— cross-thread clone/drop is a data race. Real atomics exist but only as
I32-only, seq_cst-only builtins (`compiler/src/codegen/llvm/builtins/atomic.cpp:36-141`);
a second, correct Arc (`core::alloc::sync::Sync[T]`) uses C FFI interlocked ops.

## 1. Implementation
- [x] 1.1 `builtins/atomic.cpp` — new `emit_atomic_ordering_op` lowers a
  runtime `switch`+`phi` over the `Ordering` discriminant to real
  `load atomic`/`store atomic`/`atomicrmw`/`cmpxchg`/`fence` at i32/i64/u32/
  u64/ptr widths (all ops: load/store/swap/add/sub/and/or/xor/max/min/umax/
  umin/cas). Choice: the Ordering arg is honored at RUNTIME (switch over the
  discriminant), not requiring a constant — so any Ordering value maps to the
  correct LLVM ordering; no seq_cst fallback / compile error needed.
- [x] 1.2 All 8 `lib/std/src/sync/atomic/*.tml` rewritten onto 13 generic
  `@intrinsic` decls in `ordering.tml`; no plain `lowlevel` field reads/writes
  remain; `Ordering` honored end-to-end. `fence(order)` in
  `intrinsics_extended.cpp` now honors its arg.
- [~] 1.3 ATOMIC FOUNDATION unified (the soundness+perf goal): both
  `std::Arc` and `core::alloc::sync::Sync[T]` now sit on the ONE real
  LLVM-atomic mechanism — `Sync::increment/decrement_count` de-FFI'd purely in
  codegen (the `atomic_fetch_add_i32`/etc. calls now lower inline to
  `atomicrmw … seq_cst`; ZERO `Interlocked*` FFI calls remain in Sync refcount
  IR). Both types are "atomic by construction." PHYSICAL type consolidation
  (delete one / make std::Arc a facade over core::Sync) DEFERRED to a tracked
  follow-up — NOT done because: (a) layering forbids `core` depending on
  `std::Arc`; (b) the two have divergent public APIs (Arc: Deref/Weak/make_mut/
  try_unwrap/get_mut; Sync: get/get_ref/SyncWeak) with independent passing
  suites; deleting either drops coverage and forces a breaking API
  reconciliation that risks reintroducing the F-016/F-023 refcount fixes on a
  STABILIZATION branch. Follow-up: `phase0c1_arc-sync-facade-consolidation`.
- [x] 1.4 `lib/std/tests/sync/atomic_stress.test.tml`: 8 threads × 50k
  `fetch_add` × 5 reps = exact 400k; 8 threads × 5k Arc clone/drop × 20 reps →
  strong count exactly 1 every time. 20/20 clean.
- [x] 1.5 DONE (folded into 1.3): `Sync[T]` refcount ops inlined via the atomic
  intrinsics instead of out-of-line FFI (L-107) — codegen interception, zero
  `core/*.tml` source change.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation —
  `docs/specs/32-CONCURRENCY.md` §6.2 (real-LLVM lowering + Ordering map) +
  §11.2 (one atomic foundation).
- [x] 2.2 Write tests covering the new behavior —
  `atomic_stress.test.tml` (contention + Arc clone/drop); existing per-width
  per-op suites now exercise real atomics.
- [x] 2.3 Run tests and confirm they pass — test framework (--no-cache): atomic
  13/13 suites, std Arc 7/7, core Sync pass. (Standalone `tml build` probes hit
  the pre-existing standalone library-emission K001 — not phase0c.)

## Known pre-existing failure surfaced (NOT phase0c)
`std/sync/once_barrier` fails ("Once should not be completed initially") — a
`Once` type-name collision: `std::sync::once::Once` dispatches to
`core::iter::sources::Once::is_completed`. Verified pre-existing (reproduced on
`git show HEAD:` atomic sources). → known-failures.txt.
