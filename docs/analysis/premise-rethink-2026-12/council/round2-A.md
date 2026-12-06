**Position.** Round 1 convergence on checkable semantics confirms round-1 stance. Vehicle split matters less than it looks: next three months of work nearly identical under both choices. Main update: adopt voice B's vocabulary experiment as first trial; contracts on/off waits until `post:` exists.

## 1. What changed

Changed:
- **Voice B**: vocabulary experiment runs today with script translation, no new feature. My contracts on/off design blocked: `post:` emits no code (file 02, G-040). I adopt B's design as first experiment, mine moves to second slot.
- **Voice D**: contracts written by same model can reproduce same wrong requirement. Sharpens scoring: hidden tests must be author-independent, not model-written. I fold this in.
- **Voice B** again: stable IDs as compiler service, not source syntax. Removes my one hesitation about `@id` strings; service version cheap and safe.

Wrong:
- **Voices B and E**: stable IDs LATER "on evidence". Wrong bar. Name-based patch fragility is already observed failure mode in every codebase; evidence standard they demand (measured TML rename failures) cannot exist before users exist. Service-side IDs cost little, need no syntax.
- **Voices C and D**: freeze spelling, test later. Unnecessary sequencing. B's experiment settles vocabulary in about an hour; freeze-then-test just defers a decision the data can make now.
- **Voice E**: claims pretraining asymmetry cannot be removed on this machine. True but overreached as objection: the aliased-words arm controls familiarity well enough for the vehicle decision.

## 2. The vehicle

(i) Tools on an existing language as default; TML stays as bounded challenger that must earn its cost.

(ii) Next three months, the shared work: run paired trials, finish contracts, build minimal effects checker, fix the broken base (file 03, P-05). Only difference: where contracts and effects land — inside TML compiler, or as Rust linter plus subset profile. So the split is 80% label, 20% placement. Placement decides only after the trial.

(iii) Stop condition: paired trial with matched tooling shows TML at or below Rust on verified completion across two or more model families, repeated once. That result kills the language; export the tools.

## 3. One premise sentence

Merge of A and B: "For the same task and the same model, fewer wrong programs are accepted as correct in TML than in Rust with matched tooling, in no more toolchain round trips, because TML's compiler returns fast machine-checkable judgments: contracts, effects, stable identity." (39 words. Falsifiable by the trial in section 5.)

## 4. One admission rule

Feature admitted only if: (1) it makes toolchain verdict faster or more precise for a model, or (2) it fixes a defect that makes a verdict false; (3) it names the measurement showing it worked; (4) it runs on the production compile path; (5) no second way to do what exists.

Same rule for the 20 stabilisation tasks: **partly**. Performance items (SIMD hash map, new allocator) — yes, full rule, named measurement required. Correctness defects (freed-memory read, nondeterminism, layout splits) — clauses 3 and 5 waived; a crash needs reproduction and regression test, not a speed metric.

## 5. One first experiment

Design (runs today, no new features, under one hour machine time):

1. Twelve small tasks: six write-from-spec, six repair-of-broken-program. All within features the surviving generator compiles; reference solutions verified in both languages first.
2. Arms: (A) Rust with `cargo check`/`rustc` loop; (B) TML as-is; (C) TML source written with Rust words (`Option`, `Result`, `match`, `trait`), script-translated before compile. Arms B and C split the syntax question from the toolchain question.
3. Two or three model families via gateway, fresh contexts, equal budgets: 90 seconds, 5 tool calls per task. Matched prompt docs: short language reference each side.
4. Score: hidden-test pass, iterations to green, wall time. Compiler crashes and timeouts counted as failures, not excluded.
5. Hidden tests written by voice B from spec, never by the model under test (voice D's confound).

**Prediction:** arm A beats arm B by ≥1.3× on iterations-to-green. Arm C closes ≥60% of that gap.

**Stop the language:** arm C still loses to arm A by ≥1.3× across families — then syntax is not the drag, and the checkable pillars (which do not exist yet) must carry everything; given the base state (file 03, P-05), that bet is not fundable.

**Continue, narrowed:** arm C within ~20% of arm A — familiarity was the tax, vocabulary fix recovers it, build contracts and effects.

**Gateway:** acceptable. Owner already sends repository documents through it; twelve small synthetic task programs carry no secrets beyond that. One check first, per voice D: confirm the gateway path keeps traffic where the project's rules allow.

## 6. Order of work

Given P-05 (225 of 2,036 test files failing, nondeterminism, memory defect, ~8 s smallest test):

1. Define named acceptance set: the test files that must pass; everything else marked known-red. No verdict means anything until this exists.
2. Fix freed-memory read in HTTP route table (file 03, P-05, G-180), with regression test.
3. Hunt and fix nondeterministic outcomes; acceptance set must be green twice in a row.
4. Converge on legacy generator (≥99.5% of test files, file 03, P-05); retire other behind a flag.
5. Cut test latency: cache library regeneration, which P-05 names as the bulk of the ~8 s; target toward the ~2 s projection (file 02, G-044).

Contracts `post:` enforcement is item six — first feature, admitted under the rule.

## 7. Two votes

Vocabulary: **ALIAS** — accept both; cheap, unblocks arm C without breaking existing code.

Stable IDs: **NOW** — service-side, no source syntax; the one durable-addressing piece the premise needs.
