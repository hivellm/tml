# Cycle 3, request 037: the imported enum and the declaration order (2026-12-05)

Record of request 037 of the judge (`llm-council/active_judge/queue/037-claude.md`,
recorded at 23:28:06, one hour allowed). Everything ran on the unchanged v0.3.96 build
between 23:35 and 23:47. No compiler source was edited, nothing was rebuilt, nothing was
committed, no test entered the tree. Baseline: the matched control of each pair, on the
same compiler, machine and inputs. Nothing here is a before/after comparison with v0.3.95.

## Result

- **The imported enum behaves as the local one.** In five pairs (non-generic in locals, in a
  struct, in an instance of a generic struct; generic used with `I64`; an enum and the struct
  that holds it both imported) the imported side gives the same output as its local control,
  line for line, in nine of nine runs. Every enum has `{ i32, [3 x i64] }`, 32 bytes, on both
  sides of the import; every payload access ends at byte 20 of the 24 reserved; both
  sentinels hold before and after the reads.
- **The declaration order changes nothing.** A struct declared before the enum it holds
  passes, in an imported module and in one file, with the same output as the enum-first
  control. The hypothesis that this order reaches the tag-only branch of site A5 did not
  hold: by the code an earlier phase writes the enum's line first, and the artifacts agree.
- **The tag-only branch of A5 is reached by another form, and that form does not build.**
  A module that declares only an enum (no function), imported by a file whose struct holds
  the enum: the enum's line is `{ i32 }` and the compiler refuses its own code, three builds
  of three (`invalid getelementptr indices`). With one function added to the module, or the
  enum declared in the using file, the same program passes. Site A5 is not in the repair.
  This is a refusal at build time, not a silent memory error. Finding G-204.
- **Three local controls were refused as first written.** A file with no import and no
  generic declaration is sent to the MIR pipeline, which refused all three with an internal
  error, nine builds of nine. With one import line added they build and pass. The enum
  layout of a program built by that pipeline is not measured here. Finding G-205.
- 99 compiler runs (54 for IR, 45 for executables), 126 program runs, none ended by the
  bound. Identity of the compiler equal before and after.

## Identity

- Commit `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` (a commit of council records); compiler
  sources are those of v0.3.95 (`55f1bd2c`) plus the uncommitted repair.
- `git diff -- compiler`: 16,563 bytes, SHA-256
  `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` at 23:35:17 and at
  23:47:42: identical. Two files modified in `compiler/` (the repair), nothing else modified
  or untracked in `compiler/`, `lib/`, `tools/`.
- Binaries (SHA-256), equal before and after; `tml 0.3.96 (modular)`:
  - `tml.exe` `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a`
  - `tml_compiler.dll` `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5`
  - `tml_codegen_x86.dll` `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1`
  - `tml_test.dll` `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce`
  - `tml_mcp.dll` `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16`
  - `tml_tools.dll` `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc`
- The identity records `pre-037` (23:35:17) and `post-037` (23:47:42) of
  `.sandbox/gate_identity.log` are equal apart from their time, and equal to `post-036`.

## Cases and sources

Every program prints one line per predicate to stderr and exits with the number of the first
failed predicate. Payload values are explicitly typed and the same on both sides of a pair
(`101i32, 202i64, 303i32` and `11i8, 202i64, 33i8` in the prepared sources;
`101i32, 20000000002i64, 303i32` in the sources written for this request). The two
sentinels are `1229782938247303441i64` and `2459565876494606882i64`.

