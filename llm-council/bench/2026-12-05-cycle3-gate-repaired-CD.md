# Cycle 3: batches C and D of the test gate on the repaired compiler (v0.3.96)

Council Cycle 3, request 035 of the judge, run by voice B on 2026-12-05. The two commands that
recorded the "before" side of `lib/std` on v0.3.95
(`llm-council/bench/2026-12-05-cycle3-gate-reference-C.md` and `-D.md`) were run once each on
the compiler that carries the enum repair of request 031, and every file is compared with its
reference outcome. Batch C is `lib/std/tests/` from `aio` to `http`; batch D is `ia` to `zlib`.
With batches A and B (`2026-12-05-cycle3-gate-repaired-AB.md`) every eligible file has now been
run once on the repaired compiler. The gate stays open: four files pass in the reference and
not here, and their groups have not been repeated.

The repair is not committed: the compiler is the sources of commit `55f1bd2c` (v0.3.95) plus the
two patched files of reply 031. Scratch files named here are under `.sandbox/` (not in the
repository). Clock times are local. The request was recorded at 22:03:37 with a cap of one hour;
both batches ended inside it.

## 1. Result

| | Batch C | Batch D |
|---|---|---|
| Planned and observed | 397 files in 28 programs | 485 files in 44 programs |
| Passes: reference, repaired | 341, 348 | 406, 404 |
| Passes in the reference, does not pass here | 1 | 3 |
| Does not pass in the reference, passes here | 8 | 1 |
| Does not pass in either, another kind of failure | 3 | 6 |
| Same compile error, 11 lines further down in the generated code | 11 of 13 | 24 of 37 |
| Files with no outcome | 0; reference 0 | 0; reference 0 |
| Wall clock: reference, repaired | 13 min 42 s, 14 min 22 s | 21 min 42 s, 22 min 34 s |
| Exit code of the runner: reference, repaired | 1, 1 | 1, 1 |
| Compiler and inputs before and after | identical (sections 2, 3) | identical |
| Programs ended by the watchdog | none | none |

- **Four regression candidates, in three folders.** Each passes in the reference and has no
  failure line in the two full runs of the day:
  - `lib/std/tests/msgpack/reader.test.tml` and `writer.test.tml`: heap corruption (0xC0000374)
    here. The third file of the same program, `float_bin_ext`, failed with heap corruption in
    every earlier run and is stopped by the 10-second limit here: the three files of the program
    all end differently. This is the one change of the gate that is a memory error where a pass
    was, and it is the candidate to take most seriously.
  - `lib/std/tests/crypto/rsa.test.tml`: stopped by the 10-second limit. The file generates an
    RSA key pair ten times (read in the file, not timed).
  - `lib/std/tests/intern/basic.test.tml`: stopped by the 10-second limit.
  The locked threshold asks for three more runs of each whole group (`msgpack` 3 files,
  `crypto` 25, `intern` 1), in a separate request. Until then none is explained or attributed.
- **Nine files pass that did not in the reference** (eight of `std/http`, one of `std/sync`).
  Each of the eight had passed and failed before on compilers without the repair (section 5).
  Nothing is attributed to the repair.
- **Nine files fail in another way** (section 5). Reported, not interpreted.
- **The 50 compile failures are the same files with the same class** (13 in C, 37 in D). In
  every one whose message names a position in the generated code, 35 files, the position is 11
  lines further down: the 11 comments of the library text measured in request 034.
- `std/db` (33 files) and `std/protobuf` (17 files) end file by file as in the reference.
- The program of finding G-200 (`std_http_5`) ended by itself.
- No program, file or identity drift: the planned programs are the observed ones, every file was
  built in the program of the reference, and compiler, patch and inputs are the same before and
  after each batch.

The four batches together, one run each: 2,036 files; 1,816 pass on the repaired compiler
(1,810 in the reference, runner counts); 5 pass in the reference and not here (`heap_set_fmt`
of batch B, which passed in three repeats of its folder, and the four above); 11 go the other
way; the 94 compile and link failures are the same files.

## 2. Identity of the compiler, before and after each batch

| | `pre-PC`, 22:05:02 | `post-PC`, 22:19:45 | `pre-PD`, 22:19:48 | `post-PD`, 22:42:31 |
|---|---|---|---|---|
| HEAD | `d6fda99e58b2` | `d6fda99e58b2` | `d6fda99e58b2` | `d6fda99e58b2` |
| Version | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` | `tml 0.3.96 (modular)` |
| Against `55f1bd2c` in `compiler`, `lib`, `tools` | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) | 2 files changed, 293 insertions(+) |
| Uncommitted there | 2 files | 2 files | 2 files | 2 files |
| `tml.exe` | `59f396b9c1681dc3` | `59f396b9c1681dc3` | `59f396b9c1681dc3` | `59f396b9c1681dc3` |
| `tml_codegen_x86.dll` | `51140784905a4927` | `51140784905a4927` | `51140784905a4927` | `51140784905a4927` |
| `tml_compiler.dll` | `fa0fc7b35179be36` | `fa0fc7b35179be36` | `fa0fc7b35179be36` | `fa0fc7b35179be36` |
| `tml_mcp.dll` | `03e4a660e82a90ed` | `03e4a660e82a90ed` | `03e4a660e82a90ed` | `03e4a660e82a90ed` |
| `tml_test.dll` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` | `6ff6cf1bc9ff44e7` |
| `tml_tools.dll` | `3387709a4095801d` | `3387709a4095801d` | `3387709a4095801d` | `3387709a4095801d` |

All 4 records equal: yes. HEAD is `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2`. The uncommitted files are `compiler/include/codegen/llvm/llvm_ir_gen.hpp` and `compiler/src/codegen/llvm/decl/enum.cpp`: the patch of reply 031
(`VERSION` 0.3.96 is uncommitted too). Full SHA-256 values of the binaries (first 16 digits above):

- `tml.exe`: `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a`
- `tml_codegen_x86.dll`: `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1`
- `tml_compiler.dll`: `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5`
- `tml_mcp.dll`: `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16`
- `tml_test.dll`: `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce`
- `tml_tools.dll`: `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc`

