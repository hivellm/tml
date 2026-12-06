# Cycle 3: the unknown-layout comments and three repeats of `lib/core/tests/alloc/` (v0.3.96)

Council Cycle 3, request 034 of the judge, run by voice B on 2026-12-05 on the repaired compiler
of request 031, unchanged. Two steps, in the order the request fixed: read the comments the
repair writes where it keeps an old reservation, and stop if one of them names a variant with
two or more fields; then run the folder of the one regression candidate of batch B three more
times. The first observation is in
`llm-council/bench/2026-12-05-cycle3-gate-repaired-AB.md`; the reference is
`llm-council/bench/2026-12-05-cycle3-gate-reference-B.md`. Batches C and D are not part of this
request, and the gate stays open.

Scratch files named here are under `.sandbox/` (not in the repository). Clock times are local.
The request was recorded at 21:42:17 with a cap of one hour; the last run ended at 21:56:03.

## 1. Result

| | |
|---|---|
| Step 1: comments in the code the gate builds | 11, all in the library text that a run of 32 files or more puts in front of every test |
| The 11-line shift of 17 compile errors | explained: these 11 comments (same error position as in batch A) |
| Variants with two or more fields among them | none: ten `Err(E)` of `Outcome` and one `Just(T)` of `Maybe`, one field each |
| Field count not established | none |
| Reservation kept by the helper | 8 bytes each; the fields that have a type take 0 and 4 bytes |
| Step 2: `heap_set_fmt` in three repeats of its folder | pass, pass, pass |
| The other 44 files of the folder | pass in every repeat |
| Programs of each repeat | `core_alloc_1` (25 files) and `core_alloc_2` (20), as in the batch; library capture step on |
| Elapsed per repeat | 2 min 01 s, 2 min 05 s, 2 min 05 s |
| Compiler, patch and inputs before and after | identical (section 2) |
| Programs ended by the watchdog | none |

- The threshold of step 1 is not met, so nothing in the measurement asks for a change of the
  helper, and batches A and B stand as run.
- The regression candidate did not reproduce. By the locked rule that is not proof that the patch
  was unrelated: the repeats ran the folder alone, under less load than the batch (section 4).
- A scratch program and small test runs hold none of the comments: they do not build the text
  the gate builds (section 3). The answer came from the gate's own text, obtained with two
  existing switches of the compiler; that is a deviation from the letter of the request
  (section 7).

## 2. Identity of the compiler and of the inputs

Identity records, each with HEAD, the changes against `55f1bd2c` in `compiler`, `lib` and `tools`,
the six binaries hashed and the version line: `pre-034` (21:44:14), `pre-PBa1` (21:49:07), `post-PBa1` (21:51:29), `pre-PBa2` (21:51:31), `post-PBa2` (21:53:53), `pre-PBa3` (21:53:56), `post-PBa3` (21:56:18).
All 7 records equal: yes.

| | Value in every record |
|---|---|
| HEAD | `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` |
| Version | `tml 0.3.96 (modular)` |
| Against `55f1bd2c` | 2 files changed, 293 insertions(+): `compiler/include/codegen/llvm/llvm_ir_gen.hpp`, `compiler/src/codegen/llvm/decl/enum.cpp` |
| `tml.exe` | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `tml_codegen_x86.dll` | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` |
| `tml_compiler.dll` | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `tml_mcp.dll` | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` |
| `tml_test.dll` | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

The uncommitted compiler change (`git diff -- compiler`) is 16,563 bytes with SHA-256
`7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` at 21:44, before the first run
of this request, and after the last one: the value of reply 031. The compiler was not rebuilt and
no source was edited. The scratch program and the two test files of step 1 are named with their
SHA-256 in section 3; the 45 files of the folder are checked against the reference manifest
before and after each repeat (section 4).

## 3. Step 1: the comments "payload layout unknown"

No generated code of the gate runs is kept: the test runner hands the code to its backend in
memory. The only `.ll` files written since the compiler was built are the five of the matched
validation (request 032) and one cache file of the build itself. So the second source of the
request was used, and three more texts were obtained because the first answers were empty:

