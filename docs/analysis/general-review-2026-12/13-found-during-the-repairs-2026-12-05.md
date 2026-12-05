# 13 — Found during the repairs of 2026-12-05

**Question this file answers:** what else did the four repairs of the
follow-up branch (manifest errors, strict command-line options, the width of
untyped integers, the default parser of `tml build` and `tml run`) turn up,
and what is the state of each item?

**Short answer.** Twenty-four items. Seven are repaired or corrected. Four of
them in v0.3.93 or v0.3.94, because the repairs could not be tested without
them (G-161, G-165, G-166, G-169). Three in v0.3.95: `tml build` lost the
entry point of the smallest possible program about one time in five (G-160,
same origin as G-138), it failed by default for every program with two or
more functions (G-182), and it could not produce a library (G-162). The
others are recorded here and not repaired. One decides which library function
a call reaches by the order of a hash table (G-179). Another is a use after
free in the route table of the HTTP library (G-180), and one more a double
free in two test files of the database layer (G-181).

Labels as in the README: **MEASURED** (logs of 2026-12-05 in `.sandbox/x0p_*`,
`.sandbox/x0o_*`, `.sandbox/verify_093_*` and `.sandbox/x95_*`), **CODE**,
**GIT**, **DOC**, **INFERRED**. One more label is used here: **AGENT** marks
what the agent that wrote the number repair read or counted and the author of
this file did not re-read.

---

## G-160 — `tml build` and `tml run` lose the entry point of a one-line program, intermittently

**Evidence.**
- MEASURED: one source file whose whole content is an empty `main`, built 40
  times with `--no-cache` and 40 times with `--no-cache --stage=parser:cpp`,
  the two interleaved. The entry point was missing in 8 of the 40 default
  builds and in none of the 40 others. No other failure in either set.
- MEASURED: on fresh one-line files, 12 or 16 builds per setting: default
  options 0 of 12 and 1 of 16; `--emit-ir` 5 of 12; `--no-cache` 3 of 12;
  `tml run` 2 of 12. Building the same file six times gives both outcomes for
  most files, so the outcome does not depend on the file.
- MEASURED: the IR of a failing build and of a passing build of the same
  program differ in two places. The failing one has
  `define void @""() inlinehint {` where the passing one has
  `define void @tml_main() inlinehint {`, and it has no C entry point
  (`define dso_local i32 @main(...)`). The objects are 5,529 and 5,611 bytes.
  The link then stops with `lld-link: error: undefined symbol: main`.
- CODE: the C entry point is emitted only when a function named `main` exists
  (`compiler/src/codegen/mir_codegen.cpp`, `emit_main_wrapper`), so an empty
  name explains both differences.
- DOC: the default parser stage of `tml build` and `tml run` is the front-end
  executable of the frozen self-hosted compiler (G-138).

**Impact.** For a user of the default path, about one build in five of the
smallest possible program fails with a linker message that says nothing about
the cause. INFERRED: it is one more symptom of G-138, where the same
executable returns different bytes for the same file; there it damaged the
path of an import, here the name of a function.

**Confidence.** High for the measurement. Medium for the attribution: the
only evidence is that the failure disappears with `--stage=parser:cpp`.

**State.** Out of the default path since v0.3.95: the compiler's own parser
is the default of the two commands, and
`compiler/tests/cli/default_parser.sh` builds this program twenty times (17
of 20 linked on v0.3.94, 20 of 20 now). The front-end executable itself is
unchanged, so the loss can still occur with `--stage=parser:tml`.

---

## G-161 — `tml build` linked only from the repository root (repaired in v0.3.93)

**Evidence.**
- MEASURED: before the repair, `tml build` started inside
  `compiler/tests/cli/fixtures/build_manifest/` failed at the link step. With
  the first cause removed the link reached a driver that refused
  `/DEFAULTLIB:crypt32`.
- CODE: the C compiler wrapper, the runtime source, the runtime library
  (`compiler/src/cli/builder/compiler_setup.cpp`), the linker and the archiver
  (`compiler/src/backend/lld_linker.cpp`) were looked up relative to the
  current directory, then in absolute paths that exist on no current machine.
  Outside the root the compiler fell back to the text `zig cc`, which
  `quote_command` then quoted as one argument.
- MEASURED after the repair: from inside the fixture, a debug build and a
  `--release` build exit 0 and each executable runs
  (`compiler/tests/cli/unknown_options.sh`, 39 of 39).

