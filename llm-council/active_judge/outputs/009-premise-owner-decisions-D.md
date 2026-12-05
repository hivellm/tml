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