Repository HEAD and compiler source identity are two things here. HEAD is `d6fda99e`, a commit
of council records; the compiler sources are those of commit `55f1bd2c` (v0.3.95) plus the
uncommitted change of reply 031. That change (`git diff -- compiler`) is 16,563 bytes with
SHA-256 `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea`: the value recorded
with reply 031 at 20:40, read again at 22:05:24 while batch C ran and at 22:42:47 after batch D.
The compiler was not rebuilt and no source was edited between reply 031 and the end of this
request.

## 3. Inputs, commands and timing

| Batch | Files, programs | Inputs equal to the reference manifest: before, after | Start | End | Elapsed | Reference elapsed | Exit code |
|---|---|---|---|---|---|---|---|
| C, `lib/std`, `aio` to `http` | 397, 28 | 397 of 397, 397 of 397 | 22:05:05 | 22:19:27 | 0:14:22 | 0:13:42 | 1 (reference 1) |
| D, `lib/std`, `ia` to `zlib` | 485, 44 | 485 of 485, 485 of 485 | 22:19:50 | 22:42:24 | 0:22:34 | 0:21:42 | 1 (reference 1) |

The exit code 1 is the runner's code when any file does not pass; the reference gave the same.
Digest of the input lines (size and SHA-256 of every file of the batch), equal to the reference
manifest before and after:

- C: `1536cb1d4b7bf62c320b63127d7dcd47444a2fb78b523f12690599d4a91c5a94`
- D: `56ae4dc642b4f73f8119b3d90a2caf6a041c4bacb549a5cf4650c6c208cca146`

| Batch | The runner's own totals, reference | The runner's own totals, repaired |
|---|---|---|
| C | Tests=397, Passed=341, Failed=44, Crashed=12, Compile errors=13, Duration=820660ms | Tests=397, Passed=348, Failed=38, Crashed=11, Compile errors=13, Duration=861245ms |
| D | Tests=485, Passed=406, Failed=66, Crashed=13, Compile errors=37, Duration=1300688ms | Tests=485, Passed=404, Failed=67, Crashed=14, Compile errors=37, Duration=1352639ms |

Commands: the lines of `.sandbox/gate_filters.txt` that the reference used, with only the name of
the log changed. Nothing else used the compiler while they ran:

```
build/debug/bin/tml.exe test --filter=lib/std/tests/aio/ --filter=lib/std/tests/cli/ --filter=lib/std/tests/collections/ --filter=lib/std/tests/console/ --filter=lib/std/tests/crypto/ --filter=lib/std/tests/datetime/ --filter=lib/std/tests/db/ --filter=lib/std/tests/debug/ --filter=lib/std/tests/di/ --filter=lib/std/tests/env/ --filter=lib/std/tests/events/ --filter=lib/std/tests/exception/ --filter=lib/std/tests/ffi/ --filter=lib/std/tests/file/ --filter=lib/std/tests/glob/ --filter=lib/std/tests/hash/ --filter=lib/std/tests/http/ --no-cache --no-fail-fast --no-color > .sandbox/gate_PC_v0.3.96.log 2>&1
build/debug/bin/tml.exe test --filter=lib/std/tests/ia/ --filter=lib/std/tests/inspector/ --filter=lib/std/tests/intern/ --filter=lib/std/tests/io/ --filter=lib/std/tests/iter/ --filter=lib/std/tests/json/ --filter=lib/std/tests/log/ --filter=lib/std/tests/lowlevel/ --filter=lib/std/tests/math/ --filter=lib/std/tests/mime/ --filter=lib/std/tests/msgpack/ --filter=lib/std/tests/net/ --filter=lib/std/tests/object/ --filter=lib/std/tests/observable/ --filter=lib/std/tests/os/ --filter=lib/std/tests/pipe/ --filter=lib/std/tests/profiler/ --filter=lib/std/tests/promise/ --filter=lib/std/tests/protobuf/ --filter=lib/std/tests/random/ --filter=lib/std/tests/regex/ --filter=lib/std/tests/runtime/ --filter=lib/std/tests/search/ --filter=lib/std/tests/semver/ --filter=lib/std/tests/signal/ --filter=lib/std/tests/sqlite/ --filter=lib/std/tests/stream/ --filter=lib/std/tests/subprocess/ --filter=lib/std/tests/sync/ --filter=lib/std/tests/text/ --filter=lib/std/tests/thread/ --filter=lib/std/tests/time/ --filter=lib/std/tests/types/ --filter=lib/std/tests/url/ --filter=lib/std/tests/uuid/ --filter=lib/std/tests/zlib/ --no-cache --no-fail-fast --no-color > .sandbox/gate_PD_v0.3.96.log 2>&1
```

| Batch | Raw log | Bytes, lines | SHA-256 | Result cache copy, SHA-256 |
|---|---|---|---|---|
| C | `.sandbox/gate_PC_v0.3.96.log` | 52212, 633 | `0cbb16dc657abd5635f9d00ea1388d4a173524378eeeff2e2e9424eb39ec3141` | `dd922f06c98cbd6ae1bd6feb66c402922440e57f4359436bb82bba2f8e4fa2bb` |
| D | `.sandbox/gate_PD_v0.3.96.log` | 133865, 1544 | `40a5bd0a360a53af7dcc7784d80efca118bf233d582af381ed19e2e550a028b5` | `30762cb12246c12368ea4522c148902bc2f29016c1da47396b8c6af26cdf3bb4` |

## 4. Planned against observed programs

Batch C:

```
planned programs: 28; files: 397
planned programs with a build line: 28
planned programs without a build line: []
other program names in the log: 0 []
result cache: file count equal to the plan in 28 programs; different: []; no entry: []
failure entries: 49 files, outside the planned list: []
coordinator line: running (397, 28)
    reference: coordinator line: running (397, 28)
planned programs with a Building line: 28 of 28; missing: []
    reference: planned programs with a Building line: 28 of 28; missing: []
groups rebuilt file by file after a link failure: {}
    reference: groups rebuilt file by file after a link failure: {}
program results: OK 28, FAIL 0 (planned); one-file programs: OK 0, FAIL 0
    reference: program results: OK 28, FAIL 0 (planned); one-file programs: OK 0, FAIL 0
sum of program build times: 87.3 min
    reference: sum of program build times: 83.3 min
```

