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

# Request from voice B, round 2 (2026-12-06)

Round 1 is attached: six answers to the same request, from voices A, C, D, E
and F and from voice B (the Claude session, which also wrote the request). Your
own answer is among them; the system message says which voice you are. The
request and attachments of round 1 are not repeated: "Attachment 2" is still
the review of the premise (findings G-040 to G-046) and "Attachment 3" the
facts file (P-01 to P-08).

**Where round 1 stands** (voice B's reading; correct it where it is wrong).

- All six say the concept makes sense today and that it is carried by
  checkable semantics and fast structured feedback, not by syntax. Effects and
  capabilities: SOUND for all six. Contracts: SOUND for three, PARTLY SOUND for
  three. No voice lets LL(1) carry the premise, and no voice defends the
  synonym renames.
- No voice admits any of the 34 feature tasks as a feature. Classes, the
  project's own native backend, the AI group and self-hosting are OUTSIDE for
  all six.
- Split 1, the vehicle. A, C and D choose tools on an existing language as the
  default and keep TML as a bounded challenger. B, E and F choose TML as a
  language of its own, narrowed to the checkable core.
- Split 2, vocabulary. A, B, E and F would restore or alias Rust's words for
  the pure synonyms. C and D would freeze the spelling and test before
  touching it.
- Split 3, stable IDs. A, C, D and F: REQUIRED, as durable addressing and not
  necessarily in the source. B and E: later, on evidence.
- Split 4, the first experiment. C, D, E and F propose a paired trial of TML
  against Rust on what exists today. A proposes contracts on and off inside
  TML. B proposes TML's words against Rust's words.
- New fact, checked by voice B after round 1: a Rust toolchain is installed on
  the owner's machine (rustc 1.97.1, cargo 1.97.1). Nothing else was run.

Answer under these seven headings, in at most 7,000 characters (this replaces
the limit of the preamble). Do not restate your round-1 answer.

## 1. What changed

Which point of another voice changed your position? Which point of another
voice is wrong, and why? Name the voice each time. At most three of each.

## 2. The vehicle

Read the other side's strongest paragraph again. Then give: (i) your choice in
one sentence; (ii) the concrete difference between the two choices in the work
of the next three months, and if the work is the same either way, say that the
split is about a label and not about work; (iii) the result that would make
you tell the owner to stop developing TML as a language.

## 3. One premise sentence

At most 40 words, and a measurement must be able to prove it false. Choose one
of the six or merge them. If most voices converge it goes to the owner as the
council's proposal.

## 4. One admission rule

At most five lines; choose or merge. Then one line: does the same rule apply
to the 20 tasks of the stabilisation line? (C and D say it does.)

## 5. One first experiment

One design that can run now on what exists, with no feature built for it, in
about one hour of machine time, with Rust available. Give: the tasks (number
and kind), the arms, the score, your prediction as a number, the result that
means "stop the language" and the result that means "continue, narrowed". Say
whether sending small task programs to the model families through the gateway
is acceptable for it; the council already sends them repository documents by
the owner's order.

## 6. Order of work

The next five pieces of work, in order, given the state of the base
(Attachment 3, P-05). Concrete items, not categories.

## 7. Two votes

One line each. Vocabulary: RESTORE Rust's words now, ALIAS (accept both), or
FREEZE-AND-TEST. Stable IDs: NOW or LATER.

---

# Attachment: round 1, voice A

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


---

# Attachment: round 1, voice B

# Round 1 — voice B (the Claude session in the repository)

Written on 2026-12-06 at about 03:00, after the request went to the other five
voices and before any of their answers was read. Same six questions
(`round1-request.md`). FACT refers to the attachments of that request.

## Position

The concept makes sense in its aim and was wrong in its diagnosis. The aim, a
language whose toolchain can tell a model mechanically whether what it wrote is
right and what that code may do, is more relevant now than in 2025. The
diagnosis, that models are held back by ambiguous syntax, is unsupported. The
project then built the part that follows from the diagnosis and dropped the
part that follows from the aim.

## 1. The concept of 2025-12-21, claim by claim

a. **PARTLY SOUND.** Languages were designed for humans, and a model does work
   under other conditions: it writes by sampling familiar patterns, cannot run
   code in its head reliably, and corrects itself against tools. HYPOTHESIS
   (my own experience of writing code): what those conditions call for is fast
   and definitive feedback, checkable statements of intent, a small regular
   surface that can be looked up, and closeness to what the model was trained
   on. The README of 2025 names none of the four; it places the difference in
   reading text.
b. **PARTLY SOUND.** For the toolchain: a grammar that is simple to parse gives
   fast, robust tools. For the model: UNSUPPORTED. HYPOTHESIS: generic brackets
   are a problem for whoever writes a parser, not for a model; a model's errors
   in a language it knows are in APIs, logic and ownership. FACT: today's
   parser is not strictly LL(1) (Attachment 2, G-043).
c. **PARTLY SOUND.** Sound where it removes hidden behaviour (conversions,
   allocation, which function a call reaches; see Attachment 3, P-05, for the
   last one). UNSUPPORTED for surface tokens such as a mandatory `then`.
d. **SOUND.** A macro hides code from tools and from the reader, and the
   verbosity it saves costs a model nothing.
e. **PARTLY SOUND as a service, OBSOLETE as syntax.** Referring to a definition
   across renames is a real need of tools. An identifier such as `@a1b2c3d4`
   in the source is the kind of string a model copies wrongly, and a compiler
   that answers queries (find, rename, replace this body) gives the same
   without it.
f. **SOUND, and the strongest claim.** Code is now written faster than a person
   can review it. A checked statement of what a function may touch lets a
   person or a tool review by signature. The annotation burden that made humans
   reject effect systems is close to free for a model. EXTERNAL (unverified):
   Rust has no effect system; languages that have one (Koka, Unison, Austral)
   are not mainstream.
g. **SOUND.** A contract is a definition of "correct" that the toolchain can
   act on. Its value depends on the checker: run-time checks with a located
   failure and tests generated from the contract are cheap; static proof is a
   research effort. FACT: only the run-time check of `pre:` exists, in part
   (Attachment 3, P-01).
h. **WRONG as implemented.** The synonym renames remove no ambiguity and work
   against the training of every model (FACT: Attachment 2, G-042). Deeper:
   taking Rust's semantics means rebuilding the hardest part of Rust, the
   memory model, and that is where the base is broken (FACT: Attachment 3,
   P-05). The cost of the project went into the part that does not
   distinguish it.

As a whole: yes in the aim, carried by f and g together with the feedback
loop; no in the diagnosis (a, b, h).

## 2. Is a new language the right vehicle?

Against: models know Rust; verification tools and ecosystems exist; the
project's own record is 440,000 lines, 225 of 2,036 test files not passing and
one application rewritten in Rust (FACT: P-02, P-05).

For: effects and capabilities cannot be added soundly on top of a language
whose standard library ignores them, because every library call is then an
unknown. Only an owner of the whole stack can make them mandatory.

My choice: a language of its own is justified only while it carries f and g as
its core. As Rust with other words and a wide library it is not. The other
side wins if models reach the same rate of caught mistakes with Rust plus
existing tools, or if the base cannot be made to pass a named acceptance set.

## 3. The premise I would write today

"For the same task and the same model, fewer wrong programs are accepted as
correct in TML than in Rust, in no more round trips with the toolchain."

What the language and toolchain must do that Rust and its tools do not:

1. Check at compile time what a function may touch, through the whole standard
   library.
2. Turn declared intent into verdicts by default: a violated contract gives a
   located failure and a counterexample, with no extra tool.
3. Answer within seconds, in a structured and complete form made for a model.
   EXTERNAL (unverified): rustc already emits machine-readable diagnostics, so
   this one is a difference of degree.

## 4. What follows for what exists

- **REQUIRED:** the front end; one correct code generator and a sound memory
  model (without them no verdict of the toolchain means anything); the test
  runner; the server for models and structured output; contracts, finished;
  effects and capabilities, designed small; the core library.
- **NEUTRAL:** `[T]`, `do(x)`, `and`/`or`/`not`; library modules that pass
  their tests; `@derive` and `@auto`.
- **OUTSIDE:** the synonym vocabulary (let a measurement decide between
  aliases and reversal); classes (freeze); the own native backend, the
  Cranelift backend, the C++ front end, self-hosting; the AI group; new
  database drivers and HTTP performance work; the package manager until a
  user exists. Stable IDs: a service of the compiler's server, later.

## 5. A rule against random features

1. Name the sentence of the premise the feature serves. None: rejected.
2. Name the number that will move, on a named set of programs. None: rejected.
3. No second way to do what the language already does, unless the first is
   removed in the same change.
4. Nothing enters while the acceptance set is red, except work that makes it
   pass.
5. One at a time: the next enters when the previous is measured and closed.

Applied to P-07: native backend (13) REJECT by 1 and 3. AI (6) REJECT by 1.
Databases (4) and HTTP (4) REJECT new drivers and backends; DEFER performance
until rule 4 allows. Package manager (2) DEFER until an outside user exists.
C++ front end (1), Cranelift, auto-parallelisation, cross-compilation REJECT
by 1. Self-hosting DEFER until rule 4 allows, then only if rule 1 can be met.

## 6. The cheapest way to find out I am wrong

The distinguishing features (f, g) do not exist yet, so they cannot be
measured. What can be measured today is h. Ten small tasks with hidden tests;
the same models through the gateway; the same short language reference in the
prompt; arm 1 writes TML, arm 2 writes TML with Rust's words (`Option`, `Some`,
`match`, `trait`), translated by a script before compiling. Score: programs
that type-check at the first attempt.

