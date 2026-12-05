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