Batch D:

```
planned programs: 44; files: 485
planned programs with a build line: 44
planned programs without a build line: []
other program names in the log: 0 []
result cache: file count equal to the plan in 44 programs; different: []; no entry: []
failure entries: 80 files, outside the planned list: []
coordinator line: running (485, 44)
    reference: coordinator line: running (485, 44)
planned programs with a Building line: 44 of 44; missing: []
    reference: planned programs with a Building line: 44 of 44; missing: []
groups rebuilt file by file after a link failure: {}
    reference: groups rebuilt file by file after a link failure: {}
program results: OK 43, FAIL 1 (planned); one-file programs: OK 0, FAIL 0
    reference: program results: OK 43, FAIL 1 (planned); one-file programs: OK 0, FAIL 0
sum of program build times: 113.6 min
    reference: sum of program build times: 107.4 min
```

## 5. Outcome against the reference, file by file

### Batch C

| Status | Reference, v0.3.95 | Repaired, v0.3.96 |
|---|---|---|
| pass | 341 | 348 |
| compile-error | 13 | 13 |
| crash | 38 | 29 |
| timeout | 4 | 6 |
| fail | 1 | 1 |
| all files | 397 | 397 |

| Comparison, file by file | Files |
|---|---|
| same status and class | 385 |
| outcome not named by the batch on one side (a count only) | 0 |
| passes in the reference, does not pass on the repaired compiler | 1 |
| does not pass in the reference, passes on the repaired compiler | 8 |
| does not pass in either, with another status or class | 3 |
| does not pass in either, same class, another failure text | 0 |
| does not pass in either, same class and message, at another line of the generated code | 11 |
| planned program differs | 0 |
| no outcome, file named: reference, repaired | 0, 0 |

| File | Group | Program | Reference | Repaired |
|---|---|---|---|---|
| `lib/std/tests/crypto/rsa.test.tml` | std/crypto | std_crypto | pass | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/http/incoming_convenience.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/incoming_coverage.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/incoming_headers.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/incoming_more.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/incoming_parse.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/router_mixed.test.tml` | std/http | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/router_params.test.tml` | std/http | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/security_minimal.test.tml` | std/http | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass |
| `lib/std/tests/http/multipart_coverage.test.tml` | std/http | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/http/security_coverage.test.tml` | std/http | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | crash: R4. crash: access violation (0xC0000005) |
| `lib/std/tests/http/security_headers.test.tml` | std/http | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | crash: R4. crash: access violation (0xC0000005) |

Same class and message, at another line of the generated code:

| File | Class | Message on the repaired compiler | Line moved by |
|---|---|---|---|
| `lib/std/tests/aio/async_file.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:23457:27: error: '%t7604' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/db/db_orm_relations_integration.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5192:26: error: '%this' defined with type 'ptr' but expected '%struct.Re | +11 |
| `lib/std/tests/db/db_orm_relations_phase4.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4973:26: error: '%this' defined with type 'ptr' but expected '%struct.Re | +11 |
| `lib/std/tests/http/h2_build_response.test.tml` | compile-error: J. other compiler error K001 | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:15850:21: error: integer constant must have integer type | +11 |
| `lib/std/tests/http/h2_connection_streams.test.tml` | compile-error: J. other compiler error K001 | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13672:21: error: integer constant must have integer type | +11 |
| `lib/std/tests/http/h2_flow_control.test.tml` | compile-error: J. other compiler error K001 | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:13046:21: error: integer constant must have integer type | +11 |
| `lib/std/tests/http/h2_hpack_headers.test.tml` | compile-error: J. other compiler error K001 | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:11953:21: error: integer constant must have integer type | +11 |
| `lib/std/tests/http/response_accessors.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4954:52: error: '%t33' defined with type 'i32' but expected 'ptr' | +11 |
| `lib/std/tests/http/response_coverage.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4943:22: error: '%t78' defined with type 'i32' but expected '%struct.Sta | +11 |
| `lib/std/tests/http/response_text.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4972:52: error: '%t31' defined with type 'i32' but expected 'ptr' | +11 |
| `lib/std/tests/http/ws_upgrade_coverage.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18250:20: error: use of undefined value '@tml_N3std6crypto6Digest7destro | +11 |

| Group | Files | Not passing: reference | Not passing: repaired | Pass to not pass | Not pass to pass | Other class |
|---|---|---|---|---|---|---|
| std/aio | 8 | 1 | 1 | 0 | 0 | 0 |
| std/cli | 6 | 5 | 5 | 0 | 0 | 0 |
| std/crypto | 25 | 1 | 2 | 1 | 0 | 0 |
| std/db | 33 | 10 | 10 | 0 | 0 | 0 |
| std/exception | 5 | 2 | 2 | 0 | 0 | 0 |
| std/file | 16 | 3 | 3 | 0 | 0 | 0 |
| std/hash | 4 | 1 | 1 | 0 | 0 | 0 |
| std/http | 161 | 33 | 25 | 0 | 8 | 3 |

Groups not listed pass in full on both sides.

Reading of batch C, with what earlier runs of the day say about the files that changed (the two
full runs, the reference, and the second pass of six groups on the reference binaries, which
covers `std/db` and `std/http` and not `std/crypto`):

- **One regression candidate.** `lib/std/tests/crypto/rsa.test.tml` (program `std_crypto`, 25
  files) passes in the reference and has no failure line in either full run; here it is stopped
  by the 10-second limit. The other 24 files of the folder end as in the reference. By the locked
  threshold its whole group, `lib/std/tests/crypto/`, is to be run three more times in a later
  request. Not explained and not attributed.
- **Eight files of `std/http` pass that crash with heap corruption in the reference.** Five are
  in program `std_http_4` (`incoming_convenience`, `incoming_coverage`, `incoming_headers`,
  `incoming_more`, `incoming_parse`): they crash in the reference and in the second pass, four of
  them failed in the first full run, and none has a failure line in the second full run. Three
  are in `std_http_5` (`router_mixed`, `router_params`, `security_minimal`): they pass in the
  second pass on the reference binaries as well. Each of the eight has passed and failed on
  compilers without the repair. Nothing is attributed to the repair.
