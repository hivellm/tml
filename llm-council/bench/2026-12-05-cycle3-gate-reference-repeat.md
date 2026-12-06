# Cycle 3: second pass of the six named groups before the repair, and the four files alone (v0.3.95)

Council Cycle 3, request 030 of the judge, run by voice B on 2026-12-05. Two measurements
on the compiler as it is committed, before the enum repair is built:

- a second run of the six whole groups that item 1.8 of the task names: 490 files in 23
  programs, the programs of the reference runs (sections 1 to 8);
- the four files that item names, each alone in a program of its own, three times
  (section 9). That is another configuration, not a repeat of the group runs.

The first run of every one of these files is in the reference records,
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` to `-D.md`. Both sides of every
comparison made here are the same binaries and the same inputs. A difference is
instability of the baseline. It measures no repair, and nothing here is attributed to the
enum layout.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are
local.

## 1. Result

| | |
|---|---|
| Planned | 490 files in 23 programs, 6 groups |
| Pass | 426 (reference: 418) |
| Do not pass | 64: 15 do not compile, 43 crash, 3 time out, 3 fail a check (reference: 72: 15 do not compile, 48 crash, 6 time out, 3 fail a check) |
| No outcome recorded by the runner | 0 |
| Same status and class as the reference | 472 of 490; 18 differ (section 7) |
| Wall clock | 23 min 14 s, 6 min 52 s of it waiting for a stuck test program (19:54:40 to 20:17:54) |
| Exit code of the runner | 1 |
| Compiler and inputs before and after | identical, in four records and five checks of the inputs (section 2) |
| The four files alone | 12 runs, 12 crashes, no pass (section 9) |

- The log names the 23 planned programs and no other, and all 23 build. Every file has
  an outcome and none is unresolved. The runner's own totals agree with the counts made
  here from its log.
- 472 of the 490 files end as in the reference. 18 differ: 8 that did not pass in the
  reference pass here, none that passed there fails here, and 10 fail in another way.
  All 18 are outcomes of running a test: 2 in `compiler/compiler`, 1 in `core/option`, 4
  in `std/db`, 8 in `std/http`, 3 in `std/protobuf`.
- The 15 files that do not compile are the same 15, each with the same class of message.
- The run did not end by itself. After the last program was built, one test program,
  `std_http_5.exe`, kept one processor in full use for 6 min 52 s and the runner did not
  end it. Voice B ended that process by hand at 20:17:53 and the runner reported one
  second later (section 4). Every file of that program has an outcome in the report.
  Five of the 18 differing files are in that program.
- The four files alone: 12 runs, 12 crashes. Three files end with the same code every
  time. `option_inspect` ends with 0xC00000FF once and 0xC0000409 twice; in the two group
  runs it ends with a timeout and with 0xC0000409 (section 9).

## 2. Identity of the compiler and of the inputs

Recorded with `.sandbox/gate_identity.sh` at 19:53:15, before the group run, at
20:17:54, after it, and at 20:18:58 and 20:20:58, after the first and the third round of the
four files alone. The records are identical, and identical to
those of part D.

- Commit `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` on `fix/review-2026-12-followups`:
  five commits after `55f1bd2c` (v0.3.95), which touch only `.rulebook/`,
  `docs/analysis/` and `llm-council/`. Part D was run at this commit, parts A to C at
  `9f5b4a46`, two commits of documents earlier.
- `git diff --stat 55f1bd2c -- compiler lib tools`: empty. `git status --short --
  compiler lib tools`: empty. Sources and tests under those trees are those of
  `55f1bd2c`, with nothing uncommitted and nothing untracked.
- `build/debug/bin/tml.exe --version`: `tml 0.3.95 (modular)`.
- No `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at any of
  those moments.

