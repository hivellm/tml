# 11 — Layout experiment: structs agree, one enum shape does not

**Question this file answers:** file 07 (G-111) found that the layout of a
type is worked out in several places that agree only through the type's name.
Does that produce a wrong program today, on a path the compiler supports?

**Short answer.** For structs, no, within what was run: an ordinary struct, a
local `@packed` struct and an imported `@packed` struct all have the declared
size and field offsets, and every read and write lands where it should. For
enums, yes: a variant with the fields `(I32, I64, I32)` is given 16 bytes of
payload and is then written and read as if it had 24. The third field is
stored outside the value. In the test program it never reads back, a
neighbouring value is overwritten, and the program ends with a segmentation
fault in every run.

**How this was done.** An experiment requested by the council judge
(`llm-council/active_judge/queue/018-claude.md`), run under a protocol fixed
before execution
(`llm-council/active_judge/docs/04-layout-experiment-preregistration.md`).
The reply is `018-reply.md` in the queue folder. Run on 2026-12-05 from
09:56:06 to 10:04:15 on Windows x64. No compiler source was edited and nothing
was built except the probe programs. Labels: **MEASURED** (run on that date),
**IR** (read in the IR the compiler emitted for the probes), **CODE** (read in
compiler source), **INFERRED**, **HYPOTHESIS** (a prediction nobody has run).
The probe sources, the commands and the hashes are in
[file 12](12-layout-experiment-probes-2026-12-05.md).

**Compiler under test.** `tml 0.3.92 (modular)`: HEAD `83cb96c5` plus the
uncommitted repair work of that morning (41 modified and 24 untracked paths
under `compiler/`), as built at 09:48. No compiler source file was newer than
the compiler libraries on disk; that the incremental build took in every edit
was not verified independently. The identity of the tree and of the binaries
was recorded before and after the run and is the same (file 12).

**Protocol.** Two driver programs, each lowered six times (three times to IR,
three times to an executable) with
`tml build <file> --stage=parser:cpp --no-cache [--emit-ir]`, each executable
run three times. Counting the preflight builds, the core driver ran 12 times
and the enum driver 15 times.

---

## G-150 — Ordinary and `@packed` structs, local or imported, are laid out as declared on the direct build path

**Evidence.**
- IR: the unit holds one type line per struct:
  `%struct.Plain = type { i8, i32, i8 }`,
  `%struct.PackedLocal = type <{ i8, i32, i8 }>` and
  `%struct.PackedMod = type <{ i8, i32, i8 }>`. The imported one is written in
  the section headed `; Generic types from imported modules`, that is, during
  the imported-module phase (`compiler/src/codegen/llvm/core/generate.cpp:1055-1075`).
  Which of the possible sites wrote it is not observable in the IR.
- IR: no `getelementptr` in the unit uses an anonymous aggregate type. Every
  access to these structs, in the driver and in the imported module's own
  functions (emitted in the same unit), goes through the named type line.
  `size_of[T]()` and `field_offset[T](i)` are computed from the same line.
- MEASURED, 12 of 12 runs, byte-identical output once the memory tracker's
  warnings are removed (G-154): `Plain` has size 12 and offsets 0/4/8;
  `PackedLocal` and `PackedMod` have size 6 and offsets 0/1/5. A box
  `{ I64, T, I64 }` has size 32/24/24 with `T` at 8; `T` after an `I8` sits at
  4/1/1.
- MEASURED: 90 predicates pass, none fails. For each type: fields and both
  `I64` sentinels are correct after construction in place, after the caller
  assigns a field, after a helper assigns it through `mut ref`, after a helper
  builds and returns the value, and after a returned value is placed in a box.
- MEASURED: `use layout_mod::{PackedMod, make_mod, bump_mod}`, an import of a
  file next to the driver, resolved at the first attempt. No committed test
  uses that form (by the search reported in council reply 015).
- IR: the IR of the four lowerings is byte-identical (SHA-256
  `d8a5c6c4...a132b`).

**Impact.** The `@packed` work of v0.3.92 holds on this path, including across
a module boundary: hypothesis H2 of file 07 did not happen here, and H1 was
already void (a local `@packed` type forces the AST generator,
`compiler/src/query/query_core.cpp:904-927`).

**Confidence.** High for what was run. The agreement is that of a single
authority: inside one compilation unit the declaration, the accesses and the
intrinsics all read one type line. Nothing here tests two units compiled
separately, the test runner, the pre-compiled library path, the MIR pipeline,
or the default cache mode of `tml build`.

