# 01 — Where test time goes

**Question this file answers:** the owner reports that the test system keeps
getting slower "because of the linker". Is that where the time goes?

**Short answer.** No. One link takes 0.10-0.42 s. Between 70% and 95% of a cold
test run is the compiler itself producing LLVM IR text, and it redoes that work
for every test file.

**Read with file 05.** Every time in this file was taken while the compiler
could not read the project's `tml.toml` (file 05, G-080). That defect, present
since 2026-07-20, accounts for a large part of the per-file time below (G-009)
and breaks runs of 32 files or more (G-011). The conclusion about the linker
does not depend on it. An experiment on the same day confirmed it: measured
side by side, four of these runs took 55 to 72% of the time with the manifest
readable, and the batch mode of G-011 then passes its tests but is slower than
not using it (file 05, E1 section and G-085).

**Method.** Measured on 2026-12-05 on the owner's machine (Windows 11 x64) with
the debug build of the compiler at v0.3.90 (`build/debug/bin/tml.exe`, built
2026-07-24, which already contains the uncommitted `phase0f` changes). Base
command:

```bash
build/debug/bin/tml.exe test <file | --suite=X> --no-cache --profile \
  --log-filter=test=debug,build=debug,incr=debug --log-format=json \
  --log-file=.sandbox/perf_<tag>.jsonl
```

Stage times are differences between log timestamps. Separating type-checking
from IR generation needs `--log-level=debug`, which adds 0.7-1.0 s to the run.
Logs are in `.sandbox/perf_*.jsonl` (git-ignored scratch).

Terms: **cold** = nothing reusable in the caches (`--no-cache` on a file whose
incremental entries and objects are absent). **Warm** = `--no-cache`, but the
incremental cache is valid and the object cache hits. **Cached** = default
run, the result cache says the suite passed and nothing is compiled or run.

Labels: **MEASURED** (today, command above), **DOC** (a repository document),
**INFERRED** (arithmetic or reasoning on the two).

---

## G-001 — The linker is not the bottleneck

**Evidence (MEASURED).**
- The linker invoked in every run is `build/llvm/bin/lld-link.exe`, as an
  external process (log line `[lld_linker] Using LLD at:`). MSVC `link.exe` was
  not picked up in this shell.
- One link: 100-200 ms typical; 421 ms for a suite of 23 objects, and for the
  first link of a session.
- A suite of 25 files performs exactly one link.
- Scale: 2,085 test files, 15,303 `@test`, 178 suites, so 178 links in a full
  run.

**Impact (INFERRED).** 178 links at 0.1-0.42 s each is 18-75 s. The cold full
run was measured at about 62 minutes in July (DOC:
`docs/analysis/tooling-performance/01-measurements.md`). The linker is on the
order of 1% of it. Removing the linker entirely, by JIT or otherwise, cannot
make the tests noticeably faster.

**Confidence.** High.

---

## G-002 — LLVM is not the bottleneck either

**Evidence (MEASURED).** Parsing the IR text and emitting the object at O0,
in-process: 0.086 s for a tiny file, 0.10 s for `json.test.tml`, 0.21 s for the
heaviest file measured. The dispatcher object: 0.006 s. Running the test
executable: 0.014 s (median of 11 direct runs with `--run-all`); 0.04-0.16 s as
seen by the coordinator.

**Impact.** Everything after the IR text exists (LLVM, link, process start,
running the tests) adds up to roughly 0.2-0.8 s per suite. A faster backend, a
different object format or in-process execution all work on this fraction.

**Confidence.** High.

---

## G-003 — The time is the compiler writing IR text, once per test file

**Evidence (MEASURED, one file each, cold).**

| Test file | Wall | Front end (type + borrow check) | IR generation | LLVM | Link | Run |
|---|---|---|---|---|---|---|
| `compiler/tests/compiler/int_literal_inference.test.tml` (tiny) | 10.7 s | 0.57 s | 8.1-8.5 s | 0.086 s | 0.10-0.12 s | 0.014 s |
| `lib/std/tests/json/json.test.tml` | 15.6 s | 1.13 s | 12.0-12.7 s | 0.10 s | 0.14 s | 0.017 s |
| core `iter` / `str` / `fmt` (typical) | ~13.8 s | | | | | |
| `lib/std/tests/sync/mpsc_extra` | 27.3 s | | | | | |
| `lib/std/tests/http/static_server_types` | 42.6 s | | | | | |
| `lib/std/tests/stream/transform_pipe_unpipe` | 59.2 s | 55.9 s (front end + IR) | | 0.21 s | 0.13 s | |

Suites, cold:

| Suite | Files | Wall | Compile | Link | Run |
|---|---|---|---|---|---|
| `--suite=std/json` (4 threads) | 23 | 107.0 s | 103.8 s | 0.42 s | 0.039 s |
| `--suite=core/ringbuf` | 4 | 15.8 s | | 0.15 s | 0.022 s |

IR generation includes about 1.15 s of re-parsing library sources, and re-emits
the bodies of the `lib/core` and `lib/std` functions for each file. Imported
signatures come from 378 cached `.tml.meta` files, so the front end is cheap;
the bodies are not cached.