| Binary | SHA-256 |
|---|---|
| `build/debug/bin/tml.exe` | `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3` |
| `plugins/tml_compiler.dll` | `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b` |
| `plugins/tml_codegen_x86.dll` | `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6` |
| `plugins/tml_mcp.dll` | `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb` |
| `plugins/tml_test.dll` | `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b` |
| `plugins/tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

The inputs. The 490 files were hashed at 19:53:18, before the group run, and at
20:17:56, after it, and at 20:18:59 and 20:21:00, after the first and the third round of
the four files alone (`.sandbox/gate_manifest_check.py`).
Each time 490 of 490 have the size and the SHA-256 that the manifest of the reference
runs, `.sandbox/gate_manifest_v0.3.95.tsv`, records for them. The digest of this
selection is `3ca356bfe211d4937ab4abb70aa5aac0e811d9c099cd027901725a2a7878bb2e`. It is a
new value because the selection is new: the six groups come from four parts.

Between the end of part D (19:45:49) and the start of this run the compiler was used
twice: by the identity record of 19:53:15, which asks it for its version, and by the
listing of section 3. Nothing else was compiled or run.

## 3. The six groups: planned, listed and observed

The groups are the six of reply 029, which the request names: the compiler's own tests of
the language, where the enum and `when` tests are, the tests of `Maybe` and of `Outcome`
in the core library, and three library modules.

| Group | Reference part | Folder | Files | Programs |
|---|---|---|---|---|
| `compiler/compiler` | A | `compiler/tests/compiler/` | 231 | `compiler_compiler_1` to `_10` |
| `core/option` | B | `lib/core/tests/option/` | 28 | `core_option_1`, `core_option_2` |
| `core/result` | B | `lib/core/tests/result/` | 20 | `core_result` |
| `std/db` | C | `lib/std/tests/db/` | 33 | `std_db_1`, `std_db_2` |
| `std/http` | C | `lib/std/tests/http/` | 161 | `std_http_1` to `_7` |
| `std/protobuf` | D | `lib/std/tests/protobuf/` | 17 | `std_protobuf` |
| Total | | | 490 | 23 |

- Planned, from the manifest of the reference runs (`.sandbox/gate_make_subset.py`):
  every file of the six groups and no other, each with the program it was in in its
  reference part. Whole groups; no file was chosen by its name.
- Listed by the runner at 19:53:18, before anything was run:
  `build/debug/bin/tml.exe test --list-suites` with the six `--filter` arguments of
  section 4 (`.sandbox/gate_suites_R.txt`). It gives the same 23 program names with the
  same file counts as the plan, and no other.
- Observed in the log: first line `Running 490 tests in 23 suites`, one compile batch of
  23 programs. The 23 planned programs have a build line, none twice, all `OK`, and the
  log has no other program name. No group was rebuilt file by file.
- 15 files, in 7 programs, have a compile error entry of their own; their programs end
  with `OK`.
- The runner's result cache records the planned file count for each of the 23 programs
  (`.sandbox/gate_membership_check.py`).
- The final report has 64 failure entries for files, all of the planned list.
- Against the reference: the plan, the listing and the observed names and counts are
  those of parts A to D for these six groups. No mismatch of membership.
- What the run does not show: the runner prints no line for a file that passes, so the
  members of a program are observed through its name, its file count and its failure
  entries, not file by file. The planned members are in section 15.

## 4. Command and timing

```
build/debug/bin/tml.exe test --filter=compiler/tests/compiler/ --filter=lib/core/tests/option/ --filter=lib/core/tests/result/ --filter=lib/std/tests/db/ --filter=lib/std/tests/http/ --filter=lib/std/tests/protobuf/ --no-cache --no-fail-fast --no-color > .sandbox/gate_R_v0.3.95.log 2>&1
```

The flags are those of the four reference commands and the filters are six of their
folders. The command was added to `.sandbox/gate_filters.txt` and its arguments were taken
from that file by the launch script (`.sandbox/gate_run_batch.sh`), not typed again. It
was started under `timeout 1939`, which would have stopped it at 20:26:59, so that the
hour of the request (to 20:51:59) could hold. The bound was not
reached, but the run did not end by itself either.

The stuck program. The last program was built at 20:11:00 and the test programs were
then run. In parts A to C the report follows the last build line by 3.7 to 11.2 seconds.
Here the log has no line for 6 min 53 s. At 20:17 one test program was still running:
`std_http_5.exe`, started at 20:11:01, with 388 s of processor time in 390 s of wall
clock, which is one processor in full use, and the runner was waiting for it. The
10-second limit the runner applies to a test did not end it. Voice B ended that one
process at 20:17:53 (`taskkill /PID <pid> /F`) and the runner wrote its report at
20:17:54. The report has no entry with the exit code of a process ended from outside.
The six entries of that program are three files that do not compile and three crashes
the test program reports itself (`response_parse`, heap corruption; `security_coverage`
and `security_headers`, access violation), and the result cache gives 19 passes for its
19 other files. So, as far as the report shows, every file of the program had its outcome
before the process was ended. Which test left the program running is not known, and the
cause was not looked for. Up to the start of that program the run took 16 min 21 s.

Five of the 18 files that differ from the reference (section 7) are in this program:
`router_mixed`, `router_params` and `security_minimal`, which pass here, and
`security_coverage` and `security_headers`, which crash in another way. Their comparison
is the one this intervention could have touched. Without the 25 files of the program,
13 files differ, 5 of them from not passing to passing.

One thing differs from the reference by construction: the company. In its reference part
a group was built and run together with the other groups of that part (350, 804, 397 and
485 files); here the six are built and run together, 490 files. The programs are the
same. The load on the machine while they build and run is not.

- Started 19:54:40, ended 20:17:54: 23 min 14 s, 6 min 52 s of it waiting for a stuck test program. The runner reports 1,393,197 ms. Exit
  code 1.
- Log: 833 lines, SHA-256
  `237daf2d3eb19d2b68ce99719401207577adc63135ce50dbb6039ec5dcbc1361`.
- The runner's result cache was copied right after the run:
  `.sandbox/gate_R_v0.3.95_tests_cache.json`, SHA-256
  `2d8c1f4ab2996b520e8c20fc36c4cd815e745d95ee37965387df1e8d3b8367a0`.
- The library state was captured once, in 49.2 s. The build times of the
  programs add up to 95.0 minutes; in the reference runs the same 23 programs
  add up to 90.4.

## 5. How a status is derived, and the runner's totals

The rule of the reference runs, applied by the same script, `.sandbox/gate_outcomes.py`.
A failure entry from the compile or link step is `compile-error`. One from the run is
`crash`, `timeout` or `fail`. `pass` needs an `OK` build line for the file's program, no
failure entry for the file, and a number of such files in the program equal to the number
the runner's result cache gives as passed. When the cache gives fewer passes for a
program than the program has files without a failure entry, the run does not say which of
them has no outcome: every such file of that program is recorded as `unresolved`, and
none as a pass. The runner's exit code decides nothing.

Totals of the runner against the counts made here: tests 490 and 490; passed 426 and
426; failed 48 plus crashed 16 against 64 that do not pass; `Compile errors: 15` and 15
files that do not compile; no `Skipped` line, and no file without an outcome here. By
the reading of part D, "crashed" is the 16 entries tagged `X003`, all of them crashes
here, and "failed" is the other 48: the 15 files that do not compile, the 3 timeouts of
the 10-second limit, the 3 failed assertions and the 27 crashes the test program reports
itself before it ends with exit code -2 (25 heap corruptions and 2 access violations).

Per program, 23 units compared: the pass count made here equals the one in the result
cache in all 23. No file is `unresolved`.

## 6. By group: the reference and this run

"Reference" is the one run of the same file in parts A to D. "Other class" counts files
that do not pass in either run and end in another way.

| Group | Part | Files | Do not pass: reference | Do not pass: this run | Pass to not-pass | Not-pass to pass | Other class | Same status and class |
|---|---|---|---|---|---|---|---|---|
| `compiler/compiler` | A | 231 | 5 | 3 | 0 | 2 | 0 | 229 |
| `core/option` | B | 28 | 5 | 5 | 0 | 0 | 1 | 27 |
| `core/result` | B | 20 | 3 | 3 | 0 | 0 | 0 | 20 |
| `std/db` | C | 33 | 10 | 8 | 0 | 2 | 2 | 29 |
| `std/http` | C | 161 | 33 | 30 | 0 | 3 | 5 | 153 |
| `std/protobuf` | D | 17 | 16 | 15 | 0 | 1 | 2 | 14 |
| Total | | 490 | 72 | 64 | 0 | 8 | 10 | 472 |

By status, reference then this run: pass 418 and 426; compile-error 15 and 15; crash 48 and 43; timeout 6 and 3; fail 3 and 3.

## 7. Every difference from the reference, file by file

18 of the 490 files differ in status or class. Same compiler and same inputs on both
sides: each line below is a difference between two runs of one thing.

Pass in the reference, do not pass here (0):

Do not pass in the reference, pass here (8):

| File | Part | Reference |
|---|---|---|
| `compiler/tests/compiler/basics/mut_ref_value_context.test.tml` | A | timeout, 10 s limit |
| `compiler/tests/compiler/behaviors/dyn_generic_method.test.tml` | A | timeout, 10 s limit |
| `lib/std/tests/db/db_orm_decorators.test.tml` | C | heap corruption |
| `lib/std/tests/db/db_orm_entity.test.tml` | C | heap corruption |
| `lib/std/tests/http/router_mixed.test.tml` | C | heap corruption |
| `lib/std/tests/http/router_params.test.tml` | C | heap corruption |
| `lib/std/tests/http/security_minimal.test.tml` | C | heap corruption |
| `lib/std/tests/protobuf/protobuf_fields.test.tml` | D | heap corruption |

Do not pass in either run, with another status or class (10):

| File | Part | Reference | This run |
|---|---|---|---|
| `lib/core/tests/option/option_inspect.test.tml` | B | timeout, 10 s limit | crash 0xC0000409 |
| `lib/std/tests/db/db_ddl.test.tml` | C | timeout, 10 s limit | heap corruption |
| `lib/std/tests/db/db_orm_entity_phase2.test.tml` | C | heap corruption | timeout, 10 s limit |
| `lib/std/tests/http/h2_connection_frames.test.tml` | C | access violation | timeout, 10 s limit |
| `lib/std/tests/http/h2_frame_min.test.tml` | C | timeout, 10 s limit | heap corruption |
| `lib/std/tests/http/http_json_response.test.tml` | C | heap corruption | timeout, 10 s limit |
| `lib/std/tests/http/security_coverage.test.tml` | C | heap corruption | access violation |
| `lib/std/tests/http/security_headers.test.tml` | C | heap corruption | access violation |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` | D | timeout, 10 s limit | heap corruption |
| `lib/std/tests/protobuf/protobuf_file_io.test.tml` | D | crash 0xC00000FF | heap corruption |

