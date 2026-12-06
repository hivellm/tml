# Cycle 3: the permanent regression tests of the enum payload reservation (request 038)

Record of voice B for request 038 of the judge (recorded 2026-12-05 23:55:26, cap one hour).
Runs on 2026-12-06 from 00:05:48 to 00:19:56, one machine, the binaries of v0.3.96 unchanged.
Labels: MEASURED (a run or an emitted artifact of this request), CODE (read in the compiler's
source, not run), INFERRED, NOT MEASURED.

## Result

- Five test files were added under `compiler/tests/compiler/regression/`. They carry the
  checks of the five probes of this cycle as 270 `assert_eq` calls in 19 `@test` functions.
  No expected value, literal suffix, shape or stage of a probe was changed or dropped, except
  30 checks on a struct imported from a sibling module, which stay standalone.
- MEASURED: each file passes alone (5 of 5, exit 0), each built test program run directly
  gives a pass event (15 of 15 runs), and the five pass inside their group.
- MEASURED: the group `compiler/tests/compiler/` once with the new files: 236 files, 232
  pass. Every one of the 226 files that passed before the addition passes; the four files
  that do not pass are the same four as on both sides of the gate; one file goes from the
  time-limit text to a pass (not attributed).
- MEASURED: the five standalone probes again, three builds and nine runs each: 45 of 45 runs
  with every predicate true and exit 0; outputs and IR byte-identical to the matched
  validation.
- No threshold of the request was crossed. The compiler patch and the binaries are unchanged.
- NOT MEASURED: the new tests on the unrepaired compiler (see "What this does not show").

## Identity

- Commit: HEAD `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2`, branch
  `fix/review-2026-12-followups`. Nothing was committed, pushed, switched or rebuilt.
- Compiler: `tml 0.3.96 (modular)`, built 2026-12-05 20:35 from the sources of `55f1bd2c`
  plus the uncommitted patch. Hashes, equal in the identity records at the start of the
  request (23:57:34), before and after the group run and after the last run (00:19:56):

| Binary | SHA-256 |
|---|---|
| `build/debug/bin/tml.exe` | `59f396b9c1681dc31da50ded71f2122899f55b13fa2e47858ac8cae68a24c29a` |
| `plugins/tml_compiler.dll` | `fa0fc7b35179be36584067d5d400fb8ebfa4d561e3f9b49e533aca387f8fb5d5` |
| `plugins/tml_codegen_x86.dll` | `51140784905a4927a7dc2e5e136444b85eee695fde21b5e538faea365e6b79b1` |
| `plugins/tml_test.dll` | `6ff6cf1bc9ff44e729152c083e4f0803a5b44452eb3b3d207dc9043b690f90ce` |
| `plugins/tml_mcp.dll` | `03e4a660e82a90ed21b02100de98abf46d65d6cfd5b70410e50c71ec5cacba16` |
| `plugins/tml_tools.dll` | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |

- Uncommitted compiler change: `compiler/include/codegen/llvm/llvm_ir_gen.hpp` (+27) and
  `compiler/src/codegen/llvm/decl/enum.cpp` (+266). `git diff -- compiler` is 16,563 bytes,
  SHA-256 `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` at the start
  of the request and after the last run.
- Other uncommitted changes (`git status --short`, 50 lines, the same before the first
  official run and after the last): 13 modified tracked files (the two compiler files,
  `VERSION`, the task file, two review documents, seven council files), two submodules with
  local changes that are not part of this work, and 35 untracked files (the five new tests,
  two review files, 20 queue files, eight records). This record and reply 038 add two more.
- Test-source changes: the five new files, untracked. No existing test file changed: the 231
  files of the group listed in the manifest of the gate have the same hashes before and after
  the group run (`.sandbox/gate_PAc38_inputs_before.txt`, `_after.txt`).

### HEAD `d6fda99e` and the compiler source baseline `55f1bd2c`

MEASURED from the repository:

- `git log --oneline 55f1bd2c..d6fda99e` lists five commits: `997b3238`
  (`chore(rulebook)`, the archive of the previous task) and `b8e5a5b5`, `9f5b4a46`,
  `527bf4da`, `d6fda99e` (`chore(council)`, records of this council).
