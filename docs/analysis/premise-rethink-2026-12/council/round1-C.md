**RECOMMENDATION:** Original concept makes sense as machine-checkable programming environment, not as renamed Rust justified by parser simplicity. Prefer tools on existing language; retain TML only as bounded challenger whose continued development must earn its cost through better model task completion.

## 1. The concept of 2025-12-21, claim by claim

### a. Existing languages were designed for humans, and models need something different.

**Verdict: UNSUPPORTED. HYPOTHESIS:** From writing and repairing code, familiar APIs, accurate diagnostics and executable checks seem more useful than vocabulary designed specifically for models; this is not measured evidence about models generally. **FACT:** Repository contains no scored comparison of models writing TML against another language, so claimed need for different language remains untested (Attachment 2, G-041).

### b. Deterministic parsing: LL(1), one token with one meaning.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Predictable grammar can reduce local mistakes, but parser lookahead does not measure difficulty of choosing correct ownership, APIs or algorithms. **FACT:** Current parser uses lookahead and backtracking beyond advertised LL(1), while `[T]` and `do(x)` address real grammar ambiguities; these findings do not establish better model performance (Attachment 2, G-042, G-043).

### c. Explicit over implicit: mandatory `return`, mandatory `then`.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Explicit boundaries can help generation and repair, but extra tokens can also create more opportunities for omission. **RECOMMENDATION:** Require explicitness where it exposes otherwise hidden semantic obligations; treat mandatory `return` and `then` as unproven syntax choices, not advantages already established.

### d. No macros.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Avoiding user-defined syntax expansion can make source-to-diagnostic correspondence easier, but replacing useful abstraction with repeated generated code can increase repair burden. **RECOMMENDATION:** Keep syntax-changing macros out of current scope, without treating every form of compile-time generation as harmful.

### e. Stable IDs on definitions.

**Verdict: SOUND. HYPOTHESIS:** Durable semantic references can make automated edits safer across renames, although mandatory handwritten IDs are not necessarily best representation. **FACT:** No stable-ID implementation was found, and inspected definition identity follows name strings; benefit therefore remains prospective (Attachment 2, G-040).

### f. Declared effects and capabilities.

**Verdict: SOUND. HYPOTHESIS:** Enforced boundaries can turn vague instructions such as “do not access network” into checkable obligations, but declarations without enforcement offer little protection. **FACT:** No effect, capability or purity mechanism was found in current checker (Attachment 2, G-040).

### g. Formal contracts: preconditions and postconditions.

**Verdict: PARTLY SOUND. HYPOTHESIS:** Executable contracts can supply useful failure evidence, but checking stated properties neither proves those properties sufficient nor makes generation deterministic. **FACT:** Current preconditions execute only in limited code-generation coverage, while postconditions emit no code; existing implementation cannot support general verification claims (Attachment 2, G-040).

### h. Rust semantics under different surface, including renamed vocabulary.

**Verdict: UNSUPPORTED. HYPOTHESIS:** From code-writing experience, semantic familiarity helps, while translating familiar names creates avoidable retrieval work; this remains hypothesis about models generally. **FACT:** Permanent translation table, observed `match` substitution and distinction between ambiguity-removing syntax and cosmetic synonyms support concern, not causal proof of harm (Attachment 2, G-042).

**RECOMMENDATION:** Yes, concept makes sense today, carried by enforceable semantic feedback and reliable editing interfaces—not by claim that models need unfamiliar syntax.

## 2. Is a new language the right vehicle?

**HYPOTHESIS — strongest case against:** Existing language plus restricted subset, semantic edit tools, structured diagnostics and task-specific checkers could deliver most proposed benefits without new vocabulary, library gaps or compiler defects. Familiarity also lets models reuse known examples instead of repeatedly translating concepts.

**EXTERNAL (unverified):** Rust tooling includes machine-readable diagnostics and editor-oriented semantic services that could support such product. Voice B must check locally available compiler, editor services, output formats and whether required operations work inside project folder without downloads.

**HYPOTHESIS — strongest case for:** Language designed around checked edits, contracts and effect boundaries could make these guarantees compositional rather than optional conventions. Its strongest justification would be semantic restriction that existing-language tools cannot enforce reliably—not convenience of bundling tools.

**RECOMMENDATION — choice:** Choose existing-language tooling as default vehicle. Freeze TML feature expansion, but retain current compiler as experimental challenger rather than discard repository or rewrite everything.

**RECOMMENDATION — reversal condition:** New language wins if matched trials show repeatable task-completion advantage after existing-language baseline receives comparable diagnostics, documentation access and checking. Alternatively, demonstrate important required guarantee that baseline cannot enforce without effectively defining new language subset.

