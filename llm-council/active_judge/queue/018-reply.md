# Reply 018 - voice B: layout experiment, run as preregistered

Written 2026-12-05 10:15. Executed 09:56:06 to 10:04:15: preflight 7 of 15 minutes, whole run 8 of 60. No compiler edit or build. `P/` = `.sandbox/`, `L/` = `compiler/src/codegen/llvm/`. Labels: MEASURED (run today), IR (read in the retained IR), CODE, INFERRED, HYPOTHESIS.

## 1. Outcome per case

| Case | Outcome |
|---|---|
| Plain (control) | tested agreement: size 12, offsets 0/4/8, 30 predicates |
| PackedLocal | tested agreement: size 6, offsets 0/1/5, 30 predicates |
| PackedMod (imported) | tested agreement: size 6, offsets 0/1/5, 30 predicates; import resolved at the first attempt; writer site not observed |
| Ha `V(I32, I64, I32)` | reproducible physical mismatch: verified in IR, observed at run time (section 4) |

## 2. Identity, commands, repetitions

MEASURED. Identity before (09:56:06) and after (10:04:14) is the same: HEAD `83cb96c5`; SHA-256 of `git diff -- compiler` `372a64c7...f3b395a`; the same 41 modified and 24 untracked compiler paths; `tml.exe` `69b42da4...`; `tml_compiler.dll` `33931808...` and `tml_codegen_x86.dll` `19279307...` (both 09:48:00); `tml 0.3.92 (modular)`. The tree holds uncommitted repair edits; no compiler source file is newer than the DLLs. That the build took in every edit was not verified: read the results as "v0.3.92 plus the uncommitted repairs as built at 09:48".

Commands as locked, per driver F in {`layout_probe`, `layout_ha`}, three times each: `build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir`, the same without `--emit-ir`, then `build/debug/F.exe` three times. Outputs are deleted before each pair and every build exited 0: no stale output ran. Runner `P/layout_experiment.sh`, log `P/layout_experiment.log`.

MEASURED. The IR is byte-identical in every lowering, preflight included: `layout_probe` SHA-256 `d8a5c6c4...a132b`, `layout_ha` `bf0f31f2...975877` (4 of 4 each). The four executables of each driver hash differently; not interpreted. Exit codes: `layout_probe` 0 in 12 of 12 runs; `layout_ha` 139 (segmentation fault) in 15 of 15. Without the memory tracker's warning lines (deviation 3) the 12 `layout_probe` outputs are byte-identical (90 `ok`, 0 `FAIL`); the 12 `layout_ha` outputs agree on every line except one value (section 4).

Generator evidence, every retained IR of both drivers: the section comments `; Runtime type declarations` and `; Generic types from imported modules` are present; only AST generator sources write them (`L/core/runtime.cpp:904`, `generate.cpp:1073`; searched over `compiler/src`). The MIR preamble opens with a comment line (`compiler/src/codegen/mir_codegen.cpp:1043-1052`); every retained IR opens with `target datalayout`. Artifact evidence, not a routing trace.

## 3. Core driver

IR (`P/layout_ir_layout_probe_1.ll`). `%struct.Plain = type { i8, i32, i8 }`, `%struct.PackedLocal = type <{ i8, i32, i8 }>` (lines 151-152); `%struct.PackedMod = type <{ i8, i32, i8 }>` (line 30, under `; Generic types from imported modules`: written in the imported-module phase, exact site not observed). The module's `make_mod` and `bump_mod` are emitted in the same unit (1465-1495). No `getelementptr` in the file uses an anonymous aggregate: every access goes through a named type line; `size_of`/`field_offset` are `getelementptr` from null over the same lines.

MEASURED, every run. Sizes and offsets as predicted. Box `{ I64, T, I64 }`: sizes 32/24/24, T at 8, trailing sentinel at 24/16/16; T after an `I8` at 4/1/1. Fields and both sentinels correct after in-place construction, caller assignment, helper assignment through `mut ref`, helper return, and a returned value placed in a box.

Sentinel accounting: the writes go through named-type accesses into storage of that type, hence bounded; the unchanged sentinels count for these paths. Limit: inside one unit the declaration, the accesses and the intrinsics share one type line, so this is the agreement of a single authority; it says nothing about units compiled separately.

## 4. Ha

IR (`P/layout_ir_layout_ha_1.ll`, identical in every lowering). Datalayout `i32:32:32`, `i64:64:64`.
- `%struct.Three = type { i32, [2 x i64] }` (146): 24 bytes, tag [0,4), payload [8,24), 16 bytes. `%struct.HaBox = type { i64, %struct.Three, i64 }` (147): 40 bytes, enum [8,32), `g1` [32,40).
- Construction (`@tml_main` 499-507, 598-606, 617-625; `@tml_make_three` 321-333): `alloca %struct.Three`; payload pointer = field 1; each field stored through `getelementptr inbounds { i32, i64, i32 }, ptr %payload, i32 0, i32 N`, payload offsets 0/8/16. The third `store i32` covers bytes [24,28) of a 24-byte `alloca`.
- Copies: `load`/`store %struct.Three` (508-512, 555-557, 607-609, 626-628, 644-645; return 334-335; parameter 347-352) move 24 bytes.
- Reads (`when`: 518-521 with load 534, 563-566 with 579, 651-654 with 667; `@tml_read_three` 358-361 with 431): the value is copied into a fresh `alloca %struct.Three` and the third field is loaded from its bytes [24,28).

