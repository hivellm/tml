# Round 2 — voice B (the Claude session in the repository)

Written on 2026-12-06 at about 03:10, after reading the five round-1 answers
and before reading any round-2 answer. Same seven headings as
`round2-request.md`.

## 1. What changed

Changed my position:

- **C and D: the rule applies to the stabilisation line too.** My rule let
  anything in that "makes the acceptance set pass". A new allocator and a SIMD
  hash map sit under that label and do neither (FACT: Attachment 3, P-07).
- **D: an obligation the toolchain does not check must never read as
  satisfied.** FACT: `post(result):` is accepted, type-checked and ignored
  (Attachment 3, P-01). For a premise built on the toolchain's verdict that is
  a false verdict, and it is cheap to end. I had it under "finish contracts";
  it belongs near the top of the order of work.
- **E: nobody counted how often a model writes Rust that does not parse.** If
  the rate is near zero, claim b answered a question nobody asked. The first
  experiment can count it at no extra cost.

Wrong, in my reading:

- **C and D: a paired trial against Rust on what exists today as a verdict on
  the premise.** The features the premise rests on do not exist yet (FACT:
  P-01), so that trial measures the familiarity gap and the defects of the
  base. E predicts Rust wins it. It is worth running as a baseline, the size
  of the gap the checkable features would have to close. It cannot say
  "continue", and it can say "stop" only at an extreme.
- **A: converge on the older generator and retire the other, now.** Which one
  survives needs their coverage and defects judged first (D says so). The
  older one holds the duplicated layout rules (FACT: P-05).
- **A and F: stable IDs as required work.** E's condition is the right one:
  build them when patching by name is shown to fail.

## 2. The vehicle

(i) TML stays a language only as the carrier of checked contracts and effects;
as Rust with other words it has no reason to exist.

(ii) For the next three months the two choices ask for the same work: close
the feature queue, make one build path and the test gate trustworthy, run the
baseline trial. They part afterwards. "Own language" then designs the smallest
effect check and finishes contracts in TML. "Tools first" then builds the
checker for Rust and leaves TML frozen. Until the base is trustworthy the
split is about a label.

(iii) I would tell the owner to stop if the named acceptance set cannot be
made to pass within a budget the owner fixes in advance, or if, once contracts
are enforced, a trial with them on and off (A's design, with the same text as
comments in the control arm) shows no fewer wrong programs accepted.

## 3. One premise sentence

"Same task, model and budget: fewer wrong programs pass as correct in TML than
in comparably equipped Rust, in no more round trips, because the compiler
checks declared contracts and effects and answers fast." (34 words)

## 4. One admission rule

1. Name the model task and the reproducible failure the change removes, or
   the false verdict it corrects.
2. Name the number that will move and its threshold, on a named set of
   programs.
3. Show that no repair, existing tool or documentation change removes the same
   failure.
4. It runs on the path that builds user programs, adds no second way to do
   what exists, and lands with a status line that is true that day.
5. Nothing enters while the acceptance set is red, except work that makes it
   pass. Parity, breadth and "AI" are not reasons.

It applies to the stabilisation line as well.

## 5. One first experiment

- **Tasks:** 12 small programs with hidden tests, written from a short
  specification; nothing that needs a library the base cannot carry.
- **Arms:** (1) Rust with `cargo check` and `cargo test`; (2) TML as it is,
  with the compiler's check and test; (3) TML in which Rust's words are
  accepted, translated by a script before compiling. Same models, same
  reference text, the same budget of three round trips.
- **Score:** programs passing the hidden tests; round trips used; programs
  that fail to parse at the first attempt, per arm (E's base rate).
- **Prediction:** Rust passes at least 1.5 times as many as arm 2. Arm 3 is
  ahead of arm 2 by 15 percentage points or more at the first attempt.
- **"Stop the language" by this trial alone:** arm 2 and arm 3 both pass
  fewer than half of what Rust passes.
- **"Continue, narrowed":** this trial cannot say it. It gives the size of
  the gap and the share of it that the vocabulary explains.
- **Gateway:** acceptable. The task programs are written for the trial and
  hold nothing of the owner's; the owner should still be told before it runs.

## 6. Order of work

1. Finish the two repairs in progress so that the test gate tells the truth:
   the runner's reading of a test program's output, and the enum layout
   repair that waits for acceptance.
2. Name the acceptance set: which suites and which programs define "the base
   works", and take everything else out of the default run.
3. End the false verdicts: `post(result):` is either checked at run time or
   refused; the same for the other forms the compiler accepts and ignores.
4. Run the first experiment.
5. Close the feature queue on paper: the 34 tasks move to a list of "not
   admitted" with the rule that would readmit each. Only then design the
   smallest effect check.

## 7. Two votes

Vocabulary: FREEZE-AND-TEST, the test being arm 3 above; then ALIAS if arm 3
is ahead by the threshold. Stable IDs: LATER.
