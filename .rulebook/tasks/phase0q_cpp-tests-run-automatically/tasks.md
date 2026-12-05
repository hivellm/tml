## 1. Implementation
- [ ] 1.1 Read how the hooks are installed (`scripts/setup-hooks.sh`, `scripts/setup-hooks.bat`) and where their text lives; record it here.
- [ ] 1.2 Pre-push: build `tml_manifest_tests` through `scripts\build.bat --tests --target tml_manifest_tests` and run it; a failure rejects the push. Measure the time this adds on a warm tree and record it here.
- [ ] 1.3 Pre-push and pre-commit: every check that does not run prints one line `SKIPPED: <check> (<reason>)`, the last line lists the skipped checks, and no success message is printed for a check that was skipped (G-102; clang-format missing from PATH is the other case today).
- [ ] 1.4 The standalone test targets come from one list (a CMake variable or a text file) that the hook reads, so that the next target is picked up without editing the hook.
- [ ] 1.5 Measure `tml_tests`: configure it with the default toolchain, list every file that fails to compile with its first error, group the failures by cause and estimate the repair. Write the result into `docs/analysis/general-review-2026-12/06-cpp-unit-tests-do-not-build.md` as a dated section. No repair here; file the repair as its own task with that estimate.
- [ ] 1.6 The `.error.tml` fixtures (for example `lib/core/tests/errors/`) are run by nothing: test discovery in `compiler/src/testing/testing_discovery.cpp` does not pick them up (found in phase0f, v0.3.92). Count them, run each once with `tml check` and record how many give the error their name promises. Then either make `tml test` run them, with the expected error code read from the file, or file that as its own task with the count.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
