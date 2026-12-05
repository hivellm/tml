# Cycle 3: reference run of the test gate before the repair, part C (v0.3.95)

Council Cycle 3, request 028 of the judge, run by voice B on 2026-12-05. The third of
four runs that record, file by file, what the test suite does on the compiler as it is
committed, before the enum repair is built. Part C is 17 modules of `lib/std/tests/`:
`aio`, `cli`, `collections`, `console`, `crypto`, `datetime`, `db`, `debug`, `di`, `env`,
`events`, `exception`, `ffi`, `file`, `glob`, `hash` and `http`. The four parts, the
checks of their lists and the filters are in the record of part A,
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` (its section 3), and are not
repeated here. Like parts A and B, this run measures no benefit of the repair: it is the
"before" side that the same command will be compared with afterwards.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are
local.

## 1. Result

| | |
|---|---|
| Planned | 397 files in 28 programs, 17 groups |
| Pass | 341 |
| Do not pass | 56: 13 do not compile, 38 crash, 4 time out, 1 fails a check |
| No outcome recorded by the runner | 0 |
| Wall clock | 13 min 42 s (18:54:12 to 19:07:54) |
| Exit code of the runner | 1 |
| Compiler and inputs before and after | identical (section 2) |

- The log names the 28 planned programs and no other. All 28 build: no program fails to
  link, and none was rebuilt file by file.
- The runner's own totals agree with the counts made here from its log: 397 tests, 341
  passed, 44 failed and 12 crashed (56). It prints no `Skipped` line: every file has an
  outcome, and no file is unresolved.
- 38 of the 56 are crashes, and 26 of those are heap corruption (0xC0000374): 17 in
  `std/http`, 5 in `std/db`, and one each in `std/crypto`, `std/exception`, `std/file` and
  `std/hash`.
- Nine of the 17 groups pass whole. `std/http` has 33 of the 56 failures and `std/db` has
  10; `std/cli` passes one file of six.
- Against the second full run of the same day, which is not a matched comparison, 385 of
  the 397 files have the same status. Eight passed there and crash here, all with heap
  corruption; four did not pass there and pass here (section 10).
- Part D, the repeat of the six groups named by the task and the four files run on their
  own have not been run.

## 2. Identity of the compiler and of the inputs

Recorded with `.sandbox/gate_identity.sh` at 18:53:25, before the run, and at
19:07:54, after it. The two records are identical, and equal to the records of parts A
and B.

- Commit `9f5b4a465faaa2eb04b850c674a7f2758fa15b77` on `fix/review-2026-12-followups`:
  three commits after `55f1bd2c` (v0.3.95), which touch only `.rulebook/` and
  `llm-council/`.
- `git diff --stat 55f1bd2c -- compiler lib tools`: empty. `git status --short --
  compiler lib tools`: empty. Sources and tests under those trees are those of
  `55f1bd2c`, with nothing uncommitted and nothing untracked.
- `build/debug/bin/tml.exe --version`: `tml 0.3.95 (modular)`.
- No `tml.exe`, `tml_tests.exe`, `ninja.exe`, `cmake.exe` or `zig.exe` process at either
  moment.

| Binary | SHA-256 |
|---|---|
| `build/debug/bin/tml.exe` | `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3` |
| `plugins/tml_compiler.dll` | `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b` |
| `plugins/tml_codegen_x86.dll` | `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6` |
| `plugins/tml_mcp.dll` | `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb` |
| `plugins/tml_test.dll` | `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b` |
| `plugins/tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

The inputs. The 397 files of part C were hashed again at 18:53:28, before the run, and at
19:07:57, after it (`.sandbox/gate_manifest_check.py`). Both times 397 of 397
have the size and the SHA-256 of the manifest `.sandbox/gate_manifest_v0.3.95.tsv`, and
the digest of the part is
`1536cb1d4b7bf62c320b63127d7dcd47444a2fb78b523f12690599d4a91c5a94`, the value recorded
with part A.

Nothing was compiled or run between the end of part B (18:46:48) and the start of this
run, except the two identity records, which ask the compiler for its version.

