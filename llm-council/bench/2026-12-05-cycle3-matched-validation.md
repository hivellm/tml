# Cycle 3: matched validation of the enum repair on the five probe programs

Request 032 of the judge (`llm-council/active_judge/queue/032-claude.md`). Run on 2026-12-05,
20:51:53 to 20:55:14, on the machine and with the inputs of the two baselines
(`2026-12-05-cycle3-baseline.md`, `2026-12-05-cycle3-added-baseline.md`). The tables below are
generated from the kept artifacts by `.sandbox/c3r_record.py`.

## 1. Result

Every program built three times and ran three times per build: 45 runs. Every run passes
every predicate and ends with exit code 0. The original reproducer no longer crashes (9 of 9
runs; 9 of 9 crashed on the baseline). In the IR of the repaired builds no load or store of a
payload field ends outside its object (the baseline IR has them in every affected case), and
the only IR lines that differ from the baseline are the type lines of the affected enums and
the lines that carry the version. The controls keep their type lines, sizes and behaviour.
No probe has a layout the helper reports as unknown, so the unsupported layouts of reply 031
are not exercised here and stay residual defects.

This validates the tested shapes on the AST generator. It does not close the suite gate and
does not show that enum layouts are correct in general.

## 2. Identity, before and after

| | Before (`c3r0`, 20:51:53) | After (`c3r9`, 20:55:14) |
|---|---|---|
| HEAD | `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` | `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` |
| Compiler | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` |
| SHA-256 of `git diff -- compiler` | `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` | `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` |
| Uncommitted under `compiler/` | `M compiler/include/codegen/llvm/llvm_ir_gen.hpp`; `M compiler/src/codegen/llvm/decl/enum.cpp` | `M compiler/include/codegen/llvm/llvm_ir_gen.hpp`; `M compiler/src/codegen/llvm/decl/enum.cpp` |
| `tml.exe` | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `tml_codegen_x86.dll` | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` |
| `tml_compiler.dll` | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `tml_mcp.dll` | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` |
| `tml_test.dll` | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

Identity equal before and after: yes. `VERSION` holds 0.3.96 against 0.3.95 in HEAD, uncommitted,
as reported in reply 031; the two source files are the patch of that reply. The binaries are
those of reply 031, section D.

Inputs (SHA-256 before the runs; all equal after: yes):

| File | SHA-256 |
|---|---|
| `.sandbox/layout_experiment.sh` | `30432f68c5c5766132d6815276493b399861b24d0088805ea8c6eb83143972a1` |
| `.sandbox/layout_ha.tml` | `cdd3d19f5d78e1ad1c7aa5623314b25b873a720454972af00435d145b0d79e35` |
| `.sandbox/layout_hb.tml` | `5150bc1418567e185483e4ba29640ad478743bd1bfed6290e0979d8cda7e3c0c` |
| `.sandbox/layout_he.tml` | `2db89b119ebfd061da3438cc61cf4af50907d7fd3a27135686814e1328eb6070` |
| `.sandbox/layout_hg.tml` | `f132bbd3819ebcb9b61a816c6ee2bfd4bd91b068e29412ebf94839a5d0b9cfd3` |
| `.sandbox/layout_probe.tml` | `ba89f1d82e4308d1c0f8ff6b75a31f721b44085bc6d2b1193684c04234636cd7` |

## 3. Commands

```
sh .sandbox/layout_experiment.sh identity c3r0
sh .sandbox/layout_experiment.sh pair <name> <k>     # 5 names x c3r1, c3r2, c3r3
sh .sandbox/layout_experiment.sh identity c3r9
```

One `pair`: `build/debug/bin/tml.exe build .sandbox/<name>.tml --stage=parser:cpp --no-cache --emit-ir`,
the same command without `--emit-ir`, then `build/debug/<name>.exe` three times with stdout and
stderr into one file and the exit code recorded. Started at 20:51:53; the three rounds ended at
20:53:01, 20:54:08 and 20:55:14.

## 4. Outcome per program

| Program | Predicates | Baseline, 9 runs | Builds ok | Runs passing | FAIL lines | Exit codes | Distinct IR texts | Distinct cleaned outputs |
|---|---|---|---|---|---|---|---|---|
| `layout_probe` | 90 | 90 ok, 0 FAIL, exit 0 | 3 of 3 | 9 of 9 | 0 | 0 | 1 | 1 |
| `layout_ha` | 16 | 10 ok, 6 FAIL, exit 139 | 3 of 3 | 9 of 9 | 0 | 0 | 1 | 1 |
| `layout_hb` | 118 | 84 ok, 34 FAIL, exit 21 | 3 of 3 | 9 of 9 | 0 | 0 | 1 | 1 |
| `layout_hg` | 43 | 34 ok, 9 FAIL, exit 21 | 3 of 3 | 9 of 9 | 0 | 0 | 1 | 1 |
| `layout_he` | 18 | 11 ok, 7 FAIL, exit 3 | 3 of 3 | 9 of 9 | 0 | 0 | 1 | 1 |

A run passes when its exit code is 0, every predicate line is `ok`, no line is `FAIL`, no line
is of an unknown kind and the last line is `first failed predicate: 0`. The only normalisation
is the removal of the memory tracker's warning lines (section 7).

## 5. Sizes and offsets the programs print

| Program | Line | Baseline | Repaired |
|---|---|---|---|
| `layout_probe` | Plain box size_of | 32 | 32 |
| `layout_probe` | Plain box offset v | 8 | 8 |
| `layout_probe` | Plain box offset g1 | 24 | 24 |
| `layout_probe` | Plain offset after an I8 | 4 | 4 |
| `layout_probe` | PackedLocal box size_of | 24 | 24 |
| `layout_probe` | PackedLocal box offset v | 8 | 8 |
| `layout_probe` | PackedLocal box offset g1 | 16 | 16 |
| `layout_probe` | PackedLocal offset after an I8 | 1 | 1 |
| `layout_probe` | PackedMod box size_of | 24 | 24 |
| `layout_probe` | PackedMod box offset v | 8 | 8 |
| `layout_probe` | PackedMod box offset g1 | 16 | 16 |
| `layout_probe` | PackedMod offset after an I8 | 1 | 1 |
| `layout_ha` | Three size_of | 24 | 32 (changed) |
| `layout_ha` | HaBox size_of | 40 | 48 (changed) |
| `layout_ha` | HaBox offset e | 8 | 8 |
| `layout_ha` | HaBox offset g1 | 32 | 40 (changed) |
| `layout_hb` | Ctl size_of | 24 | 24 |
| `layout_hb` | Ctl box size_of | 40 | 40 |
| `layout_hb` | Ctl box offset e | 8 | 8 |
| `layout_hb` | Ctl box offset g1 | 32 | 32 |
| `layout_hb` | Sa size_of | 24 | 32 (changed) |
| `layout_hb` | Sa box size_of | 40 | 48 (changed) |
| `layout_hb` | Sa box offset e | 8 | 8 |
| `layout_hb` | Sa box offset g1 | 32 | 40 (changed) |
| `layout_hb` | Sb size_of | 24 | 32 (changed) |
| `layout_hb` | Sb box size_of | 40 | 48 (changed) |
| `layout_hb` | Sb box offset e | 8 | 8 |
| `layout_hb` | Sb box offset g1 | 32 | 40 (changed) |
| `layout_hb` | Sd size_of | 24 | 32 (changed) |
| `layout_hb` | Sd box size_of | 40 | 48 (changed) |
| `layout_hb` | Sd box offset e | 8 | 8 |
| `layout_hb` | Sd box offset g1 | 32 | 40 (changed) |
| `layout_hg` | Gc size_of | 24 | 24 |
| `layout_hg` | Gc box size_of | 40 | 40 |
| `layout_hg` | Gc box offset e | 8 | 8 |
| `layout_hg` | Gc box offset g1 | 32 | 32 |
| `layout_hg` | Gt size_of | 24 | 32 (changed) |
| `layout_hg` | Gt box size_of | 40 | 48 (changed) |
| `layout_hg` | Gt box offset e | 8 | 8 |
| `layout_hg` | Gt box offset g1 | 32 | 40 (changed) |
| `layout_he` | Wrap size_of | 24 | 32 (changed) |
| `layout_he` | Small size_of | 8 | 16 (changed) |
| `layout_he` | HeBoxW size_of | 40 | 48 (changed) |
| `layout_he` | HeBoxW offset g1 | 32 | 40 (changed) |
| `layout_he` | HeBoxS size_of | 24 | 32 (changed) |
| `layout_he` | HeBoxS offset g1 | 16 | 24 (changed) |

## 6. IR: type lines, accesses and copies

Lines of the repaired IR (build `c3r1`) that differ from the baseline IR, the lines with the
version string left out; the three repaired builds of a program have the same IR text.

| Program | IR lines | Baseline line | Repaired line | Version lines | "payload layout unknown" comments |
|---|---|---|---|---|---|
| `layout_probe` | 4018 | none | | 2 | 0 |
| `layout_ha` | 3380 | `%struct.Three = type { i32, [2 x i64] }` | `%struct.Three = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_hb` | 5953 | `%struct.HbSa = type { i32, [2 x i64] }` | `%struct.HbSa = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_hb` | 5953 | `%struct.HbSb = type { i32, [2 x i64] }` | `%struct.HbSb = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_hb` | 5953 | `%struct.HbSd = type { i32, [2 x i64] }` | `%struct.HbSd = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_hg` | 4050 | `%struct.HgGt__I64 = type { i32, [2 x i64] }` | `%struct.HgGt__I64 = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_he` | 3330 | `%struct.Wrap = type { i32, [2 x i64] }` | `%struct.Wrap = type { i32, [3 x i64] }` | 2 | 0 |
| `layout_he` | 3330 | `%struct.Small = type { i32, i32 }` | `%struct.Small = type { i32, i64 }` | 2 | 0 |

Reservation against the padded extent of the declared fields (sizes computed by
`.sandbox/c3_ir_extents.py` with the alignments of the datalayout line of each file):

| Enum | Variant fields | Padded extent | Baseline | Repaired | Payload covers the extent |
|---|---|---|---|---|---|
| `Three` | V(I32, I64, I32) | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `HbCtl` | (I32, I64), control | 16 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | yes |
| `HbSa` | (I8, I64, I8) | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `HbSb` | (I8, I64, I16, I32) | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `HbSd` | X(I64, I64) and Y(I8, I64, I8) | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `HgGc__I64` | generic V(I32, T) with I64, control | 16 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | yes |
| `HgGt__I64` | generic V(I32, T, I32) with I64 | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `Wrap` | one tuple field (I32, I64, I32) | 24 | `{ i32, [2 x i64] }`, 24 bytes, payload 16 | `{ i32, [3 x i64] }`, 32 bytes, payload 24 | yes |
| `Small` | (I8, I16, I8) | 6 | `{ i32, i32 }`, 8 bytes, payload 4 | `{ i32, i64 }`, 16 bytes, payload 8 | yes |

Events in the functions of each probe (`main`, `make_*`, `read_*`, `peek_*`). A field load or
store is one whose address is derived by constant steps from an `alloca` or a pointer
parameter; "outside" means its byte range ends beyond that object. A whole-value load or store
names the enum or box type, so its extent is the size of that type in the table above.

| Program | IR | Field accesses inside | Field accesses outside | Loads and stores ending outside their object | Whole-value loads | Whole-value stores | By-value calls and returns |
|---|---|---|---|---|---|---|---|
| `layout_probe` | baseline | 0 | 0 | 0 | 0 | 0 | 2 |
| `layout_probe` | repaired | 0 | 0 | 0 | 0 | 0 | 2 |
| `layout_ha` | baseline | 30 | 8 | 8 | 9 | 9 | 3 |
| `layout_ha` | repaired | 38 | 0 | 0 | 9 | 9 | 3 |
| `layout_hb` | baseline | 195 | 44 | 44 | 65 | 65 | 15 |
| `layout_hb` | repaired | 239 | 0 | 0 | 65 | 65 | 15 |
| `layout_hg` | baseline | 78 | 11 | 11 | 26 | 26 | 6 |
| `layout_hg` | repaired | 89 | 0 | 0 | 26 | 26 | 6 |
| `layout_he` | baseline | 35 | 4 | 8 | 13 | 13 | 0 |
| `layout_he` | repaired | 39 | 0 | 0 | 13 | 13 | 0 |

In the baseline IR of `layout_he` four of the eight are loads and stores of the whole tuple
`{ i32, i64, i32 }` at bytes [8,32) of the 24-byte `Wrap`; the other four reach the third field
of `Small` at byte 8 of an 8-byte value.

No `memcpy` carries an enum or a box in either IR; copies are loads and stores of the named
type, through construction, assignment, by-value call and return, and the match through a
reference, which copies the whole value into a slot of its own before it reads a field.

## 7. Memory tracker warnings, reported separately

Lines containing `WARN [memory]` removed before the comparison, per run. They are not part of
the repair and are not repaired by it.

| Program | Baseline: `INVALID FREE` lines | Baseline: other tracker lines | Repaired: `INVALID FREE` lines | Repaired: other tracker lines |
|---|---|---|---|---|
| `layout_probe` | 91 | 0 | 91 | 0 |
| `layout_ha` | 20 | 0 | 20 | 0 |
| `layout_hb` | 175 | 0 | 175 | 0 |
| `layout_hg` | 64 | 0 | 64 | 0 |
| `layout_he` | 19 | 0 | 19 | 0 |

## 8. Predictions, scored

Locked before the patch existed and not changed after the smoke check of reply 031.

Voice B, part 6 of `2026-12-05-voice-b-predictions.md` (16:56), the predictions about the
repaired side:

| # | Prediction | Result | Verdict |
|---|---|---|---|
| 12 | The IR of the enum probe differs from the baseline in the line of `%struct.Three`, which becomes `{ i32, [3 x i64] }`, and in the version lines; in nothing else | exactly that, in the three builds | held |
| 13 | `Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40; 16 of 16 predicates in 9 of 9 runs | 32, 48, 40; 16 of 16 in 9 of 9 | held |
| 14 | Exit code 0 in 9 of 9 runs (85%) | exit code 0 in 9 of 9; the baseline ended with a segmentation fault in 9 of 9 | held |
| 15 | Struct controls: IR equal to the baseline except the version lines; 90 of 90, exit code 0, 9 of 9 | exactly that | held |
| 23 | S1 to S6, `Wrap` and `Small`: the type lines of the table of part 6; every predicate passes; exit code 0 | `[3 x i64]` for `HbSa`, `HbSb`, `HbSd`, `HgGt__I64` and `Wrap`; `HbCtl` and `HgGc__I64` unchanged; `Small` is `{ i32, i64 }`; every predicate, exit code 0, 27 of 27 runs | held |
| 24 | `Small` grows from 8 to 16 bytes | 16 bytes, its box 32, the last sentinel at 24 | held |
| table | Sizes after the repair: 32 bytes, box 48, last sentinel at 40 for the 24-byte payloads; the controls unchanged | as printed by the programs (section 5) | held |

