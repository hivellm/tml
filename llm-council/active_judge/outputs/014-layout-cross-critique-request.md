# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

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

Cross-critique Cycle 2 proposals. Answer under 10000 characters. Label facts with sources, hypotheses, recommendations. Give strongest objection to each proposed scope: packed-only local/imported/control; ordinary AST/MIR plus packed; added Bool/repr/SIMD. Choose smallest discriminating matrix within one hour, identify optional cases and stop rules. Review attached specification/task claims as B-authored unverified current-code claims, not experiment results. Correct false positives: LLVM renamed types, IR textual differences, nondeterminism, or runtime assertion failures alone need causal layout evidence; IR resemblance alone cannot establish generator. Distinguish size calculator reachability, language-visible size, LLVM allocation size, and runtime field behavior. Address by-value helper mutation and unsupported sketch syntax. State baseline, metrics, thresholds, and predictions for recommended cases before results; identify evidence that changes your view. Do not broaden into architecture or repairs. Constraints remain compiled state: supported explicit C++ parser build or tests, explicitly typed literals, three repeats, verified generator and compiler provenance, same machine/compiler, supported control, .sandbox/ scratch, scripts\build.bat builds, no .env or compiler-tml. B feasibility follows this sole critique round; no experiment yet.

---

# Attachment: llm-council/active_judge/outputs/013-layout-proposals-A.md

Position: run a four-file `.sandbox/` probe, not an architecture study. The discriminating target is imported `@packed` reached through the imported-struct emission site, plus a `Bool` field case, because those sit on documented reconstruction points. If imported packed and `Bool` agree with control on IR, GEP offsets, and runtime reads across three repeats, treat duplicated layout logic as latent but not observable on current paths.

**Reading chosen:** “currently in use” means `tml test <file>` AST paths and `tml build --stage=parser:cpp` for IR capture, because request says default build/run parser path is broken. **FACT** file 07 G-110: build/run/test route through `provide_codegen_unit`; files with imported code-generating modules, generics, or Drop go to AST `LLVMIRGen`; at least 99.5% of test files contain `use test`. **FACT** file 07 G-111: layout has checker origin plus reconstructions in local decl emission, imported emission, byte-size calculator, alloca, field index, Drop; imported emission has no packed/simd branch in the reviewed tree. Updated owner constraints supersede old H1: declared/imported packed and narrowed repr now route to AST, and imported packed support was repaired. So do not test old H1 as written.

**RECOMMENDATION — experiment.** Create only `.sandbox/layout_probe/` cases. Use no repo copy. Record `git rev-parse HEAD`, `git status --porcelain`, and whether built compiler contains uncommitted changes before first run. Build compiler only via `scripts\build.bat` if needed; do not touch `compiler-tml/`, `.env`, worktrees, or destructive git. Run each case three times: `tml test .sandbox/layout_probe/<case>.test.tml`. For IR, try `tml build --stage=parser:cpp <case>.tml` only after B verifies this command emits usable IR for that exact case; otherwise IR observables are “not measured”, not “pass”.

**B must verify first, per case.** **RECOMMENDATION / verification:** confirm actual generator without assuming flags. Acceptable evidence: emitted IR exists and contains AST-generator artifacts for the case, no MIR stage output appears where MIR is claimed, and identical source compiled three times gives identical generator routing. Confirm `@packed`, `@repr`, `@derive`, `size_of`, print, pointer casts, and any generator-forcing option only if used; my sketch avoids print, `size_of`, pointer arithmetic, flags, and forcing options. Explicitly type every integer literal in calls, tuples, constructors, fields, closures. Treat verifier errors, missing symbols, parser failures, or unrelated type errors as “compilation failure unrelated to layout”, not mismatch.

**Case 0 — control, ordinary struct.** Source sketch:
```tml
use test

type C { a:I8, b:I32 }

@test
func control() -> Unit {
    let x:C = C { a: 0x7f:I8, b: 0x01020304:I32 }
    assert_eq(x.b, 0x01020304:I32)
    x.a = 0x01:I8
    assert_eq(x.b, 0x01020304:I32)
}
```
Observables: test pass/fail; emitted `%struct.C` type; all `getelementptr` on `%struct.C`; runtime `x.b` before/after writing `a`. Prediction: pass; ordinary IR; GEP writes/reads consistent. Wrong if this fails: environment unusable; stop.

**Case 1 — local declared packed, AST.** Sketch:
```tml
use test

@packed
type P { a:I8, b:I32 }

@test
func local_packed() -> Unit {
    let x:P = P { a: 0x7f:I8, b: 0x01020304:I32 }
    assert_eq(x.b, 0x01020304:I32)
    x.a = 0x01:I8
    assert_eq(x.b, 0x01020304:I32)
}
```
Measured observables: actual generator; IR must show packed struct syntax such as `<{ i8, i32 }>` if LLVM emission preserves packed marker; GEP indices and element types; runtime equality above; repeated three times. **FACT** file 07 G-111 says local decl emission reads `@packed` from decorator names; sizes calculator has no packed case. Prediction: pass on runtime, IR packed at local decl site; risk only if byte-size or alloca reconstruction disagrees. Mismatch threshold: IR ordinary for `P`, GEP type/index inconsistent with packed field order, runtime `b` changes when `a` written, or repeat nondeterminism. External unverified: LLVM IR itself may not expose offsets directly; B must confirm by target datalayout/verifier/GEP constants, not by assuming textual struct type equals byte offsets.

**Case 2 — imported packed forced through imported emission.** Make module `.sandbox/layout_probe/pmod.tml` with no generics, no Drop:
```tml
@packed
pub type IP { a:I8, b:I32 }

pub func make_ip() -> IP {
    IP { a: 0x7f:I8, b: 0x01020304:I32 }
}

pub func read_b(p:IP) -> I32 { p.b }
pub func write_a(p:IP, v:I8) -> Unit { p.a = v }
```
Test:
```tml
use test
use .sandbox.layout_probe.pmod

@test
func imported_packed() -> Unit {
    let x:IP = make_ip()
    assert_eq(read_b(x), 0x01020304:I32)
    write_a(x, 0x01:I8)
    assert_eq(read_b(x), 0x01020304:I32)
}
```
This is genuine imported AST reconstruction check, not local AST/MIR comparison: checker sees imported definition, codegen must rebuild imported struct type. **FACT** file 07 G-111: imported struct emission is a second emission built from checker definition and reviewed code had no packed branch; owner says imported packed was repaired, so this tests whether repair reached active path. Observables: emitted `%struct.IP` in both module and consumer if visible; call boundary type of `read_b`; GEP in `make_ip`, `read_b`, `write_a`; runtime values; three repeats. Prediction: likely pass because repair is claimed, but highest-value case; if ordinary imported type meets packed caller/callee expectations, expect verifier failure or `read_b` returning padding/garbage rather than clean wrong layout. Decision threshold: reproducible verifier error, ABI/call type mismatch, or value inequality in 3/3 repeats after unrelated compile causes excluded = observable disagreement. If 3/3 pass and IR/GEP packed consistent, old G-111 risk is repaired on this path.

**Case 3 — narrowed repr enum, AST, minimal.** Sketch:
```tml
use test

@repr(U8)
enum E { A, B(I32) }

@test
func repr_width() -> Unit {
    let a:E = E::A
    let b:E = E::B(0x01020304:I32)
    assert_eq(match b { E::B(v) => v, E::A => 0:I32 }, 0x01020304:I32)
    let c:E = a
    assert_eq(match c { E::A => 1:I32, E::B(v) => v }, 1:I32)
}
```
Observables: emitted enum struct, tag integer width, payload union/type, drop-free copy behavior, three repeats. **FACT** file 07 G-111 says uncommitted `@repr` tag-width work touched AST enum/drop only; MIR has no repr flag. Owner says narrowed repr routes AST. Prediction: pass if active; fail only if tag width or payload reconstruction differs enough to change `match` or copy. Do not extend to Drop; that changes routing and confounds layout with move tracking documented in G-110.

**Case 4 — Bool field emission consistency.** Sketch:
```tml
use test

type BF { x:Bool, y:I32 }

@test
func bool_field() -> Unit {
    let v:BF = BF { x: true, y: 0x01020304:I32 }
    assert_eq(v.y, 0x01020304:I32)
    v.x = false
    assert_eq(v.y, 0x01020304:I32)
    assert_eq(v.x, false)
}
```
**FACT** file 07 G-111 lists “whether a `Bool` field gets same machine type at both emission sites” as not checked; byte-size calculator gives alignment 1 for `i1`, 4 for `i32`, 8 for else. Observables: IR field type for `Bool` at local decl and imported equivalent if case 2 style is reused; GEP element type; runtime after toggling `x`. Prediction: pass locally; possible disagreement only if one reconstruction treats `Bool` as `i8`-like storage while GEP/field table expects `i1`. Threshold: same three-repeat rule; IR type disagreement plus runtime corruption counts; IR difference alone with perfect runtime counts as “generator agreement only”, not correctness proof.

**Same-machine/same-compiler baseline.** One compiler build, one commit recorded, same `.sandbox` files, same commands, three runs each. Baseline is Case 0 plus source-level expected packed/repr semantics; no cross-machine numbers. If B cannot verify IR capture, baseline is runtime behavior plus explicit note that computed/emitted layout comparison is incomplete. Computed layout from checker is source-level unless compiler exposes it; do not pretend it is observed. Emitted layout is IR/GEP/verifier. Runtime behavior is assertions. Generator agreement alone is insufficient.