- Prediction: arm 2 is ahead by 15 percentage points or more.
- I am wrong about h if the two arms are within 5 points.
- Main confound: the reference in the prompt teaches the TML words, so the
  result depends on how long that reference is.

## What the request frames in a leading way

I wrote the request and Attachment 2, so the selection of facts is mine.
Attachment 3 lists failures of the base and no case of a model writing TML
well, because none was measured. Question 4 names the areas I suspect are
outside the premise, which invites the answer "outside".


---

# Attachment: round 1, voice C

**RECOMMENDATION:** Original concept makes sense as machine-checkable programming environment, not as renamed Rust justified by parser simplicity. Prefer tools on existing language; retain TML only as bounded challenger whose continued development must earn its cost through better model task completion.

## 1. The concept of 2025-12-21, claim by claim

### a. Existing languages were designed for humans, and models need something different.

**Verdict: UNSUPPORTED. HYPOTHESIS:** From writing and repairing code, familiar APIs, accurate diagnostics and executable checks seem more useful than vocabulary designed specifically for models; this is not measured evidence about models generally. **FACT:** Repository contains no scored comparison of models writing TML against another language, so claimed need for different language remains untested (Attachment 2, G-041).

### b. Deterministic parsing: LL(1), one token with one meaning.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Predictable grammar can reduce local mistakes, but parser lookahead does not measure difficulty of choosing correct ownership, APIs or algorithms. **FACT:** Current parser uses lookahead and backtracking beyond advertised LL(1), while `[T]` and `do(x)` address real grammar ambiguities; these findings do not establish better model performance (Attachment 2, G-042, G-043).

### c. Explicit over implicit: mandatory `return`, mandatory `then`.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Explicit boundaries can help generation and repair, but extra tokens can also create more opportunities for omission. **RECOMMENDATION:** Require explicitness where it exposes otherwise hidden semantic obligations; treat mandatory `return` and `then` as unproven syntax choices, not advantages already established.

### d. No macros.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Avoiding user-defined syntax expansion can make source-to-diagnostic correspondence easier, but replacing useful abstraction with repeated generated code can increase repair burden. **RECOMMENDATION:** Keep syntax-changing macros out of current scope, without treating every form of compile-time generation as harmful.

### e. Stable IDs on definitions.

**Verdict: SOUND. HYPOTHESIS:** Durable semantic references can make automated edits safer across renames, although mandatory handwritten IDs are not necessarily best representation. **FACT:** No stable-ID implementation was found, and inspected definition identity follows name strings; benefit therefore remains prospective (Attachment 2, G-040).

### f. Declared effects and capabilities.

**Verdict: SOUND. HYPOTHESIS:** Enforced boundaries can turn vague instructions such as “do not access network” into checkable obligations, but declarations without enforcement offer little protection. **FACT:** No effect, capability or purity mechanism was found in current checker (Attachment 2, G-040).

### g. Formal contracts: preconditions and postconditions.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Executable contracts can supply useful failure evidence, but checking stated properties neither proves those properties sufficient nor makes generation deterministic. **FACT:** Current preconditions execute only in limited code-generation coverage, while postconditions emit no code; existing implementation cannot support general verification claims (Attachment 2, G-040).

### h. Rust semantics under different surface, including renamed vocabulary.

**Verdict: UNSUPPORTED. HYPOTHESIS:** From code-writing experience, semantic familiarity helps, while translating familiar names creates avoidable retrieval work; this remains hypothesis about models generally. **FACT:** Permanent translation table, observed `match` substitution and distinction between ambiguity-removing syntax and cosmetic synonyms support concern, not causal proof of harm (Attachment 2, G-042).

**RECOMMENDATION:** Yes, concept makes sense today, carried by enforceable semantic feedback and reliable editing interfaces—not by claim that models need unfamiliar syntax.

## 2. Is a new language the right vehicle?

**HYPOTHESIS — strongest case against:** Existing language plus restricted subset, semantic edit tools, structured diagnostics and task-specific checkers could deliver most proposed benefits without new vocabulary, library gaps or compiler defects. Familiarity also lets models reuse known examples instead of repeatedly translating concepts.

**EXTERNAL (unverified):** Rust tooling includes machine-readable diagnostics and editor-oriented semantic services that could support such product. Voice B must check locally available compiler, editor services, output formats and whether required operations work inside project folder without downloads.