## 3. Planned and observed programs

Planned, from the runner's own listing made for request 026
(`.sandbox/gate_suites_C.txt`, equal to `.sandbox/gate_programs_C.txt`): 28 programs for
397 files in 17 groups. Observed in the log:

- First line: `Running 397 tests in 28 suites`. The runner compiled them in one batch of
  28 programs.
- 28 of the 28 planned programs have a build line, none is built twice, and the log has no
  other program name. All 28 end with `OK`, although 13 files, in five of them, have a
  compile error entry of their own.
- The runner's result cache records a file count for each program
  (`.sandbox/gate_membership_check.py`): it equals the planned count in all 28.
- The 56 failure entries all name files of the planned list.
- What the run does not show: the runner prints no line for a file that passes, so the
  members of a program are observed through its name, its file count and its failure
  entries, not file by file. The planned members are in section 9.

## 4. Command and timing

```
build/debug/bin/tml.exe test --filter=lib/std/tests/aio/ --filter=lib/std/tests/cli/ --filter=lib/std/tests/collections/ --filter=lib/std/tests/console/ --filter=lib/std/tests/crypto/ --filter=lib/std/tests/datetime/ --filter=lib/std/tests/db/ --filter=lib/std/tests/debug/ --filter=lib/std/tests/di/ --filter=lib/std/tests/env/ --filter=lib/std/tests/events/ --filter=lib/std/tests/exception/ --filter=lib/std/tests/ffi/ --filter=lib/std/tests/file/ --filter=lib/std/tests/glob/ --filter=lib/std/tests/hash/ --filter=lib/std/tests/http/ --no-cache --no-fail-fast --no-color > .sandbox/gate_C_v0.3.95.log 2>&1
```

This is the command of `.sandbox/gate_filters.txt`; its arguments were taken from that
file by the launch script, not typed again. It was started under `timeout 3048`, which
would have stopped it at 19:45:00, so that the hour of the request (to 19:53:06) could
hold. The bound was not reached: the run ended by itself.

- Started 18:54:12, ended 19:07:54: 13 min 42 s. The runner reports 820,660 ms. Exit
  code 1.
- Log: 677 lines, SHA-256
  `696cf7a7bf95e15427c4c1b52ee9310681148e067a1fdd9faa7a9d596cb98615`.
- The runner's result cache was copied right after the run:
  `.sandbox/gate_C_v0.3.95_tests_cache.json`, SHA-256
  `b6a997167956e8b8dc231bbc7a77970090d78056118aa1581535e73f63018ed9`.
- The library state was captured once, in 50.0 s. The build times of the
  programs add up to 83.3 minutes.

## 5. How a status is derived, and the runner's totals

The rule of parts A and B, applied by the same script, `.sandbox/gate_outcomes.py`. A
failure entry from the compile or link step is `compile-error`. One from the run is
`crash`, `timeout` or `fail`. `pass` needs an `OK` build line for the file's program, no
failure entry for the file, and a number of such files in the program equal to the number
the runner's result cache gives as passed. When the cache gives fewer passes for a
program than the program has files without a failure entry, the run does not say which of
them has no outcome: every such file of that program is recorded as `unresolved`, and
none as a pass.

Totals of the runner against the counts made here: tests 397 and 397; passed 341 and
341; failed 44 plus crashed 12 against 56 that do not pass; no `Skipped` line, and no
file without an outcome here. The two numbers of the runner are reproduced by this
reading of the entries: "failed" is the 13 files that do not compile, the 4 timeouts, the
failed assertion and the 26 crashes that the test program reports itself before it ends
with exit code -2 (25 heap corruptions and the access violation); "crashed" is the other
12, where the process ends with a crash code or with invalid-free reports. Its line
`Compile errors: 13` equals the 13 files with a compile error here.

Per program, 28 units compared: the pass count made here equals the one in the result
cache in all 28. No file is `unresolved`.

## 6. By group