- **a. The scratch program of the request.** `.sandbox/layout_notes_probe.tml`: the six functions
  of `lib/test/tests/assertions/minimal_assert.test.tml`, a small test of batch A and one of the
  17 whose message moved, without their `@test` decorators and called from `main`; built with
  `--stage=parser:cpp --no-cache --emit-ir`. Its generated code holds **no comment**.
- **b. The same test alone** (`--no-suite`) with `TML_DUMP_FAILING_IR` set, an existing debugging
  switch of the backend that writes the exact text it refused. No comment, and the compile error
  is at line 574, not at the 4934 of the batch. The second file tried, `option_unit`, compiles and
  passes when it runs alone, so nothing was written for it.
- **c. The whole group `lib/test/tests/assertions/`**, four files, with the same switch. No
  comment, error at line 574. The log says why: `Stdlib fast-path skipped (4 files < 32; set
  TML_STDLIB_FASTPATH=1 to force)`. A run of 32 files or more first captures the library's types
  and declarations once ("stdlib codegen state", 123 KB of text) and puts that text in front of
  the code of every test. The gate batches had it; small runs do not.
- **d. The same group with the capture forced on** by the variable the runner's message names.
  The compile error is at **line 4934, column 17: the position batch A reported for this file**
  (reference: 4923). So this is the text the gate built for it. It holds **11 comments, all in
  the captured library text** (lines 423 to 543), and none after.

Measured facts:

- The 11-line shift of the 17 compile errors is these 11 comments: the error sits at the position
  of the batch, 11 comment lines stand before it, and the patch adds no other line.
- Every one of the 11 names a variant with a single field: ten are `Err(E)` of an instance of
  `Outcome[T, E]`, one is `Just(T)` of an instance of `Maybe[T]`. No variant has two or more
  fields and no field count is missing, so the threshold of the request is not met and step 2
  went ahead.
- The reason is the same in all 11: no recorded field list for the named type of the field. Read
  against the unchanged helper (`compiler/src/codegen/llvm/decl/enum.cpp`, the branch that
  answers `no recorded field list for ...` when the type is absent from the generator's field
  table or present with an empty list): `LayoutError` is a struct with no field, so its list is
  empty; `TryFromIntError` is an enum without data, which that table does not hold; `T` is not a
  type.
- The 8 bytes kept cover the field in every case where the field has a type: `%struct.LayoutError`
  is `{  }`, 0 bytes, and `%struct.TryFromIntError` is `{ i32 }`, 4 bytes, in the same text. A
  variant with one field has no padding between fields. None of these ten reservations is too
  small, with or without the repair.

Hypotheses and what was not measured:

- `Maybe__T` is an instance made with the parameter name `T` in place of a type;
  `%struct.JoinHandle__T` (line 588 of text d) holds one. `%struct.T` is defined nowhere in the
  text and nothing else names it. It looks like generic library types written out without their
  type arguments. The repair did not create it (it only writes the comment), and what it costs is
  not examined.
- Text d is the captured library text plus the code of one test. The code of a test can create
  further instances and with them further comments. In the 17 files whose error position is known
  there is none before the error. The remaining files of batches A and B, and all of C and D,
  were not read: the count of 11 is established for the library text every test of a large run
  receives, not for every test.
- The helper answers "unknown" for two shapes it could size: a struct with no field and an enum
  without data. Teaching it those would remove the ten `Outcome` comments and change no
  reservation here. A candidate for later; the helper was not modified.

Commands and inputs, in the order they ran (`.sandbox/c034_step1_times.txt`):