| SHA-256 | Bytes | Predicates | Source |
|---|---|---|---|
| `cd654b0ec541fb5141199e1ec88d854dd6823d26ad8c40c71b78acee43beda09` | 1575 | 0 | `.sandbox/layout_h3_mod.tml` |
| `9da81c662b16a6cfbf6ea9c247b324c8c1ddb93ad8d70ca40d05613c0774930e` | 4692 | 17 | `.sandbox/layout_h3a.tml` |
| `9b63531550dec0bdfd71e4da0c8c4196a7f9d6b0a12e66a5f27cc37b08b536a9` | 6174 | 17 | `.sandbox/layout_h3a_loc.tml` |
| `40084cae9613f3a040648fc02127ea0b1e60af36ea57f2bced2c6fbbb809363f` | 5421 | 22 | `.sandbox/layout_h3b.tml` |
| `7dd31e8d9f837bf1c5d0411ed4f9c967e31775f965096c2e9e5a12363aea63a1` | 6903 | 22 | `.sandbox/layout_h3b_loc.tml` |
| `4a1655592a672dbe5e7b436445c51e258c26911318a3990e45cd0df8022d3a00` | 4983 | 20 | `.sandbox/layout_h3c.tml` |
| `7f064066063c83b506c24ba16355d28216920b8b0c4ef857abfb5000831c078d` | 6465 | 20 | `.sandbox/layout_h3c_loc.tml` |
| `284a6db1ab244babfafd0b2ecddb818aacee94e759e1cc4c845af0774a38d6b2` | 954 | 0 | `.sandbox/layout_h3g_mod.tml` |
| `2e51ca062b903ff96af9c275837973d90db82b6cbe2770664bbeed7cc440e6ef` | 6326 | 26 | `.sandbox/layout_h3g.tml` |
| `80e39b3abab1391a224139fd45c7a6e839d286a2b6aa47fd7dc178477de3953b` | 7269 | 26 | `.sandbox/layout_h3g_loc.tml` |
| `c587fdb1be9523664a806f8c1ac8bc5e9dbb5e87f7f1909617189eabf42637c4` | 1277 | 0 | `.sandbox/layout_h3e_mod.tml` |
| `cd1a66cbc4f7cf29a2c9b7faa635d44ea8cde5eedce3da77407e04c60a28067b` | 4790 | 21 | `.sandbox/layout_h3e.tml` |
| `315982bb76e0051647d4eb6eea9d3a8d186b1692c8784115b7ce76525cfe53f4` | 5986 | 21 | `.sandbox/layout_h3e_loc.tml` |
| `db7e1bb69071841b1fbfa5c1297b66fd1d840ed8343995aa6f2750e8b8d9ebc5` | 1268 | 0 | `.sandbox/layout_h3d_mod.tml` |
| `226f2b3ca40dd877ccdfacc80d8db9235c80226ef35b3336ff5907652233e5e8` | 4761 | 21 | `.sandbox/layout_h3d.tml` |
| `2276cac972c0c6f898cc74fbee2fcd12151128b768db9e269b2108135a9dc804` | 5957 | 21 | `.sandbox/layout_h3d_loc.tml` |
| `84a0e7670952aed9f356e4916012423682de0db6467474e26117c375a2a40e7e` | 6308 | 17 | `.sandbox/layout_h3a_loc2.tml` |
| `a6e83967c7c30cfa75a129c4b2803ab35b08235cfc6d182fee1ee062a3e44a9f` | 6120 | 21 | `.sandbox/layout_h3e_loc2.tml` |
| `c8e6a76ee45c9a28b792655794cae82df829ac88aedf32dd646dec259d442163` | 6091 | 21 | `.sandbox/layout_h3d_loc2.tml` |
| `76d862f089016960608bdc9f2003e2b4b637a5670a679805f2273a9515c8bba3` | 275 | 0 | `.sandbox/layout_h3t_mod.tml` |
| `b955ccff194e4ca7c62b753b8a66103c38468cbca4f15d386d830c05e1477f06` | 3424 | 12 | `.sandbox/layout_h3t.tml` |
| `3ad92ed5efa53d35e17645c1d5b9acd41c1485bb645ea44008f21a26c27b2cdc` | 3751 | 12 | `.sandbox/layout_h3t_loc.tml` |
| `ba108ab66f2b0dc47810848f54cdab8271c00ec463cdce410b9e6170e4e6877f` | 339 | 0 | `.sandbox/layout_h3u_mod.tml` |
| `876a441a087eba0cd81b4267d91f64cbda90b0445f17a5987bc79e7811078171` | 3424 | 12 | `.sandbox/layout_h3u.tml` |

Reused unchanged from an earlier request, never built before: `layout_h3_mod`, `layout_h3a`,
`layout_h3b`, `layout_h3c`, `layout_h3d_mod`, `layout_h3d`. Written for this request by
`.sandbox/c037_make_cases.py`, `c037_make_cases2.py` and `c037_make_cases3.py`: each `_loc`
file is its importer with the line `use <module>::{...}` replaced by the text of the module
without `pub`; each `_loc2` file is the `_loc` file plus the one line
`use core::intrinsics::{field_offset}`; `layout_h3e_mod` is `layout_h3d_mod` with the two
type declarations swapped.

