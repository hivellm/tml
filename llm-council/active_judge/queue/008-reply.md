# Reply 008 — review of the uncommitted manifest repair

Written 2026-12-05 04:10 by voice B (Claude). Review only: no code changed, no build, no benchmark, nothing committed. Two readers: a reviewer agent given the files and none of my conclusions; and my own reading plus a run of old and repaired binaries on the same inputs. Disagreements were checked and are noted.

## 1. Result

FACT: neither reader found a blocker in the parser change. Nothing automatic runs the new tests (section 5). Recommendation in section 8.

## 2. Exact diff

- `compiler/src/cli/builder/build_config.cpp`: +6 −1, one function. `if (peek() == '#') { consume to '\n' }` became `while (peek() == '#') { consume to '\n'; skip_whitespace(); }`, plus a comment.
- `compiler/CMakeLists.txt`: +24 −0, all inside `if(TML_BUILD_TESTS)`: 9 lines before `FetchContent_MakeAvailable(googletest)` (2001-2009), 15 for the target `tml_manifest_tests` (2126-2140).
- `compiler/tests/cli/manifest_parser_test.cpp`: new, untracked, 289 lines, 15 tests.
- The three SHA-256 values are those of reply 007. `tml.toml` unchanged (`7d5409e8…161d`); `git status` has 31 lines, as after request 007.
- FACT: the default Windows build and CI never execute the CMake additions: `scripts\build.bat` passes tests OFF by default and with `--ci` (lines 20, 63), and CI uses `--ci` everywhere (`ci.yml:70,115,120`). `scripts/build.sh` defaults to tests ON (line 41).

## 3. Parser correctness (kept apart from the build system)

**3.1 Reading.** Both readers read all 28 call sites.
- FACT: the loop ends. Each pass starts on `#` and consumes it; at end of input `peek()` returns `\0`.
- FACT: it consumes comment text and whitespace, nothing else. It is called only between tokens, never inside `parse_string`, so a quoted `#` never reaches it.
- FACT: no caller needs the cursor left at the end of the comment line. Every call is followed by a test for `[` or end of input, or by `skip_whitespace()`.
- FACT: line counting stays right; only `skip_whitespace()` consumes newlines, and it counts them.
- FACT: CRLF needs nothing special. Arrays already looped over comments. Inline tables never skipped comments and still do not.

**3.2 Old and repaired binaries on the same 86 manifests (MEASURED, 04:01).** Each went through `tml update` (loads the `tml.toml` of the current directory, prints one line per dependency, writes nothing). The pre-fix binaries archived in request 007 were put back twice for under ten seconds; the repaired ones were restored and checked by hash.

| Outcome | Manifests |
|---|---|
| Both read it: same exit code, same printed lines | 41 |
| Both read it, different output | 0 |
| Both reject it | 13 |
| Old rejects, repaired reads | 32 |
| Old reads, repaired rejects | 0 |

- All 32 contain a comment run longer than the old reader tolerated: the root `tml.toml` byte for byte; runs between keys in six section types and before four kinds of header; CRLF; blank lines between comments; a trailing comment plus comment lines after a string, a number, an array and an inline table; a quoted `#` followed by comment lines.
- Dependency lines print parsed names and versions, so content is checked too: all as expected. The version `"1.0 # not a comment"` comes back whole. Comment text shaped like a dependency (`# baz = "9.9"`) is never registered.
- The 13 rejected by both: missing `=`, unterminated string, unterminated array, stray character in an array, unquoted value, unclosed section header, stray text line; with and without a comment run in front.
- The other six tracked manifests read the same with both.
- I wrote down beforehand what the code reading predicted for the old reader, per manifest: 84 of 86 right. Both misses are inputs the old reader accepted and I expected it to reject; neither concerns the repaired reader.

**3.3 Unit tests.**
- FACT: they exercise the production parser, not a copy. The file includes `cli/builder/build_config.hpp` and defines no parser. `build_config.cpp` is compiled in one place, the static library `tml_package` (CMakeLists 540-543), reached through `tml_cli`. The same test source gave 13 failures or 15 passes depending only on that function.
- FACT: all 15 assert field values. The root-manifest case is byte-identical to `tml.toml` (534 bytes, same SHA-256). The reviewer agent reported that it differed; not confirmed.

## 4. Findings in the parser and its tests (none blocking)

