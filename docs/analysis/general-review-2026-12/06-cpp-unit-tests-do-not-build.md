# 06 — The compiler's C++ unit tests do not build

**Question this file answers:** do the compiler's own C++ unit tests (the
GoogleTest target `tml_tests`) still build and run?

**Short answer.** No. With the project's default toolchain the target cannot
even be configured, and once that is worked around the existing test files no
longer compile against the current compiler sources. The hook that is supposed
to run them skips them without a message. This was found on 2026-12-05 while
adding a regression test for the manifest reader (file 05, "The repair").

Labels as in the README: **MEASURED** (logs of 2026-12-05 in
`.sandbox/r007_*`), **CODE**, **GIT**, **INFERRED**.

---

## G-100 — The test target cannot be configured with the default toolchain

**Evidence.**
- MEASURED: `scripts\build.bat --tests --target tml_tests` stops during CMake
  configuration with the same error four times: GoogleTest v1.14.0 asks for the
  compile feature `cxx_std_14`, which is "not known to CXX compiler Clang
  version 20.1.2".
- CODE: the Zig CC toolchain file skips CMake's compiler checks and declares
  the known C++ standards by hand, as C++17, C++20 and C++23 only
  (`cmake/toolchains/zig.cmake:29`). C++11 and C++14 are missing from the list.
- GIT: that line dates from commit `78ddf039` (2026-03-12). GoogleTest v1.14.0
  has been the pinned version since 2025-12-27 (`cad4e7ca`).
- MEASURED: before today the build tree had tests switched off, no GoogleTest
  download and no `build/debug/tests` directory.
- MEASURED: with nine lines in the test section of `compiler/CMakeLists.txt`
  that declare C++11 and C++14 as known, configuration succeeds. Changing the
  toolchain file itself only takes effect on a freshly created build tree, so
  it was not changed.
- MEASURED: a GoogleTest binary then fails to link with this toolchain
  (`undefined symbol: read`, and `close`, `write`, `fdopen`, `dup`, `creat`,
  `dup2`, all referenced from GoogleTest) until the system library `oldnames`
  is added by hand. Nothing in the build adds it for `tml_tests`.

**Impact.** INFERRED from the dates: with the default toolchain this target has
not been buildable since March 2026. It was not reproduced on an older commit.

**Confidence.** High for today's state.

---

## G-101 — Once configured, the existing test files do not compile

**Evidence (MEASURED, with the workaround of G-100 in place).** The build stops
in existing test files. Four were reached before the build tool gave up; the
real total is unknown.

| File | First error |
|---|---|
| `compiler/tests/frontend/borrow_test.cpp:6` | `'types/module_registry.hpp' file not found` (no such file in `compiler/include/types/`) |
| `compiler/tests/ir/hir_test_advanced.cpp:494` | `expected class name`; further errors include an undeclared `build_hir` |
| `compiler/tests/ir/mir_test_advanced.cpp:162` | no conversion from `nullopt_t` to `std::vector<MirTypePtr>` (6 errors) |
| `compiler/tests/ir/mir_test.cpp:1214` | the same conversion error (3 errors) |

- GIT: 86 `*_test.cpp` files are tracked under `compiler/tests/`. C++ test
  files were still being added or edited in July 2026 (four commits between
  2026-07-15 and 2026-07-20, the last one `9b96707e`).

**Impact.** The compiler has moved under these tests and nothing noticed. Tests
added to this target after March 2026 were, as far as the default toolchain
goes, never compiled (INFERRED from G-100).

**Not done.** The other test files were not compiled, and the target was never
linked, so it is not known how much work a repair is.

**Confidence.** High for the four files; unknown for the rest.

---

## G-102 — The pre-push hook skips the C++ tests without saying so

**Evidence.**
- CODE: the hook installed by `scripts/setup-hooks.sh` (lines 153-159) prints
  "Running C++ tests...", runs `./build/debug/tml_tests` only if that file
  exists, and then prints "Pre-push checks passed!" either way.
- CODE: the build names other places. The test targets ask for
  `build/debug/tests/` (`compiler/CMakeLists.txt`, output directory of
  `tml_tests`), and the build script announces `build\debug\tml_tests.exe`
  (`scripts/build.bat:429`).
- MEASURED: a test binary built today with the same setting landed in a fourth
  place, `build/debug/bin/`. A project-wide output directory set near the top
  of `compiler/CMakeLists.txt` (lines 92-96) takes precedence over the
  per-target setting.
- CODE (added in the review of 2026-12-05, 04:10): CI builds with the tests
  switched off on all three systems. `.github/workflows/ci.yml` (lines 70, 115,
  120) calls the build scripts with `--ci`, which sets tests off
  (`scripts/build.bat:63`, `scripts/build.sh:64-66`). No script and no workflow
  calls `ctest`.
- CODE: the two build scripts disagree on the default. `scripts\build.bat` has
  the tests off (line 20); `scripts/build.sh` has them on (line 41).

**Impact.** A quality gate reports success for a layer that did not run. It is
the same pattern as G-064 (a green run that did not mean passing tests) and
G-084 (failures that stay quiet). Nothing automatic compiles or runs these
tests anywhere, so a new C++ test, such as the 15 added for the manifest
reader, protects nothing until someone runs it by hand. INFERRED, not run: a
plain `./scripts/build.sh` on Linux or macOS would reach the files of G-101,
since the missing header does not depend on the system.

**Confidence.** High. The hook and the workflow were read, not executed.

---

## What is for the owner to decide

1. What the C++ unit tests are for from now on: repair the suite, cut it down
   to what still matters, or retire it in favour of tests written in TML. The
   size of a repair is unknown until someone compiles the remaining files.
2. Complete the list of known C++ standards in `cmake/toolchains/zig.cmake`, so
   that new build trees do not need the workaround of G-100.
3. Make the hook fail, or at least say "skipped", when it cannot find the test
   binary, and make the three locations agree.