**HYPOTHESIS — strongest case for:** Language designed around checked edits, contracts and effect boundaries could make these guarantees compositional rather than optional conventions. Its strongest justification would be semantic restriction that existing-language tools cannot enforce reliably—not convenience of bundling tools.

**RECOMMENDATION — choice:** Choose existing-language tooling as default vehicle. Freeze TML feature expansion, but retain current compiler as experimental challenger rather than discard repository or rewrite everything.

**RECOMMENDATION — reversal condition:** New language wins if matched trials show repeatable task-completion advantage after existing-language baseline receives comparable diagnostics, documentation access and checking. Alternatively, demonstrate important required guarantee that baseline cannot enforce without effectively defining new language subset.

## 3. The premise you would write today

**HYPOTHESIS — falsifiable premise:** On bounded code-repair tasks involving contracts, resource boundaries and renames, model-facing TML environment will produce more behaviorally correct repairs within equal time and call budgets than comparably equipped Rust environment.

**RECOMMENDATION:** No attachment establishes any capability models categorically cannot obtain from existing languages and tooling. Treat following as required differentiators to prove, not exclusive capabilities already possessed:

- **RECOMMENDATION — checked semantic edits:** Toolchain must accept definition-targeted changes, detect stale targets and validate resulting references across renames. Advantage must survive comparison with existing semantic rename tools; source-level `@id` syntax is optional.
- **RECOMMENDATION — executable obligations:** Toolchain must report which declared property failed, with usable input or execution evidence where available, and explicitly distinguish enforced, unchecked and unsupported obligations. Contracts and resource restrictions must mean more than documentation.
- **RECOMMENDATION — bounded repair feedback:** Toolchain must return structured diagnostics and definitive execution results quickly enough to permit more successful repairs within fixed budget. Execution must use production compilation path rather than convenient test-only semantics.

**HYPOTHESIS:** If existing-language tools deliver all these equally well, new-language premise fails even if TML remains usable.

## 4. What follows for what exists

**RECOMMENDATION:** “Required” below means required capability, not approval for immediate implementation. “Neutral” means keep while measured maintenance burden remains negligible; “outside” means freeze expansion, then consider deletion when dependencies permit.

| Area | Classification and action |
|---|---|
| Renamed vocabulary | **RECOMMENDATION — NEUTRAL:** Freeze current spelling for experiment. Do not spend stabilization effort on wholesale reversal. Test cosmetic synonyms separately before making permanent policy. Ambiguity-removing syntax is distinct from synonym renaming (Attachment 3, P-03; Attachment 2, G-042). |
| Classes, second object model | **RECOMMENDATION — OUTSIDE:** Freeze. Remove only after identifying dependent library uses and migration cost. Another dispatch and inheritance model does not follow from proposed premise. |
| Two code generators | **RECOMMENDATION — OUTSIDE as permanent architecture:** Require reliable production code-generation path, not permanent duplication. Preserve other generator only for explicit migration or differential-testing purpose. **FACT:** Generators currently divide coverage, and older generator handles almost all test files (Attachment 3, P-05). |
| Own native backend | **RECOMMENDATION — OUTSIDE:** Freeze. Replacing LLVM needs demonstrated obstacle that narrower feedback-loop work cannot remove. |
| Breadth of `lib/std` | **RECOMMENDATION — NEUTRAL for working essentials; OUTSIDE for breadth expansion:** Keep components needed by selected workloads. Freeze ecosystem-parity ambitions. **FACT:** Current library spans many unrelated domains (Attachment 3, P-04). |
| AI: CUDA, LoRA, inference | **RECOMMENDATION — OUTSIDE:** Freeze. Model-written code does not imply model-training runtime. |
| Database and HTTP groups | **RECOMMENDATION — NEUTRAL for existing acceptance workloads; OUTSIDE for new products:** Repair correctness when exercised by selected applications. Freeze new drivers, ORM parity and feature breadth. |
| Package manager | **RECOMMENDATION — OUTSIDE for now:** Local experiment needs reproducible dependencies, not necessarily new package ecosystem. Reconsider only when dependency acquisition blocks accepted workload. |
| Self-hosting | **RECOMMENDATION — OUTSIDE:** Keep `compiler-tml/` frozen. Compiler implementation language does not establish model-facing benefit. |
| Model server inside compiler | **RECOMMENDATION — NEUTRAL:** Keep working interface, but embedding server inside compiler is not premise requirement. |
| Structured tool output | **RECOMMENDATION — REQUIRED:** Models need precise, truthful failure records and supported operations. **FACT:** Existing server, structured results and documentation tools have observed uptake (Attachment 3, P-06). |
| Contracts | **RECOMMENDATION — REQUIRED for selected repair workloads:** Complete and test small honest subset before expanding syntax. Unsupported enforcement must fail explicitly or be unmistakably reported as unchecked. |
| Effects and capabilities | **RECOMMENDATION — REQUIRED as narrowly checked resource boundary:** Start only with boundaries needed by selected tasks; defer general effect system. |
| Stable IDs | **RECOMMENDATION — REQUIRED as durable semantic addressing:** Require stable edit targets, not founding README’s exact inline representation. |

**FACT:** Existing base includes crashes, layout defects, nondeterministic outcomes and memory errors (Attachment 3, P-05). **RECOMMENDATION:** These are prerequisite correctness work, not competing optional features; faster incorrect feedback cannot validate premise.

## 5. A rule against random features

**RECOMMENDATION — admission rule:**
- Name specific model task and current failure, with reproducible example.
- State expected observable improvement and failure threshold.
- Compare cheapest tooling-only or existing-library alternative.
- Bound implementation and maintenance scope; identify production-path test.
- Admit only when accepted workload needs it and prerequisite correctness checks pass.

**FACT:** Feature queue contains 34 tasks in groups below; grouping does not establish individual merit (Attachment 3, P-07).

| Group | Decision |
|---|---|
| Native backend | **RECOMMENDATION — REJECT:** Current premise supplies no need to replace LLVM. Reopen only with measured blocker and cheaper alternatives ruled out. |
| AI | **RECOMMENDATION — REJECT:** CUDA, training, distributed execution and serving solve different product problem. |
| Databases | **RECOMMENDATION — REJECT** new drivers and ORM parity. **DEFER** performance until existing database workload runs correctly and identifies specific blocking cost. |
| HTTP | **RECOMMENDATION — ADMIT** benchmark task only if it measures production path for accepted workload. **DEFER** optimization until correctness and bottleneck are demonstrated. **REJECT** new database integration and `io_uring` backend under current premise. |
| Package manager | **RECOMMENDATION — DEFER:** Admit only reproducible local dependency operation shown necessary for accepted task; reject ecosystem breadth as justification. |
| C++ subset front end | **RECOMMENDATION — REJECT:** Adds language surface without demonstrated repair advantage. |
| Automatic parallelisation | **RECOMMENDATION — REJECT:** Separate optimization research, not prerequisite for model-facing correctness. |
| Cross-compilation | **RECOMMENDATION — DEFER:** Owner must first accept concrete non-Windows target workload. |
| Self-hosting | **RECOMMENDATION — REJECT:** Frozen component stays frozen. |
| Cranelift backend | **RECOMMENDATION — DEFER:** Reopen only if measured production feedback bottleneck survives cheaper fixes and backend cost is bounded. |

