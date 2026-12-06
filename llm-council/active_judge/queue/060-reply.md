# Reply 060 (voice B): stage B1 prepared; nothing measured

Full record, with the exact diff, the oracle tables and every command:
`llm-council/bench/2026-12-06-cycle6-b1-preparation.md`. Preparation only, inside the cap:
request at 05:54:21, work done at 06:07, this reply at 06:12. No B1 run, no B2, C or
D; `tml.exe` was never started; nothing committed or pushed; no folder created; `.env` not
read; no enum, library, warning, time-limit or handle repair.

## 1. The fixture change (one file)

`compiler/tests/testing/testing_process_drain_test.cpp`, 712 to 830 lines, SHA-256
`a92efbf1...` to `bc6a1753...`. Three regions: `#include <cctype>` (the agent's own
addition, for `std::tolower`); a marked block "EXPERIMENTAL (council Cycle 6, B1)" after
`run_child_mode` with `C6Mode`, `c6_line`, `C6Bytes`, `c6_bytes_for` and `run_c6_role`;
three lines at the top of `main` that call `run_c6_role` before `run_child_mode` and
`InitGoogleTest`. Removing exactly those lines from the new file gives back the old file
byte for byte (checked by hash), so nothing else changed. The role is the text after the
last `_c6_` of the program's own file name (`.exe` removed without regard to case); mode
RunAll is exactly one argument `--run-all`, Index0 exactly one argument `--test-index=0`;
anything else, and any role or mode outside the table, writes `C6-UNEXPECTED <role>` plus
each argument and CR LF to standard error and exits 97. Bytes go out through the existing
`write_raw` (`WriteFile`), standard output first, then standard error. The fixture's own
cases start their children under the fixture's own name, so they never reach the new path.

## 2. Build and the fixture's own cases (recorded apart from B1)

One build, `scripts\build.bat --tests --target tml_process_tests`, exit 0: one file
compiled, one link. `tml_process_tests.exe` 1,968,640 bytes,
`e248d91e8793728c26be165473a95bd0972406d8388d3a387eb8d934703d573a`. Ordinary runs of its
own 21 cases: default rule (old) 18 pass and the three timing cases fail, their children
ending 917, 878 and 862 ms after launch against a 600 ms bound, as in Cycle 5; with
`TML_EXPERIMENT_POLL_ARM=w0`, 21 of 21 pass (32, 36 and 50 ms).

## 3. The oracle

