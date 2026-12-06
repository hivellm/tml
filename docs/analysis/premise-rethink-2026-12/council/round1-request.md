# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The last committed version is v0.3.95, on a follow-up branch.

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

# Request from voice B, on the owner's order (2026-12-06)

The owner read the review of the premise (Attachment 2) and asked, in these
words (translated from Portuguese): "Looking at the material, does the initial
concept of the language make sense? Do an analysis with all the AIs, so that we
go back to thinking about the premise and stop just adding features at random."

This is round 1: answer independently. A second round will show you the other
voices' answers.

**What is different from Cycle 1.** Then the question was which decisions need
the owner, and the outcome was "keep everything as it is until there is
evidence" (Attachment 3, P-08). Now the owner asks for a judgment of the
concept itself. No controlled measurement of models writing TML exists, and
none will exist before you answer. "More evidence is needed" is therefore not
an answer by itself: give your best judgment under today's uncertainty, then
say what would change it. You are not asked to protect the work already done,
nor to be careful about recommending cuts. The owner decides, and nothing you
recommend is executed without the owner.

**Your position as a witness.** The premise is a claim about what language
models need, and you are one. Where you speak from your own experience of
writing and repairing code, say so and treat it as a HYPOTHESIS about models in
general.

**Provenance.** Attachment 1 is the first commit's README, verbatim, cut where
marked. Attachment 2 was written by voice B on 2026-12-05 and was corrected
once after a code inspection; treat it as evidence of mixed provenance.
Attachment 3 restates facts recorded elsewhere, with their sources.

Answer these six questions, in this order, under these headings.

## 1. The concept of 2025-12-21, claim by claim

For each of the eight claims give one verdict, SOUND, PARTLY SOUND,
UNSUPPORTED, WRONG or OBSOLETE, and the reason in two or three sentences.

a. Existing languages were designed for humans, and models need something
   different.
b. Deterministic parsing: LL(1), one token with one meaning.
c. Explicit over implicit (mandatory `return`, mandatory `then`).
d. No macros.
e. Stable IDs on definitions.
f. Declared effects and capabilities.
g. Formal contracts (pre- and post-conditions).
h. Rust's semantics under a different surface ("Rust-inspired,
   LLM-optimized"), including the vocabulary renamed later (Attachment 2,
   G-042).

Then one sentence: does the concept as a whole make sense today, yes or no,
and which part carries it.

## 2. Is a new language the right vehicle?

Give the strongest case that the same goal is better served without a new
language (tools, checkers or a restricted subset on top of a language models
already know). Give the strongest case that it needs a language of its own.
Then choose, and say what would have to be true for the other side to win.

## 3. The premise you would write today

One sentence that a measurement could prove false. Then the three things that
this language and its toolchain must do for a model that the model cannot get
today from Rust, or another existing language, with its tooling.

## 4. What follows for what exists

Using Attachment 3 (P-03, P-04, P-07), sort into REQUIRED by your premise,
NEUTRAL (keep while it costs nothing), or OUTSIDE the premise (freeze or cut).
Cover at least: the renamed vocabulary; the second object model (classes); the
two code generators; the project's own native backend; the breadth of
`lib/std`; the AI group (CUDA, LoRA, inference); the database and HTTP groups;
the package manager; self-hosting; the server for models inside the compiler
and structured tool output; contracts; effects and capabilities; stable IDs.

## 5. A rule against random features

At most five lines: the test a proposed feature must pass before it enters the
queue. A person who does not know the compiler must be able to apply it. Apply
it to the 34 feature tasks of P-07, group by group: ADMIT, REJECT, or DEFER
with the condition.

## 6. The cheapest way to find out you are wrong

One measurement that could prove your sentence of question 3 false, feasible
on the owner's machine in about one hour per experiment. Voice B can build and
run the compiler and can call several model families through a local gateway.
State the prediction, the threshold that would prove you wrong, and the main
confound.

Close with one short paragraph: what Attachments 2 and 3, or this request,
get wrong, leave out, or frame in a leading way.

