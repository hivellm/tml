# 09 — The full test run of 2026-12-05: a baseline, file by file

**Question this file answers:** what does the whole test suite look like on
the committed compiler (v0.3.92), which files do not pass and with which
signature, and what can and cannot be concluded from one such run?

**Short answer.** 2086 test files, 1711 pass, 374 do not, in 75 minutes. 95 of
the 374 are in folders outside the product (68 of them in `compiler-tml`,
which was taken out of the workspace in July and is still scanned). In the
compiler's own tests and the `core`, `std` and `test` libraries, 279 of 1985
files do not pass: 126 do not compile and 153 compile and then crash, time out
or fail an assertion. The largest single family among the files that do not
compile is the integer-literal width defect of v0.3.90 (37 files). The
run-time results are not stable: the same suite run again on the same binary
gives a different list. The list of known failures kept in the repository
covers 24 of the 374 files. And the suite does not exercise the default path
of `tml build` and `tml run`, which fails on the most common form of import.

**How this was done.** One run, on 2026-12-05 from 06:58:26 to 08:13:52, of
`tml test --no-fail-fast --no-cache --no-color` from the repository root,
with the debug build of the compiler made from commit `8177baee` (v0.3.92) and
the tree at `92affeeb`, on Windows 11. The log was classified with a throwaway
script kept outside the repository; its rules are the "signature" columns of
the tables below. Every file that did not pass is listed in
[10-full-run-file-list-2026-12-05.md](10-full-run-file-list-2026-12-05.md).
Labels as in the README: **MEASURED**, **CODE**, **GIT**, **DOC**,
**INFERRED**.

**What a class is.** A class is assigned from the first error the runner
printed for a file. It names a signature, not a cause. Two files of one class
can have different causes, one cause can appear in several classes, and a
file can show a second error once the first is fixed.

---

## G-130 — The totals, and how they were checked

**Evidence (MEASURED).**
- The runner's own totals: `Tests: 2086`, `Passed: 1711`, `Failed: 317`,
  `Crashed: 57`, `Compile errors: 153`, `Skipped: 1`, duration 4,524,742 ms,
  exit code 1.
- "Tests" counts files, not test functions: a replica of the runner's
  discovery and grouping rules finds 2086 files in 178 suites, the same two
  numbers the first line of the log prints.
- 374 files did not pass (317 + 57). The runner prints a line for 283 of them.
  The other 91 sit inside 37 units that did not build (6 suites and 31
  single-file units), for which it prints one line per unit. The replica names
  those 91 files; with them the per-file list adds up to 374.
- 207 of the 374 did not compile or link; 167 compiled and failed at run time.

**Confidence.** High for the counts. The per-file identity of the 91 rests on
the replica matching the runner; both totals match.

---

## G-131 — A quarter of the failures are outside the product

**Evidence (MEASURED).**

| Area | Files | Did not pass |
|---|---|---|
| `compiler/tests` | 269 | 32 |
| `lib/core` | 804 | 76 |
| `lib/std` | 882 | 164 |
| `lib/test` | 30 | 7 |
| **Product** | **1985** | **279** |
| `compiler-tml` | 69 | 68 |
| `lib/coverage` | 11 | 9 |
| `lib/postgresql` | 9 | 7 |
| `tools/ir_diff` | 6 | 6 |
| `lib/backtrace` | 4 | 3 |
| `lib/chart` | 2 | 2 |
| **Everything else** | **101** | **95** |

- The 68 `compiler-tml` files fail with T027: they import their own package,
  and the package is not available. The root `tml.toml` says why: on
  2026-07-20 `compiler-tml` was taken out of the workspace members and "must
  not be mapped by tests, docs, coverage, or package discovery".
- The 7 `lib/postgresql` and 2 `lib/chart` files fail at link time: the
  symbols of the native libraries (`PQconnectdb`, `chart_create`, ...) are
  undefined.
- `lib/coverage` is a workspace member; 9 of its 11 files do not pass.
  `tools/ir_diff` has no passing file.

**Impact.** The figure to follow for the compiler and the libraries is 279 of
1985 (14%). The 95 say something else: nothing keeps these packages working.

