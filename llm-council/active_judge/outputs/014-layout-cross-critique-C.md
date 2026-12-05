**RECOMMENDATION:** Run packed local/imported/control matrix first; reserve ordinary AST/MIR pair as optional extension. **HYPOTHESIS:** Packed emission and field behavior will agree, while size-calculator reachability will remain decisive missing evidence. **RECOMMENDATION:** Treat specification and task entries as B-authored current-code claims requiring confirmation, not experimental results.

## Evidence status

**FACT — attachment status:** `013-layout-proposals-C.md`, “Scope and controls,” cites historical findings G-110/G-111 and explicitly distinguishes inspection from executed probes. Original file 07 is not attached; those findings reach this review through proposal quotations.

**FACT — document claims, not measured results:** `docs/specs/25-DECORATORS.md`, §§8.2.3–8.2.6, claims imported packed support, AST routing, and fixed struct `align_of` behavior. `.rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md`, items 1.4–1.7, claims payload reconstruction gaps, fixed struct alignment, incomplete imported SIMD handling, and MIR `size_of` failure. Neither attachment supplies finding IDs or experiment artifacts establishing those claims here.

**RECOMMENDATION:** B must confirm relevant current source, binary provenance, and reached branches before using those claims to interpret probes. Task item 1.7 makes adding `size_of` to ordinary MIR baseline particularly risky: it could block compilation or change routing rather than measure layout.

## Strongest objection to each scope

### Packed-only local/imported/control — F, narrowed A

**RECOMMENDATION:** Accept this as smallest first experiment, not comprehensive test of duplicated layout logic.

**HYPOTHESIS:** Repaired emission can agree while every constructor and field access shares same layout assumptions. Passing field checks then says nothing about dormant calculator or ordinary MIR emission.

**RECOMMENDATION:** Reject F’s identification of “computed layout” solely with language-visible size. Record language-visible size separately from internal calculator output and its consumer. Packed IR plus unexpected size establishes disagreement only after B verifies matching type, target, size contract, and execution path.

**FACT — proposal content:** `013-layout-proposals-A.md`, Case 2, uses `write_a(p:IP, v:I8)` and then rereads caller’s `x`; helper returns `Unit`.

**HYPOTHESIS:** If `p` has ordinary by-value semantics, caller remains unchanged regardless of helper mutation. That check therefore does not demonstrate caller mutation or isolated-neighbor preservation inside helper.

**RECOMMENDATION:** Mutate caller’s local directly. For cross-module mutation, use supported helper that checks changed field and unchanged neighbors internally, then returns modified aggregate for reassignment. Use mutable-reference helper only if existing examples establish syntax and semantics. Do not assume any sketch compiles.

### Ordinary AST/MIR plus packed — C, D

**RECOMMENDATION:** Prefer D’s smaller matrix over C’s additional imported ordinary case if cross-generator coverage becomes feasible.

**HYPOTHESIS:** Strongest objection is feasibility cost: verified MIR route, semantically harmless AST selector, retained operations, and independent layout oracle can consume budget before packed comparison completes.

**RECOMMENDATION:** Do not make ordinary AST/MIR comparison mandatory merely because historical routing suggests unused generic declaration selects AST. B must observe actual branch entry. If selector adds calls, imports, destructors, or layout changes, document confound rather than call programs equivalent.

**RECOMMENDATION:** Keep optional ordinary pair free of `Bool` and `size_of` initially. Mixed-width integer struct already distinguishes alignment handling without introducing another representation question.

### Added Bool/repr/SIMD — A, E

**RECOMMENDATION:** Defer all three from required matrix.

**HYPOTHESIS:** Strongest objection is multiplication of mechanisms without isolated contrasts. `Bool` adds storage representation; repr adds enum tag/payload lowering; SIMD adds vector representation and imported metadata. Failure no longer identifies packed reconstruction.

**FACT — proposal content:** `013-layout-proposals-E.md`, C5b, adds `Drop` to select AST; `013-layout-proposals-A.md`, Case 3, assumes enum and `match` syntax.

**RECOMMENDATION:** Reject `Drop` as SIMD routing control here: it changes ownership and lowering behavior. Treat enum, import, mutation, entry-point, and literal syntax as sketches until B finds supported examples.

**RECOMMENDATION:** If SIMD becomes separate later probe, prioritize local/imported comparison suggested by task item 1.6, after confirming claim. Do not infer SIMD routing gap merely because specification routing list omits SIMD.

## False-positive corrections

**EXTERNAL (unverified):** LLVM identified-type names and suffixes do not independently establish physical-layout disagreement. B must resolve each definition, trace relevant uses, and compare physical properties for corresponding source types.

**RECOMMENDATION:** Reject E’s `.0` rename criterion. Likewise, ignore harmless symbol naming, ordering, metadata, and textual differences when deciding layout agreement.

**RECOMMENDATION:** Reject IR resemblance as generator evidence, including A’s proposed AST artifacts and E’s learned naming markers. Use existing branch-entry diagnostics, debugger observation, or narrowly scoped diagnostic at actual selection branch. Static routing inspection supports observation; it cannot replace it.

**RECOMMENDATION:** Classify nondeterminism separately. Differing IR or exit results require provenance, cache, and causal-layout investigation; nondeterminism alone is not layout defect.

**RECOMMENDATION:** Runtime assertion failure alone is behavioral failure. Require wrong field operation, physical offset, allocation extent, or invalid alignment promise linked to failure before calling it layout-caused.