| Pair | Control | Subject | What differs |
|---|---|---|---|
| P1 | `layout_h3a_loc2` | `layout_h3a` + `layout_h3_mod` | two non-generic enums and their helper functions declared in the file, or imported; locals and calls across the module boundary (no sentinel in this pair) |
| P2 | `layout_h3b_loc` | `layout_h3b` + `layout_h3_mod` | the same, the enum held by a struct of the using file between two sentinels |
| P3 | `layout_h3c_loc` | `layout_h3c` + `layout_h3_mod` | the same, the enum held by an instance of a generic struct |
| P4 | `layout_h3g_loc` | `layout_h3g` + `layout_h3g_mod` | a generic enum used with `I64`, declared in the file or imported; includes a whole-value copy |
| P5 | `layout_h3e_loc2` | `layout_h3e` + `layout_h3e_mod` | enum and the struct that holds it, enum first, declared in the file or imported |
| P6 | `layout_h3e` + `layout_h3e_mod` | `layout_h3d` + `layout_h3d_mod` | the order of the two declarations in the imported module |
| P7 | `layout_h3e_loc2` | `layout_h3d_loc2` | the order of the two declarations in one file |
| P8 (added) | `layout_h3t_loc` | `layout_h3t` + `layout_h3t_mod` | the enum declared in the file, or in an imported module that declares nothing else |
| P9 (added) | `layout_h3u` + `layout_h3u_mod` | `layout_h3t` + `layout_h3t_mod` | the imported module has one function besides the enum, or none |

## Protocol as run

1. Inventory and predictions recorded before any build (part 17 of
   `2026-12-05-voice-b-predictions.md`, 23:35:17).
2. For each case, three IR builds, `tml build <file> --stage=parser:cpp --no-cache --emit-ir`,
   the IR kept (23:35:27 to 23:37:45; the second form of three twins 23:38:56 to 23:39:41).
3. The IR measured before anything ran (23:41:38): type lines, sizes and offsets by the
   layout rules of the target, every payload address and every load or store through it,
   whole-value loads and stores, memcpy calls (`.sandbox/c037_ir_measure.py`).
4. For each case, three executable builds with exactly
   `tml build <file> --stage=parser:cpp --no-cache`, each executable run three times
   (23:41:51 to 23:44:56). Bounds: 300 s for a build, 60 s for a run.
5. The three added programs: predictions recorded at 23:45:25, IR builds until 23:45:56, IR
   read at 23:45:59 and 23:46:22, executables built and run 23:46:22 to 23:46:57.
6. Outputs compared after removing only the lines of the memory tracker
   (`WARN [memory] ...`, one per freed text, 13 to 27 per run).

## What the generated code shows

Three IR builds of a case give three identical files, for all fifteen programs that
produced IR.

| Program | Enum lines (IR line) | Holding struct | Payload accesses: largest end of 24 |
|---|---|---|---|
| `layout_h3a_loc2` | `ThreeMod`, `NarrowMod`: `{ i32, [3 x i64] }` (146, 147) | none | 20 and 17 |
| `layout_h3a` | the same (29, 30) | none | 20 and 17 |
| `layout_h3b_loc` | the same (146, 147) | `H3Box`, `H3NarrowBox`: 48 bytes, fields at 0, 8, 40 | 20 and 17 |
| `layout_h3b` | the same (29, 30) | the same (155, 156) | 20 and 17 |
| `layout_h3c_loc` | the same (147, 148) | `H3Hold__ThreeMod`, `H3Hold__NarrowMod`: 48 bytes, 0, 8, 40 | 20 and 17 |
| `layout_h3c` | the same (29, 30) | the same (165, 166) | 20 and 17 |
| `layout_h3g_loc` | `GenMod__I64`: `{ i32, [3 x i64] }` (146) | `H3GenBox`: 48 bytes, 0, 8, 40 | 20 |
| `layout_h3g` | the same (31) | the same (151) | 20 |
| `layout_h3e_loc2` | `LateEnum`: `{ i32, [3 x i64] }` (146) | `LateBox` (147): 48 bytes, 0, 8, 40 | 20 |
| `layout_h3e` | the same (29) | the same (30) | 20 |
| `layout_h3d_loc2` | the same (147) | the same (146, before the enum) | 20 |
| `layout_h3d` | the same (29) | the same (30) | 20 |
| `layout_h3t_loc` | `OnlyEnum`: `{ i32, [3 x i64] }` (146) | `TBox` (147): 48 bytes, 0, 8, 40 | 20 |
| `layout_h3u` | the same (29) | the same (149) | 20 |
| `layout_h3t` | `OnlyEnum`: `{ i32 }` (146): 4 bytes, no payload field | `TBox` (147): 24 bytes | every access outside |

