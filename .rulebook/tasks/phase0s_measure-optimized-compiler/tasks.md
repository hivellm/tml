## 1. Implementation
- [ ] 1.1 Record the predictions first, in this task folder: the ratio optimised/debug for each run below, and the build time of the optimised compiler.
- [ ] 1.2 Build the optimised compiler from the current commit with the release mode of `scripts\build.bat`; record wall time from a clean release tree and after a one-file change. Before this build: `build/release/bin/tml.exe` is a compiler of 2026-07-17, the only one on this machine older than v0.3.90, and it is the reference that tells a regression from an older failure (it settled the `Maybe` and `Outcome` failures on 2026-12-05; it needs `--stage=parser:cpp`). Keep it: archive `build/release/bin` as the single file `.sandbox/release_bin_2026-07-17.tar` first, and do not start this build while the failures of the full run are still being sorted.
- [ ] 1.3 Cold runs on the same machine, each twice, with both compilers: the tiny file `compiler/tests/compiler/int_literal_inference.test.tml`, `lib/std/tests/json/json.test.tml`, `--suite=core/str`, `--suite=std/json`. The pass and fail outcome must be the same for both; record wall time and the stage split the log gives.
- [ ] 1.4 Compute the break-even: after how many test files the extra build time of the optimised compiler has paid for itself, for a one-file change to the compiler.
- [ ] 1.5 Write the result into `docs/analysis/general-review-2026-12/01-where-test-time-goes.md` (G-007, as a dated section) with the recommendation: which build runs the tests, and when.
- [ ] 1.6 If the recommendation is to change a default, file that change as its own task.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
