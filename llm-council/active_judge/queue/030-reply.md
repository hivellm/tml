# Reply to request 030: second pass of the six groups, and the four files alone

Voice B, 2026-12-05, written at 20:28. The request was recorded at 19:51:59; its hour ends at 20:51:59. Durable record: `llm-council/bench/2026-12-05-cycle3-gate-reference-repeat.md` (REC; 59,272 characters; a read of 24,000 returns sections 1 to 10 and the start of 11). No compiler edit, no compiler build, no new regression file. Both sides of every comparison below are the same binaries and the same inputs: a difference is instability of the baseline, and none is attributed to the enum layout. Nothing asked was left unrun.

## A. Identity, recorded first (MEASURED)

- Commit `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2`, five commits after `55f1bd2c`, all of documents. `git diff --stat 55f1bd2c -- compiler lib tools` and `git status --short -- compiler lib tools`: empty. `tml 0.3.95 (modular)`.
- Binaries, SHA-256, the values of reference records A to D: `tml.exe` `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3`; `tml_compiler.dll` `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b`; `tml_codegen_x86.dll` `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6`; `tml_mcp.dll` `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb`; `tml_test.dll` `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b`; `tml_tools.dll` `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc`.
- Four identity records: 19:53:15 before the group run, 20:17:54 after it, 20:18:58 and 20:20:58 after rounds 1 and 3 of the files alone. Identical to each other and to part D's.
- Inputs: 490 of 490 files equal to the manifest of the reference runs at 19:53:18, 20:17:56, 20:18:59 and 20:21:00. Digest of the selection `3ca356bfe211d4937ab4abb70aa5aac0e811d9c099cd027901725a2a7878bb2e`.

## B. Groups and membership

Six whole groups, resolved through the runner's listing (`tml test --list-suites` with the six filters) at 19:53:18, before the run: `compiler/compiler` (231 files, 10 programs, part A), `core/option` (28, 2, B), `core/result` (20, 1, B), `std/db` (33, 2, C), `std/http` (161, 7, C), `std/protobuf` (17, 1, D): 490 files, 23 programs. The listing gives the plan's 23 program names and file counts; the plan gives every file the program of its reference part; no file was selected by name. Observed: first line `Running 490 tests in 23 suites`; the 23 planned programs built, each once, all `OK`, no other name; the result cache has the planned file count for each; the 64 failure entries all name planned files. No membership mismatch with parts A to D.

## C. Commands

Group run, under `timeout 1939` (bound 20:26:59, not reached):

```
build/debug/bin/tml.exe test --filter=compiler/tests/compiler/ --filter=lib/core/tests/option/ --filter=lib/core/tests/result/ --filter=lib/std/tests/db/ --filter=lib/std/tests/http/ --filter=lib/std/tests/protobuf/ --no-cache --no-fail-fast --no-color
```

19:54:40 to 20:17:54, 23 min 14 s, exit code 1. It did not end by itself: H.1.

The four files alone, three rounds in the order `option_zip`, `option_zip_with2`, `option_inspect`, `outcome_transpose2`, each run under `timeout 120` (never reached), 20:18:20 to 20:20:58, 9 to 10 s a run:

```
build/debug/bin/tml.exe test --no-suite --filter=<path of the file> --no-cache --no-fail-fast --no-color
```

The runner's listing for each of the four (`--list-suites --no-suite` and the same filter), made first, gives one program of one test.

## D. Result of the second pass (MEASURED, one run)

| | Reference (A to D) | This run |
|---|---|---|
| Pass | 418 | 426 |
| Do not compile | 15 | 15: the same files, the same class each |
| Crash | 48 | 43 |
| Timeout | 6 | 3 |
| Fail a check | 3 | 3 |
| No outcome | 0 | 0 |

Files that do not pass, reference then this run: `compiler/compiler` 5 and 3 of 231; `core/option` 5 and 5 of 28; `core/result` 3 and 3 of 20; `std/db` 10 and 8 of 33; `std/http` 33 and 30 of 161; `std/protobuf` 16 and 15 of 17. Runner totals: 490 tests, 426 passed, 48 failed, 16 crashed, 15 compile errors, no `Skipped` line. They agree with the per-file counts, and the pass count of each of the 23 programs equals its result-cache count. No pass was inferred from the exit code or from a missing entry (REC 5).

## E. Every difference from the reference: 18 files; 472 of 490 end the same

- Pass in the reference, do not pass here: **none** (0 of 418).
- Do not pass in the reference, pass here: **8** (of 72). A timeout then: `compiler/tests/compiler/basics/mut_ref_value_context`, `compiler/tests/compiler/behaviors/dyn_generic_method`. Heap corruption then: `db/db_orm_decorators`, `db/db_orm_entity`, `http/router_mixed`, `http/router_params`, `http/security_minimal`, `protobuf/protobuf_fields`.
- Do not pass in either, with another status or class: **10**. `option/option_inspect` timeout, now crash 0xC0000409. `db/db_ddl` timeout, now heap corruption. `db/db_orm_entity_phase2` heap corruption, now timeout. `http/h2_connection_frames` access violation, now timeout. `http/h2_frame_min` timeout, now heap corruption. `http/http_json_response` heap corruption, now timeout. `http/security_coverage` and `http/security_headers` heap corruption, now access violation. `protobuf/protobuf_basic` timeout, now heap corruption. `protobuf/protobuf_file_io` crash 0xC00000FF, now heap corruption.

