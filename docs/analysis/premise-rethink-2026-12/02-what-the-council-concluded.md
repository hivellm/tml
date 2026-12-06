# 02 — What the council concluded

**Question, from the owner (2026-12-06, translated):** "Looking at the
material, does the initial concept of the language make sense? Do an analysis
with all the AIs, so that we go back to thinking about the premise and stop
just adding features at random."

**How it was run.** Six voices answered the same six questions without seeing
each other (round 1, 03:01 to 03:03), then read all six answers, criticised
them and voted on the open points (round 2, 03:05 to 03:07). The points still
open went to Jev as discrete choices with the options the voices actually
split on (03:08). Voice B wrote its answers before reading the others' in both
rounds. The requests, every answer and Jev's reply are in `council/`.

| Voice | Model |
|---|---|
| A | kimi/kimi-k3 |
| B | the Claude session that works in the repository; it wrote the requests and the facts file |
| C | cx/gpt-6.1-sol |
| D | cx/gpt-6-astra |
| E | kimi/kimi-k2.6 |
| F | cx/gpt-5.6-terra |
| Jev | jev-latest: probabilities for discrete choices, no text |

Nothing was measured, built or run for this analysis, except one check: a Rust
toolchain is installed on the machine (rustc 1.97.1, cargo 1.97.1).

## 1. Does the initial concept make sense?

**Yes for one half of it, no for the other. All six voices say so.**

- The half that makes sense: a toolchain that gives a model verdicts a machine
  can check. In the first README these were the declared effects and
  capabilities, the contracts and the stable IDs.
- The half that does not carry the premise: that models write better code in a
  syntax made for them (LL(1), one meaning per token, a vocabulary of its
  own). No voice lets it carry the premise and no voice defends the synonym
  renames.
- Jev, asked the two readings separately: the concept makes sense as a
  checkable toolchain 0.61; as a syntax for models 0.24.

Round 1, claim by claim:

| Claim of the first README | A | B | C | D | E | F |
|---|---|---|---|---|---|---|
| a. Models need something different from humans | partly | partly | unsupported | unsupported | unsupported | partly |
| b. LL(1), one token one meaning | obsolete, unsupported | partly | partly | partly | partly | partly |
| c. Explicit over implicit | unsupported | partly | partly | partly | partly | partly |
| d. No macros | sound | sound | partly | partly | sound | sound |
| e. Stable IDs | sound | partly, as a service | sound | sound | partly | sound |
| f. Effects and capabilities | sound | sound | sound | sound | sound | sound |
| g. Contracts | sound | sound | partly | partly | sound | partly |
| h. Rust's semantics under another surface | partly; synonyms wrong | wrong as implemented | unsupported | partly | wrong as implemented | partly |

Points made about single claims that the others took up:

- Claim a: what a model lacks is not a different grammar. It is a fast and
  true answer about whether the code is right (C, D, E, B, from their own
  experience of writing code; a hypothesis about models in general).
- Claim b: nobody has counted how often a model writes Rust that does not
  parse. If that is close to never, the claim answered a question nobody
  asked (E).
- Claim g: a contract written by the same model can repeat the same wrong
  requirement, so a passing contract proves little by itself (D). The
  toolchain must say which obligations it proved, which it checked while
  running, and which it did not check; an unchecked one must never read as
  satisfied (D, taken up by B and E). Today `post(result):` is accepted and
  ignored (facts file, P-01).
- Claim h: the project took Rust's semantics and renamed the words. Keeping
  the semantics is defensible; renaming `Option`, `Result`, `trait` and
  `clone` removes no ambiguity and works against what every model was trained
  on (A, B, E, F; C and D call it unsupported instead of wrong).

## 2. What all six agree on

1. The premise has to be a measurable advantage over Rust with comparable
   tools, counted in programs that an independent check finds correct. A
   syntax claim is not a premise.
2. None of the 34 feature tasks in the queue is admitted as a feature. The
   project's own native backend, the AI group (CUDA, LoRA, inference), the
   second object model (classes) and self-hosting are outside the premise for
   every voice. New database drivers, HTTP work and the package manager wait
   for a concrete need.
3. The base comes first. A verdict from a toolchain whose results change
   between two identical runs means nothing (facts file, P-05). Required: one
   reliable path that builds user programs, a named set of tests that must
   pass, and no verdict that is false.
4. What is required by the premise is not thereby the next thing to build
   (C, D). Contracts are finished small and honestly first; effects and
   capabilities come after the base is reliable, starting with a few concrete
   boundaries.
