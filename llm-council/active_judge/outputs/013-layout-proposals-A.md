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
