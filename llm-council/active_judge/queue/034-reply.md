# Reply to request 034: the unknown-layout comments, then three repeats of `lib/core/tests/alloc/`

Voice B, 2026-12-05. Both steps done inside the cap (request recorded 21:42:17; first run
21:44:55, last run ended 21:56:03; this reply written at 22:03). Unchanged v0.3.96: no compiler
edit, rebuild, regression insertion or commit. Record with commands, hashes and every table:
`llm-council/bench/2026-12-05-cycle3-unknown-layouts-and-alloc-repeats.md`. The gate stays open.

## A. Measured facts

**Step 1, the comments.**

- No generated code of the gate runs is kept on disk.
- The scratch program of the request (`.sandbox/layout_notes_probe.tml`, the functions of
  `minimal_assert.test.tml` called from `main`; `tml build ... --stage=parser:cpp --no-cache
  --emit-ir`) holds **no** comment. A gate test run alone or in its group of four holds none
  either, and its compile error is at line 574, not at the 4934 of batch A: a run below 32 files
  skips the step that puts the captured library text in front of every test.
- With that step forced on for the same group, the error is at **line 4934, column 17, the
  position of batch A**, and the text holds **11 comments, all before it** (lines 423 to 543).
  The 11-line shift of the 17 compile errors is these 11 comments.
- All 11 give the helper's reason "no recorded field list" for a named type; each keeps 8 bytes.

| Enum instances | Variant | Fields | Named type | Its type in the same text |
|---|---|---|---|---|
| `Outcome__I8..U64__TryFromIntError` (8) | `Err` | 1 | `TryFromIntError`, an enum without data | `{ i32 }`, 4 bytes |
| `Outcome__Layout__LayoutError`, `Outcome__tuple_Layout_I64__LayoutError` | `Err` | 1 | `LayoutError`, a struct with no field | `{  }`, 0 bytes |
| `Maybe__T` | `Just` | 1 | `T`, a type parameter name | not defined |

- Field counts from the source: `Outcome` is `Ok(T)`, `Err(E)` and `Maybe` is `Just(T)`,
  `Nothing` (`compiler/src/types/builtins/types.cpp`, lines 82 and 94). **No commented variant
  has two or more fields; none has an unknown field count.** Threshold not met: step 2 ran.
- The reasons match the unchanged helper: its branch answers this for a named type that is absent
  from the generator's field table or present with an empty list.
- The 8 bytes kept cover the 0 and 4 bytes of the two real types; one field needs no padding.

**Step 2, the repeats.** `build/debug/bin/tml.exe test --filter=lib/core/tests/alloc/ --no-cache
--no-fail-fast --no-color`, three times.

| | Reference | Batch B, v0.3.96 | Repeat 1 | Repeat 2 | Repeat 3 |
|---|---|---|---|---|---|
| `heap_set_fmt` | pass | 10-second limit | pass | pass | pass |
| Other 44 files | pass | pass | pass | pass | pass |
| Elapsed | in batch | in batch | 2:01 | 2:05 | 2:05 |

- Programs in every repeat: `core_alloc_1` (25 files), `core_alloc_2` (20), each file in the
  program of the reference; library capture step on, as in the batch. Runner: 45 tests, 45
  passed, exit 0, three times. No missing or censored outcome; the watchdog ended nothing.
- HEAD `d6fda99e`, the six binary hashes, the patch (`git diff -- compiler`, SHA-256
  `7e1b8ede...`) and the 45 inputs: identical in seven identity records and six input checks.

## B. Hypotheses, not measured

- The stop of `heap_set_fmt` in the batch needs the load of the batch (40 programs of other
  folders were being built around it); the repeats ran the folder alone. The file's two tests set
  and read a `Heap[I32]` and use no enum. By the locked rule the three passes show the failure
  did not reproduce, not that the patch was unrelated.
- `Maybe__T` and `JoinHandle__T` are generic library types written out without type arguments,
  independent of the repair. Not examined.
- Comments can exist in the code of other tests; the 11 are those of the library text every test
  of a large run receives. In the 17 files with a known error position there is no other.

## C. Predictions

Part 14 (recorded 21:44:14, before the first build): all nine held, among them "exactly 11
comments before the error line", "the scratch program holds none" and "three passes". Not
foreseen: that a small run builds another text than a batch. Outputs 023 untouched and not
re-read.

## D. Deviations

1. Two sources the request does not name: the backend's switch `TML_DUMP_FAILING_IR` and the
   runner's `TML_STDLIB_FASTPATH=1`, on a group of four gate tests, because the scratch program
   and kept code could not answer. Four short runs beyond the scratch build, 11 s to 61 s each.
2. The repeats kept flags, inputs, grouping and machine, not the load of the batch.
3. Seen outside the request: `option_unit` passes alone and fails to compile inside its group.

## E. Remaining gates and proposed next request

Remaining: batches C and D on the repaired compiler; the comparison of item 1.8 (six groups, four
files); the regression tests after the gate and their group once more; H3; the version documents.

Proposed, one bounded request: batches C and D with the reference commands and flags, the
five-minute watchdog (C holds the program of G-200), file-by-file comparison with
`gate_C_v0.3.95_outcomes.tsv` and `gate_D_v0.3.95_outcomes.tsv`, the same thresholds. Reference
timing was 13 min 42 s and 21 min 42 s. Optional in the same request: `lib/test/tests/report/`
once with the JSON report, to name the file with no outcome (26 s in the reference).
