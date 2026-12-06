# Rethinking the premise — December 2026

**Asked by the owner on 2026-12-06** (translated): "Looking at the material,
does the initial concept of the language make sense? Do an analysis with all
the AIs, so that we go back to thinking about the premise and stop just adding
features at random."

"The material" is the review of the premise written the day before:
`docs/analysis/general-review-2026-12/03-premise-then-and-now.md`.

## Files

| File | What it holds |
|---|---|
| [01-what-exists-today.md](01-what-exists-today.md) | The facts given to every voice: how the project describes itself, its size, what the language and the libraries hold, the state of the base, the queue of tasks, what the council said in Cycle 1. P-01 to P-08; nothing measured for it |
| [02-what-the-council-concluded.md](02-what-the-council-concluded.md) | The result: where the six voices agree, where they split, Jev's reading of the splits, the proposed premise, the rule against random features, the first experiment, the order of work, and the limits of the analysis |
| `council/round1-request.md`, `council/round1-A.md` to `-F.md` | Round 1: the request with its three attachments (the first README of 2025-12-21, the review of the premise, the facts file) and the six independent answers |
| `council/round2-request.md`, `council/round2-A.md` to `-F.md` | Round 2: each voice on the six answers, with its votes on the open points |
| `council/jev-splits.json` | The open points put to Jev, and its probabilities |

The `.meta.json` file next to an answer records the model that gave it, the
time it took and the token counts.

## The answer in short

1. **The initial concept makes sense in one half.** A toolchain that gives a
   model verdicts a machine can check: declared effects and capabilities,
   contracts, a fast and structured answer. All six voices call that half
   sound. It is the half that left the README between December 2025 and
   February 2026.
2. **The other half does not carry it.** That models write better code in a
   syntax made for them was never measured, and no voice defends the renamed
   words (`Maybe`, `behavior`, `when`). It is the half the project built.
3. **Nothing in the feature queue follows from the premise.** None of the 34
   feature tasks is admitted by any voice.
4. **The base comes before any new idea.** A verdict from a toolchain whose
   results change between identical runs is worth nothing.
5. **The voices split three against three on the vehicle**: a language of its
   own, narrowed to what can be checked, or tools on a language the models
   already know, with TML kept as a challenger. Jev leans to the second
   (0.88). Every voice ties the answer to a paired trial against Rust, which
   can run now.

## Decisions for the owner

| # | Decision | What the council offers |
|---|---|---|
| 1 | The premise, in one sentence | "For the same tasks, models and budgets, TML yields more independently verified correct programs than comparably equipped Rust, in no more round trips, because its compiler checks declared contracts and effects and answers fast." All six wrote a sentence of this form |
| 2 | The feature queue | The 34 feature tasks leave the queue; each returns only through the five-line rule of file 02, section 5. Six voices; Jev 0.79 |
| 3 | The same rule for the stabilisation tasks | Yes: five voices and Jev (0.89). A label admits nothing |
| 4 | The vehicle | Split three against three; Jev 0.88 for tools first. The work of the first months is mostly the same on both lines |
| 5 | The paired trial against Rust | Six voices propose it. It sends small programs written for the trial, and the compilers' messages, to the model providers through the gateway: two voices ask for the owner's explicit leave |
| 6 | What result of that trial stops the language | Five voices would stop or pause on a loss; voice B and Jev (0.77) read a loss today as a baseline, because what the premise rests on is not built yet. To be fixed before the trial runs |
| 7 | The renamed words | Measure first (three voices; Jev 0.57), accept Rust's words next to them now (two), or restore Rust's words (one). Nobody wants them to stay the only spelling without a test |
| 8 | Stable IDs | Later, as a service of the compiler and never written by hand in the source (four voices; Jev 0.78) |

Nothing here is decided. No task was created, removed or changed.
