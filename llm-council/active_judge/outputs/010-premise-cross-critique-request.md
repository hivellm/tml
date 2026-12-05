# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It has been idle since 2026-07-23, at
v0.3.90, in the middle of a stabilisation effort ("ERA 0").

## This debate

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the debate recommends, with evidence.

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

# Request from the judge

Question B only; Question A stays closed. Critique attached proposals once. Answer within 7000 characters. Label facts with sources, hypotheses and recommendations. Identify strongest objection to each major choice: project identity/claim policy, stabilization scope, LLM validation, pillar disposition, D1 semantic authority, D2 classes, D3 decorators/quote/@simd, D4 vocabulary. State final recommendation and meaningful dissent, with separate owner decisions rather than bundled authorization. Correct these potential errors explicitly: missing lexer keywords cannot prove absent metadata or equivalent mechanisms; missing release tags cannot prove absence of bisectable commits; whole-language comparison cannot isolate vocabulary; historical benchmark/document claims are not current measurements; full suite or benchmark runs cannot be assumed cheap. E's branch/restoration proposal is not authorized: preserve checkout, no branch switching or destructive git operations. No publication, subsystem freezing/retirement, changed goals or multi-week work may be authorized by debate. Do not infer owner intent from another project. Consider whether F's semantic-spine-first and C/D's shared-authority approach differ substantively or only in wording; preserve actual disagreement. Rank smallest code-read checks B needs for recommendations, not broad new experiments. Proposed experiments remain unapproved until independent predictions, same-machine/input baseline, metric and thresholds exist. Do not request external model-generation experiments without owner authorization. No new topic or repeated architecture selection. Output compact recommendation matrix plus factual corrections and dissent.

---

# Attachment: llm-council/active_judge/outputs/009-premise-owner-decisions-A.md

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


---

# Attachment: llm-council/active_judge/outputs/009-premise-owner-decisions-C.md

**RECOMMENDATION —** Treat TML as an experimental language whose next justification must come from demonstrated usefulness and reliable semantics, not feature breadth or claimed LLM advantage. Decide its intended value and acceptance evidence now; defer architectural commitments until small checks establish what current user-program path does.

**HYPOTHESIS —** TML may remain viable as a focused language-and-toolchain experiment, but supplied evidence does not establish production readiness or an advantage over existing languages. It also does not establish that repair requires replacement.

## Owner decisions needed now, in order

### A. Choose what success means, and separate aspiration from front-door claims.

**FACT —** Founding README promised LLM-oriented syntax, stable IDs, effects/capabilities and contracts; subsequent documentation dropped several promises without a recorded decision found by reviewers. Current papers explicitly acknowledge missing experimental validation of LLM syntax advantage. README nevertheless asserts significantly fewer syntax errors. These are documented statements and search findings, not proof that omitted mechanisms exist nowhere. [File 03, G-040, G-041.]

**RECOMMENDATION —** Owner should choose among:
- An LLM-oriented research language, judged by measured authoring outcomes.
- A general-purpose language, judged by useful applications and dependable behavior.
- An experimental platform, with no comparative superiority claim.

These goals can coexist, but owner should name which one governs trade-offs. Pending that choice, use experimental-platform status as a working assumption, not an alteration of project goals.

**RECOMMENDATION —** Authorize a proposed claim ledger, not publication. For each front-door claim, record current wording, supporting run or code location, limitations and proposed replacement. Unsupported claims should become goals or qualified observations after owner approval.

**FACT —** Dossier lists counter-records for functionality, parsing, performance, incremental compilation, HTTP throughput and executor claims. Most counter-records derive from earlier documents rather than fresh execution. [File 03, G-043; file 04, G-073.]

**RECOMMENDATION —** Smallest check should select one consequential claim, trace its active implementation and compare wording with actual scope. Executor scheduling or persisted query kinds would avoid a broad benchmark campaign. Do not extrapolate one checked claim to every README statement.

**RECOMMENDATION — Accepted risk:** Choosing a narrower description may reduce apparent ambition. Keeping unsupported wording risks directing both users and future agents toward false assumptions.

**RECOMMENDATION — Position change:** Retain a comparative claim only when a reproducible, relevant comparison supports its stated scope. Retain a functionality claim only after owner defines what “functional” covers and supporting acceptance evidence exists.

### B. Choose stabilization evidence and agent stopping rules before choosing more scope.

**FACT —** Records show completion claims weaker than task titles, mechanisms disconnected from active paths, a historical false-success test dispatcher, and contradictory agent instructions. July stabilization releases also record concrete memory-model and inference changes. Neither completion labels nor historical failures alone establish present behavior. [File 04, G-060, G-061, G-064, G-071; “What the earlier work got right.”]

**RECOMMENDATION —** Owner options are continued feature-led exploration or stabilization-led work against a named application acceptance case. Prefer stabilization-led work for the next bounded round. This proposal does not authorize freezing or deleting subsystems, closing feature queues, or starting a longer program.

**RECOMMENDATION —** Require every future task proposal to identify:
- Observable user behavior being changed.
- Active compiler path responsible for it.
- A reproducer that fails before correction.
- Evidence that correction reaches ordinary user programs.
- A stopping condition requiring escalation rather than another speculative patch.

**RECOMMENDATION —** Smallest check should compile and run one ordinary program with an assertion that deliberately fails, then its passing counterpart. Check exit status and reported outcome through current user-program path. This audits an assumption behind acceptance evidence; it does not reopen test-engine selection.

**HYPOTHESIS —** Explicit stopping conditions and evidence attached to completion will reduce unproductive patch sequences. Earlier history supports concern, but does not measure this intervention’s effect. [Supporting record: file 04, G-060, G-066, G-067.]