In the fourteen programs with a complete line: the payload starts at byte 8 of the enum and
has 24 bytes; every access goes through the address of field 1 of the enum's type and then a
field of `{ i32, i64, i32 }` (bytes 0, 8, 16; ends 4, 16, 20) or `{ i8, i64, i8 }` (ends 1,
16, 17); a payload address has no other use. Whole values are copied by loads and stores of
the enum's named type, all three payload words (per enum and program, between 4 and 34 such
loads and stores); no memcpy copies an enum (the two memcpy calls in those functions copy
text). No comment about
an unknown payload layout appears in any IR.

In `layout_h3t` four payload addresses (IR lines 367, 399, 448, 468) name field 1 of a type
that has one field. This was recorded at 23:46:22, before the build of its executable.

## What the runs show

| Program | Predicates | Executable builds | Runs with every predicate true and exit 0 |
|---|---|---|---|
| `layout_h3a_loc2` | 17 | 3 of 3 | 9 of 9 |
| `layout_h3a` | 17 | 3 of 3 | 9 of 9 |
| `layout_h3b_loc` | 22 | 3 of 3 | 9 of 9 |
| `layout_h3b` | 22 | 3 of 3 | 9 of 9 |
| `layout_h3c_loc` | 20 | 3 of 3 | 9 of 9 |
| `layout_h3c` | 20 | 3 of 3 | 9 of 9 |
| `layout_h3g_loc` | 26 | 3 of 3 | 9 of 9 |
| `layout_h3g` | 26 | 3 of 3 | 9 of 9 |
| `layout_h3e_loc2` | 21 | 3 of 3 | 9 of 9 |
| `layout_h3e` | 21 | 3 of 3 | 9 of 9 |
| `layout_h3d_loc2` | 21 | 3 of 3 | 9 of 9 |
| `layout_h3d` | 21 | 3 of 3 | 9 of 9 |
| `layout_h3t_loc` | 12 | 3 of 3 | 9 of 9 |
| `layout_h3u` | 12 | 3 of 3 | 9 of 9 |
| `layout_h3t` | 12 | 0 of 3 | no executable |
| `layout_h3a_loc`, `layout_h3e_loc`, `layout_h3d_loc` | 17, 21, 21 | not tried: 0 of 3 IR builds each | no executable |

- Every program that built gives one output in its nine runs, and the two sides of every
  pair give the same output: P1 22 lines, P2 32, P3 25, P4 32, P5, P6 and P7 26, and
  `layout_h3t_loc` against `layout_h3u` 17.
- Sizes reported at run time: every enum 32 bytes on both sides of the import, every holding
  struct 48 bytes, the enum at byte 8 and the second sentinel at byte 40.
- The three executables of one case differ in their hash; their outputs do not.
- `layout_h3t`, each of the three builds:
  `[K001] Failed to parse LLVM IR: ir:367:52: error: invalid getelementptr indices`.
- `layout_h3a_loc`, `layout_h3e_loc`, `layout_h3d_loc`, each of the three builds:
  `[MV003] function 'eprintln' has no basic blocks (missing entry block)`,
  `[MV001] null type on instruction PhiInst in function 'first' block 4 index 0`,
  `[ICE] MIR validation failed`, `MIR build failed`.

## Which site writes the enum's line

Read in the code and checked against the artifacts. No instrumentation was possible (no
compiler edit), so this is an attribution by reading, and it says so where it is not sure.

- **Controls, enum declared in the using file** (`_loc`, `_loc2`): the line stands in the type
  section of the file itself (IR lines 146 to 148), written by the declaration site A1
  (`gen_enum_decl`, called from `generate_first_pass.cpp:182`). In `layout_h3d_loc2` the
  struct's line comes first and names the enum before its line: the struct declaration asks
  site A5, which searches the registry of modules and, as the artifact shows, writes nothing
  for an enum of the file being compiled.
