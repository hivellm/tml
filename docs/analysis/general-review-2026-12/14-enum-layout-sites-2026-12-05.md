# 14 — Enum layout: every site that decides it, read before the repair

**Question this file answers:** file 11 measured one disagreement between the
bytes an enum reserves and the bytes its fields use (G-151). Before that is
repaired: which places in the compiler decide how many bytes an enum has,
which decide where a field is, what else in a generated program depends on
that size, and how can the whole test suite serve as a gate when one run of it
is longer than the council allows for one experiment?

**Short answer.** The measured defect is one case of a wider pattern. Five
places in the AST generator can write the type of an enum, by four different
rules, and the first one to run in a unit decides. Three of them add the sizes
of a variant's fields with no alignment, which is the measured defect. Four of
them count a tuple held in a variant without its padding. The fifth writes a
tag and no payload at all. The places that store and load fields ask none of
them: construction lays the fields out by the types of the argument values,
matching by the declared types, the drop code by a table of its own. In the
program of file 11 nothing but the type line carries the enum's size, so a
repair of the reservation changes one line of that program's IR. The full
suite can be run in parts that build the same test programs as one run does.

**How this was done.** A reading requested by the council judge before any
change (`llm-council/active_judge/queue/022-claude.md`; the reply is
`022-reply.md` in the same folder). Done on 2026-12-05 from 16:32 to 17:20 on
the sources of v0.3.95 (`55f1bd2c`, nothing uncommitted under `compiler/`).
**Nothing was compiled or run for this file.** Labels: **CODE** (read in
source by the author of this file), **IR** (read in the IR that v0.3.95
emitted for the enum probe of file 12 during the baseline of Cycle 3: SHA-256
`e49c998c...e2e3`, record `llm-council/bench/2026-12-05-cycle3-baseline.md`),
**MEASURED** (counted on this date: in the log of the second full run of
the suite, 12:55 to 14:13, or in the folder tree), **REPORTED** (found by a search agent; the author
did not read those lines), **INFERRED**, **HYPOTHESIS** (nobody ran it).

Paths below are under `compiler/src/codegen/` unless they start with
`compiler/`.

---

## G-190 — Five sites write an enum's type line, by four rules, and the first to run in a unit decides

**Evidence.** CODE. Each site registers the enum's name in `struct_types_`,
and each is skipped when the name is already there, so a unit holds one type
line per enum.

| | Site | Reached for | Bytes of one variant |
|---|---|---|---|
| A1 | `gen_enum_decl`, `llvm/decl/enum.cpp:163-332` | a non-generic enum declared in a file the unit compiles | field sizes added, no alignment (lines 260-261 and 267) |
| A2 | `gen_enum_instantiation`, `llvm/decl/enum.cpp:350-627` | an instance of a generic enum | the same (lines 568 and 575) |
| A3 | `try_emit_enum` inside `llvm_type_from_semantic`, `llvm/core/llvm_types.cpp:866-943` | a named type not yet defined that is a non-generic enum of a module in the registry, met while a type is lowered | each field aligned, then added: to 4 for `i32` and `float`, to 1 for `i1`, to 8 for everything else (881-885) |
| A4 | `find_and_emit` in the instantiation of a generic struct, `llvm/decl/llvm_struct_decl.cpp:186-236` | a field of the struct whose type is a registry enum not yet defined | field sizes added, no alignment (line 200) |
| A5 | `ensure_type_defined`, `llvm/core/llvm_types.cpp:1270-1299` | a field of a struct or union being declared (`gen_struct_decl`, `llvm_struct_decl.cpp:61`; `gen_union_decl`, `:785`) whose type is a non-generic enum of a registry module, not yet defined | not computed: the line is `{ tag }` (1277-1285) |

- CODE: A1 to A4 take the largest variant and choose the payload's carrier
  the same way: none for 0 bytes, `i32` up to 4, `i64` up to 8, otherwise
  `[N x i64]` with the bytes rounded up to 8 (A1 279-297, A2 584-601, A3
  897-907, A4 212-222). The payload therefore starts at byte 4 of the value
  with an `i32` carrier and at byte 8 with the other two.