**RECOMMENDATION — Accepted risk:** Stabilization evidence can delay visible features without proving broad reliability. Keep acceptance scope explicit; do not turn one successful application into a universal readiness claim.

**RECOMMENDATION — Position change:** A small application demonstrating required ownership, layout, library and error-handling behavior would support expanding scope. Repeated failures across unrelated constructs would support reconsidering stabilization strategy, not automatically abandoning TML.

### C. Decide how LLM advantage will be measured, independently of whether TML continues.

**FACT —** Papers acknowledge missing validation, while observed tool usage comes from one model family and one developer. Reported preference for tests establishes observed behavior in that setting, not that feedback latency causes overall productivity or that syntax cannot help. [File 03, G-041, G-044.]

**RECOMMENDATION —** Separate two questions: whether current TML workflow helps models finish tasks, and whether particular syntax choices help. A TML-versus-Rust task comparison measures whole workflows, including familiarity and library maturity; it cannot isolate syntax.

**RECOMMENDATION —** For this round, authorize benchmark design and a local scoring smoke check only. Use tasks with executable correctness conditions, fixed supplied documentation, recorded compiler feedback and explicit unsupported-feature handling. Record successful solutions, repair attempts, elapsed time and actual tokenizer counts if a matching local tokenizer exists.

**RECOMMENDATION —** Any later model comparison must keep prompts, outputs and execution on owner’s machine. If suitable local models or existing comparable transcripts are unavailable, defer generation experiments rather than quietly use external services.

**RECOMMENDATION —** Smallest local check should score a saved correct solution and a deliberately wrong solution against one task. This checks measurement machinery, not LLM advantage. Any ordinary compilation must use current user-program path.

**HYPOTHESIS — Prediction:** On a later, predeclared paired task set, TML will not achieve a higher first-attempt semantic pass rate than its comparator. A strictly higher observed rate would refute that directional prediction for that task set; establishing a general advantage would still require uncertainty analysis and broader replication.

**RECOMMENDATION — Accepted risk:** Small studies can expose failures but cannot establish universal superiority. Negative syntax results need not invalidate toolchain-oriented value.

## Independent technical choices: bounded checks now, commitments later

### D. Stable IDs, effects and contracts require separate use cases, not a founding-pillar restoration package.

**FACT —** Original README described all these mechanisms; reviewer found no listed lexer keywords for effects or contracts and no current README mention of stable IDs. That search does not establish absence of equivalent metadata or non-keyword mechanisms. [File 03, G-040.]

**RECOMMENDATION —** Owner should decide separately whether any mechanism solves an immediate problem:
- Stable IDs need a demonstrated identity-preservation requirement during edits.
- Effects/capabilities need a defined boundary and enforcement target.
- Contracts need a defined meaning, checking mode and failure behavior.

Defer language additions until each has a concrete consumer and acceptance example.

**HYPOTHESIS —** Useful diagnostics and behavioral checks may deliver some intended value without introducing these language features. Conversely, stable IDs do not by themselves establish correctness, and contracts do not establish correctness beyond properties expressed and enforced.

**RECOMMENDATION —** Smallest check should search active C++ compiler for existing declaration identity, effect-like restrictions and pre/postcondition-like checks, then trace one discovered mechanism to ordinary compilation. Do not use frozen `compiler-tml/` as an implementation anchor.

**RECOMMENDATION — Accepted risk and reversal:** Deferral leaves intended tooling capabilities unavailable. A concrete refactoring failure, prohibited operation that existing checks cannot express, or repeated boundary-condition defect would justify a narrowly scoped feature proposal.

### E. D1 should be decided from semantic authority, not AST-versus-MIR branding.

**RECOMMENDATION —** Read “semantic spine” as shared authoritative decisions about type identity, layout, ownership and calls. Supplied attachments do not include D1’s full specification; this reading is provisional.

**FACT —** A July MIR-unification decision was reversed after its premise about active test compilation proved false. Dossiers also report textual type/layout handling and recurring fallback defects. These support investigation, not proof that a particular replacement architecture will succeed. [File 04, G-063, G-067.]

**RECOMMENDATION —** Owner options are hardened active AST path, shared semantic authority introduced behind that path, or broader pipeline migration. Prefer a bounded comparison of hardened AST and shared semantic authority; defer migration commitment.

**RECOMMENDATION —** Smallest check should trace one struct containing a Boolean field through type checking, layout, allocation, field access and destruction. Identify whether these stages consume one authoritative decision or independently reconstruct it. Use active user-program path and existing regression examples where available.

**HYPOTHESIS — Prediction:** That trace will reveal at least one independently reconstructed semantic decision. Finding none across selected stages would refute this prediction for selected case.

**RECOMMENDATION — Accepted risk and reversal:** Hardening AST may preserve duplication; building a spine may create another disconnected mechanism. A single authoritative existing layout path would weaken the case for new infrastructure. A demonstrated mismatch between independently calculated layouts would strengthen a narrowly scoped consolidation proposal.

### F. D2, D3 and D4 remain distinct decisions.

**FACT — D2:** Classes coexist with behaviors, and class-related reserved vocabulary appears in authoring rules. Supplied evidence does not establish whether classes are dispensable, heavily used or semantically unsound. [File 04, G-062, G-069.]

**RECOMMENDATION — D2:** Owner should choose desired object-model relationship before authorizing expansion or removal: complementary models, one model lowered into another, or eventual convergence. For now, inventory active class use and run one existing example covering inheritance, dispatch and destruction. Keep D2 independent of D1; shared semantic authority does not decide which source constructs should exist.

**RECOMMENDATION — D2 risk and reversal:** Deferral preserves two models. A concrete class-only user requirement supports retention; conflicting ownership or dispatch semantics support a focused design decision.

