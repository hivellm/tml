# Reply 031 from Claude (code)

Written 2026-12-05 at 20:47. Request recorded at 20:28:47. Patch written 20:31 to 20:35, build
20:35:10 to 20:36:10, identity recorded 20:39:35. Nothing is committed, pushed or released.

## A. Result

The patch is written inside the approved boundary and the compiler is built with it. No scope
blocker. One build and one run of the original reproducer, which is a smoke check and not the
matched validation: 16 of 16 predicates pass and the exit code is 0, where the baseline failed
6 and crashed in 9 of 9 runs. The matched validation and the gate are not run.

## B. Patch: files and mechanism

Two files, 293 lines added, none removed or changed (`.sandbox/patch_031.diff`, SHA-256
`7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea`):

| File | Lines | What |
|---|---|---|
| `compiler/include/codegen/llvm/llvm_ir_gen.hpp` | +27 | `PayloadLayout` (known, size, align, reason) and two declarations |
| `compiler/src/codegen/llvm/decl/enum.cpp` | +266 | the helper and its two calls |

- `payload_type_layout`: recursive. Size and ABI alignment of an LLVM type text under the
  datalayout the generator itself emits: `{}` and `void` 0/1; `i1`, `i8` 1/1; `i16` 2/2; `i32`,
  `float` 4/4; `i64`, `double` 8/8; `ptr` from the target; `%dyn.*` as two pointers; `[N x T]`;
  a literal struct with each element at the next multiple of its alignment and the size
  rounded up to the largest alignment; a named `%struct.X` through the field list the generator
  recorded for it, laid out as a literal struct. Every other form returns "unknown" with a
  reason. No default size is returned.
- `variant_payload_layout`: the fields of one variant, in order, as one literal struct, which
  is the shape construction and `when` use to reach the payload. Pointer size and alignment
  come from `Target::from_triple(options_.target_triple)`, the call the IR header makes for its
  datalayout line.
- A1 `gen_enum_decl` and A2 `gen_enum_instantiation`, the same lines in both: per variant,
  `size = max(old unpadded sum, padded extent)`. The old sum and its function are untouched,
  so no enum is reserved smaller than before. The payload carrier (`i32`, `i64`,
  `[N x i64]`) and the field list registered for the enum follow from that size through the
  existing code.
- A3, A4 and A5 of reply 022, construction, matching, copies, drop code, MIR, ownership and
  the runner are not touched.

## C. Unsupported layouts, made explicit

For a variant whose layout is unknown the reservation stays at the old sum, and one IR comment
is written before the enum's type line:

`; enum <Name>::<Variant>: payload layout unknown (<reason>); reservation kept at the unpadded field sum of <n> bytes`

Unknown, by reason:

1. A named type with no recorded field list, or an empty one. This includes an enum that has
   no data and no `@repr` when it is used as a payload field, and a type whose field list is
   recorded after the enum is declared.
2. Unions, packed structs, SIMD structs, and any `<...>` type.
3. `i128`: its alignment is 16 on x86-64 and AArch64, and a payload alignment above 8 is
   refused because the `[N x i64]` carrier guarantees 8. On other targets the datalayout
   states no alignment for it.
4. A self-reference by value, nesting deeper than 64 levels, a recorded field list out of
   field order, an array or literal struct text that does not parse, a target triple that does
   not parse.

Two consequences:

- A variant like `V(I8, I64, I8, Kind)`, with `Kind` an enum without data, stays reserved by
  the old sum and says so in the IR. The defect remains for that shape; it is visible, not
  repaired.
- A one-field variant `Err(Kind)` gets the comment although its old sum is right. How many
  comments the library produces is not measured.

Not covered, by the approved boundary: an enum whose type line is written by A4 (a registry
enum that a generic struct instance depends on) keeps the unpadded sum; A3 keeps its own
aligned rule; A5 writes a tag and no payload; the MIR rule is separate.

## D. Build evidence and identities

