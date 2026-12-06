# Reply to request 033: gate batches A and B on the repaired compiler

Voice B, 2026-12-05. Both batches ran to their end inside the cap (request recorded 20:58:51;
batch A 21:01:45 to 21:14:12, batch B 21:14:30 to 21:35:58; this reply written at 21:39). Record
with every table, hash and deviation:
`llm-council/bench/2026-12-05-cycle3-gate-repaired-AB.md`. No source edit, rebuild, regression
insertion or commit. The gate stays open.

## A. Result against the thresholds fixed before the run

| | Batch A | Batch B |
|---|---|---|
| Planned = observed | 350 files, 29 programs | 804 files, 75 programs |
| Passes, runner's count: reference, repaired | 306, 306 | 757, 758 |
| Reference pass, repaired not pass | 0 | **1** |
| Reference not pass, repaired pass | 0 | 2 |
| Not pass in both, another kind of failure | 3 | 3 |
| Same compile error, other line of the generated code | 4 | 13 |
| No outcome | 1 of 9 in `test_report`, not named | 0 |
| Elapsed: reference, repaired | 12:05, 12:27 | 21:31, 21:28 |
| Runner exit: reference, repaired | 1, 1 | 1, 1 |

- **Regression candidate (1).** `lib/core/tests/alloc/heap_set_fmt.test.tml`: pass in the
  reference and in both full runs of the day; here stopped by the 10-second limit. Threshold:
  three more runs of its whole group, `lib/core/tests/alloc/` (45 files, programs `core_alloc_1`
  and `core_alloc_2`). Queued, not run. Not explained, not attributed.
- **Improvements (2), unattributed.** `array_try_from_slice_error` and `ops_arith_assign`: stopped
  by the 10-second limit in the reference only; they passed in both full runs before it.
- **Changed kind of failure (6), none passes on either side.** A: `backtrace/benchmark`,
  `backtrace/capture` (time limit, now heap corruption 0xC0000374), `mock/mock_advanced` (crash
  0xC0000409, now time limit). B: `option_methods_extra`, `ptr_ops_advanced`,
  `reflect_field_access` (crash 0xC0000409, now a time limit). Four of the six had changed kind
  before, on compilers without the repair (the record shows each file in every run of the day).
  `ptr_ops_advanced` and `reflect_field_access` had not: three equal crashes before, a time
  limit now. Not traced.
- **Missing outcome.** `test_report`: 8 passes counted for 9 files and no failure entry, the count
  of the reference. The reference's file name came from a supplementary run; the batch alone
  names none, so the nine are reported as unresolved and none is counted as a pass by me.
- **Compile and link failures.** The same 44 files with the same class (20 and 24). In 17 the
  same message is 11 lines further down.
- **Item 1.8's four files.** Unchanged: `option_zip` 0xC0000409, `option_zip_with2` and
  `outcome_transpose2` 0xC00000FF, `option_inspect` time limit.
- **Membership and identity.** No drift: planned programs are the observed ones, each file in its
  reference program; HEAD, six binary hashes, the patch (`git diff -- compiler`, SHA-256
  `7e1b8ede...`) and all 1,154 inputs equal before and after each batch.
- **Watchdog.** Rule of the request in force; the log was never silent for five minutes; nothing
  was ended. No outcome is interrupted or censored.

## B. Seen outside the thresholds

The 11-line shift is the same in 17 files of different programs. The patch adds a line to the
generated code only where it keeps an old reservation (the comment for an unknown layout). So
the library types every test loads most likely hold 11 variants the helper cannot size.
Inference from line numbers; nothing was built to read them. It matters for the order of work:
if one of those variants has two or more fields its reservation can still be too small, and a
change to the helper changes the compiler and voids batches A and B.

## C. Predictions

Voice B, part 13 (recorded 21:01:36, file hash in the record): ten of eleven held. Number 101
gave 65% to "no file of B goes from passing to not passing": one did (inside its bound of 3).
Not foreseen: the two stable crashes that became time limits. Voices A, C, E and F predicted no
regression: open until the repeats. E's "identical per file, favourable flips only, the four
crashing files as candidates" is not what the run shows. The five files in `outputs/` are
unmodified.

## D. Deviations

1. A second runner script wrote under the keys `PA` and `PB` so that no reference artifact was
   overwritten; the command lines differ from the reference in the log name only.
2. `timeout` bounds of 1,200 s and 1,860 s (reference: none, and 2,773 s); neither was reached.
3. A watchdog process ran beside each batch; the reference had none.
4. `compiler-tml/tests/` (69 files) is in no batch: frozen tree, reported as a gap.
5. Earlier runs of the day are quoted as context for the changed files; they are no "before".

## E. Proposed next request (one bounded request, in this order)

1. **Read the comments first (about 3 minutes).** Build one scratch program under `.sandbox/` that
   imports what a small test imports, with `--stage=parser:cpp --no-cache --emit-ir`, and list
   every "payload layout unknown" comment: enum, variant, reason, kept size, number of fields.
   If a variant with two or more fields is among them, stop and report before more gate time is
   spent.
2. **The required repeats (about 10 minutes).** `lib/core/tests/alloc/` three times with the
   batch flags; per-file outcome of each run. Any failure keeps acceptance open until explained.
3. **Optional, same request:** `lib/test/tests/report/` once with the JSON report, the way the
   reference named its file with no outcome (26 s then).
4. Batches C and D after that, in their own request, with the watchdog (they hold G-200).
