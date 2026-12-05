# phase0n — Enum-pattern codegen/HIR bugs (discovered during phase0d)

> Filed from **phase0d** (v0.3.89). While wiring `when` exhaustiveness, three
> pre-existing enum-pattern bugs surfaced in the HIR/codegen layers. None are
> exhaustiveness issues — phase0d's check is sound — these are lowering/codegen
> defects to investigate and fix.

## 1. Implementation
- [ ] 1.1 **Struct-variant patterns fail type-check (T022).** `when e { Branch { value } => ... }`
  on an enum with a struct-shaped variant fails: `bind_pattern`'s
  `StructPattern` case looks up a struct by the ENUM's name instead of the
  variant's payload shape. Fix pattern binding for enum struct-variants.
- [ ] 1.2 **Nullary enum variant as function argument → K001.** Passing a bare
  nullary variant (e.g. `f(Red)`) by value produces invalid LLVM IR — enum
  by-value argument-passing codegen bug. Fix and add a regression test.
- [ ] 1.3 **Verify/repro the reported bare-variant `when` miscompile.** phase0d
  reported `when c { Red=>1, Green=>2, Blue=>3 }` returning 1 for every color
  (bare idents lowered to wildcard bindings in `HirBuilder::lower_ident_pattern`).
  NOTE: this did NOT reproduce in the standard `return when c {...}` case
  (verified 3/3 correct at v0.3.89). Find the exact shape that triggers it (if
  any) — a when-as-statement, a specific enum layout, or a stale observation —
  and either fix the miscompile or close as not-a-bug with the evidence.
- [ ] 1.4 **`if let` payload binding truncates (found in phase0f, v0.3.92).**
  `gen_if_let` in `compiler/src/codegen/llvm/control/if.cpp` loads the payload
  as i64 and truncates it to i32 for every enum, and looks the variant up by
  its bare name across all enums. Bind the payload with its real type and
  resolve the variant through the enum of the scrutinee.
- [ ] 1.5 **Bare variant inside a tuple pattern (found in phase0f, v0.3.92).**
  In `when (a, b) { (Green, Green) => ... }` the checker and the MIR path treat
  `Green` as a binding (T008, duplicate binding), while the AST generator
  compares it as a variant. One meaning in every stage; probably the same
  root as 1.3.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior (struct-variant match, nullary
  arg-pass, bare-variant dispatch)
- [ ] 2.3 Run tests and confirm they pass