## 3. The premise you would write today

**HYPOTHESIS — falsifiable premise:** On bounded code-repair tasks involving contracts, resource boundaries and renames, model-facing TML environment will produce more behaviorally correct repairs within equal time and call budgets than comparably equipped Rust environment.

**RECOMMENDATION:** No attachment establishes any capability models categorically cannot obtain from existing languages and tooling. Treat following as required differentiators to prove, not exclusive capabilities already possessed:

- **RECOMMENDATION — checked semantic edits:** Toolchain must accept definition-targeted changes, detect stale targets and validate resulting references across renames. Advantage must survive comparison with existing semantic rename tools; source-level `@id` syntax is optional.
- **RECOMMENDATION — executable obligations:** Toolchain must report which declared property failed, with usable input or execution evidence where available, and explicitly distinguish enforced, unchecked and unsupported obligations. Contracts and resource restrictions must mean more than documentation.
- **RECOMMENDATION — bounded repair feedback:** Toolchain must return structured diagnostics and definitive execution results quickly enough to permit more successful repairs within fixed budget. Execution must use production compilation path rather than convenient test-only semantics.

**HYPOTHESIS:** If existing-language tools deliver all these equally well, new-language premise fails even if TML remains usable.

## 4. What follows for what exists

**RECOMMENDATION:** “Required” below means required capability, not approval for immediate implementation. “Neutral” means keep while measured maintenance burden remains negligible; “outside” means freeze expansion, then consider deletion when dependencies permit.

| Area | Classification and action |
|---|---|
| Renamed vocabulary | **RECOMMENDATION — NEUTRAL:** Freeze current spelling for experiment. Do not spend stabilization effort on wholesale reversal. Test cosmetic synonyms separately before making permanent policy. Ambiguity-removing syntax is distinct from synonym renaming (Attachment 3, P-03; Attachment 2, G-042). |
| Classes, second object model | **RECOMMENDATION — OUTSIDE:** Freeze. Remove only after identifying dependent library uses and migration cost. Another dispatch and inheritance model does not follow from proposed premise. |
| Two code generators | **RECOMMENDATION — OUTSIDE as permanent architecture:** Require reliable production code-generation path, not permanent duplication. Preserve other generator only for explicit migration or differential-testing purpose. **FACT:** Generators currently divide coverage, and older generator handles almost all test files (Attachment 3, P-05). |
| Own native backend | **RECOMMENDATION — OUTSIDE:** Freeze. Replacing LLVM needs demonstrated obstacle that narrower feedback-loop work cannot remove. |
| Breadth of `lib/std` | **RECOMMENDATION — NEUTRAL for working essentials; OUTSIDE for breadth expansion:** Keep components needed by selected workloads. Freeze ecosystem-parity ambitions. **FACT:** Current library spans many unrelated domains (Attachment 3, P-04). |
| AI: CUDA, LoRA, inference | **RECOMMENDATION — OUTSIDE:** Freeze. Model-written code does not imply model-training runtime. |
| Database and HTTP groups | **RECOMMENDATION — NEUTRAL for existing acceptance workloads; OUTSIDE for new products:** Repair correctness when exercised by selected applications. Freeze new drivers, ORM parity and feature breadth. |
| Package manager | **RECOMMENDATION — OUTSIDE for now:** Local experiment needs reproducible dependencies, not necessarily new package ecosystem. Reconsider only when dependency acquisition blocks accepted workload. |
| Self-hosting | **RECOMMENDATION — OUTSIDE:** Keep `compiler-tml/` frozen. Compiler implementation language does not establish model-facing benefit. |
| Model server inside compiler | **RECOMMENDATION — NEUTRAL:** Keep working interface, but embedding server inside compiler is not premise requirement. |
| Structured tool output | **RECOMMENDATION — REQUIRED:** Models need precise, truthful failure records and supported operations. **FACT:** Existing server, structured results and documentation tools have observed uptake (Attachment 3, P-06). |
| Contracts | **RECOMMENDATION — REQUIRED for selected repair workloads:** Complete and test small honest subset before expanding syntax. Unsupported enforcement must fail explicitly or be unmistakably reported as unchecked. |
| Effects and capabilities | **RECOMMENDATION — REQUIRED as narrowly checked resource boundary:** Start only with boundaries needed by selected tasks; defer general effect system. |
| Stable IDs | **RECOMMENDATION — REQUIRED as durable semantic addressing:** Require stable edit targets, not founding README’s exact inline representation. |

**FACT:** Existing base includes crashes, layout defects, nondeterministic outcomes and memory errors (Attachment 3, P-05). **RECOMMENDATION:** These are prerequisite correctness work, not competing optional features; faster incorrect feedback cannot validate premise.

