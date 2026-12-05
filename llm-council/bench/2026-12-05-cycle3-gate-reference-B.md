# Cycle 3: reference run of the test gate before the repair, part B (v0.3.95)

Council Cycle 3, request 027 of the judge, run by voice B on 2026-12-05. The second of
four runs that record, file by file, what the test suite does on the compiler as it is
committed, before the enum repair is built. Part B is `lib/core/tests/`. The four parts,
the checks of their lists and the filters are in the record of part A,
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md` (its section 3), and are not
repeated here. Like part A, this run measures no benefit of the repair: it is the
"before" side that the same command will be compared with afterwards.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are
local.

## 1. Result

| | |
|---|---|
| Planned | 804 files in 75 programs, 60 groups |
| Pass | 757 |
| Do not pass | 47: 24 do not compile or link, 16 crash, 7 time out, none fails a check |
| No outcome recorded by the runner | 0 |
| Wall clock | 21 min 31 s (18:25:17 to 18:46:48) |
| Exit code of the runner | 1 |
| Compiler and inputs before and after | identical (section 2) |

- The log names the 75 planned programs and 6 more, each the one-file program of a file
  of `core_reflect`, which does not link as one program. The six link alone.
- The runner's own totals agree with the counts made here from its log: 804 tests, 757
  passed, 35 failed and 12 crashed (47). It prints no `Skipped` line: every file has an
  outcome, and no file is unresolved.
- Against the second full run of the same day, which is not a matched comparison, 799 of
  the 804 files have the same status. Three passed there and time out here; two timed out
  there and pass here (section 10).
- The four files that item 1.8 of the task names do not pass: `option_zip`,
  `option_zip_with2` and `outcome_transpose2` crash, and `option_inspect` times out.
- Parts C and D, the repeat of the six groups named by the task and the four files run on
  their own have not been run.

## 2. Identity of the compiler and of the inputs

Recorded with `.sandbox/gate_identity.sh` at 18:24:21, before the run, and at
18:46:48, after it. The two records are identical, and equal to the four records of
part A.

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

The inputs. The 804 files of part B were hashed again at 18:24:24, before the run, and at
18:46:51, after it (`.sandbox/gate_manifest_check.py`). Both times 804 of 804
have the size and the SHA-256 of the manifest `.sandbox/gate_manifest_v0.3.95.tsv`, and
the digest of the part is
`c553a37a844e99ea5be93389ac8ea2aee1ea8d1af9f91e257c47f564f407dbad`, the value recorded
with part A.

One run of the compiler lies between the two requests and belongs to neither. At
18:19:54, after reply 026 was written and before request 027 was read, one file of the
test library was built on its own (section 12). It ended at 18:20:05, four minutes before
the identity record of 18:24:21.

## 3. Planned and observed programs

Planned, from the runner's own listing made for request 026
(`.sandbox/gate_suites_B.txt`, equal to `.sandbox/gate_programs_B.txt`): 75 programs for
804 files in 60 groups. Observed in the log:

- First line: `Running 804 tests in 75 suites`. The runner compiled them in two batches,
  of 40 and of 35 programs.
- 75 of the 75 planned programs have a build line, none is built twice, and the only
  other program names in the log are the six below. 74 end with `OK` and one with `FAIL`.
- `core_reflect` (6 files) does not link as one program (`LLD linking failed`, exit code
  1). The runner then built its six files one program each, `core_reflect_<file>`, and all
  six link. Five pass and `reflect_field_access` crashes.
- The runner's result cache records a file count for each program
  (`.sandbox/gate_membership_check.py`): it equals the planned count in 74 programs.
  `core_reflect` has no entry of its own; its six one-file programs have one file each.
- The 47 failure entries all name files of the planned list, each in the program the plan
  gives it.
- What the run does not show: the runner prints no line for a file that passes, so the
  members of a program are observed through its name, its file count and its failure
  entries, not file by file. The planned members are in section 9.

## 4. Command and timing

```
build/debug/bin/tml.exe test --filter=lib/core/tests/ --no-cache --no-fail-fast --no-color > .sandbox/gate_B_v0.3.95.log 2>&1
```

This is the command of `.sandbox/gate_filters.txt`. It was started under `timeout 2773`,
which would have stopped it at 19:11:30, so that the hour of the request (to 19:19:47)
could hold. The bound was not reached: the run ended by itself.

- Started 18:25:17, ended 18:46:48: 21 min 31 s. The runner reports 1,290,160 ms. Exit
  code 1.
- Log: 1028 lines, SHA-256
  `dae586602c19c5a9259a4a7e120cd29d9b8c8c13baf346874fe45f5da826d9f4`.
- The runner's result cache was copied right after the run:
  `.sandbox/gate_B_v0.3.95_tests_cache.json`, SHA-256
  `6c9c2f7c1263c98433fc19fc2b4b05f2c4ec76cbc380a30620dc9c810e5d76c3`.
- The library state was captured once, in 49.9 s. The build times of the
  programs add up to 124.2 minutes.

## 5. How a status is derived, and the runner's totals

The rule of part A (its section 5.1), applied by the same script,
`.sandbox/gate_outcomes.py`. A failure entry from the compile or link step is
`compile-error`. One from the run is `crash`, `timeout` or `fail`. `pass` needs an `OK`
build line for the file's program, no failure entry for the file, and a number of such
files in the program equal to the number the runner's result cache gives as passed.

One rule is new, because this request allows no run outside its command. The runner
prints no line for a file that passes and none for a file it records nothing for. When
the cache gives fewer passes for a program than the program has files without a failure
entry, the run does not say which of them has no outcome. Part A named its one such file
with a supplementary run. Here every file of such a program that has no failure entry is
recorded as `unresolved`: it either passed or has no outcome, and none of them is
recorded as a pass.

Totals of the runner against the counts made here: tests 804 and 804; passed 757 and
757; failed 35 plus crashed 12 against 47 that do not pass; no `Skipped` line, and no
file without an outcome here. The runner counts as "failed" the 24 files that do not
compile or link, the 7 timeouts and the 4 access violations, and as "crashed" the other
12 crashes. Its line `Compile errors: 24` equals the 24 files with a compile or link error
here.

Per program, 80 units compared (74 programs and the 6 one-file programs of
`core_reflect`): the pass count made here equals the one in the result cache in all 80.
No file is `unresolved`.

## 6. By group

| Group | Files | Pass | Compile error | Crash | Timeout | Fail | No outcome |
|---|---|---|---|---|---|---|---|
| `core/alloc` | 45 | 45 |  |  |  |  |  |
| `core/any` | 11 | 11 |  |  |  |  |  |
| `core/arena` | 1 | 1 |  |  |  |  |  |
| `core/array` | 23 | 22 |  |  | 1 |  |  |
| `core/ascii` | 4 | 4 |  |  |  |  |  |
| `core/assertions` | 1 | 1 |  |  |  |  |  |
| `core/async_iter` | 2 | 1 | 1 |  |  |  |  |
| `core/bitset` | 5 | 5 |  |  |  |  |  |
| `core/borrow` | 4 | 4 |  |  |  |  |  |
| `core/bstr` | 2 | 2 |  |  |  |  |  |
| `core/cache` | 7 | 4 | 3 |  |  |  |  |
| `core/cell` | 31 | 29 | 1 |  | 1 |  |  |
| `core/char` | 18 | 18 |  |  |  |  |  |
| `core/clone` | 2 | 2 |  |  |  |  |  |
| `core/closure` | 1 | 1 |  |  |  |  |  |
| `core/cmp` | 20 | 20 |  |  |  |  |  |
| `core/convert` | 24 | 24 |  |  |  |  |  |
| `core/coverage` | 5 | 5 |  |  |  |  |  |
| `core/default` | 4 | 4 |  |  |  |  |  |
| `core/derive` | 2 | 2 |  |  |  |  |  |
| `core/drop` | 8 | 8 |  |  |  |  |  |
| `core/encoding` | 27 | 27 |  |  |  |  |  |
| `core/error` | 35 | 35 |  |  |  |  |  |
| `core/ffi` | 2 | 2 |  |  |  |  |  |
| `core/fmt` | 46 | 43 | 3 |  |  |  |  |
| `core/future` | 7 | 6 | 1 |  |  |  |  |
| `core/hash` | 14 | 14 |  |  |  |  |  |
| `core/hint` | 1 | 1 |  |  |  |  |  |
| `core/intrinsics` | 26 | 26 |  |  |  |  |  |
| `core/io` | 3 | 3 |  |  |  |  |  |
| `core/iter` | 56 | 56 |  |  |  |  |  |
| `core/lang` | 10 | 10 |  |  |  |  |  |
| `core/marker` | 2 | 2 |  |  |  |  |  |
| `core/mem` | 12 | 11 |  |  | 1 |  |  |
| `core/net` | 1 | 1 |  |  |  |  |  |
| `core/num` | 54 | 54 |  |  |  |  |  |
| `core/ops` | 47 | 45 |  |  | 2 |  |  |
| `core/option` | 28 | 23 | 1 | 3 | 1 |  |  |
| `core/panic` | 1 |  |  | 1 |  |  |  |
| `core/pin` | 6 | 5 | 1 |  |  |  |  |
| `core/pool` | 13 | 13 |  |  |  |  |  |
| `core/prelude` | 1 | 1 |  |  |  |  |  |
| `core/profiler` | 1 | 1 |  |  |  |  |  |
| `core/ptr` | 32 | 29 | 1 | 2 |  |  |  |
| `core/random` | 3 | 2 | 1 |  |  |  |  |
| `core/range` | 2 | 2 |  |  |  |  |  |
| `core/reflect` | 6 | 5 |  | 1 |  |  |  |
| `core/result` | 20 | 17 | 1 | 2 |  |  |  |
| `core/ringbuf` | 4 | 4 |  |  |  |  |  |
| `core/simd` | 27 | 23 | 2 | 2 |  |  |  |
| `core/slice` | 25 | 21 | 1 | 2 | 1 |  |  |
| `core/soo` | 1 | 1 |  |  |  |  |  |
| `core/str` | 33 | 33 |  |  |  |  |  |
| `core/sync` | 1 | 1 |  |  |  |  |  |
| `core/task` | 9 | 9 |  |  |  |  |  |
| `core/time` | 2 | 1 | 1 |  |  |  |  |
| `core/traits` | 2 | 2 |  |  |  |  |  |
| `core/tuple` | 5 | 4 | 1 |  |  |  |  |
| `core/types` | 13 | 5 | 5 | 3 |  |  |  |
| `core/unicode` | 6 | 6 |  |  |  |  |  |
| Total | 804 | 757 | 24 | 16 | 7 | 0 | 0 |

## 7. Programs

One row per planned program. "Build" is the runner's own line for the program. A group
that does not link is built again one file per program; its row then says so.

| Program | Files | Build | Seconds | Pass | Do not pass | No outcome |
|---|---|---|---|---|---|---|
| `core_alloc_1` | 25 | OK | 228 | 25 | 0 | 0 |
| `core_alloc_2` | 20 | OK | 135 | 20 | 0 | 0 |
| `core_any` | 11 | OK | 83 | 11 | 0 | 0 |
| `core_arena` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_array` | 23 | OK | 182 | 22 | 1 | 0 |
| `core_ascii` | 4 | OK | 83 | 4 | 0 | 0 |
| `core_assertions` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_async_iter` | 2 | OK | 28 | 1 | 1 | 0 |
| `core_bitset` | 5 | OK | 36 | 5 | 0 | 0 |
| `core_borrow` | 4 | OK | 28 | 4 | 0 | 0 |
| `core_bstr` | 2 | OK | 26 | 2 | 0 | 0 |
| `core_cache` | 7 | OK | 46 | 4 | 3 | 0 |
| `core_cell_1` | 25 | OK | 276 | 23 | 2 | 0 |
| `core_cell_2` | 6 | OK | 70 | 6 | 0 | 0 |
| `core_char` | 18 | OK | 248 | 18 | 0 | 0 |
| `core_clone` | 2 | OK | 16 | 2 | 0 | 0 |
| `core_closure` | 1 | OK | 15 | 1 | 0 | 0 |
| `core_cmp` | 20 | OK | 139 | 20 | 0 | 0 |
| `core_convert` | 24 | OK | 172 | 24 | 0 | 0 |
| `core_coverage` | 5 | OK | 52 | 5 | 0 | 0 |
| `core_default` | 4 | OK | 27 | 4 | 0 | 0 |
| `core_derive` | 2 | OK | 16 | 2 | 0 | 0 |
| `core_drop` | 8 | OK | 126 | 8 | 0 | 0 |
| `core_encoding_1` | 25 | OK | 189 | 25 | 0 | 0 |
| `core_encoding_2` | 2 | OK | 18 | 2 | 0 | 0 |
| `core_error_1` | 25 | OK | 344 | 25 | 0 | 0 |
| `core_error_2` | 10 | OK | 151 | 10 | 0 | 0 |
| `core_ffi` | 2 | OK | 15 | 2 | 0 | 0 |
| `core_fmt_1` | 25 | OK | 181 | 25 | 0 | 0 |
| `core_fmt_2` | 21 | OK | 149 | 18 | 3 | 0 |
| `core_future` | 7 | OK | 88 | 6 | 1 | 0 |
| `core_hash` | 14 | OK | 103 | 14 | 0 | 0 |
| `core_hint` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_intrinsics_1` | 25 | OK | 171 | 25 | 0 | 0 |
| `core_intrinsics_2` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_io` | 3 | OK | 43 | 3 | 0 | 0 |
| `core_iter_1` | 25 | OK | 262 | 25 | 0 | 0 |
| `core_iter_2` | 25 | OK | 299 | 25 | 0 | 0 |
| `core_iter_3` | 6 | OK | 72 | 6 | 0 | 0 |
| `core_lang` | 10 | OK | 87 | 10 | 0 | 0 |
| `core_marker` | 2 | OK | 13 | 2 | 0 | 0 |
| `core_mem` | 12 | OK | 78 | 11 | 1 | 0 |
| `core_net` | 1 | OK | 9 | 1 | 0 | 0 |
| `core_num_1` | 25 | OK | 182 | 25 | 0 | 0 |
| `core_num_2` | 25 | OK | 176 | 25 | 0 | 0 |
| `core_num_3` | 4 | OK | 31 | 4 | 0 | 0 |
| `core_ops_1` | 25 | OK | 195 | 24 | 1 | 0 |
| `core_ops_2` | 22 | OK | 155 | 21 | 1 | 0 |
| `core_option_1` | 25 | OK | 233 | 21 | 4 | 0 |
| `core_option_2` | 3 | OK | 21 | 2 | 1 | 0 |
| `core_panic` | 1 | OK | 7 | 0 | 1 | 0 |
| `core_pin` | 6 | OK | 39 | 5 | 1 | 0 |
| `core_pool` | 13 | OK | 88 | 13 | 0 | 0 |
| `core_prelude` | 1 | OK | 14 | 1 | 0 | 0 |
| `core_profiler` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_ptr_1` | 25 | OK | 343 | 24 | 1 | 0 |
| `core_ptr_2` | 7 | OK | 96 | 5 | 2 | 0 |
| `core_random` | 3 | OK | 21 | 2 | 1 | 0 |
| `core_range` | 2 | OK | 35 | 2 | 0 | 0 |
| `core_reflect` | 6 | FAIL, then one file per program |  | 5 | 1 | 0 |
| `core_result` | 20 | OK | 192 | 17 | 3 | 0 |
| `core_ringbuf` | 4 | OK | 45 | 4 | 0 | 0 |
| `core_simd_1` | 25 | OK | 163 | 21 | 4 | 0 |
| `core_simd_2` | 2 | OK | 11 | 2 | 0 | 0 |
| `core_slice` | 25 | OK | 338 | 21 | 4 | 0 |
| `core_soo` | 1 | OK | 8 | 1 | 0 | 0 |
| `core_str_1` | 25 | OK | 235 | 25 | 0 | 0 |
| `core_str_2` | 8 | OK | 76 | 8 | 0 | 0 |
| `core_sync` | 1 | OK | 7 | 1 | 0 | 0 |
| `core_task` | 9 | OK | 116 | 9 | 0 | 0 |
| `core_time` | 2 | OK | 25 | 1 | 1 | 0 |
| `core_traits` | 2 | OK | 15 | 2 | 0 | 0 |
| `core_tuple` | 5 | OK | 34 | 4 | 1 | 0 |
| `core_types` | 13 | OK | 68 | 5 | 8 | 0 |
| `core_unicode` | 6 | OK | 101 | 6 | 0 | 0 |

