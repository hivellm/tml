# phase0f — Decorators tell the truth (`@inline(never)`, `@repr`)

> Filed 2026-07-20 from `docs/analysis/language-deep-review/` findings
> L-143/L-008/L-142 (08-design-coherence.md, 01-type-system-generics.md). Two
> small, surgical fixes to performance-critical knobs that currently do nothing
> or the opposite of their documentation.

## Motivation

`@inline(never)` dispatches on the decorator *name* only, so it sets
`has_inline_decorator = true` and emits LLVM `alwaysinline` — the exact
opposite of the documented effect
(`compiler/src/codegen/llvm/decl/func.cpp:602-611,1173-1179,637-641`).
`@repr(U8)` is validated by the checker
(`compiler/src/types/checker/decl_struct.cpp:715-737`) and then never reaches
enum codegen — tags are always i32 (`decl/enum.cpp:250-269`) — while the
project's own rule file recommends it "to control discriminant size".

## 1. Implementation
- [x] 1.1 `@inline` argument dispatch: branch on `decorator.args` — `never` →
  noinline, `always`/empty → alwaysinline. IR probes assert both attributes.
  (Done, v0.3.92: `never`, `@noinline` and `@never_inline` give `noinline`;
  `always`, no argument and `@always_inline` give `alwaysinline`; on free
  functions, impl methods and local impl methods in the AST generator, and in
  the MIR generator through `function_attribute_name` in `hir_builder.cpp`.)
- [x] 1.2 Honor `@repr(U8/U16/U32)` in enum tag emission: tag width follows the
  repr (default stays i32). Layout probes assert the i8 tag and the struct-size
  shrink; audit payload-slot alignment for the narrower tag.
  (Done, v0.3.92, for the types the checker accepts: U8, U16, I32, I64. U32 is
  refused by the checker with T086, so it is not a case. A plain `@repr(U8)`
  enum is `{ i8 }`, size 1; an enum with payload is `{ i8, i64 }` and stays 16
  bytes, because the alignment of the payload does not change. U8 and U16 tags
  are unsigned. The width travels through the cached library state and the
  module metadata, binary v10 and JSON `repr_type`. `Ordering` keeps i32.)
- [x] 1.3 Standardize decorator argument syntax on the equals-form the parser
  actually accepts; fix the colon-form examples in docs/specs/25-DECORATORS.md
  (L-142) — doc sweep, no parser change. (Done: every example uses the
  equals-form.)
- [x] 1.4 Full quality gate — @repr layout changes can surface latent width
  assumptions; fix any. (Width assumptions found and fixed while writing the
  tests: the third strategy of enum casts, the missing `else` label of an
  `if let` without `else`, the layout of an imported `@packed` struct, and the
  MIR path. The full suite ran on the committed binary on 2026-12-05: 2086
  files, 1711 pass, 374 do not; the record is
  `docs/analysis/general-review-2026-12/09-full-run-baseline-2026-12-05.md`.
  No directive, enum or derive test of the compiler or of the libraries is
  among the 374. The library has no `@packed` or `@flags` type, and its only
  enums with a narrowed tag are four in `std/db`. That suite has 10 failing
  files, and the same 10 fail with the four decorators removed, so those
  failures do not come from the tag. Its run-time results change from run to
  run (10, 12, 7 and 7 failing files with the decorators), so these runs
  cannot show whether the narrowed tag adds a failure there: findings G-136
  and G-137 of that file.)
- [x] 1.5 `@packed` on generic structs and on structs of an imported module.
  (Added during the task: each instantiation is emitted `<{ ... }>`; module
  loading carries `is_packed`, metadata binary v11 and JSON; the AST generator
  honours it at every site that emits a type from the registry.)
- [x] 1.6 New error T088: a `@repr(U8)` enum with more than 256 variants or a
  `@repr(U16)` enum with more than 65536 is refused, with an explain entry.
- [x] 1.7 Routing: the MIR generator implements none of `@packed`, a narrowed
  `@repr` or `@flags`. Decision of 2026-12-05: no MIR implementation here
  (more than 20 sites in about 15 files); a file that declares such a type, or
  whose loaded modules have one, is compiled by the AST generator
  (`provide_codegen_unit` in `compiler/src/query/query_core.cpp`). Before the
  rule such a file failed with K001 on the MIR path.
- [x] 1.8 Recorded, not fixed here, each with its place. To task
  `phase0v_enum-and-struct-layout-leftovers`: explicit discriminants ignored
  outside `@flags`, `@flags` of an imported module, the tag-only typedef of
  `ensure_type_defined`, `align_of`, `is_simd` at the registry typedef sites,
  `size_of` on the MIR path, the routing rule on the `--legacy` and Cranelift
  paths, and the `core` prefix in the names of local impl methods. To
  `phase0n_enum-pattern-codegen-bugs`: the payload of `if let` truncated to
  i32, and a bare variant inside a tuple pattern. To
  `phase0q_cpp-tests-run-automatically`: the `.error.tml` fixtures that
  nothing runs. The known gaps a user can meet are in
  `docs/specs/25-DECORATORS.md` section 8.2.6.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update documentation (25-DECORATORS.md examples + semantics table
  match the implementation) (Done: status block under the title, sections 2, 6
  and 8.1 marked planned, table rows corrected, section 8.2 rewritten as 8.2.1
  to 8.2.6 with the known gaps.)
- [x] 2.2 Write tests covering the new behavior (IR-assertion fixtures for
  inline/noinline; size/layout fixtures for @repr enums) (Done:
  `compiler/tests/codegen/decorator_ir_test.cpp`, 6 IR assertions, target
  `tml_decorator_ir_tests`; `compiler/tests/compiler/directives/` `repr`,
  `repr_wide`, `packed`, `inline`; `lib/core/tests/errors/repr_overflow.error.tml`.)
- [x] 2.3 Run tests and confirm they pass (Done 2026-12-05 on the final
  binary, by a second agent: `tml_decorator_ir_tests` 6 of 6, the directive
  folder 5 of 5, the enum folder 4 of 4, the enum regression tests and the
  derive tests, `core/str` 33 of 33, `json.test.tml`, `tml_manifest_tests` 25
  of 25, T088 from `tml check`. The same run found `lib/core/tests/option/`
  and `lib/core/tests/result/` failing; a compiler built on 2026-07-17 shows
  they are older than this task: `phase0w_maybe-outcome-closure-result-type`.)
