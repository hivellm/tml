# phase0e — One integer-literal truth (single default, conflict = error)

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` finding L-001
> (01-type-system-generics.md). Probe-demonstrated silent miscompilation and
> the root of the T6 ":I64 annotation" tax.

## Motivation

Three inference engines disagree on unsuffixed integer literals: the checker
defaults **I64** (`compiler/src/types/checker/expr.cpp:409`), HIR lowering
defaults **I32** (`compiler/src/hir/hir_builder_expr.cpp:158`), the AST
codegen's own 2,832-LOC shadow-inference defaults **I32**
(`compiler/src/codegen/llvm/expr/infer.cpp`), and the spec says **I32**
(docs/specs/04-TYPES.md:19). Probes: `let a = 5` passed to both I64 and I32
parameters type-checks clean and the MIR path emits a mismatched
`call i64 f(i32 5)`; `want_i64(-5)` printed 4294967291; unannotated
`4294967296` printed 0 with no overflow error.

## 1. Implementation
- [x] 1.1 THE default = **I64** (recorded in `docs/specs/04-TYPES.md §2.1.1`).
  Chosen because the CHECKER already defaulted I64 (it just discarded it on the
  no-expected-type path); aligning HIR + codegen to I64 is a pure bugfix with
  ZERO new checker-level type errors, and directly kills the T6 `:I64` index
  tax. All four sources of truth (spec, checker, HIR, codegen) now agree.
  BEFORE: checker→I64-but-discarded, HIR→I32, codegen→I32 → `let a=5; want_i64(a)`
  emitted `call i64 f(i32 5)`; unannotated `-5` printed `4294967291`,
  `4294967296` printed `0` (silent i32 truncation).
- [x] 1.2 Rule: suffix wins → else typed context drives width (annotation/field/
  param/`as`-target/binary-operand, incl. return-type-directed inference for
  generic + static-method calls) → else I64. Checker records each literal's
  type once (`expr_types_`); out-of-range for the resolved width fires **T051**;
  `as` casts take the target width (explicit truncation). Verified: unannotated
  `4294967296` correct, `10000000000000000000` → T051.
- [x] 1.3 Downstream consumers consult the checker first: HIR fallback
  (`hir_builder_expr.cpp`) and codegen inference+emission (`expr/infer.cpp` +
  `core.cpp`) read `expr_types_` before their own default (value-magnitude
  fallback only when the codegen env can't resolve — i32 small / i64 large — so
  inference and emission never disagree). Also touched `expr_call.cpp`,
  `expr_call_method.cpp`, `expr_special.cpp` (return-type/param/cast propagation),
  `method_primitive_ext.cpp` + `intrinsics_extended.cpp` (checked-arith payload
  width), `llvm_struct_expr.cpp` + `binary.cpp` (missing i32 case).
- [x] 1.4 Probe gate: `let a=5; want_i64(a)` dispatches i64, no truncation,
  negatives correct. Removed now-unneeded `:I64` in
  `lib/core/tests/types/types.test.tml`, `lib/std/src/json/serialize.tml`,
  `lib/std/src/net/parser.tml` (all pass). T6 gotcha updated in
  `AGENTS.override.md`. New test `lib/core/tests/num/integer_literal_default.test.tml`.

## Fallout fixed (all rule-tuning or pre-existing, none introduced)
- checked_add/etc. on I8/I16/I32 segfaulted (i64 stored into a compact
  `{i32,i32}` Maybe payload) — PRE-EXISTING (identical IR with fully-explicit
  `20i32`), fixed opportunistically.
- Method-arg / free-call / static-call bare-literal K001 width mismatches (num,
  iter `Once`, NonZero) — the old code withheld expected types relying on HIR's
  I32 default; fixed via proper param/return-type propagation.
- Struct-field / cast-operand width mismatches — codegen `expected_literal_type_`
  lacked an i32 case; added.
- `assert_eq(v_i64, 0x…big)` spurious T051 — guarded by exact-overload match.

## Known pre-existing failure (NOT phase0e → known-failures.txt)
`core/num num_traits_zero_one_bounded` + `num_bounded_all` fail T056 "expected
I8/I16, found ()" — an I8-width `Self`-return behavior-method resolution bug
(`I8::zero()`/`min_value()` → Unit). Verified pre-existing (restored checker to
HEAD, rebuilt, reproduced identical). Orthogonal to integer-literal defaulting.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation —
  `docs/specs/04-TYPES.md §2.1.1` (I64 default + resolution rule) +
  `AGENTS.override.md` T6 gotcha updated.
- [x] 2.2 Write tests covering the new behavior —
  `lib/core/tests/num/integer_literal_default.test.tml` (default, no-truncation,
  overflow→T051, cross-path consistency).
- [x] 2.3 Run tests and confirm they pass — probe green; core/num 52/53 (2
  pre-existing I8 T056 → known-failures); str/fmt/iter/hash/json/collections green.