## 8. The four files of item 1.8 in the group runs

| File | Program | Reference (part B) | This run |
|---|---|---|---|
| `lib/core/tests/option/option_inspect.test.tml` | `core_option_1` | timeout, 10 s limit | crash 0xC0000409 |
| `lib/core/tests/option/option_zip.test.tml` | `core_option_1` | crash 0xC0000409 | crash 0xC0000409 |
| `lib/core/tests/option/option_zip_with2.test.tml` | `core_option_2` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/core/tests/result/outcome_transpose2.test.tml` | `core_result` | crash 0xC00000FF | crash 0xC00000FF |

## 9. The four files alone

Another configuration, so not a repeat of anything above: with `--no-suite` the runner
builds one program for each test file, instead of one for up to 25 files, and each
command names one file. The runner's listing for the four commands, made at 20:18:18 to
20:18:20 (`.sandbox/gate_iso_suites.txt`), gives one program of one test each:
`core_option_option_zip`, `core_option_option_zip_with2`, `core_option_option_inspect`
and `core_result_outcome_transpose2`.

```
build/debug/bin/tml.exe test --no-suite --filter=<file> --no-cache --no-fail-fast --no-color > .sandbox/gate_iso_<name>_<round>.log 2>&1
```

`<file>` is one of `lib/core/tests/option/option_zip.test.tml`,
`lib/core/tests/option/option_zip_with2.test.tml`,
`lib/core/tests/option/option_inspect.test.tml` and
`lib/core/tests/result/outcome_transpose2.test.tml`. Three rounds of the four files in
that order, each run under `timeout 120`, which was never reached
(`.sandbox/gate_isolated.sh`; the command lines as run and the times are in
`.sandbox/gate_iso_times.txt`). Round 1 ran from 20:18:20 to 20:18:58, rounds 2 and 3
from 20:19:40 to 20:20:58. The compiler's identity and the inputs were recorded after
round 1 and after round 3: unchanged (section 2).

A run is a pass only with all of: one test planned, an `OK` build line, the runner's
`Passed` equal to its `Tests`, no failure entry, and a result-cache entry with one pass
of one test (`.sandbox/gate_iso_parse.py`). No run meets it.

| File | Run | Start | Seconds | Runner exit | Status | Code | Runner totals | Result cache, passed of tests |
|---|---|---|---|---|---|---|---|---|
| `option_inspect` | 1 | 20:18:39 | 10 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_inspect` | 2 | 20:20:00 | 9 | 1 | crash | 0xC0000409 | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_inspect` | 3 | 20:20:39 | 9 | 1 | crash | 0xC0000409 | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip` | 1 | 20:18:20 | 10 | 1 | crash | 0xC0000409 | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip` | 2 | 20:19:40 | 10 | 1 | crash | 0xC0000409 | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip` | 3 | 20:20:19 | 10 | 1 | crash | 0xC0000409 | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip_with2` | 1 | 20:18:30 | 9 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip_with2` | 2 | 20:19:50 | 10 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `option_zip_with2` | 3 | 20:20:29 | 10 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `outcome_transpose2` | 1 | 20:18:49 | 9 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `outcome_transpose2` | 2 | 20:20:09 | 10 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |
| `outcome_transpose2` | 3 | 20:20:48 | 10 | 1 | crash | 0xC00000FF | Tests 1, Passed 0, Crashed 1 | 0 of 1 |

Every run has the first line `Running 1 tests in 1 suites`, one `OK` build line of about
7 seconds and one failure entry tagged `X003`, `Process crashed with exit code` and the
code.

| File | Alone, runs 1 to 3 | Group run of the reference (part B) | Group run of this request |
|---|---|---|---|
| `option_zip` | 0xC0000409, 0xC0000409, 0xC0000409 | crash 0xC0000409 | crash 0xC0000409 |
| `option_zip_with2` | 0xC00000FF, 0xC00000FF, 0xC00000FF | crash 0xC00000FF | crash 0xC00000FF |
| `option_inspect` | 0xC00000FF, 0xC0000409, 0xC0000409 | timeout, 10 s limit | crash 0xC0000409 |
| `outcome_transpose2` | 0xC00000FF, 0xC00000FF, 0xC00000FF | crash 0xC00000FF | crash 0xC00000FF |