- `git diff --stat 55f1bd2c d6fda99e -- compiler lib tools` is empty: no file of the
  compiler, of the libraries or of the tools differs between the two commits. Over the whole
  tree the five commits change 51 files: 41 under `llm-council/`, 7 under `.rulebook/`, 3
  under `docs/`.
- `git diff --stat 55f1bd2c -- compiler lib tools` (the working tree) lists exactly the two
  files of the patch.

So the compiler sources at HEAD are those of `55f1bd2c` (v0.3.95); HEAD is later only by
records. The binaries were built from those sources plus the two patched files, which is why
the reports name `55f1bd2c` as the source baseline and `d6fda99e` as the commit.

## The test files

| File (`compiler/tests/compiler/regression/`) | From probe | Bytes | `@test` | `assert_eq` | SHA-256 |
|---|---|---|---|---|---|
| `enum_payload_reservation_three_fields.test.tml` | `layout_ha` | 3,284 | 4 | 20 | `a766060cd535f36b91e464179ff1c45ac9ac41c556613f70d4821b8e9b705321` |
| `enum_payload_reservation_struct_controls.test.tml` | `layout_probe` | 7,735 | 6 | 60 | `9d53f67eca1adebfe5412025ffc720165b372196e2d13fa28c6ac17a191771a8` |
| `enum_payload_reservation_mixed_widths.test.tml` | `layout_hb` | 19,695 | 5 | 125 | `d962ed3fe203e8fd77c1ebb4c7a8bb0a33199858ccb0559e499b523b9392ffae` |
| `enum_payload_reservation_generic.test.tml` | `layout_hg` | 7,758 | 2 | 43 | `8a929cd21bcb6d335a1f3cb3fc1e599339eeb50a049f8f897869f5df1ae61f3a` |
| `enum_payload_reservation_tuple_and_small.test.tml` | `layout_he` | 3,509 | 2 | 22 | `bf78ac725a458f2970fdfc55f559e655acd990f9b36846f4120157125029a709` |

What each holds:

- `three_fields`: the reproducer of Cycle 2, `V(I32, I64, I32)`: read where built, after a
  helper returned it, as a by-value argument, and as a field between two `I64` sentinels
  (both sentinels before and after the read).
- `struct_controls`: an ordinary struct `(I8, I32, I8)` and a local `@packed` struct with the
  same fields: `size_of`, `field_offset` of every field, and read-back of the value built
  between two sentinels, after a change by the caller, after a change by a helper through
  `mut ref`, and after a helper returned it.
- `mixed_widths`: `(I32, I64)` as the control, `(I8, I64, I8)`, `(I8, I64, I16, I32)`, and an
  enum whose two variants `(I64, I64)` and `(I8, I64, I8)` share the payload; five stages
  each, the read through a `ref` parameter among them.
- `generic`: `Gc[T]` with `(I32, T)` and `Gt[T]` with `(I32, T, I32)`, used with `I64`; the
  same five stages.
- `tuple_and_small`: a variant whose one field is the tuple `(I32, I64, I32)`, and
  `(I8, I16, I8)`; read where built and between sentinels, as the probe has them.

How they were made. A sub-agent of voice B wrote them from a written brief
(`.sandbox/c038_brief.md`): the same checks as the probe, every
`report(id, label, got, want)` turned into `assert_eq(got, want, label)`, the printing
helpers dropped, the probe's `main` cut into `@test` functions by shape and stage. Every
top-level name and every variant name has a prefix unique to its file (`Epr3`, `EprS`,
`EprM`, `EprG`, `EprT`), because the files of a folder are compiled into one program and
equal names collide (G-169, G-179).

MEASURED, the conversion checked by a script (`.sandbox/c038_checks_compare.py`, output
`.sandbox/c038_checks_compare.txt`): the pairs (label, expected value) of the probes and of
the tests are compared as text.

| Probe | `report` calls | `assert_eq` calls | Equal pairs | Only in the probe | Only in the test |
|---|---|---|---|---|---|
| `layout_ha` | 20 | 20 | 20 | 0 | 0 |
| `layout_probe` | 90 | 60 | 60 | 30 | 0 |
| `layout_hb` | 125 | 125 | 125 | 0 | 0 |
| `layout_hg` | 43 | 43 | 43 | 0 | 0 |
| `layout_he` | 22 | 22 | 22 | 0 | 0 |

