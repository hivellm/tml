# Cycle 3: reference run of the test gate before the repair, part D (v0.3.95)

Council Cycle 3, request 029 of the judge, run by voice B on 2026-12-05. The last of
four runs that record, file by file, what the test suite does on the compiler as it is
committed, before the enum repair is built. Part D is the other 36 modules of
`lib/std/tests/`, from `ia` to `zlib`; the command of section 4 names them. The four
parts, the checks of their lists and the filters are in the record of part A,
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` (its section 3), and are not
repeated here. Like parts A to C, this run measures no benefit of the repair: it is the
"before" side that the same command will be compared with afterwards.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are
local.

## 1. Result

| | |
|---|---|
| Planned | 485 files in 44 programs, 36 groups |
| Pass | 406 |
| Do not pass | 79: 37 do not compile, 27 crash, 13 time out, 2 fail a check |
| No outcome recorded by the runner | 0 |
| Wall clock | 21 min 42 s (19:24:07 to 19:45:49) |
| Exit code of the runner | 1 |
| Compiler and inputs before and after | identical (section 2) |

- The log names the 44 planned programs and no other. 43 build. The 44th, `std_search`,
  has one file, which does not compile, so there is no program to run. Nothing was
  rebuilt file by file.
- The runner's own totals agree with the counts made here from its log: 485 tests, 406
  passed, 66 failed and 13 crashed (79). It prints no `Skipped` line: every file has an
  outcome, and no file is unresolved.
- 37 of the 79 do not compile: 11 in `std/thread`, 8 in `std/net`, 7 in `std/ia`, and 11
  in seven other groups. 27 crash, 14 of those with heap corruption (0xC0000374), 10 of
  the 14 in `std/protobuf`, where 16 of the 17 files do not pass.
- 19 of the 36 groups pass whole.
- Against the second full run of the same day, which is not a matched comparison, 482 of
  the 485 files have the same status: one passed there and times out here, two did not
  pass there and pass here (section 10). This part moved much less than part C.
- With this run every eligible file has a reference run. The repeat of the six groups
  named by the task and the four files run on their own have not been made.

## 2. Identity of the compiler and of the inputs

Recorded with `.sandbox/gate_identity.sh` at 19:23:09, before the run, and at
19:45:49, after it. The two records are identical. Their binaries, version and
differences from `55f1bd2c` are those of the records of parts A to C; the commit is not.

- Commit `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` on `fix/review-2026-12-followups`:
  five commits after `55f1bd2c` (v0.3.95), which touch only `.rulebook/`,
  `docs/analysis/` and `llm-council/`. Parts A to C were run at `9f5b4a46`; the two
  commits made since then hold documents of this cycle and nothing else.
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

The inputs. The 485 files of part D were hashed again at 19:23:12, before the run, and at
19:45:51, after it (`.sandbox/gate_manifest_check.py`). Both times 485 of 485
have the size and the SHA-256 of the manifest `.sandbox/gate_manifest_v0.3.95.tsv`, and
the digest of the part is
`56ae4dc642b4f73f8119b3d90a2caf6a041c4bacb549a5cf4650c6c208cca146`, the value recorded
with part A.

Nothing was compiled or run between the end of part C (19:07:54) and the start of this
run, except four identity records, which ask the compiler for its version: after part C,
after each of the two commits of documents, and before this run.

## 3. Planned and observed programs

Planned, from the runner's own listing made for request 026
(`.sandbox/gate_suites_D.txt`, equal to `.sandbox/gate_programs_D.txt`): 44 programs for
485 files in 36 groups. Observed in the log:

- First line: `Running 485 tests in 44 suites`. The runner compiled them in two batches,
  of 40 and of 4 programs.
- 44 of the 44 planned programs have a build line, none is built twice, and the log has no
  other program name. 43 end with `OK` and one with `FAIL`: `std_search`, a program of one
  file, `search/search`, which does not compile (undefined value). No group was rebuilt
  file by file.
- 37 files, in 14 programs, have a compile error of their own; 13 of those programs end
  with `OK`.
- The runner's result cache records a file count for each program
  (`.sandbox/gate_membership_check.py`): it equals the planned count in all 44.
- The final report has 78 failure entries for files, all of the planned list, and one for
  a program, `COMPILE ERROR std_search`, which stands for its one file: 79.
- What the run does not show: the runner prints no line for a file that passes, so the
  members of a program are observed through its name, its file count and its failure
  entries, not file by file. The planned members are in section 9.

## 4. Command and timing

```
build/debug/bin/tml.exe test --filter=lib/std/tests/ia/ --filter=lib/std/tests/inspector/ --filter=lib/std/tests/intern/ --filter=lib/std/tests/io/ --filter=lib/std/tests/iter/ --filter=lib/std/tests/json/ --filter=lib/std/tests/log/ --filter=lib/std/tests/lowlevel/ --filter=lib/std/tests/math/ --filter=lib/std/tests/mime/ --filter=lib/std/tests/msgpack/ --filter=lib/std/tests/net/ --filter=lib/std/tests/object/ --filter=lib/std/tests/observable/ --filter=lib/std/tests/os/ --filter=lib/std/tests/pipe/ --filter=lib/std/tests/profiler/ --filter=lib/std/tests/promise/ --filter=lib/std/tests/protobuf/ --filter=lib/std/tests/random/ --filter=lib/std/tests/regex/ --filter=lib/std/tests/runtime/ --filter=lib/std/tests/search/ --filter=lib/std/tests/semver/ --filter=lib/std/tests/signal/ --filter=lib/std/tests/sqlite/ --filter=lib/std/tests/stream/ --filter=lib/std/tests/subprocess/ --filter=lib/std/tests/sync/ --filter=lib/std/tests/text/ --filter=lib/std/tests/thread/ --filter=lib/std/tests/time/ --filter=lib/std/tests/types/ --filter=lib/std/tests/url/ --filter=lib/std/tests/uuid/ --filter=lib/std/tests/zlib/ --no-cache --no-fail-fast --no-color > .sandbox/gate_D_v0.3.95.log 2>&1
```

This is the command of `.sandbox/gate_filters.txt`; its arguments were taken from that
file by the launch script (`.sandbox/gate_run_batch.sh`), not typed again. It was started
under `timeout 2452`, which would have stopped it at 20:04:59, so that the hour of the
request (to 20:22:19) could hold. The bound was not reached: the run ended by itself.

- Started 19:24:07, ended 19:45:49: 21 min 42 s. The runner reports 1,300,688 ms. Exit
  code 1.
- Log: 1493 lines, SHA-256
  `f876455274b42721a423973cb2a9dd95ca8330a19c26655e4711f3691fe2ae2f`.
- The runner's result cache was copied right after the run:
  `.sandbox/gate_D_v0.3.95_tests_cache.json`, SHA-256
  `3ea530faa86efcfb4af92483c4307f18e1c780566d4f938f930ba3d4699ae580`.
- The library state was captured once, in 50.0 s. The build times of the
  programs add up to 107.4 minutes.

## 5. How a status is derived, and the runner's totals

The rule of parts A to C, applied by the same script, `.sandbox/gate_outcomes.py`. A
failure entry from the compile or link step is `compile-error`. One from the run is
`crash`, `timeout` or `fail`. `pass` needs an `OK` build line for the file's program, no
failure entry for the file, and a number of such files in the program equal to the number
the runner's result cache gives as passed. When the cache gives fewer passes for a
program than the program has files without a failure entry, the run does not say which of
them has no outcome: every such file of that program is recorded as `unresolved`, and
none as a pass.

Totals of the runner against the counts made here: tests 485 and 485; passed 406 and
406; failed 66 plus crashed 13 against 79 that do not pass; no `Skipped` line, and no
file without an outcome here. The two numbers of the runner are reproduced by this
reading of the entries. "Crashed" is the 13 entries tagged `X003`: 7 crashes, where the
process ends with a crash code or with invalid-free reports, and the 6 tests killed by
the 100 ms limit of a single test, which this record counts as timeouts. "Failed" is the
other 66: the 37 files that do not compile, the 7 timeouts of the 10-second limit, the 2
failed assertions and the 20 crashes that the test program reports itself before it ends
with exit code -2 (14 heap corruptions and 6 access violations). Its line
`Compile errors: 37` equals the 37 files with a compile error here.

Per program, 44 units compared: the pass count made here equals the one in the result
cache in all 44. No file is `unresolved`.

## 6. By group

| Group | Files | Pass | Compile error | Crash | Timeout | Fail | No outcome |
|---|---|---|---|---|---|---|---|
| `std/ia` | 29 | 20 | 7 | 1 | 1 |  |  |
| `std/inspector` | 2 | 2 |  |  |  |  |  |
| `std/intern` | 1 | 1 |  |  |  |  |  |
| `std/io` | 5 | 3 | 1 | 1 |  |  |  |
| `std/iter` | 1 |  |  | 1 |  |  |  |
| `std/json` | 23 | 19 |  | 3 | 1 |  |  |
| `std/log` | 6 | 6 |  |  |  |  |  |
| `std/lowlevel` | 1 | 1 |  |  |  |  |  |
| `std/math` | 17 | 16 |  | 1 |  |  |  |
| `std/mime` | 8 | 8 |  |  |  |  |  |
| `std/msgpack` | 3 | 2 |  | 1 |  |  |  |
| `std/net` | 65 | 51 | 8 | 1 | 5 |  |  |
| `std/object` | 1 | 1 |  |  |  |  |  |
| `std/observable` | 8 | 2 | 3 | 2 | 1 |  |  |
| `std/os` | 18 | 18 |  |  |  |  |  |
| `std/pipe` | 1 | 1 |  |  |  |  |  |
| `std/profiler` | 1 | 1 |  |  |  |  |  |
| `std/promise` | 5 | 4 | 1 |  |  |  |  |
| `std/protobuf` | 17 | 1 |  | 13 | 1 | 2 |  |
| `std/random` | 17 | 17 |  |  |  |  |  |
| `std/regex` | 4 | 4 |  |  |  |  |  |
| `std/runtime` | 17 | 17 |  |  |  |  |  |
| `std/search` | 1 |  | 1 |  |  |  |  |
| `std/semver` | 7 | 7 |  |  |  |  |  |
| `std/signal` | 2 | 2 |  |  |  |  |  |
| `std/sqlite` | 7 | 6 |  | 1 |  |  |  |
| `std/stream` | 35 | 35 |  |  |  |  |  |
| `std/subprocess` | 3 | 3 |  |  |  |  |  |
| `std/sync` | 80 | 75 | 3 | 1 | 1 |  |  |
| `std/text` | 8 | 7 | 1 |  |  |  |  |
| `std/thread` | 34 | 20 | 11 |  | 3 |  |  |
| `std/time` | 8 | 8 |  |  |  |  |  |
| `std/types` | 17 | 17 |  |  |  |  |  |
| `std/url` | 7 | 6 |  | 1 |  |  |  |
| `std/uuid` | 14 | 14 |  |  |  |  |  |
| `std/zlib` | 12 | 11 | 1 |  |  |  |  |
| Total | 485 | 406 | 37 | 27 | 13 | 2 | 0 |

## 7. Programs

One row per planned program. "Build" is the runner's own line for the program. A group
that does not link is built again one file per program; its row then says so.

| Program | Files | Build | Seconds | Pass | Do not pass | No outcome |
|---|---|---|---|---|---|---|
| `std_ia_1` | 25 | OK | 324 | 19 | 6 | 0 |
| `std_ia_2` | 4 | OK | 46 | 1 | 3 | 0 |
| `std_inspector` | 2 | OK | 21 | 2 | 0 | 0 |
| `std_intern` | 1 | OK | 7 | 1 | 0 | 0 |
| `std_io` | 5 | OK | 82 | 3 | 2 | 0 |
| `std_iter` | 1 | OK | 6 | 0 | 1 | 0 |
| `std_json` | 23 | OK | 222 | 19 | 4 | 0 |
| `std_log` | 6 | OK | 46 | 6 | 0 | 0 |
| `std_lowlevel` | 1 | OK | 28 | 1 | 0 | 0 |
| `std_math` | 17 | OK | 116 | 16 | 1 | 0 |
| `std_mime` | 8 | OK | 67 | 8 | 0 | 0 |
| `std_msgpack` | 3 | OK | 34 | 2 | 1 | 0 |
| `std_net_1` | 25 | OK | 180 | 20 | 5 | 0 |
| `std_net_2` | 25 | OK | 258 | 21 | 4 | 0 |
| `std_net_3` | 15 | OK | 229 | 10 | 5 | 0 |
| `std_object` | 1 | OK | 7 | 1 | 0 | 0 |
| `std_observable` | 8 | OK | 37 | 2 | 6 | 0 |
| `std_os` | 18 | OK | 128 | 18 | 0 | 0 |
| `std_pipe` | 1 | OK | 7 | 1 | 0 | 0 |
| `std_profiler` | 1 | OK | 8 | 1 | 0 | 0 |
| `std_promise` | 5 | OK | 46 | 4 | 1 | 0 |
| `std_protobuf` | 17 | OK | 507 | 1 | 16 | 0 |
| `std_random` | 17 | OK | 121 | 17 | 0 | 0 |
| `std_regex` | 4 | OK | 43 | 4 | 0 | 0 |
| `std_runtime` | 17 | OK | 161 | 17 | 0 | 0 |
| `std_search` | 1 | FAIL |  | 0 | 1 | 0 |
| `std_semver` | 7 | OK | 56 | 7 | 0 | 0 |
| `std_signal` | 2 | OK | 15 | 2 | 0 | 0 |
| `std_sqlite` | 7 | OK | 122 | 6 | 1 | 0 |
| `std_stream_1` | 25 | OK | 779 | 25 | 0 | 0 |
| `std_stream_2` | 10 | OK | 325 | 10 | 0 | 0 |
| `std_subprocess` | 3 | OK | 29 | 3 | 0 | 0 |
| `std_sync_1` | 25 | OK | 448 | 25 | 0 | 0 |
| `std_sync_2` | 25 | OK | 394 | 23 | 2 | 0 |
| `std_sync_3` | 25 | OK | 479 | 22 | 3 | 0 |
| `std_sync_4` | 5 | OK | 71 | 5 | 0 | 0 |
| `std_text` | 8 | OK | 83 | 7 | 1 | 0 |
| `std_thread_1` | 25 | OK | 355 | 16 | 9 | 0 |
| `std_thread_2` | 9 | OK | 168 | 4 | 5 | 0 |
| `std_time` | 8 | OK | 57 | 8 | 0 | 0 |
| `std_types` | 17 | OK | 64 | 17 | 0 | 0 |
| `std_url` | 7 | OK | 38 | 6 | 1 | 0 |
| `std_uuid` | 14 | OK | 65 | 14 | 0 | 0 |
| `std_zlib` | 12 | OK | 167 | 11 | 1 | 0 |

## 8. Files that do not pass or have no outcome

79 files that do not pass and 0 with no outcome, of 485. "Unit" is the program the file
was built in. "Class" is the label given by the scratch triage tool. The signature is
the first line of the runner's failure entry, with addresses and clock times removed.

| File | Unit | Status | Class | Exit | Signature |
|---|---|---|---|---|---|
| `lib/std/tests/ia/autograd_backward.test.tml` | `std_ia_1` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5116:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/autograd_extra.test.tml` | `std_ia_1` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5116:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/nn_linear.test.tml` | `std_ia_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/ia/optim_clip.test.tml` | `std_ia_1` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5098:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/optim_sgd.test.tml` | `std_ia_1` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5100:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/tensor_compare.test.tml` | `std_ia_1` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/ia/train_checkpoint.test.tml` | `std_ia_2` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4962:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/train_dataloader.test.tml` | `std_ia_2` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4962:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/ia/train_dataset.test.tml` | `std_ia_2` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4960:29: error: use of undefined value '@tml_N3std2i |
| `lib/std/tests/io/io_json.test.tml` | `std_io` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/io/io_text_transform.test.tml` | `std_io` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6022:13: error: '%t1362' defined with type 'i64' but |
| `lib/std/tests/iter/iter.test.tml` | `std_iter` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/std/tests/json/json_advanced.test.tml` | `std_json` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/json/json_from_json.test.tml` | `std_json` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/json/json_methods.test.tml` | `std_json` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/json/json_serialize_coverage.test.tml` | `std_json` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/math/bigint.test.tml` | `std_math` | crash | R4. crash: access violation (0xC0000005) |  | [X003] CRASH: |
| `lib/std/tests/msgpack/float_bin_ext.test.tml` | `std_msgpack` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/net/ip_addr.test.tml` | `std_net_1` | compile-error | O. comparison between a value and the unit type |  | lib\std\tests\net\ip_addr.test.tml:70:12: Binary operator 'comparison' requires matching types, found IpAddr and () |
| `lib/std/tests/net/ip_addr_eq_direct.test.tml` | `std_net_1` | compile-error | M. unknown method or field |  | Unknown method: eq |
| `lib/std/tests/net/ip_addr_remaining.test.tml` | `std_net_1` | compile-error | O. comparison between a value and the unit type |  | lib\std\tests\net\ip_addr_remaining.test.tml:16:12: Binary operator 'comparison' requires matching types, found IpAddr a |
| `lib/std/tests/net/ip_fmt_cmp.test.tml` | `std_net_1` | compile-error | M. unknown method or field |  | Unknown method: eq |
| `lib/std/tests/net/ip_v4_traits.test.tml` | `std_net_1` | compile-error | O. comparison between a value and the unit type |  | lib\std\tests\net\ip_v4_traits.test.tml:68:12: Binary operator 'comparison' requires matching types, found Ipv4Addr and  |
| `lib/std/tests/net/ip_v6_traits.test.tml` | `std_net_2` | compile-error | O. comparison between a value and the unit type |  | lib\std\tests\net\ip_v6_traits.test.tml:69:12: Binary operator 'comparison' requires matching types, found Ipv6Addr and  |
| `lib/std/tests/net/net_dns_error.test.tml` | `std_net_2` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/net/net_socket.test.tml` | `std_net_2` | compile-error | O. comparison between a value and the unit type |  | lib\std\tests\net\net_socket.test.tml:401:12: Binary operator 'comparison' requires matching types, found () and U16 |
| `lib/std/tests/net/socket_addr_coverage.test.tml` | `std_net_2` | compile-error | J. other compiler error T056 |  | lib\std\tests\net\socket_addr_coverage.test.tml:41:5: [T056] Type mismatch: expected SocketAddrV4, found () |
| `lib/std/tests/net/tls_alpn.test.tml` | `std_net_3` | crash | R4. crash: access violation (0xC0000005) |  | [X003] CRASH: |
| `lib/std/tests/net/tls_cert_verify.test.tml` | `std_net_3` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/net/tls_cloudflare.test.tml` | `std_net_3` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/net/tls_google.test.tml` | `std_net_3` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/net/tls_verify.test.tml` | `std_net_3` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/observable/behavior_subject.test.tml` | `std_observable` | compile-error | H. borrow checker error |  | use of moved value: 'bs' |
| `lib/std/tests/observable/observable_basic.test.tml` | `std_observable` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/observable/observable_factories.test.tml` | `std_observable` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/observable/operators.test.tml` | `std_observable` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/observable/replay_subject.test.tml` | `std_observable` | compile-error | H. borrow checker error |  | use of moved value: 'rs' |
| `lib/std/tests/observable/subject_basic.test.tml` | `std_observable` | compile-error | H. borrow checker error |  | use of moved value: 'subj' |
| `lib/std/tests/promise/promise_all_settled.test.tml` | `std_promise` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5711:41: error: '%t48' defined with type 'i32' but e |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` | `std_protobuf` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/protobuf/protobuf_codegen.test.tml` | `std_protobuf` | fail | R7. assertion failed | -1 | assertion failed at :14: should have Person struct |
| `lib/std/tests/protobuf/protobuf_defaults.test.tml` | `std_protobuf` | fail | R7. assertion failed | -1 | assertion failed at :21: int32 guarded by != 0 |
| `lib/std/tests/protobuf/protobuf_fields.test.tml` | `std_protobuf` | crash | R3. crash: heap corruption (0xC0000374) | -2 | CRASH: HEAP_CORRUPTION (0xC0000374) |
| `lib/std/tests/protobuf/protobuf_file_io.test.tml` | `std_protobuf` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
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
| `lib/std/tests/search/search.test.tml` | `std_search` | compile-error | D3. undefined value, other |  | @tml_N3std6search4hnsw15TfIdfVectorizer6createE |
| `lib/std/tests/sqlite/value.test.tml` | `std_sqlite` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/sync/once_lock_get.test.tml` | `std_sync_2` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/sync/once_lock_get_or_init.test.tml` | `std_sync_2` | compile-error | J. other compiler error K001 |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5347:9: error: void type only allowed for function r |
| `lib/std/tests/sync/sync_barrier.consolidated.test.tml` | `std_sync_3` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6671:13: error: use of undefined value '@tml_N4core1 |
| `lib/std/tests/sync/sync_channel_try_send.test.tml` | `std_sync_3` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/std/tests/sync/sync_isolation.test.tml` | `std_sync_3` | compile-error | D3. undefined value, other |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6361:13: error: use of undefined value '@tml_N4core1 |
| `lib/std/tests/text/text_search_transform.test.tml` | `std_text` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5998:13: error: '%t771' defined with type 'i64' but  |
| `lib/std/tests/thread/spawn_blocking_basic.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17695:27: error: '%t4882' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_builder.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4940:13: error: '%t11' defined with type 'ptr' but e |
| `lib/std/tests/thread/thread_builder_basic.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4940:13: error: '%t11' defined with type 'ptr' but e |
| `lib/std/tests/thread/thread_builder_spawn_real.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17688:27: error: '%t4888' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_local.test.tml` | `std_thread_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/std/tests/thread/thread_local_mut.test.tml` | `std_thread_1` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/thread/thread_park.test.tml` | `std_thread_1` | timeout | R2. timeout, 100 ms per-test limit | 99 | [X003] FATAL [test] TIMEOUT: test exceeded 100ms limit — killed |
| `lib/std/tests/thread/thread_park_preunpark.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18277:27: error: '%t5133' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_park_unpark.test.tml` | `std_thread_1` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18293:27: error: '%t5138' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_spawn_basic.test.tml` | `std_thread_2` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17688:27: error: '%t4888' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_spawn_compute.test.tml` | `std_thread_2` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17728:27: error: '%t4904' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_spawn_compute_real.test.tml` | `std_thread_2` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17669:27: error: '%t4875' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_spawn_i64.test.tml` | `std_thread_2` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17581:27: error: '%t4829' defined with type 'i64' bu |
| `lib/std/tests/thread/thread_spawn_joinhandle.test.tml` | `std_thread_2` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17740:27: error: '%t4908' defined with type 'i64' bu |
| `lib/std/tests/url/url_query.test.tml` | `std_url` | crash | R5. crash with invalid-free reports |  | [X003] CRASH: WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |
| `lib/std/tests/zlib/zlib_deflate.test.tml` | `std_zlib` | compile-error | J. other compiler error X002 |  | [X002] Codegen timed out after 60s |

## 9. Members of every program

Every planned file, by program and folder. A name is written without its `.test.tml`
ending; a file with another ending is written in full. A file not listed in the section
before this one passed.

- `std_ia_1` (25):
  - `lib/std/tests/ia/`: autograd_backward, autograd_extra, nn_activation, nn_activation_extra, nn_dropout, nn_embedding, nn_linear, nn_loss, nn_loss_extra, nn_norm, optim_clip, optim_scheduler, optim_sgd, tensor_broadcast, tensor_compare, tensor_creation, tensor_creation_extra, tensor_index, tensor_matmul, tensor_ops, tensor_ops_extra, tensor_reduce, tensor_reduce_extra, tensor_reshape, tensor_reshape_extra
- `std_ia_2` (4):
  - `lib/std/tests/ia/`: tensor_shape, train_checkpoint, train_dataloader, train_dataset
- `std_inspector` (2):
  - `lib/std/tests/inspector/`: basic, handshake
- `std_intern` (1):
  - `lib/std/tests/intern/`: basic
- `std_io` (5):
  - `lib/std/tests/io/`: io_file_net, io_json, io_text, io_text_advanced, io_text_transform
- `std_iter` (1):
  - `lib/std/tests/iter/`: iter
- `std_json` (23):
  - `lib/std/tests/json/`: arena_parse, json, json_advanced, json_array_methods, json_borrowed_handle, json_casts, json_deserialize_nested, json_deserialize_point, json_for_each_key, json_from_json, json_get_or, json_methods, json_navigation, json_object_methods, json_parse_errors, json_pretty_arr, json_serialize, json_serialize_coverage, json_serialize_hashmap, json_serialize_impls, json_serialize_list, json_types, json_types_coverage
- `std_log` (6):
  - `lib/std/tests/log/`: log, log_convenience, log_filter, log_format, log_levels, log_msg
- `std_lowlevel` (1):
  - `lib/std/tests/lowlevel/`: lowlevel
- `std_math` (17):
  - `lib/std/tests/math/`: advanced, bigint, complex, constants, constants_full, copysign, f32_advanced, f32_basic, functions, math, math_hyper, math_log2_f32, math_trig, math_trig_f32, mul_add, pow, trig
- `std_mime` (8):
  - `lib/std/tests/mime/`: mime, mime_constants, mime_extension, mime_format, mime_methods, mime_parse, mime_parse_errors, mime_predicates
- `std_msgpack` (3):
  - `lib/std/tests/msgpack/`: float_bin_ext, reader, writer
- `std_net_1` (25):
  - `lib/std/tests/net/`: async_tcp_loopback, async_udp_loopback, buffer_view, buffer_view_coverage, buffer_view_from_slice, dns_ipv6, dns_realworld, eventloop_coverage, ip, ip_addr, ip_addr_eq, ip_addr_eq_direct, ip_addr_fmt, ip_addr_remaining, ip_display_debug, ip_display_probe, ip_eq_fmt, ip_fmt_cmp, ip_v4, ip_v4_bits, ip_v4_classify, ip_v4_fmt, ip_v4_remaining, ip_v4_traits, ip_v6
- `std_net_2` (25):
  - `lib/std/tests/net/`: ip_v6_fmt, ip_v6_traits, net_dns_error, net_error, net_socket, net_tls, parser_dispatch_probe, parser_ipv4, parser_ipv6, parser_remaining_coverage, parser_socket, parser_socket_addr, parser_socket_addr_coverage, parser_v6_socket, socket_addr_coverage, socket_addr_parse, socket_addr_v6, socket_display, socket_eq_hash_extra, socket_fmt_probe, socket_remaining_coverage, socket_v6, socket_v6_display, sys_socket_options, tcp
- `std_net_3` (15):
  - `lib/std/tests/net/`: tcp_echo, tcp_nonblock, tcp_timeout, tcp_write_all, tls_alpn, tls_cert_verify, tls_cloudflare, tls_google, tls_verify, tls_version_str, udp, udp_echo, udp_raw_and_clear_timeout, udp_timeout, udp_timeout_coverage
- `std_object` (1):
  - `lib/std/tests/object/`: object_basic
- `std_observable` (8):
  - `lib/std/tests/observable/`: behavior_subject, merge, noop_error_coverage, observable_basic, observable_factories, operators, replay_subject, subject_basic
- `std_os` (18):
  - `lib/std/tests/os/`: args_iterator, args_parser, compile_macros, env_vars, integ_env_process, os, os_advanced, os_args, os_basic, os_coverage, os_cwd, os_env_test, os_priority, os_system, pipe, process_exec, signal, subprocess_kill
- `std_pipe` (1):
  - `lib/std/tests/pipe/`: pipe_basic
- `std_profiler` (1):
  - `lib/std/tests/profiler/`: profiler_basic
- `std_promise` (5):
  - `lib/std/tests/promise/`: promise_all_settled, promise_basic, promise_combinators, promise_map_only, promise_then
- `std_protobuf` (17):
  - `lib/std/tests/protobuf/`: protobuf_basic, protobuf_codegen, protobuf_defaults, protobuf_errors, protobuf_fields, protobuf_file_io, protobuf_float, protobuf_interop, protobuf_map, protobuf_messages, protobuf_oneof, protobuf_packed, protobuf_proto_parser, protobuf_scalars, protobuf_sint, protobuf_spec_examples, protobuf_well_known
- `std_random` (17):
  - `lib/std/tests/random/`: basic, choose, choose_str_i32, convenience, distribution_behavior, distributions, integ_random_collections, random_behavior, random_f64_and_generic, random_float, random_generic, random_generic_fn, random_thread, rng, rng_extra, shuffle, thread_rng
- `std_regex` (4):
  - `lib/std/tests/regex/`: regex_advanced, regex_basic, regex_captures, regex_invalid
- `std_runtime` (17):
  - `lib/std/tests/runtime/`: bench_scaling_1w, bench_scaling_2w, bench_scaling_4w, bench_spawn_throughput, bench_task_switch, channel_basic, executor_basic, executor_raw, multi_exec_basic, multi_exec_counter, multi_exec_defaults, multi_exec_shutdown, timer_basic, timer_coverage, timer_new_only, yield_basic, yield_coverage
- `std_search` (1):
  - `lib/std/tests/search/`: search
- `std_semver` (7):
  - `lib/std/tests/semver/`: semver_basic, semver_bump, semver_compare, semver_format, semver_parse, semver_prerelease, semver_req
- `std_signal` (2):
  - `lib/std/tests/signal/`: signal_basic, signal_constants
- `std_sqlite` (7):
  - `lib/std/tests/sqlite/`: bind, database, exec, row, statement, transaction, value
- `std_stream_1` (25):
  - `lib/std/tests/stream/`: async_buffered, async_io, backpressure, buffered, copy, duplex, duplex_aborted_unshift, duplex_coverage, duplex_half_open, duplex_pipe, duplex_pipe_unpipe, duplex_write_bytes, duplex_write_bytes_fix, passthrough, passthrough_coverage, passthrough_pipe, passthrough_pipe_unpipe, passthrough_readable, passthrough_unshift, pipe, pipeline, pipeline_coverage, readable, readable_basic, readable_coverage
- `std_stream_2` (10):
  - `lib/std/tests/stream/`: readable_stream, seek, transform, transform_coverage, transform_pipe, transform_pipe_unpipe, transform_unshift, writable, writable_emit, writable_stream
- `std_subprocess` (3):
  - `lib/std/tests/subprocess/`: subprocess, subprocess_basic, subprocess_output
- `std_sync_1` (25):
  - `lib/std/tests/sync/`: arc, arc_extra, arc_make_mut, arc_methods, arc_ptr_eq, arc_weak, arc_weak_upgrade, async_semaphore, atomic, atomic_bool, atomic_coverage, atomic_coverage2, atomic_fetch_update, atomic_i32, atomic_i64, atomic_isize, atomic_ptr, atomic_stress, atomic_u32, atomic_u64, atomic_usize, atomic_usize_isize, condvar, condvar_basic, condvar_drop
- `std_sync_2` (25):
  - `lib/std/tests/sync/`: condvar_wait, condvar_wait_timeout, lockfree, lockfree_queue, lockfree_stack, lockfree_stack_peek, mpsc, mpsc_channel, mpsc_channel_creation, mpsc_errors, mpsc_extra, mpsc_recv_timeout, mpsc_repro_mutex_ptr, mpsc_sender_try_send, mpsc_try_send, mpsc_try_send_real, mutex, mutex_drop_debug, mutex_guard, mutex_minimal, mutex_simple, once_barrier, once_lock_get, once_lock_get_or_init, once_try_set
- `std_sync_3` (25):
  - `lib/std/tests/sync/`: ordering, ordering_fence, ordering_release, precompiled_symbols, rwlock_basic, rwlock_deref_methods, rwlock_guard, semaphore, send_sync, sync_advanced.consolidated, sync_atomic.consolidated, sync_atomic, sync_barrier.consolidated, sync_channel_basic, sync_channel_iter, sync_channel_try_send, sync_collections.consolidated, sync_isolation, sync_mpsc, sync_mutex.consolidated, sync_mutex, sync_once.consolidated, sync_once_get, sync_once_lock, sync_ordering_fence
- `std_sync_4` (5):
  - `lib/std/tests/sync/`: sync_primitives, sync_rwlock.consolidated, test_mutex_deref, test_rwlock_deref, wait_group
- `std_text` (8):
  - `lib/std/tests/text/`: text, text_as_str_ref, text_basic, text_concat_nocopy, text_ops, text_print_fastpath, text_search_transform, text_sso
- `std_thread_1` (25):
  - `lib/std/tests/thread/`: scope_basic, spawn_blocking_basic, thread, thread_accessors, thread_basics, thread_builder, thread_builder_basic, thread_builder_spawn, thread_builder_spawn_real, thread_id_eq, thread_joinhandle, thread_local, thread_local_const, thread_local_extra, thread_local_find, thread_local_mut, thread_local_ops, thread_metadata, thread_minimal, thread_panicking, thread_parallelism, thread_park, thread_park_preunpark, thread_park_timeout_only, thread_park_unpark
- `std_thread_2` (9):
  - `lib/std/tests/thread/`: thread_sleep_duration, thread_spawn_basic, thread_spawn_compute, thread_spawn_compute_real, thread_spawn_i64, thread_spawn_joinhandle, thread_unpark, thread_yield_sleep, threadid_eq
- `std_time` (8):
  - `lib/std/tests/time/`: datetime, datetime_format, datetime_parse, instant, instant_checked, minimal, systemtime, time_sleep
- `std_types` (17):
  - `lib/std/tests/types/`: closure, exception, exception_format, exception_io, exception_more, exception_ops, exception_timeout, interfaces, interfaces_extended, maybe_combinators, object, outcome_combinators, traits, types_coverage, types_ok_or_else, types_outcome_free, types_unwrap
- `std_url` (7):
  - `lib/std/tests/url/`: url_builder, url_format, url_getters, url_join, url_methods, url_parse, url_query
- `std_uuid` (14):
  - `lib/std/tests/uuid/`: uuid_basic, uuid_behaviors, uuid_convert, uuid_generate, uuid_namespaces, uuid_parse, uuid_partial_cmp, uuid_v1, uuid_v2, uuid_v3, uuid_v5, uuid_v6, uuid_v7, uuid_v8
- `std_zlib` (12):
  - `lib/std/tests/zlib/`: zlib_brotli, zlib_crc32, zlib_deflate, zlib_error, zlib_gzip, zlib_options, zlib_options_builders, zlib_stream, zlib_stream_coverage, zlib_stream_drop, zlib_zstd, zstd_coverage

## 10. Against the second full run (not a matched comparison)

The caveat of part A holds (its section 9): the second full run of the same day
(`.sandbox/full_run_2.log`, 12:55 to 14:13) was made on sources older than v0.3.94 and
under another load. It says where to look and is not a "before" for anything.

Of the 485 files, 80 did not pass there: 38 did not compile and 42 failed when run.
482 have the same status in both runs.

Passed there, does not pass here (1): `lib/std/tests/sync/once_lock_get.test.tml`,
stopped by the 10-second limit.

Did not pass there, pass here (2):

| File | Then |
|---|---|
| `lib/std/tests/net/tcp_echo.test.tml` | did not compile (code generation timed out after 60 s) |
| `lib/std/tests/zlib/zlib_stream_coverage.test.tml` | timeout, 10 s limit |

Do not pass in both, with another status (8):

| File | Then | Now |
|---|---|---|
| `lib/std/tests/ia/nn_linear.test.tml` | heap corruption | timeout, 10 s limit |
| `lib/std/tests/iter/iter.test.tml` | timeout, 10 s limit | crash 0xC0000409 |
| `lib/std/tests/json/json_from_json.test.tml` | access violation | timeout, 10 s limit |
| `lib/std/tests/json/json_serialize_coverage.test.tml` | access violation | heap corruption |
| `lib/std/tests/math/bigint.test.tml` | timeout, 10 s limit | access violation |
| `lib/std/tests/protobuf/protobuf_basic.test.tml` | heap corruption | timeout, 10 s limit |
| `lib/std/tests/protobuf/protobuf_fields.test.tml` | timeout, 10 s limit | heap corruption |
| `lib/std/tests/thread/thread_local_mut.test.tml` | crash 0xC00000FF | timeout, 100 ms limit |

Of the 38 files that did not compile there, 37 do not compile here, each with the class of
message it had; the other, `tcp_echo`, compiles and passes. The second file whose code
generation timed out there, `zlib_deflate`, times out the same way here. No file that
passed there fails to compile here. Of the 42 that failed when run there, 41 do not pass
here, eight of them in another class, and one passes.

11 files changed status or class in any way. In part C the same count is 22 of 397.

## 11. Predictions against the result

Voice B's predictions for this run are part 11 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`, appended at 19:24:07, before the
run was started in the same second by the same script.