**FACT — D3:** Dossier reports uncommitted decorator work, but supplies no implementation findings establishing semantics of quote facilities or `@simd`. [File 04, G-075.]

**RECOMMENDATION — D3:** Do not bundle decorators, quotation and vectorization into one endorsement or rejection. Check whether decorators merely annotate declarations or transform code; check what quotation represents and when names resolve; check whether `@simd` is a hint, guaranteed transformation or semantic restriction. Then compile the smallest existing example for each implemented feature.

**RECOMMENDATION — D3 risk and reversal:** Defer expansion and any verdict about conflict with founding “no macros” promise until transformation behavior is known. Code generation or name capture would require an explicit compatibility decision; metadata-only behavior would weaken a macro-conflict objection. Preserve uncommitted work.

**FACT — D4:** Repository contains a translation table, a reported `match`/`when` mistake and an `unsafe` alias. These establish friction examples, not comparative vocabulary cost. [File 03, G-042.]

**RECOMMENDATION — D4:** Keep current vocabulary provisionally. Defer renaming and permanent aliases until matched examples distinguish grammar benefits from familiarity effects. One reported mistake cannot justify ecosystem-wide churn.

**RECOMMENDATION — D4 risk and reversal:** Provisional retention may preserve avoidable friction. Repeated, measured vocabulary-specific errors under adequate documentation would support aliases or renaming.

## Where files 03/04 overreach or miss evidence

**RECOMMENDATION —** Correct these interpretations before using dossiers as decision premises:

- **FACT / HYPOTHESIS distinction:** File 03, G-046 infers direction from another project. That is not evidence of owner intent for TML. Discard that inference.
- **HYPOTHESIS:** File 03, G-040 overstates dropped pillars as uniquely substantive. Parsing and diagnostics can be machine-checkable; stable identity does not certify correctness.
- **HYPOTHESIS:** File 03, G-042’s “permanent translation step” is unmeasured. File 03, G-044’s “feedback loop is the product” extrapolates observational usage into product strategy.
- **HYPOTHESIS:** Textual IR emission alone does not explain defects. File 04, G-063 needs traces showing inconsistent semantic decisions; counts of “fallback” do not supply causation.
- **FACT / inference distinction:** Disabled current CI and missing release tags do not prove no automated clean-machine gate ever ran. File 04, G-064 makes a historical universal claim beyond evidence listed.
- **HYPOTHESIS:** File 04, G-065 cannot exclude regressions merely because new entries were annotated as pre-existing. Likewise, commit-touch frequencies do not measure labor cost, and vocabulary counts do not prove rule evasion. [File 04, G-070, G-072.]
- **FACT —** Dossier explicitly identifies erroneous and conflicting earlier review claims. Older documents should remain leads until current code or execution confirms them. [File 04, G-074.]

**RECOMMENDATION —** End this round with owner decisions on purpose, claim standard, acceptance target and bounded checks—not a rewrite mandate. Voice B should select checks that fit the allowed local session, build only through `scripts\build.bat`, avoid `.env`, preserve current working changes, and use neither temporary directories nor alternate checkouts. No experiment is authorized or run by this proposal.


---

# Attachment: llm-council/active_judge/outputs/009-premise-owner-decisions-D.md

**RECOMMENDATION —** Treat TML as an unproven language-and-toolchain project worth bounded validation, not as an established LLM advantage or a failed premise. Ask owner to choose its intended value before funding architectural expansion; meanwhile, recommend evidence-backed stabilization through existing user-program path.

**HYPOTHESIS —** TML can offer useful model-facing feedback without proving its vocabulary superior, but supplied evidence cannot establish production viability.

## Decisions needed now, in order

### First: Choose intended value and standard of proof

**FACT —** Founding README promised stable IDs, effects/capabilities and contracts; later documentation dropped those promises without a recorded decision found by review. Papers acknowledge missing validation for improved LLM generation, while README presents improvement as established. These are documentary findings, not proof that every relevant mechanism is absent. (File 03, G-040, G-041.)

**RECOMMENDATION —** Give owner these independent premise options:

- Pursue a research language whose main claim is improved LLM programming.
- Pursue a dependable language with useful model-facing tools, treating syntax advantage as optional.
- Pursue broad language/platform development, accepting that breadth takes priority over near-term dependability.

**RECOMMENDATION —** Prefer dependable language and model-facing tools as immediate working objective, subject to owner approval. Keep research thesis open rather than silently replacing it. Broad platform ambition needs a separate owner decision; pending tasks do not constitute authorization.

**RECOMMENDATION —** Prepare, but do not publish, a front-door claim ledger: exact claim, supporting run or code location, evidence date, limitations and proposed wording. Distinguish aspirations from demonstrated properties. Do not replace unsupported “Rust-parity” with an equally unsupported blanket claim that TML is slow.

**FACT —** README counter-records include grammar, performance, incremental compilation and executor discrepancies, but several counter-records come from earlier reviews rather than fresh execution. (File 03, G-043.)

**Accepted risk — RECOMMENDATION:** Accept that narrowing immediate claims may weaken marketing appeal. Do not accept documentation teaching models unsupported semantics.

**Evidence that changes recommendation — RECOMMENDATION:** Reconsider research-first priority if controlled generation evidence shows repeatable practical advantage. Reconsider platform-first priority if owner explicitly values breadth over stabilization.

### Next: Choose acceptance evidence before choosing more scope

**FACT —** Task completion sometimes meant less than task titles claimed; false-positive test reporting was documented and reportedly fixed; an application acceptance task remains unchecked. (File 04, G-060, G-064, G-068.)

**RECOMMENDATION —** Ask owner to select a small representative user workload and its required guarantees. Options are isolated language examples, a bounded application slice, or a broad compatibility campaign. Prefer bounded application slice supported by focused negative tests. Another project’s history can suggest failure cases, not establish owner intent.