**Decision thresholds.** Confirmed observable disagreement: any case, after unrelated compile failures excluded, shows 3/3 reproducible one of these: packed source emitted ordinary at active site; imported callee/caller struct types differ; GEP accesses wrong field index/type; runtime assertion fails; verifier rejects mixed struct types; repeated runs nondeterministic. No observable disagreement: all cases 3/3 pass, IR/GEP consistent where measurable, imported packed forced through module boundary behaves identical to control. Inconclusive: generator cannot be verified, IR unavailable, or failures are parser/unrelated type errors; report that, do not convert into layout verdict.

**Evidence that changes position.** If Case 2 passes 3/3 with packed IR at module and consumer boundaries, I withdraw claim that imported packed reconstruction is currently harmful, while keeping G-111 as architectural risk. If Case 2 or Case 4 shows reproducible value/verifier mismatch, that is enough evidence for a bounded repair of that emission site, not migration. If actual generator is MIR for any no-import case, owner’s updated routing claim is falsified and all predictions reset.


---

# Attachment: llm-council/active_judge/outputs/013-layout-proposals-C.md

**RECOMMENDATION:** Test ordinary narrow-field structs across verified AST/MIR paths, then packed structs across local/imported AST reconstruction paths. Do not reuse historical H1 or treat generator agreement as correctness.

**HYPOTHESIS:** Runtime field behavior will agree in these cases, but packed or narrow-field size calculations remain plausible disagreement points. Evidence must connect each observed size to its actual calculator and emitted LLVM type.

## Scope and controls

**FACT — file 07, G-111:** Historical inspection found separate local and imported struct emission, a string-based size calculator, and separate MIR layout emission. Inspection did not execute layout probes.

**FACT — judge’s Cycle 2 update, no finding ID supplied:** Current routing sends declared/imported packed and narrowed-repr types to AST; imported packed support was repaired. Historical H1 is no longer valid as written.

**RECOMMENDATION:** Interpret “currently in use” as compilation through supported current commands, with generator identity observed rather than inferred. Keep experiment within owner’s approved layout scope.

**RECOMMENDATION:** Use `tml build --stage=parser:cpp` for executable probes, after B verifies complete command syntax and artifact location. Run produced executable directly. Use `tml test <file>` only if executable probes cannot supply a reliable result channel; label that substitution and reverify routing.

**FACT — file 07, G-110:** Historical test-library integration belonged to AST branch. Adding `use test` can therefore invalidate a proposed MIR control.

**RECOMMENDATION:** Keep sources, diagnostic files, logs, and outputs under `.sandbox/`. Do not inspect `.env`, modify `compiler-tml/`, create repository copies, or start unrelated repairs.

## Verification gate

**RECOMMENDATION:** B should complete these checks before interpreting any result:

1. Record commit, compiler executable path, executable timestamp or hash, relevant compiler working-tree changes, and whether those changes were built into this executable. If rebuilding is necessary, use only `scripts\build.bat`. If executable provenance remains unknown, stop rather than attribute results to current source.
2. Check current CLI implementation and nearby working examples for explicit C++ parser selection, output placement, retained LLVM IR, executable entry syntax, module imports, struct construction, field mutation, and typed literals.
3. Verify how generator selection can be observed. Use existing diagnostics if available. Otherwise, add a narrowly scoped diagnostic at actual branch entry, rebuild through `scripts\build.bat`, and use that same executable for every case. Record this change.
4. Verify whether `size_of` works for these types and trace its implementation. Separately locate callers of `compute_llvm_type_byte_size`. Do not assume either mechanism uses the other.
5. Verify a result channel with a successful executable and a deliberately failing executable. Prefer exit status over printing. Confirm that failure is distinguishable from compilation, linking, or launch failure.
6. Verify module imports resolve the intended `.sandbox/` file, not an existing module or cached artifact. Use current supported cache controls only after checking their implementation.

**RECOMMENDATION:** Cap this gate at roughly one quarter of the available hour. If parser, executable provenance, generator observation, or result-channel problems consume that budget, report a blocked experiment rather than begin repairs.

## Minimal source family

**RECOMMENDATION:** Use these structural sketches, not presumed executable TML syntax:

```text
Control {
    left: I32,
    right: I32
}

Narrow {
    head: Bool,
    value: I16,
    tail: Bool
}

@packed
Packed {
    head: U8,
    value: I64,
    tail: U8
}
```

**RECOMMENDATION:** Adapt syntax from current working examples. Give every integer expression an explicit type, including call arguments, constructors, field assignments, helper returns, indices, and exit statuses. Avoid tuples and closures.

**RECOMMENDATION:** Give fields distinct, nonzero, in-range typed values. For `Narrow`, use different Boolean values. Construct each value, pass it to a non-generic helper, return it where supported, mutate each field separately, and verify all fields after each mutation. Inspect retained IR to confirm which operations survived compilation; do not invent an optimization-disabling flag.

**RECOMMENDATION:** Run this bounded matrix:

| Case | Source variation | Required observation | Comparison |
|---|---|---|---|
| Ordinary MIR candidate | Local `Control` and `Narrow`; no imports, generics, or destructors | Actual MIR branch | Ordinary-type baseline |
| Ordinary AST candidate | Same definitions and checks; add one supported, unused generic declaration | Actual AST branch | Genuine AST/MIR comparison |
| Imported ordinary AST | Import identical definitions; retain same AST-routing declaration | Actual AST branch and imported-type reconstruction | Local/imported AST comparison |
| Local packed | Local `Control` and `Packed` | Actual AST branch | Packed baseline |
| Imported packed | Import identical definitions | Actual AST branch and imported-type reconstruction | Local/imported AST comparison |

**FACT — file 07, G-110:** Historical routing treated local generic declarations as an AST-selection condition.

**RECOMMENDATION:** B must confirm that unused generic declaration still selects AST now. If it does not, use another existing, supported AST-selecting source condition and document its semantic effect. Do not add a generator-forcing option.

**RECOMMENDATION:** Keep ordinary baseline identical between MIR and AST apart from verified routing declaration. Keep packed local/imported cases identical apart from declaration location. Do not count packed cases as AST/MIR comparisons.

## Measurements

**RECOMMENDATION:** For every case, record:

- Compiler identity, complete command, source identity, and actual generator.
- Compilation, linking, launch, and program exit results separately.
- Exact LLVM struct definition, target triple, and data-layout string.
- Emitted field indices, allocation types, and field-address operations.
- Language-visible size, if verified available.
- Relevant internal size-calculator result, including input LLVM type string and caller.
- Runtime field-check results.

**RECOMMENDATION:** Compare three distinct authorities:

**Computed layout.** Record language-visible size and relevant internal calculator output separately. If calculator executes, capture its caller and result using existing diagnostics or a narrowly scoped logging change. A calculator that never executes is an untested risk, not an observed mismatch.

**Emitted layout.** Derive allocation size, ABI alignment, and field offsets from exact emitted type and target data layout, independently of TML’s calculator.

**Runtime behavior.** Require distinct field values to survive construction, call boundaries, returns where supported, and isolated mutation. This tests field indexing and access behavior, not merely generator text agreement.

**EXTERNAL (unverified):** LLVM’s `DataLayout` facilities can determine allocation sizes and field offsets for LLVM types. B must check vendored LLVM APIs or installed tools and confirm that any chosen facility uses this module’s exact data layout.

**RECOMMENDATION:** Prefer an existing LLVM inspection tool. If unavailable, use a small diagnostic-only LLVM IR derivative under `.sandbox/`, with offset and size expressions folded by an existing vendored LLVM tool after verifying supported syntax and options. Keep original TML-emitted IR unchanged for runtime tests.

**RECOMMENDATION:** Label that derivative as an emitted-layout oracle, not another TML compilation path. Do not introduce new C/C++ runtime code for this experiment. If no independent oracle can be established within budget, report emitted type text without claiming measured byte offsets.

**RECOMMENDATION:** Do not use pointer subtraction, raw-byte reads, or `size_of` as interchangeable evidence. Add runtime stride or field-address measurements only if B first verifies those operations’ typing and implementation. Otherwise, retain field-behavior checks and state that runtime physical offsets were not measured.

## Baseline, repetition, and thresholds

**RECOMMENDATION:** Use one compiler executable and one machine throughout. Run `Control` first to establish that typed construction, field mutation, function calls, result reporting, and any size query work independently of packed or narrow-field handling.

**RECOMMENDATION:** Compile and execute every case three times before interpretation, as required by judge. Retain run-specific logs and actual generator observations. B must establish whether repeated commands compile or reuse cached results; cached repetition checks stability but is not independent code generation.

**RECOMMENDATION:** Apply these decision rules:

- **Confirmed internal disagreement:** A computed size, alignment, or offset differs from independent emitted-layout oracle, and disagreement repeats across all required runs.
- **Confirmed runtime layout defect:** Field checks fail repeatably while `Control` passes, and emitted operations or physical-layout evidence identify layout as cause.
- **Confirmed local/imported reconstruction disagreement:** Equivalent local/imported types produce different layout properties under verified AST generation.
- **Confirmed AST/MIR disagreement:** Equivalent ordinary types produce different layout properties or field behavior under verified different generators.
- **No disagreement observed:** Every available comparison agrees and field checks pass. Report unmeasured properties explicitly.
- **Inconclusive:** Generator identity, executable provenance, calculator execution, result channel, or unrelated compilation failures prevent comparison.