| Prediction | Outcome |
|---|---|
| 72. The first line says 485 tests in 44 suites; the 44 planned programs and no other, except one-file programs of a program that does not build as a whole | held: 44 of 44, and no other program |
| 73. Between 68 and 90 files do not pass; central guess 78 | held: 79 |
| 74. At least 462 files keep the status of the second full run; central guess 471 | held: 482 |
| 75. At least 33 of the 38 files that did not compile there do not compile here; one chance in three that one of the two "Codegen timed out" files compiles | held: 37; one of the two compiles (`tcp_echo`) |
| 76. Between 0 and 2 files that passed there do not compile here; central guess none | held: none |
| 77. Of the 42 files that failed when run there, at least 32 do not pass and at least 7 change class or pass | held: 41 do not pass; 8 change class and 1 passes |
| 78. Between 1 and 8 files that passed there time out, crash or fail here; central guess 4 | held at its lower edge: 1 |
| 79. `std/protobuf`: 13 to 17 of its 17 files do not pass. `std/thread`: 11 to 17 of 34. `std/net`: 11 to 19 of 65 | held: 16, 14 and 14 |
| 80. No `Skipped` line, or one with a count of 1 | held: no line |
| 81. Wall clock between 13 and 25 minutes, central guess 18; one chance in twenty that the bound cuts the run | held: 21 min 42 s; the bound was not reached |
| 82. The runner's exit code is not zero; compiler identity and inputs unchanged | held: 1; identical |
| 83. If any file that passed there does not pass here, more than half of those end with heap corruption (two chances in three) | wrong: the one such file ends with a timeout |