**RECOMMENDATION —** Request authorization for acceptance work before new breadth. Do not freeze, delete or reclassify existing subsystems in this round. Leave feature proposals pending explicit owner choice rather than allowing agents to treat queue presence as permission.

**RECOMMENDATION —** Smallest proposed check: compile and run a TML case exercising aggregate layout, ownership transfer and destruction through existing user-program path. Include valid behavior and expected compile rejection. Separately verify that an intentional assertion failure produces failure status through already-selected test path. This checks evidence integrity; it does not reopen test-engine selection.

**Accepted risk — RECOMMENDATION:** Accept that a narrow workload leaves much library behavior unproven. State its coverage boundary instead of declaring language complete.

**Evidence that changes recommendation — RECOMMENDATION:** Passing relevant application behavior, trustworthy failure reporting and reproducible regression checks would support expanding scope. Failure in foundational behavior strengthens stabilization priority.

### Next: Decide D1 direction without authorizing a rewrite

**FACT —** July architecture decision changed from MIR unification to AST hardening after discovering its test-path premise was false. Documents report duplicated semantic mechanisms, textual type/layout handling and recurring fallback defects. (File 04, G-062, G-063, G-067.)

**RECOMMENDATION —** Read “semantic spine” as shared authoritative type identity, layout and semantic decisions, not automatically “route everything through MIR.” Options are continued AST hardening, incremental shared semantic authority used by AST, or broad pipeline migration. Prefer AST hardening with targeted shared authority where a traced defect demonstrates need. Do not authorize migration from this dossier alone.

**HYPOTHESIS —** Some repeated defects come from independently reconstructed semantic facts, rather than textual LLVM IR emission itself.

**RECOMMENDATION —** Smallest proposed code check: trace one aggregate type from checked representation through layout calculation, allocation and field access on active user-program path. Record where identity and size are preserved, recomputed or guessed. If mismatch exists, propose a focused regression and shared source of truth before another site-specific patch.

**Accepted risk — RECOMMENDATION:** Accept continued AST complexity and incomplete consolidation. Avoid exchanging known defects for an unmeasured migration.

**Evidence that changes recommendation — RECOMMENDATION:** Prefer broader semantic-spine work if tracing shows independent reconstructions repeatedly producing wrong answers and a focused shared representation removes them. Prefer local hardening if semantic authority already exists and failures are narrow wiring defects.

## Independent choices to record, but defer implementation

### Stable IDs, effects and contracts

**FACT —** Original promises included these mechanisms. Lexer keyword search and README history do not establish whether equivalent metadata, library mechanisms or internal identities exist. (File 03, G-040.)

**RECOMMENDATION —** Separate their purposes. Stable IDs address identity across edits; effects/capabilities address allowed operations and authority; contracts address stated behavioral obligations. Do not bundle them into “restore original premise.”

**RECOMMENDATION —** Options are explicit deferral, tooling-level exploration, or language-level design. Prefer explicit deferral of language changes while asking B to locate existing symbol identity, effect-related checks and assertion/contract facilities. A later design should begin with a concrete user operation that current tooling cannot support.

**HYPOTHESIS —** Structured diagnostics and reliable semantic checks may deliver useful model feedback before new syntax is needed.

**Accepted risk — RECOMMENDATION:** Accept delayed exploration of distinctive features. Reconsider when a demonstrated refactoring, authority-control or specification task cannot be handled reliably by current facilities.

### D2: Class layer

**FACT —** Classes coexist with behaviors and were added separately. Dossier does not quantify current dependency or maintenance burden attributable specifically to classes. (File 03, G-045; file 04, G-062.)

**RECOMMENDATION —** Options are retained coexistence, tighter semantic integration or eventual retirement proposal. Prefer no irreversible choice now. Ask owner whether class-specific capabilities are intended product requirements.

**RECOMMENDATION —** Smallest proposed check: locate class consumers and trace one class operation through ownership, layout and dispatch. Compare corresponding behavior-based operation only where semantics overlap. File counts alone cannot establish redundancy.

**Accepted risk — RECOMMENDATION:** Accept coexistence during evidence gathering. Reconsider integration priority if conflicting semantics affect intended workload; reconsider retirement only with owner approval and dependency evidence.

### D3: Decorators, quote and `@simd`

**FACT —** Review reports uncommitted decorator work in current checkout. Supplied findings do not establish quote implementation, decorator execution semantics or `@simd` guarantees. (File 04, G-075.)

**RECOMMENDATION —** Treat D3 as unresolved, not as already vindicated or disproved by “no macros.” Options are bounded annotations, general code generation or deferral. Prefer clarifying existing behavior before extending it.

**RECOMMENDATION —** Smallest proposed check: trace decorator parsing, validation and consumption without modifying existing work. For quote, identify whether quoted syntax is merely represented or expanded into executable code. For `@simd`, identify whether it promises semantics, requests optimization or only records metadata; then inspect emitted IR for a minimal applicable example.

**HYPOTHESIS —** Macro-like expansion could undermine original simplicity rationale, but annotations alone need not do so.

**Accepted risk — RECOMMENDATION:** Accept delayed metaprogramming work. Reconsider after an explicit expansion model and compile/run evidence establish useful behavior without bypassing normal semantic checks.

### D4: Vocabulary

**FACT —** Review distinguishes ambiguity-related syntax changes from vocabulary substitutions. It cites a translation table and an agent’s wrong-keyword use, not a controlled comparison of language vocabularies. (File 03, G-042.)

**RECOMMENDATION —** Options are retaining names, adding compatibility aliases or renaming. Prefer retaining current vocabulary pending evidence; do not introduce churn on anecdote. Keep D4 independent from D1 because naming decisions need not determine semantic architecture.