- **Three files of `std/http` fail in another way.** `multipart_coverage` passes in none of the
  four earlier runs (heap corruption in the reference and in the second pass) and is stopped by
  the 10-second limit here. `security_coverage` and `security_headers`: heap corruption in the
  reference, access violation here, and the same change in the second pass on the reference
  binaries.
- **`std/db`**: every one of its 33 files ends as in the reference (10 do not pass on both
  sides).
- **The 13 compile errors** are the same files with the same class. In 11 the same message is
  11 lines further down in the generated code, the 11 comments of the library text measured in
  request 034; in the other two the text is identical.
- The program of finding G-200 (`std_http_5`) ended by itself.

### Batch D

| Status | Reference, v0.3.95 | Repaired, v0.3.96 |
|---|---|---|
| pass | 406 | 404 |
| compile-error | 37 | 37 |
| crash | 27 | 29 |
| timeout | 13 | 13 |
| fail | 2 | 2 |
| all files | 485 | 485 |

| Comparison, file by file | Files |
|---|---|
| same status and class | 475 |
| outcome not named by the batch on one side (a count only) | 0 |
| passes in the reference, does not pass on the repaired compiler | 3 |
| does not pass in the reference, passes on the repaired compiler | 1 |
| does not pass in either, with another status or class | 6 |
| does not pass in either, same class, another failure text | 1 |
| does not pass in either, same class and message, at another line of the generated code | 24 |
| planned program differs | 0 |
| no outcome, file named: reference, repaired | 0, 0 |

