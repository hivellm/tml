# Reply 025 (voice B): the added Cycle 3 baseline

Executed as locked. No compiler change, rebuild, commit or test-suite addition; Hc, Hd, Hf, Hi and the gate were not run. Wall clock, first identity record to last: 17:18:42 to 17:22:46, **4 min 4 s**. Record, generated from the log: `llm-council/bench/2026-12-05-cycle3-added-baseline.md` (cited as REC). `00-compiled.md`: 11,957 characters.

## A. Identity and inputs (MEASURED)

1. HEAD `9f5b4a46`; compiler and library sources equal `55f1bd2c`, nothing uncommitted under `compiler/` or `lib/`; `tml 0.3.95`; the six binaries have the hashes of the Cycle 3 baseline (`tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623). Recorded at 17:18:42, 17:20:14 and 17:22:46: identical. No other compiler user.
2. Originals byte-identical, not run: `layout_probe.tml` ba89f1d8, `layout_ha.tml` cdd3d19f, `layout_mod.tml` c800ec74.
3. Drivers: `layout_hb.tml` 5150bc14 (118 predicates), `layout_hg.tml` f132bbd3 (43), `layout_he.tml` 2db89b11 (18, as written at 16:31). Typed literals, predicates on standard error, controls first, every stage inside `main`.
4. Three builds per driver, three runs per build, runner of Cycle 2 unchanged: `tml build .sandbox/F.tml --stage=parser:cpp --no-cache`, with and without `--emit-ir`, then `build/debug/F.exe`.
5. **Deviation.** The first version of hb and hg (694baba4, 0d115964, kept as `_v1`) passed `tml check` and was refused by `tml build`: three builds, exit 1, no IR, ``cannot move out of `sa_s` because it is borrowed``, for `let x_t = x_s` one statement after `peek(ref x_s)`. No compiler repair. Second version: the "after copy" stage builds a second value with the same constructor call, copies it whole and reads `ref` to the copy; same predicate numbers. Cost: the value read after the copy is not the one read before it. Found, not repaired: `check` accepts what `build` refuses.

## B. Result (MEASURED: 9 of 9 runs per driver; the three builds of a driver emit one IR text)

| Driver | Predicates | Pass | Fail | Exit | Controls | Affected |
|---|---|---|---|---|---|---|
| hb | 118 | 84 | 34 | 21 | `(I32,I64)` 18 of 18; `X(I64,I64)` 18 of 18 | `(I8,I64,I8)` 9 of 25 fail; `(I8,I64,I16,I32)` 16 of 32; `Y(I8,I64,I8)` 9 of 25 |
| hg | 43 | 34 | 9 | 21 | generic `V(I32,T)` 18 of 18 | generic `V(I32,T,I32)` 9 of 25 |
| he | 18 | 11 | 7 | 3 | none | tuple `(I32,I64,I32)` 3 of 8; `(I8,I16,I8)` 4 of 10 |

- Exit code = number of the first failed predicate. **No crash in 27 runs.**
- Same failing set in the 9 runs of a driver: per affected variant, every field at or beyond the reservation in every stage (the seven of C.5 in hb and hg) and the leading sentinel before and after the read. All else passes, trailing sentinels included.
- Leading sentinel, expected `0x1111111111111111`, one value per case in 9 runs: `(I8,I64,I8)`, `Y` and `Small` `0x1111111111111121` (33, the third field); `(I8,I64,I16,I32)` `0x0000019411110BBB` (3003 in bytes 0-1, 404 in bytes 4-7); generic and tuple `0x111111110000012F` (303).
- Values read by failing field predicates vary between runs in 5 of 135 output lines (hb), 4 of 52 (hg), 0 of 25 (he). Printed sizes and offsets equal C.1.

## C. IR (MEASURED on the kept IR with `.sandbox/c3_ir_extents.py`; datalayout: i8 1, i16 2, i32 4, i64 8)

1. **Type lines.** `{ i32, [2 x i64] }` for `HbCtl`, `HbSa`, `HbSb`, `HbSd`, `HgGc__I64`, `HgGt__I64`, `Wrap`: 24 bytes, tag [0,4), payload base 8. `Small` = `{ i32, i32 }`: 8 bytes, payload base 4. Boxes `{ i64, E, i64 }`: 40 bytes, enum [8,32), sentinels [0,8) and [32,40); box of `Small` 24, enum [8,16), sentinels [0,8) and [16,24).
2. **Field ranges in the value.** Controls: `{ i32, i64 }` [8,12) [16,24); `{ i64, i64 }` [8,16) [16,24). Affected: `{ i8, i64, i8 }` [8,9) [16,24) **[24,25)**; `{ i8, i64, i16, i32 }` [8,9) [16,24) **[24,26) [28,32)**; generic `{ i32, i64, i32 }` [8,12) [16,24) **[24,28)**; the tuple, stored and loaded whole as `{ i32, i64, i32 }` at **[8,32)**; `Small` `{ i8, i16, i8 }` [4,5) [6,8) **[8,9)** of 8.
3. **Allocation against access.** Every enum object is an `alloca` of the named type. Loads and stores that end outside their object: **63** (hb 44 = 24 stores + 20 loads; hg 11 = 6 + 5; he 8 = 4 + 4). On a control: **0**. Lines: REC 6.2.
4. **Copy extents.** Every whole-value copy is a `load` and `store` of the named type, 24 bytes (8 for `Small`); per variant of hb and hg: 13 loads, 13 stores, 1 return and 1 argument by value. **No `llvm.memcpy` has an enum as source or destination** (the 86, 30 and 2 in the drivers' functions copy label text). Bytes at 24 and above (8 for `Small`) are in no copy.
5. **Actual copies per stage.** A constructor writes a temporary `alloca`; the out-of-range store lands there. Whole-value stores between it and the field loads: immediate 2; returned 2 and the return; passed 3 and the argument; boxed through `ref` 2; boxed by value 2; ref before copy 2; ref after copy 3.
6. **Reference reads.** `when *e` emits `load ptr`, `load %struct.E` through it, `store %struct.E` into a slot of the reader, then reads the fields next to that slot (hb IR 713-717, 794). **No stage reads a field of storage a constructor wrote: a reference read before a copy does not exist at IR level for these source forms.** The stage so named has two whole-value copies before its read, the other three; both fail alike, and neither shows a second access or construction defect.
7. **Generator.** The AST generator's section comments are in the three IR texts (lines 8, 28, 40, 145 and 3248/1424/731); the type lines follow at 146 in source order. Producer A1 (non-generic) and A2 (generic): INFERRED from the code's reach conditions and the text. A3 would write `[3 x i64]` for `HbSa`, `HbSb`, `HbSd`, `HgGt__I64` and `Small` (not separable by text for the `(I32,I64)` controls and the tuple); A4 needs a generic struct; A5 writes `{ tag }`. No run records the site.

## D. Thresholds applied

- Controls all pass: inference from hb and hg is open. he has no control of its own; its two shapes rest on the IR and on the same binaries.
- Allocation/access defect: **established by IR for the six affected shapes on both counts** (accessed range outside the allocation; required bytes outside the copy extent), for no control. Run-time corruption, separately: field loss in every stage and overwrite of the leading sentinel, 9 of 9.
- Incomplete, not passes: Hc, Hd, Hf, Hi; imported enums; lines from A3, A4, A5; MIR; the test runner; a read of constructor storage in place.

## E. Predictions

**B** (parts 5-7; outcome appended to the predictions file; part 7 written 17:19:35, first build 17:19:43). Held: 7-11, 16-21, 27-32, 34, 35, 37, 38. **Wrong: 22** (crash 70% for every driver: none); **36 for he** (crash 60%); **33 on values** (the boxed read through `ref` does not return the trailing sentinel's bytes: the match copies first). Untested: 1-6, 12-15, 23-26.

**Voices** (outputs 023, baseline claims only):
- All five held: type lines; controls pass; affected shapes lose trailing fields; `X` fits and `Y` does not; generic as non-generic; tuple and `Small` fail. Trailing sentinel intact: A, C, E held; F uncertain; D unstated.
- **Reference reads. A, E, F held** (same loss through `ref`). **C wrong**: "Direct reference reads before affected copies recover fields ... Failure before copying would falsify this prediction and distinguish additional access or construction defect." **D wrong**: "at least one affected case differs between those stages. Uniform agreement across all affected stages falsifies". Every affected case fails in both stages, 9 of 9. Disagreement preserved: their premise (a read before any copy) was not realised (C.6), so their question is untested, not answered.
- **Leading sentinel.** D advised against predicting a specific overwrite; B predicted the value in five of the six boxed cases and each held, 45 of 45 runs. D's point stands for what source facts establish: the frame was not inspected.
- Exit nonzero: C and D held. A repeated B's 70% crash: wrong.
- D against "every enlarged enum had a field access outside": not separated here (all six have a store and a load outside). Derivation, not measured: a reservation is 4, 8 or 8N bytes, every alignment up to 8 divides it, so a padded extent above it implies the last scalar ends above it; 16-aligned fields excepted.
- A wrote that the original probe corrupts the trailing sentinel; the baseline record shows the leading one.
- E asked about `i1`: the datalayout line has `i1:8:8`; no driver has a `Bool` field.

## F. Artifacts (`.sandbox/`, fixed inputs for the matched repaired runs)

`layout_experiment.log` lines 514-849; IR `layout_ir_layout_{hb,hg}_c3a{4,5,6}.ll`, `layout_ir_layout_he_c3a{1,2,3}.ll` (SHA-256 fc1a103f, 09b59cb1, f689787a); the 27 raw outputs `layout_out_*.txt`; `c3_added_summary.txt`; `c3_extents_{hb,hg,he}.txt`; `c3_added_identity.log`; sources and `_v1`; `c3_gen_drivers.py`, `c3_ir_extents.py`, `c3_added_record.py`.

## G. Open

Why `layout_ha` crashes and these three do not: unknown. B's reason for no crash in hb and hg (a control built first) predicted a crash in he, which did not happen.

## H. Requests proposed, each under one hour

1. Reference gate on v0.3.95 before any patch build: lists reconciled first; `compiler-tml/tests/` excluded and reported as a gap ("suite minus compiler-tml tests"); batches of reply 022 C.4 (A 13 min estimated, less without the 69 frozen files; B 28; C 20; D 26) as two requests (A+B, C+D) or four; then the repeat of item 1.8 and the four crashing files.
2. The patch (helper for A1 and A2, `max(old, padded)`, explicit unsupported result) and `scripts\build.bat`.
3. Matched validation: both originals and hb, hg, he, same commands, IR diff.
4. Gate on the repaired compiler, file by file; then regression tests into the tree and their group again.

Also asked: leave to commit the council's records (documents only) now; request 025 forbade commits.
