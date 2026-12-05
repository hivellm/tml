# 03 — The premise, then and now

**Findings:** G-040..G-046 · **Method:** repository history (`git log -S`, `git show`), the project's own papers and reviews, and direct checks of the lexer. Every finding says what was verified directly for this review and what is taken from an earlier document.

**Corrected on 2026-12-05** after a read-only code inspection requested by the council judge (`llm-council/active_judge/queue/011-reply.md`; findings in file 07). The first version of this file said the three dropped pillars were "never built", on the strength of a keyword search of the lexer. That was wrong for contracts. The title of G-042 was also wider than its own evidence. Corrections are marked in place.

## Summary

TML started on 2025-12-21 as "a programming language designed specifically for Large Language Models", resting on five pillars. The README sections for three of those pillars were removed ten days later. Of the three, contracts exist in today's compiler in a partial form that the README does not mention; no stable-ID, effect or capability mechanism was found. What the project kept from the original premise is the syntax. What it added instead is breadth (a very large standard library and toolset) and a Rust-class performance goal.

The thesis that the syntax makes LLMs write better code has never been measured. The project's own usage data points somewhere else: the thing an LLM does most while writing TML is run tests, and that is also the slowest thing the toolchain does.

---

### G-040 — Three of the five founding pillars were dropped with no recorded decision

**Impact:** Very High · **Confidence:** High (verified directly)

- The first commit's README (`git show 2d699585:README.md`, 2025-12-21) states: "TML is a programming language designed specifically for Large Language Models (LLMs). It eliminates parsing ambiguities, provides stable IDs for refactoring, and uses formal contracts to make code generation and analysis deterministic." It has full sections for **Stable IDs** (`func calculate@a1b2c3d4`), **Effects & Capabilities** (`caps: [...]`, `effects: [...]`) and **Formal Contracts** (`pre:` / `post(result):`), next to **LL(1) parsing** and **No macros**.
- The sections "Formal Contracts" and "Effects & Capabilities" leave the README in commit `80c1d206` (2025-12-31), whose subject is "feat: Implement Phase 11 (Linter) and Phase 12 (Benchmarks/Coverage)" (`git log -S"Formal Contracts" -- README.md`, and the same for the other heading). The removal rode along with an unrelated feature commit. Mentions of stable IDs change in the same commit and again in `afb6fd9c` and `86739be5` (February 2026); the current README has no mention of stable IDs, capabilities, effects or contracts.
- "designed specifically for Large Language Models" leaves in commit `afb6fd9c` (2026-02-11), the same commit that introduces "batteries-included ... built for the AI era".
- No ADR in `docs/adr/` and no record in `.rulebook/decisions/` covers the removal (none found; an earlier audit reports the same).
- **Corrected on 2026-12-05: what today's compiler has.** The first version of this finding searched `compiler/src/lexer` for `effects`, `caps`, `pre`, `post`, `requires`, `ensures`, `contract` and `invariant`, found nothing, and concluded that the three pillars were never built. The search result stands. The conclusion did not follow: a feature can exist without a reserved word.
  - **Contracts exist in part.** `pre:` and `post(result):` are contextual keywords handled by the parser (`compiler/src/parser/parser_decl.cpp:370-417`). Both are type-checked as `Bool` (`compiler/src/types/checker/core.cpp:1189-1215`). A pre-condition is enforced at run time by a panic (`compiler/src/codegen/llvm/decl/func.cpp:868-883`). A post-condition emits no code. The enforcement is in one function of one of the two code generators (`gen_func_decl`); the identifier `contracts` does not occur anywhere else in code generation, nor under `compiler/src/mir`, `thir` or `hir`. One test file covers passing cases (`compiler/tests/compiler/contracts/pre_condition.test.tml`); no test covers a violated pre-condition or any post-condition. Details in file 07, G-112.
  - **Capabilities and effects:** the first commit's lexer had a `caps` keyword (`packages/compiler/src/lexer/lexer.cpp:54` at `2d699585`); it left the code the next day (`81e9c7f4`). No effect, capability or purity mechanism was found in today's checker (file 07, G-114).
  - **Stable IDs:** none found. In the one struct traced end to end, identity is the name string (file 07, G-111).