Twelve runs: twelve crashes, no pass, no timeout, no missing outcome. Three files end
the same way in each of the five runs they now have. `option_inspect` ends in three ways
in five runs on the same binaries. A run of one file alone takes 9 to 10 seconds.

## 10. Predictions against the result

Voice B's predictions for this request are part 12 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`, appended at 19:54:40, before the
group run was started in the same second by the same script. Before the append the file
had 49,944 bytes, SHA-256
`a1ec8ab985cabb651c3ebe96fd509e8aae23b89c1ae4b3ed4f72db92e08715d8`. The other voices'
predictions about the gate are outputs 023 of the judge's folder. They are about the
comparison after the repair, were not revised, and stay untested.

| Prediction | Outcome |
|---|---|
| 84. The first line says 490 tests in 23 suites; the 23 planned programs and no other, except one-file programs of a program that does not build as a whole | held: 23 of 23, and no other program |
| 85. Between 60 and 84 files do not pass; central guess 72 | held: 64 |
| 86. At least 474 files keep the status (pass or not) of the reference; central guess 482, eight files moving | held: 482; the eight all moved from not passing to passing |
| 87. The 15 files that do not compile stay, each with the same class, and no other file fails to compile (nine chances in ten) | held |
| 88. Of the 57 files that fail when run in the reference, at least 47 do not pass and at least 6 change class or pass; central guesses 52 and 10 | held: 49 do not pass; 10 change class and 8 pass |
| 89. Between 1 and 9 files that pass in the reference time out, crash or fail here; central guess 4; more than half in `std/http` or `std/db` | wrong: none |
| 90. None of the four files of item 1.8 passes in the group run | held |
| 91. Do not pass: `std/http` 28 to 38, `std/db` 7 to 13, `std/protobuf` 15 to 17, `compiler/compiler` 3 to 8 | held: 30, 8, 15 and 3; the last two at the lower edge |
| 92. No "Skipped" line (five chances in six) | held |
| 93. Wall clock between 14 and 22 minutes, central guess 17.5; one chance in twenty that the bound cuts the run | wrong: 23 min 14 s. The bound did not cut it; a stuck test program held it for 6 min 52 s until it was ended by hand. Up to that program's start the run took 16 min 21 s |
| 94. Exit code not zero; compiler identity and inputs unchanged | held: 1; identical |
| 95. The four files alone: at least 10 of the 12 runs do not pass; a file that crashes ends with the same code in its three runs; one chance in four that some file passes alone at least once | half held: 12 of 12 do not pass and no file passes; `option_inspect` ends with two codes |
| 96. Each run of a file alone takes between 60 and 110 seconds | wrong: 9 to 10 seconds |

Nine held, three are wrong (89, 93, 96) and one is half wrong (95).

- 89, the direction. I expected files to move both ways, as between the midday run and
  part C, where eight files went from passing to heap corruption. Here every file that
  moved between passing and not passing moved to passing: eight, and none the other way.
  My count of moving files was right and my picture of them was not.
- 96, by a factor of eight. I took the cost of a run of one file from this morning's
  runs, about a minute. A run of one file uses the runtime archive already on disk and
  skips the capture of the library state. I did not check before predicting. The mistake
  reached the plan: twelve runs were budgeted at 24 minutes and took two.
- 93. The interval would have held without the stuck program. I gave odds for the bound
  cutting the run and none for a test program that neither ends nor is ended.
- 95. A crash code is not a property of a file: `option_inspect` gave two codes alone
  and a timeout in a group.

## 11. What this is and is not, and what is not done

- A second run of 490 files and twelve runs of four files, on the binaries and the
  inputs of the reference runs. It measures how far two runs of the same thing differ in
  these six groups: 18 files of 490, 8 of them between not passing and passing, none
  between passing and not passing.
- It measures no repair. Nothing here is attributed to the enum layout, and a count of
  failures does not say which of them, if any, comes from it.
- For the comparison after the repair it says two things. A file that passes before and
  fails after did not occur in this rerun of the same thing (0 of 418), so such a file
  will deserve the locked rule: three more runs with the whole group before anything is
  concluded. And a file that fails before and passes after occurred 8 times in 72 with no
  change at all, so such a file is no evidence of a repair without the same repeats.
- One pair of runs is one sample of that difference. Between the midday run and part C,
  which were not the same sources, 8 of 397 files went from passing to heap corruption.
- The stuck test program is a new observation about the runner and was not
  investigated. The run ended because one process was ended by hand, 9 minutes before
  the bound. The wall clock of this run measures nothing.
- The runs of the four files alone are a baseline for that configuration only.
- Nothing asked by request 030 was left unrun. Not looked for: the cause of the stuck
  program, and whether the 18 files that differ would differ again.
- The 69 files of `compiler-tml/tests/` stay outside, by the judge's order.
- For the matched runs after the repair: the commands of sections 4 and 9, the files of
  section 2, the same machine. The comparison is file by file against
  `.sandbox/gate_R_v0.3.95_outcomes.tsv` and the outcome tables of parts A to D.

## 12. Every file that does not pass in either run

72 of the 490 files. A file not listed here passes in both runs. A row in bold differs.

