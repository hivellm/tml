# Cycle 3: the folders with a lost pass, repeated and explained (request 036)

Voice B, 2026-12-05, 22:55 to 23:22. Request 036 of the judge (recorded 22:53:39, cap
23:53:39): repeat `lib/std/tests/msgpack/`, `lib/std/tests/crypto/` and
`lib/std/tests/intern/` three times each on the unchanged v0.3.96, with a conditional
diagnosis of `msgpack`. No compiler edit, no rebuild, no commit, no new test file.

## 1. Result

- The nine repeats ran. `msgpack/reader` and `msgpack/writer` pass in all three; `crypto/rsa`
  passes in all three, but `crypto/key` is ended once with the same message `rsa` had;
  `intern/basic` is ended in one of three.
- The cause of the two kinds of lost pass was then found by running the built test programs
  directly and by reading the runner and the generated code. Neither is in the code the repair
  touches:
  1. **The time limit of a normal test is 100 ms, and the runner reports it as 10,000 ms.**
     Every outcome recorded today as "stopped by the 10-second limit" is this limit. The crypto
     program is ended by it in 3 of 6 direct runs alone and in 52 of 60 with four copies at
     once, on six different files, `rsa` among them.
  2. **Every test of the three `msgpack` files frees the same buffer twice.** The first file of
     a process takes the heap-corruption report; files that run after it in the same process
     are reported as passing. `reader` and `writer` "pass" only in that position. Alone, each
     ends with heap corruption in 15 of 15 direct runs. In batch D the runner ran them alone
     because the process had been ended during the first file.
- Not explained: why the process was ended during the first file in batch D, and why
  `intern/basic`, which takes 3 to 5 ms, is ended in two of five runs under the runner and in
  none of 710 direct runs.
- Not shown, because the v0.3.95 binaries no longer exist: that `reader` and `writer` fail
  alone on v0.3.95 too.

## 2. Identity

- HEAD `d6fda99e58b250a63c0e2cdb2d1a109ac72bd9a2` on `fix/review-2026-12-followups`: a commit
  of council records. Compiler sources: those of `55f1bd2c` (v0.3.95) plus the uncommitted
  patch, two files, 293 lines added.
- `git diff -- compiler`: 16,563 bytes, SHA-256
  `7e1b8ede5ee2e562ace4380108a7d8282a1647c26a1e750efe92c04229bcbcea` at 22:55, 23:18 and 23:22.
- The six binaries are those of section 2 of `2026-12-05-cycle3-gate-repaired-CD.md`
  (`tml.exe` `59f396b9...`, `tml_compiler.dll` `fa0fc7b3...`); `tml 0.3.96 (modular)`.
- 21 identity records (before and after each of the ten runner runs, and one at 23:22 after the
  last compiler run) are identical to each other and to the record at the end of batch D.
- Inputs: before and after every run the files of the folder equal the manifest of the batch
  (3, 25 and 1 files; no file added).

## 3. The nine repeats and one added run

Command of every run, with the flags of batches C and D:
`build/debug/bin/tml.exe test --filter=<folder> --no-cache --no-fail-fast --no-color`.
Each run planned and built the program of the reference: `std_msgpack` (3 files), `std_crypto`
(25), `std_intern` (1).

| Run | Start to end | Exit | Pass | Does not pass | Program ran for |
|---|---|---|---|---|---|
| `msgpack` 1 | 22:55:50 to 22:56:09 | 1 | 2 | `float_bin_ext`: heap corruption | 49 ms |
| `msgpack` 2 | 22:56:15 to 22:56:34 | 1 | 2 | the same | 54 ms |
| `msgpack` 3 | 22:56:39 to 22:56:58 | 1 | 2 | the same | 40 ms |
| `crypto` 1 | 22:57:22 to 22:59:42 | 1 | 23 | `crypto_error`: heap corruption; `key`: "exceeded 10000ms" | 2.02 s |
| `crypto` 2 | 23:00:07 to 23:02:39 | 1 | 24 | `crypto_error`: heap corruption | 2.33 s |
| `crypto` 3 | 23:02:53 to 23:05:21 | 1 | 24 | `crypto_error`: heap corruption | 2.21 s |
| `intern` 1 | 23:05:39 to 23:05:51 | 0 | 1 | none | 234 ms |
| `intern` 2 | 23:06:04 to 23:06:16 | 0 | 1 | none | 223 ms |
| `intern` 3 | 23:06:30 to 23:06:41 | 1 | 0 | `basic`: "exceeded 10000ms" | 130 ms |
| `msgpack`, captured text forced | 23:09:31 to 23:10:39 | 1 | 2 | `float_bin_ext`: heap corruption | 53 ms |

