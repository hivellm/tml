# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Cycle 2 question: does duplicated layout logic produce observable disagreement on compilation paths currently in use? Independently propose smallest discriminating experiment, with supported control, within one hour on owner's Windows PC. Answer at most 10000 characters. Label claims fact with source, hypothesis, or recommendation. Supply position, minimal cases or source sketches, measured observables, same-machine/same-compiler baseline, decision thresholds, predicted outcome per case, and evidence that would change your position. Compare computed layout, emitted layout and runtime field behavior where feasible; generator agreement alone is not correctness. Distinguish local/imported AST reconstruction checks from genuine AST/MIR comparisons. Do not assume print, size_of, pointer arithmetic, flags or generator-forcing options work without verification. Specify verification B must perform. Owner approved bounded layout experiment, not architecture migration. Updated owner-cycle constraints supersede historical dossier: v0.3.92 routes declared/imported packed and narrowed repr types to AST; historical H1 is no longer valid as written, and imported packed support was repaired. Use tml test <file> or tml build --stage=parser:cpp; default build/run parser path is broken. Explicitly type integer literals across calls, tuples, constructors, fields and closures. Repeat each case three times before interpretation. Actual generator must be verified per case. Shared build tree has pending repairs; record commit and whether uncommitted compiler changes were built. Compilation failure unrelated to layout is not layout mismatch. No architecture decision, broad suite or repair campaign. Scratch only .sandbox/; no repository copies/worktrees/destructive git, compiler builds only scripts\build.bat, compiler-tml frozen, never read .env. Other voices' proposals and B's later analysis withheld until critique.

---

# Attachment: docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md

# 07 — Which code generator is active, and who owns struct layout

**Question this file answers:** before deciding how to consolidate the
compiler (decision D1 of the July 2026 review), which parts are in use today,
and where does the compiler decide how a struct is laid out in memory? The same
pass looked at the features the premise discussion keeps referring to:
contracts, restrictions, identity, classes and decorators.

**Short answer.** The compiler has two code generators and picks one per file.
A file that imports a library module with code in it, declares anything
generic, or declares a destructor goes to the older generator, the one the
project's documents call legacy. The newer pipeline compiles what is left. The
layout of a struct is recorded once by the type checker and then worked out
again in at least four other places, which find each other through the
struct's name as text. Contracts exist in part and are not advertised. Two
features the specification describes exist only as reserved words.

**How this was done.** A read-only inspection on 2026-12-05, 04:18 to 04:40,
requested by the council judge (`llm-council/active_judge/queue/011-claude.md`; the
reply is `011-reply.md` in the same folder). Nothing was built or run. Labels:
**CODE** (read in the source by the reviewer), **AGENT** (reported by a reading
agent and not re-read), **GIT**, **INFERRED**, and **HYPOTHESIS** (a prediction
nobody has run). Line numbers are those of the working tree at `95994ff3` with
the uncommitted decorator work present; where a cited line belongs to that
uncommitted work, the text says so.

---

## G-110 — The compiler picks a code generator per file, and the "legacy" one gets every file that uses the library

This extends file 02, G-020, which read the same rule earlier in this review
and counted its effect: of 2,007 test files, 1,989 contain `use test` and 10
contain no `use` line at all, so at least 99.5% of the test files take the AST
generator. What is added here: who calls the rule, why destructors are routed,
and what the other pipeline is left with.

**Evidence.**
- CODE: `build`, `run` and `test` all go through `provide_codegen_unit`
  (`compiler/src/query/query_core.cpp:775`). Its callers are
  `compiler/src/cli/builder/build.cpp:1238`,
  `compiler/src/cli/builder/builder_run.cpp:175`,
  `compiler/src/testing/testing_compile.cpp:646` and
  `compiler/src/testing/testing_compile_parallel.cpp:305`. Only
  `tml build --legacy` goes elsewhere (`compiler/src/cli/dispatcher.cpp:644-647`).
- CODE: the choice is at `query_core.cpp:1008-1009`. The MIR pipeline runs when
  the backend is Cranelift, or when the file has no imported module that needs
  code and no "local generics". In every other case the AST generator
  `LLVMIRGen` runs (`:1117-1121`).
- CODE: "an imported module that needs code" means any module in the file's
  registry with a public function body, an extern function, an impl method
  body, a public class method or a public constant (`query_core.cpp:803-811`;
  `compiler/src/types/env_module_load_decls.cpp:1078-1151`).