## 8. Files that do not pass or have no outcome

47 files that do not pass and 0 with no outcome, of 804. "Unit" is the program the file
was built in. "Class" is the label given by the scratch triage tool. The signature is
the first line of the runner's failure entry, with addresses and clock times removed.

| File | Unit | Status | Class | Exit | Signature |
|---|---|---|---|---|---|
| `lib/core/tests/array/array_try_from_slice_error.test.tml` | `core_array` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/async_iter/basic.test.tml` | `core_async_iter` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4957:34: error: '%t60' defined with type 'i32' but e |
| `lib/core/tests/cache/cache.test.tml` | `core_cache` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5581:13: error: '%t455' defined with type 'i64' but  |
| `lib/core/tests/cache/cache_aligned_box.test.tml` | `core_cache` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4964:13: error: '%t47' defined with type 'i32' but e |
| `lib/core/tests/cache/cache_soavec_set.test.tml` | `core_cache` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5072:13: error: '%t85' defined with type 'i32' but e |
| `lib/core/tests/cell/lazy_cell.test.tml` | `core_cell_1` | compile-error | H. borrow checker error |  | cannot borrow 'cell' as mutable because it is also borrowed as immutable |
| `lib/core/tests/cell/refcell_refmut.test.tml` | `core_cell_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/fmt/fmt_unit_display_debug.test.tml` | `core_fmt_2` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4961:19: error: use of undefined value '@tml_s131731 |
| `lib/core/tests/fmt/fmt_unit_to_string.test.tml` | `core_fmt_2` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4931:17: error: use of undefined value '@tml_s154876 |
| `lib/core/tests/fmt/fmt_unit_type.test.tml` | `core_fmt_2` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4934:18: error: use of undefined value '@tml_s356158 |
| `lib/core/tests/future/future_fuse.test.tml` | `core_future` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4952:13: error: '%t14' defined with type '%struct.Ma |
| `lib/core/tests/mem/mem_swap_replace2.test.tml` | `core_mem` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/ops/ops_arith_assign.test.tml` | `core_ops_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/ops/range.test.tml` | `core_ops_2` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/option/option_inspect.test.tml` | `core_option_1` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/option/option_methods_extra.test.tml` | `core_option_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/core/tests/option/option_unit.test.tml` | `core_option_1` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4935:17: error: use of undefined value '@tml_s639416 |
| `lib/core/tests/option/option_zip.test.tml` | `core_option_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/core/tests/option/option_zip_with2.test.tml` | `core_option_2` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/core/tests/panic/panic_recovery.test.tml` | `core_panic` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/core/tests/pin/pin_extras.test.tml` | `core_pin` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5002:13: error: '%t90' defined with type 'i32' but e |
| `lib/core/tests/ptr/ptr.test.tml` | `core_ptr_1` | compile-error | M. unknown method or field |  | Unknown method: unwrap |
| `lib/core/tests/ptr/ptr_ops_advanced.test.tml` | `core_ptr_2` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/core/tests/ptr/ptr_ops_coverage.test.tml` | `core_ptr_2` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] Process crashed with exit code -1073740791 |
| `lib/core/tests/random/random_primitives.test.tml` | `core_random` | compile-error | M. unknown method or field |  | Unknown method: next_i32 |
| `lib/core/tests/reflect/reflect_field_access.test.tml` | `core_reflect_reflect_field_access` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/core/tests/result/outcome_transpose2.test.tml` | `core_result` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] CRASH: Process crashed with exit code -1073741569 |
| `lib/core/tests/result/outcome_unit.test.tml` | `core_result` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:4934:17: error: use of undefined value '@tml_s620828 |
| `lib/core/tests/result/test_closures_tmp.test.tml` | `core_result` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/core/tests/simd/algorithms.test.tml` | `core_simd_1` | compile-error | J. other compiler error T056 |  | lib\core\tests\simd\algorithms.test.tml:42:5: [T056] Type mismatch: expected Array[F32, I64], found [F64; 4] |
| `lib/core/tests/simd/avx2_gather.test.tml` | `core_simd_1` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/core/tests/simd/i32x4_ops.test.tml` | `core_simd_1` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/core/tests/simd/portable.test.tml` | `core_simd_1` | compile-error | M. unknown method or field |  | lib\core\tests\simd\portable.test.tml:113:15: [T005] Unknown field: lo |
| `lib/core/tests/slice/slice.test.tml` | `core_slice` | compile-error | H. borrow checker error |  | use of moved value: 'slice' |
| `lib/core/tests/slice/slice_binary_search_by_key.test.tml` | `core_slice` | timeout | R1. timeout, 10 s limit |  | [X002] TIMEOUT: test exceeded 10000ms limit — killed |
| `lib/core/tests/slice/slice_split_pred.test.tml` | `core_slice` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/core/tests/slice/slice_splitn.test.tml` | `core_slice` | crash | R4. crash: access violation (0xC0000005) | -2 | CRASH: ACCESS_VIOLATION (0xC0000005) |
| `lib/core/tests/time/time.test.tml` | `core_time` | compile-error | M. unknown method or field |  | Unknown method: eq |
| `lib/core/tests/tuple/unit.test.tml` | `core_tuple` | compile-error | D1. undefined method of the unit type |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5043:18: error: use of undefined value '@tml_s564864 |
| `lib/core/tests/types/maybe_extras.test.tml` | `core_types` | crash | R6. crash: exit code 0xC0000409 | -1073740791 | [X003] CRASH: Process crashed with exit code -1073740791 |
| `lib/core/tests/types/maybe_get_or_insert.test.tml` | `core_types` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:5097:40: error: '%t66' defined with type '{ ptr, ptr |
| `lib/core/tests/types/maybe_replace.test.tml` | `core_types` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/core/tests/types/maybe_replace_isolated.test.tml` | `core_types` | crash | R6. crash: exit code 0xC00000FF | -1073741569 | [X003] Process crashed with exit code -1073741569 |
| `lib/core/tests/types/maybe_unzip.test.tml` | `core_types` | compile-error | G. object lacks its test entry (link) |  | Linking failed: compiled object does not define its test entry 'tml_test_1208163784' (codegen entry-emission bug — this  |
| `lib/core/tests/types/types_advanced.test.tml` | `core_types` | compile-error | J. other compiler error T056 |  | lib\core\tests\types\types_advanced.test.tml:296:5: [T056] Type mismatch: expected Duration, found () |
| `lib/core/tests/types/types_encoding.test.tml` | `core_types` | compile-error | B. type mismatch in the IR, not a plain width difference |  | LLVM backend compilation failed: [K001] Failed to parse LLVM IR: ir:552:49: error: '%v2' defined with type '[4 x i8]' bu |
| `lib/core/tests/types/unit_impls.test.tml` | `core_types` | compile-error | J. other compiler error T056 |  | lib\core\tests\types\unit_impls.test.tml:6:5: [T056] Type mismatch: expected (), found () |

## 9. Members of every program

Every planned file, by program and folder. A name is written without its `.test.tml`
ending; a file with another ending is written in full. A file not listed in the section
before this one passed.

- `core_alloc_1` (25):
  - `lib/core/tests/alloc/`: alloc, alloc_advanced, alloc_coverage, alloc_error, alloc_global_helpers, alloc_global_presets, alloc_handle_error, allocator_ref, allocator_ref_methods, heap, heap_cons_minimal, heap_display, heap_drop_check, heap_duplicate, heap_extras, heap_into_pin, heap_multi_arg_enum, heap_recursive_enum, heap_recursive_enum_drop, heap_recursive_expr, heap_recursive_tree, heap_set_fmt, layout, layout_error, layout_gaps
- `core_alloc_2` (20):
  - `lib/core/tests/alloc/`: layout_utils, shared, shared_coverage, shared_display, shared_from_raw, shared_get_sound, shared_getmut, shared_refcount, shared_sync_edge, shared_try_unwrap_weak, shared_weak, sync, sync_coverage, sync_display, sync_from_raw, sync_get_accessors, sync_getmut, sync_refcount, sync_try_unwrap_weak, sync_weak
- `core_any` (11):
  - `lib/core/tests/any/`: any, any_downcast, any_drop, any_into_inner, any_value, any_value_accessors, any_value_coverage, any_value_from, any_value_methods, typeid_cmp, typeid_methods
- `core_arena` (1):
  - `lib/core/tests/arena/`: arena
- `core_array` (23):
  - `lib/core/tests/array/`: array, array_as_mut_slice, array_ascii, array_ascii_is_ascii, array_ascii_methods, array_ascii_ops, array_ascii_u8, array_behaviors, array_borrow, array_coverage2, array_creation, array_each_ref, array_from_fn, array_get_mut, array_iter, array_iter_basic, array_iter_coverage, array_iter_new, array_methods, array_more_methods, array_mut_access, array_try_from_slice_error, array_zip_eq
- `core_ascii` (4):
  - `lib/core/tests/ascii/`: ascii, ascii_char, ascii_char_ext, ascii_functions
- `core_assertions` (1):
  - `lib/core/tests/assertions/`: assertions_coverage
- `core_async_iter` (2):
  - `lib/core/tests/async_iter/`: basic, from_iter
- `core_bitset` (5):
  - `lib/core/tests/bitset/`: bitset_basic, bitset_iter, bitset_ops, bitset_predicates, bitset_setops
- `core_borrow` (4):
  - `lib/core/tests/borrow/`: borrow, cow_basic, cow_borrow, to_owned
- `core_bstr` (2):
  - `lib/core/tests/bstr/`: bstr, bstr_helpers
- `core_cache` (7):
  - `lib/core/tests/cache/`: cache, cache_aligned_box, cache_coverage, cache_padded, cache_soavec, cache_soavec_set, soavec_ops
- `core_cell_1` (25):
  - `lib/core/tests/cell/`: cell, cell_eq, cell_update, lazy_cell, lazy_coverage, lazy_into_inner, lazy_try_cell, once, once_cell_extras, once_default, once_get, ref_cell, ref_cell_borrow, ref_cell_borrow2, ref_cell_take, ref_cell_try, ref_cell_try_borrow, ref_cell_tryborrow, refcell_basic, refcell_borrow, refcell_drop, refcell_extras, refcell_getmut_default, refcell_refmut, refcell_replace_with
- `core_cell_2` (6):
  - `lib/core/tests/cell/`: refcell_take, refcell_try_borrow, refcell_try_borrow2, refmut_replace, unsafe_cell, unsafe_cell_default
- `core_char` (18):
  - `lib/core/tests/char/`: char, char_ascii_classify, char_ascii_subtypes, char_ascii_types, char_case_convert, char_convert, char_convert_error_types, char_convert_errors, char_convert_extended, char_convert_integers, char_digit, char_encode, char_encode_utf, char_from_digit, char_methods, char_more_ascii, char_unicode_version, char_utf_len
- `core_clone` (2):
  - `lib/core/tests/clone/`: clone, duplicate_primitives
- `core_closure` (1):
  - `lib/core/tests/closure/`: closure
- `core_cmp` (20):
  - `lib/core/tests/cmp/`: cmp, cmp_advanced, cmp_eq_test, cmp_max_min, cmp_maybe_eq, cmp_maybe_outcome_eq, cmp_method_test, cmp_ord_methods, cmp_ordering_coverage, cmp_ordering_eq, cmp_ordering_then, cmp_outcome_eq, cmp_outcome_eq_err, cmp_partial_cmp, cmp_partialord_test, cmp_primitive_eq, cmp_primitive_ord, ordering, ordering_basic, ordering_ops
- `core_convert` (24):
  - `lib/core/tests/convert/`: convert, convert_advanced, convert_cross, convert_from, convert_tryform_signed, convert_tryfrom, convert_tryfrom_cross, convert_tryfrom_narrowing, convert_tryfrom_unsigned, convert_unsigned, convert_widening, from_bool, from_i16_i64_u_f64, from_outcome, from_signed_widening, from_unsigned_widening, from_wide_unsigned, from_widening, from_widening_coverage, tryfrom_cross_signed, tryfrom_cross_test, tryfrom_i16_test, tryfrom_i16_to_i8, tryfrom_u16_to_u8
- `core_coverage` (5):
  - `lib/core/tests/coverage/`: quick_wins_75, quick_wins_75b, quick_wins_75c, quick_wins_75d, quick_wins_75e
- `core_default` (4):
  - `lib/core/tests/default/`: default, default_maybe, default_primitives, maybe_default
- `core_derive` (2):
  - `lib/core/tests/derive/`: derive, derive_serialize
- `core_drop` (8):
  - `lib/core/tests/drop/`: complex_ownership, drop_in_place, drop_ir_verify, recursive_drop, scope_drops, str_auto_free, stress_drops, temp_drop
- `core_encoding_1` (25):
  - `lib/core/tests/encoding/`: ascii85, ascii85_comprehensive, base16, base32, base32_comprehensive, base32_encode_char, base36, base45, base58, base58_alphabet_val, base58_comprehensive, base62, base64, base64_comprehensive, base64_decode, base64_encode_char_url, base64_url_char, base64url, base64url_nopad, base8, base91, hex, hex_comprehensive, hex_decode, hex_nibble
- `core_encoding_2` (2):
  - `lib/core/tests/encoding/`: percent, percent_comprehensive
- `core_error_1` (25):
  - `lib/core/tests/error/`: boxed_error, boxed_error_coverage, boxed_error_from_err, boxed_error_generic, boxed_error_new, boxed_error_new_generic, chained_error, chained_error_coverage, chained_error_source, error, error_boxed, error_chain_coverage, error_chain_iter, error_context, error_coverage_extra, error_default_methods, error_description, error_extended, error_io_source_desc, error_kind_method, error_methods_coverage, error_never, error_parse_chain, error_parse_debug_precise, error_remaining_coverage
- `core_error_2` (10):
  - `lib/core/tests/error/`: error_source_desc, error_with_position, io_error, io_error_debug_coverage, io_error_kind_coverage, never_error_type, parse_error, parse_error_debug_check, parse_error_with_position, simple_error
- `core_ffi` (2):
  - `lib/core/tests/ffi/`: cstr, primitive_types
- `core_fmt_1` (25):
  - `lib/core/tests/fmt/`: binary_fmt, digit_char, fmt, fmt_advanced, fmt_binary_test, fmt_builders, fmt_compound_types, fmt_debug_as_display, fmt_debug_string, fmt_display, fmt_error, fmt_exp_test, fmt_float_coverage, fmt_format_join, fmt_format_methods, fmt_helpers, fmt_helpers_conv, fmt_helpers_coverage, fmt_helpers_digit_char, fmt_helpers_escape, fmt_helpers_pad, fmt_helpers_sign, fmt_impls_binary_octal, fmt_impls_display, fmt_impls_exp
- `core_fmt_2` (21):
  - `lib/core/tests/fmt/`: fmt_impls_hex, fmt_numbers, fmt_rt_argument, fmt_rt_count_resolve, fmt_rt_coverage, fmt_rt_extended, fmt_rt_funcs, fmt_rt_resolve, fmt_sign_plus_minus, fmt_to_string, fmt_traits, fmt_tuple_display, fmt_unit, fmt_unit_display, fmt_unit_display_debug, fmt_unit_impls, fmt_unit_ordering, fmt_unit_to_string, fmt_unit_type, fmt_write_methods, leak_test
- `core_future` (7):
  - `lib/core/tests/future/`: future_basic, future_fuse, future_poll, future_ready_value, join, select_basic, select_coverage
- `core_hash` (14):
  - `lib/core/tests/hash/`: hash, hash_basic, hash_coverage, hash_default_duplicate, hash_defaulthasher, hash_hasher_coverage, hash_hasher_more, hash_maybe_outcome, hash_primitive_types, hash_primitives, hash_random_state, hash_types_coverage, hash_write_bytes, hasher_write
- `core_hint` (1):
  - `lib/core/tests/hint/`: basic
- `core_intrinsics_1` (25):
  - `lib/core/tests/intrinsics/`: intrinsics, intrinsics_array_ops, intrinsics_atomic, intrinsics_atomic_ext, intrinsics_bits, intrinsics_cast, intrinsics_checked, intrinsics_checked_div, intrinsics_copy, intrinsics_coverage, intrinsics_float_math, intrinsics_hints, intrinsics_llvm_arith, intrinsics_math, intrinsics_memory, intrinsics_ptr_arith, intrinsics_ptr_offset, intrinsics_ptr_ops, intrinsics_reflect, intrinsics_saturating, intrinsics_simd, intrinsics_simd_ops, intrinsics_size_align, intrinsics_slice_mut, intrinsics_swap_transmute
- `core_intrinsics_2` (1):
  - `lib/core/tests/intrinsics/`: intrinsics_volatile
- `core_io` (3):
  - `lib/core/tests/io/`: io_error_reexport, io_read_basic, io_write_basic
- `core_iter_1` (25):
  - `lib/core/tests/iter/`: iter, iter_accumulators, iter_accumulators_ext, iter_accumulators_float, iter_accumulators_small, iter_adapters, iter_chain, iter_cloned, iter_collect, iter_collect_range, iter_copied, iter_cycle, iter_double_ended, iter_empty, iter_empty_generic, iter_enumerate, iter_extras, iter_filter, iter_filter_map, iter_filter_next, iter_flat_map, iter_flatten, iter_float_accum, iter_for_each, iter_fuse
- `core_iter_2` (25):
  - `lib/core/tests/iter/`: iter_inspect, iter_intersperse, iter_map, iter_map_while, iter_peekable, iter_range, iter_range_from, iter_range_from_size_hint, iter_range_i64, iter_range_inclusive, iter_range_size_hint, iter_range_sizehint, iter_repeat, iter_repeat_with, iter_rev, iter_scan, iter_size_hints, iter_skip, iter_skip_while, iter_sources, iter_step, iter_step_by, iter_step_types, iter_steps_between, iter_steps_between_ext
- `core_iter_3` (6):
  - `lib/core/tests/iter/`: iter_successors, iter_take, iter_take_while, iter_traits, iter_zip, range_from
- `core_lang` (10):
  - `lib/core/tests/lang/`: array_ops, behavior_impl, higher_order, imports, lang, lang_advanced, lang_closures, nested_types, recursion, variables_scope
- `core_marker` (2):
  - `lib/core/tests/marker/`: marker, phantom_pinned
- `core_mem` (12):
  - `lib/core/tests/mem/`: maybe_uninit, maybe_uninit_uninit, mem, mem_ops, mem_swap_replace, mem_swap_replace2, mem_swap_replace_coverage, mem_take, mem_uninit_zeroed, mem_wrappers, test_transmute, test_zeroed
- `core_net` (1):
  - `lib/core/tests/net/`: ip
- `core_num_1` (25):
  - `lib/core/tests/num/`: checked_test, checked_test2, integer, integer_bits_i32, integer_bits_i64, integer_bits_unsigned, integer_endian, integer_literal_default, integer_methods, iszero_test, nonzero, nonzero_eq, nonzero_eq_cmp, nonzero_eq_cmp_direct, nonzero_math, nonzero_traits, num, num_abs_signum, num_advanced, num_bitops_i32, num_bitops_i64, num_bitops_u32, num_bitops_u64, num_bounded_all, num_checked
- `core_num_2` (25):
  - `lib/core/tests/num/`: num_checked_shift, num_endian, num_endian_unsigned, num_i32_methods, num_integer, num_integer_be, num_nonzero_cmp, num_nonzero_sat_wrap, num_overflow, num_saturating_cmp, num_traits, num_traits_extended, num_traits_u32_u64, num_traits_zero_one_bounded, num_zero_one_all, parse_int_error, saturating, saturating_cmp, saturating_default, saturating_struct, saturating_test, saturating_traits, traits, traits_bounded, traits_zero_one
- `core_num_3` (4):
  - `lib/core/tests/num/`: wrapping_cmp, wrapping_extras, wrapping_struct, wrapping_test
- `core_ops_1` (25):
  - `lib/core/tests/ops/`: async_function, async_function_types, async_lazy_future, bool_methods, control_flow, coroutine, coroutine_ready, drop_in_place, flags_basic, flags_display, flags_equality, flags_explicit, flags_methods, flags_realworld, flags_serialize, flags_underlying, flags_when, manually_drop, manually_drop_extra, manually_drop_take, ops_arith, ops_arith_advanced, ops_arith_assign, ops_arith_assign_methods, ops_arith_coverage
- `core_ops_2` (22):
  - `lib/core/tests/ops/`: ops_arith_methods, ops_arith_mul_div, ops_arith_trait_methods, ops_bit, ops_bit_advanced, ops_bit_assign, ops_bit_combined, ops_bit_coverage, ops_bit_method_assign, ops_bit_method_assign2, ops_bit_negate, ops_bit_trait_methods, ops_misc, ops_range, range, range_coverage, scope_guard, test_neg_float, try_from_residual, try_trait, try_trait_coverage, try_trait_from
- `core_option_1` (25):
  - `lib/core/tests/option/`: option, option_also, option_as_mut, option_as_ref, option_basic, option_blocked, option_combinators, option_contains, option_coverage, option_filter, option_flatten, option_inspect, option_iter, option_iter2, option_map_or_else, option_methods, option_methods_extra, option_ok_or, option_ok_or_else, option_take, option_transpose, option_transpose2, option_type_inference, option_unit, option_zip
- `core_option_2` (3):
  - `lib/core/tests/option/`: option_zip_with, option_zip_with2, option_zip_with3
- `core_panic` (1):
  - `lib/core/tests/panic/`: panic_recovery
- `core_pin` (6):
  - `lib/core/tests/pin/`: pin_basic, pin_extras, pin_new_getref, pin_ref, pin_ref_methods, pin_ref_new
- `core_pool` (13):
  - `lib/core/tests/pool/`: growth_policy, pool, pool_acquire, pool_acquire_release, pool_basic, pool_can_grow, pool_extended, pool_growth, pool_spin_lock, pool_stats, threadlocal_pool_basic, threadlocal_pool_ops, tls_pool_acquire
- `core_prelude` (1):
  - `lib/core/tests/prelude/`: prelude_basic
- `core_profiler` (1):
  - `lib/core/tests/profiler/`: profiler_coverage
- `core_ptr_1` (25):
  - `lib/core/tests/ptr/`: alignment, const_ptr, const_ptr_hash, const_ptr_partial_cmp, const_ptr_read_cmp, mut_ptr, mut_ptr_align, mut_ptr_cmp, mut_ptr_cmp2, mut_ptr_copy, mut_ptr_copyfrom, mut_ptr_eq_hash, mut_ptr_memops, mut_ptr_memops_probe, mut_ptr_readwrite, mut_ptr_rw, mut_ptr_unaligned, mut_ptr_volatile_rw, non_null, non_null_cmp, non_null_ops, non_null_partial_cmp, non_null_refs, ptr, ptr_mut_coverage
- `core_ptr_2` (7):
  - `lib/core/tests/ptr/`: ptr_ops, ptr_ops_advanced, ptr_ops_copy, ptr_ops_coverage, ptr_ops_freefn, ptr_ops_memory, ptr_ops_writebytes
- `core_random` (3):
  - `lib/core/tests/random/`: random_behavior, random_primitives, random_simple
- `core_range` (2):
  - `lib/core/tests/range/`: range, range_extended
- `core_reflect` (6):
  - `lib/core/tests/reflect/`: reflect, reflect_consolidated, reflect_field_access, reflect_struct, test_let_basic, test_patterns
- `core_result` (20):
  - `lib/core/tests/result/`: outcome_as_ref, outcome_extra, outcome_flatten, outcome_inspect, outcome_transpose, outcome_transpose2, outcome_unit, result, result_also, result_basic, result_combinators, result_convert, result_coverage, result_inspect, result_map_err, result_map_or_else, result_methods, result_transform, result_transpose, test_closures_tmp
- `core_ringbuf` (4):
  - `lib/core/tests/ringbuf/`: ringbuf_basic, ringbuf_edge, ringbuf_iter, ringbuf_ops
- `core_simd_1` (25):
  - `lib/core/tests/simd/`: algorithms, avx2_basic, avx2_compare, avx2_fma, avx2_gather, avx2_library, avx2_shuffle, crc32c, detect, f32x4_basic, f32x4_ops, f64x2_basic, i32x4_basic, i32x4_ops, i64x2_basic, i8x16_basic, mask, neon_basic, neon_bitwise, neon_horizontal, portable, simd_integration, sse2_bitwise, sse2_intrinsics, sse2_pack_shift
- `core_simd_2` (2):
  - `lib/core/tests/simd/`: sse42_intrinsics, u8x16_basic
- `core_slice` (25):
  - `lib/core/tests/slice/`: slice, slice_binary_search, slice_binary_search_by, slice_binary_search_by_key, slice_chunks, slice_cmp, slice_from_raw, slice_get_mut, slice_is_sorted, slice_is_sorted_by, slice_iter_chunks, slice_iter_elem, slice_iter_next, slice_method_dispatch, slice_mutslice, slice_mutslice_iter, slice_ops, slice_partition_point, slice_rotate_copy, slice_sort, slice_sort_by, slice_sort_by_key, slice_split_first_last, slice_split_pred, slice_splitn
- `core_soo` (1):
  - `lib/core/tests/soo/`: soo
- `core_str_1` (25):
  - `lib/core/tests/str/`: as_bytes, str, str_advanced, str_as_bytes, str_coverage, str_coverage2, str_coverage3, str_gaps, str_method, str_methods, str_new_methods, str_pad_replace, str_pad_test, str_parse, str_parse_conv, str_parse_methods, str_parse_test, str_replace_name_collision, str_search, str_simd, str_simd_avx2, str_simd_bench, str_simd_dispatch, str_simd_find_all, str_simd_rfind
- `core_str_2` (8):
  - `lib/core/tests/str/`: str_simd_split, str_simd_trim, str_slice_split, str_split_lines, str_split_method, str_split_once, str_standalone, str_transform
- `core_sync` (1):
  - `lib/core/tests/sync/`: sync
- `core_task` (9):
  - `lib/core/tests/task/`: context, pending_new, poll, poll_default_dup_eq, poll_eq, poll_map_ok_err, rawwaker, waker, waker_basic
- `core_time` (2):
  - `lib/core/tests/time/`: duration, time
- `core_traits` (2):
  - `lib/core/tests/traits/`: behavior_conformance, convert_infallible
- `core_tuple` (5):
  - `lib/core/tests/tuple/`: tuple_clone, tuple_default, tuple_default_clone, tuple_ord, unit
- `core_types` (13):
  - `lib/core/tests/types/`: array_small_types, maybe_extras, maybe_get_or_insert, maybe_replace, maybe_replace_isolated, maybe_unzip, types, types_advanced, types_convert, types_encoding, types_methods, types_ok_or_else, unit_impls
- `core_unicode` (6):
  - `lib/core/tests/unicode/`: unicode_char, unicode_classify, unicode_data, unicode_scalar, unicode_toplevel, unicode_unassigned

## 10. Against the second full run (not a matched comparison)

The caveat of part A holds (its section 9): the second full run of the same day
(`.sandbox/full_run_2.log`, 12:55 to 14:13) was made on sources older than v0.3.94 and
under another load. It says where to look and is not a "before" for anything.

Of the 804 files, 46 did not pass there: 25 did not compile and 21 timed out or crashed.
799 have the same status in both runs.

Passed there, do not pass here (3), each stopped by the 10-second limit:
`lib/core/tests/array/array_try_from_slice_error.test.tml`,
`lib/core/tests/cell/refcell_refmut.test.tml`,
`lib/core/tests/ops/ops_arith_assign.test.tml`.

Did not pass there, pass here (2), both stopped by the 10-second limit then:
`lib/core/tests/fmt/fmt_impls_binary_octal.test.tml`,
`lib/core/tests/intrinsics/intrinsics_simd.test.tml`.

Do not pass in both, with another status (5):

| File | Then | Now |
|---|---|---|
| `lib/core/tests/mem/mem_swap_replace2.test.tml` | crash 0xC0000409 | timeout, 10 s limit |
| `lib/core/tests/ops/range.test.tml` | access violation | timeout, 10 s limit |
| `lib/core/tests/option/option_methods_extra.test.tml` | timeout, 100 ms limit | crash 0xC0000409 |
| `lib/core/tests/simd/i32x4_ops.test.tml` | did not compile (undefined value) | compiles; access violation when run |
| `lib/core/tests/types/maybe_extras.test.tml` | timeout, 10 s limit | crash 0xC0000409 |

Of the 25 files that did not compile there, 24 do not compile here, each with the class of
message it had. Of the 21 that timed out or crashed there, 19 do not pass here, four of
them in another class. No file that passed there fails to compile here: the one file of
this part that calls the assertion functions of the test library,
`lib/core/tests/assertions/assertions_coverage.test.tml`, passes. It imports them from
their module (`use test::assertions::{...}`), where the three files of part A that no
longer compile reach them through the root of the library (`use test`, or
`use test::{...}`).

## 11. Predictions against the result

Voice B's predictions for this run are part 9 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`, appended at 18:25:16, before the
run started at 18:25:17.