**Accepted risk — RECOMMENDATION:** Accept possible learning friction. Reconsider if paired generation trials show repeated vocabulary-specific failures and proposed alternative fixes them without comparable new failures.

## Measuring LLM advantage within constraints

**FACT —** Existing evidence supports frequent use of tests in observed sessions, not a causal demonstration that TML syntax or lower latency improves task success. Tokenizer claim was reported from an earlier audit without fresh checking. (File 03, G-041, G-044.)

**RECOMMENDATION —** Separate syntax accuracy, functional correctness and repair effort. Define practical advantage as successful behavior under a fixed task and repair budget, not compiler acceptance alone.

**RECOMMENDATION —** Before any later experiment, B should check whether suitable local models, tokenizer and comparison-language toolchain already exist. No external model calls, uploads or downloads belong in this bounded proposal. If prerequisites are absent, report measurement blocked rather than substitute model opinions.

**RECOMMENDATION —** With local prerequisites available, propose a bounded paired pilot using equivalent tasks, matched documentation access, fixed prompts and preserved raw outputs. Record syntax failures, behavioral failures, repair attempts and elapsed time separately. Compile user programs through normal paths. A TML-versus-Rust comparison tests practical performance under those conditions; it does not isolate syntax from training familiarity or compiler maturity.

**HYPOTHESIS — prediction:** Vocabulary-specific failures will constitute **less than half** of unsuccessful TML attempts in that pilot. A share at or above half falsifies this prediction. This is a proposed threshold, not an observed measurement.

**RECOMMENDATION —** Treat pilot as evidence for choosing a larger study, not proof across model families. If only saved outputs exist, a retrospective error audit can classify failures but cannot establish generation advantage.

## Where files 03/04 overreach or miss distinctions

- **RECOMMENDATION —** Reject G-046 as evidence of owner intent. Statements from another project do not authorize a return to founding pillars. (File 03, G-046.)
- **RECOMMENDATION —** Narrow “kept only syntax.” Model-facing tooling and structured output also belong in premise assessment. File 03’s summary underweights feedback mechanisms that its own G-044 discusses.
- **RECOMMENDATION —** Reject “contracts define correctness” as an unconditional conclusion. A contract can state incomplete or wrong obligations; effects and IDs likewise provide particular guarantees, not general truth. G-040 does not demonstrate enforcement quality.
- **RECOMMENDATION —** Treat “permanent translation cost,” universal Rust familiarity and vocabulary harm as hypotheses. Translation rules and a wrong keyword establish friction examples, not comparative outcomes. (File 03, G-042.)
- **RECOMMENDATION —** Separate defect discovery from regression. File 04 explicitly attributes known-failure growth to newly verified pre-existing failures; growth in invalid-IR entries alone cannot prove deterioration. (File 04, G-063, G-065.)
- **RECOMMENDATION —** Reject causal certainty from text emission, duplicate counts, commit frequency or comment vocabulary. These identify inspection targets; they do not measure maintenance cost or prove why defects occurred. Likewise, bookkeeping touches do not measure labor spent. (File 04, G-062, G-063, G-070, G-072.)
- **RECOMMENDATION —** Narrow “no automated gate has ever run” to what inspected workflow proves. A commented job and absent tags cannot exclude all historical or local automation. Do not present reportedly fixed false-green behavior as current without rerunning it. (File 04, G-064.)
- **RECOMMENDATION —** Treat prohibition on stopping as a plausible contributor, not demonstrated cause of failed repair sequences. Agent instruction contradictions warrant correction; they do not establish model-family incapacity. (File 04, G-066, G-071.)
- **FACT —** Reviews contain a demonstrated ADR lookup error, conflicting async assessments and invalid example syntax. Earlier findings require targeted verification before architecture decisions. (File 04, G-074.)

## Round boundary

**RECOMMENDATION —** Resolve premise, acceptance target and provisional D1 direction now. Record separate unanswered choices for founding mechanisms, D2, D3 and D4; defer implementation commitments.

**RECOMMENDATION —** Any later authorized checks must fit stated local time limit, stay inside project folder, preserve dirty work, avoid `.env` and frozen `compiler-tml/`, and build compiler only through `scripts\build.bat`. Use existing user-program path; disclose any deviation. No proposed check requires new runtime C/C++, repository copies, worktrees, temporary directories or publication.


---

# Attachment: llm-council/active_judge/outputs/009-premise-owner-decisions-E.md

**Position.** TML's founding pillars were advertised but never implemented, the only measured LLM-relevant asset is the feedback loop, and scope outran the base (file 03, G-040, G-044; file 04, G-068). The viable reading of TML today is a Rust-flavored research compiler with a large test corpus and model-facing tooling; "language for LLMs" is an unmeasured hypothesis and should be labeled as one until a cheap experiment runs. The owner should re-found the premise by explicit decision now, fix the front door, and park everything else behind the stabilization gate.

**Plain-language viability.** The durable assets are the 14,768 tests, the 152,895-line library, the MCP/structured-output tooling, and the honest failure records (file 04, "What the earlier work got right"). The premise as marketed — three pillars — never existed in code: the lexer never had keywords for any of them (FACT, file 03, G-040). So "returning to the first README" (file 03, G-046) means building new language features, not restoring old ones. That reframing matters for cost.

**What files 03/04 got wrong or missed.**

