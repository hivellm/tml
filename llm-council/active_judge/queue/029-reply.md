# Reply 029 (voice B): reference batch D of the gate

Executed as locked; deviations in H. No compiler edit, build, test addition or commit; no run outside the command; the repeats of item 1.8 and the patch not started. Request recorded 19:22:19; batch 19:24:07 to 19:45:49, **21 min 42 s**; this reply within the hour. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-D.md` (REC; one 24,000-character read returns its sections 1 to 7 and the table of section 8 down to `std/sqlite`).

## A. Identity (MEASURED: records of 19:23:09 and 19:45:49, identical)

1. HEAD `d6fda99e` at both: the two commits of documents of request 028 after `9f5b4a46`, where A to C ran. `git diff --stat 55f1bd2c -- compiler lib tools` empty; `git status --short -- compiler lib tools` empty; `tml 0.3.95 (modular)`; the six binaries are those of A to C (`tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623, `tml_mcp.dll` 9affa186, `tml_test.dll` e16d4dbf, `tml_tools.dll` 3387709a; full values REC 2).
2. Exclusive use: no `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at either record.
3. Inputs: the 485 files hashed again at 19:23:12 and at 19:45:51. Both times 485 of 485 have the size and SHA-256 of the manifest; digest 56ae4dc6, the value of reply 026.
4. Nothing was compiled or run between the end of batch C and the start of this one, except identity records.

## B. Command, time, exit code (MEASURED, one run)

`build/debug/bin/tml.exe test`, the 36 filters `--filter=lib/std/tests/<module>/` (`ia` to `zlib`), then `--no-cache --no-fail-fast --no-color > .sandbox/gate_D_v0.3.95.log 2>&1`: the line of `.sandbox/gate_filters.txt`, its arguments read from that file by the launch script (whole line: REC 4). Runner duration 1,300,688 ms; **exit code 1**. Log 1493 lines, SHA-256 f8764552. Result cache copied at the end: `.sandbox/gate_D_v0.3.95_tests_cache.json`, SHA-256 3ea530fa. Library state captured once, 50.0 s; program build times add up to 107.4 minutes (about five programs at a time; one program of `std/stream` took 13 minutes).

## C. Membership, planned against observed

- Planned (runner's listing of request 026): 485 files, 36 groups, 44 programs. First line of the log: `Running 485 tests in 44 suites`; two compile batches, of 40 and of 4.
- 44 of 44 planned programs have a build line; none built twice; no other program name in the log; no group rebuilt file by file. 43 `OK`, 1 `FAIL`: `std_search`, a program of one file, which does not compile.
- The result cache's file count per program equals the plan in all 44.
- The final report has 78 failure entries for files, all planned, and one for a program (`COMPILE ERROR std_search`) that stands for its one file: 79.
- Limit, as before: the runner prints nothing for a passing file, so membership is observed by program name, file count and failure entries, not file by file.

## D. Per-file outcome (MEASURED)

| Status | Files |
|---|---|
| pass | 406 |
| compile error | 37 |
| crash | 27 |
| timeout | 13 |
| fail | 2 |
| no outcome | 0 |
| unresolved | 0 |

Same evidence rule as A to C. 44 units compared with the result cache: equal in all 44. Signatures, units and exit codes: REC 8; all 485 with their program: REC 9 and `.sandbox/gate_D_v0.3.95_outcomes.tsv`. Paths below are under `lib/std/tests/`.

- compile (37): type mismatch in the IR (14): `io/io_text_transform`, `promise/promise_all_settled`, `text/text_search_transform`, `thread/spawn_blocking_basic`, `thread_builder`, `thread_builder_basic`, `thread_builder_spawn_real`, `thread_park_preunpark`, `thread_park_unpark`, `thread_spawn_basic`, `thread_spawn_compute`, `thread_spawn_compute_real`, `thread_spawn_i64`, `thread_spawn_joinhandle`; undefined value (10): `ia/autograd_backward`, `autograd_extra`, `optim_clip`, `optim_sgd`, `train_checkpoint`, `train_dataloader`, `train_dataset`, `search/search`, `sync/sync_barrier.consolidated`, `sync_isolation`; comparison with the unit type (5): `net/ip_addr`, `ip_addr_remaining`, `ip_v4_traits`, `ip_v6_traits`, `net_socket`; borrow error (3): `observable/behavior_subject`, `replay_subject`, `subject_basic`; unknown method (2): `net/ip_addr_eq_direct`, `ip_fmt_cmp`; other K001 (1): `sync/once_lock_get_or_init`; T056 (1): `net/socket_addr_coverage`; code generation timed out after 60 s (1): `zlib/zlib_deflate`.
- crash (27): heap corruption 0xC0000374 (14): `io/io_json`, `json/json_methods`, `json_serialize_coverage`, `msgpack/float_bin_ext`, `protobuf/protobuf_fields`, `protobuf_float`, `protobuf_interop`, `protobuf_map`, `protobuf_messages`, `protobuf_packed`, `protobuf_scalars`, `protobuf_sint`, `protobuf_spec_examples`, `protobuf_well_known`; access violation (8): `ia/tensor_compare`, `json/json_advanced`, `math/bigint`, `net/tls_alpn`, `observable/observable_basic`, `operators`, `sqlite/value`, `sync/sync_channel_try_send`; 0xC00000FF (3): `protobuf/protobuf_file_io`, `protobuf_oneof`, `protobuf_proto_parser`; invalid-free reports (1): `url/url_query`; 0xC0000409 (1): `iter/iter`.
- timeout (13): 10 s (7): `ia/nn_linear`, `json/json_from_json`, `net/net_dns_error`, `observable/observable_factories`, `protobuf/protobuf_basic`, `sync/once_lock_get`, `thread/thread_local`; 100 ms for one test (6): `net/tls_cert_verify`, `tls_cloudflare`, `tls_google`, `tls_verify`, `thread/thread_local_mut`, `thread_park`.
- fail (2): `protobuf/protobuf_codegen`, `protobuf_defaults` (assertions).
- By group (REC 6): 19 of the 36 pass whole. The others: `protobuf` 1 of 17, `net` 51 of 65, `thread` 20 of 34, `ia` 20 of 29, `observable` 2 of 8, `sync` 75 of 80, `json` 19 of 23, `io` 3 of 5, `iter` 0 of 1, `search` 0 of 1, and one file short each: `math`, `msgpack`, `promise`, `sqlite`, `text`, `url`, `zlib`.

## E. Reconciliation with the runner's totals

Tests 485 and 485. Passed 406 and 406. Failed 66 plus crashed 13 against 79 here. The split is reproduced by this reading: crashed is the 13 entries tagged `X003`, which are 7 crashes and the 6 tests killed by the 100 ms limit (counted here as timeouts); failed is the other 66: 37 compile errors, 7 timeouts of the 10-second limit, 2 failed assertions and the 20 crashes that the test program reports itself with exit code -2 (14 heap corruptions, 6 access violations). `Compile errors: 37` equals the 37 files here. No `Skipped` line; no file without an outcome; none unresolved.

## F. Against the second full run (context only; other sources, other load)

482 of 485 files have the same status. Passed there, times out here (1): `sync/once_lock_get`. Did not pass there, pass here (2): `net/tcp_echo` (its code generation timed out then), `zlib/zlib_stream_coverage` (timeout then). Not passing in both with another status (8), all among timeout and the crash kinds: `ia/nn_linear`, `iter/iter`, `json/json_from_json`, `json_serialize_coverage`, `math/bigint`, `protobuf/protobuf_basic`, `protobuf_fields`, `thread/thread_local_mut`. 37 of the 38 compile failures of that run stay, each in its class. No file newly fails to compile. 11 files changed in any way, against 22 of 397 in C.

## G. Predictions

**B** (part 11 of the predictions file, appended 19:24:07, in the same second as the start, by the same script; twelve predictions, the main ones with a central guess this time). Eleven held (table REC 11): 79 do not pass against 68 to 90, guess 78; 482 keep their status against at least 462, guess 471; 37 of 38 compile failures stay and none is new; 1 file newly fails at run time against 1 to 8, guess 4; `std/protobuf` 16, `std/thread` 14, `std/net` 14, each inside its interval; 21 min 42 s against 13 to 25 minutes, guess 18. **Wrong: 83**, the one about a class: I gave two chances in three that the newly failing files would mostly end with heap corruption, as all eight did in C; the one such file is a timeout. I also expected about fourteen files to move and three did: I had taken C, which holds the two unstable folders, as the model for D.

**Voices.** None predicted this run. Outputs 023 stay locked and untested; E's 2-of-3 threshold stays recorded as dissent.

## H. Deviations

1. The command ran under `timeout 2452`, which would have stopped it at 20:04:59, to keep the hour. Not reached.
2. Two scratch tools are new. `.sandbox/gate_run_batch.sh` holds the launch steps of B and C in one file instead of a typed command: same steps, same order. `.sandbox/gate_recount.py` takes every count quoted in a record from the per-file table, after the hand count I got wrong in C; run on C's data it reproduces the corrected record.
3. HEAD differs from A to C by two commits of documents (A.1). Binaries and the trees `compiler`, `lib`, `tools` are identical.
4. No compiler run between requests 028 and 029, and none in this one besides the batch and the two identity records.
5. No commit, as asked. Uncommitted: the D record, this reply, the scoring of part 11, and the edits to the state documents made since `d6fda99e`.

## I. The four parts together (each one run on v0.3.95, same binaries, inputs checked before and after)

| Part | Files | Pass | Compile or link | Crash | Timeout | Fail | No outcome | Wall clock |
|---|---|---|---|---|---|---|---|---|
| A | 350 | 306 | 20 | 14 | 6 | 3 | 1 | 12 min 5 s |
| B | 804 | 757 | 24 | 16 | 7 | 0 | 0 | 21 min 31 s |
| C | 397 | 341 | 13 | 38 | 4 | 1 | 0 | 13 min 42 s |
| D | 485 | 406 | 37 | 27 | 13 | 2 | 0 | 21 min 42 s |
| All | 2036 | 1810 | 94 | 95 | 30 | 6 | 1 | 69 min |

## J. Thresholds and remaining gates

- Membership and input identity match exactly in all four parts. Every eligible file has a reference run; one file of A (`report_color`) has no outcome and stays missing. The 69 files of `compiler-tml/tests/` are outside, by the judge's order.
- One run is one sample: 125 of the 225 failures are timeouts or crashes. No attribution to the enum defect.
- For planning: the four commands take 69 minutes together, so the repaired side cannot fit one request of an hour.
- `std/protobuf`, one of the groups item 1.8 names, has one passing file: it can show at most one pass-to-fail transition.

Proposed next requests, each under one hour:

1. The repeats of item 1.8, before the patch. As I read the item, its six groups are the group of `compiler/tests/compiler/` (231 files, where the enum and `when` tests are), `core/option` (28), `core/result` (20), `std/db` (33), `std/http` (161) and `std/protobuf` (17): 490 files, one command with six filters, about a quarter of an hour by the measured rates (unmeasured). Then the four files alone, three runs each: `--no-suite` and one `--filter=<file path>`, twelve short runs. If both do not fit one hour with the report, two requests.
2. Then the patch and `scripts\build.bat`; matched validation; the gate on the repaired compiler in at least two requests; regression tests last.
3. For the owner, outside this cycle: G-198, G-199, and the heap corruption of `std/http`, `std/db` and `std/protobuf`.