---

## G-151 — An enum variant `(I32, I64, I32)` is given 16 bytes and accessed as 24

**Evidence.** The enum is `type Three { V(I32, I64, I32), Empty }`, declared in
the driver. IR lines are those of the retained file for the enum driver (four
lowerings, byte-identical, SHA-256 `bf0f31f2...975877`). The emitted
datalayout aligns `i32` to 4 and `i64` to 8.

- IR: `%struct.Three = type { i32, [2 x i64] }` (line 146). That is 24 bytes:
  the tag at bytes [0,4) and a payload at [8,24), 16 bytes.
- CODE: the 16 comes from the declaration rule, which adds the sizes of a
  variant's fields without padding (4 + 8 + 4) and rounds up to whole `i64`
  slots (`compiler/src/codegen/llvm/decl/enum.cpp:168-297`).
- IR: a value is built in an `alloca %struct.Three`; the payload pointer is
  field 1; each field is stored through
  `getelementptr inbounds { i32, i64, i32 }, ptr %payload, i32 0, i32 N`
  (`@tml_main` lines 499-507, 598-606, 617-625; `@tml_make_three` 321-333).
  Under the datalayout that aggregate puts its fields at 0, 8 and 16 and is 24
  bytes long. The third `store i32` therefore covers bytes [24,28) of a
  24-byte `alloca`.
- IR: whole values move by `load %struct.Three` / `store %struct.Three`
  (lines 508-512, 555-557, 607-609, 626-628, 644-645; return by value
  334-335; parameter by value 347-352). Each moves 24 bytes.
- IR: `when` copies the value into a fresh `alloca %struct.Three` and reads
  the third field from bytes [24,28) of that copy (lines 518-521 with the load
  at 534, 563-566 with 579, 651-654 with 667; `@tml_read_three` 358-361 with
  431).
- CODE: the access side is `compiler/src/codegen/llvm/expr/call_enum.cpp:734-751`
  (construction) and `compiler/src/codegen/llvm/control/when.cpp:889-959`
  (matching).

The accessed interval [24,28) lies wholly outside the 24 bytes of the value,
on every write and on every read, and no copy carries it.

**Impact.** This is a defect in the compiler, not in the probe: reservation
and access are computed by two rules that disagree for this shape. The same
contradiction is in every lowering.

**Confidence.** High. It is read directly in the emitted IR and confirmed by
`size_of[Three]()` printing 24 at run time.

---

## G-152 — At run time the third field never reads back, a neighbouring value is overwritten, and the program crashes at exit

**Evidence.** MEASURED on the 12 runs that printed their results (the first
three preflight runs lost theirs, G-154).

| Stage | first | second | third (expected 303) |
|---|---|---|---|
| read in the function that built the value | 101 | 202 | 0 |
| built by a helper and returned | 101 | 202 | 3 |
| passed by value to a function that reads it | 101 | 202 | a different value from run to run (8 values in 12 runs) |
| held in a struct between two `I64` sentinels | 101 | 202 | 0 |

- MEASURED: in the last stage the sentinel after the enum is unchanged and
  the sentinel before it reads 1229782937960972591 in 12 of 12 runs. The
  expected value is 0x1111111111111111; the value read is 0x111111110000012F,
  whose low four bytes are 303, the value of the third field.
- IR: in that stage the leading sentinel is stored first (line 616), the enum
  is then built in a temporary with `store i32 303` at the temporary's bytes
  [24,28) (line 625), and the sentinel is read afterwards (line 633). INFERRED
  from the value: the temporary sits directly below the struct in the stack
  frame. The frame itself was not inspected.
- IR: no store targets the third-field interval of the enum held inside the
  struct, which is where the trailing sentinel starts. The unchanged trailing
  sentinel is therefore not evidence that writes stay inside the value.
- MEASURED: all 16 predicates and the final line are printed, then the
  process ends with a segmentation fault: 15 of 15 runs, with both output
  channels. The core driver, built by the same compiler against the same
  runtime, exits 0 in 12 of 12 runs.
- Six predicates fail in every run: the third field in each of the four
  stages and the leading sentinel, read twice.

**Impact.** A program that uses such a variant computes with whatever lies
after the value and overwrites it. Reading back immediately does not help:
between every write and every read there is a 24-byte copy, so the read never
goes to the address the write used.

**Confidence.** High for the wrong third field and the overwritten sentinel:
same result in every run, with the allocation and access lines of G-151
behind it. The crash at exit is observed and not attributed: no debugger or
disassembly was used, so what the out-of-bounds stores hit in the frame of
`main` is not known.