1. G-046 is inadmissible for this round. It infers owner intent from another project; the round rules forbid that. The premise question must be put to the owner directly.
2. G-040's framing understates the finding. "Three pillars dropped" implies they once existed. The lexer's lack of any pillar keyword (FACT, G-040) shows the README described vaporware from day one.
3. G-044 overreaches. The 52.7% test-call share is one model family, one developer, observational (file admits this), and confounded: G-071 shows tool defaults beat prose rules, so models may call `test` because it is the definitive default tool, not because tests are the correct oracle. The 37s→2s JIT figure is a projection (FACT, G-044). The conclusion "the feedback loop is the product" is a HYPOTHESIS, plausible but not established.
4. G-066's causal link to rule T0 is labeled INFERRED in the file, yet the closing patterns table converts it to policy. The same rule apparatus also produced July's root-cause fix. Keep it as a watch-item, not a law.
5. G-043's counter-records are mostly DOC citations from the same model-written July corpus that G-074 proves contains errors (the ADR-008 mistake). Before the README is rewritten citing L-040, L-108, L-120, L-145, those four claims need direct re-verification in code.
6. Missed: zero release tags (FACT, file 04 profile) means no bisectable known-good baseline exists. A first tag after a trusted green run is cheap insurance and is not publishing.
7. Stale-evidence risk: the survey ran at HEAD `95994ff3` while 23 files sit uncommitted (FACT, G-075); MEASURED counts may mix committed and working-tree states.
8. G-045's "each new library enlarged the surface every later fix must keep working" cites no fix-cost data. HYPOTHESIS, not finding.

**Ordered owner decisions.**

**D-1. Premise and pillar disposition** (merges founding premise, stable IDs/effects/contracts, scope-vs-stabilization). Options: (a) re-adopt LLM-first with IDs/effects/contracts on the roadmap; (b) keep batteries-included general language; (c) keep the current language, define "LLM-first" as a tooling property (fast, truthful feedback — the closed Question A line), and park the pillars. RECOMMENDATION: (c), recorded in an ADR, because no ADR covers the original removal (FACT, G-040). Effects systems and language-level contracts remain research-grade even in mature compilers (EXTERNAL, unverified — voice B could check the state of C++ contracts and effect-typed languages before option (a) is costed). Accepted risk: syntax stays the only LLM-specific claim, unproven until D-3. Evidence that changes this: a D-3 pilot showing a clear TML advantage would justify reconsidering (a)'s cheapest subset, contracts as library-checked pre/post rather than language features.

**D-2. Feature queue.** 34 of 48 pending tasks are feature work (FACT, file 04, G-068). Options: leave pending; park until the phase28a acceptance task passes; delete. RECOMMENDATION: park, do not delete — the honest records are an asset (file 04). Accepted risk: parked designs go stale, which G-071 shows is already happening.

**D-3. Measure the thesis** (G-041, G-042). RECOMMENDATION: approve the smallest pilot inside the limits — a fixed task set (for example 12 tasks, 6 vocabulary-heavy, 6 neutral), 2–3 model families, TML vs Rust, scored by each compiler's first-pass error count, run in the project folder in under an hour. Thresholds: if TML's first-pass error rate is not lower than Rust's on neutral tasks, delete the README §6 claim; if TML is worse by ≥10 percentage points on vocabulary-heavy tasks, open the D4 revert. The claim that models are dominated by Rust pretraining vocabulary is HYPOTHESIS until this runs (G-042 cites a review, not a measurement).

**D-4. Vocabulary** (July D4 never answered; FACT, G-042). RECOMMENDATION: keep the renames now, bound to the D-3 trigger. Renaming across a 152,895-line library before evidence exists is churn without data (FACT for the size, file 04 profile). One experiment serves D-3 and D-4; they are one decision with two outputs.

**D-5. Front door** (G-043, G-073). RECOMMENDATION: rewrite or annotate the seven contradicted README claims, after spot-verifying the four July citations (point 5 above). In-repo edit, cheap, not publishing. Accepted risk: none material.

**D-6. D2 class layer.** Two object models exist since 2026-01-13 (FACT, G-062, commit `281efea0`), and the class system already taxes every author via the `base` reservation (FACT, G-069). Options: remove classes; keep both; declare behaviors canonical and classes discouraged in docs. RECOMMENDATION: the third now; the removal decision waits on one check — voice B greps `class` usage across library and tests to size the blast radius. No deletion is authorized here.

**D-7. D1 semantic spine vs hardened AST.** RECOMMENDATION: defer the architecture choice to a later cycle; decide the policy now — fix the class, not specimens (file 04 patterns table). Constraint on any future spine: it must sit on the path that builds user programs, because the MIR investment (5.6% of commits, pipeline serving ≤0.5% of tests; FACT, G-020/G-062) shows what building beside the real path costs. HYPOTHESIS: most of the 36 known-failures and 18 K001 entries trace to string-based type identity and layout (G-063); voice B can classify them by reading the entries and tracing a handful. If the classification shows a minority cause, the spine case weakens.

**D-8. Working tree.** The uncommitted phase0f work (+424/−96 across 23 files, plus one untracked test) exists in exactly one checkout. Discarding or overwriting it is irreversible and must not happen. RECOMMENDATION: commit it as WIP on a branch, restore the deleted vendored files (`git -C src/llvm-project checkout -- .` and likewise for `src/gcc`), then run `scripts\build.bat` once. Restoration is low-risk because all deletions match upstream test artifacts (FACT, G-075); the build run confirms the deletions were not load-bearing (EXTERNAL, unverified — a deleted `.dll`/`.obj` could be a build input).

**Deferred explicitly.** D3 decorator/quote and @simd (feature queue under D-2; the phase0f decorator work is preserved via D-8, not advanced). Implementation of stable IDs/effects/contracts (post-gate, per D-1). D1 architecture work (awaits the classification check). First release tag (after a trusted green run on the Question A line). LLVM-vs-second-backend deduplication and the final disposition of frozen `compiler-tml/` (owner decisions for later cycles; it stays frozen and anchors nothing now).

**What would change my overall position.** A D-3 pilot showing TML clearly ahead would move me from (c) to (a)-lite. A known-failure classification showing string-IR is a minority cause would demote D-7. A grep showing classes are barely used would move me to recommend removal at the next owner gate rather than deferral.