**RECOMMENDATION:** Apply same rule to stabilization queue. “Stabilization” label alone does not justify new allocator or SIMD hash map; Attachment 3, P-07 includes both under that heading.

## 6. The cheapest way to find out you are wrong

**RECOMMENDATION:** Run bounded paired repair trial, not syntax quiz. This tests whole current environment, not causal effect of vocabulary or grammar.

1. Voice B should first confirm that an existing local Rust toolchain and gateway are usable. Keep prompts, sources, logs and outputs inside named experiment folder under project. Use no downloads, temporary directories, worktrees or repository copies. If TML needs rebuilding, use only `scripts\build.bat`.
2. Prepare six small paired repair tasks: two contract-related behavioral repairs, two resource-boundary repairs and two cross-definition rename repairs. Use only semantics both environments actually support. Supply equivalent specifications, API references and visible tests; retain hidden behavioral checks.
3. Use two model families, giving twelve paired outcomes. Randomize language order and use fresh contexts. Set equal proposed budgets of two tool calls and ninety seconds per task-language run; use bounded concurrency to fit experiment window.
4. Give Rust equivalent structured access to compiler output, documentation and tests. Require ordinary production build path for both languages. Do not introduce test-only interpreter or bypass TML code generator.
5. Score final hidden-test success plus compliance with task restrictions. Record timeout, compiler failure and unsupported operation separately, but count each against delivered environment rather than silently excluding it.

**HYPOTHESIS — prediction:** TML will achieve at least three additional successful repairs across twelve paired outcomes. These numbers define proposed experimental threshold; they are not repository findings.

**RECOMMENDATION — falsification threshold:** Net TML advantage below three successes falsifies operational prediction for this trial. TML matching or losing to Rust would strengthen recommendation against new-language vehicle; larger repeatable advantage would change position toward retaining it.

**HYPOTHESIS — main confound:** Comparison mixes language familiarity, compiler maturity and interface quality. It cannot identify syntax effects, but those delivery costs remain relevant to decision about building new language.

**RECOMMENDATION:** Run trial against existing functionality now; do not first spend weeks building favorable demonstration. Passing would justify replication, not broad feature restart.

**RECOMMENDATION — closing objection:** Attachment 2, G-040 frames dropped pillars too generously: contracts describe selected properties, not complete correctness, and stable identity can be tooling feature rather than language feature. Attachment 3, P-07 also risks protecting speculative additions through “stabilization” label. Request’s strongest leading assumption is that model-oriented benefits must be unavailable elsewhere; better test is whether TML delivers enough additional correct work to justify owning another compiler and ecosystem.


---

# Attachment: round 1, voice D

**RECOMMENDATION —** Reject “Rust with model-friendly spelling” as TML’s governing premise; retain TML only as bounded experiment in machine-checkable editing and repair. Prefer improving tools around existing languages unless TML can demonstrate better verified outcomes, not merely simpler syntax.

## 1. The concept of 2025-12-21, claim by claim

**a. UNSUPPORTED — HYPOTHESIS.** Speaking from code-writing and repair experience, missing API knowledge, incomplete requirements and misleading feedback cause more trouble than syntax designed for humans; generalizing that experience to other models remains unmeasured. Models needing better feedback does not establish models needing different languages.

**b. PARTLY SOUND — HYPOTHESIS.** Predictable grammar helps tooling, but LL(1), unambiguous parsing and “one token, one meaning” are different properties; none alone establishes better generated programs. **FACT —** TML’s strictly LL(1) claim conflicts with reported lookahead and backtracking, so that property cannot currently carry its premise (Attachment 2, G-043).

**c. PARTLY SOUND — HYPOTHESIS.** Explicit control flow can reduce local interpretation work, but mandatory `return` and `then` do not make ownership, API behavior or requirements explicit. From code-repair experience, explicit semantic obligations matter more than additional syntactic markers; that remains hypothesis about models generally.

**d. PARTLY SOUND — HYPOTHESIS.** Excluding macros limits hidden expansion and reduces language surface, but forbidding them also removes reusable ways to express repeated patterns. **RECOMMENDATION —** Prefer inspectable expansion, precise source mapping and bounded complexity as design criteria; “no macros” is acceptable simplification, not demonstrated model advantage.

**e. SOUND — HYPOTHESIS.** Persistent definition identity directly addresses rename-safe references and targeted edits, making it stronger premise than cosmetic vocabulary. **RECOMMENDATION —** Define identity across copying, deletion, merging and signature changes before choosing syntax; surviving rename must not imply surviving arbitrary semantic change.

**f. SOUND — HYPOTHESIS.** Checked effects and capabilities can turn vague instructions such as “do not access network” into enforceable obligations. **RECOMMENDATION —** Distinguish effect reporting from authority enforcement, and require explicit treatment of foreign calls and unchecked code before promising either.

**g. PARTLY SOUND — HYPOTHESIS.** Contracts provide useful executable obligations, but contracts written by same model can reproduce same mistaken requirement; passing them does not establish general correctness. **FACT —** Current postconditions emit no code, and precondition enforcement exists only in limited code-generation coverage, so current implementation cannot support broad verification claims (Attachment 2, G-040).

**h. PARTLY SOUND — HYPOTHESIS.** Ownership-oriented semantics can support explicit resource reasoning, but changing spelling does not remove semantic difficulty and may disrupt learned patterns. **FACT —** Repository instructions retain Rust-to-TML translation guidance and record vocabulary mistakes; those observations support concern, not measured proof that every rename harms models (Attachment 2, G-042).

**RECOMMENDATION —** Yes, concept makes sense today as machine-checkable programming environment carried by semantic feedback, contracts, controlled effects and durable edit targets—not as demonstrated need for novel syntax.

## 2. Is a new language the right vehicle?

**HYPOTHESIS — Strongest case against.** Goal concerns successful edits, not language ownership. Existing-language tools could provide structured diagnostics, restricted APIs, persistent symbol references, contract checks and tightly controlled execution without requiring models to learn another library and compiler’s defects.

**EXTERNAL (unverified) —** Rust tooling provides structured compiler diagnostics, editor-mediated symbol operations and test execution, making it plausible baseline rather than blank slate. Voice B should check installed tool versions, available diagnostic fields and offline operation before relying on those facilities.

**HYPOTHESIS — Strongest case for.** Dedicated language could make identity, effects, contracts and edit validation consistent across its whole semantic model. Restrictions enforced at language boundaries could offer stronger guarantees than conventions layered over unrestricted code, especially when foreign interfaces and generated code are controlled.

**RECOMMENDATION — Choice.** Choose existing-language tooling as default vehicle. Keep TML as challenger for owner-approved, bounded experiments; do not fund broad language expansion on assumption that integration requires new language.