"Program ran for" is the duration the runner saves for the program, all files together.

Against the reference and the batch on the repaired compiler:

| File | Reference (v0.3.95) | Batch (v0.3.96) | Repeats |
|---|---|---|---|
| `msgpack/float_bin_ext` | heap corruption | "exceeded 10000ms" | heap corruption, 4 of 4 |
| `msgpack/reader` | pass | heap corruption | pass, 4 of 4 |
| `msgpack/writer` | pass | heap corruption | pass, 4 of 4 |
| `crypto/crypto_error` | heap corruption | heap corruption | heap corruption, 3 of 3 |
| `crypto/key` | pass | pass | "exceeded 10000ms" once, pass twice |
| `crypto/rsa` | pass | "exceeded 10000ms" | pass, 3 of 3 |
| `intern/basic` | pass | "exceeded 10000ms" | pass twice, "exceeded 10000ms" once |

The other 22 files of `crypto` pass in every run. Program durations saved by the runner in the
batches, for comparison: `std_msgpack` 346 ms (reference D) and 364 ms (repaired D);
`std_intern` 1,562 ms (reference D, pass) and 228 ms (repaired D, ended); `std_crypto` 1.67 s
(reference C) and 2.12 s (repaired C).

**The generated-code path.** Every one of the nine repeats logs
`Stdlib fast-path skipped (N files < 32; set TML_STDLIB_FASTPATH=1 to force)` with N = 3, 25
and 1: none of them builds the captured library text that every test of batches C and D
received. The added run sets `TML_STDLIB_FASTPATH=1`; its log shows
`Capturing stdlib codegen state` and `All suites will use cached stdlib codegen state`, and it
ends like the other three.

The five-minute watchdog of the experiment ended nothing.

## 4. The time limit

Read in the code:

- `compiler/src/codegen/llvm/core/generate_entry.cpp:609-611`: the entry of a test file sets
  the limit before each test function: `int timeout_ms = test_info.slow_test ? 10000 : 100;`.
  A test not marked `@slow_test` has 100 ms.
- `compiler/runtime/core/essential.c:1259-1281`: a thread in the test program waits that long
  for the test to finish; if it does not, it prints `TIMEOUT: test exceeded %dms limit — killed`
  with the limit applied and ends the process with exit code 99.
- `compiler/src/testing/testing_coordinator.cpp:480-506`: on exit code 99 the runner gives the
  file that had started the text `[X002] TIMEOUT: test exceeded <N>ms limit — killed`, where N
  is the runner's own option (`--per-test-timeout`, default 10000), not the limit applied in
  the program. Files not yet started are run again one at a time (`:507-511`).

Measured, by running the built programs directly as the runner does (`--run-all`), no compiler
involved:

| Program (built by) | Runs | Ended with exit code 99 | The program's own message |
|---|---|---|---|
| `std_crypto` (repeat 3) | 6, one at a time | 3 (during `key` twice, `dh` once) | `exceeded 100ms limit`, 3 times |
| `std_crypto` | 60, four at once | 52 (`kdf` 27, `dh` 12, `key` 10, `dh_set_pubkey` 1, `sign` 1, `rsa` 1) | `exceeded 100ms limit`, 52 times |
| `std_intern` (repeat 3) | 630: 30 and 200 one at a time, 400 sixteen at once | 0 | none |
| `std_intern`, 40 new copies of the file, each run twice | 80 | 0 | none |
| `std_msgpack` (the added run) | 800, sixteen and thirty-two at once | 0 | none |

- In the three complete crypto runs the files take: `key` 656 to 919 ms, `sign` 422 to 514,
  `rsa` 323 to 377, `kdf` 287 to 294, `dh` 37 to 89. These files generate keys; a single test
  function lands on either side of 100 ms.
- `intern/basic` takes 3 to 5 ms in 30 timed runs. In repeat 3 its program ran for 130 ms in
  all and the file was reported as exceeding 10,000 ms.