**RECOMMENDATION:** Any repeatable layout mismatch is sufficient to answer “yes” within its demonstrated scope. No mismatch across this matrix supports only “not observed in tested paths,” not global correctness.

## Predictions and falsification

**HYPOTHESIS:** Predictions below use a zero-disagreement threshold; they are predictions, not measurements.

| Case | Predicted outcome | Result that disproves prediction |
|---|---|---|
| `Control`, wherever included | Computed/emitted properties agree where measured; field checks pass | Any repeatable disagreement after harness validation |
| Ordinary MIR versus AST | `Narrow` has equal emitted layout and passing field checks | Any repeatable emitted-layout difference or layout-caused field failure |
| Ordinary local versus imported AST | Layout and field behavior agree | Any repeatable reconstruction difference |
| Packed local versus imported AST | Both preserve packed emission and passing field behavior | Missing packed emission, different physical layout, or layout-caused field failure |
| Executed size queries/calculators | Returned size matches emitted allocation size | Any repeatable mismatch against independent oracle |

**FACT — file 07, G-111:** Historical string-based calculator assigned special alignment handling to `i1`, `i32`, and `float`, assigned another alignment to remaining types, and lacked a packed case.

**HYPOTHESIS:** If that implementation remains unchanged and executes for these aggregates, size agreement is the weakest prediction. `Narrow` probes narrow scalar handling; `Packed` probes omission of packing.

**RECOMMENDATION:** Change position toward a concrete layout defect only after repeatable disagreement has identified its generator, reconstruction path, and consumer. Change position toward lower immediate risk if current source shows repaired calculations and measured callers agree with independent emitted-layout results. Neither outcome warrants architecture migration from this experiment alone.


---

# Attachment: llm-council/active_judge/outputs/013-layout-proposals-D.md

**RECOMMENDATION —** Test ordinary mixed-width struct through verified AST and MIR routes, then test packed counterpart through local and imported AST reconstruction. Treat compiler-computed size, LLVM layout, and runtime field behavior as separate observables; generator agreement alone cannot establish correctness.

**HYPOTHESIS —** Packed local/imported emission now agrees, but handwritten size calculation remains stronger mismatch candidate than generator selection.

## Scope and evidence

**FACT —** Historical inspection found separate local and imported AST emission sites, handwritten size calculation, name-based field lookup, and separate MIR struct emission (file 07, G-111). Inspection did not execute layout probes (file 07, G-111, “HYPOTHESIS, never run”).

**RECOMMENDATION —** Apply judge’s current routing and imported-packed corrections as binding premises. Do not rerun historical H1 expecting packed MIR output. Local/imported packed comparison tests AST reconstruction, not AST/MIR agreement.

**FACT —** Historical routing selected AST for local generics and imports containing executable definitions; test-library imports commonly selected AST (file 07, G-110). Those historical rules do not prove any probe’s current generator.

**RECOMMENDATION —** Interpret “computed layout” as layout values actually available in current compiler, including reachable size calculation and any checker metadata. Do not assume checker owns complete size/alignment/offset records merely because it records struct definitions.

## Verification gate

**RECOMMENDATION —** B should perform this bounded sequence before interpreting results:

1. Record commit, working-tree changes affecting compiler, compiler executable path and hash, and available evidence identifying which changes were built. If binary provenance cannot be established, mark it unknown; rebuild only through `scripts\build.bat` if remaining time permits. Never silently treat current source as matching existing executable.
2. Keep every probe, log, and generated artifact under `.sandbox/`. Never read `.env`. Leave `compiler-tml/` untouched.
3. Verify current syntax from existing passing examples: struct declaration, `@packed`, explicit integer typing, construction, mutation, function calls, test assertions, and local-module import. Verify `U8` availability before using sketches below.
4. Verify exact supported invocation for `tml build --stage=parser:cpp` and executable launch. Alternatively use `tml test <file>` for AST probes. Do not use broken default build/run path.
5. Find existing generator diagnostics and IR-retention mechanism. Confirm actual selection per compilation from branch-specific diagnostics or debugger observation at selection site. Imports, command names, and output appearance alone are insufficient evidence.
6. Verify whether `size_of` exists, its syntax, its implementation on each route, and whether invoking it changes routing. Verify any LLVM inspection tool against vendored version and emitted target data layout.
7. Validate result reporting with scalar-only control: correct predicate must pass; deliberately false predicate must fail. Restore correct predicate before layout runs. Use existing assertion mechanism or verified executable exit status, not assumed printing support.

**RECOMMENDATION —** Prefer existing diagnostics and debugger observation over compiler edits. If no route evidence or retained IR can be obtained within owner’s time limit, report missing observables rather than invent flags or begin instrumentation campaign.

## Minimal cases

**RECOMMENDATION —** Use following declaration sketch after syntax verification:

```tml
type Probe {
    lead: U8,
    value: I32,
    tail: U8,
    live: Bool,
}
```

**RECOMMENDATION —** Use distinct named, explicitly typed scalar inputs for every integer initialization, constructor field, call argument, and comparison. Use representable values taken from verified examples; keep `lead`, `value`, and `tail` distinguishable. Avoid tuples and closures because they add unrelated typing and lowering dependencies.

**RECOMMENDATION —** Each driver should construct `Probe`, check every field, mutate `value`, then verify changed field and unchanged neighbors. Repeat with `live` changed while other fields remain unchanged. Pass aggregate through supported helper call and return, then recheck fields if this needs no new unsupported feature.

**RECOMMENDATION —** Use same compiler executable, target, build configuration, and substantive driver body throughout.

| Case | **RECOMMENDATION — Construction and supported control** | **HYPOTHESIS — Prediction** |
|---|---|---|
| Ordinary MIR | Declare `Probe` locally in import-free, nongeneric driver. Verify MIR selection. | Runtime checks pass; emitted layout agrees with independent LLVM interpretation. |
| Ordinary AST | Copy same declaration and driver into separate probe file. Add smallest verified local generic declaration that selects AST without affecting driver semantics. | Runtime checks pass; physical layout equals ordinary MIR layout. |
| Packed local AST | Add verified `@packed` spelling to ordinary AST declaration. Keep routing marker and driver unchanged. | Emission is packed and runtime checks pass. Reachable handwritten size calculation may disagree with LLVM allocation size. |
| Packed imported AST | Move packed declaration into local module and import it. Keep driver and AST routing marker unchanged. | Emitted layout and runtime behavior match packed local case. Any shared size mismatch persists rather than becoming import-specific. |

**FACT —** Historical source read decorator names during local struct emission, while imported emission reconstructed from checker definitions (file 07, G-111). This supports moving declaration location as discriminating change.

**RECOMMENDATION —** Verify imported probe actually reaches imported reconstruction site. If compilation emits declaration through another path, label result “local/import packaging comparison,” not successful coverage of historical second emission site.

**RECOMMENDATION —** Ordinary AST versus ordinary MIR is genuine cross-generator comparison only after both routes are observed. If generic marker does not select AST, inspect current routing and use smallest supported alternative. Do not assume generator-forcing option exists.

**RECOMMENDATION —** Prefer explicit-parser builds for all cases if executable reporting is supported. If packed cases use `tml test`, disclose harness and import difference. Confirm they still use user-program codegen entry and AST branch; do not present test-only lowering as equivalent to user compilation.

## Measurements

**RECOMMENDATION —** Record following for every case and every repeat:

- Exact command, input hash, compiler hash, actual generator, exit status, and diagnostics.
- Selected type definition in LLVM IR, including packed status and actual field types.
- LLVM allocation size, ABI alignment, and field offsets when independently obtainable.
- Compiler-computed size and any available compiler-computed alignment or offsets, with producing function identified.
- Runtime results for construction, reads, mutation, unchanged neighbors, and supported aggregate call/return.
- Relevant field-address operations, allocation operands, and load/store alignments.

**EXTERNAL (unverified) —** LLVM target data layout determines allocation sizes and offsets; summing field widths is insufficient for ordinary structs. B must confirm emitted data-layout string, actual field types, and compatible vendored LLVM tooling before using LLVM interpretation as oracle.

**RECOMMENDATION —** Prefer existing LLVM inspection support. If absent, use small `.sandbox/` LLVM IR companion with exact emitted target triple, data layout, and struct definition. Obtain allocation stride and field offsets through LLVM constant GEP expressions, then expose comparisons through verified exit-status mechanism. First validate this measurement path against scalar control. Use only already-supported vendored tool invocation; abandon companion if setup threatens time bound.

**EXTERNAL (unverified) —** LLVM can represent type stride and field offsets through constant GEP expressions. B must verify acceptance and evaluation with installed LLVM version. Such companion measures LLVM interpretation, not TML runtime behavior, and does not exercise TML generator.

**RECOMMENDATION —** If `size_of` is supported, record its result and inspect emitted IR to establish whether it comes from handwritten compiler computation or LLVM-derived expression. Compare like quantities: allocation size against allocation size, not bit width or store size.

**RECOMMENDATION —** If `size_of` changes generator selection, keep original case intact and label added size probe separately. If computed layout cannot be observed, report “computed layout unavailable”; passing runtime checks must not fill that gap.

**RECOMMENDATION —** Do not add TML pointer arithmetic merely to measure offsets. Prefer IR evidence and LLVM interpretation. If existing examples establish safe supported address comparison, runtime field offsets can supplement results, but are not prerequisite.

**EXTERNAL (unverified) —** Successful packed-field reads do not prove emitted load/store alignment promises are valid. B must compare actual field offsets and enclosing allocation alignment against emitted access alignment, using LLVM semantics verified for vendored version.