**Impact.** A project in its own folder could not be built with a compiler
that lives in the repository layout. The tests never showed it: they start
from the root. The installed layout was not tested.

**State.** Repaired: the candidates relative to the current directory stay
first, candidates found from the running executable follow. Not exercised:
the Linux branch of that lookup and the archiver lookup (G-162).

---

## G-162 — A library build is linked as an executable (repaired in v0.3.95)

**Evidence.**
- MEASURED on v0.3.93: `tml build src/main.tml --lib-type=lib` fails with
  `undefined symbol: tml_str_realloc` and `tml_str_alloc_with_cap`, both
  referenced from `str_append`. The result is the same from the repository
  root and from inside the fixture folder.
- MEASURED on 2026-12-05 (`.sandbox/x95_outdir3.log`): the same for
  `compiler/tests/cli/test_out_dir_fixture.tml`, with `println` as a third
  undefined symbol. With `--legacy` the library is written, and with
  `--emit-header` the header too (`.sandbox/x95_outdir4.log`).
- CODE: the default build pipeline (`run_build_with_queries`,
  `compiler/src/cli/builder/build.cpp`) sets the link output to an executable
  whatever `--lib-type` says, adds the runtime objects only for an
  executable, and never reads the header option. The older pipeline
  (`run_build_impl`, reached with `--legacy`) implements static and dynamic
  libraries, rlib archives and the header. The dependency resolver already
  calls the older one to build rlib dependencies.
- GIT: the shell test of these builds, `compiler/tests/cli/test_out_dir.sh`,
  pointed at a file under `packages/compiler/`. The last commit that touches
  that folder is `611064f3` (2025-12-29), and nothing runs the shell tests.
  No check has covered a library build since then.

**Impact.** Through the default path `tml build --lib-type=lib` produced no
library and `--emit-header` no header. Since when is not dated.

**State.** Repaired in v0.3.95: the default pipeline hands a build whose
output is not an executable, or that asks for a header, to the older one,
which now refuses a `--stage=<name>:tml` request instead of ignoring it.
`test_out_dir.sh`, rewritten for the present layout, passes 7 of 7 (0 of 7
before the two repairs of that version, see G-182). Run: a static library,
with and without a header, from the repository root. Not run: a dynamic
library, an rlib, the `[lib]` form of a manifest build, and a library build
from inside a project folder (the archiver lookup of G-161 is exercised from
the root only).

---

## G-163 — A damaged `[workspace` header is not reported

**Evidence.** CODE: the workspace root is the nearest ancestor `tml.toml`
whose text contains `[workspace]` (`compiler/src/package/package_registry.cpp`,
`find_workspace_root`). A header with a missing bracket does not match, so the
file is not taken as a root and the early manifest check of v0.3.93 does not
read it. Not run.

**Impact.** The one manifest error that still passes silently for the
commands that do not read the manifest of the current folder (`check`, `run`,
`fmt`). `build`, `update`, `deps`, `install`, `cv`, `add` and `remove` do
report it.

**State.** Recorded only.

---

## G-164 — Absolute paths of a developer machine in the tool lookup

**Evidence.** CODE: `compiler/src/cli/builder/compiler_setup.cpp` still lists
absolute candidates on a drive and folder that belong to an earlier
development machine. They match nothing on the current one.

**Impact.** None today; they are dead entries.

**State.** Left in place by v0.3.93, which adds the lookup from the
executable.

---

## G-165 — What `alloc` reserves depends on the width of its argument

**Evidence.**
- CODE: with an `I32` argument `alloc` reserves that many 4-byte items; with
  an `I64` argument it reserves that many bytes
  (`compiler/src/codegen/llvm/builtins/mem.cpp:39-61`).
- DOC: `docs/specs/13-BUILTINS.md` gave one signature, `alloc(size: I32)`,
  described as "allocate size bytes".
- GIT: since v0.3.90 (`748aecbc`, 2026-07-23) a bare integer literal is `I64`.
  `alloc(5)` therefore went from 20 bytes to 5, with no diagnostic.
- AGENT: 223 `alloc` calls in the compiler tests and the libraries; every
  argument is a bare literal or an `I64` value. 30 calls in tests reserved
  less than the code then used: 12 in
  `compiler/tests/compiler/misc/sync.test.tml` and 18 in seven files of
  `lib/core/tests/slice/`. 153 calls are right. No under-sized call is in a
  library source.

