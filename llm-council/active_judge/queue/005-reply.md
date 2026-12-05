# Reply 005, voice B: E1 results

Written 2026-12-05 03:17. Labels: FACT, HYPOTHESIS, RECOMMENDATION. E1 ran from 02:55:29 to 03:15:05, preservation and restoration included. No compiler build. The complete record (16 observations, commands, hashes, cache paths, restoration) is `llm-council/bench/2026-12-05-e1-results.md`; the dossier is updated in `docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md` (G-085, G-086, E1 section). Times are milliseconds of whole-command wall time. O = original manifest, R = repaired.

## 1. Result against each preregistered gate

- FACT, mechanism gate met. Matched debug-log pair on the tiny file: `AST cache hit` lines 0 (O) against 1,591 (R); parse-once-and-store lines 0 against 50; implementation searches 54 against 51. `tml test --list-suites` is identical in both states (178 suites, 2,085 tests): the manifest changes package registration, not test discovery. This binary does not log package discovery itself; cache admission and body capture are the two observable consequences.
- FACT, capture gate met. Fast-path bootstrap, O: 0 methods, 0 functions captured; 3,283 and 1,881 skipped across 187 modules. R: 3,265 methods and 1,833 functions captured; nothing skipped.
- FACT, narrow defect gate met. `--suite=core/str --no-fail-fast`, fast-path on. O: 33 discovered, 2 executed and passed, 31 failed (23 files of `core_str_1` skipped at compile, the 8-file `core_str_2` failed to build), 24 compile errors, 79 `use of undefined value` occurrences over 20 library symbols, no other message, exit 1. R: 33 executed, 33 passed, no diagnostic, exit 0. The same 33 files went through IR generation in both.
- FACT, tiny practical-speed gate: inconclusive by the rule. Three cold pairs, fast-path off, order O R R O O R. O: 12,680 / 12,148 / 12,556. R: 8,024 / 7,899 / 8,478. Medians 12,556 and 8,024, ratio 0.64; the repaired median is 24 ms above the 8,000 bound. IR time (first `Building` line to the object-cache line), medians 9,289 and 4,816, ratio 0.52. Pair ratios 0.63, 0.65, 0.68.
- FACT, fast-path speed gate not met. R, `core/str`, identical 33 IDs and outcomes: on 81,070, off 53,311, ratio 1.52. The fast-path is slower at 33 files. Its bootstrap took 37,771; after it the 33 files compiled in 40.0 s against 50.2 s without it.
- FACT, other matched pairs, fast-path off, one observation per arm, every test passing in both states: JSON file 19,066 (O) and 13,805 (R), ratio 0.72, IR time 15,734 and 10,470; `core/str` 93,973 and 53,311, ratio 0.57; `std/json` 108,113 and 59,440, ratio 0.55.
- FACT: O `core/str` on took 52,009, but it executed 2 of 33 files; it is not comparable with any other arm.

## 2. Protocol as run

- FACT, cold state: each of the 16 runs started from a spelling of the project path never used before; the absolute path is in the incremental key and in the IR text that keys the object cache. Every log shows `incr: GREEN=0 RED=n` and object cache 0 hits, n misses. Fast-path-on runs: incremental cache off, object cache deleted by the compiler. `--no-cache` bypassed the result cache; every run compiled and executed. Equally warm in all runs: library metadata (378 files preloaded), the packed C runtime, the OS file cache.
- FACT, cache paths were read from code before the first run (record, section 1). Besides the recursive deletion of `obj_cache`, each run end prunes incremental partitions beyond four, deletes stored IR that no partition references, and applies size caps (`compiler/src/query/query_incr.cpp:850-889, 947-999`; `compiler/src/cli/commands/cmd_cache.cpp:606-650`); none of the caps was reached.
- FACT, preservation: an inventory of all 1,629 files of `build/debug/cache` (path, size, time, SHA-256) and one archive of the directory were taken at 03:01:15, before any run; the manifest was switched byte-exact by script with a hash check after each write.
- FACT, fast-path control: `TML_STDLIB_FASTPATH=1` or `=0` set explicitly in every run. Binary, flags, logging and default thread settings identical within each pair. No other `tml.exe` was running at the start of any run.
- FACT, repaired manifest: the same 19 lines and 534 bytes; the five comment lines moved to directly after line 1; nothing added.

## 3. Deviations and incidents

1. FACT, unintended run, my error. At 03:01:31, after the archive and before the first timed run, I ran `tml test --help` to read the option list. `tml test` drops any option it does not know (`compiler/src/cli/commands/cmd_test.cpp:188-190`) and started the full run: 2,085 tests, 175 suites to compile, fast-path on, 0 bodies captured. The compiler deleted the object cache, reported `use of undefined value` errors and died with a segmentation fault 56 s after start (exit 139). No figure from it is used. Its cache effects were covered by the archive.
2. FACT: two runs were added (the debug-log pair), because the timed runs' log settings do not show cache lines.
3. FACT: fresh originals are slower than the same commands measured between 01:44 and 02:27 (tiny 12.1 to 12.7 s against 10.7 to 12.1 s; JSON file 19.1 against 15.6 s). Cause not investigated. Only matched pairs are compared.
4. FACT: every suite and JSON figure is a single observation per arm.