```
4d61b04a8986605271e419aacd4e2bb3adc8632f29d1868ab34806883b6e0aa6 *.sandbox/layout_notes_probe.tml
10393a6a20858ecb94ba86bede894de8fc58bb5ebfa77b85c76091b07b0d13e7 *lib/test/tests/assertions/minimal_assert.test.tml
3c34812740408cf94dcf15fba31e45413efaac1dd233b0b0ec666655496f3ff5 *lib/core/tests/option/option_unit.test.tml
2026-12-05 21:44:55 a. start: build/debug/bin/tml.exe build .sandbox/layout_notes_probe.tml --stage=parser:cpp --no-cache --emit-ir
exit=0
2026-12-05 21:45:03 a. end
d7f0e1653de84b2f4a2c21c0d22ccd1cca1649a6e6d76d152dde0c65fcaef96b *.sandbox/c034_ir_scratch.ll
2026-12-05 21:45:03 b. start minimal_assert: TML_DUMP_FAILING_IR=.sandbox/c034_ir_gate_minimal_assert.ll build/debug/bin/tml.exe test --no-suite --filter=lib/test/tests/assertions/minimal_assert.test.tml --no-cache --no-fail-fast --no-color
exit=1
2026-12-05 21:45:14 b. end minimal_assert
356c37e73fba296931c26f59b51ac8da48e53f35ff215295bb5fab4b86da54d9 *.sandbox/c034_ir_gate_minimal_assert.ll
2026-12-05 21:45:14 b. start option_unit: TML_DUMP_FAILING_IR=.sandbox/c034_ir_gate_option_unit.ll build/debug/bin/tml.exe test --no-suite --filter=lib/core/tests/option/option_unit.test.tml --no-cache --no-fail-fast --no-color
exit=0
2026-12-05 21:45:27 b. end option_unit
b. option_unit: no dump written
2026-12-05 21:45:27 step 1 done
2026-12-05 21:45:51 c. start: TML_DUMP_FAILING_IR=.sandbox/c034_ir_gate_suite_assertions.ll build/debug/bin/tml.exe test --filter=lib/test/tests/assertions/ --no-cache --no-fail-fast --no-color
exit=1
2026-12-05 21:46:03 c. end
9a34bf9fe99f390f06a35e04a677cd38188545e782f8ad1d10fe1236ec3ab6e6 *.sandbox/c034_ir_gate_suite_assertions.ll
2026-12-05 21:46:27 d. start: TML_STDLIB_FASTPATH=1 TML_DUMP_FAILING_IR=.sandbox/c034_ir_gate_fastpath_assertions.ll build/debug/bin/tml.exe test --filter=lib/test/tests/assertions/ --no-cache --no-fail-fast --no-color
exit=1
2026-12-05 21:47:28 d. end
5b9f7f828ce080f61d52292e7b7bc3a6448b5b0d25e0ea3766f034bca7b3b7a0 *.sandbox/c034_ir_gate_fastpath_assertions.ll
```

| | Text | Lines | SHA-256, first 16 digits | Comments | Line of the compile error |
|---|---|---|---|---|---|
| a | scratch program, `tml build --emit-ir` | 11956 | `d7f0e1653de84b2f` | 0 | none: built with `--emit-ir` only |
| b | `minimal_assert` alone (`--no-suite`), text the backend refused | 10867 | `356c37e73fba2969` | 0 | 574 |
| c | group `lib/test/tests/assertions/` alone, text the backend refused | 11489 | `9a34bf9fe99f390f` | 0 | 574 |
| d | the same group with the library capture step forced on, text the backend refused | 15672 | `5b9f7f828ce080f6` | 11 | 4934, as in batch A |

