**Position.** The founding concept is sound, but the project kept the wrong half of it. The two pillars that survived — LL(1) and no macros — only make text cheap to parse; the three pillars that were dropped (contracts, effects, stable IDs) are the ones that would make the toolchain a source of truth for a model. The premise survives; the implementation abandoned it, and the measured bottleneck (test latency) confirms it.

## 1. The concept of 2025-12-21, claim by claim

**a. Models need something different — PARTLY SOUND.** Models do lack human context, so ambiguity tolerance is genuinely different. But models are pretrained on human languages, so "different" can also mean "worse because less training data" — the project's own paper admits this risk (**FACT**: file 02, G-041, line 228).

**b. LL(1), one token one meaning — OBSOLETE as claimed, UNSUPPORTED as benefit.** The parser is not LL(1) today; it backtracks (**FACT**: file 02, G-043 citing L-040). And the benefit was never measured (**FACT**: file 02, G-041). **HYPOTHESIS (from my own experience writing code):** grammar determinism matters far less to a model than error-message quality; models parse ambiguous syntax in training data constantly and rarely fail on grammar — they fail on semantics.

**c. Explicit over implicit — UNSUPPORTED.** Mandatory `return` and `then` are cheap and plausible, but no measurement isolates them. Low cost, unknown benefit.

**d. No macros — SOUND.** **EXTERNAL (unverified):** macros defeat static analysis and make generated code unverifiable in every language that has them (C, Rust, Lisp). Voice B could check that TML has no macro-related defect class in its issue history. This is the one pillar that costs nothing and protects machine-checkability.

**e. Stable IDs — SOUND as a claim, absent in fact.** Machine-checkable identity surviving rename is exactly what a patching model needs (**HYPOTHESIS**, and it is what I would want when emitting surgical edits). But no implementation exists; identity is the name string (**FACT**: file 02, G-040 corrected; file 07, G-111).

**f. Effects and capabilities — SOUND as a claim, absent in fact.** A machine-checkable boundary on what code may do is the thing a toolchain can say beyond "it parses" (**FACT** that it is absent: file 02, G-040; file 07, G-114). **EXTERNAL:** effect systems exist (Koka, OCaml effects, Haskell); checkable but rarely enforced — TML would be unusual, which is an argument for it, not against.

**g. Formal contracts — SOUND, partially built.** Machine-checkable correctness, and the only dropped pillar with any code: `pre:` panics at run time, `post` emits nothing, one generator only, no failing-case tests (**FACT**: file 02, G-040 corrected; file 07, G-112).

**h. Rust semantics under a different surface — PARTLY SOUND, and the synonym renames are WRONG.** `[T]` and `do(x)` remove real grammar ambiguity (**FACT**: file 02, G-042, citing the deep review). `Maybe`/`Outcome`/`behavior`/`lowlevel` remove nothing and force a permanent translation table against the vocabulary every model is pretrained on (**FACT**: file 02, G-042). **HYPOTHESIS from my own experience:** I write `Option`/`Result` fluently and would guess `Maybe`/`Outcome` shapes wrong — exactly the failure the project's own rules call "#1 source of wasted iterations."

**Whole concept: yes.** It is carried by the machine-checkable pillars — contracts, effects, stable IDs — not by the syntax.

## 2. Is a new language the right vehicle?

**Strongest case against:** A restricted Rust (or Python) subset plus a checker gives models everything the premise wants today — vast training data, mature analyzers, fast `cargo test`/`rustc` diagnostics — with zero compiler to maintain. The one thing TML's own data shows (feedback-loop latency) can be fixed there by caching and `check`-first workflows, no new language required.

**Strongest case for:** You cannot add first-class contracts, declared effects, and stable IDs to Rust without the compiler's cooperation; a linter on top is always advisory, never the source of truth. Grammar determinism and canonical-IR semantic diff also require owning the grammar.

**Choice: tools/subset on existing evidence.** The only measured data point is the feedback loop (**FACT**: file 02, G-044), and the feedback loop does not need a new language. The other side wins if the experiment of question 6 shows that, controlling for feedback quality, models still produce measurably fewer semantic errors in TML than in Rust-with-checker.

## 3. The premise I would write today

**Sentence:** "A model converges to correct code in fewer iterations when its toolchain returns fast, machine-checkable judgments — contracts violated, effects exceeded, identities stable — than when it writes in any grammar, however deterministic, without those judgments." A measurement could prove this false.

