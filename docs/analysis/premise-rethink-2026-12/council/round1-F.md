TML’s original concept makes sense only if it becomes a toolchain-centered language for reliable model editing, not a broad replacement ecosystem. Its strongest parts are machine-checkable semantic boundaries and fast structured feedback, not cosmetic syntax divergence.

## 1. The concept of 2025-12-21, claim by claim

### a. Existing languages were designed for humans, and models need something different.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Models inherit human-language training and benefit from familiar languages, so “different” syntax alone can harm them. **FACT:** TML’s synonym vocabulary creates a permanent Rust-to-TML translation table and has caused wrong keyword use; this weakens claim that divergence helps models. (file 02, G-042)  
**HYPOTHESIS:** Models do need different *interfaces*: deterministic diagnostics, machine-readable results, stable references, fast validation, and semantic constraints.

### b. Deterministic parsing: LL(1), one token with one meaning.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Simple grammar helps generation, parsing, repair, and diagnostic locality. But models rarely need to manually disambiguate parser states; compiler diagnostics already resolve many syntax failures.  
**FACT:** TML is not strictly LL(1): parser uses two-token lookahead and backtracking. (file 02, G-043) **RECOMMENDATION:** Keep grammar simplicity where it removes real ambiguity, but stop treating LL(1) as core product promise.

### c. Explicit over implicit.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Explicit control-flow markers can improve local repair because model sees boundaries and obligations. Mandatory `return` and `then` alone do not establish semantic correctness.  
**RECOMMENDATION:** Require explicitness only when tool can check useful consequence: ownership, effects, authority, error path, contract, or state transition.

### d. No macros.

**Verdict: SOUND.** **HYPOTHESIS:** Unrestricted macros hide generated code, weaken local reasoning, complicate diagnostics, and make model edits less predictable.  
**RECOMMENDATION:** Keep no user macros. Permit compiler-owned derives or decorators only if expansion is inspectable, deterministic, and tool can expose generated source and diagnostics.

### e. Stable IDs on definitions.

**Verdict: SOUND.** **HYPOTHESIS from experience writing and repairing code:** Name-based references make patches fragile after renames, overload changes, generated code, and repeated symbols. Stable definition IDs could let tools make exact edits and semantic references without re-resolving natural-language names.  
**FACT:** No stable-ID mechanism exists; traced identity uses name strings. (file 02, G-040) **RECOMMENDATION:** Restore this pillar only with explicit lifecycle rules: creation, persistence, copy behavior, rename behavior, deletion, merge conflicts, and source visibility.

### f. Declared effects and capabilities.

**Verdict: SOUND.** **HYPOTHESIS from experience writing and repairing code:** Models often produce code with unclear I/O, mutation, network, filesystem, process, database, and unsafe boundaries. Checked effects and capabilities can make forbidden behavior mechanically rejectable before runtime.  
**FACT:** Current checker has no effect, capability, or purity mechanism. (file 02, G-040) **RECOMMENDATION:** Make capabilities narrow and concrete first: filesystem, network, process, database, nondeterminism, unsafe memory, and mutation where applicable.

### g. Formal contracts.

**Verdict: PARTLY SOUND.** Contracts give model and toolchain explicit correctness obligations, but runtime assertions alone do not make generation deterministic or prove behavior.  
**FACT:** `pre:` is type-checked and emits runtime panic in one generator; `post(result):` type-checks but emits no code; tests lack violated-precondition and postcondition coverage. (file 02, G-040) **RECOMMENDATION:** Keep contracts, but define them as executable checks plus counterexample-oriented diagnostics before pursuing theorem proving.

### h. Rust’s semantics under a different surface.

**Verdict: PARTLY SOUND.** **HYPOTHESIS:** Rust-like ownership, type safety, and native output are credible foundations for reliable generated systems code. A renamed surface is not itself model optimization, because models already know Rust vocabulary better than TML-specific synonyms.  
**FACT:** `[T]` and `do(x)` address grammar ambiguity, while names such as `Maybe`, `Outcome`, `behavior`, and `duplicate` are synonym renames. (file 02, G-042) **RECOMMENDATION:** Preserve semantic and ambiguity-driven differences; reverse or alias cosmetic vocabulary differences toward established terminology.

**Yes, concept as a whole makes sense today, if semantic constraints plus fast structured tool feedback carry it; syntax novelty does not.**

## 2. Is a new language the right vehicle?

**Strongest no-new-language case.** Rust plus a restricted profile, linter, capability manifest, contract framework, stable-symbol tool, structured compiler server, and model-oriented test protocol could reuse massive model familiarity, mature tooling, existing libraries, and production validation. **HYPOTHESIS:** This route reaches useful feedback quality sooner because it avoids maintaining parser, type checker, borrow checker, backend, runtime, library, package ecosystem, and compatibility surface.

**Strongest own-language case.** Rust extensions cannot easily guarantee first-class stable IDs, uniform contracts, mandatory capability declarations, constrained syntax, canonical semantic diffs, and one coherent machine protocol. **HYPOTHESIS:** A language owns syntax, semantics, metadata, compiler diagnostics, and source transformations together; external tools remain optional, partial, or bypassable.

**Choice: own language, but narrow its mission.** **RECOMMENDATION:** TML should exist only if it delivers guarantees unavailable as an enforced Rust profile. Rust-profile side wins if voice B can show equivalent stable references, checked authority boundaries, contract diagnostics, and model feedback loop without compiler forks or pervasive annotations.