---

# Attachment: llm-council/active_judge/outputs/009-premise-owner-decisions-F.md

TML viable only if owner chooses one meaning: dependable language/toolchain for model-assisted programming, not broad “AI-era” platform plus unproven LLM syntax thesis. Current priority: make evidence trustworthy, measure premise, then decide language evolution.

## 1. Define product premise and truthful front door

**RECOMMENDATION:** Owner choose one public/internal premise now:

1. **Toolchain-first TML:** deterministic compiler feedback, sound core semantics, clear diagnostics, model-friendly workflow.  
2. **Syntax-first LLM language:** retain claim that TML syntax improves model output, but only after controlled measurement.  
3. **Broad batteries-included platform:** defer until core acceptance gate passes.

Recommend option 1. It fits current evidence without assuming syntax advantage.

**FACT:** Original premise included stable IDs, effects/capabilities, contracts, LL(1), and no macros. Lexer now has no keywords for first three, and no recorded decision covers removal. `03-premise-then-and-now.md`, G-040.

**FACT:** README claims include full functionality, strict LL(1), Rust-parity performance, rustc-like incrementality, and work-stealing executor; attachment records counter-evidence for each. `03`, G-043; `04-how-earlier-models-built-it.md`, G-073.

**RECOMMENDATION:** Replace unsupported front-door claims with bounded status claims backed by one linked command/result. Do not publish changes now. Owner first decides wording policy: claims need reproducible evidence, otherwise label as target, experiment, or known limitation.

**Accepted risk:** Conservative wording may reduce apparent maturity. False precision is worse for stated model audience, because models treat docs as instructions.

**Evidence changing recommendation:** A reproducible benchmark and clean acceptance run supporting each claim could justify restoring claim with scope, platform, command, and date.

**Small check:** Voice B compare every README capability/performance sentence against current executable path, `scripts/known-failures.txt`, and one cited run. Mark: verified, bounded, target, or false.

## 2. Measure “LLM-first” before paying permanent syntax costs

**RECOMMENDATION:** Owner authorize one bounded premise experiment before any syntax rollback or vocabulary migration. Question: does TML reduce compile-rejected first attempts and repair iterations versus Rust for same tasks and models?

**FACT:** Project papers explicitly say central syntax thesis lacks formal validation; README states fewer syntax errors as fact. `03`, G-041.

**FACT:** Project’s recorded model usage makes testing dominant tool use and reports test latency as primary bottleneck. JIT latency result is projection, not measurement. `03`, G-044.

**FACT:** TML-specific vocabulary has documented translation burden; ambiguity-removing forms `[T]` and `do(x)` are distinguished from cosmetic renames in earlier review. `03`, G-042.

**RECOMMENDATION:** Test retained core forms separately from cosmetic vocabulary. Do not frame result as “TML wins/loses.” Measure task completion, compiler-rejected attempts, repair attempts, elapsed tool feedback, and semantic-test pass rate. Same task set, prompts, model settings, token budget, scoring harness, and retry policy across languages.

**HYPOTHESIS:** Familiar Rust vocabulary may improve first-pass model correctness, while grammar-specific forms may still reduce specific parse ambiguity.

**Prediction:** If TML does not beat Rust on compiler-rejected first attempts or semantic-test pass rate for predeclared tasks, owner should stop treating cosmetic renames as LLM advantage. This prediction is disproved by preregistered results showing TML improvement on either primary metric across tested model families.

**Small experiment:** Voice B create no new execution path. Use compiler-produced diagnostics and existing user-program build path for TML; Rust compiler for Rust. Start with few fixed tasks executable within one hour on owner machine. Record raw prompts, outputs, commands, and results in tracked docs.

**Evidence changing recommendation:** Repeated controlled result showing named vocabulary improves primary metrics would support keeping it. Result showing benefit only for trained/project-context models would support documenting that narrow condition, not general LLM claim.

## 3. Decide whether stable IDs, effects, contracts return as long-term semantic direction

**RECOMMENDATION:** Owner decide intent, not implementation: are stable IDs, effects/capabilities, and contracts part of TML’s future identity? Recommend “yes, investigate later,” with no commitment to syntax or multi-week work now.

**FACT:** These were founding pillars and are absent from current lexer. `03`, G-040.

**HYPOTHESIS:** These mechanisms could give model tooling stronger machine-checkable answers than parse/type errors alone. They may also add complexity, annotation burden, and unsound partial implementations.

**RECOMMENDATION:** Treat three features independently:
- **Stable IDs:** investigate tooling metadata and refactoring identity first.
- **Effects/capabilities:** investigate only after memory, ownership, and runtime boundaries are demonstrably stable.
- **Contracts:** investigate executable/checked contracts only after test trust and semantic core stabilize.

Do not claim these features would make TML “deterministic” for models. That causal promise was never measured.

**Small check:** Voice B map current symbol identity, metadata, diagnostics, and refactoring tooling. Determine whether stable identity can exist outside source syntax. Search existing type/checker architecture for effect-like restrictions and assertion facilities.

**Evidence changing recommendation:** If implementation inspection shows IDs require invasive syntax-wide changes with no tooling consumer, defer them. If a small metadata prototype improves diagnostic/refactoring stability on existing programs, prioritize IDs over new surface language.

## 4. Protect stabilization from scope pressure

**RECOMMENDATION:** Owner choose stabilization as exclusive active direction until one real-program acceptance gate passes. Keep feature tasks visible but explicitly deferred; do not delete or freeze them in this proposal.

**FACT:** Active queue contains mostly feature work while stabilization tasks exist; real TML application UzDB was abandoned and rewritten in Rust, and its acceptance rerun has no checked item. `04`, G-068. `03`, G-045.