| Group | Files | Pass | Compile error | Crash | Timeout | Fail | No outcome |
|---|---|---|---|---|---|---|---|
| `std/aio` | 8 | 7 | 1 |  |  |  |  |
| `std/cli` | 6 | 1 |  | 5 |  |  |  |
| `std/collections` | 104 | 104 |  |  |  |  |  |
| `std/console` | 5 | 5 |  |  |  |  |  |
| `std/crypto` | 25 | 24 |  | 1 |  |  |  |
| `std/datetime` | 6 | 6 |  |  |  |  |  |
| `std/db` | 33 | 23 | 2 | 6 | 1 | 1 |  |
| `std/debug` | 1 | 1 |  |  |  |  |  |
| `std/di` | 5 | 5 |  |  |  |  |  |
| `std/env` | 4 | 4 |  |  |  |  |  |
| `std/events` | 9 | 9 |  |  |  |  |  |
| `std/exception` | 5 | 3 |  | 1 | 1 |  |  |
| `std/ffi` | 3 | 3 |  |  |  |  |  |
| `std/file` | 16 | 13 |  | 2 | 1 |  |  |
| `std/glob` | 2 | 2 |  |  |  |  |  |
| `std/hash` | 4 | 3 |  | 1 |  |  |  |
| `std/http` | 161 | 128 | 10 | 22 | 1 |  |  |
| Total | 397 | 341 | 13 | 38 | 4 | 1 | 0 |

## 7. Programs

One row per planned program. "Build" is the runner's own line for the program. A group
that does not link is built again one file per program; its row then says so.

| Program | Files | Build | Seconds | Pass | Do not pass | No outcome |
|---|---|---|---|---|---|---|
| `std_aio` | 8 | OK | 80 | 7 | 1 | 0 |
| `std_cli` | 6 | OK | 64 | 1 | 5 | 0 |
| `std_collections_1` | 25 | OK | 198 | 25 | 0 | 0 |
| `std_collections_2` | 25 | OK | 234 | 25 | 0 | 0 |
| `std_collections_3` | 25 | OK | 181 | 25 | 0 | 0 |
| `std_collections_4` | 25 | OK | 177 | 25 | 0 | 0 |
| `std_collections_5` | 4 | OK | 29 | 4 | 0 | 0 |
| `std_console` | 5 | OK | 38 | 5 | 0 | 0 |
| `std_crypto` | 25 | OK | 449 | 24 | 1 | 0 |
| `std_datetime` | 6 | OK | 42 | 6 | 0 | 0 |
| `std_db_1` | 25 | OK | 223 | 15 | 10 | 0 |
| `std_db_2` | 8 | OK | 69 | 8 | 0 | 0 |
| `std_debug` | 1 | OK | 7 | 1 | 0 | 0 |
| `std_di` | 5 | OK | 42 | 5 | 0 | 0 |
| `std_env` | 4 | OK | 27 | 4 | 0 | 0 |
| `std_events` | 9 | OK | 206 | 9 | 0 | 0 |
| `std_exception` | 5 | OK | 36 | 3 | 2 | 0 |
| `std_ffi` | 3 | OK | 28 | 3 | 0 | 0 |
| `std_file` | 16 | OK | 260 | 13 | 3 | 0 |
| `std_glob` | 2 | OK | 47 | 2 | 0 | 0 |
| `std_hash` | 4 | OK | 40 | 3 | 1 | 0 |
| `std_http_1` | 25 | OK | 408 | 21 | 4 | 0 |
| `std_http_2` | 25 | OK | 391 | 24 | 1 | 0 |
| `std_http_3` | 25 | OK | 330 | 16 | 9 | 0 |
| `std_http_4` | 25 | OK | 404 | 18 | 7 | 0 |
| `std_http_5` | 25 | OK | 446 | 16 | 9 | 0 |
| `std_http_6` | 25 | OK | 409 | 24 | 1 | 0 |
| `std_http_7` | 11 | OK | 135 | 9 | 2 | 0 |

## 8. Files that do not pass or have no outcome

56 files that do not pass and 0 with no outcome, of 397. "Unit" is the program the file
was built in. "Class" is the label given by the scratch triage tool. The signature is
the first line of the runner's failure entry, with addresses and clock times removed.