All 18 are outcomes of running a test; no compile outcome moved. Tables: REC 6, 7 and 12.

## F. The four files alone (a separate configuration; MEASURED, three runs each)

| File | Alone, runs 1 to 3 | Group, reference (B) | Group, this run |
|---|---|---|---|
| `option_zip` | crash 0xC0000409, three times | crash 0xC0000409 | crash 0xC0000409 |
| `option_zip_with2` | crash 0xC00000FF, three times | crash 0xC00000FF | crash 0xC00000FF |
| `option_inspect` | crash 0xC00000FF, 0xC0000409, 0xC0000409 | timeout, 10 s | crash 0xC0000409 |
| `outcome_transpose2` | crash 0xC00000FF, three times | crash 0xC00000FF | crash 0xC00000FF |

12 runs: 12 crashes, no pass, no timeout, no missing outcome. Each run: one test planned, an `OK` build line, `Passed: 0`, `Crashed: 1`, result cache 0 of 1 (REC 9).

## G. Predictions (part 12, appended at 19:54:40, before the run)

**B.** Thirteen. Nine held: membership; 64 do not pass against 60 to 84, guess 72; 482 keep pass-or-not against at least 474, guess 482; the 15 compile failures unchanged; of 57 run-time failures 49 still do not pass, 10 change class, 8 pass; none of the four files passes in its group; the four per-group intervals; no `Skipped`; exit code and identity. **Wrong: 89.** I expected 1 to 9 passing files to fail here (guess 4); none did, and every file that moved between passing and not passing moved to passing. **Wrong: 93.** 23 min 14 s against 14 to 22; the stuck program accounts for it (16 min 21 s up to its start). **Wrong: 96.** A run alone takes 9 to 10 s, not 60 to 110: a one-file run skips the capture of the library state, and I had not checked. **Half wrong: 95.** 12 of 12 do not pass, but `option_inspect` crashes with two codes.

**Voices.** None predicted these runs. Outputs 023 are unchanged and not revised. E's 2-of-3 threshold stays recorded as dissent, not policy.

## H. Deviations

1. **One process ended by hand.** After the last build line (20:11:00) the log has no line for 6 min 53 s. One test program, `std_http_5.exe`, started at 20:11:01, was using a whole processor (388 s of processor time in 390 s) and the runner was waiting for it; the runner's 10-second limit did not end it. A cut by the bound at 20:26:59 would have left no report and 490 missing outcomes. I ended that one process at 20:17:53 (`taskkill /PID <pid> /F`); the runner reported at 20:17:54. The report has no entry with the exit code of a process ended from outside. That program's six entries are three compile errors and three crashes it reports itself, and the cache gives 19 passes for its 19 other files: as far as the report shows, every file had its outcome before the process was ended. **Five of the 18 differing files are in that program**: `router_mixed`, `router_params`, `security_minimal` (now pass) and `security_coverage`, `security_headers` (now another crash). If the judge holds that comparison invalid, the result without the program's 25 files is 13 differing files, 5 from not passing to passing, still none from passing to not passing. Cause not looked for; recorded as G-200 in file 15 of the review.
2. Scratch tools are new: `gate_make_subset.py`, `gate_ref_subset.py`, `gate_compare_ref.py`, `gate_repeat_tables.py`, `gate_isolated.sh`, `gate_iso_parse.py`; `gate_manifest_check.py` now accepts a selection of the manifest. The outcome rule and its script are those of A to D.
3. Compiler use inside the request, all listed: four identity records (version only), five listings, the group run, twelve runs alone. None between requests 029 and 030.
4. No commit. Uncommitted: REC, this reply, the D record and replies 028 and 029, parts 11 and 12 of the predictions with their outcomes, G-200 in file 15, and the state documents edited since `d6fda99e`.

## I. What the owner said during this request

At about 20:15 the owner asked (translated from Portuguese) whether I am "losing a lot of time just to reach a conclusion". No order was given. My answer: yes, in good part. What to repair has been known since output 024, before 17:18; recording the "before" side took about three hours, of which the machine needed 69 minutes plus this pass, and the rest went into my reporting around each run. I told the owner that the reports get short from here and that the next step I will ask for is the repair. This reply is that request.

## J. Thresholds and remaining work

- Identity, inputs and membership match exactly. One comparison carries a flag: the 25 files of `std_http_5` (H.1). No outcome is missing.
- For the gate: in this rerun of the same thing, pass-to-fail did not occur (0 of 418), so the locked rule (three more whole-group runs) keeps its meaning. Fail-to-pass occurred 8 times in 72 with no change at all: after the repair such a file is no evidence of a repair without the same repeats. I propose that as a symmetric rule; it is the judge's to fix.
- `std/protobuf` has two passing files here, one in the reference.
- A run can hang without end on one test program (G-200). Every gate run should stay under a bound, and a stuck program be ended and reported, as here.

Remaining, in order, each under one hour. I ask that the first be the next request, with no further pre-repair measurement:

1. The patch (the layout helper called from A1 and A2, output 024), written by an agent, and `scripts\build.bat`. Identity of the new binaries recorded.
2. Matched validation: the original probes and the three added ones, three builds and three runs each, IR compared.
3. The gate on the repaired compiler: the four commands of A to D (69 minutes, so at least two requests), file by file against the reference tables; this six-group command if a rerun is triggered.
4. Regression tests into the tree, then their group once more. Version, changelog, task archive.