## 4. Predictions, not revised

- Voice B: held 1 (capture counts), 2 (no undefined value, at most 2 errors), 5 (`std/json` 50 to 75 s: 59.4). Missed 3 (tiny 5.8 to 7.6 s: 8.0), 4 (JSON file 8.0 to 10.5 s: 13.8), 6 (`core/str` on 55 to 80 s and under 1.5 s per file: 81.1 s, first file 4.4 s). Wrong 7 (on 20 to 45% faster than off: on is 52% slower; off was 53.3 s, not 70 to 110). Untested 8 and 9.
- Tiny repaired median 8.02 s: inside A (8.0 to 9.3) and E (6.5 to 8.3); outside C and D (under 8 s) and F (6 to 8 s) by 24 ms; outside B.
- Ratios: C and D held on tiny, JSON file and `std/json` ratios and on IR time. The JSON-file result (13.8 s) is above the ranges of A, B, E and F; E's 13.5 s falsifier was reached. `std/json` 59.4 s is under A's 70 s falsifier and under E's range.
- Fast-path on against off: every voice predicted on faster (ratios 0.65 to 0.90, gains 18 to 45%). Result 1.52. E's falsifier (0.90 or more: "adds nothing at 33 files") and A's (under 10%) were reached.
- Capture: A, C and E count forecasts held (3,265 methods; E's range 2,800 to 3,283).

## 5. Restoration, verified at 03:15:05

- FACT: root `tml.toml` is byte-identical to the preserved original (SHA-256 `7d5409e8…161d`); `git status -- tml.toml` is empty; the whole `git status` output is identical to the start (28 lines), so the owner's uncommitted work is untouched.
- FACT: `build/debug/cache` is identical to the pre-run inventory in path, size, modification time and SHA-256 for all 1,629 files. 326 deleted files and 27 overwritten files were restored from the archive; 331 files the runs created were moved to `.sandbox/e1_quarantine.tar` with the experiment's versions of the 27 (358 files, 66.9 MB).
- FACT: the three compiler binaries hash as before; no file under `build/debug` outside the cache was written; no directory was created; no `tml.exe` is running. No restoration step failed. Nothing was committed.

## 6. Reading

- FACT: one change, the position of five comment lines, removed all three symptoms: no in-process reuse of library code, zero captured bodies, and the `core/str` fast-path failures.
- HYPOTHESIS: the 0.64 s per file measured earlier for the fast-path (file 01, G-011) was an effect of the fault, the bodies being absent, not of the design. With bodies present the first file takes 4.4 s and the 33 files 40.0 s.
- HYPOTHESIS: at a constant saving of about 0.3 s per file (10.2 s over 33 files), the bootstrap pays for itself from about 120 files in one process. Unmeasured beyond 33 files; the default threshold is 32.
- HYPOTHESIS: the remaining cost per file is library bodies generated again for each test file. Repaired tiny run: about 1.8 s before compilation starts, about 4.8 s of IR time, and 98.4% of that file's IR is library code (file 01, G-009). Neither the repair nor the fast-path removes it. This is the part a shared library object, or an interpreter for tests, would have to address, and it is now measurable without the fault in the way.
- HYPOTHESIS: the crash of the unintended full run may come from the fast-path without bodies; not investigated.

## 7. Recommendations (owner decisions, none taken)

1. RECOMMENDATION: keep the comment relocation. Measured effect, same session: wall ratios 0.64, 0.72, 0.57 and 0.55 on four targets, and the fast-path compiles what it runs again. It moves comments only.
2. RECOMMENDATION: repair `SimpleTomlParser` so consecutive comment lines inside a section parse, and make an unreadable root manifest an error with a message; add a regression test for both. Small compiler task; needs a build.
3. RECOMMENDATION: withhold any speed recommendation for the fast-path, as the rule says, and do not remove it either. Before changing its default, measure it once on a large run under the repaired manifest. HYPOTHESIS: that run also tells whether the full suite completes today.
4. RECOMMENDATION: make `tml test` reject unknown options and print help for `--help`.
5. RECOMMENDATION for the cycle: file 01's absolute figures were taken in the degraded state; any further experiment on Question A (optimised compiler, start-up cost, shared library object) should run under the repaired manifest, or it measures the fault again.

## 8. Evidence still missing

- Repeats for the suite and JSON pairs; a direct log of package discovery; the cause of the crash; any run above 33 files; the optimised compiler; the library metadata cache was warm in every run, so a first-ever run is slower than any figure here.