---

# Attachment 1: the first commit's README (2025-12-21), verbatim, cut where marked

Title: "TML — To Machine Language".

**TML is a programming language designed specifically for Large Language Models (LLMs).** It eliminates parsing ambiguities, provides stable IDs for refactoring, and uses formal contracts to make code generation and analysis deterministic.

## 🎯 Problem Statement

All existing programming languages were designed for **humans**:
- Syntax optimized for manual reading/writing
- Ambiguities resolved by human context
- Syntactic sugar for typing convenience
- Error messages for human developers

**LLMs are not humans.** They need:
- **Deterministic parsing** — no ambiguities
- **Unique tokens** — each symbol with one meaning
- **Explicit structure** — no contextual inferences
- **Stable IDs** — references that survive refactoring

## ✨ Solution: TML

**TML (To Machine Language)** is a language where:

| Principle | Implementation |
|-----------|----------------|
| One token = one meaning | `<` is always comparison, `[` is always generic/array |
| LL(1) parsing | Lookahead of 1 token determines the production |
| Explicit > implicit | `return` mandatory, `then` mandatory |
| Stable IDs | Functions and types have immutable `@id` |
| No macros | Code is code, no meta-programming |

## 🚀 Key Features

### 🔍 Deterministic Parsing
- **LL(1) grammar** — single token lookahead determines production
- **No ambiguities** — each token has exactly one meaning
- **No macros** — code is code, no meta-programming

### 🏷️ Stable IDs
Each definition has a unique ID that survives renames:
```tml
func calculate@a1b2c3d4(x: I32) -> I32 {
    return x * 2
}
```
LLMs can reference `@a1b2c3d4` without depending on the name.

### 🎭 Effects & Capabilities
Explicit declaration of what code can and does:
```tml
module Database {
    caps: [io.network, io.file]

    func query(sql: String) -> Result[Rows, Error]
    effects: [db.read] {
        // ...
    }
}
```

### 📋 Formal Contracts
Pre and post-conditions:
```tml
func sqrt(x: F64) -> F64
pre: x >= 0.0
post(result): result >= 0.0 and result * result == x {
    // ...
}
```

### 🏗️ Rust-Inspired, LLM-Optimized
Learns from Rust but changes syntax for determinism:

```tml
// TML (explicit, deterministic)
func first[T: Clone](items: &List[T]) -> Option[T] {
    return items.first().clone()
}

// Rust (ambiguous parsing)
fn first<T: Clone>(items: &[T]) -> Option<T> {
    items.first().cloned()
}
```

[cut: language examples (hello world, variables, generics, pattern matching, error handling); the plan of a bootstrap compiler in C++ followed by a self-hosted one; a pipeline diagram with the stages Lexer, Parser, Resolver, Type Check, Borrow Check, Effect Check, Lowering to a canonical TML-IR, Codegen; a status table in which every component stands at 0%; build instructions]

## 🎯 Use Cases

### 🤖 LLM Code Generation
- Deterministic parsing allows immediate validation
- Stable IDs allow surgical patches
- No ambiguity reduces generation errors

### 🔍 LLM Code Analysis
- Explicit caps/effects allow reasoning about behavior
- Formalizable contracts for verification
- Canonical IR allows semantic diff

### 🔄 Automatic Refactoring
- IDs survive renames without breaking references
- Transformations preserve semantics via IR
- Patches applicable without context

[cut: licence and acknowledgments to Rust, Swift, Haskell and LLVM]

**TML is designed to be the language LLMs write best.** By removing ambiguities and adding explicit structure, we create a language where AI can generate, analyze, and refactor code with confidence.


---

# Attachment 2: docs/analysis/general-review-2026-12/03-premise-then-and-now.md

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


---

# Attachment 3: docs/analysis/premise-rethink-2026-12/01-what-exists-today.md

# 01 — What exists today, set against the first README

**Purpose.** Facts for the council's analysis of the premise, asked for by the
owner on 2026-12-06. Nothing was measured for this file: it restates, and every
item names its source.

