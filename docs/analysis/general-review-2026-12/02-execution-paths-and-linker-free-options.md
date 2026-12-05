# 02 — Execution paths and linker-free options

**Question this file answers:** what would it take to run TML tests without the
static linker (JIT, interpreter, VM, or a hybrid), given how the compiler and the
test runner are built today?

**Method.** Read-only code survey on 2026-12-05 (branch `fix/era0-stabilization`,
v0.3.90). Nothing in this file was measured by running code; timings live in
[01-where-test-time-goes.md](01-where-test-time-goes.md). Labels used below:

- **CODE** — read in the cited source file on this date.
- **DOC** — stated by a repository document; not re-verified in code.
- **INFERRED** — a conclusion drawn from the two above. Not executed.

Four facts were re-read by a second reader after the survey and hold: the AST/MIR
gate (G-020), the linker lookup order (G-022), the 25-files-per-EXE default
(G-022) and `TML_USE_JIT=OFF` in both build caches (G-024).

---

## G-020 — One code generator serves 99.5% of the tests, and it is the "legacy" one

**Evidence (CODE).** `tml test`, `tml run` and `tml build` all reach the same
gate in `compiler/src/query/query_core.cpp:1008-1009`:

```cpp
bool force_mir = (ctx.options().backend == "cranelift");
if (force_mir || (!has_tml_imports_needing_codegen && !has_local_generics)) {
    // MIR pipeline
```

Anything else goes to the AST generator (`codegen::LLVMIRGen`, lines 1085-1135).
The AST path is forced by: an imported module that has any public function with a
body (`query_core.cpp:802-811`); use of `Maybe`, `Outcome`, `Heap`, `Shared`,
`Vec`, `Mutex` and 13 other library types (825-849); the derives `Reflect`,
`Default`, `FromJson`, `ToJson` (876-881); any union, any generic
struct/enum/impl/function, any `impl Drop` (904-1003).

Counted with Grep: 2,007 `.test.tml` files (1,742 under `lib`, 265 under
`compiler/tests`); 1,989 contain `use test`; 10 contain no `use` line at all.
At least 1,997 of 2,007 (99.5%) therefore take the AST path (INFERRED from the
gate). In that branch HIR, THIR and MIR are not even built.

Sizes (physical lines, `wc -l`): AST generator `compiler/src/codegen/llvm` 107
files / 76,215 lines; all of `compiler/src/mir` 81 files / 32,572 lines, of which
MIR-to-LLVM is 6,844.

**Impact.**
- Tests and user builds share one path. A green test does exercise the code
  generator that ships. This is worth protecting.
- Any plan that starts with "interpret the MIR" first has to make the MIR able to
  express library code. A July document sizes that gap at about 8,000 lines that
  exist only on the AST side: imported-function emission (~4,000), generic
  monomorphisation worklist (~2,250), generic dispatch (~1,970), plus derives,
  unions and generic enums (DOC:
  `.rulebook/archive/2026-07-17-phase26b_memmodel-implementation/specs/step2-scoping/spec.md:35-48`).

**Confidence.** High for the gate and the counts. Medium for the 8,000-line
figure (DOC).

---

## G-021 — LLVM IR is written as text and parsed back in the same process

**Evidence (CODE).** Both generators return a `std::string`
(`query_core.cpp:1067, 1133`). LLVM headers are included in only four files of
`compiler/src`; there is no LLVM `IRBuilder` use. The text becomes a module at
`LLVMParseIRInContext` (`compiler/src/backend/llvm_backend.cpp:278`), is verified
(294, 404-409), optimised only when the level is above zero (383-399), and is
emitted as an object in-process (430-431, or to memory at 619-620). Tests compile
at O0 (`compiler/src/cli/commands/cmd_test.cpp:313`).

**Impact.** Printing and re-parsing text is a tax paid on every compile, before
the linker is ever involved. Replacing only the linker leaves it untouched. It
also means the object file already exists in memory at one point, which is the
input a JIT needs.

**Confidence.** High.

---

## G-022 — The link is always a separate process, and MSVC's linker is preferred over LLD