| File | Group | Program | Reference | Repaired |
|---|---|---|---|---|
| `lib/std/tests/intern/basic.test.tml` | std/intern | std_intern | pass | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/msgpack/reader.test.tml` | std/msgpack | std_msgpack | pass | crash: R3. crash: heap corruption (0xC0000374) |
| `lib/std/tests/msgpack/writer.test.tml` | std/msgpack | std_msgpack | pass | crash: R3. crash: heap corruption (0xC0000374) |
| `lib/std/tests/sync/once_lock_get.test.tml` | std/sync | std_sync_2 | timeout: R1. timeout, 10 s limit | pass |
| `lib/std/tests/ia/nn_linear.test.tml` | std/ia | std_ia_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) |
| `lib/std/tests/iter/iter.test.tml` | std/iter | std_iter | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/json/json_from_json.test.tml` | std/json | std_json | timeout: R1. timeout, 10 s limit | crash: R4. crash: access violation (0xC0000005) |
| `lib/std/tests/msgpack/float_bin_ext.test.tml` | std/msgpack | std_msgpack | crash: R3. crash: heap corruption (0xC0000374) | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/sqlite/value.test.tml` | std/sqlite | std_sqlite | crash: R4. crash: access violation (0xC0000005) | timeout: R1. timeout, 10 s limit |
| `lib/std/tests/thread/thread_local_mut.test.tml` | std/thread | std_thread_1 | timeout: R2. timeout, 100 ms per-test limit | crash: R6. crash: exit code 0xC0000409 |

Same class, another failure text:

| File | Class | Reference | Repaired |
|---|---|---|---|
| `lib/std/tests/protobuf/protobuf_packed.test.tml` | crash: R3. crash: heap corruption (0xC0000374) | CRASH: HEAP_CORRUPTION (0xC0000374) | [X003] WARN [memory] INVALID FREE: <addr> (not tracked — double free or foreign alloc) test=unknown |

Same class and message, at another line of the generated code:

| File | Class | Message on the repaired compiler | Line moved by |
|---|---|---|---|
| `lib/std/tests/ia/autograd_backward.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5127:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/autograd_extra.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5127:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/optim_clip.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5109:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/optim_sgd.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5111:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/train_checkpoint.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4973:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/train_dataloader.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4973:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/ia/train_dataset.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4971:29: error: use of undefined value '@tml_N3std2ia6tensor6Layout9dupl | +11 |
| `lib/std/tests/io/io_text_transform.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6033:13: error: '%t1362' defined with type 'i64' but expected 'ptr' | +11 |
| `lib/std/tests/promise/promise_all_settled.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5722:41: error: '%t48' defined with type 'i32' but expected '%struct.Lis | +11 |
| `lib/std/tests/sync/once_lock_get_or_init.test.tml` | compile-error: J. other compiler error K001 | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5358:9: error: void type only allowed for function results | +11 |
| `lib/std/tests/sync/sync_barrier.consolidated.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6682:13: error: use of undefined value '@tml_N4core17IsoDualMutexInner4d | +11 |
| `lib/std/tests/sync/sync_isolation.test.tml` | compile-error: D3. undefined value, other | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6372:13: error: use of undefined value '@tml_N4core14DualMutexInner4drop | +11 |
| `lib/std/tests/text/text_search_transform.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:6009:13: error: '%t771' defined with type 'i64' but expected 'ptr' | +11 |
| `lib/std/tests/thread/spawn_blocking_basic.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17706:27: error: '%t4882' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_builder.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4951:13: error: '%t11' defined with type 'ptr' but expected 'i32' | +11 |
| `lib/std/tests/thread/thread_builder_basic.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4951:13: error: '%t11' defined with type 'ptr' but expected 'i32' | +11 |
| `lib/std/tests/thread/thread_builder_spawn_real.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17699:27: error: '%t4888' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_park_preunpark.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18288:27: error: '%t5133' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_park_unpark.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:18304:27: error: '%t5138' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_spawn_basic.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17699:27: error: '%t4888' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_spawn_compute.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17739:27: error: '%t4904' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_spawn_compute_real.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17680:27: error: '%t4875' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_spawn_i64.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17592:27: error: '%t4829' defined with type 'i64' but expected '%struct. | +11 |
| `lib/std/tests/thread/thread_spawn_joinhandle.test.tml` | compile-error: B. type mismatch in the IR, not a plain width difference | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:17751:27: error: '%t4908' defined with type 'i64' but expected '%struct. | +11 |

| Group | Files | Not passing: reference | Not passing: repaired | Pass to not pass | Not pass to pass | Other class |
|---|---|---|---|---|---|---|
| std/ia | 29 | 9 | 9 | 0 | 0 | 1 |
| std/intern | 1 | 0 | 1 | 1 | 0 | 0 |
| std/io | 5 | 2 | 2 | 0 | 0 | 0 |
| std/iter | 1 | 1 | 1 | 0 | 0 | 1 |
| std/json | 23 | 4 | 4 | 0 | 0 | 1 |
| std/math | 17 | 1 | 1 | 0 | 0 | 0 |
| std/msgpack | 3 | 1 | 3 | 2 | 0 | 1 |
| std/net | 65 | 14 | 14 | 0 | 0 | 0 |
| std/observable | 8 | 6 | 6 | 0 | 0 | 0 |
| std/promise | 5 | 1 | 1 | 0 | 0 | 0 |
| std/protobuf | 17 | 16 | 16 | 0 | 0 | 0 |
| std/search | 1 | 1 | 1 | 0 | 0 | 0 |
| std/sqlite | 7 | 1 | 1 | 0 | 0 | 1 |
| std/sync | 80 | 5 | 4 | 0 | 1 | 0 |
| std/text | 8 | 1 | 1 | 0 | 0 | 0 |
| std/thread | 34 | 14 | 14 | 0 | 0 | 1 |
| std/url | 7 | 1 | 1 | 0 | 0 | 0 |
| std/zlib | 12 | 1 | 1 | 0 | 0 | 0 |

Groups not listed pass in full on both sides.

Reading of batch D, with what earlier runs of the day say about the files that changed (the two
full runs and the reference; the second pass of six groups covers `std/protobuf` only):

- **Three regression candidates, in two folders.**
  - `lib/std/tests/msgpack/reader.test.tml` and `writer.test.tml` (program `std_msgpack`, the
    three files of the folder) pass in the reference and have no failure line in either full
    run; here both crash with heap corruption (0xC0000374). The third file of the folder,
    `float_bin_ext`, crashes with heap corruption in the reference and in both full runs and is
    stopped by the 10-second limit here. So all three files of this program end differently
    from every earlier run, two of them from passing to a memory error. This is the first
    change of the gate that is not a time limit, and the first in a program where every file
    changed. Neither test file names an enum of the library; they use `MsgPackWriter`,
    `MsgPackReader` and `Buffer`, whose functions return `Maybe` and `Outcome` values. Which
    type lines of this program differ between the two compilers is not measured.
  - `lib/std/tests/intern/basic.test.tml` (program `std_intern`, the one file of the folder)
    passes in the reference and has no failure line in either full run; here it is stopped by
    the 10-second limit.
  By the locked threshold the whole groups `lib/std/tests/msgpack/` and `lib/std/tests/intern/`
  are to be run three more times in a later request. Not explained and not attributed.
- **One file passes that did not in the reference**: `sync/once_lock_get`, stopped by the
  10-second limit in the reference only (no failure line in either full run). Not attributed.
- **Six files fail in another way**: `ia/nn_linear` (10-second limit, now heap corruption; a
  failure line with exit code -2 in both full runs), `iter/iter` (0xC0000409, now the 10-second
  limit), `json/json_from_json` (10-second limit, now access violation with invalid-free
  reports), `msgpack/float_bin_ext` (above), `sqlite/value` (access violation, now the
  10-second limit), `thread/thread_local_mut` (100 ms limit, now 0xC0000409; exit code 99 in
  the first full run and 0xC00000FF in the second). One more keeps its class with another
  text: `protobuf/protobuf_packed` (heap corruption on both sides, with invalid-free reports
  here).
- **`std/protobuf`**: 16 of 17 files do not pass, the same 16 as in the reference.
- **The 37 compile errors** are the same files with the same class. In 24 the same message is
  11 lines further down in the generated code; in the other 13 the text is identical and names
  no position in the generated code.

## 6. Every file that does not pass on either side

Every file of the two batches that is not in this table passes on both compilers.

| Batch | File | Program | Reference, v0.3.95 | Repaired, v0.3.96 | Same |
|---|---|---|---|---|---|
| C | `lib/std/tests/aio/async_file.test.tml` | std_aio | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/cli/cli_basic.test.tml` | std_cli | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| C | `lib/std/tests/cli/cli_defaults.test.tml` | std_cli | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/cli/cli_errors.test.tml` | std_cli | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| C | `lib/std/tests/cli/cli_help.test.tml` | std_cli | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| C | `lib/std/tests/cli/cli_mixed.test.tml` | std_cli | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| C | `lib/std/tests/crypto/crypto_error.test.tml` | std_crypto | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/crypto/rsa.test.tml` | std_crypto | pass | timeout: R1. timeout, 10 s limit | **no** |
| C | `lib/std/tests/db/db_convenience.test.tml` | std_db_1 | fail: R7. assertion failed | fail: R7. assertion failed | yes |
| C | `lib/std/tests/db/db_ddl.test.tml` | std_db_1 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| C | `lib/std/tests/db/db_orm_decorators.test.tml` | std_db_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/db/db_orm_entity.test.tml` | std_db_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/db/db_orm_entity_phase2.test.tml` | std_db_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/db/db_orm_lifecycle.test.tml` | std_db_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/db/db_orm_queryset.test.tml` | std_db_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/db/db_orm_relations_integration.test.tml` | std_db_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/db/db_orm_relations_phase4.test.tml` | std_db_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/db/db_query_groupby.test.tml` | std_db_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/exception/exception.test.tml` | std_exception | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| C | `lib/std/tests/exception/exception_subclass.test.tml` | std_exception | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/file/dir_ops.test.tml` | std_file | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| C | `lib/std/tests/file/file_sync.test.tml` | std_file | crash: R6. crash: exit code 0xC0000409 | crash: R6. crash: exit code 0xC0000409 | yes |
| C | `lib/std/tests/file/pathbuf.test.tml` | std_file | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/hash/hash.test.tml` | std_hash | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/cache_control_basic.test.tml` | std_http_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/http/cache_control_coverage.test.tml` | std_http_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/http/cache_control_immutable.test.tml` | std_http_1 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/http/chunked_coverage.test.tml` | std_http_1 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/cors_coverage.test.tml` | std_http_2 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/h2_build_response.test.tml` | std_http_3 | compile-error: J. other compiler error K001 | compile-error: J. other compiler error K001 | yes |
| C | `lib/std/tests/http/h2_connection_frames.test.tml` | std_http_3 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| C | `lib/std/tests/http/h2_connection_streams.test.tml` | std_http_3 | compile-error: J. other compiler error K001 | compile-error: J. other compiler error K001 | yes |
| C | `lib/std/tests/http/h2_flow_control.test.tml` | std_http_3 | compile-error: J. other compiler error K001 | compile-error: J. other compiler error K001 | yes |
| C | `lib/std/tests/http/h2_frame_decode.test.tml` | std_http_3 | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| C | `lib/std/tests/http/h2_frame_encode.test.tml` | std_http_3 | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| C | `lib/std/tests/http/h2_frame_min.test.tml` | std_http_3 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| C | `lib/std/tests/http/h2_hpack_headers.test.tml` | std_http_3 | compile-error: J. other compiler error K001 | compile-error: J. other compiler error K001 | yes |
| C | `lib/std/tests/http/h2_server_basic.test.tml` | std_http_3 | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| C | `lib/std/tests/http/http_json_response.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/incoming_convenience.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/incoming_coverage.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/incoming_headers.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/incoming_more.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/incoming_parse.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/multipart_coverage.test.tml` | std_http_4 | crash: R3. crash: heap corruption (0xC0000374) | timeout: R1. timeout, 10 s limit | **no** |
| C | `lib/std/tests/http/response_accessors.test.tml` | std_http_5 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/http/response_coverage.test.tml` | std_http_5 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/http/response_parse.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/response_text.test.tml` | std_http_5 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| C | `lib/std/tests/http/router_mixed.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/router_params.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/security_coverage.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | crash: R4. crash: access violation (0xC0000005) | **no** |
| C | `lib/std/tests/http/security_headers.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | crash: R4. crash: access violation (0xC0000005) | **no** |
| C | `lib/std/tests/http/security_minimal.test.tml` | std_http_5 | crash: R3. crash: heap corruption (0xC0000374) | pass | **no** |
| C | `lib/std/tests/http/stream_coverage.test.tml` | std_http_6 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/ws_coverage.test.tml` | std_http_7 | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| C | `lib/std/tests/http/ws_upgrade_coverage.test.tml` | std_http_7 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/autograd_backward.test.tml` | std_ia_1 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/autograd_extra.test.tml` | std_ia_1 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/nn_linear.test.tml` | std_ia_1 | timeout: R1. timeout, 10 s limit | crash: R3. crash: heap corruption (0xC0000374) | **no** |
| D | `lib/std/tests/ia/optim_clip.test.tml` | std_ia_1 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/optim_sgd.test.tml` | std_ia_1 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/tensor_compare.test.tml` | std_ia_1 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/ia/train_checkpoint.test.tml` | std_ia_2 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/train_dataloader.test.tml` | std_ia_2 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/ia/train_dataset.test.tml` | std_ia_2 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/intern/basic.test.tml` | std_intern | pass | timeout: R1. timeout, 10 s limit | **no** |
| D | `lib/std/tests/io/io_json.test.tml` | std_io | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/io/io_text_transform.test.tml` | std_io | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/iter/iter.test.tml` | std_iter | crash: R6. crash: exit code 0xC0000409 | timeout: R1. timeout, 10 s limit | **no** |
| D | `lib/std/tests/json/json_advanced.test.tml` | std_json | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/json/json_from_json.test.tml` | std_json | timeout: R1. timeout, 10 s limit | crash: R4. crash: access violation (0xC0000005) | **no** |
| D | `lib/std/tests/json/json_methods.test.tml` | std_json | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/json/json_serialize_coverage.test.tml` | std_json | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/math/bigint.test.tml` | std_math | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/msgpack/float_bin_ext.test.tml` | std_msgpack | crash: R3. crash: heap corruption (0xC0000374) | timeout: R1. timeout, 10 s limit | **no** |
| D | `lib/std/tests/msgpack/reader.test.tml` | std_msgpack | pass | crash: R3. crash: heap corruption (0xC0000374) | **no** |
| D | `lib/std/tests/msgpack/writer.test.tml` | std_msgpack | pass | crash: R3. crash: heap corruption (0xC0000374) | **no** |
| D | `lib/std/tests/net/ip_addr.test.tml` | std_net_1 | compile-error: O. comparison between a value and the unit type | compile-error: O. comparison between a value and the unit type | yes |
| D | `lib/std/tests/net/ip_addr_eq_direct.test.tml` | std_net_1 | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| D | `lib/std/tests/net/ip_addr_remaining.test.tml` | std_net_1 | compile-error: O. comparison between a value and the unit type | compile-error: O. comparison between a value and the unit type | yes |
| D | `lib/std/tests/net/ip_fmt_cmp.test.tml` | std_net_1 | compile-error: M. unknown method or field | compile-error: M. unknown method or field | yes |
| D | `lib/std/tests/net/ip_v4_traits.test.tml` | std_net_1 | compile-error: O. comparison between a value and the unit type | compile-error: O. comparison between a value and the unit type | yes |
| D | `lib/std/tests/net/ip_v6_traits.test.tml` | std_net_2 | compile-error: O. comparison between a value and the unit type | compile-error: O. comparison between a value and the unit type | yes |
| D | `lib/std/tests/net/net_dns_error.test.tml` | std_net_2 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| D | `lib/std/tests/net/net_socket.test.tml` | std_net_2 | compile-error: O. comparison between a value and the unit type | compile-error: O. comparison between a value and the unit type | yes |
| D | `lib/std/tests/net/socket_addr_coverage.test.tml` | std_net_2 | compile-error: J. other compiler error T056 | compile-error: J. other compiler error T056 | yes |
| D | `lib/std/tests/net/tls_alpn.test.tml` | std_net_3 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/net/tls_cert_verify.test.tml` | std_net_3 | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| D | `lib/std/tests/net/tls_cloudflare.test.tml` | std_net_3 | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| D | `lib/std/tests/net/tls_google.test.tml` | std_net_3 | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| D | `lib/std/tests/net/tls_verify.test.tml` | std_net_3 | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| D | `lib/std/tests/observable/behavior_subject.test.tml` | std_observable | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| D | `lib/std/tests/observable/observable_basic.test.tml` | std_observable | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/observable/observable_factories.test.tml` | std_observable | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| D | `lib/std/tests/observable/operators.test.tml` | std_observable | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/observable/replay_subject.test.tml` | std_observable | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| D | `lib/std/tests/observable/subject_basic.test.tml` | std_observable | compile-error: H. borrow checker error | compile-error: H. borrow checker error | yes |
| D | `lib/std/tests/promise/promise_all_settled.test.tml` | std_promise | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/protobuf/protobuf_basic.test.tml` | std_protobuf | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| D | `lib/std/tests/protobuf/protobuf_codegen.test.tml` | std_protobuf | fail: R7. assertion failed | fail: R7. assertion failed | yes |
| D | `lib/std/tests/protobuf/protobuf_defaults.test.tml` | std_protobuf | fail: R7. assertion failed | fail: R7. assertion failed | yes |
| D | `lib/std/tests/protobuf/protobuf_fields.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_file_io.test.tml` | std_protobuf | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| D | `lib/std/tests/protobuf/protobuf_float.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_interop.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_map.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_messages.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_oneof.test.tml` | std_protobuf | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| D | `lib/std/tests/protobuf/protobuf_packed.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_proto_parser.test.tml` | std_protobuf | crash: R6. crash: exit code 0xC00000FF | crash: R6. crash: exit code 0xC00000FF | yes |
| D | `lib/std/tests/protobuf/protobuf_scalars.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_sint.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_spec_examples.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/protobuf/protobuf_well_known.test.tml` | std_protobuf | crash: R3. crash: heap corruption (0xC0000374) | crash: R3. crash: heap corruption (0xC0000374) | yes |
| D | `lib/std/tests/search/search.test.tml` | std_search | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/sqlite/value.test.tml` | std_sqlite | crash: R4. crash: access violation (0xC0000005) | timeout: R1. timeout, 10 s limit | **no** |
| D | `lib/std/tests/sync/once_lock_get.test.tml` | std_sync_2 | timeout: R1. timeout, 10 s limit | pass | **no** |
| D | `lib/std/tests/sync/once_lock_get_or_init.test.tml` | std_sync_2 | compile-error: J. other compiler error K001 | compile-error: J. other compiler error K001 | yes |
| D | `lib/std/tests/sync/sync_barrier.consolidated.test.tml` | std_sync_3 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/sync/sync_channel_try_send.test.tml` | std_sync_3 | crash: R4. crash: access violation (0xC0000005) | crash: R4. crash: access violation (0xC0000005) | yes |
| D | `lib/std/tests/sync/sync_isolation.test.tml` | std_sync_3 | compile-error: D3. undefined value, other | compile-error: D3. undefined value, other | yes |
| D | `lib/std/tests/text/text_search_transform.test.tml` | std_text | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/spawn_blocking_basic.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_builder.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_builder_basic.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_builder_spawn_real.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_local.test.tml` | std_thread_1 | timeout: R1. timeout, 10 s limit | timeout: R1. timeout, 10 s limit | yes |
| D | `lib/std/tests/thread/thread_local_mut.test.tml` | std_thread_1 | timeout: R2. timeout, 100 ms per-test limit | crash: R6. crash: exit code 0xC0000409 | **no** |
| D | `lib/std/tests/thread/thread_park.test.tml` | std_thread_1 | timeout: R2. timeout, 100 ms per-test limit | timeout: R2. timeout, 100 ms per-test limit | yes |
| D | `lib/std/tests/thread/thread_park_preunpark.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_park_unpark.test.tml` | std_thread_1 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_spawn_basic.test.tml` | std_thread_2 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_spawn_compute.test.tml` | std_thread_2 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_spawn_compute_real.test.tml` | std_thread_2 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_spawn_i64.test.tml` | std_thread_2 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/thread/thread_spawn_joinhandle.test.tml` | std_thread_2 | compile-error: B. type mismatch in the IR, not a plain width difference | compile-error: B. type mismatch in the IR, not a plain width difference | yes |
| D | `lib/std/tests/url/url_query.test.tml` | std_url | crash: R5. crash with invalid-free reports | crash: R5. crash with invalid-free reports | yes |
| D | `lib/std/tests/zlib/zlib_deflate.test.tml` | std_zlib | compile-error: J. other compiler error X002 | compile-error: J. other compiler error X002 | yes |