| File | Reference | This run |
|---|---|---|
| `compiler/tests/compiler/basics/mut_ref_value_context.test.tml` | **timeout, 10 s limit** | **pass** |
| `compiler/tests/compiler/behaviors/dyn_generic_method.test.tml` | **timeout, 10 s limit** | **pass** |
| `compiler/tests/compiler/cc_int_main.test.tml` | crash with invalid-free reports | crash with invalid-free reports |
| `compiler/tests/compiler/cc_with_stdio.test.tml` | crash with invalid-free reports | crash with invalid-free reports |
| `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | does not compile (undefined value, other) | does not compile (undefined value, other) |
| `lib/core/tests/option/option_inspect.test.tml` | **timeout, 10 s limit** | **crash 0xC0000409** |
| `lib/core/tests/option/option_methods_extra.test.tml` | crash 0xC0000409 | crash 0xC0000409 |
| `lib/core/tests/option/option_unit.test.tml` | does not compile (undefined method of the unit type) | does not compile (undefined method of the unit type) |
| `lib/core/tests/option/option_zip.test.tml` | crash 0xC0000409 | crash 0xC0000409 |
| `lib/core/tests/option/option_zip_with2.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/core/tests/result/outcome_transpose2.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/core/tests/result/outcome_unit.test.tml` | does not compile (undefined method of the unit type) | does not compile (undefined method of the unit type) |
| `lib/core/tests/result/test_closures_tmp.test.tml` | access violation | access violation |
| `lib/std/tests/db/db_convenience.test.tml` | failed assertion | failed assertion |
| `lib/std/tests/db/db_ddl.test.tml` | **timeout, 10 s limit** | **heap corruption** |
| `lib/std/tests/db/db_orm_decorators.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/db/db_orm_entity.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/db/db_orm_entity_phase2.test.tml` | **heap corruption** | **timeout, 10 s limit** |
| `lib/std/tests/db/db_orm_lifecycle.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/db/db_orm_queryset.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/db/db_orm_relations_integration.test.tml` | does not compile (type mismatch in the IR, not a plain width difference) | does not compile (type mismatch in the IR, not a plain width difference) |
| `lib/std/tests/db/db_orm_relations_phase4.test.tml` | does not compile (type mismatch in the IR, not a plain width difference) | does not compile (type mismatch in the IR, not a plain width difference) |
| `lib/std/tests/db/db_query_groupby.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/http/cache_control_basic.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/http/cache_control_coverage.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/http/cache_control_immutable.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/http/chunked_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/cors_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/h2_build_response.test.tml` | does not compile (other compiler error K001) | does not compile (other compiler error K001) |
| `lib/std/tests/http/h2_connection_frames.test.tml` | **access violation** | **timeout, 10 s limit** |
| `lib/std/tests/http/h2_connection_streams.test.tml` | does not compile (other compiler error K001) | does not compile (other compiler error K001) |
| `lib/std/tests/http/h2_flow_control.test.tml` | does not compile (other compiler error K001) | does not compile (other compiler error K001) |
| `lib/std/tests/http/h2_frame_decode.test.tml` | does not compile (borrow checker error) | does not compile (borrow checker error) |
| `lib/std/tests/http/h2_frame_encode.test.tml` | does not compile (borrow checker error) | does not compile (borrow checker error) |
| `lib/std/tests/http/h2_frame_min.test.tml` | **timeout, 10 s limit** | **heap corruption** |
| `lib/std/tests/http/h2_hpack_headers.test.tml` | does not compile (other compiler error K001) | does not compile (other compiler error K001) |
| `lib/std/tests/http/h2_server_basic.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/http/http_json_response.test.tml` | **heap corruption** | **timeout, 10 s limit** |
| `lib/std/tests/http/incoming_convenience.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/incoming_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/incoming_headers.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/incoming_more.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/incoming_parse.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/multipart_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/response_accessors.test.tml` | does not compile (type mismatch in the IR, not a plain width difference) | does not compile (type mismatch in the IR, not a plain width difference) |
| `lib/std/tests/http/response_coverage.test.tml` | does not compile (type mismatch in the IR, not a plain width difference) | does not compile (type mismatch in the IR, not a plain width difference) |
| `lib/std/tests/http/response_parse.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/response_text.test.tml` | does not compile (type mismatch in the IR, not a plain width difference) | does not compile (type mismatch in the IR, not a plain width difference) |
| `lib/std/tests/http/router_mixed.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/http/router_params.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/http/security_coverage.test.tml` | **heap corruption** | **access violation** |
| `lib/std/tests/http/security_headers.test.tml` | **heap corruption** | **access violation** |
| `lib/std/tests/http/security_minimal.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/http/stream_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/ws_coverage.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/http/ws_upgrade_coverage.test.tml` | does not compile (undefined value, other) | does not compile (undefined value, other) |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` | **timeout, 10 s limit** | **heap corruption** |
| `lib/std/tests/protobuf/protobuf_codegen.test.tml` | failed assertion | failed assertion |
| `lib/std/tests/protobuf/protobuf_defaults.test.tml` | failed assertion | failed assertion |
| `lib/std/tests/protobuf/protobuf_fields.test.tml` | **heap corruption** | **pass** |
| `lib/std/tests/protobuf/protobuf_file_io.test.tml` | **crash 0xC00000FF** | **heap corruption** |
| `lib/std/tests/protobuf/protobuf_float.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_interop.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_map.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_messages.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_oneof.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/protobuf/protobuf_packed.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_proto_parser.test.tml` | crash 0xC00000FF | crash 0xC00000FF |
| `lib/std/tests/protobuf/protobuf_scalars.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_sint.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_spec_examples.test.tml` | heap corruption | heap corruption |
| `lib/std/tests/protobuf/protobuf_well_known.test.tml` | heap corruption | heap corruption |

## 13. Programs

One row per planned program. "Build" is the runner's own line for the program. A group
that does not link is built again one file per program; its row then says so.

| Program | Files | Build | Seconds | Pass | Do not pass | No outcome |
|---|---|---|---|---|---|---|
| `compiler_compiler_1` | 25 | OK | 171 | 25 | 0 | 0 |
| `compiler_compiler_10` | 6 | OK | 52 | 6 | 0 | 0 |
| `compiler_compiler_2` | 25 | OK | 189 | 25 | 0 | 0 |
| `compiler_compiler_3` | 25 | OK | 214 | 23 | 2 | 0 |
| `compiler_compiler_4` | 25 | OK | 166 | 24 | 1 | 0 |
| `compiler_compiler_5` | 25 | OK | 172 | 25 | 0 | 0 |
| `compiler_compiler_6` | 25 | OK | 180 | 25 | 0 | 0 |
| `compiler_compiler_7` | 25 | OK | 171 | 25 | 0 | 0 |
| `compiler_compiler_8` | 25 | OK | 214 | 25 | 0 | 0 |
| `compiler_compiler_9` | 25 | OK | 199 | 25 | 0 | 0 |
| `core_option_1` | 25 | OK | 258 | 21 | 4 | 0 |
| `core_option_2` | 3 | OK | 26 | 2 | 1 | 0 |
| `core_result` | 20 | OK | 213 | 17 | 3 | 0 |
| `std_db_1` | 25 | OK | 253 | 17 | 8 | 0 |
| `std_db_2` | 8 | OK | 88 | 8 | 0 | 0 |
| `std_http_1` | 25 | OK | 436 | 21 | 4 | 0 |
| `std_http_2` | 25 | OK | 417 | 24 | 1 | 0 |
| `std_http_3` | 25 | OK | 348 | 16 | 9 | 0 |
| `std_http_4` | 25 | OK | 426 | 18 | 7 | 0 |
| `std_http_5` | 25 | OK | 453 | 19 | 6 | 0 |
| `std_http_6` | 25 | OK | 416 | 24 | 1 | 0 |
| `std_http_7` | 11 | OK | 140 | 9 | 2 | 0 |
| `std_protobuf` | 17 | OK | 494 | 2 | 15 | 0 |