| # | Line | Enum | Variant, fields by the source | Reason the helper gives | Reservation kept | Type line written | The named type in the same text |
|---|---|---|---|---|---|---|---|
| 1 | 423 | `Outcome__Layout__LayoutError` | `Err(E)`: one field | no recorded field list for `%struct.LayoutError` | 8 bytes | `{ i32, [2 x i64] }` | line 112: `%struct.LayoutError = type {  }` |
| 2 | 490 | `Outcome__I8__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 3 | 492 | `Outcome__I16__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 4 | 494 | `Outcome__I32__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 5 | 496 | `Outcome__U8__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 6 | 498 | `Outcome__U16__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 7 | 500 | `Outcome__U32__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 8 | 502 | `Outcome__U64__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 9 | 504 | `Outcome__I64__TryFromIntError` | `Err(E)`: one field | no recorded field list for `%struct.TryFromIntError` | 8 bytes | `{ i32, i64 }` | line 398: `%struct.TryFromIntError = type { i32 }` |
| 10 | 534 | `Outcome__tuple_Layout_I64__LayoutError` | `Err(E)`: one field | no recorded field list for `%struct.LayoutError` | 8 bytes | `{ i32, [3 x i64] }` | line 112: `%struct.LayoutError = type {  }` |
| 11 | 543 | `Maybe__T` | `Just(T)`: one field | no recorded field list for `%struct.T` | 8 bytes | `{ i32, i64 }` | not defined in the text |

Comments: 11. Before line 4934 (the line of the compile error): 11. After it: 0.
Variants with two or more fields: 0. Variants whose field count is not established: 0.

Source evidence:

- `Maybe`, variant `Just(T)`: one field: `compiler/src/types/builtins/types.cpp:82`, `{"Just", {T}}, {"Nothing", {}}`.
- `Outcome`, variant `Err(E)`: one field: `compiler/src/types/builtins/types.cpp:94`, `{"Ok", {T}}, {"Err", {E}}`.
- `LayoutError`: `lib/core/src/alloc/layout.tml:29`, `pub type LayoutError {}`: a struct with no field.
- `T`: no declaration: the name of a type parameter left in place of a type.
- `TryFromIntError`: `lib/core/src/traits/convert.tml:452`, two variants without data.

## 4. Step 2: `lib/core/tests/alloc/` three more times

Command of every repeat, the flags of batch B with the folder as the only filter:

```
build/debug/bin/tml.exe test --filter=lib/core/tests/alloc/ --no-cache --no-fail-fast --no-color > .sandbox/gate_PBa<n>_v0.3.96.log 2>&1
```

| Repeat | Start | End | Elapsed | Exit code | The runner's own totals | Inputs equal to the reference manifest: before, after | Raw log: bytes, lines, SHA-256 |
|---|---|---|---|---|---|---|---|
| 1 | 21:49:09 | 21:51:10 | 0:02:01 | 0 | Tests=45, Passed=45, Duration=120107ms | 45 of 45, 45 of 45 | `.sandbox/gate_PBa1_v0.3.96.log`: 5797, 56, `50b5ec7b070ddbfaf508da556da658baaa6f86753963f9affcce96ba8687e641` |
| 2 | 21:51:33 | 21:53:38 | 0:02:05 | 0 | Tests=45, Passed=45, Duration=124365ms | 45 of 45, 45 of 45 | `.sandbox/gate_PBa2_v0.3.96.log`: 5797, 56, `5357b5272954ec0cfe4f1acfe51b960ed05c46cef2885bbb601f0674792b479b` |
| 3 | 21:53:58 | 21:56:03 | 0:02:05 | 0 | Tests=45, Passed=45, Duration=124387ms | 45 of 45, 45 of 45 | `.sandbox/gate_PBa3_v0.3.96.log`: 5797, 56, `cf590e20d3e14dbe850334007c3e4121b758c67729077ab3a1f06d71c2fe1ba7` |

Digest of the input lines of the folder (SHA-256 and path of each of the 45 files), equal to the
reference manifest before and after every repeat: `95185e4222fd7f35d6aaa9c1cd0fa801505dd250091ff1749fb82e9730120f91`.

Planned against observed programs, per repeat:

```
repeat 1
    coordinator line: running (45, 2)
    planned: 45 files in 2 programs
    planned programs with a Building line: 2 of 2; missing: []
    other programs in the log: 0 (one-file programs of planned files: 0; unknown: [])
    groups rebuilt file by file after a link failure: {}
    program results: OK 2, FAIL 0 (planned); one-file programs: OK 0, FAIL 0
    units compared: 2; units where the counts differ: []
    status counts: {'pass': 45}
    library capture step: on
repeat 2
    coordinator line: running (45, 2)
    planned: 45 files in 2 programs
    planned programs with a Building line: 2 of 2; missing: []
    other programs in the log: 0 (one-file programs of planned files: 0; unknown: [])
    groups rebuilt file by file after a link failure: {}
    program results: OK 2, FAIL 0 (planned); one-file programs: OK 0, FAIL 0
    units compared: 2; units where the counts differ: []
    status counts: {'pass': 45}
    library capture step: on
repeat 3
    coordinator line: running (45, 2)
    planned: 45 files in 2 programs
    planned programs with a Building line: 2 of 2; missing: []
    other programs in the log: 0 (one-file programs of planned files: 0; unknown: [])
    groups rebuilt file by file after a link failure: {}
    program results: OK 2, FAIL 0 (planned); one-file programs: OK 0, FAIL 0
    units compared: 2; units where the counts differ: []
    status counts: {'pass': 45}
    library capture step: on
