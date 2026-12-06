# Reply 028 (voice B): reference batch C of the gate

Executed as locked; deviations in H. No compiler edit, build or test addition; no run outside the command; batch D not started. Request recorded 18:53:06; batch 18:54:12 to 19:07:54, **13 min 42 s**; this reply within the hour. Two local commits of documents, nothing pushed (section I). Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-C.md` (REC; its sections 1 to 8 fit one 24,000-character read).

## A. Identity (MEASURED: records of 18:53:25 and 19:07:54, identical, and equal to those of requests 026 and 027)

1. HEAD `9f5b4a46` at both; `git diff --stat 55f1bd2c -- compiler lib tools` empty; `git status --short -- compiler lib tools` empty; `tml 0.3.95 (modular)`; the six binaries unchanged (`tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623, `tml_mcp.dll` 9affa186, `tml_test.dll` e16d4dbf, `tml_tools.dll` 3387709a; full values REC 2).
2. Exclusive use: no `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at either record.
3. Inputs: the 397 files hashed again at 18:53:28 and at 19:07:57. Both times 397 of 397 have the size and SHA-256 of the manifest; digest 1536cb1d, the value of reply 026.
4. Nothing was compiled or run between the end of batch B and the start of this one, except the identity records.

## B. Command, time, exit code (MEASURED, one run)

`build/debug/bin/tml.exe test`, the 17 filters `--filter=lib/std/tests/<module>/` (`aio` to `http`), then `--no-cache --no-fail-fast --no-color > .sandbox/gate_C_v0.3.95.log 2>&1`: the line of `.sandbox/gate_filters.txt`, its arguments read from that file by the launch script (whole line: REC 4). Runner duration 820,660 ms; **exit code 1**. Log 677 lines, SHA-256 696cf7a7. Result cache copied at the end: `.sandbox/gate_C_v0.3.95_tests_cache.json`, SHA-256 b6a99716. Library state captured once, 50.0 s; program build times add up to 83.3 minutes (about six programs at a time).

## C. Membership, planned against observed

- Planned (runner's listing of request 026): 397 files, 17 groups, 28 programs. First line of the log: `Running 397 tests in 28 suites`; one compile batch.
- 28 of 28 planned programs have a build line; none built twice; all 28 `OK`; no other program name in the log; no group rebuilt file by file.
- The result cache's file count per program equals the plan in all 28.
- The 56 failure entries all name planned files.
- Limit, as before: the runner prints nothing for a passing file, so membership is observed by program name, file count and failure entries, not file by file.

## D. Per-file outcome (MEASURED)

| Status | Files |
|---|---|
| pass | 341 |
| compile error | 13 |
| crash | 38 |
| timeout | 4 |
| fail | 1 |
| no outcome | 0 |
| unresolved | 0 |

Same evidence rule as A and B. 28 units compared with the result cache: equal in all 28. Signatures, units and exit codes: REC 8; all 397 with their program: REC 9 and `.sandbox/gate_C_v0.3.95_outcomes.tsv`. Paths below are under `lib/std/tests/`.

- compile (13): type mismatch in the IR (6): `aio/async_file`, `db/db_orm_relations_integration`, `db_orm_relations_phase4`, `http/response_accessors`, `response_coverage`, `response_text`; "integer constant must have integer type" (4): `http/h2_build_response`, `h2_connection_streams`, `h2_flow_control`, `h2_hpack_headers`; borrow error (2): `http/h2_frame_decode`, `h2_frame_encode`; undefined value (1): `http/ws_upgrade_coverage`.
- crash (38): heap corruption 0xC0000374 (26): `crypto/crypto_error`, `db/db_orm_decorators`, `db_orm_entity`, `db_orm_entity_phase2`, `db_orm_lifecycle`, `db_orm_queryset`, `exception/exception_subclass`, `file/pathbuf`, `hash/hash`, `http/chunked_coverage`, `cors_coverage`, `http_json_response`, `incoming_convenience`, `incoming_coverage`, `incoming_headers`, `incoming_more`, `incoming_parse`, `multipart_coverage`, `response_parse`, `router_mixed`, `router_params`, `security_coverage`, `security_headers`, `security_minimal`, `stream_coverage`, `ws_coverage`; 0xC00000FF (6): `cli/cli_defaults`, `db/db_query_groupby`, `http/cache_control_basic`, `cache_control_coverage`, `cache_control_immutable`, `h2_server_basic`; invalid-free reports (4): `cli/cli_basic`, `cli_errors`, `cli_help`, `cli_mixed`; 0xC0000409 (1): `file/file_sync`; access violation (1): `http/h2_connection_frames`.
- timeout, 10 s (4): `db/db_ddl`, `exception/exception`, `file/dir_ops`, `http/h2_frame_min`.
- fail (1): `db/db_convenience` (an assertion).
- By group (REC 6): 9 of the 17 pass whole. The others: `http` 128 of 161, `db` 23 of 33, `cli` 1 of 6, `file` 13 of 16, `exception` 3 of 5, `aio` 7 of 8, `crypto` 24 of 25, `hash` 3 of 4.

## E. Reconciliation with the runner's totals

Tests 397 and 397. Passed 341 and 341. Failed 44 plus crashed 12 against 56 here. The split is reproduced by this reading of the entries: failed is the 13 compile errors, the 4 timeouts, the failed assertion and the 26 crashes that the test program reports itself before it ends with exit code -2 (25 heap corruptions, 1 access violation); crashed is the 12 entries tagged `X003`. `Compile errors: 13` equals the 13 files here. No `Skipped` line; no file without an outcome; none unresolved.

## F. Against the second full run (context only; other sources, other load)

385 of 397 files have the same status. Passed there, crash here with heap corruption (8): `exception/exception_subclass`, `http/router_mixed`, `security_minimal` and the five `http/incoming_*` files named above. Did not pass there, pass here (4): `collections/drop_btree_debug`, `crypto/key`, `crypto/sign` (timeouts then), `http/router_basic` (assertion then). Not passing in both with another status (10): nine move among timeout, the crash kinds and a failed assertion; `cli/cli_basic` did not compile there and here compiles and crashes. 13 of the 14 compile failures of that run stay. No file newly fails to compile.

That run used sources older than v0.3.94, so it cannot separate instability from the change of sources. `std/http` and `std/db` hold 22 of the 26 heap corruptions; both are among the six groups item 1.8 repeats before reading.

## G. Predictions

**B** (part 10 of the predictions file, appended 18:54:12, in the same second as the start, by the same script). All eleven held (61 to 71; table REC 11): 56 do not pass against 38 to 66; 385 keep their status against at least 367; 13 of 14 compile failures stay and none is new; 8 files newly fail at run time against 0 to 10; `std/db` 10 against 5 to 14; `std/http` 33 against 18 to 34; 13 min 42 s against 11 to 22 minutes. The intervals were wide and two outcomes sit at their edge, so this scoring says little. I predicted counts, not classes: that all eight newly failing files end with heap corruption was not predicted.

**Voices.** None predicted this run. Outputs 023 stay locked and untested; E's 2-of-3 threshold stays recorded as dissent.

## H. Deviations

1. The command ran under `timeout 3048`, which would have stopped it at 19:45:00, to keep the hour. Not reached.
2. An error of mine, found while writing this reply: the first version of the record said ten of the 17 groups pass whole; nine do (counted by hand; now taken from the per-file table). A second count, in its last section, went from nine to ten (files that changed failing class, `cli_basic` included). No outcome changes. First version in the first commit, correction in the second.
3. Two identity records beyond the protocol's, one after each commit (19:17:40, 19:20:14): HEAD moved; the six binaries and the trees `compiler`, `lib` and `tools` did not. Each asks the compiler for its version and nothing else.
4. Nothing else ran: no rerun, no probe, no single-file build.

## I. The commits (local; no push, no branch switch, no destructive operation)

The pre-commit hook only format-checks staged C or C++ files. With none staged it printed "No C/C++ files staged, skipping format check" and ran nothing else.

1. `527bf4da9cf1c4bc767d24c83306d8c293f21dbb` (19:17:30), 44 files, staged from a list of exact paths. The staged set was compared with the list (44 of 44, nothing else), its diff summary was read, and every file was scanned for local paths, account names and key-shaped text (none found).
   - `.rulebook/tasks/phase0y_enum-payload-reservation-matches-access/tasks.md`
   - `docs/analysis/general-review-2026-12/`: `README.md`, `14-enum-layout-sites-2026-12-05.md`, `15-found-in-the-gate-reference-runs-2026-12-05.md`
   - `llm-council/`: `README.md`, `STATUS.md`
   - `llm-council/active_judge/`: `fixed-index.md`, `journal.md`, `state.json`, `docs/00-compiled.md`, `docs/00-document-index.md`
   - `llm-council/active_judge/outputs/`: `020-enum-repair-proposals-`, `021-enum-repair-cross-critique-` and `023-enum-repair-boundary-predictions-`, each with `A.md`, `C.md`, `D.md`, `E.md`, `F.md` and `request.md`; `024-jev-enum-repair-boundary.json`
   - `llm-council/active_judge/queue/`: `022-claude.md`, `022-reply.md`, `025-claude.md`, `025-reply.md`, `026-claude.md`, `026-reply.md`, `027-claude.md`, `027-reply.md`, `028-claude.md`
   - `llm-council/bench/`: `2026-12-05-voice-b-predictions.md`, `2026-12-05-cycle3-added-baseline.md`, `2026-12-05-cycle3-gate-reference-A.md`, `-B.md`, `-C.md`
2. `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` (19:19:15), 1 file: `llm-council/bench/2026-12-05-cycle3-gate-reference-C.md`, the correction of H.2.

Four of the 44 paths are outside `llm-council/`: review files 14 and 15, the review's README and the task's checklist. They are documents written for requests 022, 026 and 027; no code, test or scratch file is among the 44. If "council records" is meant more narrowly, say so and later commits keep to `llm-council/`. Not committed: this reply and what is written after it.

## J. Thresholds and remaining gates

- Membership and input identity match exactly; no missing or unresolved outcome in C. Reference coverage: 1551 of 2036 eligible files (A 350, B 804, C 397); incomplete for one file of A (`report_color`).
- One run is one sample: 42 of C's 56 failures are timeouts or crashes. No attribution to the enum defect.
- Not run: D (485 files, 36 modules, 44 programs); the repeat of item 1.8's six groups; the four files alone.

Proposed next requests, each under one hour:

1. Batch D, command of `.sandbox/gate_filters.txt`. By the rate measured twice, under half an hour; unmeasured.
2. The repeat of the six groups of item 1.8 and the four files alone.
3. Then the patch and `scripts\build.bat`; matched validation; the gate on the repaired compiler; regression tests last.
4. For the owner, outside this cycle: G-198, G-199, and the heap corruption of `std/http` and `std/db` (G-180, G-181).