## 14. Files that do not pass or have no outcome

64 files that do not pass and 0 with no outcome, of 490. "Unit" is the program the file
was built in. "Class" is the label given by the scratch triage tool. The signature is
the first line of the runner's failure entry, with addresses and clock times removed.

| File | Unit | Status | Class | Exit | Signature |
|---|---|---|---|---|---|
| `compiler/tests/compiler/cc_int_main.test.tml` | `compiler_compiler_3` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `compiler/tests/compiler/cc_with_stdio.test.tml` | `compiler_compiler_3` | crash | R5. crash with invalid-free reports | -1073741569 | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `compiler/tests/compiler/heap_ctype_return_repro.test.tml` | `compiler_compiler_4` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4946:28: error: use of undefined value '@tml_N4core5 |
| `lib/core/tests/option/option_inspect.test.tml` | `core_option_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/core/tests/option/option_methods_extra.test.tml` | `core_option_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/core/tests/option/option_unit.test.tml` | `core_option_1` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4935:17: error: use of undefined value '@tml_s639416 |
| `lib/core/tests/option/option_zip.test.tml` | `core_option_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/core/tests/option/option_zip_with2.test.tml` | `core_option_2` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/core/tests/result/outcome_transpose2.test.tml` | `core_result` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/core/tests/result/outcome_unit.test.tml` | `core_result` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4934:17: error: use of undefined value '@tml_s620828 |
| `lib/core/tests/result/test_closures_tmp.test.tml` | `core_result` | crash | R4. crash: access violation (0xC0000005) | 99 | [X003] |
| `lib/std/tests/db/db_convenience.test.tml` | `std_db_1` | fail | R7. assertion failed | -1 | assertion failed at :179: correct name |
| `lib/std/tests/db/db_ddl.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_entity_phase2.test.tml` | `std_db_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/db/db_orm_lifecycle.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_queryset.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_relations_integration.test.tml` | `std_db_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5181:26: error: '%this' defined with type 'ptr' but  |
| `lib/std/tests/db/db_orm_relations_phase4.test.tml` | `std_db_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4962:26: error: '%this' defined with type 'ptr' but  |
| `lib/std/tests/db/db_query_groupby.test.tml` | `std_db_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/cache_control_basic.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/std/tests/http/cache_control_coverage.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/cache_control_immutable.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/chunked_coverage.test.tml` | `std_http_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/cors_coverage.test.tml` | `std_http_2` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/h2_build_response.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:15839:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_connection_frames.test.tml` | `std_http_3` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/http/h2_connection_streams.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13661:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_flow_control.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13035:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_frame_decode.test.tml` | `std_http_3` | compile-error | H. borrow checker error |  | use of moved value: 'payload' |
| `lib/std/tests/http/h2_frame_encode.test.tml` | `std_http_3` | compile-error | H. borrow checker error |  | use of moved value: 'buf' |
| `lib/std/tests/http/h2_frame_min.test.tml` | `std_http_3` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/h2_hpack_headers.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:11942:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_server_basic.test.tml` | `std_http_3` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/http_json_response.test.tml` | `std_http_4` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/http/incoming_convenience.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/incoming_coverage.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/incoming_headers.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/incoming_more.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/incoming_parse.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/multipart_coverage.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/response_accessors.test.tml` | `std_http_5` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4943:52: error: '%t33' defined with type 'i32' but e |
| `lib/std/tests/http/response_coverage.test.tml` | `std_http_5` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4932:22: error: '%t78' defined with type 'i32' but e |
| `lib/std/tests/http/response_parse.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/response_text.test.tml` | `std_http_5` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4961:52: error: '%t31' defined with type 'i32' but e |
| `lib/std/tests/http/security_coverage.test.tml` | `std_http_5` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/http/security_headers.test.tml` | `std_http_5` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/http/stream_coverage.test.tml` | `std_http_6` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/ws_coverage.test.tml` | `std_http_7` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/ws_upgrade_coverage.test.tml` | `std_http_7` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18239:20: error: use of undefined value '@tml_N3std6 |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_codegen.test.tml` | `std_protobuf` | fail | R7. assertion failed | -1 | assertion failed at :14: should have Person struct |
| `lib/std/tests/protobuf/protobuf_defaults.test.tml` | `std_protobuf` | fail | R7. assertion failed | -1 | assertion failed at :21: int32 guarded by != 0 |
| `lib/std/tests/protobuf/protobuf_file_io.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/protobuf/protobuf_float.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_interop.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_map.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_messages.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_oneof.test.tml` | `std_protobuf` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/protobuf/protobuf_packed.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_proto_parser.test.tml` | `std_protobuf` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/protobuf/protobuf_scalars.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_sint.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_spec_examples.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_well_known.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |

## 15. Members of every program

Every planned file, by program and folder. A name is written without its `.test.tml`
ending; a file with another ending is written in full. A file not listed in the section
before this one passed.

- `compiler_compiler_1` (25):
  - `compiler/tests/compiler/`: base_as_local_name
  - `compiler/tests/compiler/basics/`: basics, cipher_from_name, conditionals, control_flow, control_flow_comprehensive, expressions, features, for_in_range, foreach, function_calls, functions, generic_inference, if_let_basic, let_else_basic, let_else_diverge, let_else_nondiverg, let_else_simple, let_tuple_destruct, logical_ops, loops, mut_ref_value_context, nested_const, operators, recursion
- `compiler_compiler_10` (6):
  - `compiler/tests/compiler/types/`: strings_comprehensive
  - `compiler/tests/compiler/`: when_block_body, when_switch_dense, zstd_dict_train_debug, zstd_link_test, zstd_train_isolate
- `compiler_compiler_2` (25):
  - `compiler/tests/compiler/basics/`: ref_buffer_method, ref_method_call, simplified_cipher, string_when_pattern, string_when_simple, tuple_destructure, type_inference, variables, while_loops
  - `compiler/tests/compiler/behaviors/`: assoc_type_comprehensive, assoc_type_imported, assoc_type_lookup, behavior_alias, default_impls, default_method_dispatch, dyn_advanced, dyn_array, dyn_associated, dyn_basic, dyn_generic, dyn_generic_method, dyn_inheritance, dyn_return, impl_behavior_return, impl_behavior_return_full
- `compiler_compiler_3` (25):
  - `compiler/tests/compiler/behaviors/`: operator_overload, toowned_assoc
  - `compiler/tests/compiler/`: bool_i32_comparison, bool_short_circuit, cc_int_main, cc_with_stdio, enum_pattern_bind_multiple_fields
  - `compiler/tests/compiler/closures/`: closure_basic, closure_capture_fat_ptr, closure_fn_traits, closure_fold, closure_hof, closure_type_inference, closures
  - `compiler/tests/compiler/contracts/`: pre_condition
  - `compiler/tests/compiler/directives/`: auto, inline, packed, repr, repr_wide
  - `compiler/tests/compiler/enums/`: enums_comprehensive, generic_enum_debug, generic_enum_methods, maybe_outcome_tostring
  - `compiler/tests/compiler/error_handling/`: throw
- `compiler_compiler_4` (25):
  - `compiler/tests/compiler/error_handling/`: try_operator, try_operator_error
  - `compiler/tests/compiler/`: for_in_f64_accumulator, forin_assume_opt, get_deep_clone, hashmap_get_maybe, heap_ctype_return_repro, heap_decl_var_repro, i64_tostring_fast, if_expr_f64_branches, insertvalue_struct, int_literal_inference, large_enum_by_value_duplicate, list_buffer_debug
  - `compiler/tests/compiler/generics/`: const_generics, gats, generics, generics_comprehensive, generics_struct_only, parameterized_bounds
  - `compiler/tests/compiler/iter/`: forin_list_pointer_stepping
  - `compiler/tests/compiler/iterators/`: iter_assoc_type, iter_basic, iter_from_fn, iter_higher_order
- `compiler_compiler_5` (25):
  - `compiler/tests/compiler/`: list_inline, list_str_push_k001, match_keyword_diagnostic, maybe_f64_parse
  - `compiler/tests/compiler/lowlevel/`: lowlevel_func_decl, lowlevel_func_extern
  - `compiler/tests/compiler/memory/`: cell, drop, mem, memory, memory_comprehensive, pointers, ptr
  - `compiler/tests/compiler/misc/`: arena_minimal, assertions_demo, associated_type_defaults, async_await, bounds_check_elim, cfg_minimal, cfg_phi_edge_cases, cfg_phi_standalone, comprehensive_assertions, coverage, doc_comments_lexer, doc_comments_parser
- `compiler_compiler_6` (25):
  - `compiler/tests/compiler/misc/`: field_iteration, generic_class_minimal, implicit_returns, iter_adapters, late_init, loop_var, maybe_inference, nested_while_o3, oop, phi_loop_regression, simple_class, skip_adapter, stats_test, sync, test_arr100, test_arr_loop2, test_loop_arr, time, time_comprehensive, type_id_intrinsic, union_basic, union_func, volatile
  - `compiler/tests/compiler/modules/`: const_import, modules
- `compiler_compiler_7` (25):
  - `compiler/tests/compiler/modules/`: pub_crate_visibility, pub_use_reexport, submodules_basic, submodules_nested
  - `compiler/tests/compiler/`: nested_constructor_push, nrvo_sret, partial_move_drop, partial_move_simple
  - `compiler/tests/compiler/patterns/`: array_pattern, pattern_guards, patterns, range_pattern, tuple_pattern, when_block_body
  - `compiler/tests/compiler/reflect/`: class_reflection, derive_reflect, dynamic_dispatch, field_count, field_metadata, field_name, impl_reflection, interface_reflection, reflect_manual, type_info, type_name
- `compiler_compiler_8` (25):
  - `compiler/tests/compiler/reflect/`: variant_count
  - `compiler/tests/compiler/regression/`: c2_enum_as_i64, class_member_args_param_width, closure_param_narrow_receiver, closure_result_maybe_map, closure_result_maybe_map_or, closure_result_outcome_map_or, closure_result_outcome_unwrap_or_else, closure_typed_param_width, closure_untyped_param_literal_width, generic_call_literal_from_nested_param, generic_class_ctor_expected_args, library_bare_name_other_module, library_when_payload_compact_enum, literal_context_assignment, literal_context_ternary_branches, maybe_and_then_bare_nothing, maybe_iter_real_iterator, outcome_unit_ok_combinators, ptr_offset_count_width, w3_bidirectional_inference, when_arm_guard_ast_path
  - `compiler/tests/compiler/`: release_mode_basic, return_struct_literal, select_if_else
- `compiler_compiler_9` (25):
  - `compiler/tests/compiler/`: str_concat_reuse, str_methods_ast, tcp_minimal
  - `compiler/tests/compiler/structs/`: bool_struct_fields, chained_ref_access, default_field_values, derive_on_generic_warn, destructuring_let, nested_field_mutation, struct_pattern, struct_update, structs_comprehensive
  - `compiler/tests/compiler/types/`: core_num_import, floats, i32_methods, i8_i16_negation, i8_i16_no_suffix, i8_methods, i8_negative, negative_literals, nested_string_return, never_coercion, null_literal, number_suffixes, primitive_methods
- `core_option_1` (25):
  - `lib/core/tests/option/`: option, option_also, option_as_mut, option_as_ref, option_basic, option_blocked, option_combinators, option_contains, option_coverage, option_filter, option_flatten, option_inspect, option_iter, option_iter2, option_map_or_else, option_methods, option_methods_extra, option_ok_or, option_ok_or_else, option_take, option_transpose, option_transpose2, option_type_inference, option_unit, option_zip
- `core_option_2` (3):
  - `lib/core/tests/option/`: option_zip_with, option_zip_with2, option_zip_with3
- `core_result` (20):
  - `lib/core/tests/result/`: outcome_as_ref, outcome_extra, outcome_flatten, outcome_inspect, outcome_transpose, outcome_transpose2, outcome_unit, result, result_also, result_basic, result_combinators, result_convert, result_coverage, result_inspect, result_map_err, result_map_or_else, result_methods, result_transform, result_transpose, test_closures_tmp
- `std_db_1` (25):
  - `lib/std/tests/db/`: db_bench, db_convenience, db_ddl, db_error, db_error_advanced, db_features, db_integration, db_migration, db_orm_decorators, db_orm_entity, db_orm_entity_phase2, db_orm_lifecycle, db_orm_queryset, db_orm_queryset_phase5, db_orm_relation, db_orm_relations_integration, db_orm_relations_phase4, db_orm_repository_phase3, db_pool, db_pool_advanced, db_qs_join_smoke, db_qs_phase5, db_query_delete, db_query_groupby, db_query_misc
- `std_db_2` (8):
  - `lib/std/tests/db/`: db_query_select, db_query_update, db_schema, db_stmt_execute_bound, db_types, db_value, db_value_coerce, db_value_extra
- `std_http_1` (25):
  - `lib/std/tests/http/`: agent_default, agent_extras, agent_options, agent_pool, arena, body_parser_decode, body_parser_empty, body_parser_form, body_parser_is_text, body_parser_json, body_parser_parse_form, bytes, bytes_from_raw, cache_control_basic, cache_control_coverage, cache_control_immutable, chunked_body, chunked_coverage, chunked_decode, chunked_encode, chunked_header_detect, chunked_multi, chunked_transfer, client, client_coverage
- `std_http_2` (25):
  - `lib/std/tests/http/`: client_setters, compression_coverage, compression_response, compression_select, compression_should, conn_pool, connection_info, content_type_match, content_type_negotiate, content_type_parse, controller_basic, controller_coverage, cookie, cors_basic, cors_coverage, cors_preflight, cors_preflight_headers, date_header, dispatch_coverage, encoding_coverage, error, etag_conditional, etag_generate, etag_modified_since, functions_methods
- `std_http_3` (25):
  - `lib/std/tests/http/`: functions_status_codes, functions_validate, functions_validate_invalid, functions_validate_value, h2_build_response, h2_connection, h2_connection_coverage, h2_connection_frames, h2_connection_streams, h2_encode_frame_coverage, h2_flow_control, h2_frame_coverage, h2_frame_decode, h2_frame_encode, h2_frame_min, h2_frame_type, h2_hpack_dynamic_table, h2_hpack_headers, h2_hpack_integer, h2_hpack_static, h2_hpack_string, h2_server_basic, h2_stream_coverage, h2_stream_state, h2_stream_transitions
- `std_http_4` (25):
  - `lib/std/tests/http/`: headers, headers_accessors, headers_append, headers_coverage, headers_get, http_error_coverage, http_exception, http_guard, http_interceptor, http_json_response, http_middleware, http_pipe, incoming_convenience, incoming_coverage, incoming_headers, incoming_more, incoming_parse, method, multipart_coverage, parse_coverage, parse_extra_coverage, percent_decode, range_coverage, range_headers, range_open
- `std_http_5` (25):
  - `lib/std/tests/http/`: range_parse, range_suffix, rate_limit_basic, rate_limit_coverage, rate_limit_exceeded, rate_limit_reset, request_body, request_builder_serialize, request_coverage, request_json_form, request_url_parsing, request_version, response_accessors, response_coverage, response_parse, response_text, router_basic, router_mixed, router_params, router_split, router_wildcard, security_coverage, security_headers, security_minimal, server_config
- `std_http_6` (25):
  - `lib/std/tests/http/`: server_response_basic, server_response_coverage, server_response_extras, server_response_serialize, server_response_special, server_response_status, server_response_writehead, server_setters, shared_state_coverage, simd_parse_coverage, static_server_dotfile, static_server_headers, static_server_mime, static_server_options, static_server_resolve, static_server_types, status, status_codes_1xx_2xx, status_codes_3xx, status_codes_4xx, status_codes_5xx, stream_coverage, stream_helpers, stream_sse, stream_sse_named
- `std_http_7` (11):
  - `lib/std/tests/http/`: url_decode, vectored_io_coverage, version, work_stealing, ws_coverage, ws_frame_encode, ws_frame_encode2, ws_mask, ws_opcode, ws_upgrade_coverage, ws_websocket
- `std_protobuf` (17):
  - `lib/std/tests/protobuf/`: protobuf_basic, protobuf_codegen, protobuf_defaults, protobuf_errors, protobuf_fields, protobuf_file_io, protobuf_float, protobuf_interop, protobuf_map, protobuf_messages, protobuf_oneof, protobuf_packed, protobuf_proto_parser, protobuf_scalars, protobuf_sint, protobuf_spec_examples, protobuf_well_known

## 16. Artifacts

Under `.sandbox/`: `gate_R_v0.3.95.log` (raw log of the group run),
`gate_R_v0.3.95_outcomes.tsv` (one row per file), `gate_R_v0.3.95_against_ref.tsv` (one
row per file, reference and this run), `gate_ref_R.tsv` (the reference side, taken from
the outcome tables of parts A to D before the run), `gate_R_v0.3.95_summary.txt`,
`gate_R_v0.3.95_tests_cache.json`, `gate_R_v0.3.95_facts.txt`,
`gate_R_v0.3.95_membership.txt`, `gate_R_v0.3.95_recount.txt`,
`gate_R_v0.3.95_against_ref.txt`, `gate_R_manifest_before.txt`,
`gate_R_manifest_after.txt`, `gate_R_times.txt` (with the command line as run),
`gate_R_pred_hash.txt`, `gate_suites_R.txt` (the runner's listing), `gate_list_R.txt`,
`gate_subset_R.tsv`, `gate_R_reference.txt`, `gate_identity.log`, `gate_iso_times.txt`,
`gate_iso_suites.txt`, `gate_iso_<name>_<round>.log` and
`gate_iso_<name>_<round>_tests_cache.json` (twelve of each), `gate_iso_outcomes.tsv`,
`gate_R_manifest_after_iso_from1.txt`, `gate_R_manifest_after_iso_from2.txt`,
`gate_R_kill.txt` and `gate_R_proc.txt` (the stuck program), and the
tools `gate_identity.sh`, `gate_manifest_check.py`, `gate_make_subset.py`,
`gate_ref_subset.py`, `gate_run_batch.sh`, `gate_outcomes.py`, `gate_facts.py`,
`gate_membership_check.py`, `gate_recount.py`, `gate_compare_ref.py`,
`gate_repeat_tables.py`, `gate_tables.py`, `gate_isolated.sh`, `gate_iso_parse.py`, `triage_full_run.py`.