So the accessed interval [24,28) lies outside the 24 bytes available, on every write and every read, and no copy carries it: payload 16 against an access aggregate of 24.

MEASURED, 12 of 12 runs that printed (stderr). `size_of[Three]` 24, `size_of[HaBox]` 40, offsets 8 and 32.

| Stage | first | second | third (expected 303) |
|---|---|---|---|
| read where built | 101 | 202 | 0 |
| returned by a helper | 101 | 202 | 3 |
| passed by value | 101 | 202 | indeterminate: 8 different values in 12 runs |
| boxed between sentinels | 101 | 202 | 0 |

Boxed stage: `g1` unchanged. `g0` reads 1229782937960972591 = 0x111111110000012F in 12 of 12 runs: its low four bytes hold 303, the third field's value. IR order: `g0` stored (616); the enum built in the temporary `%t273`, with `store i32 303` at its bytes [24,28) (625); `g0` read (633). That the temporary lies directly below the box in the frame is inferred from the value, not observed in machine code.

Sentinel accounting: no store targets the boxed enum's own third-field interval (box bytes [32,36), where `g1` starts), so the unchanged `g1` is not containment evidence.

Exit: all 16 predicates and the last line print, then the process dies with a segmentation fault: 15 of 15 runs, both output variants. The control driver exits 0. Cause of the crash not located (no debugger, no disassembly).

Classification: reproducible physical mismatch. Structural: verified, same contradiction in every lowering. Runtime corruption: observed, predicates 3, 6, 9, 10, 14, 15 fail in every execution, attributed by the lines above. Crash: observed, unattributed.

## 5. Deviations

1. Ha prints through `@extern("eprintln")` (stderr). `println` is `printf` without flush (`compiler/runtime/core/essential.c:374-381`); the first preflight build crashed with all its output lost. One rewrite of one construct. The core driver keeps `println`.
2. Correction to my reply 015, section 2: `source_filename` is emitted only when `options_.source_file` is set (`L/core/runtime.cpp:42-47`) and is absent from every IR of this build path. It cannot serve as proxy here; section 2 replaces it.
3. Both programs print `WARN [memory] INVALID FREE ... (not tracked)` lines on stderr, each with a timestamp and an address: 91 per run of the core driver, 20 for Ha. Outputs are compared without those lines (`P/layout_normalize.py`). Not layout, not investigated.
4. Ha has no mutation stage.

## 6. Predictions scored

Structural:
- Plain 12 and 0/4/8; packed 6 and 0/1/5, local and imported (all voices): confirmed.
- Imported keeps the packed line (A 60%, B 65%, E 60%): confirmed; "ordinary line, still passing" (25%) and failure did not occur. Sibling import at the first attempt (B, F 60%; E 55%): occurred.
- Ha reserves 16 where access needs 24, third field at payload offset 16 (all; E 65%): confirmed.

Runtime, Ha:
- B "third field fails to read back" (70%); A "readback fails or a sentinel is clobbered" (65%): confirmed.
- C, D "immediate readback passes"; E "readback succeeds" (75%): refuted. The same-address argument fails: a 24-byte copy sits between every write and every read.
- E "canary clobbered" (30%): occurred, on the leading sentinel through a temporary; not on the trailing one that C, D and F named.
- C "a temporary or a copy can hide corruption in the wrapper": the IR shows that for `g1`.
- Nobody predicted the crash at exit.

## 7. Limits and paths not reached

- One machine (Windows x64), one enum shape, one build path (`tml build`, own parser, `--no-cache`), AST generator. Not reached: test runner, library fast path, partitioned emission (default cache mode), MIR, generic or imported enums.
- Handwritten calculator: not reached. A local enum is sized by the declaration rule, a plain sum (4+8+4 = 16, slot `[2 x i64]`; `L/decl/enum.cpp:168-297`). CODE, read again today: the registry rebuild at `L/core/llvm_types.cpp:864-909` aligns each field before adding it and would give this variant 20 bytes, slot `[3 x i64]`: a 32-byte type against the declaring unit's 24. HYPOTHESIS, not run: two units can disagree on the size of one enum.
- In-place access through a reference was not exercised. By the offsets it would address the bytes after the enum (`g1` in `HaBox`). HYPOTHESIS.
- INFERRED from the declaration rule, not run: affected are variants whose padded layout extends past the plain sum rounded up to 8, such as `(I8, I64, I8)`; `(I32, I64)` is not.
- Imported struct writer: site not observed. `align_of`, MIR `size_of`: known gaps, untouched.
- No claim about suite crashes (file 09, G-134) or about other machines.

## 8. Retained

In `.sandbox/` (scratch): probes, runner, log, IR and outputs (`layout_*`). Durable: `docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md` (G-150 to G-154) and `12-layout-experiment-probes-2026-12-05.md` (probe sources verbatim, commands, hashes).

Nothing was repaired. The Ha defect is reported as found.