| File | Unit | Status | Class | Exit | Signature |
|---|---|---|---|---|---|
| `lib/std/tests/aio/async_file.test.tml` | `std_aio` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:23446:27: error: '%t7604' defined with type 'i64' bu |
| `lib/std/tests/cli/cli_basic.test.tml` | `std_cli` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/cli/cli_defaults.test.tml` | `std_cli` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/cli/cli_errors.test.tml` | `std_cli` | crash | R5. crash with invalid-free reports | -1073741569 | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/cli/cli_help.test.tml` | `std_cli` | crash | R5. crash with invalid-free reports | -1073741569 | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/cli/cli_mixed.test.tml` | `std_cli` | crash | R5. crash with invalid-free reports | -1073741569 | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/crypto/crypto_error.test.tml` | `std_crypto` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_convenience.test.tml` | `std_db_1` | fail | R7. assertion failed | -1 | assertion failed at :179: correct name |
| `lib/std/tests/db/db_ddl.test.tml` | `std_db_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/db/db_orm_decorators.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_entity.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_entity_phase2.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_lifecycle.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_queryset.test.tml` | `std_db_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/db/db_orm_relations_integration.test.tml` | `std_db_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5181:26: error: '%this' defined with type 'ptr' but  |
| `lib/std/tests/db/db_orm_relations_phase4.test.tml` | `std_db_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4962:26: error: '%this' defined with type 'ptr' but  |
| `lib/std/tests/db/db_query_groupby.test.tml` | `std_db_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/exception/exception.test.tml` | `std_exception` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/exception/exception_subclass.test.tml` | `std_exception` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/file/dir_ops.test.tml` | `std_file` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/file/file_sync.test.tml` | `std_file` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/std/tests/file/pathbuf.test.tml` | `std_file` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/hash/hash.test.tml` | `std_hash` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/cache_control_basic.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/std/tests/http/cache_control_coverage.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/cache_control_immutable.test.tml` | `std_http_1` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/chunked_coverage.test.tml` | `std_http_1` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/cors_coverage.test.tml` | `std_http_2` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/h2_build_response.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:15839:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_connection_frames.test.tml` | `std_http_3` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/http/h2_connection_streams.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13661:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_flow_control.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13035:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_frame_decode.test.tml` | `std_http_3` | compile-error | H. borrow checker error |  | use of moved value: 'payload' |
| `lib/std/tests/http/h2_frame_encode.test.tml` | `std_http_3` | compile-error | H. borrow checker error |  | use of moved value: 'buf' |
| `lib/std/tests/http/h2_frame_min.test.tml` | `std_http_3` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/http/h2_hpack_headers.test.tml` | `std_http_3` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:11942:21: error: integer constant must have integer  |
| `lib/std/tests/http/h2_server_basic.test.tml` | `std_http_3` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/std/tests/http/http_json_response.test.tml` | `std_http_4` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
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
| `lib/std/tests/http/router_mixed.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/http/router_params.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/security_coverage.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/security_headers.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/security_minimal.test.tml` | `std_http_5` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/stream_coverage.test.tml` | `std_http_6` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/ws_coverage.test.tml` | `std_http_7` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/http/ws_upgrade_coverage.test.tml` | `std_http_7` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18239:20: error: use of undefined value '@tml_N3std6 |

## 9. Members of every program

Every planned file, by program and folder. A name is written without its `.test.tml`
ending; a file with another ending is written in full. A file not listed in the section
before this one passed.

- `std_aio` (8):
  - `lib/std/tests/aio/`: async_file, event_loop, poller, simple, tcp_socket_handle, timer_wheel, timer_wheel_callbacks, udp_socket_handle
- `std_cli` (6):
  - `lib/std/tests/cli/`: cli_basic, cli_defaults, cli_errors, cli_help, cli_mixed, cli_positional
- `std_collections_1` (25):
  - `lib/std/tests/collections/`: arraylist, arraylist_add_range, behaviors, binary_heap, binary_heap_extras, btree_deque_get_ref, btreemap, btreemap_forin, btreemap_generic, btreemap_intoiter, btreemap_iter, btreemap_iter2, btreemap_range, btreeset, btreeset_drop, btreeset_iter, btreeset_iter2, btreeset_ops, buffer_be, buffer_compare, buffer_compare_equals, buffer_core, buffer_data_ptr, buffer_duplicate, buffer_endian
- `std_collections_2` (25):
  - `lib/std/tests/collections/`: buffer_float, buffer_i8_u16be, buffer_le, buffer_realloc, buffer_remaining, buffer_search, buffer_sequential, buffer_slice_str, buffer_string, buffer_swap, buffer_swap32_64, buffer_u32be_u64le, class_coverage, collections, collections_advanced, collections_methods, d0_row_collision, deque, deque_drop, deque_extras, deque_extras2, drop_btree_debug, drop_buffer, drop_buffer2, drop_buffer3
- `std_collections_3` (25):
  - `lib/std/tests/collections/`: drop_buffer4, drop_isolate_a, hashmap_basic, hashmap_drain, hashmap_dynamic_keys, hashmap_extend, hashmap_extras, hashmap_get_or_set, hashmap_get_ref, hashmap_i32_i32, hashmap_i64_str, hashmap_iter, hashmap_iter_coverage, hashmap_keys, hashmap_mixed_int, hashmap_retain, hashmap_scale, hashmap_str_bool, hashmap_str_str, hashset, hashset_from_iter, hashset_full, hashset_into_iter, hashset_iter, hashset_iter_edge
- `std_collections_4` (25):
  - `lib/std/tests/collections/`: hashset_iter_next, hashset_iterator_behavior, interval_tree, iter_ref, linkedlist, linkedlist_coverage, list_behaviors, list_coverage, list_drain, list_drop_in_place, list_from_iter, list_get_ref, list_index_mut, list_interior_ref, list_iter, list_phase1, list_phase2, list_phase2b, list_phase3, list_pure, list_retain, list_sort, map_interior_ref, queue, stack
- `std_collections_5` (4):
  - `lib/std/tests/collections/`: test_hashmap_iter, trie, vec, vec_with_capacity
- `std_console` (5):
  - `lib/std/tests/console/`: basic_output, counting, grouping_assert_table, minimal, timing
- `std_crypto` (25):
  - `lib/std/tests/crypto/`: cipher, cipher_aes, cipher_algorithm_methods, cipher_authtag, cipher_enum, cipher_helpers, constants, crypto_error, dh, dh_set_pubkey, ecdh, error, hash, hash_drop, hmac, hmac_drop, hmac_update_bytes, kdf, key, random, rsa, sha256_pure, sign, x509, x509_test_minimal
- `std_datetime` (6):
  - `lib/std/tests/datetime/`: datetime_format, datetime_from_parts, datetime_methods, datetime_now, datetime_parse, integ_datetime
- `std_db_1` (25):
  - `lib/std/tests/db/`: db_bench, db_convenience, db_ddl, db_error, db_error_advanced, db_features, db_integration, db_migration, db_orm_decorators, db_orm_entity, db_orm_entity_phase2, db_orm_lifecycle, db_orm_queryset, db_orm_queryset_phase5, db_orm_relation, db_orm_relations_integration, db_orm_relations_phase4, db_orm_repository_phase3, db_pool, db_pool_advanced, db_qs_join_smoke, db_qs_phase5, db_query_delete, db_query_groupby, db_query_misc
- `std_db_2` (8):
  - `lib/std/tests/db/`: db_query_select, db_query_update, db_schema, db_stmt_execute_bound, db_types, db_value, db_value_coerce, db_value_extra
- `std_debug` (1):
  - `lib/std/tests/debug/`: debug_print_basic
- `std_di` (5):
  - `lib/std/tests/di/`: di_application, di_config, di_http_integration, di_module, di_registry
- `std_env` (4):
  - `lib/std/tests/env/`: env, env_args, env_basic, env_setget
- `std_events` (9):
  - `lib/std/tests/events/`: emitter_advanced, emitter_async, emitter_basic, emitter_emit, emitter_event_names, emitter_la_clear, emitter_listeners_of, emitter_prepend, emitter_realloc
- `std_exception` (5):
  - `lib/std/tests/exception/`: exception, exception_basic, exception_methods, exception_real_classes, exception_subclass
- `std_ffi` (3):
  - `lib/std/tests/ffi/`: cstr_extra_coverage, cstring, os_str
- `std_file` (16):
  - `lib/std/tests/file/`: binary_io, bufio, bufreader, bufwriter, cwd_debug, dir_ops, file, file_sync, lines_iter_advanced, lines_iterator, linewriter, metadata, path, path_basic, path_is_relative, pathbuf
- `std_glob` (2):
  - `lib/std/tests/glob/`: glob_find_all, glob_pattern
- `std_hash` (4):
  - `lib/std/tests/hash/`: hash, hash_basic, hash_bytes_coverage, hash_murmur_coverage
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

## 10. Against the second full run (not a matched comparison)

The caveat of part A holds (its section 9): the second full run of the same day
(`.sandbox/full_run_2.log`, 12:55 to 14:13) was made on sources older than v0.3.94 and
under another load. It says where to look and is not a "before" for anything.

Of the 397 files, 52 did not pass there: 14 did not compile and 38 failed when run.
385 have the same status in both runs.

Passed there, do not pass here (8), each with heap corruption (0xC0000374):
`lib/std/tests/exception/exception_subclass.test.tml`,
`lib/std/tests/http/incoming_convenience.test.tml`,
`lib/std/tests/http/incoming_coverage.test.tml`,
`lib/std/tests/http/incoming_headers.test.tml`,
`lib/std/tests/http/incoming_more.test.tml`,
`lib/std/tests/http/incoming_parse.test.tml`,
`lib/std/tests/http/router_mixed.test.tml` (with invalid-free reports),
`lib/std/tests/http/security_minimal.test.tml`.

Did not pass there, pass here (4):

| File | Then |
|---|---|
| `lib/std/tests/collections/drop_btree_debug.test.tml` | timeout, 10 s limit |
| `lib/std/tests/crypto/key.test.tml` | timeout, 10 s limit |
| `lib/std/tests/crypto/sign.test.tml` | timeout, 100 ms limit |
| `lib/std/tests/http/router_basic.test.tml` | assertion failed |

Do not pass in both, with another status (10):

| File | Then | Now |
|---|---|---|
| `lib/std/tests/cli/cli_basic.test.tml` | did not compile (K001) | compiles; crash with invalid-free reports |
| `lib/std/tests/exception/exception.test.tml` | heap corruption | timeout, 10 s limit |
| `lib/std/tests/file/dir_ops.test.tml` | access violation | timeout, 10 s limit |
| `lib/std/tests/file/file_sync.test.tml` | access violation | crash 0xC0000409 |
| `lib/std/tests/http/h2_frame_min.test.tml` | heap corruption | timeout, 10 s limit |
| `lib/std/tests/http/h2_server_basic.test.tml` | access violation | crash 0xC00000FF |
| `lib/std/tests/http/multipart_coverage.test.tml` | timeout, 10 s limit | heap corruption |
| `lib/std/tests/http/router_params.test.tml` | assertion failed | heap corruption |
| `lib/std/tests/http/security_coverage.test.tml` | access violation | heap corruption |
| `lib/std/tests/http/security_headers.test.tml` | access violation | heap corruption |

Of the 14 files that did not compile there, 13 do not compile here, each with the class of
message it had; the other, `cli_basic`, compiles and crashes when run. No file that passed
there fails to compile here. Of the 38 that failed when run there, 34 do not pass here,
nine of them in another class, and four pass.

Besides `cli_basic`, 21 files moved between passing, a timeout, a crash and a failed
check: 8 from passing, 4 to passing, 9 from one of the failing classes to another. In part
B the same count is 9 of 804. The second full run was made on sources older than v0.3.94,
so this comparison does not say how much of the movement is the instability of these
classes and how much comes from the sources.

## 11. Predictions against the result

Voice B's predictions for this run are part 10 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`, appended at 18:54:12, before the
run was started in the same second by the same script.