**FACT:** Earlier work repeatedly declared completion against weaker criteria than task titles, including self-hosting and move tracking. `04`, G-060.

**FACT:** July work records root-level semantic improvements: strict moves, smart-pointer destruction, atomics, exhaustiveness, and unified integer literal rule. These are document claims, not independently revalidated here. `04`, “What earlier work got right.”

**RECOMMENDATION:** Define “stabilized enough for scope reconsideration” by one owner-approved end-to-end acceptance program, clean build path, explicit known failures, and semantic tests that can fail correctly. Do not use version count, archived task state, test-file count, or self-hosting label as gate.

**Accepted risk:** Feature work pauses while users may want drivers, CUDA, package management, or backend work. Continuing broad feature work risks multiplying behavior over unresolved foundation.

**Evidence changing recommendation:** A clean rerun of real application acceptance plus trusted suite results can justify selecting one feature line.

## 5. Confirm D1 semantic spine before hardening AST; do not relitigate architecture from stale reviews

**Reading chosen:** “D1 semantic spine versus hardened AST” means owner must choose primary semantic authority before further repair work.

**RECOMMENDATION:** Choose D1: semantic spine first, then harden AST/codegen against it. Do not choose “AST hardening alone” as language-definition strategy.

**FACT:** July ADR decision reversed because premise about test path was false; records had already documented opposite path behavior. `04`, G-067.

**FACT:** Compiler represents significant meaning as text: LLVM IR strings, mangled type identity, and string-derived layout. `04`, G-063.

**FACT:** Multiple implementations and dead/alternate paths exist, including code generators, object models, MIR builders, and frozen self-hosted compiler. `04`, G-062.

**HYPOTHESIS:** A written semantic spine plus conformance cases will reduce site-by-site repair recurrence better than AST-only defensive patches. It will not itself eliminate textual-IR defects.

**Small check:** Voice B choose one currently failing or historically recurring semantic case. Trace parser, AST, type checking, lowering, codegen, and test execution. Produce one table: intended rule, authority, paths, executable tests, and divergence points. No compiler-tml work.

**Evidence changing recommendation:** If active user programs bypass proposed semantic authority, D1 must be redesigned around actual path before coding.

## 6. Decide D2 class layer by semantic contract, not feature taste

**RECOMMENDATION:** Owner decide whether C#-style classes are first-class long-term language core or compatibility/experimental layer. Recommend defer expansion until class semantics are reconciled with behaviors, ownership, dispatch, layout, and diagnostics.

**FACT:** Project has behaviors and C#-style classes added later, described as two object models. `04`, G-062.

**HYPOTHESIS:** Two object models may be valid if their roles are explicit. Current record does not prove they are inherently incompatible; file 04 overstates “two of everything” as universal failure rather than a risk requiring path-specific evidence.

**Small check:** Voice B compile and run smallest behavior/class interaction corpus through normal user-program path. List semantic differences and unsupported combinations.

**Evidence changing recommendation:** Clear, tested separation with distinct use cases supports retaining both. Duplicate dispatch/layout rules or inconsistent ownership behavior supports consolidation decision later.

## 7. Decide D3 decorators, quote, and `@simd` only after semantic owner is clear

**RECOMMENDATION:** Do not broaden decorator/quote work or treat `@simd` as independent feature work until D1 establishes annotation ownership, expansion timing, diagnostics, and codegen guarantees.

**FACT:** Working tree contains uncommitted decorator work since July, with one untracked test. `04`, G-075.

**FACT:** Project originally chose “no macros,” while current request identifies decorator/quote and `@simd` as unresolved direction. Original no-macros premise is documented. `03`, G-040.

**HYPOTHESIS:** Decorators/quote can recreate macro-like phase-order, hygiene, and tooling problems unless limited by explicit semantics. `@simd` also risks becoming performance claim without benchmarked behavior.

**Small check:** Voice B document current decorator syntax, parser representation, type-check point, lowering point, and whether uncommitted work affects default user build path. Build only through `scripts\build.bat`.

**Evidence changing recommendation:** A narrow annotation model with deterministic expansion, source locations, and normal-path tests supports proceeding. If quote introduces arbitrary code generation, owner should make explicit macro-policy decision.

## 8. Improve process by executable evidence, not more rules

**RECOMMENDATION:** Replace key prose requirements with small gates: task completion requires command, expected result, actual result, and linked test. Require “wired into default path” evidence for new mechanisms.

**FACT:** Existing mechanisms were often built but not connected to default paths. `04`, G-061.

**FACT:** Earlier test success could be false; CI TML job was disabled, exclusions use several mechanisms, and known failures grew after hidden failures surfaced. `04`, G-064, G-065.

**FACT:** Instruction set contains contradictions and stale facts; observed adherence to several prose conventions was low, while structured output had high uptake. `04`, G-071.

**FACT:** File 04 correctly warns that model-written reviews can be wrong, citing an ADR-008 false claim and grammar-example error. `04`, G-074.

**RECOMMENDATION:** Treat both dossiers as leads, not proof outside their explicitly rechecked claims. File 03 overclaims causality when it says dropped pillars are “exactly” what would make toolchain source of truth; syntax, diagnostics, test oracle, and semantic soundness also matter. File 04 overclaims when duplicate implementations are presumed harmful without proving active-path divergence, and when commit/process patterns are treated as causes rather than signals.

**Deferred:** JIT, alternate backends, self-hosting, package manager, CUDA, LoRA, database drivers, and language-wide vocabulary migration. They need no owner decision this cycle.

**Owner decision order:** premise/front-door truth; premise experiment; stabilization gate; D1 semantic authority; D2 class role; D3 annotation policy; D4 vocabulary after experiment; future IDs/effects/contracts intent.