---

## G-132 — Test discovery ignores the workspace and takes files that are not tests

**Evidence.**
- CODE: `discover_tests` (`compiler/src/testing/testing_discovery.cpp`) walks
  the whole tree. It skips eight directory names (`.git`, `build`, `gcc`,
  `llvm-project`, `.sandbox`, `third_party`, ...) and the folders `errors/`
  and `pending/`. It does not read the workspace. A test is any `.test.tml`
  file, or any `.tml` file under a directory named `tests`.
- MEASURED: three discovered files are not `.test.tml` files:
  `compiler/tests/lint/alloc_size_negative.tml` and `alloc_size_positive.tml`
  (inputs of the lint tests; both fail, and they are the whole
  `compiler/lint` suite), and `compiler/tests/cli/test_out_dir_fixture.tml` (a
  program with a `main`, the input of a shell test).
- MEASURED: the 68 `compiler-tml` files of G-131.

**Impact.** 70 of the 374 failures come from files the runner should not have
compiled. Any fixture program placed under a `tests` directory becomes a test.

---

## G-133 — The files that do not compile, by signature

**Evidence (MEASURED).** 207 files. Counts for the whole tree; the product has
126 of them.

| Class | Files | Signature | Where |
|---|---|---|---|
| K | 68 | T027, own package not found | `compiler-tml` |
| A | 30 | IR: a 64-bit value where 32 bits are expected (two the other way) | `compiler/compiler` 11, `core` 13, `std` 5, `test` 1 |
| C | 4 | IR: call to an undefined function named `..._new_I64` | class constructors in `compiler/compiler` |
| E | 3 | T051 on `9223372036854775808` (the I64 minimum written with a minus sign) | |
| B | 35 | IR: type mismatch that is not a width difference | see below |
| D | 21 | IR: call to a function that was never emitted | see below |
| N | 9 | link: native library symbols undefined | `lib/postgresql` 7, `lib/chart` 2 |
| H | 8 | borrow checker: `use of moved value` (7), `cannot borrow` (1) | `std/observable` 3, `std/http` 2 |
| O | 5 | `Binary operator 'comparison' requires matching types, found IpAddr and ()` | `std/net` |
| M | 6 | `Unknown method: eq`, `unwrap`, `next_i32`; `Unknown field: lo` | |
| J | 5 | T056 `expected X, found ()` (4), array type mismatch (1) | |
| J | 5 | IR: `phi {} [ 0, ... ]` (4, `std/http` h2), `store void 0` (1) | |
| I | 3 | unknown variable | |
| L | 2 | lint fixtures (G-132) | |
| F, G, J | 3 | invalid `getelementptr`; no test entry in the object; code generation timed out after 60 s | |

- **A, C and E are one family, 37 files.** The checker does not carry the
  expected type to a literal through most expression forms and records it as
  I64, the default since v0.3.90; the generator then emits 64 bits into a
  32-bit slot. `sum_pair((3, 7))`, `f(Just(7))` and `write_i32(ptr, 42)` are
  enough to trigger it. The cause was read in the code (CODE); for four files
  of `lib/core/tests/option` and `result` a compiler built on 2026-07-17
  compiled what the current one refuses (MEASURED). One file of class A,
  `std/types/outcome_combinators`, was already listed as failing in July, so
  at least that one is older. Task `phase0w` owns the family.
- **B has a few repeated signatures.** `store %struct.RawThread` given an
  `i64`: 10 files (9 of `std/thread`, `std/aio/async_file`). An `i32` passed
  where `core::str::basic::len` expects a pointer: 8 files (all 6 of
  `std/cli`, 2 of `std/http`). An integer stored where a pointer is expected:
  6 files (`core/cache`, `core/pin`, `std/io`, `std/text`). `ptr` where a
  struct is expected, `Relation`: 2 files. The remaining 9 files have 8 other
  signatures.