| Prediction | Outcome |
|---|---|
| 61. The first line says 397 tests in 28 suites; the 28 planned programs and no other, except one-file programs of a program that does not build as a whole | held: 28 of 28, and no other program |
| 62. Between 38 and 66 files do not pass | held: 56 |
| 63. At least 367 files keep the status of the second full run | held: 385 |
| 64. At least 9 of the 14 files that did not compile there do not compile here | held: 13 |
| 65. Between 0 and 3 files that passed there do not compile here | held: none |
| 66. Of the 38 files that failed when run there, at least 24 do not pass and at least 5 change class or pass | held: 34 do not pass; 9 change class and 4 pass |
| 67. Between 0 and 10 files that passed there time out, crash or fail here | held: 8, all heap corruption |
| 68. `std/db`: between 5 and 14 of its 33 files do not pass. `std/http`: between 18 and 34 of its 161 | held: 10 and 33 |
| 69. `Skipped` between 0 and 2 | held: 0 |
| 70. Wall clock between 11 and 22 minutes; one chance in twenty that the bound cuts the run | held: 13 min 42 s; the bound was not reached |
| 71. The runner's exit code is not zero; compiler identity and inputs unchanged | held: 1; identical |

All eleven held, and that says less than it seems. I had written that I expected more
movement than in parts A and B and made the intervals wide for it: 38 to 66 for a count
that came out at 56, 18 to 34 for `std/http`. Two outcomes are at the edge of their
interval: `std/http` has 33 failures against a limit of 34, and eight files that passed at
midday crash now against a limit of 10. An interval that wide is hard to miss. The time
estimate used the rate measured in part B (about six programs at a time) and was right:
83.3 minutes of builds in 13.7 minutes of wall clock.