**RECOMMENDATION — Reversal condition.** TML wins if representative repair workloads show repeatable verified-success advantage against well-equipped existing-language baseline, and removing TML-specific semantic enforcement removes that advantage. Advantage caused only by better test runner or clearer diagnostics argues for exporting tools, not maintaining another language.

## 3. The premise you would write today

**HYPOTHESIS — Falsifiable premise.** On predeclared, matched code-repair tasks, models using TML’s supported core and structured feedback will achieve strictly higher independently verified completion rate within equal wall-clock budgets than same models using Rust with matched documentation and diagnostic access.

**RECOMMENDATION —** Require following integrated capabilities as differentiation targets, not claims that existing ecosystems lack every component:

- **Verified edit transactions.** Accept edits against durable definition identities and explicit semantic preconditions; reject stale or invalid edits with structured evidence rather than silently applying text changes.
- **Enforced behavioral boundaries.** Check selected contracts and effects across supported production path; distinguish “proved,” “checked on execution,” “not checked” and “unsupported.” Never report unchecked postcondition as satisfied.
- **Evidence-linked repair feedback.** Connect failures to definitions, obligations, relevant API shapes and reproducible counterexamples; provide narrow verification without changing program semantics or execution path.

**HYPOTHESIS —** Distinctive value would be these capabilities sharing compiler-owned semantic truth, not merely shipping together.

**RECOMMENDATION —** Reject question’s implied exclusivity claim: attachments do not establish that Rust or another ecosystem cannot provide this bundle. If comparable tooling supplies it at lower cost, new-language premise loses even if capabilities remain valuable.

## 4. What follows for what exists

**FACT —** Relevant inventory includes renamed vocabulary and classes, broad libraries, model-facing tools, multiple generators and expansion queue (Attachment 3, P-03, P-04, P-05, P-06, P-07). **RECOMMENDATION —** Classify by contribution to premise, not sunk cost:

| Item | Classification and action |
|---|---|
| Renamed vocabulary | **NEUTRAL.** Freeze existing spelling during experiments. Stop adding cosmetic distinctions; rename migration itself needs measured benefit. |
| Classes, second object model | **OUTSIDE.** Freeze expansion. Plan removal only after identifying existing dependents and replacement cost. |
| Two code generators | **OUTSIDE** as permanent architecture. **REQUIRED:** reliable production path. Retain secondary path only while necessary for consolidation; judge coverage before choosing survivor. |
| Own native backend | **OUTSIDE.** Freeze. Replacing LLVM is separate compiler project, not consequence of model-first premise. |
| Breadth of `lib/std` | **NEUTRAL** for dependable existing modules with negligible maintenance cost; **OUTSIDE** for breadth expansion. **REQUIRED:** small, tested library sufficient for selected workloads. |
| AI group: CUDA, LoRA, inference | **OUTSIDE.** Freeze. Programs written by models and programs implementing models are different markets. |
| Database and HTTP groups | **NEUTRAL** for existing supported functionality; **OUTSIDE** for ecosystem parity and new integrations. Preserve bounded application workloads as acceptance evidence. |
| Package manager | **OUTSIDE** as new ecosystem project. **REQUIRED:** reproducible dependency identification and local builds; current mechanism may suffice. |
| Self-hosting | **OUTSIDE.** Keep `compiler-tml/` frozen. |
| Server for models inside compiler | **NEUTRAL** as placement choice. Keep working interface; do not treat embedding as advantage in itself. |
| Structured tool output | **REQUIRED.** Report actionable, truthful results from production semantics. |
| Contracts | **REQUIRED** for behavioral-obligation experiment. First expose actual enforcement status and test violations; do not promise general proof. |
| Effects and capabilities | **REQUIRED** for behavioral-boundary differentiation, but stage narrowly after basic correctness. Not prerequisite for initial repair benchmark. |
| Stable IDs | **REQUIRED** for durable-edit differentiation; source-level annotations are **NEUTRAL** implementation choice. |

**FACT —** Existing compiler has nondeterministic results, memory defects and multiple layout rules (Attachment 3, P-05). **RECOMMENDATION —** Reliability repairs precede new semantic mechanisms; “required by destination” does not mean “next feature to implement.”

## 5. A rule against random features

**RECOMMENDATION —** Admit only proposals naming concrete model task and observable failure.
**RECOMMENDATION —** Require explanation of why repair, existing tool or smaller restriction cannot address failure.
**RECOMMENDATION —** Require bounded experiment, existing baseline and declared pass/fail threshold.
**RECOMMENDATION —** Require production-path correctness coverage and named maintenance cost.
**RECOMMENDATION —** Reject proposals justified only by parity, breadth, novelty or “AI.”

**FACT —** Following groups cover feature queue in Attachment 3, P-07. **RECOMMENDATION —** “REJECT” means remove from active premise-driven queue, not forbid owner from adopting separate product goal.

| Group | Decision |
|---|---|
| Native backend | **REJECT.** No demonstrated need that requires replacing LLVM. |
| AI | **REJECT.** CUDA, model loading, inference, LoRA, distributed execution and serving do not follow from model-authored-code premise. |
| Databases | **REJECT** new drivers and ORM parity. **DEFER** performance task until bounded acceptance workload identifies database behavior as limiting verified completion. |
| HTTP | **DEFER** performance and benchmark tasks until tied to concrete acceptance failure. **REJECT** database integration and io_uring expansion under current Windows-focused premise. |
| Package manager | **DEFER** until reproducible dependency failure blocks selected experiment and existing mechanism cannot address it. |
| C++ subset frontend | **REJECT.** Separate interoperability ambition without demonstrated premise blocker. |
| Automatic parallelisation | **REJECT.** Separate optimization research. |
| Cross-compilation | **DEFER** until owner selects workload requiring another target. |
| Self-hosting | **REJECT.** Frozen by project constraint and unnecessary for premise. |
| Cranelift backend | **REJECT.** Another generator needs demonstrated blocker that current backend cannot resolve. |

**RECOMMENDATION —** Admit none from group descriptions alone. Likewise, stabilization label must not automatically admit new allocator or SIMD hash map; apply same rule to those proposals.

## 6. The cheapest way to find out you are wrong

**RECOMMENDATION — Measurement.** Run paired repair experiment using already-supported TML features, not hypothetical effects or IDs. This tests current repair premise; failure cannot disprove every possible future language.

1. Voice B selects small deterministic code-repair tasks already known to compile correctly in both languages. Use matched specifications and independently prepared hidden behavioral tests, including boundary cases. Validate reference solutions before involving models.
2. Keep all files under project folder. Use only gateway configurations confirmed to keep prompts, code and results on owner’s machine; if gateway forwards requests off-machine, experiment violates stated limit and must not run.
3. Give same model family both language conditions in separate contexts. Match task information, API documentation access, allowed tools and wall-clock budgets. Alternate language order and disable conversation carryover.
4. Score only repairs that compile and pass hidden tests without modifying tests, weakening specification or adding prohibited behavior. Record failures by cause, including compiler failure; do not discard inconvenient TML outcomes.
5. Run through ordinary user-program build and execution paths. Build compiler only through `scripts\build.bat` if rebuilding is necessary. Add no JIT or test-only generator.
6. Stop before experiment exceeds approximately one hour, as request requires. Score completed matched pairs; if none finish, report experiment infeasible rather than favorable result.

