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