**Evidence (CODE).** `compiler/src/backend/lld_linker.cpp`:

- the link command is run with `std::system` (lines 47-52);
- lookup order is `%LLVM_DIR%/bin`, `src/llvm-install/bin`, `build/llvm/bin`,
  then every `PATH` entry (79-111);
- on Windows the first `link.exe` that sits next to `cl.exe` or `lib.exe` wins;
  `lld-link.exe` is only the fallback (113-146);
- flags include `/DEFAULTLIB:libcmt` and `/WHOLEARCHIVE:` for every library that
  is not marked external (192-278).

One executable is produced per 25 test files
(`compiler/src/cli/commands/cmd_test.cpp:292-296`, which records the July change
"2066 -> ~176" link steps). Each suite links `tml_test_runtime.lib` plus, per
imported module, `ws2_32`, OpenSSL, sqlite3, zlib/zstd/brotli and others
(`compiler/src/testing/testing_compile.cpp:1138-1259`), with
`/STACK:67108864` (1277).

**Impact.**
- Which linker runs depends on the shell the compiler was started from. The same
  test run can be linked by two different programs on the same machine. Link time
  is therefore not a property of the project; it is a property of the
  environment.
- Three cheap levers exist before any new execution engine: pin the linker,
  stop whole-archiving the runtime into every suite, or ship the test runtime as
  a DLL so each suite links against an import library.

**Confidence.** High for the code. On the owner's machine, in the shell used
for the measurements, the linker picked was `build/llvm/bin/lld-link.exe`
(file 01, G-001).

---

## G-023 — Every test object carries its own copy of the library code it uses

**Evidence.** Each test `.obj` holds its standard-library definitions with
internal linkage (CODE: `compiler/src/testing/testing_compile.cpp:1105`). A
"stdlib fast-path" for runs of 32 or more files pays a bootstrap of about 34 s
per process and cuts per-file IR from about 22,500 lines to 3,000-8,000 (DOC:
`docs/analysis/tooling-performance/04-test-framework-performance.md:3-10`). The
July review names the remaining structural cost as "~176 codegen and link
cycles" (DOC: `docs/analysis/language-deep-review/06-runtime-concurrency.md:23-31`),
and states test executables are 0.3-0.7 MB with a spawn cost of 11-30 ms.

**Impact.** Library code is type-checked, printed as IR, parsed and compiled
again for each test file that uses it. A faster linker, a JIT and the planned
"mega-binary" all leave this repetition in place. If file 01 shows that
code generation dominates, the lever is a library that is compiled once and
reused, not a different way of starting the program.

**Confidence.** High for the linkage model. Medium for the timings (DOC, July).

---

## G-024 — A working JIT engine is already in the tree, switched off

**Evidence (CODE).**
- `compiler/src/backend/jit_engine.cpp` (399 lines) wraps LLVM ORC `LLJIT`:
  `create`, `addModule` (IR text, 148-205), `addObjectFile` (208-229),
  `executeMain` (254-291). A unit test exists
  (`compiler/tests/codegen/jit_engine_test.cpp`, 128 lines).
- It is wired to `tml run --jit` (`compiler/src/cli/dispatcher.cpp:745-746`) and
  `tml script` (671-696); the branch is `compiler/src/cli/builder/builder_run.cpp:916-971`.
- It is compiled only when `TML_USE_JIT` is on (`compiler/CMakeLists.txt:9,
  1528-1553`). The option is `OFF` in both
  `build/cache/x86_64-pc-windows-msvc/debug/CMakeCache.txt:352` and
  `.../release/CMakeCache.txt:350`.
- The ORC, JITLink, RuntimeDyld, MCJIT and Interpreter libraries are present in
  `build/llvm/lib`. There is no `lli`.
- `tml test` has no `--jit` flag.

Known gaps of the engine as written: `lookup` returns a truncated address, good
only for presence checks (247-249); symbols come from the current process plus
five C runtime names (102-131); a static archive passed to `addObjectFile` is
treated as a warning on failure (`builder_run.cpp:940-950`); and the March note
records that programs using `std::collections` failed under JIT (DOC:
`docs/analysis/compiler-internals/jit-execution-analysis.md`).

