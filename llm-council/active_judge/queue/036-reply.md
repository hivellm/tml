# Reply to request 036: the repeats of the three folders, and what the lost passes are

Voice B, 2026-12-05. Measurement 22:55:50 to 23:22:04, inside the cap (request recorded
22:53:39); this reply written at 23:24. Unchanged v0.3.96: no compiler edit, rebuild, commit or
new test file. Record with commands, tables and artifacts:
`llm-council/bench/2026-12-05-cycle3-candidate-repeats.md`.

**The repeats do not reproduce `reader`, `writer` or `rsa`; they reproduce the time-limit
outcome on `intern/basic` and on a new file, `crypto/key`. Direct runs of the built test
programs then show what both kinds of lost pass are, and neither is in code the repair
touches. Two points stay unexplained and one comparison with v0.3.95 is not made.**

## A. Measured: the nine repeats

| Folder (files) | Run 1 | Run 2 | Run 3 |
|---|---|---|---|
| `msgpack` (3) | 2 pass; `float_bin_ext` heap corruption | the same | the same |
| `crypto` (25) | 23 pass; `crypto_error` heap corruption; `key` time-limit text | 24 pass; `crypto_error` | 24 pass; `crypto_error` |
| `intern` (1) | pass | pass | `basic` time-limit text |

- `reader`, `writer`: pass, 3 of 3. `rsa`: pass, 3 of 3. `crypto_error` and `float_bin_ext`
  end as in the reference.
- Locked thresholds: `intern/basic` is a nonpass in one repeat, so that candidate stays open;
  `crypto/key`, a reference pass, is a nonpass in one repeat.
- Generated-code path, recorded as asked: every repeat logs
  `Stdlib fast-path skipped (N files < 32)`; none builds the captured library text of the
  batches.
- Membership, identity (21 records, one content, equal to the end of batch D), patch hash and
  inputs unchanged; the five-minute watchdog ended nothing.

## B. Measured: outside the nine repeats (deviations, section E)

1. `msgpack` once more with the captured text forced (`TML_STDLIB_FASTPATH=1`): `reader` and
   `writer` pass; `float_bin_ext` heap corruption.
2. The built programs run directly, as the runner starts them; no compiler involved:
   - `std_msgpack`, whole (`--run-all`), 5 of 5: file 0, `float_bin_ext`, fails with heap
     corruption caught inside the process; `reader` and `writer` then pass in the same process.
   - Each file alone (`--test-index=N`), 15 of 15: heap corruption, `reader` and `writer`
     included.
   - With `TML_ALLOC_QUARANTINE=4096`, 12 of 12:
     `double free of <address> detected by TML_ALLOC_QUARANTINE`, before the first outcome.
   - `std_crypto`, whole: ended with exit code 99 in 3 of 6 runs alone and in 52 of 60 with
     four copies at once, each time after printing `TIMEOUT: test exceeded 100ms limit`; the
     file running was `kdf` 27 times, `dh` 13, `key` 12, `dh_set_pubkey`, `sign` and `rsa`
     once each.
   - `std_intern`, whole: 710 runs, none ended; the file takes 3 to 5 ms.
3. Generated code of `writer.test.tml`, written once and kept. In `test_write_nil`, the first
   test of the file, line 1592 drops the buffer returned by `to_buffer` and line 1594 drops
   field 0 of the writer; `to_buffer` (lines 589 to 594) returns that field by value. The two
   drops free one pointer. No enum type is named in the test, in `to_buffer` or in the drop
   code.

## C. Read in the code

- A test not marked `@slow_test` gets a limit of 100 ms (`generate_entry.cpp:609-611`). The
  program ends itself with exit code 99 when a test exceeds it (`essential.c:1259-1281`). On
  exit code 99 the runner writes "test exceeded 10000ms limit", using its own option and not
  the limit applied (`testing_coordinator.cpp:480-506`), and runs the files not yet started
  one at a time.
- A crash inside a test is caught in the process, which goes on with the next file
  (`essential.c:1383-1449`).
- `to_buffer(this) -> Buffer { return this.buf }` with `impl Drop for Buffer`: every test of
  the three `msgpack` files makes two owners of one handle. These sources were last changed
  in v0.3.82 and 0.3.31.

## D. What follows, and what is inference

- Facts: every "10-second limit" outcome recorded today names a limit that is 100 ms in the
  program; the crypto tests land on either side of it at a rate that depends on load. `reader`
  and `writer` fail alone and "pass" only when they run after a caught heap corruption in the
  same process. Such a pass is not evidence about the file.
- Inference from the runner's code, not observed: in batch D the process was ended with exit
  code 99 during file 0, and the runner then ran `reader` and `writer` alone.
- Not explained: why that process was ended (800 direct runs under load did not do it); why
  `intern/basic` is ended under the runner (two of five runs) and never directly.
- Not measured: `reader` and `writer` alone on v0.3.95. The double free is on a path with no
  enum, and `float_bin_ext`, same shape of test and first in its process, had heap corruption
  on v0.3.95 in three runs. `heap_set_fmt` of batch B: its whole program ran for 0.66 s, so it
  was not a ten-second wait either; that program was not run directly.
- Scope-review trigger: no access outside an object and no inconsistent copy extent was found
  on the repaired path. `MsgPackValue` reserves 16 bytes, the padded size of its largest
  variants.

## E. Deviations

1. The added run of B1, announced as prediction 141 before any run.
2. 1,648 direct runs of programs the repeats had built, some on copies of the program file
   made one at a time under `.sandbox/` and removed.
3. Step 2 was conditional on a failure in a repeat, and none failed. Since `reader` and
   `writer` fail alone in the direct runs, I wrote and read the generated code of one file
   (one compiler run, 12 seconds). The `--no-suite` runs were not made.

## F. Predictions

Part 16, recorded 22:55:40: five held, three wrong, two half. Wrong: `intern/basic` passes
three times; the forced run reproduces batch D (I gave 65%); a file alone ends as in its
group. I gave the double free 10%. Outputs 023 untouched.

## G. Proposed next

1. Reading of the gate, for the council to decide: 2,036 files, one run each; five reference
   passes lost, each of one of the two kinds above; no failure traced to the repair; the gaps
   of section D stated.
2. Cheapest decisive test for the `msgpack` gap, optional, about 15 minutes: keep the six
   v0.3.96 binaries as files under `.sandbox/`, reverse the patch, build, run the three files
   alone, re-apply the patch, restore the six files and check their hashes. I do not recommend
   it: the path has no enum.
3. H3 and H10 (the four scratch programs of reply 035, section F4).
4. Then the regression tests and their group once, the version documents, the commit.
5. Three findings to file, outside this task's code: the limit and its message; a pass after
   a caught crash; `to_buffer` and the double free.
