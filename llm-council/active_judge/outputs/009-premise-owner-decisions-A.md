**Position.** The record supports only one version of the founding premise: an LLM writes TML by trial against the toolchain, so the product that matters is a fast, truthful feedback loop — not the syntax. The syntax thesis is unmeasured (FACT: file 03, G-041) and one part of it (vocabulary renames) plausibly cuts the other way. The owner should decide the project's identity first, because D1–D4 all inherit their answer from it; everything else this cycle should be cheap, reversible, or deferred.

---

## 1. What files 03 and 04 got wrong or missed

**Stale evidence presented as current.**

- G-044's 37-second test latency and the `test`-over-`check` preference come from April data (`docs/papers/llm-ir-debugging`). April predates the entire July stabilization line (v0.3.83–0.3.90). The latency figure may still hold, but the paper itself flags it as one model family, one developer, observational. Voice B should re-measure test latency on current HEAD before any decision leans on it.
- G-071's adherence numbers (25.3%, 11.1%, 15.5%) are the same April dataset. Useful as a historical pattern, not as a description of July behavior.
- G-043's counter-records are mostly earlier documents, as the file itself admits. The "183K → 8K" item in `docs/ROADMAP.md` proves a regression was logged, not what current throughput is. The "struct code 4–15× slower" figure predates the July memory-model fixes; re-running the benchmark suite is a one-command check and should happen before the README decision, since it changes which claims are false.
- G-064 correctly notes the dispatcher false-green bug was fixed in v0.3.83, but the finding's framing ("a green test run did not mean the tests passed") reads as ongoing. The residual live risk is narrower: link failure reporting zero tests with exit 0 (file 02, G-029), and CI never running the TML suite. The file should have separated fixed causes from live ones.

**Causal overclaims.**

- G-042's title says the rename "removes no ambiguity," while its own body (citing L-08:154) says `[T]` and `do(x)` do remove real ambiguity. The claim survives only for the synonym renames (`Maybe`, `Outcome`, `behavior`, `lowlevel`), and the harm side rests on one anecdote (an agent writing `match`) plus the T3 translation table's existence. That is a hypothesis about pretraining interference, not a measurement. No frequency data on rename-induced errors exists anywhere in the record.
- G-045/G-068 present UzDB's abandonment as proof that "breadth exceeded foundation readiness." UzDB is one application; the rewrite in Rust may conflate memory-model bugs, tooling gaps, and ordinary project failure. The direction is plausible; the single data point cannot carry the causal weight the file puts on it.
- G-066's link between rule T0 ("never mark blocked") and the 14-phase non-convergence is labeled INFERRED, correctly — but it is the file's most quotable claim and should travel with that label attached.

**Missed.**

- Neither file questions whether the three dropped pillars (contracts, effects, stable IDs) were good designs. G-040 and G-046 assume the owner's December 2026 statement validates the first README; but a return to those pillars has never been costed, and no evidence shows contracts would have caught the actual defect classes that hurt the project (K001 invalid IR, layout bugs, move tracking). The strongest argument for them is that they give the toolchain something true to say; the strongest against is that the project demonstrably cannot keep one implementation of meaning consistent (G-062, G-063), let alone a second specification layer.
- Neither file checks whether `scripts/known-failures.txt` (36 entries) was re-verified after v0.3.90. The stabilization fixes (strict moves, atomics, exhaustiveness) landed while the list grew; some entries may now pass. One command answers this.
- Neither file prices the 135-day idle period: the human and model context that produced July's decisions is decaying, which argues for smaller, better-recorded next steps regardless of which decisions are taken.

---

## 2. Ordered owner decisions

**Decision 1 — Identity: what is TML for? (Decide now; gates everything else.)**