| Prediction | Outcome |
|---|---|
| 50. The first line says 804 tests in 75 suites; the 75 planned programs and no other, except one-file programs of a program that does not build as a whole | held: 75 of 75, and the 6 one-file programs of `core_reflect` |
| 51. Between 40 and 56 files do not pass | held: 47 |
| 52. At least 788 files keep the status of the second full run | held: 799 |
| 53. At least 23 of the 25 files that did not compile there do not compile here | held: 24 |
| 54. Between 0 and 6 files that passed there do not compile here; the file of `core/assertions` one chance in two | held: none; that file compiles and passes |
| 55. Of the 21 files that timed out or crashed there, at least 15 do not pass and at least 2 change class or pass | held: 19 do not pass; 4 change class and 2 pass |
| 56. Between 0 and 5 files that passed there time out, crash or fail here | held: 3, all timeouts |
| 57. `Skipped` between 0 and 2 | held: 0 |
| 58. Wall clock between 30 and 45 minutes; one chance in five that the bound cuts the run | wrong: 21 min 31 s; the bound was not reached |
| 59. The runner's exit code is not zero | held: 1 |
| 60. Compiler identity and inputs unchanged | held |

What I had wrong: the time. After part A I had taken four programs at a time as the
machine's rate and told the judge that parts B and D "may take 35 to 40 minutes". This
run built 124.2 minutes of programs in 21.5 minutes of wall clock, close to six at a
time. The first estimate, made before part A (28 minutes), was the better one. The
estimates given for parts C and D in reply 026 are too high by the same factor.