**Why it matters:** the three pillars that left the README are the ones a tool can check mechanically. Contracts are a machine-checkable definition of "correct". Effects and capabilities are a machine-checkable boundary on what code may do. Stable IDs let a tool refer to a definition without re-reading names. Together they are what would let the toolchain act as a source of truth for a model. The two pillars that stayed in the README (LL(1), no macros) only make text easier to parse. The one pillar that was partly built is not claimed anywhere, while features that were not built are claimed (G-043).

---

### G-041 — The central thesis has never been measured

**Impact:** Very High · **Confidence:** High (verified directly)

- `docs/papers/tml-language/13-future-work.md:63`: "The central thesis of this paper — that keyword-based, LL(1) syntax improves LLM code generation accuracy — is supported by design reasoning and informal testing but lacks formal experimental validation."
- `docs/papers/tml-language/10-llm-optimization.md:224`: the design "is based on hypotheses about LLM behavior that are supported by informal testing but not yet formally validated."
- Same file, line 228: "A language designed for LLMs may paradoxically perform worse simply because LLMs have less training data for it."
- The README still states the result as a fact (§6: "LLMs generate TML code with significantly fewer syntax errors").
- The only multi-model input in the repository (`docs/analysis/llm-reports/`, 2025-12-21) is five models giving opinions on the specification. No model was asked to write TML and scored.
- Token-efficiency claims in the papers use "a BPE tokenizer approximation"; no count with a real tokenizer exists in the repository (reported by the audit; not re-checked).

**Why it matters:** every syntax decision, including the ones that cost something (G-042), is justified by a result nobody has produced. An experiment is possible now: the same tasks, several model families, scored by the compiler. Its cost has not been estimated, and comparing TML as a whole against Rust would not isolate any single design choice.

---

### G-042 — The synonym renames remove no ambiguity and add a permanent translation step

**Impact:** Medium-High · **Confidence:** Medium-High (earlier review; evidence spot-checked)

Title narrowed on 2026-12-05. It used to say "the vocabulary rename", which contradicted the second bullet below: `[T]` and `do(x)` do remove ambiguity. The finding is about the synonym renames only.

- Origin: `docs/analysis/llm-reports/01-SYNTAX-REDESIGN-PROPOSAL.md` (2025-12-21), "Complete Departure from Rust", with the goals "Distinctly TML — Not 'Rust with different syntax'" and "LLM-Optimized — Verbose, explicit, natural-language-like". It introduced `Maybe`/`Just`/`Nothing`, `Outcome`, `behavior`, `Heap`/`Shared`/`Sync`, `lowlevel`, `duplicate`.
- `docs/analysis/language-deep-review/08-design-coherence.md:154` separates two kinds of rename. `[T]` for generics and `do(x)` for closures remove real grammar ambiguity. The rest are synonyms for `Option`, `Result`, `trait`, `clone`, `Box`, `Rc`, `Arc`, and "every model is overwhelmingly pretrained on Rust's vocabulary".
- The cost is visible in the project's own rules: `AGENTS.override.md` section T3 carries a permanent "Rust → TML quick reference" table and states that "guessing at API shapes is the #1 source of wasted iterations".
- An outside AI agent writing TML used `match` instead of `when` (`.rulebook/archive/2026-04-15-phase0o_match-keyword-diagnostic/proposal.md`); the lexer accepts `unsafe` as an alias of `lowlevel`.
- Decision D4 of the July review ("keep the ambiguity-driven renames; decide soon on the cosmetic ones") was never answered (`docs/analysis/language-deep-review/09-consolidated-priorities.md:97`).

**Why it matters:** this is the one place where the "LLM-first" premise, as implemented, plausibly works against LLMs. Testing it needs the same grammar with two vocabularies; comparing whole languages cannot isolate vocabulary.

---

### G-043 — The front-door claims are not supported by the record

**Impact:** High · **Confidence:** High for the listed items (each has a cited counter-record; the README lines were read directly, the counter-records are earlier documents)

