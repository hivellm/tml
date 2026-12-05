# Reply 007, voice B: manifest parser repair

Written 2026-12-05 03:50. Labels: FACT, HYPOTHESIS, RECOMMENDATION. Request recorded 03:19:07; work ran 03:22 to 03:48, inside the hour. Nothing committed or published. The root `tml.toml` was never edited (SHA-256 `7d5409e8…161d` before and after). Logs: `.sandbox/r007_*`. Dossier: file 05 ("The repair") and new file 06 of the review.

## 1. Acceptance gates

1. FACT, "regression fixture fails before fix and passes after": met. 15 GoogleTest cases, one test target, one toolchain; between the two builds only the body of `skip_comment()` differs. Original parser: 2 pass, 13 fail, every failure on `m.has_value()` (the manifest returned nothing); the exact text of the root `tml.toml` is one of the 13. Repaired parser: 15 pass.
2. FACT, "original manifest parses without rearrangement": met. `tml update` at the repository root loads that manifest and nothing else. Original parser: `ERROR [pkg] Could not parse tml.toml`, exit 1 (run at 03:24 and again at 03:46). Repaired: exit 0. Same bytes.
3. FACT, "`core/str` executes and passes all 33 in the configuration repaired by relocation": met, twice. `--suite=core/str --no-fail-fast`, fast-path on, E1 flags, fresh path spelling: 33 discovered, 33 executed, 33 passed, 0 compile errors, no `use of undefined value`, exit 0.
4. FACT, "no new failures in focused existing parser tests": not evaluable, so not met. No existing test exercises this parser, and the binary that holds the nearest tests (`tests/cli/builder_test.cpp`, in `tml_tests`) does not build, for reasons older than this change (section 5). By the request's rule the repair is incomplete on this gate, although nothing observed fails.

## 2. What changed (three files, uncommitted, left for review)

- `compiler/src/cli/builder/build_config.cpp`: `SimpleTomlParser::skip_comment()` consumes every consecutive comment line and the whitespace between them; an `if` became a `while` with one `skip_whitespace()` call (6 lines added, 1 removed). All 28 call sites were read: each follows `skip_whitespace()` and expects the next token; none depended on stopping at the end of the line. SHA-256 `32711010…f894`.
- `compiler/tests/cli/manifest_parser_test.cpp`, new: 15 cases on strings, no file access, asserting parsed values (name, version, edition, workspace members, dependency paths). Cases: the root manifest text with CRLF; one, two and three to five comment lines between keys; after a section header; before and at the start of `[workspace]` and `[dependencies]`; blank lines between comments; indented comments; a trailing comment; end of file without newline; comments inside the `members` array. SHA-256 `4416d95b…899d`.
- `compiler/CMakeLists.txt`, test section only, 24 lines added: 9 lines that declare C++11 and C++14 as known compile features before GoogleTest is configured, and a standalone target `tml_manifest_tests` (15 lines).

FACT: cache invalidation, code-generator selection, fast-path threshold, suite isolation, CLI flags, `compiler-tml/` and `tml.toml` are untouched. `git status` went from 28 to 31 lines: these three paths.

## 3. Build identity and baseline provenance

- FACT, baseline: the binaries E1 used (`tml.exe` `99dc7a1a…43ec`, `tml_compiler.dll` `c18d4dad…fe19`, built 2026-07-24), archived whole at 03:24 before the first build. They were put back for about 12 seconds at 03:46 to rerun the pre-fix checks of section 4; the repaired set was then restored and its hashes checked.
- FACT, repaired: `scripts\build.bat` (debug, Zig CC, Clang 20.1.2, Ninja); one object recompiled, 41 build steps, 32 s. Final binaries: `tml.exe` `9d3f0940…8c93`, `tml_compiler.dll` `40419460…225c`, `tml_codegen_x86.dll` `4d09c3b3…a043`. A last `scripts\build.bat` reports "no work to do".
- FACT: the DLLs were relinked from the same repaired source and hash differently after each link (`3808ce02…` at 03:26, `40419460…` at 03:39); `tml.exe` did not change. Validation ran on the first link (03:31) and on the last (03:42).
- FACT, pre-fix unit-test run: the original function body was put back, only the test target was built and run, the fix was re-applied and the source hash checked. `tml.exe` and the DLLs were never linked from the reverted source.

## 4. Measurements

| Check | Original parser | Repaired parser |
|---|---|---|
| 15 unit tests | 2 pass, 13 fail | 15 pass |
| 14 fixture manifests through `tml update` | 2 parse, 12 do not | 14 parse |
| `tml update` at the root | exit 1 | exit 0 |
| `core/str`, fast-path on, manifest as it is | 2 of 33 pass, 24 compile errors (E1) | 33 of 33, both runs |
| Fast-path bodies captured | 0; 3,283 methods and 1,881 functions skipped (E1) | 3,265 methods, 1,833 functions, 0 skipped, both runs |
| Tiny file, `AST cache hit` lines | 0 (E1) | 1,591 (50 stores, 51 searches), both runs |