5. Structured output made for models is required, and the server that carries
   it is kept: these are what models were measured using. C and D add that its
   place inside the compiler is not an advantage in itself.
6. The first experiment is a paired trial of TML against Rust on small tasks
   with hidden tests, through the paths that build user programs.

## 3. Where they split

| Point | A | B | C | D | E | F | Jev |
|---|---|---|---|---|---|---|---|
| Vehicle | tools on Rust first; TML as challenger | own language, narrowed | tools on Rust first | tools on Rust first | own language, narrowed | own language, narrowed, while it proves better | tools first 0.88 |
| Is that split about work in the next three months? | mostly a label | a label until the base is reliable | real | real, in later budget | mostly a label | real | not asked |
| What a loss of TML in the trial today means | stop, after one repetition | a baseline only | pause; stop after confirmation | stop the investment | stop if Rust is ahead in every family and TML's losses come mostly from defects of the base | stop after two trials | a baseline only 0.77 |
| Expected result of that trial | Rust ahead | Rust ahead | TML not ahead | TML ahead by one | Rust ahead | TML ahead by one | not asked |
| Vocabulary | alias | test, then alias | freeze and test | freeze and test | restore | alias | test first 0.57; alias now 0.42; restore now 0.01 |
| Stable IDs | now, as a service | later | later | later | later | now, after the repairs | later 0.78 |
| Does the admission rule cover the stabilisation tasks? | partly | yes | yes | yes | yes | yes | yes 0.89 |
| May the trial send its task programs to the models through the gateway? | yes | yes, tell the owner | only with the owner's explicit leave | not without it | yes | yes, if nothing secret | not asked |

**The vehicle.** Three voices and Jev put tools on a language models already
know first, and keep TML as a challenger that resumes as a language only if it
wins a matched trial (A, C, D; Jev 0.88). Three keep TML as a language of its
own, narrowed to checked contracts, effects and the feedback loop (B, E, F).

- The strongest argument for tools first: the only thing measured so far is
  the feedback loop, and a faster loop does not need a new language (A). An
  advantage that comes only from a better test runner or clearer messages is a
  reason to export the tools, not to maintain a language (D).
- The strongest argument for a language of its own: effects cannot be
  enforced through a standard library that ignores them, and only the owner of
  the whole stack can make them mandatory (B, E, F). C and D answer that a
  restricted profile of Rust could refuse every call it does not know.
  EXTERNAL (unverified): nobody checked what Rust's tools can enforce.
- A, B and E say the first months hold mostly the same work on either line:
  close the feature queue, make the base reliable, run the trial. The lines
  part when the first checked feature is built, inside the TML compiler or as
  a checker on Rust. C, D and F say the difference is real from the start: on
  the tools line TML gets only the repairs its acceptance set needs.

**What a loss means.** Four of six voices expect that TML will not be ahead in
a trial run on what exists today (A, B, C, E). Five voices name a result of
that trial on which they would stop or pause the language: A, C, D and F if
TML is not ahead, at once or after a repetition; E if Rust is ahead in every
family and TML's losses come mostly from defects of the base. Voice B and Jev
(0.77) read a loss as a baseline: it measures how well models know Rust and
how broken TML's base is, because the features the premise rests on do not
exist yet. This decides the fate of the language, and only the owner can fix
it, before the trial is run.

## 4. The premise in one sentence

All six wrote a sentence of the same form in round 2. Merged by voice B:

> For the same tasks, models and budgets, TML yields more independently
> verified correct programs than comparably equipped Rust, in no more round
> trips, because its compiler checks declared contracts and effects and
> answers fast.

C, D and F leave the "because" out and state the outcome only. E adds "syntax
contributes nothing measurable". A adds stable identity to the list.

## 5. The rule against random features

Merged from the six round-2 rules, which differ in wording and not in
content. A change enters the queue only if all five hold:

1. It names the task a model was doing and the failure it removes, with an
   example that can be repeated, or the false verdict it corrects.
2. It names the number that will move and the threshold, on a named set of
   programs.
3. It shows that no cheaper repair, existing tool or change to the
   documentation removes the same failure.
4. It runs on the path that builds user programs, with tests of what is
   supported, refused and unsupported, and with a status line that is true the
   day it lands.
5. While the named set of tests is red, only what makes it pass enters, plus
   bounded measurements that a decision waits for. Parity, breadth, novelty
   and "AI" are not reasons.

Five voices and Jev (0.89) apply it to the 20 tasks of the stabilisation line
too: a new allocator or a SIMD hash map is not admitted by its label. A
correctness defect qualifies with a reproduction and a regression test; it
needs no speed figure (A, D).