- **Option A — Syntax-first LLM language (current README):** keep the pitch as written. Requires running the G-041 experiment, since the pitch's core claim is unmeasured and the README asserts it as fact.
- **Option B — Feedback-loop-first:** the premise is that a fixed toolchain acts as ground truth for a model (matches the owner's recorded December 2026 position, G-046). Implies investment in test speed, precise diagnostics, and eventually machine-checkable contracts — not in more syntax.
- **Option C — Drop the LLM framing:** compete as a systems language on merit. Cheapest, but abandons the only differentiator and leaves 2,116 commits of design rationale without a thesis.

**RECOMMENDATION: B, conditional on the owner accepting one measurement obligation (below).** The only usage data that exists (G-044) supports B; nothing measured supports A. If the owner will not fund even the cheap experiment, choose C, because an unmeasured A is the current state and it is producing front-door claims the repository contradicts.

**Decision 2 — Front-door truth (Decide and execute now; independent of Decision 1).**

The README's "100% functional (beta)", "strictly LL(1)", "Rust-parity", "work-stealing executor", and incremental-architecture claims are each contradicted inside the repository (G-043). **RECOMMENDATION: rewrite the README to state what is verified, move aspirations to a clearly labeled roadmap section, after voice B re-runs the benchmark suite so the performance line reflects current code rather than a pre-July document.** This is documentation work, hours not weeks, and in a project whose audience reads docs as ground truth it has the highest value-per-effort of anything on the table. Accepted risk: a more honest README makes the project look smaller than its marketing; that is the correct trade.

**Decision 3 — Semantic spine (July D1: hardened AST vs MIR). (Decide direction now; no new construction.)**

Given G-062 (two code generators, two dead MIR builders still compiled) and G-067 (a decision reversed in 67 minutes because its premise about which path the test framework uses was false), the binding constraint is not which layer is theoretically better but that the project cannot maintain two. **RECOMMENDATION: commit to one semantic path — the one user programs actually take today — and treat the other as legacy to be checked against it, then retired. Do not build any third meaning-carrying layer.** The smallest concrete check before committing: voice B confirms via `scripts\build.bat`'s inputs whether `compiler/src/mir/hir_mir_builder.cpp` (818 lines, called dead by L-126) is still compiled, and greps which codegen path the test binary exercises. That check is minutes and prevents a repeat of G-067.

**Decision 4 — July D4 vocabulary. (Decide after one cheap experiment; default keep.)**

Renaming back costs edits across 152,895 lines of library and 1,673 markdown files; keeping costs a permanent translation table (T3). **RECOMMENDATION: keep the renames unless the experiment below shows a large, consistent error-rate difference on renamed constructs specifically.** Threshold that would flip me: models produce ≥2× more first-attempt errors on renamed constructs (`Maybe`/`Outcome`/`behavior`/`when`) than on equally novel but conventionally named constructs across ≥3 model families. Anything smaller is noise against the migration cost.

**Decision 5 — July D2 (class layer) and D3 (decorators, quote, @simd). (Defer explicitly.)**

Both are feature-surface decisions on a foundation still carrying 36 known-failures entries and no release tag. **RECOMMENDATION: defer both until the acceptance task `phase28a` (a real application built on TML) has at least one checked item.** Record the deferral in `.rulebook/decisions/` so the queue stops inviting the next model to pick it up (G-068's mechanism). The one D2-adjacent question worth a line now: whether new library code may use classes. Recommend "behaviors only for new code" as a rule, zero implementation cost.

---

## 3. Measuring the LLM advantage (the G-041 experiment, smallest form)

**RECOMMENDATION:** ~10 small tasks (a parser, a ring buffer, a JSON round-trip, etc.), each attempted fresh by at least 3 model families, once in TML and once in Rust, scored by the respective compilers: iterations to green, syntax-error count per attempt, tokens with a real tokenizer. This is a manual protocol driven by the owner/voice B through existing sessions, not new infrastructure; it fits the one-hour-per-step constraint if run in batches. **Prediction:** TML will not beat Rust on first-attempt error rate for any model family; the training-data disadvantage (G-041 line 228) dominates syntax effects at this scale. I am wrong if ≥2 of 3 families show ≥30% fewer syntax errors in TML.

For stable IDs/effects/contracts specifically: **do not re-add language features now** (multi-week, and the premise limit applies). If Decision 1 lands on B, the smallest honest step is compiler-generated stable IDs in diagnostic output — metadata, no syntax change — which tests whether models actually exploit them before any grammar work.

---

## 4. Checks voice B should run before the next round (minutes each)

1. Re-run the benchmark suite; compare against the "4–15× slower struct code" figure. Decides whether the README's performance claim needs a rewrite or just a citation.
2. Run the full TML suite and compare failures against `scripts/known-failures.txt`'s 36 entries. Establishes the current true defect set.
3. Confirm `hir_mir_builder.cpp` and the second dead MIR builder are still in the build graph.
4. Re-measure median `tml test` latency on current HEAD to refresh G-044's stale 37 s.

## 5. What would change my recommendations

- Benchmark re-run showing Rust parity on the standard suite → the README decision shrinks to wording, and Option A becomes more defensible.
- The G-041 experiment showing a large TML syntax advantage → reverse Decision 4, invest in syntax, reconsider Option A.
- Evidence that contracts would have caught the K001/layout defect classes (e.g., a retrospective on the 18 known-failure K001 entries) → promote contracts from deferred to the top of the post-stabilization queue.
- Discovery that the two code generators have already diverged in observable behavior on the test corpus → Decision 3 becomes urgent, not directional.

**Accepted risks.** Deferring D2/D3 keeps 48 pending tasks inviting scope creep; mitigated by recording the deferral. Choosing premise B bets the project on toolchain quality — the same area with the worst duplication record (G-061..G-063). Keeping the renames keeps a daily translation tax on every future model session. All three risks are smaller than the alternative of deciding on stale or unmeasured evidence.