- CODE: "local generics" is also set by any `impl Drop`
  (`query_core.cpp:947-961`). The comment there gives the reason: "the MIR path
  has no move tracking — a droppable local double-drops on `let b = a`, drops a
  returned local before the caller reads it, and double-drops struct-captured
  values (BuildContext::mark_moved has zero call sites). Route any module that
  implements Drop to the AST path".
- AGENT: the same flag is set by a union, by a generic struct, enum, impl or
  function, by four kinds of `@derive`, and by any signature or `let`
  annotation naming one of about twenty library generic types such as `Maybe`,
  `Outcome`, `Arc`, `Mutex` and `Vec` (`query_core.cpp:815-1003`). The AST
  branch calls none of the HIR, THIR or MIR stages.
- CODE: both test files read for this inspection begin with `use test`, and
  `lib/test/src` has 129 `pub func` lines in 11 files. The pre-compiled library
  that test runs rely on is wired into the AST branch only
  (`query_core.cpp:1110-1115`).

**Impact.** INFERRED from the rule and from the count in G-020: the test suite
and every program that uses the standard library are compiled by the AST
generator. The MIR pipeline, whose builder the project rules call the "single
path" (`AGENTS.override.md`, T5), compiles only files with no library import,
no generic and no destructor. Any choice between the two (D1) should start
from this. It also means that a test that passes says nothing about the
generator it did not go through.

**Confidence.** High for the rule as written in the code. The count in G-020
is made from `use` lines; no run recorded which generator each file actually
received, and it was not checked whether a file's registry can hold a library
module the file did not import.

---

## G-111 — Struct layout has one origin and at least four reconstructions, joined by name

**Evidence.** One struct followed from declaration to destruction:
`type DroppableResource { id: I32, counter_ptr: *Unit }` with `impl Drop`, in
`compiler/tests/compiler/memory/drop.test.tml:8-19` (AST generator, by G-110).

| Step | What is consulted | Where |
|---|---|---|
| Identity after type checking | `TypeEnv::structs_`, keyed by the name string. AGENT: no numeric id; imported structs are found by scanning all modules for the bare name | `compiler/src/types/env_definitions.cpp:27` |
| Layout, struct declared in the file | `struct_types_` and `struct_fields_`, built again from the parser's declaration; `@packed` and `@simd` are read from the decorator names | `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:50-116` |
| Layout, imported struct | a second emission built from the checker's definition; always an ordinary struct type, with no packed or simd branch | `compiler/src/codegen/llvm/core/llvm_types.cpp:677-721` |
| Sizes | `compute_llvm_type_byte_size`, a hand-written calculator over type strings: alignment 1 for `i1`, 4 for `i32` and `float`, 8 for everything else; no packed case | `compiler/src/codegen/llvm/core/llvm_types.cpp:1059-1131` |
| Allocation | AGENT: an `alloca` of the type named by the last segment of the path | `compiler/src/codegen/llvm/expr/llvm_struct_expr.cpp:209,659,696` |
| Field access | the type's text with the `%struct.` prefix cut off, then `get_field_index`; an unknown field returns index 0, and two struct names (`Point`, `Rectangle`) are hardcoded as a fallback | `compiler/src/codegen/llvm/expr/struct_field.cpp:33-71,910-913` |
| Destruction | `type_implements(name, "Drop")` by name; for a generic type, a search of library source text for `"Drop for " + base + "["`; then the field table | `compiler/src/codegen/llvm/core/drop.cpp:217-267` |

- CODE: the MIR pipeline keeps a separate layout. Its struct definition has a
  name, type parameters and fields, and no flag for packed or repr
  (`compiler/include/mir/mir.hpp:907-911`). Its emitter always writes an
  ordinary struct type (`compiler/src/codegen/mir_codegen.cpp:1707-1733`).
- CODE / GIT: the uncommitted decorator work teaches `@packed` to generic
  structs (`llvm_struct_decl.cpp:234-251`) and the `@repr` tag width to enums
  (`compiler/src/codegen/llvm/decl/enum.cpp`,
  `compiler/src/codegen/llvm/core/drop.cpp:1140-1158`). All of it is in the AST
  generator. No file under `compiler/src/mir`, `compiler/src/query`,
  `compiler/src/types` or `compiler/src/parser` is modified.