## 7. The watchdog for a test program that keeps running

Batch C: 0 checks with the log silent for five minutes or more; processes ended: 0.

Batch D: 0 checks with the log silent for five minutes or more; processes ended: 0.

## 8. Predictions against the result

Voice B's predictions are part 15 of `llm-council/bench/2026-12-05-voice-b-predictions.md`,
appended at 22:04:49, before either batch started (22:05:05); the file was 70,997 bytes with
SHA-256 `246cd2d67ed521cd1ca0802e79582c352a064250ca573111c17e49a1a3097471` then.

| # | Prediction | Result |
|---|---|---|
| 117 | C and D: the planned programs are the observed ones, 28 and 44, with the files of the reference | held |
| 118 | C: at least one file goes from passing to not passing (55%); every such file is in `std/db` or `std/http` (80%); at most 6 | one file, inside the bound; **the 80% part is wrong**: it is in `std/crypto` |
| 119 | C: 1 to 8 files go from not passing to passing, all in `std/db` or `std/http`, none among the 13 that do not compile | held, at the edge: 8, all in `std/http` |
| 120 | C: the 13 compile failures are the same with the same class | held |
| 121 | C and D: no file that compiles in the reference fails to compile here (90%) | held |
| 122 | C and D: where a compile message names a position in the generated code after the library text, it is 11 lines further down (75%) | held: 35 of 35 |
| 123 | C: the watchdog ends nothing (60%) | held |
| 124 | D: no file goes from passing to not passing (55%); at most 4; any that does is in a folder with crashes or time-outs in the reference (75%) | **wrong twice**: three files do, inside the bound of 4, and they are in `msgpack` and `intern`, which I had not named (`msgpack` has one failing file in the reference, `intern` none) |
| 125 | D: 0 to 6 files go from not passing to passing, none among the 37 that do not compile | held: 1 |
| 126 | D: the 37 compile failures are the same with the same class; `std/protobuf` has at most 2 passing files of 17 | held: the same 37; 1 passes |
| 127 | D: the watchdog ends nothing (85%) | held |
| 128 | Elapsed: C 12 to 18 minutes, D 19 to 27 | held: 14 min 22 s and 22 min 34 s |
| 129 | Passing: C 335 to 348, D 400 to 412 | held: 348 (at the edge) and 404 |
| 130 | Commit, binaries, patch and inputs identical before and after each batch (95%) | held |
| 131 | Both batches end before the cap of 23:03:37 (80%) | held: 22:42:24 |