- What each rule gives:

  | Variant | LLVM layout of the fields | A1, A2, A4 | A3 |
  |---|---|---|---|
  | `(I32, I64, I32)` | offsets 0, 8, 16; 24 bytes | 16, `[2 x i64]` | 20, `[3 x i64]` |
  | `(I8, I64, I8)` | offsets 0, 8, 16; 24 bytes | 10, `[2 x i64]` | 17, `[3 x i64]` |
  | `(I8, I64, I16, I32)` | offsets 0, 8, 16, 20; 24 bytes | 15, `[2 x i64]` | 24, `[3 x i64]` |
  | `(I8, I16, I8)` | offsets 0, 2, 4; 6 bytes | 4, `i32` | 17, `[3 x i64]` |
  | `(I32, I64)` | offsets 0, 8; 16 bytes | 12, `[2 x i64]` | 16, `[2 x i64]` |
  | one field, the tuple `(I32, I64, I32)` | 24 bytes | 16, `[2 x i64]` | 16, `[2 x i64]` |

- INFERRED from the value in the IR: in the program of file 11 the line
  `%struct.Three = type { i32, [2 x i64] }` (IR line 146) is A1's. The enum
  is declared in the unit and is not generic, and 16 bytes is A1's result;
  A3 would have written `[3 x i64]`.
- **End of the field data against the padded extent.** A3 stops at the end of
  the last field and adds no tail padding: 20 for `(I32, I64, I32)`, where
  LLVM's `{ i32, i64, i32 }` occupies 24. The two numbers reserve the same
  bytes, because the carrier rounds up to 8 anyway. That holds for every
  variant whose fields need an alignment of 8 or less. What separates the
  rules is the padding between fields, which A1, A2 and A4 leave out.
- CODE: A3 aligns `i8` and `i16` fields to 8. It reserves more than the
  layout needs for narrow fields, and for `(I8, I16, I8)` it gives a 32-byte
  type where the declaring unit gives 8 bytes.
- CODE: A5 never reads the variants. The comment calls the case a "simple
  enum".

**Impact.** The defect of G-151 is A1's rule, and A2 and A4 hold copies of
that rule. Which site writes the line of an enum that comes from another
module depends on what the unit meets first; no run has shown it (H3, H10).

**Confidence.** High for the reading of each site. Not run.

---

## G-191 — No function in the generator can give the layout of a type; three approximate sizes

**Evidence.**
- CODE: sizes come from three hand-written functions over the text of an LLVM
  type: the lambda `calc_type_size` of A1 (`llvm/decl/enum.cpp:168-252`), a
  second lambda of the same name in A2 (442-559), and
  `LLVMIRGen::compute_llvm_type_byte_size` (`llvm/core/llvm_types.cpp:1070-1169`),
  which A3 and A4 call. None returns an alignment.
- CODE: they disagree. `i1` is 4 bytes in the two lambdas and 1 in the third.
  A literal struct `{ a, b }` is the sum of its elements in all three, with
  no padding; the lambdas split it on `", "` with no regard for nesting, the
  third tracks nesting. A1's lambda does not know `%dyn.`; only A2's knows
  nested generic enums. A named struct is padded in all three, with every
  field aligned to 8 unless it is `i1` or `i32` (the third function adds
  `float`), so `i8` and `i16` fields count as if they were aligned to 8.
- CODE: in `compute_llvm_type_byte_size` the branch for an enum known only by
  its emitted type line is empty (1157-1163) and falls through to 8 bytes. A4
  registers no field list for an enum with a payload, so an enum it wrote is
  8 bytes for this function, whatever it reserves (H11).
- CODE: that function has three more callers, which choose between `i32` and
  `i64` slots by its result (`llvm/builtins/intrinsics_extended.cpp:343` and
  `:463`, `llvm/expr/method_primitive_ext.cpp:38`).
- CODE: `compiler/src/codegen/llvm/` has no use of the LLVM C++ API: no
  `llvm::`, no LLVM header, no `DataLayout`. The generator writes text; LLVM
  reads it later, inside the backend plugin. The `target datalayout` line is
  itself text from `target->to_data_layout()` (`llvm/core/runtime.cpp:52`).