## Repetition, thresholds, and interpretation

**RECOMMENDATION —** Repeat each case three times before interpretation, as judge requires. Verify generator for every compilation. Use supported clean-output or cache-bypass mechanism only after checking it; otherwise disclose cached compilation and distinguish repeated execution from repeated lowering.

**HYPOTHESIS —** Predicted ordinary AST/MIR emitted-layout differences: **zero**. Predicted packed local/imported emitted-layout differences: **zero**. Any reproducible allocation-size, alignment, or offset difference falsifies corresponding prediction.

**HYPOTHESIS —** Predicted runtime predicate failures: **zero** across cases. Any reproducible failure with valid scalar control falsifies prediction, but does not by itself establish layout as cause.

**HYPOTHESIS —** If current reachable size helper retains historical ordinary-struct treatment for packed input, packed compiler-computed size will differ from LLVM allocation size. Exact agreement for both packed cases falsifies that prediction for exercised helper; failure to reach helper leaves it untested.

**RECOMMENDATION —** Call observable layout disagreement established when repeated results show either:

- Compiler-computed layout disagrees with independently interpreted emitted LLVM layout for same type and target.
- Equivalent ordinary AST/MIR cases disagree on physical layout.
- Equivalent packed local/imported AST cases disagree on physical layout.
- Runtime field failure is traced to wrong offsets, allocation extent, field indexing, or access alignment.

**RECOMMENDATION —** Require discrepancy to recur in all judge-required repetitions before calling it stable. Report inconsistent repeats separately with provenance and cache evidence.

**RECOMMENDATION —** Separate layout discrepancy from demonstrated user-program misbehavior. Wrong size exposed by supported language operation is observable even if direct field reads pass; dormant helper discrepancy found only by debugger is internal disagreement, not yet demonstrated user-visible failure.

**RECOMMENDATION —** Classify parser errors, unsupported syntax, import-resolution failures, and unrelated linker failures as blocked probes, not layout mismatches. Do not expand into repairs or broad suite.

## Evidence that changes position

**RECOMMENDATION —** Agreement among reachable compiler calculations, independent LLVM layout, access-alignment checks, and runtime predicates would support “no disagreement observed on these current paths.” It would weaken priority of suspected size-calculator defect, not prove duplicated logic harmless.

**RECOMMENDATION —** Any stable mismatch on verified production route would support narrowly scoped defect report containing minimal source, compiler provenance, actual route, emitted type, expected layout evidence, and runtime consequence if observed. Neither outcome warrants architecture migration from this experiment alone.


---

# Attachment: llm-council/active_judge/outputs/013-layout-proposals-E.md

**Position.** Duplicated layout logic likely produces no observable mismatch on paths in use today: packed and narrowed-repr types now route to AST generator, imported packed emission was repaired (FACT, judge update superseding G-111 H1/H2). Two live candidates for real disagreement remain: `@simd` struct in no-import file (MIR struct def has no packed/simd/repr flag, FACT file 07 G-111, `mir_codegen.cpp:1707-1733`), and `Bool` field machine type across emission sites (explicitly "Not checked", FACT file 07). Smallest discriminating experiment: five tiny files in `.sandbox/`, IR text as primary observable, runtime field round-trip as secondary, one hour.

**Why IR text is primary observable.** Generator agreement alone is not correctness, but IR text shows emitted layout directly: packed struct in LLVM IR prints as `<{ ... }>`, unpacked as `{ ... }` (EXTERNAL, standard LLVM IR syntax; B verifies by inspecting actual output). Two different bodies for one struct name in one module force rename `%struct.X.0` or hard error (EXTERNAL; B confirms by grep). Rename or plain-body-where-packed-expected = emitted disagreement, visible even when program runs fine.

**Generator routing facts shaping cases.** AST generator gets: any file importing module with code, any local generics, any `impl Drop` (FACT file 07 G-110, `query_core.cpp:947-961,1008-1009`). MIR pipeline always emits plain struct type (FACT G-111). `tml test` pulls `use test`, which itself forces AST (FACT G-110, `query_core.cpp:1110-1115`) — so `tml test` can never observe MIR path. MIR-path cases need `tml build --stage=parser:cpp`; whether that flag reaches codegen and dumps IR is unverified (judge constraint: default build/run parser path broken). B must verify before case work; contingency below.

**Cases** (sketches; literal typing syntax unverified — B confirms TML explicit-literal form from existing tests and applies it to every literal, per judge constraint):

```
// C1 .sandbox/layout/c1.tml — local packed, expect AST by new routing
@packed
type P { a: U8, b: I32, c: U8 }
func main() -> I32 { let p: P = P { a: 1, b: 2, c: 3 }; return 0; }
```

```
// C2 .sandbox/layout/m2.tml — imported packed
@packed
pub type Q { a: U8, b: I32, c: U8 }
pub func make_q() -> Q { return Q { a: 1, b: 2, c: 3 }; }
// .sandbox/layout/c2.tml
use m2;
func main() -> I32 { let q: Q = make_q(); return 0; }
```

```
// C3a .sandbox/layout/c3a.tml — plain struct, no import → MIR expected
type R { a: U8, b: I32, c: U8 }
func main() -> I32 { let r: R = R { a: 1, b: 2, c: 3 }; return 0; }
// C3b identical plus `use m2;` and one call to make_q() → AST forced
```

```
// C4 .sandbox/layout/c4.tml + m4.tml — Bool field, local vs imported
type B1 { f: Bool, g: I32 }          // local
pub type B2 { f: Bool, g: I32 }      // in m4.tml, with pub func using it
```

```
// C5 .sandbox/layout/c5a.tml — @simd struct, no import → MIR?
@simd
type V4 { x: I32, y: I32, z: I32, w: I32 }
func main() -> I32 { let v: V4 = V4 { x: 1, y: 2, z: 3, w: 4 }; return 0; }
// C5b twin plus `impl Drop for V4 { ... }` → AST forced (G-110 routing)
```

C3a/C3b pair doubles as generator-marker baseline: diff their IR to learn how AST vs MIR output differs (naming, module structure). Without that marker, per-case generator attribution is guesswork.

**Protocol** (ordered; B follows in sequence):

1. Record `git rev-parse HEAD` and `git status --porcelain` output in the experiment notes. If uncommitted compiler changes exist, run `scripts\build.bat` first and record that the tested binary includes them; otherwise record that the binary matches the commit.
2. Verify tooling on two trivial files: one that prints a constant, one that uses `size_of` on `I32`. If either fails, drop that observable and note it. Do not assume print, `size_of`, or exit-code propagation work.
3. Run `tml build --stage=parser:cpp` on C3a and inspect output. Confirm whether it emits LLVM IR text and whether the MIR pipeline ran. If the stage flag stops before codegen or emits something else, record what it emits and switch MIR-path cases to whatever dump B can obtain without flags the judge forbade assuming; if no MIR-path observation is possible within the hour, run all cases through `tml test` (AST only) and report the cross-generator question as unobserved rather than guessed.
4. Create all case files under `.sandbox/layout/` only.
5. Compile each case three times. Save each IR dump. Diff run 1 vs 2 vs 3 per case; nondeterministic output is itself a finding.
6. For each case, record: which generator ran (evidence: IR shape versus C3a/C3b markers, not assumption), all struct type definitions, presence of any `*.0` renamed type, packed `<{ }>` versus plain `{ }` body, field types, `size_of` values if step 2 verified it, and printed field values if print verified.
7. Runtime round-trip where print works: write distinct values to every field, read all back, print. A field read that returns another field's value or garbage indicates offset disagreement between allocation site and access site.

**Decision thresholds.** Disagreement confirmed if any of: packed struct emitted with plain body; same struct name with two bodies or a `.0` rename in one module; field type differs between local and imported emission of the same shape; C3a vs C3b differ in field types or order for the plain control struct; round-trip corrupts a field. No disagreement if all three repeats per case are identical and all signals agree — then duplication is latent risk, not observable defect on live paths, and the right response is a cheap layout-dump regression test, not consolidation work.

**Predictions per case, with falsifiers.**

- C1: `<{ i8, i32, i8 }>` in IR. Wrong if plain body appears — would mean the v0.3.92 routing claim fails for locals.
- C2: single packed definition, no `.0` rename. Wrong if renamed or plain body appears — would mean the imported-packed repair is incomplete; HYPOTHESIS, this is my top pick for an actual hit (roughly even odds of rename versus clean, since repair recency and multiple emission sites both pull; falsifier either way is the IR).
- C3a vs C3b: identical field types and order. Wrong if they differ — severe finding, means even baseline layout diverges across generators.
- C4: `i1` at both sites (HYPOTHESIS; attachment lists Bool typing as not checked). Wrong if one site emits `i8` — silent size/offset divergence between declared and imported structs with Bool.
- C5a vs C5b: C5b shows vector type or simd-specific emission, C5a shows plain scalar struct via MIR — observable disagreement, because v0.3.92 routing update names packed and repr but not simd (HYPOTHESIS from judge text plus G-111 MIR struct def lacking any repr flag). Wrong if C5a also shows vector emission (routing covers simd) or if C5b shows plain (simd emission not what AGENT report suggests; B re-reads `llvm_struct_decl.cpp:91` to confirm what `@simd` emits).

