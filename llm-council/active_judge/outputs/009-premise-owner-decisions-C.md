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
