# phase0b — Fix `drop_in_place`; smart pointers run payload destructors

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` finding L-022
> (02-memory-model-borrow.md). Highest single soundness+perf return in the
> memory model: one intrinsic fix closes the payload-leak class in `Heap`,
> `Shared` and `Sync`, deletes the copy-to-drop pattern, and removes two
> documented deliberate leaks in enum drop-glue.

## Motivation

Runtime probes proved `Heap::new(R)` / `Shared::new(R)` with `impl Drop for R`
never print R's drop message: all three smart pointers `mem_free` the
allocation without invoking the payload destructor, because the one primitive
they need — `drop_in_place[T]` (`lib/core/src/ops/drop.tml:150-157`) — is
codegen-broken (self-recursion / invalid IR; both its test files are stubbed
out). The library routes around it with copy-to-drop: a full `memcpy` of each
element into a local so scope-exit glue fires.

## 1. Implementation
- [x] 1.1 Root-caused: the compiler had NO recognition of `drop_in_place` (grep
  over compiler/src = 0 hits), so `lowlevel { drop_in_place(value) }` resolved
  to the TML function itself → infinite self-recursion. Fix: added
  `"drop_in_place"` to `try_gen_intrinsic`'s set + a handler
  (`intrinsics.cpp`) that recovers concrete T (explicit `[T]` arg, else infer
  arg → Ref/Ptr inner → `apply_type_substitutions`) and calls a new
  `emit_drop_in_place_glue(ptr, T)`. Extracted `analyze_drop_shape` from
  `register_for_drop` (Drop/field/enum flag computation + no-op guard for
  trivially-destructible T) and reused the existing `emit_drop_call`
  (`drop.cpp`, decl in `llvm_ir_gen.hpp`).
- [x] 1.2 `Heap[T]::drop` drops `*this.ptr` via `drop_in_place` before
  `mem_free`; `Shared`/`Sync` `decrement_count` drops `(*this.ptr).value` when
  strong hits 0 (heap.tml/shared.tml/sync.tml + imports).
- [x] 1.3 `List::destroy`/`retain` replaced copy-to-drop with per-element
  `drop_in_place(mut ref (*elem_ptr))` (list.tml).
- [x] 1.4 Removed the hardcoded `Heap__`-inner pre-drop block in
  `ensure_enum_drop_function` (it double-freed once `Heap::drop` drops its own
  payload) + the `; skipped drop for inner struct` leak comment (lived inside
  that block). The `TODO: non-Drop field-level drops` else was LEFT intact — it
  covers a direct enum payload that is a non-Drop struct with droppable fields,
  which drop_in_place does not cover in the enum-drop stringstream context.
- [x] 1.5 Both stubbed test files re-enabled with real assertions; added
  `list_drop_in_place.test.tml`. Probe: `Heap[R]`/`Shared[R]`/nested/enum-payload
  each print `drop R payload` exactly once; `Shared[I64]` strong-count returns
  to 1 (no leak/double-free). Per-file gates green (aggregated fastpath has a
  PRE-EXISTING coordinator segfault): core/alloc 41/41, std/collections list
  15/15, core/drop + arc + hashmap + deque 36/36; heap_recursive_enum_drop still
  passes.
  - RESIDUAL (pre-existing, NOT introduced): `parse_mangled_type_string`
    flat-splits `__` ignoring base arity, so DOUBLE-nested generic-inner
    (`Heap[Heap[Shared[I64]]]`) mis-parses T and leaks the innermost payload (no
    crash). Single-level generic wrap and nested non-generic structs work.
    Before this change `Heap::drop` only `mem_free`'d, so wrong-T was harmless;
    this change exposes but does not regress it. Arity-aware recovery is a
    high-blast-radius follow-up (filed under the residual note).

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation —
  drop-through-pointer-indirection now works; the "fields may leak" caveat in
  drop.cpp removed. (docs/specs/22-LOW-LEVEL.md drop_in_place spec already
  describes the intended semantics, now met.)
- [x] 2.2 Write tests covering the new behavior — Heap/Shared/Sync + nested +
  enum-payload + List payload-drop fixtures (3 test files).
- [x] 2.3 Run tests and confirm they pass — all green per-file (see 1.5).
