**RECOMMENDATION:** Choose packed local/imported plus ordinary control as required matrix; keep ordinary AST/MIR comparison optional. **HYPOTHESIS:** Required cases will show zero physical-layout disagreements and zero runtime predicate failures, but passing field checks will leave unobserved size calculations unresolved.

## Evidence status

**RECOMMENDATION:** Read “smallest discriminating matrix” as testing current packed reconstruction and reachable size consumers, not proving agreement across every generator.

**FACT — attached `013-layout-proposals-C.md`, “Scope and controls,” citing file 07, G-111:** Historical layout findings were inspection claims, not executed layout probes. File 07 itself is not attached here; quoted findings remain secondhand evidence.

**FACT — `docs/specs/25-DECORATORS.md`, §§8.2.3–8.2.6; no finding IDs supplied:** Specification claims imported packed support, AST routing for packed types, and constant struct `align_of` behavior.

**FACT — `.rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md`, tasks 1.4–1.7; no finding IDs supplied:** Task file claims incomplete payload typedefs, constant struct alignment, missing imported SIMD handling, and MIR `size_of` lowering to unit.

**RECOMMENDATION:** Treat these as B-authored, unverified current-code claims—not results from this experiment. Task entries mentioning earlier probes supply neither current binary provenance nor current repeat measurements. B must check current implementation and exercised paths before using them as explanations.

## Strongest objections to proposed scopes

### Packed-only local/imported/control

**RECOMMENDATION:** Accept F’s scope, but reject its equation of language-visible size with internal computed layout. Passing packed reads can coexist with unreachable or unused wrong-size calculations. Without traced size consumers, this scope answers reconstruction and field behavior only.

**RECOMMENDATION:** Reject F’s claim that ordinary AST/MIR comparison necessarily falls outside approved scope (`013-layout-proposals-F.md`, “AST/MIR boundary”). Judge explicitly requests evaluation of that scope. Its optional status follows feasibility and discrimination, not prohibition.

**RECOMMENDATION:** Strengthen F’s field-read probe with isolated mutation and neighbor checks. Constructors and readers can share one mistaken convention; initial reads alone provide weak discrimination.

### Ordinary AST/MIR plus packed

**RECOMMENDATION:** C/D offer broader discrimination, but their strongest weakness is setup cost: verified distinct routes, equivalent drivers, reliable result reporting, independent LLVM layout interpretation, and size tracing all compete with required repeats.

**FACT — tasks file, task 1.7:** B-authored claim says MIR `size_of[T]()` fails with `K001`.

**RECOMMENDATION:** Therefore exclude `size_of` from optional cross-generator driver unless B disproves or resolves that claim through existing supported behavior. Do not change routing to make size queries work and still call result an ordinary MIR size comparison.

**RECOMMENDATION:** Prefer D’s simpler ordinary shape over C’s additional imported ordinary case. Avoid Bool in baseline: mixed-width integer fields already discriminate packing without adding Boolean storage semantics.

### Added Bool/repr/SIMD

**RECOMMENDATION:** Reject this expansion for required matrix. Bool adds representation questions; repr adds tag/payload lowering; SIMD adds vector representation and import metadata. These need different causal evidence, not more instances of packed control.

**FACT — `013-layout-proposals-E.md`, C5:** SIMD comparison proposes adding `Drop` to force AST.

**RECOMMENDATION:** Reject that pairing. Drop changes behavior beyond generator selection and complicates attribution. If SIMD becomes optional, prefer local/imported AST comparison with routing independently verified.

**FACT — tasks file, task 1.6:** B-authored claim identifies imported SIMD reconstruction sites as missing `is_simd`.

**RECOMMENDATION:** This makes imported SIMD more targeted than E’s speculative MIR-versus-Drop pair, but does not justify adding it before required packed measurements finish. Bool and repr remain deferred. Do not add flags, explicit discriminants, or alignment probes merely because task file lists them.