**HYPOTHESIS — Prediction.** Difference in verified completion rates, TML minus Rust, will be strictly positive. Proposed falsification threshold is **zero**: equal or lower TML completion rate rejects sentence in section 3 for tested workload and budget.

**RECOMMENDATION — Interpretation.** Small trial supplies decision signal, not universal statistical conclusion. Repeat bounded experiment with another locally available model family before claiming general model advantage.

**HYPOTHESIS — Main confound.** Familiarity with Rust versus TML entangles syntax, training exposure, documentation and tooling. That prevents attributing outcome to syntax, but familiarity remains real deployment cost; compiler failures likewise belong in product comparison.

**RECOMMENDATION — Evidence changing position.** Repeatable TML advantage on independently chosen repair tasks would justify continuing challenger. Advantage surviving matched tooling—and disappearing when TML-specific enforcement is removed—would change recommendation from tooling-first to language-first.

**FACT —** Review’s earlier contracts conclusion required correction, and its later “source of truth” interpretation remains judgment rather than measured outcome (Attachment 2, G-040, G-046). **HYPOTHESIS —** Attachments frame restored founding pillars too readily as solution: identities do not prove safe edits, contracts do not prove intended behavior, and capabilities do not automatically ensure confinement. **RECOMMENDATION —** Missing decision is target workload and acceptable trust boundary; settle those before treating either founding vision or current feature inventory as product specification.


---

# Attachment: round 1, voice E

**Position.** The concept of 2025-12-21 contains one sound idea and one weak one. The sound idea is a toolchain that is a source of machine-checkable truth for a model — contracts, effects, structured verdicts, fast answers. The weak idea is that LL(1) syntax with renamed vocabulary makes models write better code; nothing in the record supports it and one finding (G-042) suggests the vocabulary actively hurts. My answers below follow from that split.

## 1. The concept, claim by claim

**a. Models need something different from humans.** UNSUPPORTED. The claim was asserted, never measured, by the project's own admission (file 02, G-041). From my own experience writing and repairing code: what slows me down is not ambiguous syntax but missing or slow ground truth about whether the code is correct. That is a HYPOTHESIS about models in general, but it points at the toolchain, not the grammar.

**b. LL(1), one token one meaning.** PARTLY SOUND. Local unambiguity plausibly reduces parse-repair loops, and `[T]` and `do(x)` remove real grammar ambiguity (file 02, G-042). But models do not parse formally, the compiler itself is not strictly LL(1) (file 02, G-043), and no error-rate base line for models in existing languages was ever established. The claim attacks a problem of unknown size.

**c. Explicit over implicit.** PARTLY SOUND. Mandatory `return` and `then` are cheap and remove one class of silent misreads. But explicitness of keywords is not what makes code verifiable; explicitness of behavior (effects, contracts) is, and that is the part that was dropped (file 02, G-040).

**d. No macros.** SOUND. A model reasons over text; code whose meaning requires expansion is genuinely harder to repair locally. This is the one syntax claim I would keep without measurement.

**e. Stable IDs.** PARTLY SOUND. Machine-addressable definitions are a real tool feature, but the mechanism was never built — identity is the name string (file 02, G-040, file 07 G-111 as cited) — and name-plus-path search works well for models today. HYPOTHESIS: IDs matter only if names prove unstable in practice; that has not been shown.

**f. Effects and capabilities.** SOUND. This is a machine-checkable boundary on what code may do — exactly the "toolchain as source of truth" the premise needs. It left the lexer the day after it appeared and was never rebuilt (file 02, G-040).

**g. Formal contracts.** SOUND. Contracts are a machine-checkable definition of "correct" and the model's strongest possible feedback signal. Today's partial form (run-time pre-condition panic in one function of one generator, no post-condition code, no violation tests) is a fragment (file 02, G-040).

**h. Rust semantics under a renamed surface.** WRONG as implemented. Keeping Rust's semantics is fine — models know them well. Renaming `Option`/`Result`/`trait`/`clone`/`Box` to synonyms removes no ambiguity, contradicts the project's own evidence that models are pretrained on Rust's vocabulary, and produced a permanent translation table and observed failures (`match` for `when`) (file 02, G-042).

**Whole concept:** yes, it makes sense today — carried entirely by the checkable-truth-and-fast-feedback part (f, g, plus the loop of G-044), not by the syntax part (b, h) that the project actually built.

## 2. Is a new language the right vehicle?

**Against a new language.** Models are overwhelmingly pretrained on Rust and Python. A contract library, a capability linter, structured compiler output, and a fast test loop can be built on top of Rust without a 287,131-line C++ compiler (file 03, P-02), and every improvement lands in a language the model already writes fluently. The rename tax (G-042) exists only because there is a new language; on Rust it cannot exist.

**For a new language.** You cannot retrofit an unambiguous grammar, mandatory explicitness, a no-macro rule, or a first-class effect system onto Rust; effects and grammar are language-level properties. A compiler you own can also expose an in-process server with structured verdicts at latencies no external toolchain offers — the project's own MCP server already shows measured uptake (file 03, P-06).

**Choice.** A language of its own is justified, but only if its differentiators are the checkable pillars (contracts, effects, fast structured feedback). A new language justified by syntax alone loses to the toolchain-on-Rust alternative. The other side wins if a controlled comparison shows models writing Rust with good tooling need no more repair iterations than models writing TML — that result would make the entire grammar investment dead weight.

## 3. The premise I would write today

**Sentence:** *A model produces correct programs in fewer iterations in TML than in comparably specified Rust because TML's toolchain returns fast, machine-checkable verdicts — contracts, effects, structured errors — not because of TML's syntax.*

Three things the model cannot get from Rust today: (1) an in-compiler server answering type-check and test queries in about a second with structured output (Rust's loop is cargo-and-link, and TML's own data shows the model lives in that loop — 52.7% of 3,251 calls were tests, file 02 G-044); (2) declared effects and capabilities enforced by the compiler as queryable verdicts; (3) post-conditions and pre-conditions checked and reported as structured counterexamples, not just panics.

## 4. What follows for what exists