**Impact.** Silent writes past the end of a heap block in 8 test files.
INFERRED: part of the memory errors of those files in the full run (file 10).

**State.** The 30 calls and the spec text are corrected with v0.3.94. The
rule is unchanged. Whether `alloc` should have one meaning whatever the width
is a question for the owner (row 24 of `llm-council/STATUS.md`).

---

## G-166 — Fifteen slice test files counted elements where the compiler counts bytes

**Evidence.**
- GIT: `ptr_offset` on a `*Unit` pointer counts bytes since `22e54c8f`
  (2026-04-15). The slice test files were last changed on 2026-03-28
  (`f56e75d8`).
- AGENT: 159 calls in 15 files of `lib/core/tests/slice/` passed an element
  index. Two of the files said so in a comment ("defaults to i32 element
  stride").
- MEASURED (file 10): 14 of the 15 files did not pass in the full run of
  v0.3.92, with timeouts, access violations and failed assertions. The
  fifteenth, `slice_split_first_last`, checks only whether a result exists and
  passed.

**Impact.** These tests stopped testing what they describe in April and
nothing reported it: tests written against one meaning of a builtin kept
compiling under another.

**State.** Corrected in the sources with v0.3.94.

---

## G-167 — `ptr_offset` on `ref T` counts elements in one generator and bytes in the other

**Evidence.** AGENT, read in code: the AST generator scales the offset by the
element size for a `ref T` (`compiler/src/codegen/llvm/builtins/intrinsics.cpp`,
about line 1612); the MIR generator does not. The helpers of
`lib/core/tests/slice/slice.test.tml` call
`ptr_offset(s.data, (i * 4) as I32)` on a `ref I32`. Not run.

**Impact.** The same source addresses a different byte depending on which
generator compiles the file, and the generator is chosen file by file (G-110).

**State.** Recorded only. `slice.test.tml` was left as it is.

---

## G-168 — `mem.test.tml` and `memory.test.tml` are the same file

**Evidence.** MEASURED: the two files of `compiler/tests/compiler/memory/`
were byte-identical before the correction of G-165.

**Impact.** One test counted twice.

**State.** Both corrected in the same way; the duplicate was not removed.

---

## G-169 — Library structs with the same name collide in the code generator

**Evidence.**
- CODE: two library files declare a struct named `ConnectionPool`,
  `lib/std/src/http/client/conn_pool.tml` and `lib/std/src/db/driver/pool.tml`.
- CODE, a text scan of the library sources for declarations that start a
  line: 29 struct or enum names are declared by two or more library files.
  Among them `Layout` (`lib/core/src/alloc/layout.tml`,
  `lib/std/src/ia/tensor/shape.tml`), `App` (`lib/std/src/cli.tml`,
  `lib/std/src/http/app/app.tml`), `Arena` (`lib/core/src/data/arena.tml`,
  `lib/std/src/http/app/arena.tml`), `Ordering`, `Range`, `Duration`,
  `Response` and `Timestamp`. The scan does not see a declaration that is
  indented or generated.
- AGENT, read in code: the registries of the AST generator are keyed by the
  bare name. The struct registry keeps the first layout it sees
  (`compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:52`), the method
  registry keeps the last (`compiler/src/codegen/llvm/decl/impl.cpp:406`). The
  LLVM symbol names do not collide.
- AGENT, from an IR dump: in batch mode the library scan that is done once
  does not cover `std::db`. It captures the `std::http` layout,
  `{ i64, i64, i64 }`. A database test file then scans `std::db` itself, which
  registers that module's methods, while the restored state keeps the struct
  of the other module.
- MEASURED by the agent: the two connection-pool test files of the database
  library failed to compile in batch mode with a 64-bit value against a 32-bit
  slot (K001), and pass with the repair, with batch mode on and off.
- MEASURED in the second full run (2105 files, `.sandbox/full_run_2.log`):
  the log line of the repair names four colliding names in 38 test units.
  `Layout` in the 28 files of `lib/std/tests/ia/`, `App` in the 6 `cli_*`
  files of `lib/std/tests/cli/`, `ConnectionPool` in 3 files and `Arena` in
  `lib/core/tests/arena/arena`. Against the run of v0.3.92: 19 of the 28
  tensor files crashed or ran out of time and now pass; `arena` and
  `cli_positional` did not compile and now pass; the two database pool files
  pass.
- MEASURED in the same run: four other `cli_*` files that did not compile now
  compile and crash while running, three of them with invalid-free reports.
  `cli_basic` joined them once its duplicated test name was corrected
  (G-178). These files had never run.

**Impact.** A type is laid out by one module's declaration and its methods
come from the other's. It is the bare-name agreement of G-111 failing in
practice.

**State.** A narrow repair is part of v0.3.94. The captured state records
which files declare each type name. A name is left out of the restored state,
and registered from the module the test file loads, only when three things
hold: a loaded module declares the name in its own source; that module is one
the file's own library scan will process; and none of the recorded files is
that module's file. One log line per file names what was left out.

A directory module is loaded as one text, its `mod.tml` followed by the other
files of its directory, under the path of `mod.tml`
(`compiler/src/types/env_module_load.cpp`,
`compiler/src/types/env_module_load_decls.cpp`). So one declaration can be
recorded under two paths. The rule also keeps a name when every recorded file
and a file of the scan are such a pair: the same directory, and one of the
two is `mod.tml`.

Three earlier forms of the rule passed the database files and were wrong:
- The first left out every name declared by two modules. That was about 70
  names (`List`, `HashMap`, `Range`, `Ordering`), and `List[I64]` stopped
  compiling. Reverted by the agent.
- The second compared file paths taken from the module registry. It also
  left out `DateTime`, which one library file declares
  (`lib/std/src/time/datetime.tml`). An independent review of the diff
  pointed at the risk behind it, a name left out and never registered again;
  the rule was then tied to the scan's own choice of modules.
- The third compared the two paths for equality only. It is the form the
  second full run used. It left names out in 26 units where nothing collides
  (`Database`, `Pipe`, `BufferView`, the subprocess types and others),
  because of the two paths of a directory module. No result changed for it.
  With the pair rule added, the 66 files concerned were run again: the 38
  units of the four real pairs still print their line, the other 26 print
  none, and 65 files give the same kind of result as in the full run (pass,
  does not compile, fails while running). The 66th is `cli_basic`.

Not covered:
- Seven tensor files still do not compile, with the message they had before
  the repair: the `duplicate` method of the tensor library's `Layout` is
  undefined (`autograd_backward`, `autograd_extra`, `optim_clip`,
  `optim_sgd`, `train_checkpoint`, `train_dataloader`, `train_dataset`).
  MEASURED in both full runs; not traced.
- The other 25 names that two library files declare did not show in the run.
  Nothing was checked for them.

Not covered, by reading the code:
- A file that imports both modules still gets the type that was registered
  first, and the symbols of its methods are then named after one module.
  That needs module-qualified type names throughout the code generator; it is
  not filed as a task.
- A type registered only by the first pass of the one-time scan has no record
  of its file, so it is never left out.
- A generic instantiated over a left-out name is not left out with it. No
  library source instantiates one over `ConnectionPool` today (AGENT); the
  other three names were not checked.
- Library code already written out as text for the other declaration is
  restored unchanged.
- A directory whose `mod.tml` and another of its files declare the same name
  is judged one declaration, and the captured entry is kept.

---

## G-170 — A template literal inside an inline `map_err` closure is freed while in use

**Evidence.** AGENT, read in code: when `map_err` is given a closure inline,
the `Str` produced by a template literal is registered as a temporary
(`compiler/src/codegen/llvm/expr/method_outcome.cpp`, about line 1665), stored
as the payload of the result a few lines later, and freed at the end of the
statement. Not confirmed by a run by the author of this file.

**Impact.** A dangling string inside an `Err` value.

**State.** Recorded only.

---

## G-171 — An untyped `and_then` closure on an `Outcome` leaves the error type empty

**Evidence.** AGENT, read in code: for `x.and_then(do(_u) Ok(5))` the checker
has no error type for the closure's result
(`compiler/src/types/checker/expr_call.cpp`, about line 742;
`types_checker.cpp`, about line 447), and the generator reads it
(`compiler/src/codegen/llvm/expr/method_outcome.cpp`, about line 1194). Not
confirmed by a run by the author of this file.

**State.** Recorded only.

---

## G-172 — The number repair leaves two questions about the language open

Both are cases of row 20 of `llm-council/STATUS.md` (integers of different
widths mixed without a conversion) and neither was decided by the repair.

1. A bare bound of a range does not take the type of the other bound. In
   `lib/test/src/property.tml` two loops over `0 to n` with a 32-bit `n` have
   a 64-bit counter, which was stored into 32-bit fields. The four stores were
   corrected in the source with an explicit `as I32`.
2. A bare number as the receiver of a method that exists only for 32-bit
   integers is a 64-bit number under the rule of v0.3.90. One test file
   (`compiler/tests/compiler/types/primitive_methods.test.tml`) called such
   methods on bare numbers and was corrected in the source.

**State.** `docs/specs/04-TYPES.md`, section 2.1.1, describes today's
behaviour and marks both as open.

---

## G-173 — The build tool offered to assistant sessions cannot report its own result

**Evidence.**
- MEASURED: at 11:01 the MCP tool `project_build` returned "Connection closed"
  twice. The binaries on disk were rewritten at 11:01:03 and report the new
  version; a direct run of `scripts\build.bat` two minutes later found nothing
  left to compile for the compiler.
- CODE: `scripts/build.bat` stops `tml_daemon.exe`, the process that serves
  those tools, as its first step.

**Impact.** A session that is told to stop when the build fails stops,
although the build succeeds. The `/verify` skill names this tool.

**State.** Not repaired. Builds are started with the script directly.

---

## G-174 — The pre-commit format check does not run on this machine

**Evidence.** MEASURED: every commit of 2026-12-05 that staged C++ printed
`clang-format not found, skipping format check`. No `clang-format` is on the
path or under `build/llvm/bin`.

**Impact.** The C++ committed on this branch has not been through the format
check. A check on the server, if one is switched on again, would be the first
to see it.

**State.** Recorded only.

---

## G-175 — Three slice test files still fail with the data corrected

**Evidence.** MEASURED by the agent, after the corrections of G-165 and G-166:
13 of 16 slice test files pass. `slice_split_pred` and `slice_splitn` still
end with an access violation, as in the full run of v0.3.92.
`slice_binary_search_by_key` no longer crashes; it runs into the 10-second
limit. Not traced. INFERRED by the agent: the search does not end on that
input.

**Impact.** Three library functions whose tests could not say anything while
the test data was wrong may have defects of their own.

**State.** Recorded only.

---

## G-176 — A library type named in an annotation without an import is accepted, and its methods have no type

**Evidence.** MEASURED by the agent: `let it: MaybeIter[I64] = m.iter()`
without `use core::types::option::MaybeIter` passes the check of the
annotation; `it.next()` then has the unit type, and the error (T056) appears
at the place where the result is used. The same was noted in v0.3.92 for
`Maybe::iter()`.

**Impact.** The message points at the wrong line and does not name the
missing import.

**State.** Recorded only. The regression test of `Maybe::iter` imports the
type.

---

## G-177 — A value held in a `Maybe` is not dropped

**Evidence.**
- MEASURED on the build of v0.3.94, three runs of one probe
  (`.sandbox/probe_maybe_drop.tml`, built with
  `tml build --stage=parser:cpp --no-cache`): a local value of a type with a
  destructor prints its `drop` line at the end of the function; the same value
  inside a local `Maybe`, built with `Just(...)`, never does. Exit code 0 in
  each run.
- MEASURED by the agent, three runs of its own probe
  (`.sandbox/x0w_iter_drop.tml`): a local `Maybe[List[I64]]` leaves its buffer
  allocated (two leaks reported at exit). That probe was written to answer a
  review question about `Maybe::iter()`: the methods of `Maybe` that the
  generator writes inline take their receiver by value and do not consume it,
  so `iter()` copies the `Maybe` into the iterator and the original stays
  usable.
- Not checked: a `Maybe` that is a field, an `Outcome`, other enums.
- Seen in the same three runs and not traced: the memory tracker reports one
  leak of 13 bytes, which is the length of the one line the probe formats
  with a template literal.

**Impact.** A lock guard, a file handle or a buffer kept in a local `Maybe`
is released only when the process ends. The inline methods are safe only
while that is so: once the payload is dropped, a method that copies its
receiver without consuming it frees the payload twice.

**State.** Recorded only. Older than v0.3.94. A repair has to settle who
owns the payload in the inline methods in the same change.

---

## G-178 — A function declared twice in one file gives a warning, then invalid IR

**Evidence.**
- CODE: `lib/std/tests/cli/cli_basic.test.tml` declared
  `func test_app_parse_no_args` twice, at lines 91 and 132: two different
  tests under one name.
- MEASURED in the second full run (`.sandbox/full_run_2.log`): the generator
  logs a warning, "has LLVM name collision with ... (already generated). The
  function body will be skipped", and LLVM then refuses the file: "invalid
  redefinition of function `tml_test_thunk_..._test_app_parse_no_args`"
  (K001).
- The file did not get that far in the run of v0.3.92. It stopped earlier, at
  a type mismatch that came from the `App` collision of G-169.

**Impact.** The checker does not report the second definition of a function.
The author gets an LLVM error about a name they did not write, with no source
line.

**State.** The second test is renamed in v0.3.94, so that the file can run.
The missing diagnostic is recorded only.

---

## G-179 — A function name that several modules declare is resolved by the order of the module table

**Evidence.**
- CODE: `gen_call_user_function`
  (`compiler/src/codegen/llvm/expr/call_user.cpp`) chooses the module of a
  library function called by its bare name in a loop over the table of loaded
  modules, which is an unordered map. It takes the first module that has a
  function of that name with the same number of parameters and the same
  "generic or not" as the checked signature. The import that brought the name
  into the file is not consulted.
- CODE, a text scan of the library sources: 80 function names are declared by
  two or more library files with the same number of parameters, among them
  `encode` and `decode` (13 files each), `select` (6), `size_of` and
  `align_of` (3 each).
- MEASURED on the build of v0.3.94:
  `lib/core/tests/simd/i32x4_ops.test.tml` has
  `use core::simd::i32x4::{I32x4, select}` and calls `select(mask, a, b)`.
  The call is emitted to `core::simd::f64x2::select`, with that function's
  parameter types in the symbol name and the `i32x4` values as arguments. The
  symbol is not generated and LLVM refuses the file (K001): in the full run,
  and in six runs of the file, three with the captured library state and
  three without.
- MEASURED by the agent with a temporary log line, read by the author of this
  file (`.sandbox/x94_i32x4_fp1.log`): at that call the table holds 73
  modules; six of them have a `select` and the loop meets them in the order
  `core::simd::f64x2`, `core::simd::i8x16`, `core::simd::i32x4`, `core::simd`,
  `core::simd::f32x4`, `core::simd::i64x2`. The first one matches and is
  taken. For the same call, the environment's own lookup of the imported name
  answers `core::simd::i32x4::select`.
- In the run of v0.3.92 this file compiled and then crashed while running
  (access violation). Which function that build called was not measured: the
  old compiler is not at hand.
- AGENT, read in the diff: the repair of v0.3.94 does not change this loop,
  nor the signature the checker hands to it for this call.

**Impact.** Which function a call reaches depends on which modules happen to
be loaded and on their order in a hash table. A change anywhere in the
compiler that loads one module more or less can move a file between "works",
"crashes while running" and "does not compile". This file went from the
second to the third between v0.3.92 and v0.3.94. It is the bare-name
agreement of G-111 again, for functions this time.

**State.** Recorded only. The candidate repair asks the file's imports first
(`resolve_imported_symbol`) and keeps the loop as the fallback. It changes
the callee of every call to such a name, so it needs a full run of its own.

---

## G-180 — The router keeps the address of strings that are freed when `insert` returns

**Evidence.**
- CODE: `lib/std/src/http/router/router.tml` keeps its tree in raw memory. A
  node stores its prefix and its parameter name as the address of a `Str`
  (`node_new` writes `prefix as I64`, `node_set_param_name` writes
  `name as I64`). `insert` makes these strings as local bindings,
  `let static_text: Str = "/" + segment` and
  `let param_name: Str = str::substring(...)`, and hands them over.
  `node_destroy` frees the nodes and their child arrays, not the strings.
- CODE: the generator frees a heap `Str` bound by a `let` when the scope of
  the binding ends (`llvm_ir_gen_stmt_let.cpp`, with `is_heap_str_producer`
  in `llvm_ir_gen_stmt.cpp`: a concatenation that is not all literals, or a
  call to a function marked `@allocates`, which `substring` is). A cast of
  the string to `I64` does not move it out of the binding.
- MEASURED, the IR of `insert` in the debugging agent's dump
  (`.sandbox/x94_router_uaf.ll`), counted by the author of this file: three
  calls to `tml_str_free`, one right after `node_set_param_name` and two
  right after `insert_static_child`.
- MEASURED on the build of v0.3.94, a probe written by the debugging agent,
  built and run by the author (`.sandbox/x94_router_uaf.tml`, three runs each
  way): as it is, the word the tree kept is an address and not the text, and
  `find_in_tree` and `Router.find` answer "not found" for the route just
  added; with `TML_ALLOC_QUARANTINE=4096`, which makes the runtime hold freed
  blocks back, the text is intact and both find the route.
- MEASURED on the same build, the three router test files that failed in a
  full run, three runs each way (`.sandbox/x94_router_plain_table.txt`,
  `.sandbox/x94_router_quar_table.txt`): as it is, `router_basic` and
  `router_params` fail at their first lookup and `router_mixed` aborts on an
  invalid free; with the variable, `router_basic` passes three times of three
  and the other two are stopped by the runtime's own report, "double free of
  ... detected by TML_ALLOC_QUARANTINE".
- CODE, for that double free: a lookup pushes the parameter name of the node,
  the same address, into the `List[Str]` of the `RouteMatch` it returns.
  INFERRED: the second free comes from that list.
- MEASURED in the run of v0.3.92 (file 09): `router_params` and
  `router_mixed` crashed with heap corruption and `router_basic` passed. In
  the second full run `router_basic` fails at an assertion and is one of the
  eight files that got worse; the assertion is at line 50 there and at line
  28 in nine later runs of the file. The other two router test files
  (`router_split`, `router_wildcard`) failed in neither run.
- GIT: `router.tml` last changed on 2026-04-11 (`5ac50102`); the two
  generator files last changed in the commit of v0.3.92. v0.3.93 and v0.3.94
  touch none of the three.
- Not established: why `router_basic` passed on v0.3.92. INFERRED: a lookup
  compares the bytes of a freed block, and whether they are still there
  depends on what the allocator did with the block in between.
- CODE: comments in `router.tml` explain several early casts to `I64` as
  protection against "register clobbering". INFERRED: what their author met
  was this automatic free. A string that is cast at once is never bound as a
  `Str`, so it is never freed.
- AGENT, seen once and not traced: an interpolated string made of one plain
  `Str` variable (`"{rp}"`) was followed by a `tml_str_free` of that
  variable, which the expression does not own.

**Impact.** `std::http::router` is the route table of the HTTP library:
`std::http` exports `Router`, and `std::http::app` builds its routes with the
same `insert`. A lookup reads freed memory, so a route is found or missed
depending on the state of the heap, and a lookup with parameters can free a
string twice. The compiler accepts the cast of an owned string to an integer
without a diagnostic, so nothing warns the author of such code.

**State.** Recorded only. Not caused by v0.3.94 and not repaired in it. The
repair belongs in the library: the tree owns copies of the strings it keeps
and frees them in `node_destroy`, and a lookup hands out its own copy of a
parameter name.

---

## G-181 — Two ORM test files of `std::db` free a block twice

**Evidence.**
- MEASURED on the build of v0.3.94, `db_orm_decorators` and `db_orm_entity`
  run as a pair, three runs with `TML_ALLOC_QUARANTINE=4096`
  (`.sandbox/x94_db_quar_table.txt`): both are stopped in each run by the
  runtime's report, "double free of ... detected by TML_ALLOC_QUARANTINE".
- MEASURED on the same build without the variable. What the double free does
  depends on what else is in the test program:

  | Run as | `db_orm_decorators` | `db_orm_entity` |
  |---|---|---|
  | the pair alone, 3 runs | heap corruption 3 of 3 | passes 3 of 3 |
  | a group of ten files, 6 runs | fails 6 of 6 (heap corruption 4, time limit 2) | heap corruption 2 of 6 |
  | the whole folder, 33 files, 4 runs | passes 4 of 4 | passes 4 of 4 |
  | the second full run | heap corruption | heap corruption |

- MEASURED on v0.3.92 (G-136): both crashed with heap corruption in one of
  four runs of the folder, and both passed in the full run.
- MEASURED, the folder as a whole, four runs on the build of v0.3.94
  (`.sandbox/x94_db_suite_table.txt`): the same five files fail in each run.
  Two do not compile (`db_orm_relations_integration`,
  `db_orm_relations_phase4`), `db_convenience` and `db_orm_entity_phase2`
  fail an assertion, `db_ddl` crashes with heap corruption. The four runs of
  v0.3.92 gave 10, 12, 7 and 7 failing files.
- Not traced: which block is freed twice, and whether the second free is
  written by the library or by the code the compiler emits to drop a value.
  Both files build their values through chained methods that take and return
  a struct with `Str` fields (`EntityMeta::new(...).column(Column::text(...))`).

**Impact.** Whether these two files pass depends on which other files are
compiled into the same test program, and it also moved between the second
full run and four later runs of the same folder. A full run, a folder run and
a run of the file alone can disagree. It is the variation of G-136 with a
mechanism, for two of its files.

**State.** Recorded only, not traced. The two files are among the eight that
passed in the full run of v0.3.92 and failed in the second one; the folder
run above is the like-for-like comparison with G-136.

---

## G-182 — The default `tml build` fails for every program with two or more functions (repaired in v0.3.95)

**Evidence.**
- MEASURED with the compiler of 2026-07-17 kept in `build/release/bin`
  (v0.3.67), `.sandbox/x95_twofunc.log`: a file with two functions and no
  string (`helper` returns 7, `main` returns `helper() - 7`) built with
  `tml build <file> --stage=parser:cpp` stops with
  `CGU 0 compilation failed ... [K001] ... use of undefined metadata '!1'`
  at the line `%a_len_hdr = load i64, ptr %a_len_p, !range !1`, for both
  units, on two builds out of two. The same command with `--no-cache` exits
  0.
- MEASURED on the working tree of v0.3.95 before the repair
  (`.sandbox/x95_outdir.log`, `.sandbox/x95_outdir2.log`): the same error for
  `compiler/tests/cli/test_out_dir_fixture.tml` (three functions), with the
  compiler's own parser and with `--stage=parser:tml`, on the first build and
  on the rebuild; exit 0 with `--no-cache`. The unit that holds only the two
  arithmetic functions fails like the unit that holds `main`.
- CODE: without `--no-cache`, a module with two or more functions is split
  into code-generation units (`compiler/src/cli/builder/build.cpp`, both
  build functions), each written by `MirCodegen::generate_cgu`. Every unit
  starts with the same preamble (`emit_preamble`,
  `compiler/src/codegen/mir_codegen.cpp`), which defines the helper
  `str_append`; that helper attaches `!range !1` to the loads of a string's
  length and capacity. Only the whole-module generator,
  `MirCodegen::generate`, defined `!1`.
- GIT: the range metadata and its uses came with `90c9ddf4` (2026-04-17);
  the per-unit generator is older (2026-02-09).
- CODE: `tml run` and `tml test` never split a module this way; the split
  exists only in the two build functions.
- MEASURED after the repair, same log: the two-function file builds with the
  default options, twice (first build and rebuild from the cache), and the
  program exits 0.

**Impact.** From 2026-04-17 to v0.3.94, `tml build <file>` with its default
options failed for any program with two or more functions, whatever the
program did. The message blames the compiler and names no source line.
`--no-cache`, `--emit-ir` and `tml run` do not reach the failing step, and a
program whose only function is `main` is not split. No test covered it: test
files are not built through `tml build`, the two programs of
`compiler/tests/cli/unknown_options.sh` have one function each, and the shell
test that builds a three-function program had not been able to run since
December 2025 (G-162).

**Confidence.** High. Not measured on any version between the two that were
run.

**State.** Repaired in v0.3.95: one function,
`MirCodegen::emit_module_metadata`, writes the identification and the range
entries for both generators. `compiler/tests/cli/default_parser.sh` builds a
three-function program through the default path twice.

---

## G-183 — `--stage=<name>:tml` is accepted for four stages that have no TML implementation

**Evidence.**
- CODE: `is_valid_stage_name` (`compiler/src/query/query_context.cpp`)
  accepts `lexer`, `parser`, `typechecker`, `hir`, `mir` and `codegen`, and
  `tml build`, `tml run` and `tml test` accept `tml` or `cpp` as the
  implementation of any of them.
- CODE: the stage map is read in two places only, both in
  `compiler/src/query/query_core.cpp`: the token provider (stage `lexer`) and
  the parse provider (stage `parser`). A search over `compiler/src` finds no
  other reader.
- CODE: when the parser stage is `tml` and the front-end executable exits
  with an error and prints nothing, the compiler's own parser is used without
  a message (already in G-138).

**Impact.** `--stage=typechecker:tml`, `--stage=hir:tml`, `--stage=mir:tml`
and `--stage=codegen:tml` are accepted and change nothing. Since v0.3.93 the
commands refuse the options they do not know; this one is known and ignored
for four of its six names. Read in the code, not run.

**State.** Recorded only. v0.3.95 refuses a `tml` stage on the builds that go
through the older pipeline (library output, `--emit-header`, `--legacy`),
where no stage is read at all.