**Impact.** "Run without the linker" is not a from-zero project. It is also not
finished: it has never run a library-using program, and it was never connected
to the test runner.

**Confidence.** High that the code exists and is off. Unknown whether it builds
today under Zig CC (it uses the LLVM C++ API; the rest of the backend uses the C
API). Not executed.

---

## G-025 — On Windows, JIT-loaded code has no unwind tables by default, and a failing test unwinds through it

**Evidence.**
- CODE (vendored LLVM): `LLJIT` selects RuntimeDyld for x86-64 COFF
  (`src/llvm-project/llvm/lib/ExecutionEngine/Orc/LLJIT.cpp:815-817, 952-963`).
  RuntimeDyld hands `.pdata` to `registerEHFrames`
  (`.../RuntimeDyld/Targets/RuntimeDyldCOFFX86_64.h:288-297, 308-312`), whose
  default implementation looks up `__register_frame` at run time
  (`.../RuntimeDyld/RTDyldMemoryManager.cpp:32-52`). That symbol does not exist
  in an MSVC-built LLVM.
- CODE (TML runtime): a failed assertion is a `longjmp` to a static buffer
  (`compiler/runtime/core/essential.c:141-145, 501-536`); on Windows x64
  `longjmp` unwinds with `RtlUnwindEx` (1351-1362); crash capture uses a
  vectored handler plus `RtlRestoreContext` (1383-1449).

**Impact (INFERRED).** With the stock setup, the first failing assertion in a
JIT-loaded test would unwind across frames the operating system knows nothing
about. The expected result is a crash of the host instead of a reported test
failure. This is the main technical risk of the JIT option. There are two known
ways out: register function tables for JIT memory, or make panic stop
unwinding. Neither is written.

**Confidence.** Medium. Read in LLVM and runtime source; the failure itself was
not reproduced.

---

## G-026 — Test isolation depends on being able to kill a process

**Evidence (CODE).** One subprocess per suite inside a Job Object
(`compiler/src/testing/testing_process.cpp:293-315`), up to eight at once
(`testing_coordinator.cpp:133-139`). Inside the executable each `@test` runs
under `tml_run_test_with_catch`
(`compiler/src/codegen/llvm/core/generate_entry.cpp:677-681`). The per-test
watchdog calls `TerminateProcess(GetCurrentProcess(), 99)`
(`essential.c:1259-1281`); several paths call `exit(1)` (`essential.c:549`,
`generate_entry.cpp:637-639, 660-662`); the capture state is a set of
process-global statics that must live in one translation unit (`essential.c:36-38`).

**Impact.** Running test code inside the compiler process (by JIT or by an
interpreter) would let one timeout or one `exit(1)` take the compiler down. A
process boundary per suite stays necessary in the short term whatever engine
runs the code. That boundary is cheap (11-30 ms, DOC in G-023); the cost being
chased is not process creation.

**Confidence.** High.

---

## G-027 — The library is written against the machine, not against an abstract machine

**Evidence (CODE, Grep over `lib/**/src`).** 1,027 `@extern(` declarations in 95
files; 185 `@intrinsic`; 2,414 occurrences of `lowlevel` in 167 files.
`@extern("c")` becomes a `declare` plus a direct call
(`compiler/src/codegen/llvm/decl/func.cpp:384-454`); only the static linker
resolves those symbols today (`lld_linker.cpp:265-272`).

**Impact.** An interpreter that wants to run the existing tests has to call
arbitrary C functions at run time, lay out structs the way C does, do raw
pointer arithmetic on real memory, and implement the SIMD and atomic
intrinsics. That is a native-memory interpreter with dynamic FFI, not a small
sandboxed VM. The interpreter bundled with LLVM is not a shortcut: its external
calls need libffi and this LLVM was built with `LLVM_ENABLE_FFI=OFF`
(CODE: `build/llvm/CMakeCache.txt:527`;
`src/llvm-project/llvm/lib/ExecutionEngine/Interpreter/ExternalFunctions.cpp:49-67, 307-312`).

**Confidence.** High for the counts. The effort judgement is INFERRED.