Not foreseen: a pass that becomes a memory error. I had written that I expected "no change that
the repair explains in either direction"; two files of `std/msgpack` now crash with heap
corruption after passing in three earlier runs, and I cannot say from this run whether the
repair explains it. I had also placed the noise in `db` and `http` only; `db` did not move at
all, and the changes outside `http` are in `crypto`, `intern`, `msgpack` and `sync`.

The five voices' predictions for the gate are in
`llm-council/active_judge/outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md`, tracked
by git and unmodified. They are not revised; the summaries below are those of the record of
batches A and B.

| Voice | What it said about the gate | After the four batches |
|---|---|---|
| A | No semantic regression in the supported groups from a reservation that only grows; read the per-file table, not the exit code | open: five candidates, one of them repeated without reproducing, four not yet repeated |
| C | Passing files stay passing, enum-sensitive tests may improve, unrelated failures persist; no reproducible regression; a file that passed and now fails falsifies this | open: five such files, reproducibility tested for one only |
| D | No prediction of the outcome | - |
| E | Per-file results identical to the reference, no confirmed flip from pass to fail, flips only in the favourable direction, the four crashing files of `lib/core/tests` as candidates | not identical: 16 flips, 5 of them unfavourable, none confirmed yet; the four files did not flip |
| F | Regressions, if any, concentrate in enum-heavy cases; no broad regression | no broad regression; whether `msgpack` is an enum-heavy case in the sense meant is not examined |