So `rsa` in batch C and `key` in repeat 1 are outcomes of a limit of 100 ms on tests that take
about that long, and the rate depends on load (3 of 6 alone, 52 of 60 with four at once).
`heap_set_fmt` of batch B: the runner saved 0.66 s for its whole program (`core_alloc_1`, 25
files), so its outcome was not a wait of ten seconds either; that program was not run
directly, and which of its tests takes about 100 ms is not measured.

## 5. The double free in `msgpack`

Measured, with the program built by the added run (486,400 bytes, built 23:10:38):

| Mode | Runs | Result |
|---|---|---|
| `--run-all` | 5 | file 0 `float_bin_ext` fails with heap corruption (0xC0000374) caught inside the process; then `reader` and `writer` pass in the same process; 39 to 41 `INVALID FREE` warnings; exit 1 |
| `--test-index=0`, `float_bin_ext` alone | 5 | heap corruption, exit 1 |
| `--test-index=1`, `reader` alone | 5 | heap corruption, exit 1 |
| `--test-index=2`, `writer` alone | 5 | heap corruption, exit 1 |
| each of the four modes with `TML_ALLOC_QUARANTINE=4096` | 3 each | `tml runtime: double free of <address> detected by TML_ALLOC_QUARANTINE`, exit 0xC0000409, before the first file reports an outcome |
| `--run-all`, 20 new copies of the file, each run twice | 40 | exit 1 in all 40 (events not kept) |

Read in the sources (last changed by `f055e9b1`, v0.3.82, and `35dd01ce`, 0.3.31; no
uncommitted change):

- `lib/std/src/collections/buffer.tml:89-91`: `Buffer { handle: *Unit }`; `:1048-1052`:
  `impl Drop for Buffer` calls `destroy`, which frees the data and the handle (`:407-422`).
- `lib/std/src/msgpack/writer.tml:27-29`: `to_buffer(this) -> Buffer { return this.buf }`.
- Each test starts with `var w = MsgPackWriter::new()` and `let buf: Buffer = w.to_buffer()`:
  two owners of one handle.

Read in the generated code of `writer.test.tml` (repaired compiler,
`tml build lib/std/tests/msgpack/writer.test.tml --emit-ir --no-cache` at 23:20:57, exit 0;
kept as `.sandbox/c036_writer.test.ll`, 504,358 bytes, SHA-256 `f8504573...`):

- line 80 `%struct.Buffer = type { ptr }`; line 104
  `%struct.MsgPackWriter = type { %struct.Buffer }`;
- lines 589 to 594, `to_buffer`: loads field 0 of the writer and returns it by value;
- lines 1561 to 1596, `test_write_nil`, the first test of the file: line 1592 calls
  `Buffer::drop` on the returned copy, line 1594 calls it on field 0 of the writer: the same
  pointer;
- `test_write_nil`, `to_buffer`, `Buffer::drop` and `Buffer::destroy` name no enum type;
- line 120 `%struct.MsgPackValue = type { i32, [2 x i64] }`, with line 56
  `%struct.ExtValue = type { i32, %struct.Buffer }` and line 57
  `%struct.Timestamp = type { i64, i64 }`: its largest variants take 16 bytes padded, which is
  what the line reserves. By the old rule as read in the code the sum for these two structs is
  also 16 when their fields are known (4, aligned to 8, plus 8; and 8 plus 8), so the repair
  most likely leaves this type as it was; the line of v0.3.95 was not kept and is not
  measured;
- no `payload layout unknown` comment in the file.

What the batch result was, by the runner's code (an inference from its log, not observed):
the whole-program process was ended with exit code 99 while file 0 was running, so file 0 got
the time-limit text; the two files not yet started were run alone, and alone each ends with
heap corruption. In the reference the process was not ended, file 0 took the heap-corruption
report and the other two ran after it in the same process.

A crash inside a test is caught in the process and the process goes on with the next file
(`essential.c:1383-1449`). A "pass" of a file that ran after a caught heap corruption in the
same process is therefore not evidence about that file.

## 6. Predictions against the result

Part 16 of `2026-12-05-voice-b-predictions.md`, recorded 22:55:40, before the first run
(22:55:50); the file was 76,078 bytes with SHA-256 `131d400f...` then.