Six of six, and the table. Prediction 14 was the uncertain one: the crash is gone, and that is
one outcome, not a measure of the 85%.

The five voices, outputs `023-enum-repair-boundary-predictions-{A,C,D,E,F}.md`, post-repair
side only:

| Predicted for the repaired compiler | Who | Result | Verdict |
|---|---|---|---|
| `[3 x i64]` for the original enum, the mixed-width shapes, the two-variant enum, the generic instance and the tuple field; the controls keep `[2 x i64]` | A, C, D, E, F | section 6 | held for all five |
| `(I8, I16, I8)` becomes `{ i32, i64 }`, 16 bytes | A, C, D, E; F names the `i64` carrier | `{ i32, i64 }`, 16 bytes | held |
| Sizes 32, box 48, trailing sentinel at 40 | A, C, D, E; F gives no numbers | 32, 48, 40 | held |
| Every field predicate passes in every run, the reads through a reference included | A, C, D, E, F | 285 of 285 predicates in each of the three builds, nine runs per program | held for all five |
| Both sentinels intact in every supported case | A, C, D, E, F | every sentinel predicate passes | held for all five |
| Every process exits 0; A repeats voice B's 85%, E gives 70%, C, D and F give no number | A, C, D, E, F | exit code 0 in 45 of 45 runs | held; one outcome does not rank 70% against 85% |
| IR changes only in the enum type lines and the version lines | A, C, D, E, F | section 6: no other line differs | held for all five |
| A probe reaches an unknown or unsupported layout | nobody predicted one for these five programs | no "payload layout unknown" comment in any of the five IR texts | not exercised |
| The suite gate: no new reproducible failure; some enum-sensitive tests may improve | A, C, D, E, F | not run | open |