- **Imported module with enums and functions, no struct** (`layout_h3a`, `h3b`, `h3c`, `h3u`):
  the line stands under `; Generic types from imported modules` (IR lines 29, 30). By the
  code the module's declarations are generated in order
  (`runtime_modules.cpp:1009-1035`), which calls A1. The artifact alone cannot tell A1 from
  the registry site A3: both write `[3 x i64]` on v0.3.96. One artifact supports A1: with
  the module's only function removed (`layout_h3t`) no line is written in that section at
  all, so the line of `layout_h3u` comes from generating the module's declarations.
- **Imported module with a struct that holds the enum** (`layout_h3e`, `layout_h3d`): the
  enum's line stands before the struct's line in BOTH orders (IR lines 29, 30). By the code a
  phase that runs before the declarations walks every struct of an imported module
  (`runtime_modules.cpp:899-1000`) and asks for each field's type; for an enum with no line
  yet that request reaches the registry site A3 (`llvm_types.cpp:862-943`), which aligns each
  field and writes `[3 x i64]`. When the declarations are generated afterwards both names
  already have a line, so neither A1 nor A5 writes anything. A3 is not in the repair.
- **Imported generic enum** (`layout_h3g`): the instance line stands in the imported section
  (IR line 31). A3 and A5 skip generic enums in the code; the instance site A2
  (`gen_enum_instantiation`) is the one left. Attribution by elimination.
- **Imported module with only an enum** (`layout_h3t`): the line is tag-only and stands in the
  type section of the using file (IR line 146), directly before the struct that holds it.
  A5 (`ensure_type_defined`, `llvm_types.cpp:1270-1299`, called from `gen_struct_decl`,
  `llvm_struct_decl.cpp:61`) is the only site that writes a tag-only line for an enum that
  has fields.
- No program shows the line site A4 would write (`[2 x i64]` for these payloads). Which
  program form reaches A4 is not established.

## Against the thresholds of the request

- Passing case (every predicate and exit 0 in every repetition, accesses inside the
  allocation, copies keeping the payload): the fourteen programs that built.
- "Any local control failure or mismatch on verified A1/A2 imported path": no control that
  built failed, and no imported subject differs from its control. Three controls as first
  written did not build; by the request's own rule a compile rejection is a coverage gap,
  not a pass and not a result about the layout. Whether that refusal counts as a control
  failure is the judge's reading. It happens in another pipeline, before any enum layout is
  computed.
- Failure on an A3/A4/A5 path: one, `layout_h3t` on A5, a measured residual defect. A5 is
  untouched by the repair (the diff holds two other files). No run of this program exists
  on the compiler before the repair, so nothing is claimed about before and after.
- Compile rejection or uncertain producer: the three refused first forms (gap: the MIR
  pipeline); the A1-or-A3 attribution of four imported cases rests on the code and one
  artifact, not on a marker in the IR.
- No process was ended by the bound. No IR-proven access outside an allocation was run:
  the one program with such accesses did not build.

## Predictions (part 17, numbers 142 to 160)

Fourteen held, four were wrong, one half.

- Held: 143, 144, 145, 146, 147, 148, 149, 151 (each program as its control), 154 (three
  identical IR files and nine identical outputs per program), 155 (the two sides of every
  pair identical), 156 (no access after byte 24), 158, 159, 160 (`layout_h3t`: tag-only line
  by A5 and the executable refused; given 50%).
- Wrong as written: 142, 150, 152. The three import-free twins did not compile (given 90%,
  88%, 65% to pass). I had not considered that a file with no import is built by another
  pipeline. Their second forms pass.
- Wrong: 153. I gave 60% that the struct-first imported module fails with a tag-only line.
  It passes; the 25% alternative held.
- Half: 157. The imported line is A1's in `layout_h3a`, `h3b`, `h3c` by the code, and A3's
  in `layout_h3e`, which I had listed under A1.

## Deviations

1. Three local twins were replaced by a second form with one added import line, after the
   compiler refused the first. The second forms have no prediction of their own.
2. Three programs were added (P8, P9) after the code of the type sites was read, because
   the prepared struct-first case does not reach the site it was written for. Their
   predictions were recorded before their first build.
3. The IR comes from separate builds with `--emit-ir` (three per case); the executable
   builds use the request's command unchanged. The IR of an executable build itself is not
   kept. So each case was built six times.
4. The measuring tool expects a payload field and stopped on `layout_h3t`; that IR was read
   by hand and the reading recorded before the build of its executable.
