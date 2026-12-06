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