## Corrections required before feasibility decision

**RECOMMENDATION:** Reject E’s renamed-type threshold and A’s broad failure thresholds. LLVM names, textual differences, nondeterminism, verifier rejection, and runtime assertion failures alone do not establish layout disagreement.

**EXTERNAL (unverified):** LLVM identified-type names can differ without physical layout differing. B must trace actual allocation, GEP, load/store, and call uses to relevant definitions and check vendored LLVM behavior. A `.0` suffix is an investigation lead, not causal evidence.

**RECOMMENDATION:** Compare allocation size, ABI alignment, field offsets, and applicable access-alignment promises—not raw IR equality. Record textual instability separately. Require stable physical discrepancy or traced layout-caused behavior across all three requested repeats.

**RECOMMENDATION:** Missing packed emission counts only after identifying active representation of intended source type and confirming its packing contract. It does not establish wrong generator selection: AST emission can be wrong too.

**RECOMMENDATION:** Reject A/E’s IR-artifact generator attribution. Observe actual generator branch through existing diagnostics or debugger evidence tied to each compilation. IR resemblance and absence of MIR dumps are insufficient.

**FACT — `013-layout-proposals-A.md`, Case 2:** `write_a(p:IP, v:I8)` returns `Unit`; caller subsequently checks only unchanged `b`.

**RECOMMENDATION:** That probe does not establish caller mutation. B must verify TML parameter semantics. Prefer mutation directly in caller, or supported helper returning mutated aggregate followed by checks of changed field and every neighbor. Use mutable references only after verifying syntax and semantics. Do not interpret a by-value local mutation as caller write-through.

**RECOMMENDATION:** Treat all snippets as structural sketches. Verify imports, enum matching, mutability, entry point, assertions, returns, and explicitly typed literals against current passing examples. Unsupported `match`, module paths, or immutable assignments produce blocked probes, not layout findings. Avoid supplying replacement syntax before B checks it.

## Required matrix and baseline

**RECOMMENDATION:** Use identical supported driver operations and mixed-width integer shape, such as `I8`, `I32`, `I8`. Preserve field order and source-level checks across cases.

| Required case | Comparison | **HYPOTHESIS — preregistered prediction** |
|---|---|---|
| Ordinary local control | Harness and ordinary-layout baseline | Zero runtime predicate failures; zero measured size/oracle discrepancies. |
| Packed local | Packing versus ordinary control | Packing contract preserved; zero runtime failures; zero discrepancies for language-visible allocation size, if measured. |
| Packed imported | Declaration-location change versus packed local | Zero differences in allocation size, ABI alignment, or offsets; zero runtime failures. |

**RECOMMENDATION:** Ordinary control must use same verified AST route as packed cases. A supported routing declaration may be shared across drivers. Confirm imported packed case reaches imported reconstruction site; importing a type does not itself prove that coverage.

**RECOMMENDATION:** Use this sequence to prevent ambiguous comparisons:

1. Record commit, relevant working-tree changes, compiler path/hash, build provenance, target, commands, and source hashes. A clean working tree does not prove binary correspondence. Rebuild only through `scripts\build.bat` when necessary.
2. Verify supported explicit C++ parser build, retained IR, result channel, literal syntax, and generator observation. Validate result channel with passing and deliberately failing scalar predicates.
3. Run ordinary control before packed cases. Check construction, every field, isolated writes, unchanged neighbors, and supported aggregate helper return.
4. Compile and execute each required case three times, as requested by judge. Save separate logs and artifacts. Verify whether each invocation lowers source or reuses cache.
5. Inspect emitted operations to ensure intended field and call operations were exercised. If optimized away, report coverage loss rather than assuming runtime memory behavior was tested.

**RECOMMENDATION:** Prefer supported `tml build --stage=parser:cpp` executable path after B verifies command semantics. Tests are fallback for required AST cases only. If tests add imports, wrappers, or different routing from user builds, disclose differences and justify them as supported AST-path coverage; do not claim equivalent standalone-build coverage.