- **D has three.** Methods of the unit type (`Unit_default`, `Unit_clone`,
  `Unit_debug_string`): 6 files, all of them tests of `()`.
  `Layout::duplicate` of `std::ia::tensor`: 7 files of `std/ia`.
  `assert_gt__I64` / `assert_gte__I32`: 3 files of `lib/test`. Then
  `Specs::duplicate`, `Digest::destroy`, two `...MutexInner::drop` (both in
  the July list) and `TfIdfVectorizer::create`.
- **O, M and four of the T056 share a trait:** a call or an operator on a
  library type resolves to nothing or to the unit type (`found ()`). 15 files.
  Whether they share a cause was not examined.

**Confidence.** High for the counts and signatures. The groupings in the four
bullets are readings of the signatures; only the first has a cause read in
code.

---

## G-134 — The files that compile and fail, and where they are

**Evidence (MEASURED).** 167 files.

| Class | Files | What the runner reports |
|---|---|---|
| R3 | 38 | heap corruption (0xC0000374) |
| R4 | 38 | access violation (0xC0000005) |
| R6 | 18 | process exit code 0xC00000FF |
| R6 | 14 | process exit code 0xC0000409 |
| R5 | 4 | crash after "INVALID FREE" reports of the memory tracker |
| R1 | 30 | file killed at the 10 s limit |
| R2 | 16 | a test over the 100 ms per-test limit |
| R7 | 9 | assertion failed |

112 crashes, 46 timeouts, 9 assertions. The failures are concentrated:

| Suite group | Files | Did not pass | Mostly |
|---|---|---|---|
| `std/ia` | 29 | 28 | 19 access violations, 7 `Layout::duplicate` (G-133) |
| `std/protobuf` | 17 | 16 | 10 heap corruption |
| `std/http` | 161 | 32 | 13 heap corruption |
| `compiler/compiler` | 212 | 25 | 17 of the literal family, 6 timeouts |
| `core/slice` | 25 | 15 | mixed: timeouts, crashes, 3 assertions |
| `std/net` | 65 | 15 | G-133 classes O and M, 6 timeouts |
| `std/thread` | 34 | 15 | 11 of class B |
| `std/db` | 33 | 10 | G-136 and G-137 |
| `core/option` | 28 | 9 | |
| `core/types` | 13 | 8 | |
| `std/cli` | 6 | 6 | class B, one signature |
| `std/observable` | 8 | 6 | |

68 of the 132 suite groups have every file passing.

**Impact.** Two thirds of the run-time failures are crashes, and at least 80
of them (heap corruption, access violation, invalid free) are memory errors
in compiled TML code. They cannot be read one by one from this log: the
runner reports the kind of crash, not where it happened.

---

## G-135 — The list of known failures no longer describes the suite

**Evidence.**
- DOC: `scripts/known-failures.txt` is dated 2026-07-15 (v0.3.54) with
  additions up to 2026-07-22. Its header says that a failure not on the list
  is a regression and blocks the push or the merge. It has 36 entries.
- MEASURED: 24 of the 374 files have an entry with the same test name. Seven
  of those are `compiler-tml` tests, which now fail for another reason (G-131).
  Several others fail with a different error than the one listed
  (`core/slice/slice` is listed for a wrong sum at run time and now stops at
  `use of moved value`).
- MEASURED: 350 failing files are not on the list.
- CODE: no script, hook or compiler source reads the file; it is mentioned
  only in `README.md` and `CHANGELOG.md`. The pre-push hook runs the
  determinism gate, not the suite.

**Impact.** The rule in the header has not been applied for months. As a line
between known debt and new regression the file cannot be used: a per-file
record like file 10 can.

---

## G-136 — The run-time results change from one run to the next

**Evidence (MEASURED).** `std/db` (33 files) was run again alone three times,
the same morning, with the same binary, the same sources and the same
options:

| Run | Started | Did not pass | Differences from the full run |
|---|---|---|---|
| full run | 06:58 | 10 | |
| repeat 1 | 08:27 | 12 | `db_orm_decorators` and `db_orm_entity` also crash (heap corruption); `db_convenience` crashes instead of failing an assertion; `db_orm_entity_phase2` crashes instead of timing out |
| repeat 2 | 08:38 | 7 | `db_orm_lifecycle`, `db_orm_queryset` and `db_query_groupby` pass; `db_orm_entity_phase2` fails an assertion instead of timing out |
| repeat 3 | 08:39 | 7 | the same as repeat 2 |