A suite of N files performs N LLVM compiles plus one for the dispatcher, and
one link (MEASURED on the 23-file suite; rule read in
`compiler/src/testing/testing_compile.cpp:733-768, 960, 1365`).

**Impact.**
- For a tiny test, 8 of 10.7 seconds go to producing text that LLVM then
  compiles in under a tenth of a second. The generator is roughly a hundred
  times slower than the backend it feeds.
- The work is per file, so it scales with the number of test files, not with
  the amount of library code. This is the "repeated library work" of file 02
  (G-023), now with a number on it.
- The owner's observation that tests "keep getting slower" fits this: the cost
  grows with every test file added and every library function a test reaches.

**Confidence.** High for the totals. The split between re-parsing, library
bodies and the test's own code inside the IR-generation time is in the
"still being measured" list below.

---

## G-004 — Every invocation pays about 2.3 s before any work

**Evidence (MEASURED).** Fixed cost per `tml test` invocation is about 2.3 s:
1.45 s to compute a CRC of the 71 MB `tml_compiler.dll` and load `tests.json`;
0.33 s to preload module metadata; about 0.5 s of start-up, discovery and
wrap-up. A fully cached run of the tiny file takes 2.06-2.13 s and compiles,
links and runs nothing.

The CRC was introduced in July so that a rebuild producing an identical DLL
keeps the cache warm (DOC:
`docs/analysis/tooling-performance/04-test-framework-performance.md`, F-014).

**Impact.** Two seconds is the floor for the most common action in the project
(52.7% of recorded tool calls are `test`; DOC, file 03). Most of it is hashing
a file that has not changed since the previous call.

**Confidence.** High.

---

## G-005 — Warm and cached runs are already fast; the pain is the cold run

**Evidence (MEASURED).**

| Case | Tiny file | `std/json` (23 files) | `core/ringbuf` (4 files) |
|---|---|---|---|
| Cold | 10.7 s | 107.0 s | 15.8 s |
| Warm | 2.6-2.7 s | 3.46 s | 3.2 s |
| Cached | 2.06-2.13 s | 2.44 s | 2.7 s |

The result cache and the object cache are keyed on the content of the compiler
DLL (DOC: F-014). Any real change to the compiler makes every test cold again.

**Impact (INFERRED).** There are two different loops.
- **Working on the compiler** (the project's situation since July): each
  rebuild resets every cache, so each test run is cold. This is where the 10 s
  to 60 s per file is paid, and where the full run costs about an hour.
- **Working on TML code with a stable compiler**: only what changed is
  recompiled. How much is recompiled after editing one test is in the "still
  being measured" list.

In the first loop an interpreter or a VM does not help at all: the thing under
test is the code generator, so the tests have to go through it.

**Confidence.** High for the numbers; the two-loop reading is INFERRED.

---

## G-006 — Some single files take close to a minute, and one cannot be compiled cold

**Evidence (MEASURED).** `lib/std/tests/stream/readable_stream.test.tml`, run
alone and cold, fails with `[X002] Codegen timed out after 60s`, two attempts
out of two. It is not listed in `scripts/known-failures.txt`. The neighbouring
`transform_pipe_unpipe` takes 59.2 s, just under the limit. July recorded the
aggregated `std_stream_1` suite at 779 s cold (DOC).

**Impact.** With the debug compiler, a cold run of the stream tests sits on the
edge of the code-generation watchdog. Whether a test passes then depends on
machine load. This is a reliability problem caused by a speed problem, and a
source of "flaky" reports.

**Confidence.** High that it timed out twice today. Not checked under the
optimised compiler.

---

## G-007 — Tests are compiled by the unoptimised build of the compiler

**Evidence.** The only up-to-date compiler is the debug build (MEASURED:
`build/debug/bin/plugins/tml_compiler.dll`, 2026-07-24). The release build is
from 2026-07-17, at v0.3.67, 55 commits behind, and shares the debug build's
caches. July measured the same version in both builds: 66.6 s against 31.5 s
on a 49-file set, a factor of 1.86-2.11 (DOC:
`docs/analysis/tooling-performance/01-measurements.md:58-104`).

**Impact (INFERRED).** Since the time is spent in the compiler's own code
(G-003), the build type of the compiler applies to almost all of it. About half
of today's cold time is the price of running an unoptimised compiler. Not
re-measured today, because the release build is stale.

**Confidence.** Medium (DOC figure, older version).

---

## G-008 — The April projection blamed the wrong stage

**Evidence.** April 2026: "A projected in-process JIT execution mode would
reduce test latency from 37 seconds to approximately 2 seconds" (DOC:
`docs/papers/llm-ir-debugging/sections/05-results.md`). MEASURED today: a warm
run is already 2.6-3.5 s with the linker and the subprocess in place, and about
2.3 s of that is fixed overhead (G-004).

**Impact (INFERRED).** The 35 seconds the projection hoped to remove were never
in linking or process start. A JIT would have delivered a few tenths of a
second. The diagnosis in the owner's request is the same one, and so are two
earlier written plans (file 02, G-029, G-030).