| README claim | Counter-record |
|---|---|
| "100% functional (beta) — all language features, standard library, and tooling are fully implemented and test-covered" (line 10) | `scripts/known-failures.txt` lists 36 failing entries; the next paragraph of the README itself describes foundational memory-model and codegen problems. Verified in code on 2026-12-05: two features the specification describes, user-defined `decorator` declarations and `quote`, have a keyword and no parser support (file 07, G-113) |
| "strictly LL(1)" (§6) | `language-deep-review/03-frontend-grammar.md` L-040: two-token lookahead and backtracking in the parser |
| "`loop` (unified) — One keyword" | the lexer has `loop`, `while` and `for`; `loop i in 0 to n` is a parse error (L-140) |
| "Rust-parity performance" (line 8) | `docs/analysis/benchmark/01-executive-summary.md`: struct code 4–15× slower, cold compile 25–31× slower; the 1.06× figure is one hand-tuned loop (L-145) |
| "same incremental compilation architecture as `rustc`" | 1 of 9 query kinds persists across runs (L-120) |
| "183K req/s" HTTP | `docs/ROADMAP.md` has an open item "HTTP performance regression investigation (183K → 8K)" |
| "Multi-threaded work-stealing executor" | single-threaded polling executor (L-108) |

**Why it matters:** in a project whose audience is models that treat documentation as ground truth, an unflagged aspirational claim is worse than a missing one. The July review said this (L-148); the README was not changed afterwards.

---

### G-044 — The project's own usage data points at the feedback loop

**Impact:** High · **Confidence:** Medium (one model family, one developer, observational; numbers verified in the paper)

Title softened on 2026-12-05: it used to say the data "says the feedback loop is the product", which is more than one month of one developer's tool calls can show. The 37 seconds below is the paper's April figure, not a current measurement; file 01 has the current ones.

- `docs/papers/llm-ir-debugging/sections/05-results.md`: of 3,251 tool calls over 30 days, `test` is 52.7% and takes about 37 seconds per call (lines 13, 243). The paper calls test latency "the primary development bottleneck" (line 245).
- Same paper, `06-discussion.md:9`: the model prefers `test` over `check` even though `check` is ten times faster, "for *definitive* feedback (test passes or fails) over *partial* feedback".
- Same paper, line 245: "A projected in-process JIT execution mode would reduce test latency from 37 seconds to approximately 2 seconds". This is a projection. Nothing was built or measured.

**Why it matters:** a model writes TML by trial against the toolchain. How fast and how precisely the toolchain answers decides how well the model works. This connects the premise to the test-speed question of files 01 and 02: test speed is not a tooling detail, it is the part of the "LLM-first" idea that the data supports.

---

### G-045 — The premise shifted from "for LLMs" to "batteries included", and scope grew ahead of the foundation

**Impact:** High · **Confidence:** High for the dates; the judgment is from earlier reviews

- 2026-01-13: a second, C#-style object model is added (commit `281efea0`). 2026-02-11: the README is rewritten around "batteries-included".
- 2026-04: self-hosting goes from a 24–30 month estimate (`docs/analysis/compiler-selfhosting/`, 2026-04-05) to tasks archived as complete within nine days.
- 2026-07-15: the stabilization pivot. `docs/analysis/tml-table-analysis/04-self-hosting-and-strategy.md` F-014: the roadmap "dramatically exceeds foundation readiness". A real application written in TML (UzDB) was abandoned and rewritten in Rust (`tml-table-analysis/01-context-uzdb-failure.md`).
- Today the rulebook holds 48 pending tasks. Fourteen belong to the stabilization line; the rest are new features, including database drivers, CUDA, model loading, LoRA fine-tuning, a package manager and a second backend (`rulebook_task list`, 2026-12-05).

**Why it matters:** breadth was built on a memory model and a code generator that could not yet carry it, and each new library enlarged the surface that every later fix has to keep working.

---

### G-046 — What the owner wrote in December 2026 matches the dropped pillars, not the current language

**Impact:** High (direction) · **Confidence:** Medium (this is the reviewer's reading, not a measurement, and it is not evidence of what the owner wants for TML; only the owner can say that)

- The owner's current position, recorded on 2026-12-03 in another of his projects, is that models program by sampling common practice, that a fixed toolchain should be the source of truth, and that no existing language is unambiguous and made for the learner instead of for humans. He asks what kind of feedback a toolchain should give a model: a score, a counterexample, the location of the error, the cost.
- Against that position: contracts, effects and stable IDs (G-040) are the features that give a toolchain something true to say beyond "it parses". TML's README dropped all three and kept the syntax; in the compiler only contracts exist, in part.
- The request that opened this review asks for tests to run without the build-and-link step. That is the same idea from the other side: the toolchain should answer fast.

**Why it matters:** the direction the owner is now describing is closer to the first README than to the current one. Whether to return to it is the owner's decision; see the execution plan.