The other voices made no prediction of this run. Their gate predictions are about the
comparison after the repair (outputs 023 of the judge's folder) and stay untested.

## 12. What this run is and is not

- One run of 397 files on v0.3.95: the reference outcome of part C, one sample. 42 of the
  56 failures are timeouts or crashes. Since the second full run twelve files moved
  between passing and not passing and ten moved from one failing class to another, one of
  them from a compile error to a crash. A status of these classes can change with no
  change of the compiler, which is why the gate rule asks for three more runs before a
  difference counts.
- It attributes nothing to the enum defect. A count of failures does not say which of
  them, if any, comes from it.
- It is not the full suite. With parts A and B, 1551 of the 2036 eligible files have a reference run (350, 804 and 397), and one of them, in
  part A, has no outcome. Part D (485 files) has not
  been run, the 69 files of `compiler-tml/tests/` are left out, and neither the repeat of
  the six groups named by item 1.8 of the task nor the four files of `lib/core/tests` run
  on their own has been made.
- For the matched run after the repair: the same command, the same files (section 2), the
  same machine. The comparison is file by file against
  `.sandbox/gate_C_v0.3.95_outcomes.tsv`, which sections 8 and 9 reproduce. A file that
  passes here and fails there is run three more times with its whole group before
  anything is concluded.

Artifacts under `.sandbox/`: `gate_C_v0.3.95.log` (raw log), `gate_C_v0.3.95_outcomes.tsv`
(one row per file), `gate_C_v0.3.95_summary.txt`, `gate_C_v0.3.95_tests_cache.json`,
`gate_C_v0.3.95_facts.txt`, `gate_C_v0.3.95_membership.txt`, `gate_C_v0.3.95_hashes.txt`
(the two checks of the inputs), `gate_C_times.txt` (with the command line as run),
`gate_C_pred_hash.txt`, `gate_identity.log`, `gate_prev_C.tsv` (the second full run's
failures among these files), `gate_predict_C.txt`, and the tools `gate_identity.sh`,
`gate_manifest_check.py`, `gate_membership_check.py`, `gate_predict.py`,
`gate_outcomes.py`, `gate_tables.py`, `gate_facts.py`, `triage_full_run.py`.