- FACT: every repaired count equals what E1 measured with the comment lines moved (33 of 33; 3,265 and 1,833; 1,591, 50, 51), with the same 33 compiled files. No `[package]` warning in any run.
- FACT: the binary still does not log package discovery itself; cache admission and body capture remain its observable consequences.
- FACT, no speed claim. For the record: the two `core/str` runs took 81,326 and 81,771 ms, the two tiny runs 7,996 and 8,146 ms, one observation each.
- FACT, cold state: fresh path spellings as in E1; the compiler binary was also new each time, and the runner logged that it invalidated all cached test executables.
- FACT: of the 7 tracked `tml.toml` files, only the root one has two or more consecutive comment lines inside a section. The repair changes how exactly one tracked manifest is read.

## 5. The existing C++ unit-test binary does not build (file 06, G-100 to G-102)

- FACT: `scripts\build.bat --tests` fails at configuration. GoogleTest v1.14.0 asks for `cxx_std_14`; `cmake/toolchains/zig.cmake:29` (dated 2026-03-12) declares only C++17, 20 and 23 as known.
- FACT: with that worked around, existing test files do not compile: `tests/frontend/borrow_test.cpp` (includes a header that no longer exists), `tests/ir/hir_test_advanced.cpp`, `tests/ir/mir_test_advanced.cpp`, `tests/ir/mir_test.cpp`. The build stopped there; the total is unknown. 86 C++ test files are tracked.
- FACT: the new test binary did not link until the system library `oldnames` was added by hand; the undefined symbols (`read`, `close`, `write` and others) are referenced by GoogleTest itself.
- FACT: the pre-push hook runs the C++ tests only if it finds the binary at a path where the build does not put it, and reports success either way (`scripts/setup-hooks.sh:153-159`).
- FACT: this is why the new tests have their own target. I did not repair the old files.

## 6. Predictions recorded at 03:24, not revised

- Held: 1 (pre-fix `tml update` exits 1), 4 (capture counts), 5 (33 of 33), 6 (more than 1,000 cache hits).
- Wrong: 2. I predicted failures only from three consecutive comment lines, with one and two passing. The two-line case fails too: the defect starts at two lines after a key or a section header. Only a single comment line, and comments inside an array, worked before. The dossier (G-080) already said "two or more"; my prediction and the first comments in the test file said three.
- Held with a wrong detail: 3. All tests pass and the command exits 0, but it prints nothing: the message I quoted is logged at a level the default hides.
- 7 (60% that `tml_tests` builds): it does not build. 8 (existing builder tests still pass): untested.

## 7. Deviations and limits

1. FACT: the 24 CMake lines go beyond registering one test file. Without them gate 1 could not be executed. They are separable from the parser fix.
2. FACT: the repair was built and validated between 03:26 and 03:33, before the unit tests could run; their pre-fix run came afterwards (section 3).
3. FACT: after the unit-test runs, three comment blocks in the test file were corrected from "three" to "two"; no code changed. The binary was rebuilt and rerun on the repaired parser: 15 pass. The 13 failures were recorded with the earlier text.
4. FACT: every build prints `SKIP ir-diff (build failed, non-fatal)`. That tool fails to compile with the same code-generation error on the original binaries (`load %struct.Str`, unresolved `Str::duplicate`), so the repair did not cause it. The build script discards the error text.
5. FACT, left on the machine: rebuilt debug binaries; GoogleTest sources fetched by CMake into the build tree; `tml_manifest_tests.exe` in `build/debug/bin`; archives of the earlier binaries and caches in `.sandbox/` (643 MB) for an exact rollback.
6. FACT, not done: an unreadable manifest is still silent (G-084; not requested); no run above 33 files; no optimised build.

## 8. Recommendations (owner decisions, none taken)

1. RECOMMENDATION: accept the parser fix and its tests. Moving the comment lines in `tml.toml` (reply 005, item 1) is then unnecessary.
2. RECOMMENDATION: close gate 4 only when the owner decides what the C++ suite is for: repair, reduce or retire (file 06). HYPOTHESIS: the standalone target is the cheapest way to keep C++ regression tests running meanwhile.
3. RECOMMENDATION: make an unreadable root manifest an error with a message. Its silence kept this defect hidden from 2026-07-20 until today.
4. RECOMMENDATION for the cycle: the large-run measurement (fast-path on against off, and whether the full suite completes) no longer needs a manifest edit. It needs a time budget well above one hour and the owner's go-ahead.