- Five files change between passing and failing across the four runs.
- `db_orm_entity_phase2` fails in all four, in three different ways: the time
  limit, heap corruption, an assertion.
- Constant in all four: the four files that do not compile, the heap
  corruption of `db_ddl`, and `db_convenience` not passing.
- Between repeat 1 and repeat 2 two library files were edited and restored
  for the check of G-137. Whether that changed what the runner reused from
  its cache was not looked at.

**Impact.** A file that corrupts memory can pass, crash, hang or fail an
assertion depending on the run. One run is one sample: a file absent from
file 10 is not proven healthy, a file present in it may pass the next time,
and a comparison between two runs must expect files to move in both
directions inside the run-time classes. The classes that do not compile are
stable.

**Confidence.** High that the variation exists. Its size across the whole
suite and its cause were not measured: the first needs the full run
repeated.

---

## G-137 — The failures of `std/db` do not need the `@repr` change of v0.3.92

**Why it was checked.** v0.3.92 made `@repr(U8)` narrow the tag of an enum to
one byte. The only library enums that use it are four in `std/db`
(`CompareOp`, `LogicOp`, `SortDir`, `RelationType`), plus `Ordering` in
`std/sync`, which keeps its 32-bit tag. `std/db` was not among the suites
run before v0.3.92 was committed, and 10 of its files fail, three with heap
corruption.

**Evidence (MEASURED).**
- With the four decorators removed from the two library files and nothing
  else changed, one run of the suite (started 08:29, between repeat 1 and
  repeat 2 of G-136) gives 10 files that do not pass: the same 10 files as
  the full run.
- With the decorators in place, the four runs of G-136 give 10, 12, 7 and 7.
- The removal took effect: a small program that uses `CompareOp` gets
  `%struct.CompareOp = type { i8 }` and `icmp eq i8` with the decorator, and
  `{ i32 }` and `icmp eq i32` without it.
- The library files were restored afterwards; `git diff -- lib/` is empty.

**Impact.** Ten files of `std/db` fail with 32-bit tags, so those failures do
not come from the narrowed tag. Whether the narrowed tag adds a failure
cannot be read from these runs: the one run without the decorator falls
inside the spread of the four runs with it (7 to 12), and the two files that
failed only with the decorator (`db_orm_decorators`, `db_orm_entity`) failed
in one run of four.

**Confidence.** High for the first statement. The second stays open until
the memory corruption that is constant across the runs (`db_ddl`) has a
cause; counting more runs would only narrow the odds.

---

## G-138 — `tml build` and `tml run` take a path that no test takes, and it fails

**Evidence.**
- CODE: the build and run options default to the parser stage `tml`
  (`stage_overrides = {{"parser", "tml"}}` in
  `compiler/src/cli/commands/cmd_build.hpp` and
  `compiler/src/cli/dispatcher.cpp`). The test options have no stage, so
  `tml test` uses the compiler's own parser
  (`compiler/src/cli/commands/cmd_test.hpp`).
- CODE: with that stage, `provide_parse_module`
  (`compiler/src/query/query_core.cpp`) starts a separate executable,
  `main_frontend.exe`, looked for next to the build output, and reads a
  binary syntax tree from its output. If the executable is missing, the build
  stops and tells the user to build `compiler-tml/src/main_frontend.tml`
  first. If it exits with an error and prints nothing, the compiler's own
  parser is used instead, without a message.
- GIT: the default was set by `7a75479c` (2026-04-10), three months before
  `compiler-tml` was frozen.
- MEASURED: the executable on this machine is dated 2026-05-03.
- MEASURED: a seven-line program whose only import is
  `use std::collections::hashmap::HashMap` does not build. 14 of 14 attempts
  (three small programs with an import of that form, `tml build` and
  `tml run`) stop with T027 and a damaged module path, different each time:
  `'::collections::::'`, `'std::::hashmap::'`, `'p::::::::CompareOp'`.