**EXTERNAL (unverified):** Different LLVM scalar field types need not imply different aggregate allocation sizes or offsets. B must use exact target data layout and actual access operations; `i1` versus `i8` alone cannot prove E’s claimed silent offset divergence.

## Required matrix and baseline

**RECOMMENDATION:** Interpret request as testing currently supported production compilation routes, not forcing packed through MIR.

| Required case | Construction | Baseline comparison |
|---|---|---|
| Ordinary control | Local mixed-width integer struct, without decorator | Validates supported construction, calls, returns, isolated mutation, reporting, and IR capture |
| Local packed | Same fields and driver, verified `@packed` | Tests packing against ordinary control |
| Imported packed | Same packed definition moved into `.sandbox/` module | Tests local/imported reconstruction and supported aggregate boundary |

**RECOMMENDATION:** Use same verified AST selector across cases where needed, with control also observed on AST. If no harmless selector is available, disclose generator difference; do not attribute control/local-packed difference solely to packing.

**RECOMMENDATION:** Imported helper must actually reach imported reconstruction site. If source inspection and branch observation show another emission site wins, report narrower coverage rather than historical-site coverage.

**RECOMMENDATION:** Check every field after construction, after each isolated local mutation, and after supported helper return. Verify changed field as well as unchanged neighbors. Confirm relevant operations remain in retained IR; do not invent optimization flags.

## Feasibility sequence and stop rules

**RECOMMENDATION:** B should use this bounded sequence:

1. Keep scratch sources, logs, and probe artifacts under `.sandbox/`. Do not use temporary directories, worktrees, repository copies, `.env`, or `compiler-tml/`.
2. Record commit, relevant working-tree changes, compiler path and hash, build configuration, and evidence connecting executable to source. Rebuild only through `scripts\build.bat`. Clean Git status alone does not establish executable provenance.
3. Verify supported explicit C++ parser build command, artifact retention, syntax, imports, and result channel. Validate reporting with a passing predicate and a deliberately failing predicate.
4. Verify generator observation and imported emission-site coverage. Use one machine and compiler executable throughout.
5. Run control, local packed, and imported packed through three compile/execution repeats each, as judge requires. Establish whether commands regenerate code or reuse cache; repeated execution is not repeated lowering.
6. Stop required matrix on stable causal discrepancy after required repeats. Preserve evidence; do not repair or expand scope.

**RECOMMENDATION:** Cap preflight at one quarter of allowed hour. If provenance, supported parser path, generator observation, or reporting remains unresolved, report blocked experiment. Stop adding cases once remaining time cannot accommodate their complete three-repeat comparisons.

**RECOMMENDATION:** Prefer explicit-parser builds for all cases. If tests are necessary, disclose harness imports and verify whether tests share user-program codegen entry and generator. Different lowering path limits conclusion to test route; it cannot establish user-build behavior.

## Metrics, thresholds, predictions

**RECOMMENDATION:** Record these separately before judging agreement:

- **Calculator reachability:** producing function, exact input, returned value, caller, and downstream use. Unreached calculator remains untested.
- **Language-visible size:** supported query result, contract, implementation, and route. Do not assume it invokes suspected calculator.
- **LLVM allocation layout:** exact emitted type, target triple, data layout, allocation size, ABI alignment, field offsets, and access alignments where independently obtainable.
- **Runtime field behavior:** construction, reads, isolated writes, helper boundary, and reporting outcomes.

**EXTERNAL (unverified):** LLVM data-layout facilities can supply allocation size and field offsets. B must confirm compatible available tooling and module’s exact data layout. If oracle setup exceeds budget, report byte properties unmeasured; type text is not measured offset.

**HYPOTHESIS — preregistered predictions:**

| Case | Prediction | Falsifier |
|---|---|---|
| Ordinary control | Zero runtime predicate failures; available size observations agree with LLVM allocation size | Stable contrary result with validated reporting |
| Local packed | Packed physical layout; zero runtime predicate failures | Nonpacked active representation or stable behavioral failure |
| Imported packed | Zero physical-layout differences from local packed; zero runtime predicate failures | Stable physical difference or behavioral failure |
| Any reached size facility | Zero size disagreements with matching LLVM allocation-size oracle | Stable mismatch for same type, target, and size contract |

**RECOMMENDATION:** Require discrepancy in all three required repeats before calling it stable. Behavioral prediction can be falsified without establishing layout cause; keep those conclusions separate. A verifier failure counts only when incompatible layout definitions or operations cause rejection.

**RECOMMENDATION:** Optional priority is ordinary integer AST/MIR pair, then imported ordinary case if needed to isolate reconstruction. Bool, repr, SIMD, alignment-query probes, and new oracle tooling remain optional, not substitutes for finishing required matrix.

## Evidence changing position

**RECOMMENDATION:** Stable calculator/LLVM disagreement with identified consumer would raise immediate layout risk even if field reads pass. Stable runtime failure causally tied to extent, offset, field index, or access alignment would establish stronger user-program consequence.

**RECOMMENDATION:** Agreement across reached calculators, language-visible size, independent LLVM layout, and runtime checks would lower concern for tested paths. Clean field checks with unreachable calculator or unavailable oracle support only “no disagreement observed in measured properties.” Neither outcome authorizes architecture work or repairs in this cycle.