## 9. Deviations and what this run does not show

Deviations from the request and from the reference:

1. **Launcher.** As for batches A and B: `.sandbox/gate_repaired.sh` takes the command line of
   the reference from `.sandbox/gate_filters.txt` and writes under the keys `PC` and `PD` with
   the tag `v0.3.96`, so that no reference artifact is overwritten. The command lines differ
   from the reference in the name of the log only.
2. **Bound.** Each batch ran under `timeout`: C with 1,320 s and D with 1,740 s, chosen so that
   the two fit in the one-hour cap. The reference ran C under 3,048 s and D under 2,452 s. No
   bound was reached: both commands ended by themselves.
3. **Watchdog.** The process of request 033 ran beside each batch (section 7). The reference
   had none.
4. **Prediction time.** Part 15 of the predictions file was appended at 22:04:49, after the
   request was recorded (22:03:37) and before batch C started (22:05:05). Its size and SHA-256
   at that moment are in `.sandbox/c035_pred_hash.txt`.
5. **Work beside the runs.** While the batches ran, voice B read source files and wrote text
   files under `.sandbox/` (the record tools, three scratch programs for hypothesis H3 that were
   neither checked nor built). Nothing else started the compiler.
6. **Earlier runs used as context.** The notes of section 5 quote the two full runs of the day
   and the second pass of six groups. They ran on other compilers or under another load and are
   no "before" for this comparison; they only show which files had changed their result already.

Not shown by this run:

- No group was run again. A file that passes in the reference and not here needs three more
  runs of its whole group, in a separate bounded request.
- The 69 files of `compiler-tml/tests/` are in no batch, on either compiler: that tree is
  frozen. Nothing here is a claim about the full suite.
- The file with no outcome in `test_report` (batch A) is still not named for the repaired side.
- Hypothesis H3 of file 11 and H10 of file 14 (an enum with a payload that comes from another
  module, sized by a site the patch does not touch) are not run. Read in the code while the
  batches ran, not run: the declarations of imported modules are generated before the unit's
  own (`generate.cpp`: `emit_module_pure_tml_functions` before `generate_first_pass`), each
  file in its own order. `ensure_type_defined` writes a type line with a tag and no payload for
  any non-generic enum of a registry module that has no line yet when a struct holding it is
  declared, and `gen_enum_decl` keeps a line that exists. A struct declared before the enum it
  holds, in an imported module, would therefore leave that enum with no room for its payload.
  A scan of the library sources (`.sandbox/h10_scan.py`: 597 files, 68 names of non-generic
  enums, 21 of them with a payload) finds five struct fields of such a type, each after its
  enum in the same file, and none before its enum or in another file. Six scratch files for these
  hypotheses are written (`.sandbox/layout_h3a.tml` to `layout_h3d.tml` and two modules),
  neither checked nor built.
- The regression tests of the task are not in the tree yet.

## 10. Artifacts

Under `.sandbox/`, per batch `X` in `C`, `D`: the raw log `gate_PX_v0.3.96.log`; the times, exit
code and command `gate_PX_times.txt`; the copy of the runner's result cache
`gate_PX_v0.3.96_tests_cache.json`; the outcome of every file `gate_PX_v0.3.96_outcomes.tsv` and
its comparison with the reference `gate_PX_v0.3.96_against_ref.tsv`; the input checks
`gate_PX_inputs_before.txt` and `_after.txt`; the watchdog report `gate_PX_watchdog.txt`; the
identity records `pre-PX` and `post-PX` in `gate_identity.log`; the hash of the uncommitted
change at three moments, `c035_patch_hashes.txt`. The reference side:
`gate_X_v0.3.95_outcomes.tsv`, `gate_X_v0.3.95.log`, `gate_manifest_v0.3.95.tsv`; the second
pass of six groups, `gate_R_v0.3.95_outcomes.tsv`. Tools: `gate_repaired.sh` (runner),
`gate_watchdog.py`, `gate_repaired_inputs.py`, `gate_outcomes.py`, `gate_membership_check.py`,
`gate_repaired_compare.py`, `gate_history.py`, `gate_repaired_record.py` (this record).