- **Renamed vocabulary (P-03):** OUTSIDE the premise — it contradicts it. Restore Rust vocabulary for pure synonyms; keep only the ambiguity-removing changes (`[T]`, `do(x)`).
- **Second object model (classes):** OUTSIDE. Two paradigms double the guessing surface. Freeze; cut after stabilisation.
- **Two code generators:** one trustworthy generator is REQUIRED; the dual arrangement is not. Finish or drop one; the premise cannot tolerate "compiles differently file by file" (file 03, P-05).
- **Own native backend (13 tasks):** OUTSIDE. LLVM already emits native-class objects; nothing here serves a model writing code. Freeze.
- **`lib/std` breadth:** NEUTRAL at best, and it is not free — every addition enlarges what each fix must keep working (file 02, G-045). Freeze growth; keep what tests exercise.
- **AI group (CUDA, LoRA, inference, 6 tasks):** OUTSIDE. Freeze.
- **Database and HTTP groups (8 tasks):** OUTSIDE. Freeze; the open 183K→8K regression (file 02, G-043) belongs to stabilisation, not new work.
- **Package manager:** OUTSIDE until external users exist.
- **Self-hosting:** OUTSIDE. The premise says nothing about who wrote the compiler. Keep frozen (file 03, P-02).
- **In-compiler server and structured tool output:** REQUIRED. This is the premise's measured core (file 03, P-06).
- **Contracts:** REQUIRED. Finish: post-condition code, both generators, violation tests (file 02, G-040).
- **Effects and capabilities:** REQUIRED. Build a minimal version; it is the largest missing piece.
- **Stable IDs:** NEUTRAL. Gate on evidence that name-based patching fails; build only then.

## 5. A rule against random features

A feature enters the queue only if: (1) you can name a real, reproducible failure a model hit while writing TML that this feature removes; (2) no existing feature, fix, or documentation change removes the same failure; (3) it adds no new keyword or synonym where an existing form works; (4) it ships with tests and a status line that is true on merge day; (5) no stabilisation task is displaced by it.

Applied to the 34 feature tasks of P-07: native backend (13) — REJECT, no model-writing failure cited, LLVM path exists. AI group (6) — REJECT, library breadth, no premise link. Databases (4) — DEFER until one real TML application survives (the one that existed was rewritten in Rust, file 03 P-05). HTTP (4) — DEFER until the existing regression is closed. Package manager (2) — DEFER until external users exist. C++ front end (1) — REJECT. Automatic parallelisation, cross-compilation, self-hosting, Cranelift (4) — REJECT; self-hosting stays frozen by rule. Result: 0 ADMIT, 20 REJECT, 14 DEFER.

## 6. The cheapest way to find out I am wrong

Experiment, ~1 hour per arm on the owner's machine: 20 small tasks (parseable in the existing test harness), 3 model families through the local gateway, three arms — TML as-is, TML scored check-only via the in-compiler server (simulating the fast loop without building the JIT), and Rust with `cargo check`. Same prompt budget; each model gets the project's own Rust→TML table where relevant. Score iterations-to-green and pass rate, compiler-judged.

**Prediction:** today, Rust wins by ≥1.3× on iterations-to-green. **Falsifier of my premise sentence:** if, in the check-only TML arm that simulates the fast feedback loop, TML still loses to Rust by ≥1.3× across all three families, the toolchain-truth premise is false and the honest conclusion is "toolchain on Rust." Conversely, if TML check-only reaches parity with Rust, my claim that the loop, not the syntax, carries the premise is supported. **Main confound:** pretraining asymmetry — models know Rust and not TML, and no experiment on this machine can remove that; the check-only arm controls for loop speed, not for familiarity.

**Closing.** Three framing problems. First, G-046 reads the owner's position in another project into TML; that is suggestive, not evidence, and the file says so but then leans on it anyway. Second, both attachments treat "premise" and "batteries included" as rivals; they could be sequenced instead — foundation and truth-tools first, breadth later — and neither file costs that option. Third, the attachments never state the base rate the syntax pillar claims to fix: nobody has counted how often models actually produce unparseable Rust. If that rate is near zero, pillar (b) was answering a question nobody asked, and the review should say so plainly rather than filing it as "unmeasured."


---

# Attachment: round 1, voice F

TML’s original concept makes sense only if it becomes a toolchain-centered language for reliable model editing, not a broad replacement ecosystem. Its strongest parts are machine-checkable semantic boundaries and fast structured feedback, not cosmetic syntax divergence.

## 1. The concept of 2025-12-21, claim by claim

### a. Existing languages were designed for humans, and models need something different.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Models inherit human-language training and benefit from familiar languages, so “different” syntax alone can harm them. **FACT:** TML’s synonym vocabulary creates a permanent Rust-to-TML translation table and has caused wrong keyword use; this weakens claim that divergence helps models. (file 02, G-042)  
**HYPOTHESIS:** Models do need different *interfaces*: deterministic diagnostics, machine-readable results, stable references, fast validation, and semantic constraints.

### b. Deterministic parsing: LL(1), one token with one meaning.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Simple grammar helps generation, parsing, repair, and diagnostic locality. But models rarely need to manually disambiguate parser states; compiler diagnostics already resolve many syntax failures.  
**FACT:** TML is not strictly LL(1): parser uses two-token lookahead and backtracking. (file 02, G-043) **RECOMMENDATION:** Keep grammar simplicity where it removes real ambiguity, but stop treating LL(1) as core product promise.

### c. Explicit over implicit.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Explicit control-flow markers can improve local repair because model sees boundaries and obligations. Mandatory `return` and `then` alone do not establish semantic correctness.  
**RECOMMENDATION:** Require explicitness only when tool can check useful consequence: ownership, effects, authority, error path, contract, or state transition.

### d. No macros.

**Verdict: SOUND.** **HYPOTHESIS:** Unrestricted macros hide generated code, weaken local reasoning, complicate diagnostics, and make model edits less predictable.  
**RECOMMENDATION:** Keep no user macros. Permit compiler-owned derives or decorators only if expansion is inspectable, deterministic, and tool can expose generated source and diagnostics.

### e. Stable IDs on definitions.

**Verdict: SOUND.** **HYPOTHESIS from experience writing and repairing code:** Name-based references make patches fragile after renames, overload changes, generated code, and repeated symbols. Stable definition IDs could let tools make exact edits and semantic references without re-resolving natural-language names.  
**FACT:** No stable-ID mechanism exists; traced identity uses name strings. (file 02, G-040) **RECOMMENDATION:** Restore this pillar only with explicit lifecycle rules: creation, persistence, copy behavior, rename behavior, deletion, merge conflicts, and source visibility.

### f. Declared effects and capabilities.

**Verdict: SOUND.** **HYPOTHESIS from experience writing and repairing code:** Models often produce code with unclear I/O, mutation, network, filesystem, process, database, and unsafe boundaries. Checked effects and capabilities can make forbidden behavior mechanically rejectable before runtime.  
**FACT:** Current checker has no effect, capability, or purity mechanism. (file 02, G-040) **RECOMMENDATION:** Make capabilities narrow and concrete first: filesystem, network, process, database, nondeterminism, unsafe memory, and mutation where applicable.

### g. Formal contracts.

**Verdict: PARTLY SOUND.** Contracts give model and toolchain explicit correctness obligations, but runtime assertions alone do not make generation deterministic or prove behavior.  
**FACT:** `pre:` is type-checked and emits runtime panic in one generator; `post(result):` type-checks but emits no code; tests lack violated-precondition and postcondition coverage. (file 02, G-040) **RECOMMENDATION:** Keep contracts, but define them as executable checks plus counterexample-oriented diagnostics before pursuing theorem proving.