Eleven held and one is wrong. What I had wrong: the class (83). In part C all eight newly
failing files ended with heap corruption and I expected the same here; the one file is a
timeout. One sample had set the expectation, the mistake I made with the time in part 9.

The central guesses say more than the intervals. Failing files: 78 guessed, 79 measured.
Files keeping their status: 471 guessed, 482 measured: I expected about fourteen files to
move and three did. Newly failing files: 4 guessed, 1 measured. Time: 18 minutes guessed,
21.7 measured. The run built 107.4 minutes of programs at about five at a time, not six,
and one program of `std/stream` took 13 minutes by itself.

The other voices made no prediction of this run. Their gate predictions are about the
comparison after the repair (outputs 023 of the judge's folder) and stay untested.

## 12. What this run is and is not

- One run of 485 files on v0.3.95: the reference outcome of part D, one sample. 40 of the
  79 failures are timeouts or crashes. Since the second full run three files moved
  between passing and not passing and eight moved from one failing class to another. A
  status of these classes can change with no change of the compiler, which is why the
  gate rule asks for three more runs before a difference counts.
- It attributes nothing to the enum defect. A count of failures does not say which of
  them, if any, comes from it.
- With parts A, B and C, every one of the 2036 eligible files has a
  reference run (350, 804, 397 and 485), and one of them, in part A, has no outcome. The 69 files of `compiler-tml/tests/` are left out
  by the judge's order, and neither the repeat of the six groups named by item 1.8 of the
  task nor the four files of `lib/core/tests` run on their own has been made.
- For the matched run after the repair: the same command, the same files (section 2), the
  same machine. The comparison is file by file against
  `.sandbox/gate_D_v0.3.95_outcomes.tsv`, which sections 8 and 9 reproduce. A file that
  passes here and fails there is run three more times with its whole group before
  anything is concluded.

Artifacts under `.sandbox/`: `gate_D_v0.3.95.log` (raw log), `gate_D_v0.3.95_outcomes.tsv`
(one row per file), `gate_D_v0.3.95_summary.txt`, `gate_D_v0.3.95_tests_cache.json`,
`gate_D_v0.3.95_facts.txt`, `gate_D_v0.3.95_membership.txt`, `gate_D_v0.3.95_hashes.txt`
(the two checks of the inputs), `gate_D_times.txt` (with the command line as run),
`gate_D_pred_hash.txt`, `gate_identity.log`, `gate_prev_D.tsv` (the second full run's
failures among these files), `gate_predict_D.txt`, and the tools `gate_identity.sh`,
`gate_manifest_check.py`, `gate_membership_check.py`, `gate_predict.py`,
`gate_outcomes.py`, `gate_tables.py`, `gate_facts.py`, `gate_run_batch.sh`,
`triage_full_run.py`.
