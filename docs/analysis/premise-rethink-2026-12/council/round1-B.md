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