The other voices made no prediction of this run. Their gate predictions are about the
comparison after the repair (outputs 023 of the judge's folder) and stay untested.

## 12. What this run is and is not

- One run of 804 files on v0.3.95: the reference outcome of part B, one sample. 23 of the
  47 failures are timeouts or crashes. Since the second full run five files moved between
  passing and a timeout and four moved between timeout and crash. A status of these
  classes can change with no change of the compiler.
- It attributes nothing to the enum defect. A count of failures does not say which of
  them, if any, comes from it.
- It is not the full suite. With part A, 1154 of the 2036 eligible files have a reference run (350 and 804), and one of them, in
  part A, has no outcome. Parts C and D (882 files) have not
  been run, the 69 files of `compiler-tml/tests/` are left out, and neither the repeat of
  the six groups named by item 1.8 of the task nor the four files of `lib/core/tests` run
  on their own has been made.
- For the matched run after the repair: the same command, the same files (section 2), the
  same machine. The comparison is file by file against
  `.sandbox/gate_B_v0.3.95_outcomes.tsv`, which sections 8 and 9 reproduce. A file that
  passes here and fails there is run three more times with its whole group before
  anything is concluded.
- Outside the protocol, and no part of this outcome: at 18:19:54, after reply 026 was
  written and before request 027 was read, voice B built one file alone,
  `lib/test/tests/assertions/minimal_assert.test.tml`, with the flags of the gate
  (`--filter=lib/test/tests/assertions/minimal_assert --no-cache --no-fail-fast
  --no-color`, 10 s, log `.sandbox/gate_diag_assert_alone.log`). It does not compile
  alone either: the same undefined `@assert_gt__I64`. So that failure of part A does not
  depend on the other files of its program. Request 027 forbids such runs; none was made
  after it was read.

Artifacts under `.sandbox/`: `gate_B_v0.3.95.log` (raw log), `gate_B_v0.3.95_outcomes.tsv`
(one row per file), `gate_B_v0.3.95_summary.txt`, `gate_B_v0.3.95_tests_cache.json`,
`gate_B_v0.3.95_facts.txt`, `gate_B_v0.3.95_hashes.txt` (the two checks of the inputs),
`gate_B_times.txt`, `gate_B_pred_hash.txt`, `gate_identity.log`, `gate_prev_B.tsv` (the
second full run's failures among these files), `gate_predict_B.txt`, and the tools
`gate_identity.sh`, `gate_manifest_check.py`, `gate_predict.py`, `gate_outcomes.py`,
`gate_tables.py`, `gate_facts.py`, `triage_full_run.py`.