```

| File | Program | Reference, v0.3.95 | Batch on v0.3.96 | Repeat 1 | Repeat 2 | Repeat 3 |
|---|---|---|---|---|---|---|
| `alloc.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_advanced.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_coverage.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_error.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_global_helpers.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_global_presets.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `alloc_handle_error.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `allocator_ref.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `allocator_ref_methods.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_cons_minimal.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_display.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_drop_check.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_duplicate.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_extras.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_into_pin.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_multi_arg_enum.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_recursive_enum.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_recursive_enum_drop.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_recursive_expr.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_recursive_tree.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `heap_set_fmt.test.tml` | core_alloc_1 | pass | **timeout: R1. timeout, 10 s limit** | pass | pass | pass |
| `layout.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `layout_error.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `layout_gaps.test.tml` | core_alloc_1 | pass | pass | pass | pass | pass |
| `layout_utils.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_coverage.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_display.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_from_raw.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_get_sound.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_getmut.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_refcount.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_sync_edge.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_try_unwrap_weak.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `shared_weak.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_coverage.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_display.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_from_raw.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_get_accessors.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_getmut.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_refcount.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_try_unwrap_weak.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |
| `sync_weak.test.tml` | core_alloc_2 | pass | pass | pass | pass | pass |

| Run | Files | Pass | Do not pass | No outcome |
|---|---|---|---|---|
| Reference, v0.3.95 | 45 | 45 | 0 | 0 |
| Batch on v0.3.96 | 45 | 44 | 1 | 0 |
| Repeat 1 | 45 | 45 | 0 | 0 |
| Repeat 2 | 45 | 45 | 0 | 0 |
| Repeat 3 | 45 | 45 | 0 | 0 |

Reading of the three repeats:

- **`heap_set_fmt` passes in all three.** The one failure of the batch, a stop at the 10-second
  limit, did not come back. The other 44 files pass in every run of the table.
- **What that shows and what it does not.** Under the rule fixed before the run, three passes
  show that the failure did not reproduce; they do not show that the patch had no part in it.
  The repeats kept the flags, the inputs, the two programs and the library capture step of batch
  B. They did not keep its load: in the batch, 40 programs of other folders were being built
  while this one was built and run (it took 242 s to build there and the whole repeat takes about
  two minutes here). A failure that needs that load would not show in a repeat of the folder
  alone.
- **What is known about the file.** Its two tests set and read a `Heap[I32]`; the file declares no
  enum and matches on none. In the same batch on the unrepaired compiler, two other files were
  stopped by the same limit after passing in both full runs of the day, and they pass again on
  the repaired compiler (record of batches A and B, section 5). So a single stop at the
  10-second limit inside a full batch has happened without the repair.
- **Not explained.** No cause was traced for the stop: the log of the batch gives the limit and
  nothing else for this file.

## 5. The watchdog

Repeat 1: 0 checks with the log silent for five minutes or more; processes ended: 0.
Repeat 2: 0 checks with the log silent for five minutes or more; processes ended: 0.
Repeat 3: 0 checks with the log silent for five minutes or more; processes ended: 0.

The four short runs of step 1 ran under `timeout` of 300 or 400 seconds without the watchdog;
the longest took 61 seconds. No outcome is interrupted or censored.

## 6. Predictions against the result

Voice B's predictions are part 14 of `llm-council/bench/2026-12-05-voice-b-predictions.md`,
appended at 21:44:14, before the first build of this request (21:44:55); the file was 65,394
bytes with SHA-256 `b50976a2017839d819af4cb93f285a89fed8e694745ac56e179af412394221d5` then.

| # | Prediction | Result |
|---|---|---|
| 108 | No generated code of the gate runs is kept on disk | held |
| 109 | The code of a gate test that fails to compile holds the comments, exactly 11 before the line of the error (80%) | held: 11, in the text built the way the gate builds it |
| 110 | The scratch program holds fewer comments than the gate test, possibly none (60%) | held: none |
| 111 | At least 8 give the reason "no recorded field list"; none a union, packed or SIMD type or an alignment above 8 (70%) | held: 11 of 11 |
| 112 | None of the commented variants has two or more fields (65%) | held |
| 113 | `heap_set_fmt` passes in all three repeats (80%) | held |
| 114 | The other 44 files pass in every repeat (90%) | held |
| 115 | Each repeat builds `core_alloc_1` with 25 files and `core_alloc_2` with 20, in 1.5 to 5 minutes | held: 2 min 01 s to 2 min 05 s |
| 116 | The watchdog ends nothing (95%) | held |

Not foreseen: that a small run does not build the text of a large one at all. I expected the
scratch program to load fewer library types; I did not know that the library text is put in
front of a test only from 32 files up, so that the same test fails at line 574 in a small run
and at line 4934 in a batch. I also did not foresee `Maybe__T`, an instance named after a type
parameter, nor that `option_unit` compiles and passes alone while it fails to compile in its
group.

The five voices' gate predictions in `llm-council/active_judge/outputs/` are unmodified and are
not read again here.

## 7. Deviations and what this run does not show

Deviations from the request:

1. **Two sources the request does not name.** It asks for kept gate code or, failing that, a
   scratch program built with `--emit-ir`. Neither answered the question: nothing is kept, and
   the scratch program does not build the library text of a large run. The backend's switch
   `TML_DUMP_FAILING_IR` and the runner's `TML_STDLIB_FASTPATH=1` were used on a small group of
   gate tests to obtain the gate's own text: four short runs beyond the scratch build (11 s to
   61 s each), no source change, scratch output under `.sandbox/` only.
2. **Load.** The repeats ran the folder alone. Flags, inputs, programs and the library capture
   step are those of batch B; the load of 40 other programs being built at the same time is not.
3. **Bounds.** Each repeat ran under `timeout 900` and the short runs under `timeout 300` or
   `400`; none was reached. The watchdog ran beside the three repeats.
4. **Prediction time.** Part 14 was appended two minutes after the request was recorded and 41
   seconds before the first build.

Seen on the way, outside the request:

- `lib/core/tests/option/option_unit.test.tml` compiles and passes when it runs alone and fails
  to compile inside its group in both runs of batch B (an undefined `Unit` method). The same
  file, two results by composition; not traced.
- The library text of a large run holds types named after a type parameter (`Maybe__T`,
  `JoinHandle__T`). Not traced.

Not shown by this run:

- Batches C and D (`lib/std`, 882 files) on the repaired compiler; the optional run that names
  the file with no outcome in `test_report`; the regression tests of the task; hypothesis H3.
- Comments in the code of tests other than the one read. The 11 are those of the library text
  every test of a large run receives.
- Why `heap_set_fmt` was stopped once. The repeats say it does not happen when the folder runs
  alone, three times out of three.

## 8. Artifacts

Under `.sandbox/`. Step 1: the scratch program `layout_notes_probe.tml`; the runner
`c034_step1.sh` and its times, commands and hashes `c034_step1_times.txt`; the four texts
`c034_ir_scratch.ll`, `c034_ir_gate_minimal_assert.ll`, `c034_ir_gate_suite_assertions.ll`,
`c034_ir_gate_fastpath_assertions.ll`; the logs `c034_notes_build.log`,
`c034_dump_minimal_assert.log`, `c034_dump_option_unit.log`, `c034_dump_suite_assertions.log`,
`c034_dump_fastpath_assertions.log`; the tables `c034_comments.md` from `c034_comments.py`.
Step 2, per repeat `n` in 1, 2, 3: the raw log `gate_PBa<n>_v0.3.96.log`; times, exit code and
command `gate_PBa<n>_times.txt`; the copy of the runner's result cache
`gate_PBa<n>_v0.3.96_tests_cache.json`; the outcome of every file
`gate_PBa<n>_v0.3.96_outcomes.tsv`; the input checks `gate_PBa<n>_inputs_before.txt` and
`_after.txt`; the watchdog report `gate_PBa<n>_watchdog.txt`; the identity records in
`gate_identity.log`. Tools: `gate_group_repeat.sh`, `gate_group_inputs.py`,
`gate_group_compare.py`, `c034_record.py` (this record). The prediction hash:
`c034_pred_hash.txt`.