**Verification B must perform.** Generator actually used per case, established from C3a/C3b markers plus routing re-check at `query_core.cpp:1008-1009` in the current tree, not from file shape alone. What `--stage=parser:cpp` emits. Whether `size_of` and print compile on each path. Whether an unknown-field or unknown-decorator silently succeeds (G-111: unknown field returns index 0 — a typo in a case file would fake agreement; B greps emitted IR to confirm every field present). Commit and uncommitted-build status recorded before any run.

**What changes my position.** Any confirmed mismatch on C2 or C4 shifts me to "repair the divergent site now, smallest patch, plus one regression test" — still not migration. A C3a/C3b baseline divergence shifts me to "layout duplication is an active defect source; escalate to owner before further ERA 0 stabilization." Clean results across all five cases with verified generator attribution would move me to "defer D1 layout work; spend the hour-budget instead on the routing-coverage question (simd, flags) as a follow-up probe." Compilation failures unrelated to layout (missing syntax, tooling gaps) count as no data, not as mismatch.


---

# Attachment: llm-council/active_judge/outputs/013-layout-proposals-F.md

**Position:** **HYPOTHESIS** Duplicated AST layout reconstruction likely still produces observable disagreement, especially between packed LLVM type emission and `size_of`-style size calculation. **FACT** Historical inspection found packed handling in local declaration emission but no packed case in hand-written size calculation, plus separate imported emission logic. `07-active-generator-and-layout-authority.md`, G-111. **RECOMMENDATION** Run one three-case packed-layout probe, not broad tests or repairs.

**Reading chosen:** “computed layout” means layout reported by a verified language-level size facility, if one exists; “emitted layout” means emitted LLVM IR struct representation; “runtime field behavior” means construction, write/read, and assertion. These are separate observations. Matching LLVM generators alone would not prove runtime correctness.

## Preflight and baseline

1. **RECOMMENDATION** Record `git rev-parse HEAD`, `git status --short`, compiler executable path, and whether `scripts\build.bat` built current uncommitted compiler changes. Do not inspect `.env`. Build only with `scripts\build.bat` if rebuild needed.

2. **FACT** Current owner constraint says v0.3.92 routes declared/imported packed and narrowed-repr types to AST, and imported packed support was repaired. **RECOMMENDATION** Treat this as current premise, not proof that every later layout consumer agrees.

3. **FACT** AST selection historically depended on imports needing code or local generics; test/library use historically selected AST. `07-active-generator-and-layout-authority.md`, G-110. **RECOMMENDATION** Before each case, B must verify actual selected generator from current v0.3.92 source and generated artifact/log evidence. Source predicate alone is not enough.

4. **RECOMMENDATION** B must first find, from existing tests, verified syntax for:
   - `@packed` type declaration;
   - module import/export;
   - struct construction and field read;
   - test assertion;
   - `size_of`, if exposed;
   - retaining emitted `.ll` text from `tml test <file>` or `tml build --stage=parser:cpp`.

   Do not assume `print`, `size_of`, pointer arithmetic, compiler flags, or generator-forcing options work. If no verified `size_of` facility exists, omit computed-size assertion and report “not observable through supported surface,” rather than adding runtime C/C++.

5. **RECOMMENDATION** Put sources only under `.sandbox/`. Run each case three times with same built compiler and same command. Preserve command line, exit code, selected-generator evidence, generated IR, test output, and produced artifact path.

## Minimal cases

Use `I8` plus `I32`: distinguish packed layout from ordinary alignment layout. Explicitly type every literal, including constructor fields and assertion arguments.

### Case A: local packed type

```tml
@packed
type LocalPacked {
    tag: I8,
    value: I32,
}
```

Test body sketch, with exact test syntax copied from existing repository tests:

```tml
let x: LocalPacked = LocalPacked {
    tag: <typed I8 literal>,
    value: <typed I32 literal>,
};
assert_eq(x.tag, <same typed I8 literal>);
assert_eq(x.value, <same typed I32 literal>);
assert_eq(size_of[LocalPacked](), <typed expected size>);
```

**RECOMMENDATION** Do not use closure, tuple, or call syntax unless required by discovered test idiom. If used, type all literals explicitly across those boundaries.

**Measured observables:**
- Generated IR definition for `LocalPacked`.
- Reported `size_of`, if verified.
- Runtime field-read assertions.
- Generator evidence.

**Prediction:**  
- **EXTERNAL (unverified)** LLVM packed struct spelling is normally `<{ i8, i32 }>` and normal struct spelling is `{ i8, i32 }`; B must confirm LLVM 23 textual form in this tree.  
- **HYPOTHESIS** Emitted local packed IR will be packed, while reported size may be ordinary-layout size because historical size calculator had no packed branch. `07-active-generator-and-layout-authority.md`, G-111.  
- **EXTERNAL (unverified)** For conventional x64 LLVM layout, packed `i8,i32` size is `5`; ordinary aligned size is `8`. B must confirm target data layout and TML `I8`/`I32` lowering.  
- **Decision threshold:** If packed IR is emitted and verified `size_of` reports `8` rather than `5`, disagreement is proven. If packed IR and `size_of` both report `5`, Case A finds no disagreement.

### Case B: imported packed type

Create tiny imported module:

```tml
@packed
pub type ImportedPacked {
    tag: I8,
    value: I32,
}
```

Main/test module imports it, constructs it, reads both fields, and applies same verified `size_of` check.

**FACT** Historical inspection found imported structs emitted through separate checker-definition reconstruction that always produced ordinary structs, while local declaration emission separately read `@packed`. `07-active-generator-and-layout-authority.md`, G-111.  
**FACT** Owner constraint says imported packed support was repaired in v0.3.92.  
**HYPOTHESIS** This case is most likely to expose an incomplete repair, if one remains.

**Decision threshold:**  
- Imported IR ordinary while Case A IR packed: imported/local emission disagreement proven.  
- Imported IR packed but `size_of` is `8`: emission/computed-layout disagreement proven.  
- Imported IR packed, `size_of` is `5`, and fields pass: no disagreement found for this shape.

### Case C: ordinary-layout supported control

```tml
type PlainControl {
    tag: I8,
    value: I32,
}
```

Same constructor, field reads, assertion form, compiler, command, and repetitions.

**RECOMMENDATION** Expected control result: ordinary LLVM struct syntax and `size_of == 8`, if `size_of` is verified. This control checks that test syntax, assertion machinery, IR capture, and ordinary layout baseline work on same machine and compiler.

**Decision threshold:** If Case C does not yield ordinary IR or expected ordinary size, stop interpreting A/B as packed-specific evidence. Fix only probe setup or classify failure as unrelated to layout.

## Interpretation matrix

| Result | Conclusion |
|---|---|
| A packed IR, A size `8`, C ordinary IR/size `8` | Computed layout disagrees with emitted packed layout. |
| A packed IR, B ordinary IR | Local/imported AST reconstruction disagrees. |
| A/B packed IR and size `5`, fields pass; C ordinary IR/size `8` | No disagreement found for this minimal packed shape. |
| IR and size agree, but field assertion fails | Runtime field behavior disagrees; save IR and classify separately. |
| Compile failure unrelated to struct layout | Not evidence of mismatch. Record and stop that case. |
| Generator cannot be verified | Result does not answer current-path question. |

**FACT** Field access historically recovers struct identity from text and name lookup, with unknown-field fallback behavior; this is separate from declaration and imported-type layout reconstruction. `07-active-generator-and-layout-authority.md`, G-111. **RECOMMENDATION** Therefore field-read assertions matter even if IR and size agree.

## AST/MIR boundary

**FACT** Historical source inspection found MIR struct representation had no packed/repr flag and always emitted ordinary structs. `07-active-generator-and-layout-authority.md`, G-111.  
**FACT** Owner constraint supersedes historical H1: v0.3.92 routes relevant packed/narrowed types to AST.  
**RECOMMENDATION** Do not call source-route inspection an AST/MIR comparison. This probe compares runtime-visible results of current AST compilation paths. A genuine AST/MIR comparison would require same accepted program compiled through both generators, verified generator selection, same target layout, and comparable IR/runtime outputs. That is outside approved bounded experiment and risks using unsupported path.

## Evidence that changes position

**HYPOTHESIS** Position changes to “no observable disagreement shown” if all three repetitions of A and B show packed IR, size `5`, passing field reads, while C shows ordinary IR, size `8`, and all cases have verified AST selection.

**RECOMMENDATION** Position strengthens to “duplicated layout logic causes current-path disagreement” on first reproducible three-run mismatch in one of: packed-vs-ordinary IR form, emitted layout vs verified size, or field behavior. One mismatch is enough; no repair campaign follows from this cycle.


---

# Attachment: docs/specs/25-DECORATORS.md

# TML v1.0 — Decorators

> **Status: partially implemented.** The built-in `@` decorators that the compiler acts on are `@derive` / `@auto`, `@packed`, `@repr`, `@flags`, `@inline` (with the aliases `@noinline`, `@never_inline`, `@always_inline`), `@test`, `@slow_test`, `@bench`, `@fuzz`, `@should_panic`, `@extern`, `@link`, `@no_mangle`, `@allocates`, and `@simd` / `@interior_mutable` on types. On classes the compiler also reads `@value`, `@pool` and `@pool_tls`, and `@hot` / `@cold` on class methods (vtable hot/cold split only). The MIR path reads the route decorators `@Get`, `@Post`, `@Put`, `@Delete`, `@Patch`, `@Head` and `@Options`. **User-defined `decorator` declarations (section 2 and everything that depends on them: 3, 4, 5, 7, 9.3, 10, 12, 13, 14) and `quote`/splice (section 6) are planned, not implemented.** `decorator` and `quote` are reserved words only: the lexer produces their tokens, and the parser has no rule for them (a declaration starting with `decorator` fails with `P001 Expected declaration`). Code written as the examples in those sections show does not compile. No code was found that acts on `@stable`, `@unstable`, `@deprecated`, `@must_use`, `@when`, `@allow`, `@deny`, `@doc`, `@pre`, `@post`, `@invariant` or `@timeout`; function-level `@simd` has no consumer. Contracts use the syntax `pre:` / `post(result):`, see 15-ERROR-HANDLING.md section 8.