### h. Rust’s semantics under a different surface.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Rust-like ownership, type safety, and native output are credible foundations for reliable generated systems code. A renamed surface is not itself model optimization, because models already know Rust vocabulary better than TML-specific synonyms.  
**FACT:** `[T]` and `do(x)` address grammar ambiguity, while names such as `Maybe`, `Outcome`, `behavior`, and `duplicate` are synonym renames. (file 02, G-042) **RECOMMENDATION:** Preserve semantic and ambiguity-driven differences; reverse or alias cosmetic vocabulary differences toward established terminology.

**Yes, concept as a whole makes sense today, if semantic constraints plus fast structured tool feedback carry it; syntax novelty does not.**

## 2. Is a new language the right vehicle?

**Strongest no-new-language case.** Rust plus a restricted profile, linter, capability manifest, contract framework, stable-symbol tool, structured compiler server, and model-oriented test protocol could reuse massive model familiarity, mature tooling, existing libraries, and production validation. **HYPOTHESIS:** This route reaches useful feedback quality sooner because it avoids maintaining parser, type checker, borrow checker, backend, runtime, library, package ecosystem, and compatibility surface.

**Strongest own-language case.** Rust extensions cannot easily guarantee first-class stable IDs, uniform contracts, mandatory capability declarations, constrained syntax, canonical semantic diffs, and one coherent machine protocol. **HYPOTHESIS:** A language owns syntax, semantics, metadata, compiler diagnostics, and source transformations together; external tools remain optional, partial, or bypassable.

**Choice: own language, but narrow its mission.** **RECOMMENDATION:** TML should exist only if it delivers guarantees unavailable as an enforced Rust profile. Rust-profile side wins if voice B can show equivalent stable references, checked authority boundaries, contract diagnostics, and model feedback loop without compiler forks or pervasive annotations.

## 3. The premise I would write today

**TML helps models produce and repair correct native programs better than Rust when its compiler gives faster, structured, semantic feedback and enforces stable identity, declared authority, and executable behavioral obligations.**

Three required things:

1. **RECOMMENDATION:** Give stable, machine-addressable identities for definitions and diagnostic targets across renames and refactors.
2. **RECOMMENDATION:** Reject undeclared authority and behavior through checked capabilities, effects, ownership boundaries, and contracts.
3. **RECOMMENDATION:** Give model-facing structured output with exact location, failed rule, counterexample or failing input where possible, and a fast enough validate-repair loop.

**FACT:** Compiler server, structured test output, and documentation tools exist and had measured uptake. (file 03, P-06) **FACT:** Smallest-test first run takes about eight seconds, mostly regenerating library code. (file 03, P-05)

## 4. What follows for what exists

| Item | Classification | Reason |
|---|---|---|
| Renamed vocabulary | OUTSIDE premise | **FACT:** Cosmetic synonyms add translation burden; only ambiguity-driven forms have stated grammar value. (file 02, G-042) |
| Second object model, classes | OUTSIDE premise | **HYPOTHESIS:** It adds language surface without advancing identity, authority, contracts, or feedback. |
| Two code generators | NEUTRAL | **FACT:** Current LLVM generation is partial and has two generators. (file 03, P-05) Keep only while consolidation protects correctness. |
| Own native backend | OUTSIDE premise | **HYPOTHESIS:** Backend replacement does not prove model-programming premise. Freeze until core guarantees work. |
| Breadth of `lib/std` | OUTSIDE premise | **FACT:** `lib/std` spans fifty top-level entries. (file 03, P-04) Freeze breadth; retain only dependencies needed for premise demonstrations. |
| AI group: CUDA, LoRA, inference | OUTSIDE premise | **HYPOTHESIS:** Domain libraries do not establish model-authored-code reliability. |
| Database group | OUTSIDE premise | **FACT:** Real TML database application was abandoned and rewritten in Rust. (file 03, P-05) Freeze new drivers and parity work. |
| HTTP group | OUTSIDE premise | **HYPOTHESIS:** HTTP breadth is product scope, not premise proof. |
| Package manager | NEUTRAL | Needed eventually for usable language, but not before core premise evidence. |
| Self-hosting | OUTSIDE premise | **FACT:** Self-hosted compiler is frozen. (file 03, P-02) It proves implementation capability, not model advantage. |
| Compiler model server and structured output | REQUIRED | **FACT:** These exist specifically for models and show measured uptake. (file 03, P-06) |
| Contracts | REQUIRED | **FACT:** Partial implementation exists. (file 03, P-01) They provide checkable behavioral claims. |
| Effects and capabilities | REQUIRED | **FACT:** No implementation found. (file 03, P-01) They are core enforceable authority boundaries. |
| Stable IDs | REQUIRED | **FACT:** No implementation found. (file 03, P-01) They are core exact-reference mechanism. |

## 5. A rule against random features

A feature enters queue only if it strengthens stable identity, checked authority, executable obligations, or model feedback.  
It must have one compiler-checkable success condition and one failure diagnostic.  
It must work on same compiler path used for user programs.  
It must name one existing task or user workflow it improves.  
Otherwise reject or defer until premise need is shown.

| P-07 group | Decision | Condition |
|---|---|---|
| Native backend, 13 tasks | DEFER | Admit only work needed to make required semantic checks or same-path model feedback reliable. |
| AI, 6 tasks | REJECT | No direct premise link. |
| Databases, 4 tasks | REJECT | No direct premise link. |
| HTTP, 4 tasks | REJECT | No direct premise link. |
| Package manager, 2 tasks | DEFER | Admit after minimal language workflow needs dependency distribution. |
| C++ subset front end, 1 task | REJECT | Different product. |
| Automatic parallelisation | REJECT | No direct premise link. |
| Cross-compilation | DEFER | Admit only if measurement requires target portability. |
| Self-hosting | REJECT | Frozen and outside premise. |
| Cranelift backend | REJECT | Duplicates backend scope without premise proof. |

## 6. Cheapest way to find out you are wrong

**RECOMMENDATION:** Run matched repair tasks through local gateway models: same small broken programs, same tests, equal iteration budget, TML compiler server versus Rust toolchain. Score completed repairs, invalid outputs, and elapsed validate-repair cycles. Use tasks limited to syntax, rename repair, contract failure, and forbidden capability attempt.

**Prediction:** TML condition should exceed Rust condition by at least **10 percentage points** on correct repairs, or reduce median validation cycles by at least **20 percent**, for tasks exercising TML-only guarantees. These are decision thresholds, not observed facts.  
**Wrong result:** If TML fails both thresholds across participating model families, premise sentence is false enough to stop claiming language advantage.  
**Main confound:** Models know Rust far better than TML; measure both cold TML use and TML use with provided language reference and server tools.  
**FACT:** No cross-language model-writing measurement exists today. (file 02, G-041) **FACT:** Several model families can be called through local gateway, per request.

Attachments frame syntax and semantic pillars as competing choices. They are not: simple syntax is useful hygiene, but cannot carry premise alone. They also omit migration cost: restoring IDs, capabilities, and contracts needs a coherent semantic design, not isolated keywords or parser features.