- AGENT: further places that compute or assume a layout were seen and not
  read: the `size_of` intrinsic, `derive/reflect.cpp`, and C runtime structs
  documented as mirroring TML types (`compiler/runtime/net/poll.c:28`).

**HYPOTHESIS, never run.**
- H1: a file with no library import and a `@packed` struct is laid out
  unpacked, because it is compiled by the MIR pipeline.
- H2: an imported `@packed` struct that is first reached through the second
  emission site is emitted unpacked.

**Impact.** Every rule that changes a layout has to be taught to each of these
places separately, and nothing makes them agree. The uncommitted work is the
current example: it changes one generator and leaves the other as it was. This
is the concrete content of the July review's D1 ("semantic-spine
consolidation").

**Confidence.** High for each place read. The list is not complete.

---

## G-112 — Contracts are partly implemented, and nothing says so

**Evidence.**
- CODE: `pre:` and `post(result):` clauses are read by the parser as
  contextual keywords (`compiler/src/parser/parser_decl.cpp:370-417`).
- CODE: each clause is type-checked and must be `Bool`
  (`compiler/src/types/checker/core.cpp:1189-1215`).
- CODE: a pre-condition is enforced at run time: the function starts with a
  branch that panics with "contract violation: pre-condition failed in
  '<name>'" (`compiler/src/codegen/llvm/decl/func.cpp:868-883`; committed
  code, not part of the uncommitted work).
- CODE: only pre-conditions emit code. The identifier `contracts` occurs once
  in code generation, in `gen_func_decl`, and nowhere under `compiler/src/mir`,
  `compiler/src/thir` or `compiler/src/hir`.
- CODE: one test file exists,
  `compiler/tests/compiler/contracts/pre_condition.test.tml`, with four
  passing cases. No `.tml` file in the repository has a line that starts with
  a `post` clause.
- CODE: the specification's table of built-in decorators lists `@pre`, `@post`
  and `@invariant` (`docs/specs/25-DECORATORS.md:316-318`), which is not the
  syntax that was implemented. AGENT: no code acts on those decorator names.
- GIT: the README section "Formal Contracts" was removed on 2025-12-31
  (file 03, G-040). Today's README does not mention contracts.

**Impact.** A post-condition documents a guarantee that nothing checks. A
pre-condition on an impl method, on a generic function or in a file compiled
by the MIR pipeline has no enforcement that this inspection could find
(INFERRED from where the identifier occurs; not run). The feature closest to
the original premise is the one the project does not claim.

**Confidence.** High for what `gen_func_decl` does. Medium for the reading
that nothing else enforces a clause.

---

## G-113 — Two specified features exist only as reserved words

**Evidence.**
- CODE: `README.md:10` says "all language features, standard library, and
  tooling are fully implemented and test-covered".
- CODE: `docs/specs/25-DECORATORS.md` is titled "TML v1.0 — Decorators" and
  opens with "TML provides native support for user-defined decorators as
  first-class language constructs" (`:3`). Section 2 gives the syntax
  `decorator <name> { func apply(target: DecoratorTarget) -> DecoratorResult }`
  (`:14-60`); section 6 specifies quote and splice (`:183-245`). A search of
  the file for "not yet", "planned", "unimplemented" and "reserved" finds no
  marker on either section.
- CODE: the token kinds `KwDecorator` and `KwQuote` occur in the lexer's
  keyword table (`compiler/src/lexer/lexer_core.cpp:53,111`), the token header
  and the token printer, and nowhere else in the compiler. The function that
  dispatches declarations has no case for them and ends in the error "Expected
  declaration" (`compiler/src/parser/parser_decl.cpp:281-286`).
- CODE: the decorator name `"simd"` is compared in three places, all for type
  declarations (`compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:91`,
  `compiler/src/types/checker/decl_struct.cpp:131`,
  `compiler/src/types/env_module_load_decls.cpp:277`). The specification's row
  "`@simd` | Func | Enable SIMD vector operations on arrays"
  (`docs/specs/25-DECORATORS.md:306`) has no counterpart. AGENT: `@simd` on a
  type is implemented end to end and used by the SIMD modules of `lib/core`.