TML provides native support for user-defined decorators as first-class language constructs (planned; see the status block above).

## 1. Overview

Decorators are compile-time or runtime transformations applied to code elements. They enable:

- **Metaprogramming** - Code generation and transformation
- **Cross-cutting concerns** - Logging, caching, validation
- **Domain-specific abstractions** - Custom attributes and behaviors
- **Framework integration** - Testing, serialization, dependency injection

## 2. Decorator Definition (planned, not implemented)

### 2.1 Basic Syntax

```tml
decorator <name> {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Transform or inspect target
    }
}
```

### 2.2 Parameterized Decorators

```tml
decorator <name>(<params>) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Use params in transformation
    }
}
```

### 2.3 Complete Example

```tml
decorator log_calls(level: LogLevel = LogLevel.Debug) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                let name: String = f.name
                let original: Expr = f.body
                f.body = quote {
                    log(${level}, "Entering: " + ${name})
                    let __result: T = ${original}
                    log(${level}, "Exiting: " + ${name})
                    __result
                }
                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@log_calls only applies to functions"),
        }
    }
}

// Usage
@log_calls(level = LogLevel.Info)
func process_data(data: Data) -> Outcome[Result, Error] {
    // Function body
}
```

## 3. Decorator Target Types

```tml
type DecoratorTarget =
    | Func(FuncDef)           // Functions and methods
    | Type(TypeDef)           // Struct, enum, type alias
    | Field(FieldDef)         // Struct fields
    | Variant(VariantDef)     // Enum variants
    | Param(ParamDef)         // Function parameters
    | Impl(ImplBlock)         // Implementation blocks
    | Mod(ModDef)             // Modules
```

### 3.1 Target-Specific Decorators

```tml
// Only applies to functions
decorator timing {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> transform_func(f),
            _ -> DecoratorResult.Error("@timing only applies to functions"),
        }
    }
}

// Only applies to struct fields
decorator validate(pattern: String) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> add_validation(f, pattern),
            _ -> DecoratorResult.Error("@validate only applies to fields"),
        }
    }
}

// Applies to multiple targets
decorator deprecated(message: String = "Deprecated") {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        compiler.warn(target.span, message)
        DecoratorResult.Unchanged
    }
}
```

## 4. Decorator Results

```tml
type DecoratorResult =
    | Unchanged                      // No modification
    | Modified(DecoratorTarget)      // Replace target
    | AddItem(Item)                  // Add new item (impl, func, etc.)
    | AddItems(List[Item])           // Add multiple items
    | Remove                         // Remove target (use carefully)
    | Error(String)                  // Decorator error
```

### 4.1 Examples

```tml
// Modify function body
DecoratorResult.Modified(f)

// Add generated impl block
DecoratorResult.AddItem(generated_impl)

// Emit warning but don't change
DecoratorResult.Unchanged

// Error for invalid usage
DecoratorResult.Error("Invalid decorator application")
```

## 5. Execution Time

### 5.1 Compile-Time Decorators (Default)

Execute during compilation, transform AST:

```tml
@compile_time  // Default, can be omitted
decorator inline_strings {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Runs at compile time
        // Has access to AST
        // Can generate code
    }
}
```

### 5.2 Runtime Decorators

Execute at program startup or first use:

```tml
@runtime
decorator memoize {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                f.body = quote {
                    static cache: Map[Args, Return] = Map.new()
                    let key: Tuple = (${f.params.as_tuple()})
                    if let Just(v) = cache.get(ref key) then {
                        return v.duplicate()
                    }
                    let result: T = ${f.original_body}
                    cache.insert(key, result.duplicate())
                    result
                }
                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@memoize only applies to functions"),
        }
    }
}
```

## 6. Quote and Splice (planned, not implemented)

### 6.1 Quote Syntax

`quote { ... }` creates a code template:

```tml
let code: Code = quote {
    let x: I32 = 1 + 2
    println(x.to_string())
}
```

### 6.2 Splice Syntax

`${expr}` inserts expressions into quotes:

```tml
let value: I32 = 42
let code: Code = quote {
    let x: I32 = ${value}  // Becomes: let x: I32 = 42
}
```

### 6.3 Identifier Splice

`$name` splices identifiers:

```tml
let func_name: String = "my_func"
let code: Code = quote {
    func $func_name() { }  // Becomes: func my_func() { }
}
```

### 6.4 Complete Example

```tml
decorator trace {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                let name: String = f.name
                let params_str: String = f.params.map(do(p) p.name).join(", ")

                f.body = quote {
                    println("[TRACE] ${name}(" + ${params_str} + ")")
                    let __start: Instant = Instant.now()
                    let __result: T = ${f.original_body}
                    let __elapsed: Duration = __start.elapsed()
                    println("[TRACE] ${name} returned in " + __elapsed.as_micros().to_string() + "µs")
                    __result
                }

                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@trace requires a function"),
        }
    }
}
```

## 7. Decorator Composition

### 7.1 Order of Application

Decorators apply top-to-bottom, wrap inside-out:

```tml
@outer       // Applied last, wraps everything
@middle      // Applied second
@inner       // Applied first, closest to original
func example() { }

// Execution: outer(middle(inner(original)))
```

### 7.2 Example

```tml
@log_calls    // Outermost: logs entry/exit
@retry(3)     // Middle: retries on failure
@timing       // Innermost: measures time
func fetch(url: String) -> Outcome[Data, Error] {
    http.get(url)
}

// When called:
// 1. log_calls logs "Entering fetch"
// 2. retry attempts up to 3 times
// 3. timing measures each attempt
// 4. Original function executes
// 5. timing records duration
// 6. retry handles failure
// 7. log_calls logs "Exiting fetch"
```

## 8. Built-in Decorators

Rows marked **not implemented** name decorators that the parser accepts (any
`@name(...)` parses) but that no part of the compiler acts on: writing them has
no effect.

| Decorator | Target | Description |
|-----------|--------|-------------|
| `@test` | Func | Mark as test function |
| `@test(name)` | Func | **Not implemented**: the argument is ignored; the test is named after the function |
| `@bench` | Func | Mark as benchmark |
| `@bench(iterations)` | Func | Benchmark with iteration count (an integer literal) |
| `@inline` | Func, method | Request inlining (emits LLVM `alwaysinline`) |
| `@inline(always)` | Func, method | Force inline (emits LLVM `alwaysinline`) |
| `@inline(never)` | Func, method | Never inline (emits LLVM `noinline`) |
| `@repr(U8\|U16\|I32\|I64)` | Enum | Set the discriminant tag type (default `I32`); see 8.2 |
| `@packed` | Type | Remove inter-field padding (LLVM `<{ ... }>` layout); see 8.2 |
| `@cold` | Class method | Places the method in the cold part of the class vtable; no effect on free functions |
| `@hot` | Class method | Places the method in the hot part of the class vtable; no effect on free functions |
| `@stable` | Any | **Not implemented** |
| `@stable(since)` | Any | **Not implemented** |
| `@unstable` | Any | **Not implemented** |
| `@deprecated` | Any | **Not implemented**: no warning is emitted |
| `@deprecated(msg)` | Any | **Not implemented** |
| `@deprecated(since, removal)` | Any | **Not implemented** |
| `@must_use` | Func/Type | **Not implemented**: no warning is emitted |
| `@must_use(msg)` | Func/Type | **Not implemented** |
| `@derive(...)` | Type | Auto-implement behaviors (see Section 9) |
| `@flags` | Enum | Transform enum into bitflag set (see 04-TYPES.md 3.2.1 and 8.2) |
| `@flags(U8\|U16\|U32\|U64)` | Enum | Bitflag set with explicit underlying type |
| `@simd` | Type | SIMD vector layout for a struct of same-typed lanes; on functions it is **not implemented** |
| `@should_panic` | Func | Expect test to panic |
| `@should_panic(message)` | Func | Expect panic with specific message (`"msg"` or `expected = "msg"`) |
| `@extern("c")` | Func | FFI: bind to C function |
| `@no_mangle` | Func | Emit with bare symbol name (no mangling, external linkage) |
| `@link("lib")` | Module | FFI: link to native library |
| `@when(...)` | Any | **Not implemented** |
| `@doc(...)` | Any | **Not implemented** (documentation comes from `///` comments) |
| `@allow(...)` | Any | **Not implemented** |
| `@deny(...)` | Any | **Not implemented** |
| `@pre(...)` | Func | **Not implemented**; use `pre:` (15-ERROR-HANDLING.md section 8) |
| `@post(...)` | Func | **Not implemented**; use `post(result):` (15-ERROR-HANDLING.md section 8) |
| `@invariant(...)` | Type | **Not implemented** |

### 8.1 Stability System (planned, not implemented)

No part of the compiler acts on `@stable`, `@unstable` or `@deprecated`, and the
flags below do not exist. This section describes the intended design.

TML is meant to provide a stability system inspired by Rust's API stability guarantees:

