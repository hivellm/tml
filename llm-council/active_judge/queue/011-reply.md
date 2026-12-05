# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exercise the AST generator, and MIR serves import-free, generic-free, Drop-free files.

FACT (build inputs). `compiler/CMakeLists.txt` lists sources explicitly. `tml_mir` (`:667-685`) compiles the AST-to-MIR `MirBuilder` (`src/mir/mir_builder.cpp`, `src/mir/builder/*.cpp`) and `ThirMirBuilder`; `src/mir/hir_mir_builder.cpp` is on disk and in no CMake list. `MirBuilder` is referenced only by its own files and 27 files under `compiler/tests`. `scripts\build.bat:20-35` defaults: LLVM on, Cranelift off, JIT off, C++ tests off; CI mode adds `-DTML_USE_LLVM_BACKEND=OFF` (`:309-313`).

## 2. One aggregate-layout trace

Case: `compiler/tests/compiler/memory/drop.test.tml:8-19`, `type DroppableResource { id: I32, counter_ptr: *Unit }` with `impl Drop`, so the AST generator.

| Step | Authority | Shared or rebuilt | Where |
|---|---|---|---|
| Identity | `TypeEnv::structs_`, keyed by name string; no numeric id (agent) | origin | `S/types/env_definitions.cpp:27` |
| Layout | `struct_types_`, `struct_fields_` rebuilt from the parser `StructDecl`; `@packed`, `@simd` read by decorator name | rebuilt | `L/decl/llvm_struct_decl.cpp:50-116` |
| Layout, imported | second emission from the checker `StructDef`: always `type { … }`, no packed or simd branch | rebuilt again | `L/core/llvm_types.cpp:677-721` |
| Sizes | `compute_llvm_type_byte_size`: hand calculator, alignment 1, 4 or 8 by type string, no packed case | separate | `llvm_types.cpp:1059-1131` |
| Allocation | `alloca %struct.X` from the path's last segment (agent) | by string | `L/expr/llvm_struct_expr.cpp:209,659,696` |
| Field access | strips `%struct.`, then `get_field_index`; unknown field returns 0; hardcoded `Point` fallback | same table, by string | `L/expr/struct_field.cpp:33-71,910-913` |
| Destruction | `env_.type_implements(name, "Drop")`; generic types fall back to a text search of library source for `"Drop for " + base + "["`; then `struct_fields_` | mixed, by name | `L/core/drop.cpp:217-267` |

FACT. The MIR generator keeps its own layout: `mir::StructDef` has name, type parameters and fields only (`compiler/include/mir/mir.hpp:907-911`); `MirCodegen::emit_struct_def` always emits `type { … }` (`S/codegen/mir_codegen.cpp:1707-1733`). The uncommitted decorator work adds `@packed` for generic structs (`llvm_struct_decl.cpp:234-251`) and `@repr` tag widths to the AST generator only; nothing under `S/mir` is modified.

HYPOTHESIS (not run). H1: an import-free file with a `@packed` struct gets the unpacked layout from the MIR generator. H2: an imported `@packed` struct first reached through the second emission site is emitted unpacked.

For D1: one origin, at least four rebuilds, joined by name strings. F's duplication concern holds for layout; the generator ADR-005 calls legacy is the one the suite exercises.

## 3. Remaining inspections

README. `README.md:10`: "all language features, standard library, and tooling are fully implemented and test-covered". `DEC:3` says TML "provides native support for user-defined decorators" (`:14-60`; quote/splice `:183-245`). FACT: `KwDecorator` and `KwQuote` occur only in the lexer and its header (`S/lexer/lexer_core.cpp:53,111`, `S/lexer/token.cpp:86,184`); `parse_decl` has no case for them and ends in `"Expected declaration"` (`S/parser/parser_decl.cpp:281-286`). The claim is false for these two specified features, by dispatch code rather than a missing keyword.

Assertion. FACT: `pre:` and `post(r):` clauses are parsed (`parser_decl.cpp:370-417`) and type-checked as Bool (`S/types/checker/core.cpp:1189-1215`); `pre` is enforced by a run-time panic (`L/decl/func.cpp:868-883`, committed). Limits: only `is_pre` emits code, only in `gen_func_decl`; `contracts` occurs nowhere else in codegen nor under `S/mir`, `S/thir`, `S/hir`; the one test file has passing cases only (`compiler/tests/compiler/contracts/pre_condition.test.tml`); no `.tml` line in the repository starts with a `post` clause. The spec lists `@pre`, `@post`, `@invariant` decorators instead (`DEC:316-318`).

