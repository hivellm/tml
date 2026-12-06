# 17 — Found while probing the imported enum and the declaration order

**Question this file answers:** the enum repair of file 11 was checked on
enums imported from another file and on a struct declared before the enum it
holds. What did those probes turn up that the repair does not cover?

**Short answer.** Two things, neither repaired, neither in the code the
repair changed. A program cannot hold, in a struct, an enum imported from a
module that declares nothing but types: the compiler writes a type without
room for the enum's data and then refuses its own code. And a program with
no import and no generic declaration is built by the other pipeline of the
compiler, which refused three probe files with an internal error.

**How this was done.** Request 037 of the council judge
(`llm-council/active_judge/queue/`), 2026-12-05, on v0.3.96 before its commit
(sources of `55f1bd2c` plus the enum repair). Programs, builds, generated code
and runs are recorded in
`llm-council/bench/2026-12-05-cycle3-imported-layout-probes.md`. Labels:
**MEASURED** (run or counted on this date), **CODE** (read in source by the
author of this file), **INFERRED**, **NOT MEASURED**.

What the probes confirmed is in that record and not repeated here: an
imported enum, generic or not, gets the same layout as a local one, and a
struct declared before its enum is laid out correctly, in one file and in an
imported module.

---

## G-204 — An enum from a types-only module cannot be held in a struct

**Evidence.**

- MEASURED. A module that declares one enum with data and nothing else,
  `K(I32, I64, I32)`, imported by a file whose struct has a field of that
  enum. The generated code holds `%struct.OnlyEnum = type { i32 }`: four
  bytes, no room for the three values. The struct that holds it is 24 bytes
  instead of 48. The build of the executable is refused, three times of
  three: `[K001] Failed to parse LLVM IR: ... invalid getelementptr indices`.
- MEASURED. The same program with one function added to the imported module
  builds and passes 12 of 12 checks in nine of nine runs. So does the same
  program with the enum declared in the file that uses it.
- CODE. When a struct is declared, the type of each field is asked for
  (`compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:61`, and `:785` for a
  union). For an enum of an imported module that has no type line yet, that
  request writes a line with the tag alone, whatever the enum's variants
  hold; its comment calls every such enum "simple"
  (`compiler/src/codegen/llvm/core/llvm_types.cpp:1270-1299`).
- CODE. The declarations of an imported module are generated only for a
  module that has functions (`compiler/src/codegen/llvm/core/runtime_modules.cpp:1009-1035`
  runs over the eligible modules; the phase before it, `:899-1000`, walks
  structs only). An enum of a types-only module therefore has no line when
  the using file's struct is declared.
- CODE. Another place in the same file computes the room for such an enum
  correctly, field by field (`llvm_types.cpp:862-943`). It is the one that
  serves a struct of an imported module; it is not the one the struct
  declaration of the using file calls.

**What it means.** INFERRED: any program built by this generator that keeps
such an enum in a struct or a union fails to build, with a message about
generated code that says nothing of the cause. It fails at build time; no
wrong value reaches a running program. The way around it today is to put a
function in the module that declares the enum.

**Not measured.** The same program on the compiler before the repair (those
binaries no longer exist; the code of this site is not in the repair). The
same program when it has no other import, where the other pipeline builds
it. Whether an enum without data in such a module is affected (by the code
it is not: the tag alone is then the right type).

## G-205 — A program with no import is refused by the check of the other pipeline

**Evidence.**

- MEASURED. Three probe files with no `use` line and no generic declaration
  were refused, nine builds of nine, with the same lines:
  `[MV003] function 'eprintln' has no basic blocks (missing entry block)`,
  `[MV001] null type on instruction PhiInst in function 'first' block 4 index 0`,
  `[ICE] MIR validation failed ... This is a compiler bug`, `MIR build failed`.
- MEASURED. The same three files with one line added,
  `use core::intrinsics::{field_offset}`, build and pass every check in nine
  of nine runs. The line changes which pipeline builds the file, nothing in
  the program.
- CODE. A file goes to the MIR pipeline when it has no import that needs
  generated code and no local generic; otherwise to the AST generator
  (`compiler/src/query/query_core.cpp:1042-1055`). Any message of the MIR
  check ends the build (`:745-763`).
- CODE. The two functions named are ordinary: `eprintln` is a declaration of
  an external function, `@extern("eprintln") func eprintln(message: Str)`,
  with no body by design; `first` returns one of its two arguments from an
  `if` with an early `return`.

**What it means.** INFERRED: a small program with no import can be refused
for constructs that the other generator accepts, and the message blames the
compiler. Which of the two constructs is enough was not narrowed down; one
would do, since any message ends the build.

**Consequence for the enum repair.** Every probe of council Cycle 3 has an
import, so every one was built by the AST generator, which the repair
changes. How the MIR pipeline lays out an enum such as `V(I32, I64, I32)`
has not been measured in this cycle; file 14 (G-195) read in the code that
it has its own rules. A program with no import and no generic is exactly the
program that pipeline builds.

**Not measured.** A smallest program that shows it; how many test files or
examples have this form; whether v0.3.95 refused the same files.