- AGENT: built-in decorators that the compiler does act on include `@packed`,
  `@repr`, `@flags`, `@inline`, `@derive`, `@test`, `@should_panic`, `@bench`,
  `@extern`, `@link` and `@no_mangle`. No code was found acting on `@stable`,
  `@unstable`, `@deprecated`, `@must_use`, `@when`, `@allow`, `@deny` or
  `@doc`.

**Impact.** Code written exactly as the specification shows does not compile.
The project tells its agents to treat the documentation as the source of truth
before writing TML (`AGENTS.override.md`, T3), so this is a direct cost, not a
matter of presentation.

**Confidence.** High for `decorator` and `quote`: the evidence is the dispatch
code and a complete search for the two token kinds, not the absence of a word.
Medium for the list of decorators nothing acts on (AGENT, by search).

---

## G-114 — `lowlevel` changes how `&` is typed and restricts nothing in the checker

**Evidence.**
- CODE: the checker sets a flag while it is inside a `lowlevel` block
  (`compiler/src/types/checker/expr_special.cpp:149-166`). The flag is read in
  one place, where `&` and `&mut` produce raw pointers instead of references
  (`compiler/src/types/checker/expr_ops.cpp:233-253`).
- CODE: the per-function flags `is_lowlevel` and `is_unsafe` are read by code
  generation (`compiler/src/codegen/llvm/core/runtime_modules.cpp:182`,
  `compiler/src/codegen/llvm/expr/call_user.cpp:830`), the module loader, the
  serializers, the formatter and the documentation tool. Neither is read under
  `compiler/src/types/checker` or `compiler/src/borrow`.
- AGENT: no effect, capability or purity mechanism was found.

**Impact.** Nothing was found that refuses a call to a `lowlevel` function
from ordinary code. The keyword marks code for the reader and adjusts typing;
it is not a boundary the compiler enforces.

**Confidence.** Medium. This is an absence established by searching three
identifiers; a check written under another name would have been missed.

---

## G-115 — Classes are used by two areas of the library and by their own tests

**Evidence.**
- CODE: class declarations in the library are in `lib/std/src/exception.tml`
  (15, an exception hierarchy using `extends`, `virtual` and `override`) and
  `lib/std/src/oop/object.tml` (2). There is none in `lib/core/src` or
  `lib/test/src`.
- CODE: imports of `std::exception`, `std::oop`, `std::object` or
  `std::interfaces` appear only in those modules themselves and in four test
  files under `lib/std/tests`.
- AGENT: `lib/std/src/oop/interfaces.tml` declares 14 generic interfaces. On
  the compiler side the feature has its own parser file
  (`compiler/src/parser/parser_oop.cpp`), checker file
  (`compiler/src/types/checker/core_oop.cpp`) and code generation files
  (`compiler/src/codegen/llvm/core/class_codegen*.cpp`).

**Impact.** This shows where classes are used, not whether they are needed.
For the July review's D2 (freeze classes behind a gate, or rewrite them on top
of behaviors) it means the library's own dependence on classes is small and
contained. The size of the compiler's side was not measured, and nothing is
known here about programs outside the repository.

**Confidence.** High for the library.

---

## Corrections this inspection forced elsewhere

- File 03, G-040: "never built" was wrong for contracts.
- File 03, G-042 and G-044: titles narrowed to what their evidence supports.
- File 04, G-062: of the two old MIR builders, one is not compiled, and the
  other is compiled and used only by unit tests that nothing builds.
- File 04, G-064: automated test runs existed until 2026-03-30.

## Not checked

- Which generator each suite file actually receives when run (file 02, G-020,
  counts by `use` lines; nothing was executed to confirm it).
- Whether a file's registry can hold a library module it did not import.
- H1 and H2, and whether a `Bool` field gets the same machine type at both
  emission sites.
- Class dispatch and class destruction; classes in the MIR pipeline.
- Whether an unknown decorator name is rejected.
- The four counter-records of file 03, G-043, taken from the July review
  (L-040, L-108, L-120, L-145), and the classification of the 36 known-failure
  entries.
- Linux and macOS.

## Smallest next step

A layout probe: three small files in `.sandbox/` (H1, H2 and a struct with a
`Bool` field), compiled with the existing compiler, comparing `size_of`. It
needs no compiler change and can be undone by deleting the files. It would
show whether the uncommitted `@packed` work is complete, and it would give the
D1 decision observations instead of arguments. It has not been authorized; the
one cost not yet known is whether a file with no import can print a value.