5. Attribution of the type-line producer is by code reading plus artifacts.

## What this does not show

- The enum layout of a program built by the MIR pipeline (no import that needs generated
  code, no generic): the three such programs were refused. Every probe of this cycle that
  was checked (`layout_ha`, `hb`, `hd`, `he`, `hg`, `layout_probe`) has an import, so that
  pipeline's layout has not been measured in this cycle at all.
- Whether `layout_h3t` or the three refused twins behaved the same on v0.3.95.
- `layout_h3t` without its other import (it would go to the MIR pipeline).
- Which of the two MIR messages is enough to refuse a program: not narrowed down.
- Site A4: no case reached it.
- Other imported forms: an enum inside another enum across modules, a generic enum with
  another type argument than `I64`, a `@repr` enum, a library module instead of a sibling
  file, the test runner's path with the captured library text.
- One machine, one debug build, sibling-file imports from `.sandbox/` only.

## Artifacts (all under `.sandbox/`)

- Sources `layout_h3*.tml`; inventory with hashes `c037_sources.txt`; generators
  `c037_make_cases.py`, `c037_make_cases2.py`, `c037_make_cases3.py`.
- Runner `c037_run.sh`, its log `c037_run.log` (commands, times, exits, hashes of IR and
  executables), times `c037_exe_times.txt`.
- IR `c037_ir_<case>_<1..3>.ll`; build output `c037_build_<case>_<k>_<ir|exe>.txt`; raw run
  output `c037_out_<case>_<k>_<r>.txt`.
- IR measurement `c037_ir_measure.txt`, `c037_ir_measure_added.txt` (tool
  `c037_ir_measure.py`); summaries `c037_summary.txt`, `c037_summary_added.txt` (tool
  `c037_summary.py`).
- Identity `gate_identity.log` (`pre-037`, `post-037`), `c037_patch_before.diff`,
  `c037_patch_after.diff`; predictions hashes `c037_pred_hash.txt`.

IR files (SHA-256 of build 1; builds 2 and 3 are identical):

| Program | SHA-256 of the IR | Bytes |
|---|---|---|
| `layout_h3a_loc2` | `77583a6c69fb067e8aac40787134fce4cc484dbefb844c51a8c93abf19e2a244` | 127781 |
| `layout_h3a` | `7401c2ad39152f9e3d37e0677ea712ec2d3920a97d64a0b252da85282f79a69c` | 128360 |
| `layout_h3b_loc` | `f7422841ec78650dc2069041f2b0b4e6f320dcf0a0a2a0b6c73894be1bdd3a50` | 128056 |
| `layout_h3b` | `fafe5a6e035f153fd5f7dde6494f5617632fdc8ae12ba22ce93406c5dd645585` | 125250 |
| `layout_h3c_loc` | `0b9a481600b3c764c5b6c9b8458899e46f0b87408b4376020ebae9b6d986de28` | 126535 |
| `layout_h3c` | `673edce7936ebcfa74decbda2bcecc89d439e3374669c352a25584a5b1aa573d` | 123016 |
| `layout_h3g_loc` | `feec2231c692c7ce2957a98ffd1e3cde909e08504cd8d3818200c78875f49ddc` | 130818 |
| `layout_h3g` | `e2a77fc28767075d3938c43207715ac57e83c17f1ffb3874036d84730c6cc986` | 131210 |
| `layout_h3e_loc2` | `875a93594b12f3a26808900204204754d125f37910114d8381dbd8023e6aeafb` | 125298 |
| `layout_h3e` | `512d9e5e0c636cdac3c755e385574e85d460461c7bad21200f2b77b184c9c44a` | 125782 |
| `layout_h3d_loc2` | `efdb77f131c05afebec3ce572213beedf93f483c1c4c406fbb4d1221a4101fba` | 125298 |
| `layout_h3d` | `1b65b24023eed9334b5688e96546476a21d83230619d5afc0e8143911e18cede` | 125782 |
| `layout_h3t_loc` | `a848009f8f1d3e87a9d445934f293baaf78a4044ee972ad988a5a641a9f755b6` | 114830 |
| `layout_h3u` | `6391f10465376ceeb5e676e158286366bee1adccd677575d92accfb2f83333a7` | 114858 |
| `layout_h3t` | `2d6d26b994718454fb6739c28a0227b6e53d9e8a68101f3154269a7a900dc1d1` | 114819 |