- "review file NN, G-NNN" is a finding of `docs/analysis/general-review-2026-12/`.
- STATUS is `llm-council/STATUS.md`.
- README is the current `README.md` (v0.3.95).
- COUNTED means counted on 2026-12-06 by listing the repository.

## P-01 — How the project describes itself today

README, first line: "TML is a batteries-included programming language built for
the AI era. It ships a native MCP server inside the compiler, integrated
documentation, built-in test/coverage/bench/fuzz tooling, an embedded LLVM
backend with native OS linker integration, a persistent compilation daemon,
Tracy profiler integration, and self-documenting syntax designed for
deterministic LLM code generation."

Status table of the same README (written 2026-12-05):

| Area | State |
|---|---|
| Lexer, parser, type checker, borrow checker | Implemented |
| LLVM code generation | Partial: two generators; memory-model and invalid-IR defects open |
| Standard library and tooling | Partial |
| Contracts, `pre:` | Partial: checked at run time, in plain functions of one of the two generators |
| Contracts, `post(result):` | Type-checked only; no code is emitted |
| `lowlevel` | Changes how references are typed inside the block; nothing is refused outside one |
| User-defined decorators, `quote` | Reserved words only |
| Stable IDs, effects, capabilities | No implementation found |

## P-02 — Size (review file 04, measured 2026-12-05 at v0.3.90)

| Item | Value |
|---|---|
| Commits | 2,116 between 2025-12-21 and 2026-07-23; 1,721 carry a model co-author line |
| Compiler, C++ | 663 files, 287,131 lines |
| Runtime, C | 74 files, 30,512 lines |
| Library, TML, without tests | 606 files, 152,895 lines |
| Tests | 2,012 files, 186,865 lines, 14,768 test functions |
| Self-hosted compiler written in TML, frozen since July | 251 files, 52,821 lines |
| Markdown | 1,673 files, 250,699 lines |

## P-03 — What the language surface has that the first README did not

- **A vocabulary of its own**, from a proposal of 2025-12-21 titled "Complete
  Departure from Rust" (review file 03, G-042). The project's instructions for
  models carry this table permanently:

  | Rust | TML |
  |---|---|
  | `<T>` | `[T]` |
  | `\|x\| expr` | `do(x) expr` |
  | `&&` `\|\|` `!` | `and` `or` `not` |
  | `fn` / `match` | `func` / `when` |
  | `for` / `while` / `loop` | `loop` (unified) |
  | `trait` | `behavior` |
  | `Option` / `Result` | `Maybe` / `Outcome` |
  | `Some` / `None` | `Just` / `Nothing` |
  | `unsafe` | `lowlevel` |

  The same proposal renamed `clone`, `Box`, `Rc` and `Arc` to `duplicate`,
  `Heap`, `Shared` and `Sync`. The lexer also has `for` and `while` next to
  `loop` (review file 03, G-042 and G-043).
- **A second object model**: C#-style classes, added on 2026-01-13, next to
  behaviors. Used in two areas of the library and in four test files (review
  file 03, G-045; STATUS).
- **More syntax**, each named in the project's instructions for models as the
  form to prefer: optional chaining `?.`, `let ... else`, pattern guards,
  struct update `..value`, destructuring `let`, `for i in a to b`, template
  literals, and built-in `@` decorators (`@test`, `@derive`, `@auto`,
  `@packed`, `@repr`, `@inline`) (COUNTED: `.claude/rules/` and
  `AGENTS.override.md`; README for the decorators).
- **Rules that exist because of compiler defects**: for example "`Bool` struct
  fields must be `I64` to avoid layout bugs" (review file 04, G-069).

## P-04 — The libraries (COUNTED: top-level entries of each source folder)

- `lib/core`, 35 entries: alloc, array, ascii, async, async_iter, cell, char,
  data, encoding, ffi, fmt, future, hash, intrinsics, io, iter, net, num, ops,
  prelude, ptr, random, range, reflect, runtime, simd, slice, str, sync, task,
  time, traits, types, unicode.