The measured expression of every pair is the same text once the prefixes are removed (0
differences). Of the 270 calls, 15 sit in the arm of the wrong variant and fail on purpose if
reached; a passing run executes 255, the number of `ok` lines of the probes less the 30 left
out (INFERRED from the probes' output, the harness does not count assertions).

Not in a test file:

- The 30 checks of `layout_probe` on `PackedMod` (ids 110 to 139). The type comes from the
  sibling module `layout_mod`, and a test file with a sibling module was not tried in this
  request. They are checks on a struct, not on an enum.
- The 46 `info` lines of the probes (sizes and offsets printed, never checked by a probe).
  The sizes of the enums are therefore read from the IR below, not asserted.
- A read through a reference of the non-generic `V(I32, I64, I32)`: `layout_ha` has no such
  stage. The generic twin with the same field types (`Gt[I64]`) has it.

## Thresholds, fixed by the request before the runs

1. Every new regression assertion passes, with a successful exit.
2. Every inspected access fits the allocation, and copies preserve the fields.
3. Any new regression failure stops the acceptance of the regressions.
4. A file of the group that passed and does not pass now stays unresolved; the totals do not
   waive it.
5. A changed membership of the group makes the run evidence of integration after the
   addition, not a replacement of the matched gate.
6. A missing result is not a pass.
7. The `intern` time limit and the end of the process in batch D stay open whatever happens
   here.

Predictions 161 to 169 were recorded at 23:57:34, before any test file existed (part 18 of
`llm-council/bench/2026-12-05-voice-b-predictions.md`).

## Protocol as run

| Step | Time | Command | Raw output |
|---|---|---|---|
| Each file alone | 00:05:48 to 00:06:48 | `build/debug/bin/tml.exe test --no-suite --filter=compiler/tests/compiler/regression/<file> --no-cache --no-fail-fast --no-color` | `.sandbox/c038_alone_<stem>.log`, `.sandbox/c038_run.log` |
| Built test programs, directly | 00:07:04 to 00:07:06 | `build/debug/cache/tests/compiler_compiler_<stem>.exe --list`, then `--run-all` three times | `.sandbox/c038_direct_<name>_list.txt`, `_run<r>.txt`, `_run<r>_err.txt`, `c038_direct.log` |
| IR of each test file, three builds | 00:07:11 to 00:09:18 | `build/debug/bin/tml.exe build compiler/tests/compiler/regression/<file> --emit-ir --no-cache` | `.sandbox/c038_ir_<stem>_<k>.ll`, `c038_build_<stem>_<k>_ir.txt`, `c038_ir_measure.txt` |
| The group, once | 00:09:30 to 00:16:18 | `build/debug/bin/tml.exe test --filter=compiler/tests/compiler/ --no-cache --no-fail-fast --no-color` | `.sandbox/gate_PAc38_v0.3.96.log`, `gate_PAc38_v0.3.96_outcomes.tsv`, `gate_PAc38_group_cmp.md`, `gate_PAc38_times.txt` |
| Standalone probes, three builds, three runs each | 00:16:40 to 00:19:56 | `build/debug/bin/tml.exe build .sandbox/<probe>.tml --stage=parser:cpp --no-cache --emit-ir`, the same without `--emit-ir`, then `build/debug/<probe>.exe` three times, standard error and output to one file | `.sandbox/layout_ir_<probe>_c38a<k>.ll`, `layout_out_<probe>_c38a<k>_<r>.txt`, `layout_experiment.log`, `c038_probes_summary.txt` |
| Identity | 23:57:34, 00:09:28, 00:16:30, 00:19:56 | hashes, `git` state, processes | `.sandbox/gate_identity.log` |

One user of the compiler at a time. The group run had a bound of 1,200 seconds and the
five-minute watchdog; neither acted. Before the official runs the sub-agent ran each file once
alone and the five together once while writing them (`.sandbox/c038_dev_*.log`, all passing
at the first attempt); the hashes in the official run log are those of the files as they are
now.

## What the runs show

### Each file alone (MEASURED)

Five runs, five times exit 0, the runner's totals `Tests: 1, Passed: 1`. A run of fewer than
32 files does not use the captured library state. The runner counts files: a file with six
`@test` functions is one test.

### The built test programs run directly (MEASURED)

`--list` names one entry per program. `--run-all`, three times per program: the events
`suite_start`, `test_start`, `test_pass`, `suite_end` with `passed 1, failed 0, crashed 0,
timed_out 0, skipped 0`; exit 0 and an empty standard error in 15 of 15 runs. Program hashes:

| Program (`compiler_compiler_enum_payload_reservation_…`) | SHA-256 |
|---|---|
| `three_fields.exe` | `b36c04c4daae74147526a3bfe2458c7cd8ecba3d7051d51568682b4e73de3fb1` |
| `struct_controls.exe` | `89445844b89fe19076657d88198faded9e44389caaef6c4d42c4c0645251693b` |
| `mixed_widths.exe` | `6c2c0a1f0494bca62a1273f219ae9a1432b8e436f65a5f3dbcaa19a9419ca199` |
| `generic.exe` | `e0ecce977c01cbae0dd99194cacccfd50e4be2524aeae55d2df960169670e37f` |
| `tuple_and_small.exe` | `ddcec0b6e672c5b8944debc43ffc5a7ef0c49acc213b8588bb215750b8899c02` |

What a pass of a file means (CODE, `compiler/src/codegen/llvm/core/generate_entry.cpp:504-718`):
the entry of a test file calls every `@test` function in declaration order through
`tml_run_test_with_catch`, stops at the first one that returns non-zero, panics or crashes,
and returns that result. A pass is every `@test` function called and returned 0.

### Which generator built them (MEASURED on artifacts, with the code that explains them)

- Under the test harness no IR is kept; the objects are. CODE: the AST generator names the
  thunk of a test function `tml_test_thunk_s<id>_<function>`, with the suite prefix set in
  `query_core.cpp:1133-1146` and used in `generate_entry.cpp:537-553`; the MIR generator
  names it `tml_test_thunk_<function>` (`mir_codegen.cpp:757`) and has no suite prefix.
- MEASURED (`.sandbox/c038_obj_scan.py`, outputs `c038_obj_scan_alone.txt` and
  `c038_obj_scan_group.txt`): in the objects of the alone runs and in the objects of the
  group run, each of the 19 `@test` functions has a thunk with the suite prefix, in the
  object of its file; none has the other form. All five files were built by the AST
  generator in both harness modes, and each `@test` function is wired to the entry.
- MEASURED on the build path: the IR of `tml build <test file> --emit-ir` has the section
  comments that only the AST generator writes (`; Generic types from imported modules`,
  `; Pure TML functions from imported modules`) and `; Auto-generated test runner` with one
  call of `tml_run_test_with_catch` per `@test` function.
- The standalone probes and the test files take the same generator. The harness does not
  change the generator; it changes two things inside it: the suite prefix on the names, and,
  in a run of 32 files or more, the captured library state (fact 40 of the compiled state).
  Both harness modes were run.

### The generated code (MEASURED on the build-path IR, three identical builds per file)

| Test file | SHA-256 of the IR | Bytes |
|---|---|---|
| `three_fields` | `cea0c73a074e856b783623a685e321edf16b22b393053d01367c00c137bd909e` | 432,720 |
| `struct_controls` | `3bf99d6681b5ded9b847c6f7843cb3defc8cd6833e29b352585ce5dc58cd02eb` | 451,593 |
| `mixed_widths` | `4131e9aa6116a95d82da58ef61552c27f18a049abcfd33c97a254e9f52d789e5` | 534,021 |
| `generic` | `979e9ace6f23983ac6bf628af3356739480edf6e62ddd7d0079ed4900e19ac5a` | 457,743 |
| `tuple_and_small` | `2bbc1328cce98e1905a8e5bd8dd05117c7e893db9791157c1e211dfc3664976d` | 430,951 |

The retained reproducer, `Epr3Three` (`V(I32, I64, I32)`):

- Allocation: `%struct.Epr3Three = type { i32, [3 x i64] }`, 32 bytes, payload of 24 bytes at
  byte 8; 12 `alloca` of the type. The struct that holds it,
  `{ i64, %struct.Epr3Three, i64 }`, is 48 bytes with the fields at 0, 8 and 40.
- Access: through `{ i32, i64, i32 }` at payload offsets 0, 8 and 16, ending at 4, 16 and 20
  of the 24 bytes reserved (four loads and four stores each). No other use of a payload
  address.
- Copy: nine loads and nine stores of the whole `%struct.Epr3Three` (32 bytes each). The
  `memcpy` calls of those functions copy the bytes of the label strings, never an enum value.

The other shapes:

| Enum type line | Size | Payload | Accessed through | Largest end |
|---|---|---|---|---|
| `EprMCtl = { i32, [2 x i64] }` | 24 | 16 | `{ i32, i64 }` | 16 |
| `EprMSa = { i32, [3 x i64] }` | 32 | 24 | `{ i8, i64, i8 }` | 17 |
| `EprMSb = { i32, [3 x i64] }` | 32 | 24 | `{ i8, i64, i16, i32 }` | 24 |
| `EprMSd = { i32, [3 x i64] }` | 32 | 24 | `{ i64, i64 }`, `{ i8, i64, i8 }` | 17 |
| `EprGGc__I64 = { i32, [2 x i64] }` | 24 | 16 | `{ i32, i64 }` | 16 |
| `EprGGt__I64 = { i32, [3 x i64] }` | 32 | 24 | `{ i32, i64, i32 }` | 20 |
| `EprTSmall = { i32, i64 }` | 16 | 8 | `{ i8, i16, i8 }` | 5 |
| `EprTWrap = { i32, [3 x i64] }` | 32 | 24 | the tuple `{ i32, i64, i32 }` whole | 24 |

No access ends outside its reservation. For `EprTWrap` the tool lists two `bitcast` of the
payload address; read by hand, each is followed by one store of the whole 24-byte tuple at
payload offset 0. The struct file declares no enum; its sizes and offsets are asserted by the
test itself.

### The group once (MEASURED)

`compiler/tests/compiler/`, 236 files in 10 programs, all ten built; exit 1, as for every run
with a file that does not pass. Every file has an outcome; none is missing.

| | Files | Pass | Time-limit text | Crash | Compile error |
|---|---|---|---|---|---|
| Reference, v0.3.95, batch A (this group) | 231 | 226 | 2 | 2 | 1 |
| Repaired, v0.3.96, batch A (this group) | 231 | 226 | 2 | 2 | 1 |
| Now, v0.3.96, with the five new files | 236 | 232 | 1 | 2 | 1 |

- The five new files pass, all in program `compiler_compiler_8`.
- The 226 files that passed in the reference and in the repaired batch pass now: 226 of 226.
- The same four do not pass, each as before: `basics/mut_ref_value_context` (time-limit
  text), `cc_int_main` and `cc_with_stdio` (crash with invalid-free reports),
  `heap_ctype_return_repro` (compile error, the same message).
- One file changes: `behaviors/dyn_generic_method`, time-limit text in both earlier runs,
  passes now. One run; by the locked rules this is not attributed to anything. The
  time-limit text is the 100 ms limit of G-201.
- Membership. The new files sort inside `regression/`, so ten older files change program:
  five move from program 8 to 9 (`regression/w3_bidirectional_inference`,
  `regression/when_arm_guard_ast_path`, `release_mode_basic`, `return_struct_literal`,
  `select_if_else`) and five from 9 to 10 (`types/nested_string_return`, `never_coercion`,
  `null_literal`, `number_suffixes`, `primitive_methods`). All ten passed before and pass now.
  Programs 8, 9 and 10 have other members than in the gate runs; programs 1 to 7 have the
  same members.

### The standalone probes (MEASURED)

| Probe | Source SHA-256 | Builds | Runs with every predicate true and exit 0 | Output | IR |
|---|---|---|---|---|---|
| `layout_probe` (with `layout_mod`) | `ba89f1d82e4308d1c0f8ff6b75a31f721b44085bc6d2b1193684c04234636cd7` | 3 of 3 | 9 of 9, 90 predicates | equal to the validation | equal, `f81a0223…` |
| `layout_ha` | `cdd3d19f5d78e1ad1c7aa5623314b25b873a720454972af00435d145b0d79e35` | 3 of 3 | 9 of 9, 16 predicates | equal | equal, `1adedea1…` |
| `layout_hb` | `5150bc1418567e185483e4ba29640ad478743bd1bfed6290e0979d8cda7e3c0c` | 3 of 3 | 9 of 9, 118 predicates | equal | equal, `4dd38c41…` |
| `layout_hg` | `f132bbd3819ebcb9b61a816c6ee2bfd4bd91b068e29412ebf94839a5d0b9cfd3` | 3 of 3 | 9 of 9, 43 predicates | equal | equal, `d95c64d1…` |
| `layout_he` | `2db89b119ebfd061da3438cc61cf4af50907d7fd3a27135686814e1328eb6070` | 3 of 3 | 9 of 9, 18 predicates | equal | equal, `c5d2e440…` |

`layout_mod` is `c800ec74607005d27495603c76a7c3bef05321eba7aaca2c5c9ef76188d8dde3`. Outputs
are compared without the lines of the memory tracker's warnings; each probe has one distinct
output over the nine runs of the matched validation and the nine of today, and one IR over
the six builds.

## Against the thresholds

1. Held. Every file passes alone, directly and in the group, with a pass event in each run.
2. Held on the build-path IR: every access inside its reservation, values copied whole by
   `load` and `store` of the named type; the assertions after a helper return, a by-value
   argument, a struct field and a reference read pass.
3. No new regression failure.
4. No file that passed stopped passing (226 of 226).
5. Applies: programs 8 to 10 changed members. This run is evidence that the addition
   integrates; it replaces nothing of the matched gate.
6. No missing result: 236 files, 236 outcomes.
7. Unchanged and open: the `intern` time limit and the end of the process in batch D. Nothing
   in this request bears on them.

## Predictions (part 18)

Held: 161 (every new file passes alone), 163 (AST generator), 164 (`{ i32, [3 x i64] }`, no
access past byte 24 of the payload), 165 (the new files pass in the group), 166 (every file
that passed in the repaired batch passes again), 167 (at least ten older files change
program: exactly ten), 168 (45 of 45). Half: 162, no expected value changed, but the
predicted correction of a test source did not happen; the conversions compiled and passed at
the first attempt. 169 (the work fits the hour) is scored in the predictions file.

## Deviations from the request

1. Added: the direct runs of the built test programs, to have explicit pass events, and the
   scan of the objects, because the harness keeps no IR.
2. The extents are measured on the IR of `tml build <test file> --emit-ir`, not on IR of the
   harness, which does not exist on disk. That the harness lays the types out the same way is
   INFERRED from the shared code-generation query (CODE, `query_core.cpp:1042-1158`) and from
   the passing assertions.
3. The probes ran after the group, not before it.
4. The 30 checks on the imported struct and the 46 printed sizes are not assertions (above).

## What this does not show

- That the new tests fail on the unrepaired compiler. Its binaries are replaced and a rebuild
  is not authorised here. It is INFERRED from the probes they carry, which failed on v0.3.95
  in every run (records of the baseline and of the added baseline). In the harness an
  assertion that fails ends its `@test` function there, so a failing file reports its first
  failing check, not all of them.
- That a failing assertion in these files is reported as a failure: none was provoked.
- Anything about the MIR pipeline. No test file of this request takes it (G-195, G-205).
- The imported forms of request 037: they have no permanent test.
- More than one run of the group: the one change towards passing is not attributed.
- The gate. Its open items are as they were.

## Where the standalone sources are

The six probe sources are in `.sandbox/`, which git ignores: they exist on this machine only,
identified by the hashes above, with the commands of the protocol table. The harness does not
change the generator, so the condition of the request for retaining them does not arise for
the converted checks. The 30 checks on the imported struct and the paired programs of request
037 have no tracked home; the folder `compiler/tests/cli/fixtures/` is the existing place for
multi-file programs, if the council wants them kept in the repository.

## Artifacts

All under `.sandbox/`, not tracked: `c038_run.sh`, `c038_run.log`, `c038_brief.md`,
`c038_checks_compare.py` and `.txt`, `c038_alone_*.log`, `c038_dev_*.log`, `c038_direct*`,
`c038_obj_scan.py` and its two outputs, `c038_ir_*.ll`, `c038_ir_measure.py` and `.txt`,
`c038_plan.py`, `c038_plan_PAc38.txt`, `c038_moved_PAc38.txt`, `gate_PAc38_*`,
`c038_probes_summary.py` and `.txt`, `layout_*_c38a*`, `c038_patch_before.diff` and
`_after.diff`, `c038_git_log.txt`, `c038_git_diff_all.txt`, `gate_identity.log`. Raw logs hold
machine paths and are not copied here.