## Metrics: keep authorities separate

**RECOMMENDATION:** Record following separately for every repeat:

- **Calculator reachability:** producing function, input type/string, caller, returned quantity, and actual consumer. Source inspection alone proves no execution.
- **Language-visible size:** supported operation, observed value, documented meaning, and traced lowering. Do not assume it invokes handwritten calculator.
- **LLVM allocation layout:** active emitted type, target triple, data layout, allocation size, ABI alignment, field offsets, and allocation/access operands.
- **Runtime behavior:** field values after construction and each mutation, unchanged-neighbor checks, supported helper return, and separate compile/link/launch/program statuses.

**EXTERNAL (unverified):** LLVM `DataLayout` can distinguish allocation size, store size, alignment, and offsets. B must verify available vendored tooling and exact module data layout. Compare like quantities; calculator returning another quantity is not wrong merely because it differs from allocation size.

**RECOMMENDATION:** Prefer existing independent LLVM inspection support. A small `.sandbox/` IR companion is optional only when supported tooling already exists. Label companion as LLVM interpretation, not TML runtime evidence. If unavailable, report type text without claiming measured offsets.

**HYPOTHESIS:** Any exercised calculator intended to return aggregate allocation size will match LLVM allocation size: predicted discrepancy count is zero. A traced mismatch across required repeats falsifies this prediction. Unreached calculator leaves prediction untested.

## Optional cases, thresholds, and stop rules

**RECOMMENDATION:** First optional addition is ordinary MIR twin of already verified ordinary AST control. Include only when supported generator observation and equivalent result channel already work. Prediction: zero physical-layout differences and zero runtime failures. Any repeatable physical difference falsifies layout-agreement prediction, but still needs semantic analysis before being called language defect.

**RECOMMENDATION:** Imported SIMD is later optional candidate only if B’s feasibility report establishes supported syntax, active reconstruction, and enough remaining time for complete repeats. Do not begin it at expense of required evidence. Bool/repr remain excluded.

**RECOMMENDATION:** Apply these thresholds:

- **Stable internal disagreement:** Intended layout quantity differs from independent LLVM interpretation across all three repeats, with matching type, target, and traced consumer.
- **Stable reconstruction disagreement:** Equivalent local/imported types differ physically across all repeats under verified relevant emission paths.
- **Layout-caused runtime failure:** Repeated field failure connects to wrong field selection, offset, allocation extent, ABI handling, or access alignment.
- **No disagreement observed:** Required measured comparisons agree and runtime checks pass. List unavailable observables.
- **Inconclusive:** Missing provenance, generator evidence, reconstruction coverage, independent oracle, or unsupported syntax prevents corresponding conclusion.

**RECOMMENDATION:** Stop expansion once stable causal discrepancy is captured; finish its required repeats and baseline evidence only. If control fails, stop packed-specific attribution. Preserve control failure for classification rather than assuming environment failure. If repeats differ, classify instability and stop layout verdict pending causal evidence.

**RECOMMENDATION:** Stop at owner’s one-hour limit, including rebuild and setup. Keep scratch, logs, sources, and artifacts under `.sandbox/`; remain on same machine and compiler. No temporary directories, worktrees, repository copies, external transfers, `.env`, `compiler-tml/`, new runtime code, architecture work, or repairs.

## Evidence changing position

**RECOMMENDATION:** Change toward confirmed current defect only on repeated, causally identified layout disagreement. Change toward lower packed-path risk when imported reconstruction is reached, independent layout agrees, exercised size consumers agree, access alignments are valid, and field checks pass.

**RECOMMENDATION:** Passing runtime checks without calculator reachability or independent layout evidence changes only runtime-field assessment. It does not establish harmless duplication, complete repair, or generator-wide correctness.