- MEASURED: the same import written with braces builds, 3 of 3. A program
  with no import builds, 3 of 3. The failing program with
  `--stage=parser:cpp` builds, 3 of 3.
- MEASURED: the executable run by hand twice on the same file returns 1026
  and 1022 bytes that differ from byte 55 on; in the first, the path segments
  `std` and `HashMap` are missing. It exits with code 0 both times.

**Impact.** The path a user takes by default is not the path the 2086 test
files take. On this machine it fails for the usual way of writing an import;
on a machine without the executable it does not start. The default depends
on a package that was frozen and removed from the workspace, through a
binary nothing rebuilds. Whether the intermittent
`Module '::::shared::' not found` of task `phase27c` has the same origin is
not known: the test runner does not use this stage, and there is no
`.ast.bin` file in the tree. Filed as task `phase0x`.

**Confidence.** High.

**State (added with v0.3.95).** Repaired by task `phase0x`: the stage map of
`build` and `run` starts empty, so the two commands use the compiler's own
parser, as `tml test` does. The executable is selected only with
`--stage=parser:tml` and is itself unchanged.
`compiler/tests/cli/default_parser.sh` builds and runs a program with this
import form through the default path.

---

## G-139 — The runner's own summary cannot be reconciled without the code

**Evidence (MEASURED, CODE).**
- Three numbers describe the failures: 374 (failed plus crashed), 320 lines
  in the failure list, and "Compile errors: 153". They count different
  things: files; files that ran plus units that did not build; and units
  that did not build plus files skipped inside units that did
  (`testing_coordinator.cpp`, `testing_reporter.cpp`).
- A suite of 25 files that does not build adds 25 to "Failed" and prints one
  line. 91 files are in that situation.
- "Skipped: 1" is computed as the remainder; the log does not name the file.
- The runner prints which kind of crash happened, and for most crashes
  nothing else.

**Impact.** A tool or a person reading the summary cannot tell which files
failed. File 10 needed a replica of the runner's grouping to be complete.

---

## G-140 — Tests that need something outside the repository run by default

**Evidence.**
- MEASURED: the 9 link failures of G-131 need native libraries that are not
  on this machine or not passed to the linker.
- INFERRED from the names: `std/net/tls_google`, `tls_cloudflare` and
  `dns_realworld` need the network. All three timed out.

**Impact.** A default run depends on the machine and on the network.

---

## G-141 — The build script hides a step that fails

**Evidence.**
- CODE: the last step of `scripts/build.bat` builds `tools/ir_diff` with the
  new compiler, discards its error output and ignores its result.
- MEASURED: the same command run by hand fails, twice with the same error:
  invalid IR (`load %struct.Str, ptr`) after an unresolved
  `core::Str::duplicate`.

**Impact.** Every build has been reporting success with this step failing.
The six tests of `tools/ir_diff` fail as well (G-131).

---

## G-142 — Where the 75 minutes went

**Evidence (MEASURED).** The runner compiles the 178 suites in five batches
and runs each batch after compiling it. The batches took 10.5, 16.1, 14.8,
24.3 and 8.1 minutes. Three suites then failed to link and were compiled
again file by file (56 files, 80 seconds). The log does not separate
compiling from running inside a batch; files 01 and 05 measured that
separately on smaller runs.

---

## Limits

- One run. No repetition of the whole suite (G-136).
- Debug build of the compiler, one machine, Windows only.
- Signatures, not causes (see "What a class is").
- No earlier run with per-file detail exists to compare against. "Regression"
  is used here only where a compiler built on 2026-07-17 was run on the same
  file, or where the July list shows the file.
- The intermittent module-path failure of task `phase27c` did not occur: no
  T027 outside `compiler-tml`.

## How to compare a later run with this one

Compare file by file, not total by total. A file inside a unit that did not
build counts as failing. Files that did not exist on 2026-12-05 are reported
apart. Inside the run-time classes expect a few files to move with no change
in the compiler (G-136), so a file that newly fails at run time is run again
alone before it is called a regression. A file that compiled here and no
longer compiles is a regression without that step.