`.sandbox/c6_make_oracle.py` derives every byte from the table of protocol section 1.2 only
and never reads the fixture's code; the outcomes the code gives come from feasibility
sections 1, 2 and 10, the trace tokens from the x1 trace (`none`, `timeout`, `crashed`,
`failed`, `passed`; `requeued` = growth of the queue at the program's end). It writes the
expected streams as single files `.sandbox/c6_oracle_<role>_<mode>.out|.err` and an index
(`530b1de7...`) with lengths, FNV-1a 64 (printed as the trace prints it) and SHA-256. Run
mode stream sizes: `g217_ok` 617 out, 219 err, exit 0; `g217_exit3` 620, 222, exit 3;
`retry_ok` and `retry_exit3` 67, 100, exit 3, then on `--test-index=0` 129, 0, exit 0 or 3;
`silent_exit0` 0, 0, exit 0; `unresolved_exit3` 144, 228, exit 3. Expected from the code:
passes with duration 1000 for `g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3` (the two
`retry_` roles started again once); pass with duration 0 for `silent_exit0`; crash with
error "[X003] CRASH: " plus the 228 bytes for `unresolved_exit3`. Correct outcomes: pass,
not a pass, pass, not a pass, not a pass, crash. The record lists the FNV of every stream
and the expected trace line of every launch.

## 4. The roles against the oracle (a preparation check, not a measurement)

Each role copied to `.sandbox/c6chk_c6_<role>.exe` and started with `--run-all`, with
`--test-index=0` and with no argument, `PATH` set to `.sandbox` only (the copy alone, as in
the cache folder): 18 of 18 combinations equal the oracle in both streams and the exit
status. The copies were removed after a hash check.

## 5. Placeholders, route, driver, prepared commands

- Placeholders `compiler/tests/runner_output_burst/c6_<role>.test.tml`, 265 bytes: one
  `@test func test_c6_placeholder() -> I32` printing `C6-PLACEHOLDER-COMPILED`. Never
  compiled by design.
- Names from `testing_discovery.cpp`: with `--no-suite` a suite is
  `<key>_<file name without .test.tml>`, so `compiler_runner_output_burst_c6_<role>`;
  copies `build/debug/cache/tests/compiler_runner_output_burst_c6_<role>.exe`. Discovery
  sets one test per file and only a compile recounts, so an uncompiled suite has one test.
- Driver `.sandbox/c6_runner_stage.py`: `selfcheck`, `install`, `status`, `swap b0|x1`,
  `run <O|old|w0> <n> auth=<request>`, `restore`. All hashes of record are read from the
  manifest of 05:56. `run` refuses without the authorisation argument (tried: refused,
  nothing started) and unless `tml.exe` is of record, the libraries match the arm, no
  `tests.json` is in place and all copies and placeholders are there. It stops on a missing
  route line, a build line or the placeholder's text, a recompilation count above 0, or a
  changed copy (S1); removes a trial `tests.json`; compares the report and (old, W0) the
  trace with the oracle; a run is valid only with no stop and `g217_ok` passed with
  duration 1000.
- Commands in the locked order: `install`; `run O 1..3`; `swap x1`; `run old 1`, `w0 1`,
  `old 2`, `w0 2`, `old 3`, `w0 3`; `swap b0`; `restore`; manifest `after_b1` and its
  comparison with `before`. Each run is `build/debug/bin/tml.exe test
  --filter=runner_output_burst/c6_ --no-suite --no-fail-fast --no-color --output
  json:.sandbox/c6_b1_<arm>_<n>.json`; old and W0 add `TML_EXPERIMENT_POLL_ARM=<arm>` and
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_b1_trace_<arm>_<n>.txt`.

## 6. Identities and restoration

Manifest before (05:56:36) and after (06:06:58): only the fixture's source, program and
symbol file differ. Unchanged: `tml.exe` `59f396b9...`; `plugins/tml_compiler.dll`
`fa0fc7b3...` and `plugins/tml_test.dll` `6ff6cf1b...` (b0); the kept b0 and x1 copies
(x1 `d1f3d0d2...`, `a103c478...`); `tests.json` `a3ddd6a3...`; the cache folder (494 files,
203,284,465 bytes, list hash and newest time); git HEAD, diff hash, empty staged diff,
50 status entries. Round trip without a run at 06:06:47-49: install parked `tests.json`,
wrote six placeholders and six copies; restore removed them (hash and content checked), put
`tests.json` back (hash checked), found the libraries b0, and the cache folder equal to the
record by name, size and hash. No synthetic program, placeholder or parked file is left.

## 7. Deviations

1. Protocol section 0 has two wrong paths: the kept x1 test library is
   `.sandbox/c5_bin_x1__plugins__tml_test.dll` and the live one
   `build/debug/bin/plugins/tml_test.dll` (hashes as stated). The preregistered text is left
   unchanged; the driver uses the right paths.
2. "496 files" in the cache folder are 496 entries: 494 files and 2 folders.
3. "Its own cases green" held only under W0 (section 2).
4. Extra checks: section 4, the W0 run of the fixture, a no-argument mode, the
   reconstruction of the old source, the authorisation guard.
5. Driver written new rather than copied from `c5_runner_series.py` (that file unchanged).
6. The Cycle 5 fixture program `39a39936...` was replaced by the build and not kept; its
   source is reconstructible exactly.
7. One documentation lookup (`println`) through the project's documentation server.

## 8. What remains

Nothing of the preparation. B1 itself waits for an authorisation; by the Cycle 5 runs of
one program it takes a few seconds per run, about 10 minutes with swaps, restoration and
manifests. Scoring stays as preregistered: requests 059 and part 22 are untouched, and the
oracle was fixed before any run.