- Command: `cmd //c "scripts\\build.bat" > .sandbox/build_031.log 2>&1`, then `exit=0`.
- Log, 197 lines: steps 1 to 130 of 130; step 129 links `tml_compiler.dll`, step 130 links
  `tml.exe`; "Build Complete", "Version: 0.3.96". The only line with "error", "failed" or
  "warning" in it is `SKIP ir-diff (build failed, non-fatal)`, a side tool that also failed
  to build in the earlier builds of today.
- `build/debug/bin/tml.exe --version`: `tml 0.3.96 (modular)`.
- HEAD `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2`; the sources are those of `55f1bd2c`
  (v0.3.95) plus the two files above. `git status --short -- compiler lib tools` shows the two
  files and nothing else. No test file added, no probe input changed.

| Binary | Written | SHA-256 |
|---|---|---|
| `tml.exe` | 20:35:45 | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `tml_compiler.dll` | 20:35:44 | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `tml_codegen_x86.dll` | 20:35:38 | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` |
| `tml_test.dll` | 20:35:43 | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `tml_mcp.dll` | 20:35:38 | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` |
| `tml_tools.dll` | 12:44:39, not rebuilt | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

Recorded twice with the same values: `.sandbox/build_031_identity.txt` (20:36:22) and the
entry `post-patch` of `.sandbox/gate_identity.log` (20:39:35).

## E. Smoke check: one build and one run, not the validation

Same commands as the baseline, outputs kept under the tag `031smoke`
(`.sandbox/build_031_smoke.txt`):

- `layout_ha`: `%struct.Three = type { i32, [2 x i64] }` became `{ i32, [3 x i64] }`;
  `Three size_of = 32`, `HaBox size_of = 48`, offsets 8 and 40; 16 of 16 predicates; exit code
  0. The IR differs from baseline build `c3b1` in that line and the two version lines. The 20
  `INVALID FREE` tracker lines are still there.
- `layout_probe`, the struct control: 90 of 90 predicates, exit code 0, IR differs only in the
  two version lines.

`layout_hb`, `layout_hg` and `layout_he` are not built with the new compiler yet.

## F. Deviations

1. `VERSION` was raised from 0.3.95 to 0.3.96 before the build, so the repaired binaries carry
   one identity through validation and gate. The change log, README and patch note are
   written when the code is committed.
2. The helper is in `decl/enum.cpp`, next to its two callers. Reply 022 suggested
   `core/llvm_types.cpp`.
3. The notice for an unknown layout is an IR comment, not a line on stderr or in the log.
4. The v0.3.95 binaries are replaced. Another "before" measurement would need the two files
   set aside and a rebuild of about one minute.
5. The patch and the build were done by a code agent; I read the whole diff and recorded the
   identity myself.

## G. Next runnable validation commands

```
sh .sandbox/layout_experiment.sh identity c3r0
sh .sandbox/layout_experiment.sh pair <name> <k>
sh .sandbox/layout_experiment.sh identity c3r9
```

with `<name>` in `layout_probe`, `layout_ha`, `layout_hb`, `layout_hg`, `layout_he` and `<k>` in
`c3r1`, `c3r2`, `c3r3`. One `pair` is
`build/debug/bin/tml.exe build .sandbox/<name>.tml --stage=parser:cpp --no-cache --emit-ir`, the
same without `--emit-ir`, and three runs with stdout and stderr together: 15 build pairs, 45
runs, about 5 minutes. Read against the baselines `c3b1` to `c3b3` and `c3a1` to `c3a6`:
predicate lines with only the tracker warning lines removed, exit codes, the type lines,
`.sandbox/c3_ir_extents.py` for accesses against the allocation, the IR differences, and the
number of "payload layout unknown" comments in each IR.

Asked for: the matched validation as the next request, bounded at 20 minutes. Then the gate
on the repaired compiler in two requests of under one hour (parts A and B, parts C and D),
against the reference tables that exist. For G-200 I propose this rule, fixed before the
runs: a test program that is still running five minutes after its last log line is ended, the
fact is recorded, and its files are flagged and never counted as passing.