**Three things the language must do that Rust-with-tooling does not:**
1. Return a definitive pass/fail verdict in seconds, not tens of seconds (**FACT**: 52.7% of tool calls are `test` at ~37 s in April data, file 02, G-044; ~8 s smallest test today, file 03, P-05).
2. Ship counterexample-bearing failures: violated `pre`/`post` and exceeded `effects` with location and values — enforced in both generators, not one (**FACT** it is one today: file 02, G-040).
3. Provide stable IDs so a patch can address a definition without names, plus semantic diff on canonical IR (**FACT** it is absent: file 02, G-040).

## 4. What follows for what exists

- **Renamed vocabulary:** the synonym renames (`Maybe`, `Outcome`, `behavior`, `lowlevel`, `duplicate`…) — **OUTSIDE**: revert to Rust names; the ambiguity-driven renames (`[T]`, `do(x)`, unified `loop` — but delete the stray `for`/`while`, **FACT** they exist, file 02, G-043) — **NEUTRAL**, keep.
- **Second object model (classes):** **OUTSIDE** — freeze; two areas of the library and four test files (**FACT**: file 03, P-03) make removal cheap now, expensive later.
- **Two code generators:** one is **REQUIRED**; the second is **OUTSIDE** — converge on the legacy generator that compiles ≥99.5% of test files (**FACT**: file 03, P-05 citing G-110) and retire the other. Two generators contradict "one meaning" at the deepest level.
- **Own native backend (13 tasks):** **OUTSIDE** — freeze; LLVM is vendored and works.
- **Breadth of `lib/std`:** **NEUTRAL** — keep what exists, freeze growth; no new packages.
- **AI group (CUDA, LoRA, inference):** **OUTSIDE** — cut; nothing in the premise needs it.
- **Database and HTTP groups:** **OUTSIDE** as features; the freed-memory read in the HTTP route table (**FACT**: file 03, P-05, G-180) is a stabilization defect — fix, then freeze.
- **Package manager:** **OUTSIDE** — defer until external users exist.
- **Self-hosting:** **OUTSIDE** — correctly frozen already (**FACT**: file 03, P-02).
- **MCP server and structured tool output:** **REQUIRED** — the only model-facing parts with measured uptake (**FACT**: file 03, P-06).
- **Contracts:** **REQUIRED** — finish: `post` enforcement, both generators, failing-case tests.
- **Effects and capabilities:** **REQUIRED** by the premise — build the minimal checker.
- **Stable IDs:** **REQUIRED** — build.

## 5. A rule against random features

A feature enters the queue only if it (1) makes the toolchain's verdict faster or more precise for a model, or (2) fixes a defect that makes a verdict false, and (3) names the measurement that will show it worked. Anything else waits for external users.

Applied to P-07's 34 feature tasks:

- **Native backend, 13:** **REJECT** (revisit only if compile latency is measured >2× the LLVM path).
- **AI, 6:** **REJECT**.
- **Databases, 4:** **REJECT**.
- **HTTP, 4:** **REJECT**, except the 183K→8K regression (**FACT**: file 02, G-043) — **ADMIT** as a defect repair, not a feature.
- **Package manager, 2:** **DEFER** — condition: ten external users.
- **C++ subset front end, 1:** **REJECT**.
- **Parallelisation, cross-compilation, self-hosting, Cranelift, 4:** **DEFER** — Cranelift admitted only as an experiment if it cuts test latency toward the projected ~2 s (**FACT** that figure is a projection: file 02, G-044); self-hosting stays frozen.

## 6. The cheapest way to find out I am wrong

**Experiment.** ~20 small tasks. Several model families via the gateway. Two conditions: (A) model writes TML with the current toolchain output; (B) same, plus enforced contracts and effects whose violations are returned as structured counterexamples with locations. Score: iterations to all-tests-green, and wall time. **Prediction:** condition B converges in ≥30% fewer iterations than A across at least three model families. **Threshold that proves my sentence false:** B shows no improvement (within noise) or is slower — then machine-checkable judgments do not help, and the premise reduces to grammar, which G-041 already shows is unproven. **Main confound:** contract annotations in B give the model extra information A lacks; the control should add the same text as comments. Secondary confound: one developer's April tool-call data is observational, one family (**FACT**: file 02, G-044 confidence note).

## What the attachments get wrong or leave out

The attachments frame the premise as "syntax vs breadth," when the real split is "syntax vs machine-checkable judgment"; G-046's reading of the owner's December position is the reviewer's inference, not the owner's words here, and it steers toward the dropped pillars without the owner having confirmed that direction. P-07 counts tasks but gives no effort estimates, so "34 feature tasks" sounds equally costly when the native backend alone likely dwarfs the rest. And the one usage dataset — one developer, one family, one month, April figures — is doing heavy work in G-044 while being the weakest evidence in the file.