**Confidence.** High.

---

## G-009 — Inside IR generation: 98% of the output is library code, and most of the time is looking it up

**Evidence (MEASURED, tiny file, cold, debug-level log; the log level adds
about 12%).**

| Slice | ms | Share |
|---|---|---|
| Type check and borrow check of the file | 574 | 6% |
| Re-reading and re-analysing library sources inside code generation | 1,174 | 13% |
| Declarations of 56 modules | 48 | 1% |
| The test's own code | up to 20 | under 1% |
| Library function bodies | about 7,170 | 79% |

- Of the time spent on library bodies, 4,660 ms are 54 lookups of a method
  implementation, each walking 63 modules at about 86 ms. In
  `json.test.tml` the same lookups take 7,294 ms.
- The IR produced is 11,155 lines (367 KB, 501 functions). The test's own code
  is 10 functions, 146 lines, 1.3% of the bytes. Library code is 491 functions
  and 98.4% of the function bytes.

**Impact.** The cost is not the volume of text (about 1,300 lines per second).
It is the lookups, and file 05 (G-082) shows why each one is slow: the parsed
form of the library is thrown away and rebuilt every time.

**Confidence.** High for the numbers. The cause is READ-IN-CODE and is tested
by experiment E1 in file 05.

---

## G-010 — Editing one assertion costs the full cold price of the file

**Evidence (MEASURED).** A scratch copy of the tiny test under `.sandbox/`,
run four times: first run 17.8 s (includes 4.0 s creating module metadata for
that folder); unchanged 2.9 s; after changing the value in one assertion 13.5 s
(10.7 s of it parse, check and IR generation); unchanged again 2.7 s. From that
folder the link step fails, so link and run are not in these figures; from the
repository root they add 0.13 s.

**Impact.** There is no partial reuse inside a file. Whoever edits a test waits
for all the library code that test reaches to be generated again. This is the
everyday loop for someone writing TML, and it is not faster than the compiler
developer's loop.

**Confidence.** High.

---

## G-011 — The existing batch mode, forced on and off for one file

**Evidence (MEASURED, tiny file, cold, same compiler).**

| | Batch mode off | Batch mode on |
|---|---|---|
| Wall | 12.1 s | 43.3 s |
| One-off preparation per process | none | 39.5 s |
| Parse, check and IR generation of the file | 8.7 s | 0.64 s |
| Object size | 91 KB | 3.3 KB |
| Result | pass | pass |

- A 33-file suite (`core/str`), where the mode switches on by itself: 53.1 s
  and 52.4 s, of which about 41 s are preparation; 2 tests pass and 31 fail.
- In this mode the incremental cache is switched off and the object cache is
  deleted at every run (READ-IN-CODE:
  `compiler/src/testing/testing_compile.cpp:605-612`,
  `compiler/src/testing/testing_compile_parallel.cpp:96-107`), so there is no
  warm run.

**Impact.** For a single file the mode is a net loss, as expected: 40 s of
preparation to save 8 s. The 0.64 s is not the speed of a working batch mode:
the preparation captured no library function at all (file 05, G-083), and the
tiny file passes only because it needs none.

**Confidence.** High for the numbers. What the mode costs when it works is not
known until E1.

---

## Still not measured

| Item | Why it matters |
|---|---|
| All of the above with the manifest repaired (E1, file 05) | Every time in this file includes the defect |
| Optimised compiler at the current version | Needs a release build of the compiler |
| How the 1.45-1.76 s before any work splits between hashing the compiler and reading `tests.json` | The two are between the same pair of log lines; needs a build with one more log line |
| A CPU profile of IR generation | The shell is not elevated and the built-in profiler is compiled out |
| The full run | About an hour; not run |

---

## What this means for the request

1. The premise "slow because of the linker" is measured false on this machine.
   The linker, LLVM and process start together are under one second per suite.
2. The slow part is inside the compiler: generating IR text for library code
   again for every test file, in an unoptimised build, plus two seconds of
   fixed overhead per call.
3. A hybrid that replaces "link and run" with "JIT and run" would save tenths
   of a second.
4. A VM or interpreter would avoid IR generation, but only by adding a second
   implementation of the language, and it cannot be used while the code
   generator itself is what is being fixed (G-005).
5. The same saving is available without a second implementation: generate
   library code once and reuse it; build the compiler optimised for the test
   loop; stop re-hashing an unchanged DLL. Options and costs are in file 02.
6. Before any of that: a defect dated 2026-07-20 makes the compiler re-read the
   whole library dozens of times per test file and breaks large runs (file 05).
   Repairing it needs no new engine and no rebuild. Tried on 2026-12-05: a tiny
   test goes from 12.6 s to 8.0 s, a 23-file suite from 108 s to 59 s.
7. What is left after that repair is the cost points 2 and 5 describe: about
   4.8 of the remaining 8.0 seconds of a tiny test go from the start of
   compilation to the end of IR generation, and 98% of the IR produced for that
   file is library code that every other test file produces again (G-009). The
   split of those 4.8 seconds was not measured again. The batch mode built to
   avoid this does not pay for itself at 33 files (file 05, G-085).
