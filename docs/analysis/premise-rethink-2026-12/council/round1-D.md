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