## 3. The premise I would write today

**TML helps models produce and repair correct native programs better than Rust when its compiler gives faster, structured, semantic feedback and enforces stable identity, declared authority, and executable behavioral obligations.**

Three required things:

1. **RECOMMENDATION:** Give stable, machine-addressable identities for definitions and diagnostic targets across renames and refactors.
2. **RECOMMENDATION:** Reject undeclared authority and behavior through checked capabilities, effects, ownership boundaries, and contracts.
3. **RECOMMENDATION:** Give model-facing structured output with exact location, failed rule, counterexample or failing input where possible, and a fast enough validate-repair loop.

**FACT:** Compiler server, structured test output, and documentation tools exist and had measured uptake. (file 03, P-06) **FACT:** Smallest-test first run takes about eight seconds, mostly regenerating library code. (file 03, P-05)

## 4. What follows for what exists

| Item | Classification | Reason |
|---|---|---|
| Renamed vocabulary | OUTSIDE premise | **FACT:** Cosmetic synonyms add translation burden; only ambiguity-driven forms have stated grammar value. (file 02, G-042) |
| Second object model, classes | OUTSIDE premise | **HYPOTHESIS:** It adds language surface without advancing identity, authority, contracts, or feedback. |
| Two code generators | NEUTRAL | **FACT:** Current LLVM generation is partial and has two generators. (file 03, P-05) Keep only while consolidation protects correctness. |
| Own native backend | OUTSIDE premise | **HYPOTHESIS:** Backend replacement does not prove model-programming premise. Freeze until core guarantees work. |
| Breadth of `lib/std` | OUTSIDE premise | **FACT:** `lib/std` spans fifty top-level entries. (file 03, P-04) Freeze breadth; retain only dependencies needed for premise demonstrations. |
| AI group: CUDA, LoRA, inference | OUTSIDE premise | **HYPOTHESIS:** Domain libraries do not establish model-authored-code reliability. |
| Database group | OUTSIDE premise | **FACT:** Real TML database application was abandoned and rewritten in Rust. (file 03, P-05) Freeze new drivers and parity work. |
| HTTP group | OUTSIDE premise | **HYPOTHESIS:** HTTP breadth is product scope, not premise proof. |
| Package manager | NEUTRAL | Needed eventually for usable language, but not before core premise evidence. |
| Self-hosting | OUTSIDE premise | **FACT:** Self-hosted compiler is frozen. (file 03, P-02) It proves implementation capability, not model advantage. |
| Compiler model server and structured output | REQUIRED | **FACT:** These exist specifically for models and show measured uptake. (file 03, P-06) |
| Contracts | REQUIRED | **FACT:** Partial implementation exists. (file 03, P-01) They provide checkable behavioral claims. |
| Effects and capabilities | REQUIRED | **FACT:** No implementation found. (file 03, P-01) They are core enforceable authority boundaries. |
| Stable IDs | REQUIRED | **FACT:** No implementation found. (file 03, P-01) They are core exact-reference mechanism. |

## 5. A rule against random features

A feature enters queue only if it strengthens stable identity, checked authority, executable obligations, or model feedback.  
It must have one compiler-checkable success condition and one failure diagnostic.  
It must work on same compiler path used for user programs.  
It must name one existing task or user workflow it improves.  
Otherwise reject or defer until premise need is shown.

| P-07 group | Decision | Condition |
|---|---|---|
| Native backend, 13 tasks | DEFER | Admit only work needed to make required semantic checks or same-path model feedback reliable. |
| AI, 6 tasks | REJECT | No direct premise link. |
| Databases, 4 tasks | REJECT | No direct premise link. |
| HTTP, 4 tasks | REJECT | No direct premise link. |
| Package manager, 2 tasks | DEFER | Admit after minimal language workflow needs dependency distribution. |
| C++ subset front end, 1 task | REJECT | Different product. |
| Automatic parallelisation | REJECT | No direct premise link. |
| Cross-compilation | DEFER | Admit only if measurement requires target portability. |
| Self-hosting | REJECT | Frozen and outside premise. |
| Cranelift backend | REJECT | Duplicates backend scope without premise proof. |

## 6. Cheapest way to find out you are wrong

**RECOMMENDATION:** Run matched repair tasks through local gateway models: same small broken programs, same tests, equal iteration budget, TML compiler server versus Rust toolchain. Score completed repairs, invalid outputs, and elapsed validate-repair cycles. Use tasks limited to syntax, rename repair, contract failure, and forbidden capability attempt.

**Prediction:** TML condition should exceed Rust condition by at least **10 percentage points** on correct repairs, or reduce median validation cycles by at least **20 percent**, for tasks exercising TML-only guarantees. These are decision thresholds, not observed facts.  
**Wrong result:** If TML fails both thresholds across participating model families, premise sentence is false enough to stop claiming language advantage.  
**Main confound:** Models know Rust far better than TML; measure both cold TML use and TML use with provided language reference and server tools.  
**FACT:** No cross-language model-writing measurement exists today. (file 02, G-041) **FACT:** Several model families can be called through local gateway, per request.

Attachments frame syntax and semantic pillars as competing choices. They are not: simple syntax is useful hygiene, but cannot carry premise alone. They also omit migration cost: restoring IDs, capabilities, and contracts needs a coherent semantic design, not isolated keywords or parser features.