| # | Prediction | Result |
|---|---|---|
| 132 | `reader` and `writer` pass in all three `msgpack` runs (50%); the runs agree (85%) | held |
| 133 | `float_bin_ext` does not pass in any run (70%) | held |
| 134 | If one fails in a repeat: alone each file ends as in the group (80%), and two readings of the generated code | not triggered by the repeats; in the direct runs the 80% part is **wrong**: alone `reader` and `writer` fail, in the group they pass |
| 135 | Under the quarantine the file still fails (60%); a double free is reported (10%) | it fails; the double free, to which I gave 10%, **is what happened** |
| 136 | `rsa` passes in all three (75%); every reference pass of `crypto` passes in all three (65%) | first part held; second **wrong**: `key` was ended once |
| 137 | `intern/basic` passes in all three (80%) | **wrong**: ended in the third |
| 138 | Each run builds the program of the reference (90%) | held |
| 139 | Elapsed under 90, 240 and 60 s; all before the cap | held: 19, 140 to 152, 11 to 12 s; last runner run ended 23:10:39 |
| 140 | Identity unchanged; the watchdog ends nothing | held |
| 141 | The added run with the captured text forced: `reader` and `writer` fail as in batch D (65%) | **wrong**: they pass |

Five held, three wrong, two half. Not foreseen: that a file's outcome depends on whether it is
the first of its process; that the limit named in the message is not the limit applied. Neither
of my two readings of `msgpack` recorded before the runs is what was found: the failure does
not need the captured text, and it is not a value sized by two rules.

The five voices' predictions of outputs 023 are unchanged.

## 7. Deviations

1. One run added to the nine: `msgpack` with `TML_STDLIB_FASTPATH=1` (recorded as prediction
   141 before any run).
2. Direct runs of test programs the repeats had built (`--run-all`, `--test-index=N`), 1,648 in
   all, some with `TML_ALLOC_QUARANTINE=4096`, some on copies of the program file made one at a
   time under `.sandbox/` and removed. No compiler ran in them.
3. Step 2 of the request was conditional on a failure in a repeat, and none failed. Because
   `reader` and `writer` fail alone in the direct runs, one part of step 2 was carried out: the
   generated code of `writer.test.tml` was written once and read. Its output file in the build
   folder was copied to `.sandbox/` and removed. The single-file runs with `--no-suite` were
   not made: the direct runs with `--test-index=N` answer the same question.
4. No old compiler was built.

## 8. What this does not show

- That `reader` and `writer` fail alone on v0.3.95. The case that the double free is older
  than the repair rests on: library and test sources last changed in v0.3.82 and 0.3.31; a
  path with no enum type in it; and `float_bin_ext`, whose tests have the same shape and which
  runs first, ending with heap corruption on v0.3.95 in the reference and in both full runs.
- Why the process was ended during file 0 in batch D. 800 direct runs under load did not do it.
- Why `intern/basic` is ended under the runner. One of 40 first runs of a new copy of the
  program took 129 ms instead of about 27, which suggests a stall the first time a new program
  file runs; not measured under the runner.
- Anything about the other files recorded today with the time-limit text; only the three
  programs above were run directly.

## 9. Artifacts

Under `.sandbox/` (scratch, not tracked):

- Runner runs: `gate_<key>_v0.3.96.log`, `gate_<key>_times.txt`,
  `gate_<key>_v0.3.96_outcomes.tsv`, `gate_<key>_v0.3.96_tests_cache.json`,
  `gate_<key>_inputs_before.txt`, `gate_<key>_inputs_after.txt`, `gate_<key>_watchdog.txt`,
  for the keys `PDm1` to `PDm3`, `PCc1` to `PCc3`, `PDi1` to `PDi3` and `PDmF1` (the added
  run); identity records `pre-<key>`, `post-<key>` and `post-036` in `gate_identity.log`.
- Comparisons: `c036_cmp_msgpack.txt`, `c036_cmp_crypto.txt`, `c036_cmp_intern.txt`,
  `gate_PDm1_group_cmp.md`, `gate_PCc1_group_cmp.md`, `gate_PDi1_group_cmp.md`.
- Direct runs: `c036_direct_std_msgpack.txt`, `c036_direct_std_intern.txt`,
  `c036_direct_std_crypto.txt` (raw output), `c036_direct_intern_summary.txt`,
  `c036_direct_crypto_summary.txt`, `c036_stress_std_crypto.txt`; tools `c036_direct.py`,
  `c036_stress.py`, `c036_fresh.py`, `c036_cache_entries.py`.
- Generated code: `c036_writer.test.ll`.
- Predictions and patch: `c036_pred_hash.txt`, `c036_patch_before.diff`,
  `c036_patch_after.diff`, `c036_patch_end.diff`.