---

## G-028 — There is no interpreter, VM or bytecode in the project

**Evidence (CODE).** Grep over `compiler/src`, `compiler/include`, `tools`,
`scripts` and `lib` finds none. The only evaluator is the constant evaluator
(`compiler/src/types/checker/const_eval.cpp`, 299 lines: literals, unary and
binary operators, references to constants). The "REPL" in
`compiler/src/cli/commands/cmd_inspect.cpp` is a debugger console, not a
language REPL. A MIR serializer exists (`compiler/src/mir/serializer`).

**Impact.** The VM option starts from nothing, and would be the third
implementation of the language's run-time meaning after the AST generator and
the MIR generator.

**Confidence.** High.

---

## G-029 — This question was already asked, scored and half-built in March and April

**Evidence (DOC).**

| Date | Source | What was decided |
|---|---|---|
| 2026-03-15 | `.rulebook/decisions/001-...md`, `004-...md` | Compile in-process; link and run tests in a subprocess, because in-process linking hung on accumulated global state and in-process execution could not isolate crashes. |
| 2026-03-16 | `.rulebook/archive/2026-03-16-rewrite-test-system/proposal.md:76, 143` | Subprocess only; no DLL loading (output-capture races, no crash isolation, unload problems, TLS conflicts). |
| 2026-03-30 | `docs/analysis/compiler-internals/jit-execution-analysis.md` | Options scored: own VM 3.3, MIR interpreter 4.9, incremental link 6.2, ORC JIT 8.8. ORC JIT built for `tml run --jit` and `tml script`. Using it for tests (a subprocess per suite with the JIT inside) was left as "phase 3"; no task was found for it. |
| 2026-04-05 | `docs/papers/llm-ir-debugging/sections/05-results.md` | `test` is 52.7% of 3,251 recorded tool calls at about 37 s each. "A projected in-process JIT execution mode would reduce test latency from 37 seconds to approximately 2 seconds." A projection; never measured. |
| 2026-07-17 | `docs/analysis/tooling-performance/04-test-framework-performance.md` | Aggregation to 25 files per executable. `--unified` (one executable, one link) rejected as default: no result cache, and a link failure exits 0 with zero tests. |
| 2026-07-20 | `.rulebook/tasks/phase0l_inprocess-parallel-tests-megabinary/` | Plan: thread-local panic state, thread-pool dispatcher, one link instead of ~176. 1.5-2.5 weeks. No item started. |

**Impact.** The owner's idea is not new to the repository. The missing parts are
the connection to the test runner and a measurement. This is the pattern the
July review called "built but disconnected".

**Confidence.** High that the documents say this.

---

## G-030 — The pending July plan keeps the linker and gives up isolation

**Evidence (DOC).** `phase0l` moves about 15 process-global statics to
thread-local storage, runs tests on a thread pool inside one large executable,
and links once. It depends on real atomics (delivered in v0.3.88) and has no
POSIX side yet.

**Impact (INFERRED).**
- It attacks the number of links and of processes. It does not attack the
  per-file code generation of G-023.
- One executable for everything means one bad test can take the whole run down;
  the March decisions (G-029) were made to avoid exactly that.
- It and the JIT option are alternative investments. Doing both is doing the
  work twice.

**Confidence.** Medium. Read from the task files; not prototyped.

---

## G-031 — Documents disagree with the code about how linking works

**Evidence.** `docs/analysis/language-deep-review/06-runtime-concurrency.md:135`
still says "in-process LLD"; `docs/rfcs/INDEX.md` lists "Embedded LLD Linker";
`docs/patches/README.md` records "remove LLD (−26%)" in April; the code links by
subprocess and prefers `link.exe` (G-022).

**Impact.** A model that reads the documents first plans against a linker
arrangement that no longer exists. The same mechanism produced the 67-minute
decision reversal recorded in file 04.

**Confidence.** High.

---

## Options compared

"Exists" and "missing" are facts from the findings above; "main risk" is INFERRED.