Applied in round 1 to the 34 feature tasks (facts file, P-07):

| Group | Tasks | Result |
|---|---|---|
| Own native backend | 13 | rejected by five voices, deferred by F |
| AI: CUDA, model loading, inference, LoRA, distributed, serving | 6 | rejected by all six |
| Databases | 4 | new drivers and ORM parity rejected by five, deferred by E; performance deferred until a running application needs it |
| HTTP | 4 | rejected or deferred; the open throughput regression counts as a defect, not a feature (A, E) |
| Package manager | 2 | deferred by all six until an outside user or a concrete need exists |
| Front end for a subset of C++ | 1 | rejected by all six |
| Automatic parallelisation | 1 | rejected by five, deferred by A |
| Cross-compilation | 1 | deferred by four until a target is named, rejected by two |
| Self-hosting | 1 | stays frozen for all six |
| Cranelift backend | 1 | rejected by four, deferred by A and C |

Jev, asked whether all 34 should leave the queue and return one by one under
the rule: 0.79.

## 6. The first experiment

Common to the six round-2 designs:

- Small tasks, between 4 and 12, all within what both languages compile
  today: repairs of a broken program (C, D, F), programs written from a
  specification (B), or both (A, E).
- Arms: TML and Rust, each through its ordinary build and test commands. A
  third arm is open, below.
- One to three model families through the gateway, a fresh context for each
  run, the order of the languages alternated, the same budget of time and
  tool calls, the same kind of reference text.
- Hidden tests and reference solutions prepared before any model runs, by
  someone other than the model under test. A compiler crash or a timeout
  counts against its arm and is not left out.
- Score: programs that pass the hidden tests; then round trips and time.

Open:

- **A third arm with Rust's words**, translated by a script before compiling
  (B, adopted by A; Jev 0.63). It would say how much of the gap is
  vocabulary. C, D and F refuse it: a translated program is not what a user
  builds.
- **What result stops the language**: section 3.
- **Sending the task programs to the model providers.** C and D ask for the
  owner's explicit leave: until now the council sent repository documents,
  not programs written for a trial.
- A's own design, contracts switched on and off inside TML with the same text
  as comments in the control arm, is the cleaner test of the premise. It needs
  `post(result):` to be enforced first, so it comes second.

## 7. The order of work

Merged from the six round-2 lists; the voices that name each item are in
brackets.

1. Name the set of tests and programs that defines "the base works", and
   record its state today (A, B, C, D, E, F).
2. Make that set give the same result twice: the repairs in progress on the
   test runner and on the enum layout (B), the read of freed memory in the
   HTTP route table (A, C, D, E), the results that change between identical
   runs (A, C, D, E), the layout rules that disagree (C, D, E).
3. Run the paired trial against Rust. C would run it once before the repairs
   as a baseline and keep that result separate; F would run it first of all.
4. End the false verdicts: `post(result):` is checked or reported as
   unchecked, with tests of a violated pre- and post-condition (B, E, F; A as
   the first feature admitted under the rule).
5. One path for user programs: freeze one generator now and choose the
   survivor from the data of step 2 (E, F, D); A would choose the older one
   at once. Then the time of a first test run (A, E).

Not on any list: effects and capabilities, stable IDs, any change to the
vocabulary. They wait for steps 1 to 4.

## 8. What voice B was corrected on

- "Effects cannot be enforced on top of Rust" was stated too strongly. A
  restricted profile can refuse unknown calls (C, D). Whether a useful program
  survives such a profile is unknown.
- The arm with Rust's words is a test-only path (F). If the owner wants the
  vocabulary measured, the honest form is an alias in the compiler, tried on a
  branch, or the caveat written next to the result.
- "Later, on evidence" for stable IDs sets a bar that cannot be met before
  users exist (A). The four voices that vote "later" keep that vote.

## 9. Limits of this analysis

- Voice B chose the facts and wrote the questions. Four voices said the
  material leans: it sets the dropped pillars up as the answer (C, D), lists
  the failures of the base and no case of a model writing TML well because
  none was measured (B), reads the owner's position in another project into
  this one (A, E), and names in question 4 the areas it suspects (B).
- The voices are language models judging a claim about language models. What
  they report from their own experience is a hypothesis.
- Five of the six voices come from two model families. Agreement among them
  is not independent evidence. The two Claude voices of the gateway were off
  (expired login).
- The judge model did not drive this analysis: its loop holds one cycle at a
  time and was in the middle of Cycle 5. The same model answered as voice D.
- No effort estimate exists for any item (A).