- IR: that line gives `i8` 1, `i16` 2, `i32` 4, `i64` and pointers 8, and
  `i128` an alignment of 16. With carriers of `i32` and `i64` the payload is
  aligned to 4 or 8, so a field that needs 16 is not given its alignment.
  This is older than the defect and a repair of the reservation does not
  change it.

**Impact.** A repair cannot ask LLVM for the layout where the type line is
written. It has to compute size and alignment from the type text, by the
alignments the unit announces in its own first line.

**Confidence.** High. The search for LLVM API uses was a search of the whole
folder.

---

## G-192 — Field access takes the payload's shape from three other sources

**Evidence.** CODE.
- Construction, `llvm/expr/call_enum.cpp`, the same code four times. A
  variant with two or more arguments builds the literal struct from the LLVM
  type of each argument's value, `arg_types.push_back(last_expr_type_)`, and
  stores every field through it, with no conversion to the declared field
  type (254-292; the same line at 382, 720 and 845). A variant with one
  argument stores the value as it is, widened with `sext` when the declared
  field is a wider integer, never narrowed (222-247; the same comment at 347,
  685 and 810).
- Matching, `llvm/control/when.cpp:886-970`: the literal struct is built from
  the declared field types of the variant (`env_.lookup_enum`, then
  `llvm_type_from_semantic(field_types[i], true)`, line 935); a field whose
  type is not found is `i64` (939).
- Drop code, `ensure_enum_drop_function`, `llvm/core/drop.cpp:1023` onwards:
  field types come from `llvm_type_for_drop` (933-978), where every type the
  table does not name becomes `ptr`, and the fields are reached through a
  literal tuple built from that table (1175-1195).

So the bytes reserved follow the declared sizes added up; the bytes written
follow the layout of the argument values; the bytes read by `when` follow the
layout of the declared types; the bytes read at drop follow a third mapping.
In the program of file 11 the second and third agree with each other, because
every argument is a literal with the declared type.

**Impact.** The measured defect is between the first and the other three. A
disagreement among the other three would be a different defect (H6, H9); no
run shows one.

**Confidence.** High for the reading. Whether the type checker lets an
argument of another width reach these lines was not checked.

---

## G-193 — The result of a `when` is kept in 32 bytes whatever its type

**Evidence.**
- CODE: `llvm/control/when.cpp:429` emits `alloca [4 x i64]` for the result
  of every `when`; the value of an arm is stored into it with its real type
  (1390) and loaded back with the result type (1499). The comment says the
  slot is "treated as an opaque ptr".
- CODE: it is the only `alloca` of a fixed number of bytes in
  `compiler/src/codegen/llvm/` (a search of the folder).
- IR: the enum probe holds four such slots (lines 341, 473, 475 and 480);
  each receives and gives back an `i32`.

**Impact.** HYPOTHESIS H8: a `when` whose arms give a value larger than 32
bytes writes past this slot, today, for any type. After a repair
`(I32, I64, I32)` is exactly 32 bytes; an enum with a 32-byte payload would
be 40.

**Confidence.** High for the reading, none for the effect: not run.

---

## G-194 — In the measured program only the type line carries the enum's size

**Evidence.** IR, the enum probe as built by v0.3.95.
- `%struct.Three` and `%struct.HaBox` appear in 2 type lines, 13 `alloca`, 28
  `getelementptr`, 9 `load`, 9 `store`, 2 function signatures, 2 calls and 1
  `ret`. Every one names the type; none states a number of bytes.
- `size_of[Three]()` and `field_offset[HaBox](2)` are computed from the type
  by a `getelementptr` on a null pointer and a `ptrtoint` (lines 487-498).
- The unit has 100 calls to `llvm.memcpy`. Those inside the probe's own
  functions copy text: the length is the run-time length of a string or the
  length of a string constant. The one copy of exactly 24 bytes (line 705) is
  the constant `"first failed predicate: "`.
- The fields themselves are reached by 24 more `getelementptr` lines, on
  the literal `{ i32, i64, i32 }` (G-151).