| # | Option | Already exists | Missing | Main risk | Removes linker | Removes repeated library codegen (G-023) | Tests still exercise the shipping code generator |
|---|---|---|---|---|---|---|---|
| 1 | Cheap link fixes: pin `lld-link`, stop `/WHOLEARCHIVE`, runtime as DLL | everything | a flag and a build change | small | no (makes it cheaper) | no | yes |
| 2 | Library compiled once and reused (shared object cache or DLL) | stdlib fast-path, object cache keyed by IR hash | external linkage for library code; a persistent artefact | generic instantiations still land in each test file | no | mostly | yes |
| 3 | JIT of the same machine code (`tml test --jit`) | `JitEngine`, ORC libraries, in-memory objects, NDJSON dispatcher | JIT in the build; runner integration; real symbol lookup; archive loading; C runtime symbols; unwind registration (G-025); a host process per suite (G-026) | failing tests crash the host on Windows until G-025 is solved | yes | no | yes |
| 4 | `phase0l`: threads in one mega-binary | per-test catch, aggregation, `--run-all` | statics to TLS; thread-pool dispatcher; POSIX side | isolation lost (G-030) | no (176 links become 1) | no | yes |
| 5 | Interpreter or VM over MIR | MIR, validator, 52 pass files, serializer | ~8,000 lines of MIR lowering (G-020); the interpreter; dynamic FFI for 1,027 externs; 185 intrinsics (G-027) | tests would validate a path real builds do not use | yes | yes | **no** |
| 6 | Interpreter over AST/THIR | typed AST; 299-line constant evaluator | the meaning that today lives in 76,215 lines of AST codegen, written again | a third implementation of the language | yes | yes | **no** |
| 7 | LLVM's own IR interpreter | `LLVMInterpreter.lib` | FFI build of LLVM | external calls unsupported (G-027) | yes | no | partly |
| 8 | Cranelift backend | C++ bridge (177 lines) and a Rust crate (3,305 lines), off in the build | enable; it accepts MIR only | inherits option 5's MIR gap and still links | no | no | **no** |

**What file 01 measured, and what it does to this table.** One link takes
0.10-0.42 s, LLVM 0.09-0.21 s per file, running the tests 0.014 s; 70-95% of a
cold run is the compiler generating IR text, repeated per test file (file 01,
G-001 to G-003). So the columns "removes linker" and "removes repeated library
codegen" are not of equal weight: the first is worth tenths of a second per
suite, the second is worth most of the run. Options 1, 3, 4, 7 and 8 work on
the small fraction.

Reading of the table (INFERRED; the council tests it):

1. Options 1 to 4 keep one implementation of the language. Options 5, 6 and 8
   add or depend on another one.
2. Only options 2, 5 and 6 touch the repeated library work, which is where the
   time is. Option 2 is the only one of those that does not add a second
   implementation.
3. Option 3 is the only one that removes the linker while keeping tests on the
   shipping code generator, and the only one with code already written. After
   file 01 it is also known to buy very little.
4. An interpreter is defensible as a long-term goal only if it becomes the
   reference definition of the language (so the code generators are checked
   against it). That is the "one semantic spine" decision the July review left
   with the owner (D1 in
   `docs/analysis/language-deep-review/09-consolidated-priorities.md`), not a
   test-speed shortcut.

---

## Not confirmed, and how to confirm it

| Unknown | How to settle it | Cost |
|---|---|---|
| Does the JIT build compile today under Zig CC? | Build with `scripts\build.bat --jit`; run `jit_engine_test`. | one compiler build |
| Does `tml run --jit` run a program that uses `std::collections`? | Run one after the JIT build. | minutes |
| Does a failing assertion survive in JIT-loaded code on Windows (G-025)? | Run a program that panics inside `tml_run_test_with_catch` under JIT. | minutes |
| Which linker is used on the owner's machine? | Settled: `lld-link.exe` (file 01, G-001). | done |
| Is the link a large share of the time at all? | Settled: no, about 1% (file 01, G-001). | done |
| Is any module always loaded (a prelude), which would push even import-free programs to the AST path? | Read the module registry bootstrap. | minutes |
| 2,007 test files counted here; July documents say 2,066 discovered. | Compare the discovery list with the Grep list. | minutes |