Restriction. FACT: `in_lowlevel_` only turns `&` and `&mut` into raw-pointer types (`S/types/checker/expr_ops.cpp:233-253`); `is_lowlevel` and `is_unsafe` are read nowhere under `S/types/checker` or `S/borrow`. I found no site rejecting a call made outside `lowlevel`, and no effect or capability mechanism (agent).

Identity. FACT: the trace found name strings only, with a bare-name scan across modules as fallback (agent, `S/types/env_lookups.cpp:37`).

Classes. FACT: library classes are declared in `lib/std/src/exception.tml` (15, with `extends`, `virtual`, `override`) and `lib/std/src/oop/object.tml` (2); `use` of these modules appears only in the class modules and four test files under `lib/std/tests`. That locates use, not need.

Decorators. FACT: `"simd"` is compared in three places, all on type declarations (`llvm_struct_decl.cpp:91` and two checker and loader sites); the spec row `@simd | Func` (`DEC:306`) has no consumer. `@simd` on types works end to end; no dispatch was found for `@stable`, `@deprecated`, `@must_use`, `@allow`, `@deny` (agent).

## 4. Corrections

To my dossiers 03 and 04 (fixed after this request):
- G-040 "never built" is wrong for contracts.
- G-062 "two dead MIR builders still compiled": the HIR builder is not compiled; `MirBuilder` is, with unit-test references only.
- G-064 "no automated gate has ever run the TML suite" is wrong: until `d105a640` (2026-03-30) `.github/workflows/ci.yml` ran C++ tests and a `test-tml` job. Whether those runs passed is not in the repository.
- G-042's title overstates its body; G-044, G-063, G-070, G-072 give counts, not causes.

To the voices:
- Zero tags is not zero baseline: per-phase commits carry versions (`95994ff3 … (v0.3.90)`) and are bisectable. Which gate validated each is unknown.
- A and E's class restrictions lack a consumer reason; C and D fit the evidence.
- Gap in the consensus: an acceptance workload run only through the AST generator validates nothing on the MIR path. It must name the generator.

## 5. Next-cycle task and feasibility (no authorization implied)

RECOMMENDATION. Smallest task: a layout probe of H1, H2 and a Bool-field struct (C and E's case): three small files in `.sandbox/`, existing binaries, compare `size_of`, no compiler change. Reversible; it shows whether the uncommitted `@packed` work is complete and gives D1 observations. Uncertain: whether an import-free file can print a value.

Other work, by cost class:
- Generator census: needs a log line or dump option I did not look for; a rebuild would cost a build cycle.
- `post` enforcement and contracts on methods, generics, MIR: subsystem change.
- One shared layout table (D1): multi-week; touches both generators and the uncommitted work.
- Generation and vocabulary experiments: deferred; no verified cost.

## 6. Owner decisions, in recommended order

RECOMMENDATION.
1. Claim policy (reversible, hours). Reword `README.md:10`; mark `DEC` sections 2 and 6, the `@simd | Func` row and the contract-decorator rows as designed, not implemented.
2. Identity (owner-reserved). Nothing here changes the goal; evidence only limits claims.
3. Acceptance workload (owner-reserved). Name the bounded programs and suites that must pass before new features, and on which generator.
4. Automated gate (leaves the machine). CI ran tests until 2026-03-30; decide whether and where to restore one.
5. D1 (multi-week), after the probe: make the AST generator the reference and freeze MIR, or fund the MIR migration with shared layout and move facts.
6. Pillars. Contracts: finish (`post`, failing cases, methods) or label partial. Stable ids, effects: promise nothing until designed.
7. D2 classes: keep, unrestricted. D3: decision 1. D4 vocabulary: retain provisionally.
8. Uncommitted decorator work: preserve; finish or park it separately; it covers one generator.

## 7. Handoff context (Question A stays closed)

The parser repair is uncommitted. Open from reply 008: register `gtest_discover_tests(tml_manifest_tests)`; the full C++ test build (`--tests`) fails on unrelated files; gate 4 of reply 007 not run.

## 8. Omitted checks

Not done: the 36 known-failure entries; README counter-citations L-040, L-108, L-120, L-145; class dispatch and destruction; classes in MIR and HIR; the generator census; whether a registry can hold a library module without an explicit `use`; Bool field type at both emission sites. About 25 of 60 minutes used; the priority questions were answered.