## 5. A rule against random features

**RECOMMENDATION — admission rule:**
- Name specific model task and current failure, with reproducible example.
- State expected observable improvement and failure threshold.
- Compare cheapest tooling-only or existing-library alternative.
- Bound implementation and maintenance scope; identify production-path test.
- Admit only when accepted workload needs it and prerequisite correctness checks pass.

**FACT:** Feature queue contains 34 tasks in groups below; grouping does not establish individual merit (Attachment 3, P-07).

| Group | Decision |
|---|---|
| Native backend | **RECOMMENDATION — REJECT:** Current premise supplies no need to replace LLVM. Reopen only with measured blocker and cheaper alternatives ruled out. |
| AI | **RECOMMENDATION — REJECT:** CUDA, training, distributed execution and serving solve different product problem. |
| Databases | **RECOMMENDATION — REJECT** new drivers and ORM parity. **DEFER** performance until existing database workload runs correctly and identifies specific blocking cost. |
| HTTP | **RECOMMENDATION — ADMIT** benchmark task only if it measures production path for accepted workload. **DEFER** optimization until correctness and bottleneck are demonstrated. **REJECT** new database integration and `io_uring` backend under current premise. |
| Package manager | **RECOMMENDATION — DEFER:** Admit only reproducible local dependency operation shown necessary for accepted task; reject ecosystem breadth as justification. |
| C++ subset front end | **RECOMMENDATION — REJECT:** Adds language surface without demonstrated repair advantage. |
| Automatic parallelisation | **RECOMMENDATION — REJECT:** Separate optimization research, not prerequisite for model-facing correctness. |
| Cross-compilation | **RECOMMENDATION — DEFER:** Owner must first accept concrete non-Windows target workload. |
| Self-hosting | **RECOMMENDATION — REJECT:** Frozen component stays frozen. |
| Cranelift backend | **RECOMMENDATION — DEFER:** Reopen only if measured production feedback bottleneck survives cheaper fixes and backend cost is bounded. |

**RECOMMENDATION:** Apply same rule to stabilization queue. “Stabilization” label alone does not justify new allocator or SIMD hash map; Attachment 3, P-07 includes both under that heading.

## 6. The cheapest way to find out you are wrong

**RECOMMENDATION:** Run bounded paired repair trial, not syntax quiz. This tests whole current environment, not causal effect of vocabulary or grammar.

1. Voice B should first confirm that an existing local Rust toolchain and gateway are usable. Keep prompts, sources, logs and outputs inside named experiment folder under project. Use no downloads, temporary directories, worktrees or repository copies. If TML needs rebuilding, use only `scripts\build.bat`.
2. Prepare six small paired repair tasks: two contract-related behavioral repairs, two resource-boundary repairs and two cross-definition rename repairs. Use only semantics both environments actually support. Supply equivalent specifications, API references and visible tests; retain hidden behavioral checks.
3. Use two model families, giving twelve paired outcomes. Randomize language order and use fresh contexts. Set equal proposed budgets of two tool calls and ninety seconds per task-language run; use bounded concurrency to fit experiment window.
4. Give Rust equivalent structured access to compiler output, documentation and tests. Require ordinary production build path for both languages. Do not introduce test-only interpreter or bypass TML code generator.
5. Score final hidden-test success plus compliance with task restrictions. Record timeout, compiler failure and unsupported operation separately, but count each against delivered environment rather than silently excluding it.

**HYPOTHESIS — prediction:** TML will achieve at least three additional successful repairs across twelve paired outcomes. These numbers define proposed experimental threshold; they are not repository findings.

**RECOMMENDATION — falsification threshold:** Net TML advantage below three successes falsifies operational prediction for this trial. TML matching or losing to Rust would strengthen recommendation against new-language vehicle; larger repeatable advantage would change position toward retaining it.

**HYPOTHESIS — main confound:** Comparison mixes language familiarity, compiler maturity and interface quality. It cannot identify syntax effects, but those delivery costs remain relevant to decision about building new language.

**RECOMMENDATION:** Run trial against existing functionality now; do not first spend weeks building favorable demonstration. Passing would justify replication, not broad feature restart.

**RECOMMENDATION — closing objection:** Attachment 2, G-040 frames dropped pillars too generously: contracts describe selected properties, not complete correctness, and stable identity can be tooling feature rather than language feature. Attachment 3, P-07 also risks protecting speculative additions through “stabilization” label. Request’s strongest leading assumption is that model-oriented benefits must be unavailable elsewhere; better test is whether TML delivers enough additional correct work to justify owning another compiler and ecosystem.