**Stability Levels:**
- **`@stable`** - API is guaranteed stable (breaking changes require major version bump)
- **`@unstable`** - API may change without warning (experimental features)
- **`@deprecated`** - API will be removed in future version (use alternative)

**Usage Example:**

```tml
// Mark functions with stability annotations
@stable(since = "v1.0")
func print(msg: Str) -> () {
    // Stable API - guaranteed backwards compatible
}

@deprecated(since = "v1.2", use = "Instant::now()")
func time_ms() -> I32 {
    // Deprecated - compiler emits warning
}

@unstable
func experimental_feature() -> () {
    // Unstable - may change in any release
}
```

**Compiler Flags:**
- `--forbid-deprecated` - Treat deprecation warnings as errors
- `--allow-unstable` - Suppress unstable API warnings
- `--stability-report` - Generate usage report of deprecated/unstable APIs

**Stability Guarantees:**
- `@stable` APIs follow semantic versioning
- Breaking changes to `@stable` APIs require major version increment
- `@deprecated` APIs have migration period (minimum 1 minor version)
- Compiler warns about unstable/deprecated API usage by default

### 8.2 Layout and Inlining Decorators

These decorators change the emitted LLVM, not just metadata. The compiler has two
code generators (the AST generator and the MIR generator); `@inline` is honoured
by both, while `@repr`, `@packed` and `@flags` are honoured by the AST generator
only. The routing rule in 8.2.5 makes sure every file that needs them is compiled
by the AST generator.

#### 8.2.1 `@inline`

Dispatches on its argument:

```tml
@inline           // request inlining  -> LLVM `alwaysinline`
func fast() { }

@inline(always)   // force inlining    -> LLVM `alwaysinline`
func hot() { }

@inline(never)    // forbid inlining   -> LLVM `noinline`
func cold_path() { }
```

`@inline(never)` emits `noinline`, the opposite of `@inline` / `@inline(always)`.
The aliases `@always_inline` (same as `@inline(always)`) and `@noinline` /
`@never_inline` (same as `@inline(never)`) are also accepted. The attribute is
emitted on free functions and on methods in `impl` blocks, by both code
generators.

#### 8.2.2 `@repr(U8 | U16 | I32 | I64)`: enum tag type

By default an enum's tag is an `I32`. `@repr` sets the type the tag is stored in:

```tml
@repr(U8)
enum Color { Red, Green, Blue }   // tag is i8; size_of == 1 (4 without @repr)

@repr(U16)
enum Opcode { Nop, Load, Store }  // tag is i16; size_of == 2

@repr(I64)
enum Wide { First, Second, Third } // tag is i64; size_of == 8
```

- **Accepted types.** The checker accepts `U8`, `U16`, `I32` and `I64`; any other
  argument, or a missing one, is error `T086`. `@repr(I32)` is the default
  layout.
- **Tag value.** The tag is the variant's index in declaration order (0, 1, 2, ...).
  `Color::Blue as I64` is `2`.
- **Unsigned tags.** `U8` and `U16` tags are unsigned: casts zero-extend, and
  comparisons (`PartialOrd`, `<`, `>`) and `Hash` treat the tag as unsigned, so
  variant 200 of a `@repr(U8)` enum orders after variant 1.
- **Variant limit (`T088`).** A `@repr(U8)` enum can have at most 256 variants
  and a `@repr(U16)` enum at most 65536. More variants is error `T088`
  ("too many variants for the @repr type").
- **Where the tag type is used.** Construction, `when`, `if let`, `let ... else`,
  drop of the payload, casts, and every derived behavior that reads the tag
  (`PartialEq`, `PartialOrd`, `Hash`, `Debug`, `Display`, `Serialize`,
  `Deserialize`, `FromStr`, `Reflect::variant_tag`). This also holds when the
  enum is declared in another module and when it is generic.
- **Enums with a payload.** The tag still comes first and only the tag field
  changes type. Alignment of the payload is unchanged, so a `@repr(U8)` enum
  whose payload is an `I64` is `{ i8, i64 }`, 16 bytes, the same size as without
  `@repr`.
- **`std::sync::Ordering`** keeps an `I32` tag, which the atomics code relies on.

#### 8.2.3 `@packed`: remove struct padding

`@packed` emits the LLVM packed layout `<{ ... }>`, so fields sit back-to-back
with no alignment padding (matching C `__attribute__((packed))`). This applies to
plain structs, to generic structs (each instantiation, e.g. `Pair[U8, I32]`, is
`<{ i8, i32 }>`), and to structs declared in another module (the module data
records whether a struct is packed).

```tml
@packed
type Fixed { a: I8, b: I64, c: I8 }   // size_of == 10, not 24
```

#### 8.2.4 `@flags`

`@flags` turns an enum of unit variants into a bit set (see 04-TYPES.md 3.2.1).
The underlying type is `U32` by default, or the argument: `U8`, `U16`, `U32`,
`U64`. Variants get the values 1, 2, 4, ... in declaration order; a variant may
give an explicit integer literal instead. The type gets the operators `|`, `&`,
`^`, `~` and the methods `has`, `is_empty`, `bits`, `add`, `remove`, `toggle`,
`none`, `all`, `from_bits`, `eq`, `to_string`, `debug_string` and `to_json`.
Errors: `T081` generic parameters, `T082` a variant with data, `T083` more
variants than bits in the underlying type, `T084` an explicit value that is not
an integer literal.

#### 8.2.5 Which code generator compiles a file

A file is compiled by the AST generator when it declares a `@packed` struct, an
enum with `@repr(U8)`, `@repr(U16)` or `@repr(I64)`, or a `@flags` enum, or when
any module it loads (library or local, directly or through another module)
declares a `@packed` struct or such a `@repr` enum. This is in addition to the
existing reasons (library imports, generics, `Drop`). The MIR generator emits
every struct unpacked, every enum tag as an `i32`, and has no bitflag
operations, so these files must not reach it. The rule looks at every loaded
module, not only at the types the file names: it can send to the AST generator
a file that the MIR generator could have compiled, and never the opposite.

#### 8.2.6 Known gaps

- **Explicit discriminants are ignored outside `@flags`.** In
  `@repr(U8) enum Code { A = 5, B, C = 20 }` the checker accepts the values, but
  the tags stored are still 0, 1, 2 and `Code::A as I64` is `0`. A value that
  does not fit the `@repr` type (for example `A = 300` under `@repr(U8)`) is not
  reported.
- **A `@flags` enum declared in another module** is not recognised as a bit set
  by the importer: module data does not record `@flags` or the flag values, and
  the routing rule above covers only `@flags` enums declared in the file itself.
- **`align_of`** returns 8 for every struct, packed or not.
- **The `--legacy` and Cranelift paths** do not apply the routing rule in 8.2.5.

## 9. @derive Decorator

The `@derive` decorator automatically generates behavior implementations for structs and enums. This is the primary mechanism for reducing boilerplate code.

> **Note:** Earlier documentation used `@auto(...)` syntax. The canonical name is **`@derive(...)`**.

### 9.1 Standard Derive Implementations

```tml
@derive(PartialEq, Ord, Hash, Debug, Duplicate, Default)
type Point = {
    x: F64,
    y: F64,
}
```

### 9.2 Available Derives

| Name | Generated Method | Description |
|--------|-----------|-------------|
| `PartialEq` | `eq(ref this, other: ref Self) -> Bool` | Field-by-field equality |
| `PartialOrd` | `partial_cmp(ref this, other: ref Self) -> Maybe[Ordering]` | Lexicographic partial ordering |
| `Ord` | `cmp(ref this, other: ref Self) -> Ordering` | Total ordering |
| `Hash` | `hash(ref this) -> I64` | FNV-1a hash of all fields |
| `Debug` | `debug_string(ref this) -> Str` | String representation for debugging |
| `Duplicate` | `duplicate(ref this) -> Self` | Field-by-field copy |
| `Default` | `default() -> Self` | Zero-initialized instance (static method) |
| `Reflect` | `variant_name(this) -> Str`, `variant_tag(this) -> I64` | Runtime type introspection (enums) |

### 9.3 Custom Auto

```tml
decorator auto_builder {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Type(t) -> {
                let builder_type: Type = generate_builder_type(t)
                let builder_impl: Impl = generate_builder_impl(t)
                DecoratorResult.AddItems([builder_type, builder_impl])
            },
            _ -> DecoratorResult.Error("auto_builder only applies to types"),
        }
    }
}

@auto_builder
type Config = {
    host: String,
    port: U16,
    timeout: Duration,
}

// Generates ConfigBuilder with .host(), .port(), .timeout(), .build()
```

## 10. Validation Decorators

```tml
decorator validate_email {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> {
                if f.type != Type.String then {
                    return DecoratorResult.Error("@validate_email requires String field")
                }
                add_validation(f, EMAIL_REGEX)
            },
            _ -> DecoratorResult.Error("@validate_email only applies to fields"),
        }
    }
}

decorator validate_range(min: I64, max: I64) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> add_range_check(f, min, max),
            Param(p) -> add_range_check(p, min, max),
            _ -> DecoratorResult.Error("@validate_range applies to fields and params"),
        }
    }
}

type User = {
    @validate_email
    email: String,

    @validate_range(0, 150)
    age: U8,
}
```

## 11. Testing Decorators

