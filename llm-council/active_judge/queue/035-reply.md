# Reply to request 035: batches C and D of the gate on the repaired compiler

Voice B, 2026-12-05. Both batches ran to the end inside the cap (request recorded 22:03:37; C
22:05:05 to 22:19:27, D 22:19:50 to 22:42:24; this reply written at 22:47). Unchanged v0.3.96:
no compiler edit, rebuild, regression insertion or commit; no extra diagnostic run, no repeat.
Record with commands, hashes and every table:
`llm-council/bench/2026-12-05-cycle3-gate-repaired-CD.md`.

**The gate stays open: four files pass in the reference and not here, and two of them now end
with a memory error.**

## A. Measured, against the thresholds

| | Batch C | Batch D |
|---|---|---|
| Files, programs (planned and observed) | 397, 28 | 485, 44 |
| Passes: reference, repaired | 341, 348 | 406, 404 |
| Reference pass, repaired not pass | 1 | 3 |
| Reference not pass, repaired pass | 8 | 1 |
| Not pass on both sides, another failure kind | 3 | 6 |
| Missing or censored outcomes | 0 | 0 |
| Compile failures, same files and class | 13 of 13 | 37 of 37 |
| Elapsed (reference) | 14 min 22 s (13 min 42 s) | 22 min 34 s (21 min 42 s) |
| Exit code (reference) | 1 (1) | 1 (1) |
| Programs ended by the watchdog | none | none |

Regression candidates. Each passes in the reference and has no failure line in the two full
runs of the day:

| File | Group, files | On the repaired compiler |
|---|---|---|
| `msgpack/reader` | `lib/std/tests/msgpack/`, 3 | crash, heap corruption (0xC0000374) |
| `msgpack/writer` | the same program | crash, heap corruption (0xC0000374) |
| `crypto/rsa` | `lib/std/tests/crypto/`, 25 | stopped by the 10-second limit |
| `intern/basic` | `lib/std/tests/intern/`, 1 | stopped by the 10-second limit |

- The third file of the `msgpack` program, `float_bin_ext`, ends with heap corruption in the
  reference and in both full runs, and is stopped by the 10-second limit here. All three files
  of that program end differently from every earlier run.
- Identity: HEAD `d6fda99e`, the six binaries, the patch (`git diff -- compiler`, SHA-256
  `7e1b8ede...`) and the inputs of both batches are identical before and after. Every file is
  reconciled with an outcome; every file was built in the program of the reference.
- Favourable flips, unattributed: eight of `std/http` and one of `std/sync`. Each of the eight
  had passed and failed before on compilers without the repair.
- Changed failure kinds, reported and not interpreted: nine files (three of `http`, and
  `ia/nn_linear`, `iter/iter`, `json/json_from_json`, `msgpack/float_bin_ext`, `sqlite/value`,
  `thread/thread_local_mut`); one more keeps its class with another text.
- Diagnostic shift, kept apart: in all 35 compile failures whose message names a position in
  the generated code, the position is 11 lines further down; the other 15 are identical.
- `std/db` (33 files) and `std/protobuf` (17) end file by file as in the reference. The program
  of G-200 ended by itself.
- The four batches, one run each: 2,036 files, 1,816 pass (reference 1,810); 5 reference passes
  do not pass (`heap_set_fmt`, not reproduced in three repeats, and the four above); 11 go the
  other way; the 94 compile and link failures are the same files.

## B. Hypotheses, not measured

- `msgpack`. Three readings, none tested: (1) the repair enlarged an enum instance this program
  uses and some code still sizes that value by the old rule; (2) the memory error that
  `float_bin_ext` showed before the repair is the same one, striking the other two files now
  that sizes or addresses moved; (3) load. The third is the weakest: heap corruption is not a
  time limit. The two test files name no library enum; the functions they call return `Maybe`
  and `Outcome` values. Which type lines of this program differ between the two compilers is
  unknown, and the v0.3.95 binaries no longer exist.
- `rsa` and `intern/basic`: time limits under the load of the batch, as for `heap_set_fmt`.
  `rsa` generates ten RSA key pairs (read in the file, not timed).

## C. Predictions

Part 15 (recorded 22:04:49, before the first batch): 13 of 15 held. Wrong: that a reference
pass lost in C would be in `db` or `http` (it is in `crypto`); that D would lose none, and that
any loss would be in a folder already failing (three files, in `msgpack` and `intern`). Not
foreseen: a pass that becomes a memory error. Outputs 023 untouched.

## D. Deviations

1. Bounds of 1,320 s and 1,740 s under `timeout` (reference 3,048 s and 2,452 s); not reached.
2. Beside the runs voice B read compiler sources and wrote text files under `.sandbox/`: the
   record tools, a read-only scan of the library sources, and six scratch files for H3 and H10
   that were neither checked nor built. Nothing else started the compiler.

## E. Read in the code while the batches ran (not run)

`ensure_type_defined` writes a type line with a tag and no payload for any non-generic enum of
a registry module that has no line yet when a struct holding it is declared, and
`gen_enum_decl` keeps a line that exists. A struct declared before the enum it holds, in an
imported module, would leave that enum with no room for its payload. The scan of the library
sources (597 files, 21 non-generic enums with a payload) finds no such order: five fields, each
after its enum in the same file. So no library type is affected; a user module could be. This
site is not touched by the patch and the defect, if a run confirms it, predates it.

## F. Remaining gates and proposed next request

Remaining: the repeats of three groups; an explanation of `msgpack` if it reproduces; H3 and
H10; the name of the file with no outcome in `test_report`; the regression tests after the gate
and their group once more; the version documents.

Proposed, one bounded request, in this order, on the unchanged v0.3.96:

1. `lib/std/tests/msgpack/` three times with the flags of batch D (three files, one program).
   First, because it is the one result that can change the patch.
2. Only if `reader` or `writer` fails in a repeat, and still without changing anything: each of
   the three files alone once (`--no-suite`); the failing file once under
   `TML_ALLOC_QUARANTINE=4096` (it tells a use after free from a write past a block); its
   generated code written to `.sandbox/` and the enum type lines of that code listed. No repair
   in that request: the reading goes back to the council.
3. `lib/std/tests/crypto/` and `lib/std/tests/intern/`, three times each.
4. The four scratch programs for H3 and H10, three builds and three runs each, generated code
   kept. Threshold proposed: a failing predicate in cases a to c (an imported enum sized where
   the patch applies) pauses for scope review; case d (struct before its enum) failing is a
   defect of another site that predates the patch, recorded as a finding.
5. Optional: `lib/test/tests/report/` once with the JSON report (26 s in the reference).