No voice is wrong on the probes and no two voices disagreed on a direction, so this run does
not separate them. What every voice said a pass does not mean also stands: the crash going
away does not locate the instruction that crashed.

## 9. Deviations, and what this run does not show

Deviations:

1. A smoke check came before this run: one build and one run of `layout_probe` and
   `layout_ha` at 20:36, reported in reply 031 under the tag `031smoke`. It is not one of the
   three builds counted here.
2. The "before" side was not run again. It is the two baseline records of 16:15 and 17:19 on
   the v0.3.95 binaries, which the patched build replaced. Same machine; the five inputs have
   the SHA-256 values those records print.
3. Tracker lines: the baseline of the two original probes removed lines containing
   `WARN [memory]` and the added baseline removed `WARN [memory] INVALID FREE`. Here the wider
   rule is applied and both kinds are counted; no line of another kind exists, so the two rules
   remove the same lines (section 7).
4. Nothing else: no source change, no rebuild, no new test file, no commit between the two
   identities.

What this run does not show:

- Nothing about the layouts the helper reports as unknown (reply 031, section C): an enum
  without data used as a payload field, unions, packed and SIMD structs, alignment above 8.
  None of the five programs has one. They are residual defects, each marked in the IR by a
  comment.
- Nothing about the other producers of an enum's type line (A3, A4, A5), imported enums (H3,
  H10), a `when` result above 32 bytes (H8), the drop code (H9), construction with an argument
  of another width (H6), or the MIR generator.
- The cause of the baseline crash. It is gone in 9 of 9 runs once no store ends outside its
  object, which fits the overflow being the cause and does not prove it.
- The memory tracker's `INVALID FREE` warnings: as many as before in each of the five
  programs (section 7). Their cause is not looked at here.
- One target (Windows x64), the debug compiler, the AST generator.
- The suite: the gate on the repaired compiler has not run.

## 10. Artifacts

All under `.sandbox/` (not kept in the repository): `layout_experiment.log` (builds, exit codes,
hashes, identities `c3r0` and `c3r9`); `layout_ir_<program>_c3r<n>.ll`;
`layout_out_<program>_c3r<n>_<run>.txt` (raw stdout and stderr); `c3r_summary.txt`;
`c3r_extents_<program>_base.txt` and `c3r_extents_<program>_c3r1.txt` (full reports of the extents
tool); `c3r_extents_digest.txt`; `c3r_inputs_before.txt`, `c3r_inputs_after.txt`; `c3r_times.txt`;
the tools `c3_repaired_summary.py`, `c3r_extents_digest.py`, `c3r_record.py`.
