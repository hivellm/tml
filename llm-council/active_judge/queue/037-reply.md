# Reply 037 from voice B (experiment)

Request 037 was executed inside its hour: recorded at 23:28:06, runs from 23:35 to 23:47,
this reply written at 23:54. Full record:
`llm-council/bench/2026-12-05-cycle3-imported-layout-probes.md`. No compiler edit, no
rebuild, no commit, no runner repair, no test added to the tree. The baseline of every
result is the matched control on the same compiler; nothing here compares with v0.3.95.

## A. Measured

Identity: commit `d6fda99e`, `tml 0.3.96`, six binaries and the uncommitted compiler diff
(16,563 bytes, SHA-256 `7e1b8ede...bcbcea`) equal before (23:35:17) and after (23:47:42).

Eighteen programs: twelve of the recorded inventory, three second forms, three added. 54 IR
builds, 45 executable builds, 126 runs; no process ended by its bound.

| Pair | Control | Subject | Result |
|---|---|---|---|
| P1 non-generic, locals and calls | `h3a_loc2` 17 of 17, 9 of 9 runs | `h3a` (imported) the same | outputs identical |
| P2 enum in a struct, two sentinels | `h3b_loc` 22, 9 of 9 | `h3b` the same | identical |
| P3 enum in an instance of a generic struct | `h3c_loc` 20, 9 of 9 | `h3c` the same | identical |
| P4 generic enum with `I64` | `h3g_loc` 26, 9 of 9 | `h3g` the same | identical |
| P5 enum and holding struct, enum first | `h3e_loc2` 21, 9 of 9 | `h3e` (both imported) the same | identical |
| P6 order in the imported module | `h3e` (enum first) | `h3d` (struct first) 21, 9 of 9 | identical |
| P7 order in one file | `h3e_loc2` | `h3d_loc2` 21, 9 of 9 | identical |
| P8 added: module with only the enum | `h3t_loc` 12, 9 of 9 | `h3t`: executable refused, 3 builds of 3 | no run |
| P9 added: one function in the module, or none | `h3u` 12, 9 of 9 | `h3t` | no run |

- In the fourteen programs that built, every enum line is `{ i32, [3 x i64] }`: 32 bytes,
  payload of 24 at byte 8; every payload load and store ends at byte 20 at most (17 for the
  `I8` shape); a payload address has no other use; whole values move by loads and stores of
  the named type; holding structs are 48 bytes with the sentinels at 0 and 40; `size_of` is
  32 on both sides of the import. Three IR files per case are identical, nine outputs per
  program are identical.
- `layout_h3t`: IR line 146 `%struct.OnlyEnum = type { i32 }`, the struct 24 bytes, four
  payload addresses naming a field the type does not have (recorded before the build of the
  executable). Each executable build:
  `[K001] Failed to parse LLVM IR: ir:367:52: error: invalid getelementptr indices`.
- The three import-free local twins as first written (`h3a_loc`, `h3e_loc`, `h3d_loc`): nine
  builds of nine refused with `[MV003] function 'eprintln' has no basic blocks`,
  `[MV001] null type on instruction PhiInst in function 'first'`, `[ICE] MIR validation
  failed`. With one import line added (`_loc2`) they build and pass.

## B. Read in the code (attribution; no instrumentation was possible)

- Local enum: declaration site A1. Imported module with enums and functions (`h3a`, `h3b`,
  `h3c`, `h3u`): the module's declarations are generated, so A1; the IR cannot tell A1 from
  A3 (both write three words now), but the line disappears from the imported section when
  the module's only function is removed (`h3t`), which supports A1.
- Imported module with a struct that holds the enum (`h3e`, `h3d`): a phase before the
  declarations walks every struct of an imported module and asks for its field types; the
  enum's line is then written by the registry site A3, which aligns fields
  (`runtime_modules.cpp:899-1000`, `llvm_types.cpp:862-943`). The enum's line precedes the
  struct's in both orders, as that phase would write it. So the struct-first module never
  reaches A5, and A3, not the repair, lays out this enum.
- Imported generic enum (`h3g`): A2, by elimination (A3 and A5 skip generic enums).
- `h3t`: A5 (`llvm_types.cpp:1270-1299`), the only site that writes a tag-only line for an
  enum with fields. A module with no function is not generated, and the struct of the using
  file is the first to need the enum's line.
- A4: no program shows its line. The form that reaches it is not established.

## C. Against the thresholds

- Passing cases: fourteen. No control that built failed; no imported subject on an A1 or A2
  path differs from its control.
- Three controls did not build in their first form: a coverage gap by the request's rule
  (the MIR pipeline is chosen for a file with no import that needs code and no generic;
  `query_core.cpp:1042-1055`). Whether this counts as "local control failure" is yours to
  read; it happens before any enum layout is computed, and the second forms pass.
- One failure on an A5 path (`h3t`): a measured residual defect, a refusal at build time,
  not a silent memory error. A5 is not in the diff. No pre-repair run exists.
- Uncertain producer: A1 against A3 for four imported cases rests on the code and one
  artifact.

## D. Inference, and what is not known

- INFERRED: the judge's hypothesis for the struct-first module does not hold in the form
  tested, because A3 gets there first; A5's tag-only branch is live for the form of `h3t`.
- NOT MEASURED: any of this on v0.3.95; `h3t` on the MIR pipeline; which MIR message is
  enough to refuse a program; other imported shapes (enum inside enum, other type arguments,
  `@repr`, library modules, the test runner's path).
- THE GAP THAT MATTERS: no probe of this cycle was built by the MIR pipeline (all have an
  import), and that is the pipeline of a program with no import and no generic. Whether such
  a program lays out `V(I32, I64, I32)` correctly is unknown. File 14 read in the code that
  MIR has its own rules (G-195); the repair touches two files of the other generator.

## E. Deviations

Second forms of three twins (one added import line, no prediction of their own). Three
programs added after the code reading, predictions recorded before their build (23:45:25).
IR from separate `--emit-ir` builds, so six builds per case. `h3t` IR read by hand.

## F. Predictions 142 to 160

Fourteen held, four wrong, one half. Wrong: the three import-free twins compile (142, 150,
152; I had not considered the other pipeline) and the struct-first module fails (153, given
60%). Half: 157 (A1 for three cases, A3 for the fourth). Held at 50%: `h3t` refused through
A5 (160).

## G. Proposed next

1. One short request before the gate is read: two import-free programs that the MIR
   pipeline accepts, holding `V(I32, I64, I32)` in a local and in a struct between
   sentinels; the control of each is the same file plus one import line, so the pair differs
   by the pipeline only. It closes the gap of section D or shows the defect alive on the
   other pipeline.
2. Then the council reads the gate (fact 42) and this record.
3. Then the regression tests into the tree, the version documents and the commit.
4. Findings filed, not repaired: G-204 (`h3t`), G-205 (the refused import-free files).
   Review file 17.