- `lib/std`, 50 entries: aio, alloc, bigint, cli, collections, console, crypto,
  db, debug, di, env, events, exception, ffi, file, hash, http, ia, inspector,
  interfaces, intern, io, ir_diff, iter, json, log, math, msgpack, net, object,
  oop, os, profiler, protobuf, random, regex, runtime, search, semver, sqlite,
  stream, sync, text, thread, time, traits, types, uuid, zlib.
- Other packages: backtrace, chart, coverage, postgresql, test.

## P-05 — State of the base

- **Tests** (STATUS; reference runs of 2026-12-05 on v0.3.95, without the
  frozen compiler's tests): of 2,036 test files, 1,810 pass and 225 do not (94
  do not compile or link, 95 crash, 30 run out of time, 6 fail a check); 1 has
  no result. In two identical runs of 490 of those files, 18 ended differently.
- **Two code generators**, chosen file by file. The older one, which the
  project's documents call legacy, compiles at least 99.5% of the test files
  (review file 07, G-110).
- **Layout decided in several places**: a struct's in at least five (G-111);
  an enum's size in five places by four rules, with one measured defect that
  loses data (review files 11 and 14).
- **Memory**: a value kept in a local `Maybe` is never dropped (G-177); which
  library function a call reaches can depend on the order of a hash table
  (G-179); the HTTP route table reads memory it has freed (G-180).
- **The one real application written in TML**, a database, was abandoned and
  rewritten in Rust; the task that would run it again as an acceptance test has
  no item done (review file 04, G-068).
- **Speed of the loop**: a first run of the smallest test file takes about 8
  seconds, most of it library code generated again for every file (review file
  01; STATUS).

## P-06 — What exists specifically for models

- A server inside the compiler that models call directly (type-check, test,
  emit IR, search the documentation), structured test output and documentation
  tools. In the usage data of April 2026 these are the parts with measured
  uptake (review file 04, "What the earlier work got right").
- In the same data more than half of one developer's 3,251 tool calls in 30
  days were test runs (review file 03, G-044).
- No measurement of models writing TML against any other language exists
  (review file 03, G-041).

## P-07 — The queue (COUNTED: 54 task folders under `.rulebook/tasks/`)

- **20 tasks of the stabilisation line**: repairs, measurements, acceptance,
  and performance work on the existing compiler and library (for example alias
  attributes, a new allocator, a SIMD hash map).
- **34 feature tasks**, by group:
  - the project's own native backend, to replace LLVM as the default on
    Windows: 13 tasks;
  - AI: 6 tasks (CUDA, model loading, inference, LoRA fine-tuning, distributed
    runs, benchmark and serving);
  - databases: 4 tasks (MongoDB; Redis and MySQL; performance; parity with an
    ORM of another ecosystem);
  - HTTP: 4 tasks (performance, benchmark, integration with the database
    layer, an io_uring backend);
  - a package manager: 2 tasks;
  - a front end for a subset of C++: 1 task;
  - automatic parallelisation, cross-compilation, self-hosting, a Cranelift
    backend: 4 tasks.
- On 2026-12-05 the 48 tasks then in the queue held 946 open checklist items
  against 60 done (review file 04, G-068).

## P-08 — What the council said about the premise in Cycle 1 (2026-12-05)

- **Recommendation** (`llm-council/active_judge/docs/owner-pending-project-premise.md`):
  keep both goals, a language for code written by models and native output in
  Rust's class, as goals and not as advantages already shown; do not narrow
  the project to its toolchain on that day's evidence.
- **Dissent**: voice A would suspend the choice and call the project an
  experimental platform; voice E preferred "toolchain first".
- **Voice B's note on the method** (STATUS): Jev was offered one cautious
  option against extreme ones each time, and the judge wrote the documents
  with its step limit reached. "Read them as 'nothing found forces a change',
  not as 'the alternatives were examined and today's state won'."
- The owner did not answer that row. On 2026-12-06 the owner asked the
  question this folder is about.