- The unit was written by the AST generator. It holds the section comments
  `; Generic types from imported modules`, `; Runtime type declarations`,
  `; Pure TML functions from imported modules` and
  `; Lazy library definitions (only functions actually used)`. CODE: their
  only sources are `llvm/core/generate.cpp:1333`, `llvm/core/runtime.cpp:904`,
  `llvm/core/runtime_modules.cpp:722` with `llvm/core/runtime_modules_tml.cpp:542`,
  and `llvm/core/runtime_modules_library.cpp:517`; `mir_codegen.cpp` writes
  none of them.

**Impact.** If the reservation alone is repaired, the IR of this program
changes in one line, `%struct.Three = type { i32, [3 x i64] }`, plus the two
version lines if the version changes. Sizes and offsets follow at run time:
`Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40. Any other
changed line would need an explanation.

**Confidence.** High for this program. A program that copies an enum with an
intrinsic is different: REPORTED, `copy`, `copy_nonoverlapping` and
`write_bytes` with an enum type use an element size of 1
(`llvm/builtins/intrinsics.cpp:1379-1500`).

---

## G-195 — The MIR generator sizes and fills an enum by rules of its own

**Evidence.**
- CODE: `MirCodegen::emit_enum_def`, `mir_codegen.cpp:1736-1782`: the type is
  `{ i32, [N x i8] }`, N the unpadded sum of the field sizes, at least 8.
- REPORTED: `EnumInitInst` writes the fields at byte offsets added up by hand
  with no alignment (`mir/instructions.cpp:337-422`), while reads use
  `extractvalue` or a `getelementptr` on a struct. Generic enums are sized
  from the type arguments (`mir/mir_types.cpp:298-316`); an imported enum is
  `{ i32 }`.
- File 07, G-110: at least 1,997 of 2,007 test files take the AST generator.

**Impact.** Outside a repair of the AST generator. Recorded so that nobody
reads "enums are repaired" as covering both generators.

**Confidence.** High for the first line, low for the reported ones.

---

## G-196 — Reported by the search, not read again

REPORTED, each to be read before anything rests on it.
- A tuple pattern inside a payload takes `"{ i64, i64 }"` when the type is
  not found (`llvm/control/when.cpp:779-885`).
- `if let` and `let ... else` read the payload as an `i64` and truncate
  (`llvm/control/if.cpp:476-503`, `llvm/llvm_ir_gen_stmt.cpp:654-712`).
- The derived comparison of two enum values compares the tags only
  (`partial_eq.cpp:338-364`, marked as unfinished in the source).
- `align_of` of an enum is a constant 8. A union ignores a field whose type
  is an enum. `get_type_size` gives -1 for a named struct type.
- The checker's own record of an enum declared in the file drops the field
  names of struct-like variants (`compiler/src/types/checker/decl_struct.cpp:588-597`),
  the record loaded from a module keeps them. INFERRED by the search:
  struct-like variants are not supported by the code generator.

---

## G-197 — The suite can be run in parts that build the same test programs

**Evidence.**
- CODE: a test file's group is the folder after `tests`: `core/<module>`,
  `std/<module>`, `test/<module>`, `compiler/<folder>`, and `other` for the
  rest (`compiler/src/testing/testing_discovery.cpp:31-66`). The whole of
  `compiler/tests/compiler/`, 231 files, is one group.
- CODE: inside a group the files are sorted by path and cut into programs of
  25 (191-247; the 25 is set at `compiler/src/cli/commands/cmd_test.cpp:186`
  for every run that is not a coverage run). A filtered run filters the file
  list first and groups afterwards, through the same function
  (`compiler/src/testing/testing_coordinator.cpp:758-780`).
- CODE: `--filter=<text>` keeps the files whose path contains the text and
  can be repeated; `--suite=a/b` becomes such a text, `lib/a/tests/b` or
  `compiler/tests/b` (72-118); the two options are read nowhere else.
  `--list-suites` prints the programs and their file counts after filtering
  and runs nothing (789-795).
- INFERRED: a run that selects whole groups builds, for those groups, the
  programs the full run builds, with the same member files.
- CODE: the reverse also holds. A file added to a group moves the cut for
  every file sorted after it. New test files under
  `compiler/tests/compiler/regression/` would change the members of the last
  programs of that 231-file group.
- MEASURED on the folder tree by a script that repeats the discovery
  rule (95-185): 2105 test files in 132 groups, 179 programs, the numbers of
  the second full run. `compiler` has 288 files in 19 programs, `core` 804
  in 75, `std` 882 in 72, `test` 30 in 8. The group `other` has 101 files in
  5 programs: 69 under `compiler-tml/tests/`, the rest under
  `lib/backtrace/tests/`, `lib/chart/tests/`, `lib/coverage/tests/`,
  `lib/postgresql/tests/` and `tools/ir_diff/tests/`. No file of `other`
  has one of the four product folders in its path.
- MEASURED, second full run: 2105 files in 179 programs, 78.5 minutes. The
  time is compilation, about five and a half programs at a time: the summed
  compile times are 43 minutes for `compiler`, 144 for `core`, 239 for `std`
  (45 of them `std/http`), 5 for `test`. The longest single program took 890
  seconds. Three programs failed to link and were rebuilt file by file at the
  end of the run.
- MEASURED: the library state is captured once per process, 48 to 50 seconds,
  with the same counts in the full run and in a one-suite run.

**Impact.** Four runs by whole groups cover every file with the programs of
the full run: the compiler's tests with `test` and `other` (an estimated 13
minutes), `core` (28), the `std` modules from `aio` to `http` (20) and from
`ia` to `zlib` (26). The estimates divide the summed compile times by the
five and a half programs compiled at a time and add the library-state
capture. What differs from one run: which programs are compiled and run at
the same moment, and one capture per run. File 09 (G-136) shows that some
run-time results move with the first of the two. The gate of task `phase0y`
names six of these groups: `compiler/compiler`, `core/option`,
`core/result`, `std/db`, `std/http` and `std/protobuf`.

**Confidence.** High for membership. The durations are estimates from one
run.

---

## Hypotheses, none run

H3, H4 and H5 of file 11 stand. Added by this reading:

- **H6.** A variant built with an argument whose value has another integer
  width than the declared field is laid out by the argument's type and read
  by the declared one (G-192). Void if the type checker refuses such a call.
- **H7.** The reservation is also too small for a variant whose only field is
  a tuple with inner padding, such as `((I32, I64, I32))`, and for narrow
  fields under the `i32` carrier, such as `(I8, I16, I8)`: its third field is
  at byte 8 of an 8-byte value (G-190).
- **H8.** A `when` whose value is larger than 32 bytes overflows its result
  slot (G-193).
- **H9.** The drop code reaches a field of an enum at another offset than
  construction did, for a field type its table maps to `ptr` (G-192).
- **H10.** A non-generic enum with a payload, imported from a module and first
  met as the type of a struct field, gets a type line with no payload (A5),
  or a line sized by another rule than its own module's (A3, A4).
- **H11.** An enum written by A4 counts as 8 bytes when it is a field of
  another enum's variant (G-191).

## What the repair has to change (the author's reading)

A recommendation to the council, not a decision.

- **The invariant.** For every variant, the payload reserved is at least the
  extent of the literal struct of the variant's declared field types, laid
  out by the alignments of the unit's datalayout line. Access already uses
  that struct; the reservation is what departs from it.
- **The smallest change that gives it where the defect was measured.** One
  new function that returns size and alignment of an LLVM type text, with
  literal structs and arrays laid out recursively, and its use in A1 and A2,
  which are two functions of one file. The reservation becomes the larger of
  today's value and the padded extent, so no enum gets smaller and every
  changed type line is an enum whose fields could be accessed outside it.
- **Not changed without evidence.** The access code (G-192), the `when` slot
  (G-193), the drop code, the three existing size functions and their other
  callers (G-191), the MIR generator (G-195). A3, A4 and A5 enter only if a
  run shows that they write the line of an enum with a payload (H10).
- **Order of the test files.** The gate runs compare like with like only if
  the two compilers see the same test files (G-197). New regression tests are
  added after the gate runs, and their group is then run once more.

## Not checked

- Everything under "Hypotheses".
- Which site writes the type line of an imported enum, and in which order the
  declarations of a unit are emitted.
- Whether the four files of `lib/core/tests` that still crash (file 13)
  contain an enum whose reservation is too small.
- How many enums of the libraries have an affected shape.
- Linux and macOS.