---

## G-153 — Predicted from the code, not run: other paths size the same enum differently

**Evidence.**
- CODE: when a unit rebuilds a non-generic enum from the module registry, the
  payload is sized by another rule, which aligns each field before adding it
  (`compiler/src/codegen/llvm/core/llvm_types.cpp:864-909`). For
  `(I32, I64, I32)` it gives 20 bytes and the slot `[3 x i64]`: a 32-byte
  type, against the 24 bytes of the unit that declares the enum.
- CODE: a third rule sizes the payload in
  `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:186-222`, and the MIR
  pipeline has a fourth (`compiler/src/codegen/mir_codegen.cpp:1735-1781`).
- INFERRED from the declaration rule: the defect of G-151 needs a variant
  whose padded field layout extends past the unpadded sum rounded up to 8
  bytes. `(I8, I64, I8)` qualifies; `(I32, I64)` and `(I32, I32, I64)` do not.

**HYPOTHESIS, never run.**
- H3: two units disagree on the size of the same multi-field enum, one
  declaring it and one rebuilding it from the registry.
- H4: access in place through a reference to an enum held in a struct reads
  and writes the bytes of the field that follows it.
- H5: some of the run-time crashes of the full test run (file 09, G-134) come
  from this defect. Nothing measured here supports or rejects that.

**Impact.** The experiment reached one of the four sizing rules. How many
enums in the library have an affected shape was not counted.

**Confidence.** High for the reading of each rule. The hypotheses are
untested.

---

## G-154 — Side observations

- MEASURED / CODE: the IR that `tml build` writes has no `source_filename`
  line. The generator writes it only when a source file name was passed in
  its options (`compiler/src/codegen/llvm/core/runtime.cpp:42-47`), and this
  path passes none. Reply 015 of the council named that line as the way to
  tell the two generators apart; on this path it cannot. What does tell them
  apart: section comments that only the AST generator's sources write
  (`; Runtime type declarations`, `; Generic types from imported modules`,
  among others), present in every retained IR, and the first line, which the
  MIR emitter makes a comment
  (`compiler/src/codegen/mir_codegen.cpp:1043-1052`). Both drivers were
  compiled by the AST generator. This is evidence from the output, not a
  trace of the routing decision.
- MEASURED: both programs print lines of the form
  `WARN [memory] INVALID FREE: <address> (not tracked ...)` on stderr, each
  with a timestamp: 91 per run of the core driver, 20 per run of the enum
  driver. INFERRED: the count seems to follow the number of text values built
  for printing. Raw outputs of two runs therefore never match. Not
  investigated.
- MEASURED / CODE: `println` does not flush
  (`compiler/runtime/core/essential.c:374-381`). When standard output goes to
  a file and the program crashes, everything it printed is lost. The enum
  driver prints through `eprintln`, which the runtime has and the compiler
  does not register; an `@extern("eprintln")` declaration reaches it.
- IR: a function of the imported module that returns nothing is defined as
  `define void` and called as `call {}` in the same unit. The program ran
  correctly. Not pursued.
- MEASURED: executables built from byte-identical IR differ in their hash
  from build to build. Not interpreted.

---

## Corrections this experiment forces elsewhere

- File 07, G-111, row "Layout, imported struct": "always an ordinary struct
  type, with no packed or simd branch" is no longer true since v0.3.92. The
  sites that rebuild an imported struct read the packed flag, and the imported
  `@packed` struct of this experiment was emitted packed.
- File 07, H1 and H2: H1 is void and H2 did not happen on the path tested
  (G-150).
- File 07, "Smallest next step": done, in a different shape. The `Bool` probe
  was dropped by the council because a `Bool` field is one byte at both
  emission sites; the enum case replaced it.

## Not checked

- Any path other than `tml build` with the compiler's own parser and
  `--no-cache`: the test runner, the pre-compiled library path, the default
  cache mode, the MIR pipeline.
- Generic enums, enums imported from a module, and every variant shape other
  than `(I32, I64, I32)`.
- H3, H4 and H5.
- Which site writes the type line of an imported struct.
- Why the enum program crashes at exit.
- Linux and macOS.

## Smallest next step

Not taken here: the council's protocol excluded any repair. A repair would
make the payload reservation and the field access use one rule in the AST
generator's enum declaration, keep the enum driver of file 12 as a regression
test, and then run H3 and H4.