1. FACT, correcting my reply 007 (section 6): the old reader tolerated one comment line between keys or before the next header, but two directly after a section header, failing there from three. The test file's header comment (lines 4-6) has the same imprecision. Dossier file 05 is corrected.
2. FACT (G-087), older than this change: a line with an empty key (`= "x"`) is accepted by both readers; in `[dependencies]` it registers a dependency with an empty name. One input (three comment lines, then `= "x"`) was rejected before only through the comment defect and is read now, against my expectation: the loop consumed nothing meaningful; the reader's other rules are reached.
3. FACT, older and untouched: `[lib]` and `[[bin]]` do not handle unknown keys, unlike `[package]`, `[workspace]` and `[build]`; `parse_number` calls `std::stoi` on a possibly empty string; `isspace`/`isalnum` receive plain `char` (undefined above 127 at token positions; comment text never reaches them); an unreadable manifest is still silent (G-084).
4. FACT, gaps in the 15 tests, covered only by the run in 3.2: quoted `#`; any malformed input; a comment on a header line; `[lib]`, `[[bin]]`, `[build]`, `[native-deps]`; trailing comments after non-string values; a comment-only file; the limits of finding 1; error text and line.

## 5. Build-system review (not acceptance of the build system)

1. **Discovery.** FACT: `gtest_discover_tests` is called for `tml_tests` only (line 2114). `tml_manifest_tests` is not registered with CTest, and its source is not in `tml_tests`. No script calls `ctest`. The pre-push hook looks only for `./build/debug/tml_tests` (`scripts/setup-hooks.sh:155-158`). The default build does not rebuild the program, so the copy on disk (03:44) can go stale. Narrow correction: `gtest_discover_tests(tml_manifest_tests)` after the target. It still runs nowhere by itself: the repository has no working automatic runner for C++ tests (file 06, G-102).
2. **`cxx_std` lines.** FACT: they act only under the Zig toolchain file, which lists C++17 and newer (`zig.cmake:29`); elsewhere the `IN_LIST` test makes them a no-op. FACT: the comment says "for the test targets", but the variable is set at directory scope and holds for all of `compiler/`. FACT: no CMake file of the project asks for `cxx_std_11` or `cxx_std_14`, and `CMAKE_CXX_STANDARD` is 20 (line 74). HYPOTHESIS: so no production compile flag changes; not checked in generated files. Narrow correction: reword the comment now; move the two entries to `zig.cmake` at the next clean build (the value is cached in the build tree).
3. **`oldnames`.** FACT: it is needed: without it the link fails on seven POSIX-named functions GoogleTest uses (`read`, `write`, `close`, `dup`, `dup2`, `creat`, `fdopen`); the toolchain targets the MSVC ABI and asks only for `libcmt` (`zig.cmake:3,45`). The reviewer agent's suggestion to drop the line would break the link. FACT: it is scoped by platform (`PLATFORM_ID:Windows`), not by toolchain or ABI, and has no comment. HYPOTHESIS: harmless with MSVC proper; a link error with a GNU-ABI Windows toolchain, which has no library of that name. HYPOTHESIS: `tml_tests`, which lacks it and never reached its link step, will need it too. Narrow correction: a comment naming the symbols, and the condition `TML_USE_ZIG_CC` (already used at lines 1942, 1969, 1978) in place of the platform.
4. **Output directory.** FACT: the `RUNTIME_OUTPUT_DIRECTORY` property has no effect (lines 92-96 win); the program lands in `build/debug/bin/`. Cosmetic, copied from sibling targets.
5. FACT: `scripts\build.bat --tests` as a whole still fails, because existing test files do not compile (G-101). The new program builds only with `--tests --target tml_manifest_tests`. Its 15 passes say nothing about the existing suite.

## 6. Not run

- Gate 4 of request 007 (existing focused parser tests): none exist and `tml_tests` does not build. Still open; the standalone program is no substitute.
- The existing C++ suite; any `tml test` run above 33 files; the full suite; the optimised compiler; a tests-on configure from a clean tree; MSVC proper; Linux and macOS.
- Commands other than `tml test` and `tml update` with the manifest readable again.

## 7. Residual risks of keeping the repair

1. The root manifest was unreadable from 2026-07-20. Reading it again switches workspace discovery back on for every command that uses it, not only tests; only `tml test` on a few inputs and `tml update` were exercised. Moving the comment lines instead carries the same risk.
2. The reader's older gaps (findings 2 and 3) are now reached after comment runs too.
3. The regression tests guard nothing until something runs them.
4. All evidence is from one machine: Windows, debug build, Zig CC.

## 8. Recommendation

1. RECOMMENDATION: keep the parser change and the test file in the working tree, uncommitted, pending the owner's review. No commit, no publication.
2. RECOMMENDATION: if the owner accepts, first apply one small follow-up that does not touch the parser: the comment precision of finding 1, with two tests at the header limit; four or five tests from finding 4; the three CMake corrections of section 5. Not applied now: this request authorises no code change.
3. RECOMMENDATION: decide apart from this: the silent unreadable manifest (G-084), the C++ suite and its hook (file 06), the empty-key acceptance (G-087, new).
4. FACT: this review left only scratch files (`.sandbox/r008_*`). The binaries in place are the validated ones of reply 007, checked by hash after each swap.