```tml
@test
func test_addition() {
    assert_eq(2 + 2, 4)
}

@test(name = "User creation with valid email")
func test_user_creation() {
    let user: User = User.new("test@example.com")
    assert(user.is_ok())
}

@test
@should_panic(expected = "division by zero")
func test_division_by_zero() {
    let _: I32 = 1 / 0
}

@test
@timeout(Duration.seconds(5))
async func test_slow_operation() {
    let result: T = slow_fetch().await
    assert(result.is_ok())
}

@bench(iterations = 1000)
func bench_sorting() {
    let data: List[I32] = generate_random_data(10000)
    data.sort()
}
```

## 12. Framework Integration

### 12.1 Web Framework Example

```tml
decorator route(method: HttpMethod, path: String) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                // Register route in framework
                router.register(method, path, f)
                DecoratorResult.Unchanged
            },
            _ -> DecoratorResult.Error("@route only applies to functions"),
        }
    }
}

decorator middleware(handler: func(Request, Next) -> Response) {
    // Add middleware to function
}

@route(HttpMethod.Get, "/users/{id}")
@middleware(auth_required)
func get_user(req: Request) -> Response {
    let id: String = req.params.get("id")!
    let user: User = db.find_user(id)!
    Response.json(user)
}
```

### 12.2 Dependency Injection

```tml
decorator inject {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Param(p) -> {
                // Mark parameter for injection
                p.metadata.insert("inject", true)
                DecoratorResult.Modified(Param(p))
            },
            _ -> DecoratorResult.Error("@inject only applies to parameters"),
        }
    }
}

func process(@inject db: Database, @inject logger: Logger, data: Data) {
    // db and logger are injected by the DI container
}
```

## 13. Compiler API

Decorators have access to compiler utilities:

```tml
decorator warn_unused_fields {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Type(t) -> {
                for field in t.fields {
                    if not is_field_used(t, field) then {
                        compiler.warn(field.span, "unused field: " + field.name)
                    }
                }
                DecoratorResult.Unchanged
            },
            _ -> DecoratorResult.Error("applies to types only"),
        }
    }
}
```

### 13.1 Compiler Functions

| Function | Description |
|----------|-------------|
| `compiler.warn(span, msg)` | Emit warning |
| `compiler.error(span, msg)` | Emit error |
| `compiler.note(span, msg)` | Emit note |
| `compiler.type_of(expr)` | Get expression type |
| `compiler.span_of(node)` | Get source location |
| `compiler.resolve(path)` | Resolve path to definition |

## 14. IR Representation

### 14.1 Decorator Definition

```json
{
  "kind": "decorator_def",
  "id": "dec_abc123",
  "name": "retry",
  "params": [
    { "name": "max_attempts", "type": "U32", "default": 3 },
    { "name": "delay_ms", "type": "U32", "default": 1000 }
  ],
  "execution": "compile_time",
  "targets": ["func"],
  "apply_func": { ... }
}
```

### 14.2 Decorated Item

```json
{
  "kind": "func_def",
  "name": "fetch_data",
  "decorators": [
    {
      "name": "retry",
      "resolved": "my_module::retry",
      "args": {
        "max_attempts": 5,
        "delay_ms": 500
      },
      "span": { "file": "main.tml", "start": 10, "end": 35 }
    }
  ],
  "body": { ... }
}
```

## 15. Best Practices

### 15.1 Do

- Keep decorators focused on single responsibility
- Provide clear error messages for invalid usage
- Document expected targets and parameters
- Use compile-time decorators when possible
- Test decorator transformations

### 15.2 Don't

- Modify program semantics unexpectedly
- Create decorators with side effects at definition time
- Rely on decorator application order for correctness
- Generate overly complex code
- Use runtime decorators for compile-time concerns

## 16. FFI Decorators (Foreign Function Interface)

TML provides built-in decorators for seamless C/C++ interoperability.

### 16.1 @extern - External Function Declaration

Declares a function implemented in C/C++ without a TML body:

```tml
// Basic C function (ABI required)
@extern("c")
func puts(s: Str) -> I32

// C function with custom symbol name
@extern("c", name = "GetTickCount64")
func get_tick_count() -> U64

// Windows API with stdcall convention
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

// C++ with mangled name
@extern("c++", name = "_ZN3foo3barEi")
func foo_bar(x: I32) -> I32
```

**Supported ABIs:**

| ABI | LLVM Convention | Use Case |
|-----|-----------------|----------|
| `"c"` | (default) | Standard C functions |
| `"c++"` | (default) | C++ with name mangling |
| `"stdcall"` | `x86_stdcallcc` | Windows API |
| `"fastcall"` | `x86_fastcallcc` | Performance-critical |
| `"thiscall"` | `x86_thiscallcc` | C++ methods on Windows |

**Parameters:**

- **First argument (required)**: ABI string - specifies calling convention
- **`name` (optional)**: External symbol name if different from function name

**Constraints:**

- `@extern` functions MUST NOT have a body
- ABI MUST be one of the supported values
- The function signature must match the external symbol exactly

### 16.2 @link - Library Linking

Specifies external libraries to link:

```tml
// Link by library name
@link("user32")
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

// Link with path
@link("./vendor/mylib.dll")
@extern("c")
func my_custom_func(x: I32) -> I32

// Link math library (Unix)
@link("m")
@extern("c")
func sin(x: F64) -> F64
```

**Behavior:**

- Library names (no path separators) are passed as `-l<name>` to the linker
- Full paths are passed directly to the linker
- Multiple `@link` decorators can be applied to the same function
- Link libraries are collected and deduplicated during compilation

### 16.3 Complete FFI Example

```tml
// Windows MessageBox example
@link("user32")
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

func main() -> I32 {
    MessageBoxA(0, "Hello from TML!", "TML FFI", 0)
    return 0
}

// Unix system call example
@extern("c")
func getenv(name: Str) -> Str

@link("m")
@extern("c")
func sqrt(x: F64) -> F64

@extern("c")
func cos(x: F64) -> F64

func main() -> I32 {
    let home: Str = getenv("HOME")
    let val: F64 = sqrt(2.0) + cos(0.0)
    return 0
}
```

### 16.4 Generated LLVM IR

For `@extern` functions, TML generates LLVM `declare` statements:

```llvm
; @extern("c") func puts(s: Str) -> I32
declare i32 @puts(ptr)

; @extern("stdcall") func MessageBoxA(...) -> I32
declare x86_stdcallcc i32 @MessageBoxA(i32, ptr, ptr, i32)

; @extern("c", name = "atoi") func string_to_int(s: Str) -> I32
declare i32 @atoi(ptr)
```


---

# Attachment: .rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md

## 1. Implementation
- [ ] 1.1 Explicit discriminants, the facts first: count the enums in `lib/` and in the tests that declare an explicit value outside `@flags`, and what their code expects from a cast. Probe of 2026-12-05: for `@repr(U8) enum Code { A = 5, B, C = 20 }` the checker computes 5, 6, 20, the AST generator stores 0, 1, 2, a cast gives 0, 1, 2, and a value above 255 is not reported.
- [ ] 1.2 Explicit discriminants, the rule: put the choice to the owner with the count above (the stored tag is the declared value, or an explicit value outside `@flags` is refused). Implement the chosen rule in the checker and the AST generator, report a value that does not fit the `@repr` type, and update `docs/specs/25-DECORATORS.md` section 8.2.6 and `docs/specs/04-TYPES.md`.
- [ ] 1.3 `@flags` enum declared in another module: module loading records neither `is_flags` nor `discriminant_values`, so an importer does not see a bit set, and a `@flags` enum emitted through a field or an annotation site gets an i32 typedef with sequential tags. Carry both facts through the module data (binary and JSON, with a format version step) and extend the routing rule of `provide_codegen_unit` to imported `@flags` enums. Review of 2026-12-05: the emitters of imported enums read `edef.is_flags` (`core/llvm_types.cpp`, `decl/llvm_struct_decl.cpp`), which `types/env_module_load_decls.cpp` never sets, so an imported `@flags(U8)` enum is emitted `{ i32 }` while its own module emits `{ i8 }`.
- [ ] 1.4 `ensure_type_defined` emits a tag-only typedef for an enum with payload: find when that typedef is the one that wins, and emit the full layout.
- [ ] 1.5 `align_of` returns 8 for every struct, packed or not: compute it from the layout the generator emits.
- [ ] 1.6 The sites that emit a struct typedef from the module registry ignore `is_simd` everywhere except `runtime_modules`: apply it at each site, as was done for `is_packed` in v0.3.92.
- [ ] 1.7 MIR lowers `size_of[T]()` to unit, which fails with K001: lower it to the size the layout gives, or route the file to the AST generator and say so in the specification.
- [ ] 1.8 The `--legacy` gate in `compiler/src/cli/builder/build.cpp` and the Cranelift `force_mir` path do not apply the routing rule of v0.3.92: apply it, or refuse such a file with an error on those paths. Review of 2026-12-05: the rule scans every loaded module on each call and over-approximates (a file that cannot name the type is routed too, and `std::sync::Ordering` triggers it although its tag stays `i32`); decide whether to narrow it to the types a file can name and to keep the answer per module.
- [ ] 1.9 Local impl methods are mangled with a `core` prefix (`tml_N4core...`): find why and whether two files can collide on such a name; fix or record why it is harmless.
- [ ] 1.10 The JSON form of the module metadata (`ModuleMetadata::load_from_file` and `deserialize` in `compiler/src/types/module_metadata.cpp`) has no caller and no version field, so an old file would be read with defaults for every new field: remove the reader, or give it a version (review of 2026-12-05).
- [ ] 1.11 Each fix has a test in `compiler/tests/compiler/directives/` or an IR assertion in `compiler/tests/codegen/decorator_ir_test.cpp`.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
