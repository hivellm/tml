# phase0d — `when` exhaustiveness as a real `check` diagnostic

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` finding L-043
> (03-frontend-grammar.md). The language's core idiom (Maybe/Outcome + `when`)
> is unenforced everywhere users look — probe-proven.

## Motivation

The only exhaustiveness engine lives in THIR
(`compiler/src/thir/exhaustiveness.cpp`, 623 LOC) — the layer the shipping AST
path bypasses. Probes with a missing `Color::Blue` arm: `tml check` → "Type
check passed" (silent); MIR-path `run` → a timestamped `WARN [thir]` logger
line with no span/code and the program compiles and runs exit 0; AST-path run →
zero output. Rust makes this a hard error (E0004).

## 1. Implementation
- [x] 1.1 `TypeChecker::check_when_exhaustiveness` drives the existing Maranget
  engine from `check_when` (`types/checker/control.cpp`), converting AST→THIR
  patterns directly, scoped to finite-constructor scrutinees (enums + bool) so
  integer/string/struct scrutinees keep their rules. Runs under `tml check`.
- [x] 1.2 Emits **T087** (span on the `when`, missing-constructor list, fix-it
  note "add the missing arm(s) — … — or an `_ => ...` catch-all"); deny by
  default. Registered in the explain DB (`cli/explain/type_errors_ext.cpp`).
  Guarded arms excluded from coverage; top-level or-patterns flattened.
- [x] 1.3 Migration sweep: ~4600 file-checks (1988 resolving test/example +
  2612 lib/src). Exactly ONE T087 hit = the deliberate negative test. **0**
  false positives, **0** genuine latent non-exhaustive bugs → no
  `--warn-non-exhaustive` downgrade flag needed. Real fallout sites fixed: 0.
- [x] 1.4 Removed the THIR-side WARN demotion in `query_core.cpp` — the
  check-phase diagnostic is now the single enforcement point. (Did not touch
  phase0a's separate Drop-routing block in the same file.)
- [x] 1.5 Probe gate: `when c { Red=>1, Green=>2 }` (bare) and `Color::Red/Green`
  (qualified) → `error[T087] missing Color::Blue`; adding `Blue` or `_` passes.
  Verified identical for Maybe (Nothing), Outcome (Err), Bool (false),
  guarded-only arms, nested `Maybe[Maybe[I32]]`. Non-enum `when` does NOT fire.
  ALSO fixed a real engine bug: `constructor_sub_types` now substitutes enum
  generic params (nested `Maybe[Maybe[I32]]` resolved instead of collapsing to
  bare `T` and spuriously reporting the outer variant missing).

## Discovered latent bugs (out of phase0d scope → phase0n follow-up)
1. Bare nullary-variant `when` reported to miscompile (arms → wildcards via
   `HirBuilder::lower_ident_pattern`). NOTE: NOT reproduced in the standard
   case — a `return when c { Red=>1, Green=>2, Blue=>3 }` dispatches correctly
   (verified 3/3). Needs the exact repro shape before treating as real.
2. Enum struct-variant patterns (`Branch { value }`) fail type-check T022
   (`bind_pattern` StructPattern looks up a struct by the enum's name).
3. Passing a nullary enum variant as a function argument → K001 (enum-by-value
   arg-passing codegen).

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation —
  `docs/user/ch04-02-pattern-matching.md` (enforcement + T087 + guard
  semantics); T087 registered in the explain DB.
- [x] 2.2 Write tests covering the new behavior — `compiler/tests/thir/exhaustiveness.test.tml`
  (positive: enums/Maybe/Outcome/guards/nested/or/bool/payload) +
  `lib/core/tests/errors/exhaustiveness_errors.error.tml` (5 `@expect-error T087`).
- [x] 2.3 Run tests and confirm they pass — both suites compile+run; probe gate
  green; sweep of ~4600 files clean.
