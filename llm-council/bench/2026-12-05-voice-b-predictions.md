# Voice B: predictions recorded before the results (2026-12-05, 02:19)

Recorded while three measurements requested from the timing run are still
outstanding (rule 2 of `llm-council/active_judge/rules.md`). Baseline for all three:
`compiler/tests/compiler/int_literal_inference.test.tml`, debug compiler
v0.3.90, cold wall 10.7 s, IR generation 8.1-8.5 s
(`docs/analysis/general-review-2026-12/01-where-test-time-goes.md`, G-003).

## A. What the IR-generation time for the tiny file is made of

- Prediction: the test's own functions are under 5% of the IR lines produced;
  library code is over 90%. Total IR is between 15,000 and 30,000 lines.
- Prediction: emitting text is not what costs. At 8 s for about 20,000 lines
  the generator would be producing under 3,000 lines per second, so the time
  must be in work done per library function or per module (lookups, repeated
  parsing, re-checking), not in string output.
- Wrong if: the test's own code is more than 20% of the lines, or the IR is
  over 100,000 lines (then the volume alone explains the time).

## B. The edit loop (change one assertion in a small test, run again)

- Prediction: the second run costs at least 80% of a cold run of that file
  (about 8 s or more for a tiny file), because the changed file is regenerated
  in full, library bodies included.
- Wrong if: the second run takes under 4 s. That would mean library IR is
  already reused across edits, and the per-file cost matters only after a
  compiler rebuild.

## C. Library fast-path forced on, one tiny file

- Prediction, fast-path on: total wall between 35 s and 50 s (bootstrap of
  about 34 s, as the July document says), per-file IR generation under 2 s,
  IR between 3,000 and 8,000 lines.
- Prediction, fast-path off: same as the baseline (about 10.7 s).
- What it would mean: if per-file generation drops under 2 s once the bootstrap
  is paid, the lever is to pay the bootstrap once and keep it (in a long-lived
  process, or on disk), not a new execution engine.
- Wrong if: with the fast-path on, per-file IR generation stays above 4 s.
  Then the fast-path does not remove the cost and the cause is elsewhere.

## Position before the council round (hypothesis, not a decision)

1. No new execution engine. The measured cost is in front of the linker, and a
   VM would be a second implementation of the language.
2. In order of cost: stop re-hashing the unchanged compiler DLL on every call;
   use an optimised compiler build for the test loop; make library code be
   generated once and reused.
3. I expect (3) to be the large gain and the hard one.

---

## Correction and provenance (added 2026-12-05 02:43)

- The header first said 02:25. The file was written at 02:19:15 (file
  modification time, read at 02:31 before this edit). Header corrected; the
  predictions above are unchanged.
- Timing against the runs. When this file was written the timing run had
  already executed A (02:08), B (02:09-02:10) and a first C pair inside
  `.sandbox/` (02:10-02:11), but had not reported them: it had stopped on a
  usage limit, and its results reached voice B at about 02:35. The predictions
  were therefore written blind, not ahead in time. The C pair repeated from the
  repository root (02:23-02:24) ran after this file was written.

## Outcome of A, B and C

Sources: `.sandbox/perf_ir_tinyB.txt`, `.sandbox/perf_runs.log`,
`.sandbox/perf_fp_root_report.log`, and the timing run's final report.

| Prediction | Result | Verdict |
|---|---|---|
| A: test's own code under 5% of IR lines | 146 of 11,155 lines (1.3%) | held |
| A: library over 90% | 98.4% of function-body bytes | held |
| A: total IR 15,000-30,000 lines | 11,155 lines | wrong (too high) |
| A: the time is not string output | 64% of library time is 54 searches that each re-read 63 library modules (about 86 ms each) | held, and the cause is more specific than predicted |
| B: rerun after one edited assertion costs 8 s or more | 13.5 s (parse+check+IR 10.7 s), against 2.7-2.9 s unchanged | held |
| C: fast-path on, total 35-50 s | 43.3 s (bootstrap 39.5 s) | held |
| C: per-file IR generation under 2 s | 0.64 s | held, but see below |
| C: IR 3,000-8,000 lines | not recorded in that mode | not checked |
| C: fast-path off equals the baseline | 12.1 s | held |

C does not support the inference written under it. The fast-path state captured
no library function bodies in these runs ("Deferred bodies captured: 0 methods,
0 funcs; skipped (not AST-cached): 3283 methods, 1881 funcs across 187
modules"), and the same state makes `--suite=core/str` fail 31 of 33 tests. The
tiny file passes only because it needs no library body. The 0.64 s is the cost
of a file compiled against a broken state, not of a working fast-path.

## Part 2: predictions recorded at 02:43, before experiment E1

Made after seeing A, B, C and the two code reports, and before any run with the
workspace manifest repaired. No such run exists yet.

Claim under test: since commit 1683ae1b (2026-07-20) the root `tml.toml` fails
to parse (two or more consecutive comment lines after the last `[package]`
key), so the workspace registry is empty, so the compiler refuses to keep any
library module in its in-process AST cache.

E1 = move the five comment lines out from between `[package]` and
`[workspace]`, rebuild nothing, rerun the same workloads cold.

1. Fast-path bootstrap log: "Deferred bodies captured" goes from 0 to more than
   3,000 methods and more than 1,500 functions; skipped modules go to 0.
   Wrong if it still says 0 captured: then the mechanism is not the manifest.
2. `--suite=core/str` with the fast-path at its default (on, 33 files):
   compile errors fall from 24 to at most 2, and no "use of undefined value"
   error remains. Wrong if 10 or more such errors remain.
3. Tiny file, cold, fast-path off: wall falls from 10.7-12.1 s to 5.8-7.6 s.
   Wrong if it stays at 9.5 s or more: then the repeated parsing is not what
   the 4.7 s of searches cost.
4. `lib/std/tests/json/json.test.tml`, cold, fast-path off: 15.6 s becomes
   8.0-10.5 s.
5. `--suite=std/json` (23 files), cold, fast-path off: 107.0 s becomes 50-75 s.
6. `--suite=core/str`, fast-path on, total wall: 55-80 s (today 52-53 s with
   most files failing early; bootstrap stays near 40 s, and the files now do
   real work). Per-file work after the bootstrap: under 1.5 s on the median.
7. `--suite=core/str`, fast-path forced off, cold: not measured in today's
   state (I would expect 110-170 s there); with the manifest repaired I expect
   70-110 s. So the working fast-path should be 20-45% faster than off at 33
   files, bootstrap included. Wrong if it is under 10% faster, or slower.

Not part of E1, recorded now for later:

8. Current-source optimised compiler against the debug one, both with the
   manifest repaired, tiny file cold: 1.5x to 2.2x faster. Wrong under 1.3x.
9. Fixed cost per invocation (about 1.75 s between start and "cache loaded"):
   hashing the compiler DLL is 0.9-1.4 s of it; reading `tests.json` 0.2-0.6 s.
   Wrong if the hash is under 0.5 s.

Position after A, B, C (hypothesis, not a decision): still no new execution
engine. The order changes. First repair workspace discovery and make a manifest
that fails to parse an error instead of a silent fallback. Then measure again,
because every number in file 01 was taken in the degraded state.

## Outcome of part 2 (added 2026-12-05 03:19, after E1; the predictions above are unchanged)

E1 ran from 02:55 to 03:15. Complete record: `llm-council/bench/2026-12-05-e1-results.md`.

| # | Result | Verdict |
|---|---|---|
| 1 | 3,265 methods and 1,833 functions captured, no module skipped | held |
| 2 | `core/str`, fast-path on: 0 compile errors, no undefined value, 33 of 33 pass | held |
| 3 | Tiny, repaired, median of 3: 8.0 s (fresh original 12.6 s) | missed the range; the 9.5 s falsifier was not reached |
| 4 | `json.test.tml`, repaired: 13.8 s (fresh original 19.1 s) | missed |
| 5 | `std/json`, repaired: 59.4 s (fresh original 108.1 s) | held |
| 6 | `core/str`, fast-path on: 81.1 s; first file 4.4 s after the bootstrap | missed |
| 7 | `core/str`, off, repaired: 53.3 s (original 94.0 s); fast-path on is 52% slower than off | wrong |
| 8, 9 | not run | untested |

Three held, three missed, one wrong, two untested. The largest error is item 7: I expected the
working fast-path to be faster than no fast-path, and it is slower at 33 files.

## Part 3: correctness predictions for the parser repair (request 007), recorded at 03:24, before any build or validation run

The repair I intend: `SimpleTomlParser::skip_comment` consumes every consecutive comment line and
the whitespace between them, instead of one line. One function, used by every section parser.
No speed claim is made for this patch; the E1 timings belong to the comment relocation.

| # | Prediction | Wrong if |
|---|---|---|
| 1 | Before the fix, with today's binary, `tml update` at the repository root (it only loads the manifest of the current directory) prints "Could not parse tml.toml" and exits 1 | it exits 0 |
| 2 | Before the fix, the new unit tests fail exactly where three or more comment lines follow a key or a section header inside one section (the original manifest text among them); cases with one or two comment lines already pass | a case with three or more consecutive comment lines passes before the fix |
| 3 | After the fix, every new unit test passes, and `tml update` at the root, with the manifest untouched, prints "No dependencies to update." and exits 0 | any new test fails, or the command still exits 1 |
| 4 | After the fix, manifest untouched, the fast-path bootstrap captures 3,265 methods and 1,833 functions and skips nothing, the same counts as E1 with the comments moved | zero captured, or either count differs |
| 5 | After the fix, manifest untouched, `--suite=core/str --no-fail-fast` with the fast-path on: 33 executed, 33 passed, no compile error | any test fails or is not executed |
| 6 | After the fix, manifest untouched, the tiny file with debug logging shows more than 1,000 "AST cache hit" lines (E1 with the comments moved: 1,591) | zero |
| 7 | The existing C++ unit-test binary (`tml_tests`) is not built in this tree and has not been for some time. I give it about a 60% chance of building within the hour; if it does not, the unit tests are written but not executed and that gate stays unmet | not applicable: this is a stated uncertainty |
| 8 | If `tml_tests` builds, the existing builder tests (`BuildConfigTest`, `DependencyResolverTest`, `BuildScriptTest`) pass as before | a test that passed before the fix fails after it |

## Outcome of part 3 (added 2026-12-05 03:50, after the repair; the predictions above are unchanged)

Complete account: `llm-council/active_judge/queue/007-reply.md`.

| # | Result | Verdict |
|---|---|---|
| 1 | Original binary, `tml update` at the root: "Could not parse tml.toml", exit 1 (at 03:24 and again at 03:46) | held |
| 2 | Original parser, 15 unit tests: 13 fail, 2 pass. The two-line case fails; one comment line passes; three comment lines inside an array pass | wrong: the defect starts at two lines, and by the letter of the falsifier the array case (three lines, passing) triggers it |
| 3 | Repaired parser: 15 of 15 pass; `tml update` exits 0 and prints nothing (the message is logged at a level the default hides) | held, with the printed message wrong |
| 4 | 3,265 methods and 1,833 functions captured, nothing skipped, in two runs | held |
| 5 | `core/str`, fast-path on, manifest untouched: 33 executed, 33 passed, no compile error, in two runs | held |
| 6 | 1,591 "AST cache hit" lines, in two runs | held |
| 7 | `tml_tests` does not build: it cannot be configured with the default toolchain, and past that its existing files do not compile. The new tests ran in a separate small binary | the 40% case |
| 8 | not testable: `tml_tests` does not build | untested |

Five held (one with a wrong detail), one wrong, one stated uncertainty that went the unfavourable
way, one untested.

Note added 2026-12-05 04:10, after the review (request 008): the verdict on prediction 2 stands,
but "the defect starts at two lines" holds between two keys and before the next section header
only. Directly after a section header the original parser coped with two comment lines and failed
from three, which is what prediction 2 said for every position.

## Part 4 — review of the repair (request 008): predictions for the original parser

Recorded in `.sandbox/r008_diff_matrix.py` before the run, one per sample manifest: whether the
original parser reads it or rejects it, from reading the code. 86 manifests, run with the original
and the repaired binaries through `tml update`.

- 84 of 86 right.
- Wrong: two comment lines at the end of a file with no final newline (predicted rejected; it is
  read, because the second comment runs into the end of input).
- Wrong: two comment lines followed by a line that starts with `=` under `[dependencies]`
  (predicted rejected; it is read, because the parser accepts an empty key and finds the `=` on
  the next line).

Both misses are inputs the original parser accepts and I expected it to reject. For the repaired
parser the only expectation recorded was the heading over the eleven malformed samples, "must stay
rejected". Ten are rejected; one (three comment lines, then `= "x"`) is read, for the empty-key
reason above. Complete account: `llm-council/active_judge/queue/008-reply.md`.

## Part 5: Cycle 3, three more enum probes, recorded at 16:32, before any of them was built

Written after reading the declaration rule (`compiler/src/codegen/llvm/decl/enum.cpp`), the two
multi-argument constructors (`expr/call_enum.cpp`) and the multi-field pattern (`control/when.cpp`)
on v0.3.95, and before the judge's first request of the cycle. What the reading shows: the
reserved payload is the plain sum of the declared field sizes; a constructor lays its arguments
out as the literal struct of the types of the ARGUMENT VALUES; a pattern lays them out as the
literal struct of the DECLARED field types. Three rules, and nothing makes the second equal the
third. The probes are `.sandbox/layout_hc.tml`, `layout_hd.tml` and `layout_he.tml`, each built
three times and run three times with the runner of Cycle 2.

| # | Probe | Prediction | Wrong if |
|---|---|---|---|
| 1 | Hc: `Pair { P(I64, I32), Zero }`, built as `P(n, 9i32)` with `n: I32` | The checker accepts it (60%) | stated uncertainty |
| 2 | Hc | If it compiles, the constructor stores through `{ i32, i32 }` and the pattern loads through `{ i64, i32 }` | the two literal struct types are the same |
| 3 | Hc | If it compiles, the control (typed literals) passes; the first field of the narrow case reads 38654705671 (7 + 9 x 2^32) and the second does not read 9 | the narrow case reads 7 and 9 |
| 4 | Hd: `Narrow { Q(I32, I32), Zero }`, built as `Q(x, y)` with `x, y: I64` | The checker accepts it (50%) | stated uncertainty |
| 5 | Hd | If it compiles, the constructor stores 16 bytes through `{ i64, i64 }` into the 8-byte payload of `{ i32, i64 }`; the pattern reads 5 for the first field and 0 for the second | the second field reads 6 |
| 6 | Hd | If it compiles, in a struct between two sentinels the sentinel before the enum reads 6 (60%); the sentinel after it is unchanged | stated uncertainty for the first half; wrong if the trailing sentinel changes |
| 7 | He: `Wrap { T((I32, I64, I32)), Zero }`, one field that is a tuple | It parses (80%). The type is emitted as `{ i32, [2 x i64] }`: the tuple rule adds 4 + 8 + 4 with no padding, and the tuple value is 24 bytes | the payload is `[3 x i64]` or larger |
| 8 | He | Read back where it was built, the third element of the tuple does not read 303 | it reads 303 in every run |
| 9 | He: `Small { S(I8, I16, I8), Zero }` | Emitted as `{ i32, i32 }`, 8 bytes; the fields are addressed through `{ i8, i16, i8 }`, so the third is byte 8 of an 8-byte value | the payload is 8 bytes or more |
| 10 | He | Read back where it was built, the third field of `Small` does not read 33 (70%) | stated uncertainty |
| 11 | He | In a struct between two sentinels, the sentinel after `Small` is unchanged; the sentinel before it has its lowest byte replaced by 33 (60%) | stated uncertainty for the second half; wrong if the trailing sentinel changes |

## Part 6: Cycle 3, the repair: layouts derived from the code and predictions, recorded at 16:56, before any new driver was written, built or run

Written while answering request 022 of the judge, which allowed reading only. Nothing was built
or run between part 5 and this part. The reading is
`docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md`. Layouts follow the
alignments of the datalayout line the compiler emits (`i8` 1, `i16` 2, `i32` 4, `i64` 8). "Today"
is the declaration rule of v0.3.95: field sizes added with no padding, then `i32` up to 4 bytes,
`i64` up to 8, `[N x i64]` above. "After" is a repair that reserves the padded extent of the
fields, keeps those three carriers and changes nothing else. Every enum below has a second,
empty variant. The box is `{ I64, E, I64 }` with a sentinel before and after the enum.

**Layouts.**

| Shape | Field offsets in the payload; extent | Type today | Type after | Size today, after | Box size and offset of the last sentinel: today, after |
|---|---|---|---|---|---|
| `Three`: `V(I32, I64, I32)`, the probe of Cycle 2, unchanged | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S1: `V(I8, I64, I8)` | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S2: `V(I8, I64, I16, I32)` | 0, 8, 16, 20; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S3, control: `V(I32, I64)` | 0, 8; 16 | `{ i32, [2 x i64] }` | unchanged | 24, 24 | 40 and 32, unchanged |
| S4: `X(I64, I64)` and `Y(I8, I64, I8)` | X: 0, 8; 16. Y: 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S5, generic: `G[T] { V(I32, T, I32), Empty }` as `G[I64]` | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S6, generic control: `G2[T] { V(I32, T), Empty }` as `G2[I64]` | 0, 8; 16 | `{ i32, [2 x i64] }` | unchanged | 24, 24 | 40 and 32, unchanged |
| `Wrap`: `T((I32, I64, I32))`, probe He | one field of 24 bytes | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| `Small`: `S(I8, I16, I8)`, probe He | 0, 2, 4; 6 | `{ i32, i32 }` | `{ i32, i64 }` | 8, 16 | 24 and 16, 32 and 24 |

**Predictions.** Numbers continue part 5.

| # | Case | Prediction | Wrong if |
|---|---|---|---|
| 12 | The enum probe of Cycle 2 after the repair | Its IR differs from the baseline IR in the line of `%struct.Three`, which becomes `{ i32, [3 x i64] }`, and in the two version lines if the version changes. In nothing else | another line differs: that calls for an explanation, it is not a failure by itself |
| 13 | The same | `Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40; 16 of 16 predicates pass in 9 of 9 runs | a predicate fails in any run |
| 14 | The same | Exit code 0 in 9 of 9 runs (85%). The only stores outside a value that the IR shows are the ones the repair brings inside; the cause of the crash was never located | stated uncertainty. If the crash stays: the layouts agree and a complete runnable repair is not shown |
| 15 | The struct controls of Cycle 2 after the repair | IR equal to the baseline's except the version lines; 90 of 90 predicates, exit code 0, 9 of 9 runs | anything else |
| 16 | S3 and S6 on the baseline compiler | Every predicate passes. They run first in their drivers, before any affected value is built | a control fails on the baseline |
| 17 | S1 on the baseline compiler | Type line `{ i32, [2 x i64] }`. The third field does not read back wherever a copy lies between the store and the load | the third field reads back in every stage and every run |
| 18 | S2 on the baseline compiler | The third and the fourth field do not read back | both read back in every stage and every run |
| 19 | S4 on the baseline compiler | `X` reads back; the third field of `Y` does not | the third field of `Y` reads back in every stage and every run |
| 20 | S5 on the baseline compiler | The instance is emitted with `[2 x i64]` and fails as `Three` does (85%): the generic rule is a copy of the non-generic one | the baseline line has `[3 x i64]` |
| 21 | S1 held in a box, baseline | The trailing sentinel is unchanged. The lowest byte of the leading sentinel is replaced by the third field's value (60%; assumes the stack layout seen in Cycle 2) | stated uncertainty for the second half; wrong if the trailing sentinel changes |
| 22 | Every new driver on the baseline compiler | The process ends with a crash, as the probe of Cycle 2 does (70%) | stated uncertainty |
| 23 | S1 to S6, `Wrap` and `Small` after a repair that covers non-generic and generic declarations and lays literal structs out with their padding | The type lines of the table; every predicate passes; exit code 0 | a predicate fails |
| 24 | `Small` after the repair | It grows from 8 to 16 bytes: its fields extend to 6 bytes and the carrier above 4 bytes is `i64` | it stays `{ i32, i32 }` and passes |
| 25 | Hf: a struct of five `I64` given as the value of a `when`, baseline | The fifth field does not survive, or a neighbour is overwritten (60%): the result slot of a `when` is 32 bytes | stated uncertainty: a path that sizes the slot from the result type may exist that I did not read |
| 26 | Hi: a non-generic enum `V(I32, I64, I32)` imported from a module next to the driver and held in a struct of the driver, baseline | The unit's type line for it has `[2 x i64]`, written when the imported module is declared (55%); `[3 x i64]` from the registry rule (25%); no payload at all (20%) | stated uncertainty |

Not predicted here: Hc and Hd keep the predictions of part 5.

## Part 7: Cycle 3, the added baseline (request 025): predicate by predicate, recorded at 17:20, after the type check of the drivers and before their first build

Request 025 of the judge locked the protocol at 17:08 and asked for reads through a reference
before and after a copy of the whole value. The two drivers were generated at 17:18:42 by
`.sandbox/c3_gen_drivers.py` and type-checked (exit code 0, nothing built, nothing run):

| Driver | Bytes | SHA-256 |
|---|---|---|
| `layout_hb.tml`, 118 predicates | 22862 | `694baba4ec81336f676d95aed0a9647c9cad1f281a558549f6ded311de94ce39` |
| `layout_hg.tml`, 43 predicates | 9552 | `0d115964828d77d3cb4b2da4fa40505bd5eead0dca5c057bcd1540a5c790f2d6` |
| `layout_he.tml`, 18 predicates, kept as written at 16:31 | 4441 | `2db89b119ebfd061da3438cc61cf4af50907d7fd3a27135686814e1328eb6070` |

Stages of each variant, all inside `main`, controls first: immediate; returned; passed; boxed
(the two sentinels, the fields read where they lie through a reference to the boxed field, the
fields read by value, the two sentinels again); read through a reference to a local; the local
copied whole to another local and read through a reference to the copy. What these predictions
add to part 6 comes from reading the IR of the probe of Cycle 2 again (not from a run): a
constructor writes into a temporary, and the temporary is then loaded and stored whole into the
local, so two copies lie between the constructor and the first read even in the "immediate"
stage; the temporaries are laid out next to each other in the frame of `main`.

| # | Case, on the baseline compiler | Prediction | Wrong if |
|---|---|---|---|
| 27 | Hb, the information lines | The four enums are 24 bytes; each box is 40 bytes with the enum at 8 and the last sentinel at 32 | another number |
| 28 | Hg, the information lines | The same numbers for both instances (85%, tied to prediction 20) | stated uncertainty |
| 29 | Hb, controls: predicates 1 to 18 (`Ctl`) and 76 to 93 (variant `X2` of `Sd`) | Pass in 9 of 9 runs | one fails in any run |
| 30 | Hb, `Sa` | The third field fails in the seven stages: 21, 24, 27, 32, 35, 40, 43. The leading sentinel fails before and after the read, 28 and 36, with the value 1229782938247303457, its lowest byte replaced by 33 (60%). The other 16 pass | the third field reads back in one stage in every run |
| 31 | Hb, `Sb` | The third and the fourth field fail in the seven stages: 46, 47, 50, 51, 54, 55, 60, 61, 64, 65, 70, 71, 74, 75. The leading sentinel fails, 56 and 66, with the value 1735453117371 (60%). The other 16 pass | either field reads back in one stage in every run |
| 32 | Hb, variant `Y3` of `Sd` | The third field fails in the seven stages: 96, 99, 102, 107, 110, 115, 118. The leading sentinel fails, 103 and 111, with 1229782938247303457 (60%) | as 30 |
| 33 | The read through a reference to the boxed field (Hb 32, 60, 61, 107; Hg 32) | Fails, and reads the low bytes of the trailing sentinel, which lies where the field is addressed: 34 for `Sa` and `Y3`, 8738 and 572662306 for `Sb`, 572662306 for `Gt` (55%: the match reads where the value lies; otherwise it copies the value first and reads next to the copy) | stated uncertainty for the values; wrong if the field reads back |
| 34 | The read through a reference to a local, before the source copies anything (Hb 40, 70, 71, 115; Hg 40) | Fails: the IR shows a whole-value load and store between the constructor's temporary and the local (80%) | stated uncertainty |
| 35 | Hg | 1 to 18 (`Gc`) pass. `Gt` fails as `Three` does: 21, 24, 27, 32, 35, 40, 43, and the leading sentinel, 28 and 36, with 1229782937960972591 (60%) | tied to prediction 20 |
| 36 | The exit of the processes | Hb and Hg end with exit code 21, the first failed predicate, and not with a crash (55% each). This revises prediction 22 (a crash, 70%) for these two drivers: in the probe of Cycle 2 the affected value is the first temporary of `main`, so its out-of-range store lands above the locals of `main`; here a control comes first. He: a crash (60%) | stated uncertainty |
| 37 | The three builds of each driver | The same IR text | the texts differ |
| 38 | The IR | Type line `{ i32, [2 x i64] }` for the four enums of Hb and the two instances of Hg. Fields addressed through `{ i8, i64, i8 }`, `{ i8, i64, i16, i32 }` and `{ i32, i64, i32 }`, whose last fields lie at bytes [24,25), [24,26) and [28,32), [24,28) of a 24-byte value; the controls through `{ i32, i64 }` and `{ i64, i64 }`, inside it | a line or a range differs |

## Outcome of parts 5, 6 and 7 on the added baseline (added 2026-12-05 at 17:40, after the runs of 17:19:43 to 17:22:46; the predictions above are unchanged)

The complete record is `2026-12-05-cycle3-added-baseline.md`, next to this file. Two notes on
what the predictions were recorded against:

- **Time.** Part 7 was written to this file at 17:19:35 (its heading rounds that to 17:20). The
  first build started at 17:19:43.
- **The drivers that ran are a second version.** `tml build` refused the first version of
  `layout_hb` and `layout_hg`, the files whose hashes are in the table of part 7 (a borrow
  error on the copy of a local one statement after a reference to it was passed to a call;
  `tml check` had accepted them). The second version was written at 17:21:04: the last stage
  copies a second value built by the same constructor call instead of the local of the stage
  before it. Predicate numbers and labels did not change. Hashes of the files that ran:
  `layout_hb.tml` `5150bc1418567e185483e4ba29640ad478743bd1bfed6290e0979d8cda7e3c0c`,
  `layout_hg.tml` `f132bbd3819ebcb9b61a816c6ee2bfd4bd91b068e29412ebf94839a5d0b9cfd3`. When the
  second version was written the nine runs of `layout_he` had finished and I had seen their
  exit code (3, no crash). No prediction was edited.

Results in one line each: `layout_hb` 84 of 118 predicates pass, exit code 21; `layout_hg` 34
of 43, exit code 21; `layout_he` 11 of 18, exit code 3; the same in 9 of 9 runs of each.

| # | Outcome | What was observed |
|---|---|---|
| 1 to 6 | not run | Hc and Hd were excluded by request 025 |
| 7 | held | `%struct.Wrap = type { i32, [2 x i64] }`; the driver builds |
| 8 | held | the third element reads 0, built-and-matched and boxed, 9 of 9 runs |
| 9 | held | `%struct.Small = type { i32, i32 }`, 8 bytes; fields through `{ i8, i16, i8 }`, the third at [8,9) |
| 10 | held | the third field reads 0 in both stages, 9 of 9 runs |
| 11 | held | the sentinel after `Small` is intact; the one before it reads 1229782938247303457, lowest byte 33 |
| 12 to 15 | not tested | no repair exists yet |
| 16 | held | `Ctl` (1 to 18), variant `X2` (76 to 93) and `Gc` (1 to 18) pass in 9 of 9 runs |
| 17 | held | type line as predicted; the third field of `Sa` fails in the seven stages |
| 18 | held | the third and the fourth field of `Sb` fail in the seven stages |
| 19 | held | `X2` reads back; the third field of `Y3` fails in the seven stages |
| 20 | held | `%struct.HgGt__I64 = type { i32, [2 x i64] }`; `Gt` fails as `Three` does |
| 21 | held | trailing sentinel intact; the lowest byte of the leading one is 33 |
| 22 | wrong | no driver crashes: exit codes 21, 21 and 3, the first failed predicate, in 27 of 27 runs |
| 23, 24 | not tested | no repair exists yet |
| 25, 26 | not run | Hf and Hi were excluded by request 025 |
| 27 | held | 24, 40, 8 and 32 for the four enums of Hb |
| 28 | held | the same numbers for `Gc` and `Gt` |
| 29 | held | 36 of 36 control predicates pass in 9 of 9 runs |
| 30 | held | 21, 24, 27, 32, 35, 40, 43 and 28, 36 fail, the other 16 pass; the sentinel reads 1229782938247303457 |
| 31 | held | the fourteen field predicates and 56, 66 fail, the other 16 pass; the sentinel reads 1735453117371 |
| 32 | held | 96, 99, 102, 107, 110, 115, 118 and 103, 111 fail; the sentinel reads 1229782938247303457 |
| 33 | half | the field does not read back (held). The values are not the bytes of the trailing sentinel (wrong): -42 and 60 for the two `I8` cases, 24396 and 32759 or 32758 for `Sb`, a value that changes from run to run for `Gt`. The alternative named in the prediction is what the IR shows: the match copies the value into a slot of its own and reads next to that slot |
| 34 | held | fails in every affected case and run; two whole-value copies lie between the constructor and the read |
| 35 | held | `Gc` passes; 21, 24, 27, 32, 35, 40, 43 and 28, 36 fail; the sentinel reads 1229782937960972591 |
| 36 | half | Hb and Hg end with exit code 21 and no crash (held). He does not crash either: exit code 3 (wrong) |
| 37 | held | one IR text for the three builds of each driver |
| 38 | held | the type lines and the byte ranges are the ones predicted |

What I had wrong:

- **The crash (22, and 36 for He).** I carried the crash of the probe of Cycle 2 over to
  every driver. None of the three reproduces it. The reason I gave in 36 for expecting no
  crash in Hb and Hg (a control is built first, so the first temporary of `main` is not an
  affected one) would have predicted a crash in He, whose first value is an affected one, and
  He does not crash. That reason is therefore not supported either. Why the probe of Cycle 2
  ends with a segmentation fault is as open as before.
- **Where a read through a reference reads (33).** I gave 55% to the match reading where the
  value lies. It never does in these programs: it loads the whole value through the pointer
  and stores it into its own slot first. The same holds for the stage I called "before
  copy": no stage reads a field of the storage the constructor wrote.

## Part 8: Cycle 3, reference batch A of the gate (request 026), recorded at 17:57, after the lists were reconciled and before the batch was started

What I had when I wrote this: the runner's own listing of the batch (350 files in 29
programs: 19 programs and 288 files of `compiler`, 8 and 30 of `test`, 2 and 32 of
`other`), and the per-file outcome of the same 350 files in the second full run
(`.sandbox/full_run_2.log`, started 12:55 on a tree shortly before v0.3.94): 37 did not
pass there (7 of `compiler`, 3 of `test/mock`, 27 of `other`). I have not run any of these
files on v0.3.95. Two things changed since that run and I cannot say what they do to
these files: the sources committed as v0.3.94 at 15:41 and the changes of v0.3.95 (the
command-line reader of `tml build` and `tml run`, 29 lines of the MIR generator). And the
32 files of `other` are grouped differently: then they sat in programs with the frozen
files and ran one program per file after a link failure; now 25 of them are one program
and 7 another.

39. The log names the 29 programs of the listing and no other, except one program per file
    for a group that does not link. 95%.
40. `other_1` does not link (seven of its files need the PostgreSQL client library) and its
    25 files are built one by one. 85%.
41. Files that do not pass: between 32 and 42 of 350. 80%. Central value 37.
42. At least 340 of the 350 files have the status (pass or not) they had in the second full
    run. 80%.
43. The four compile failures of the `compiler` folders stay: `heap_ctype_return_repro`,
    the two files of `compiler/tests/lint/` that are not tests, `thir/exhaustiveness`. 85%.
    The three crashes with invalid-free reports stay (`cli/doc_generation`,
    `cc_int_main`, `cc_with_stdio`). 75%: crash results move between runs.
44. The three files of `lib/test/tests/mock/` do not pass. 80%.
45. No file passes in the second full run and fails to compile here. 80%. Files that pass
    there and fail at run time here: 0 to 3. 70%.
46. The six files of `tools/ir_diff/tests/` do not pass, as before, but with other
    statuses than before for at least one of them, because they now share one program. 60%.
47. Wall clock of the batch: 8 to 16 minutes. 80%. (Reply 022 estimated 13 with the frozen
    files in.)
48. The runner's exit code is not zero. 99%.
49. Commit, sources, version and the six binary hashes are the same after the batch. 99%.

No prediction: which of these failures, if any, comes from the enum defect. A count of
failures does not say.

The other voices made no prediction of the reference batch itself. Their gate predictions
are about the comparison after the repair and are in
`llm-council/active_judge/outputs/023-enum-repair-boundary-predictions-<voice>.md`: A
(its pass, reject and incomplete thresholds), C ("No new reproducible regression is
predicted. Any newly failing previously passing file falsifies that prediction"), D
("Matched gates show no new reproducible failures, but existing broader crashes need not
disappear"), E ("zero confirmed pass to fail flips"; a flip counts as confirmed when it
fails at least two of three reruns; favourable flips possible for the four crashing files
of `lib/core/tests`), F ("regressions, if any, likely concentrate in enum-heavy AST-path
cases"). C and D also said that leaving the frozen files out changes the programs of
`other`: measured before this run (two programs here, five in an unfiltered run).

## Outcome of part 8 (added 2026-12-05 at 18:19, after the run of 17:57:05 to 18:09:10; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-A.md`. Of 350 files, 306
pass, 43 do not and one has no outcome recorded by the runner.

| Prediction | Outcome |
|---|---|
| 39. The 29 programs and no other, except one-file programs | held: 29 of 29, and 25 one-file programs of `other_1` |
| 40. `other_1` does not link | held |
| 41. Between 32 and 42 files do not pass | wrong: 43, and one more with no outcome |
| 42. At least 340 files keep the status of the second full run | held: 344 |
| 43. The four compile failures and the three invalid-free crashes of the `compiler` folders stay | held, both |
| 44. The three files of `lib/test/tests/mock/` do not pass | held: one crash, two timeouts |
| 45. No file newly fails to compile; 0 to 3 newly fail at run time | first part wrong: three files; second part held: three files |
| 46. The six files of `tools/ir_diff/tests/` do not pass, one at least with another status | held: `differ` went from a timeout to an access violation |
| 47. Wall clock 8 to 16 minutes | held: 12 min 5 s |
| 48. The runner's exit code is not zero | held: 1 |
| 49. Compiler identity unchanged | held |

What I had wrong, and did not see coming:

- I took the second full run as the picture of these files on v0.3.95. Three files of the
  test library that passed there do not compile here
  (`lib/test/tests/assertions/assertions.test.tml`, `minimal_assert.test.tml`,
  `lib/test/tests/coverage/coverage.test.tml`): `@assert_gt__I64` and `@assert_gte__I32`
  are undefined in the generated code. Nobody had run these files since the commits of
  15:41 and 16:13. I do not know the cause.
- I did not know that the runner's line "Skipped: 1" means a file without a result. The
  second full run printed it too and I read past it.
- My interval for the number of failing files was one too narrow.

## Part 9: Cycle 3, reference batch B of the gate (request 027), recorded at 18:25, after the identity and input checks and before the batch was started

Batch B is `lib/core/tests/`: 804 files, 60 groups, 75 programs. What I know before the
run: in the second full run (12:55, sources older than v0.3.94) 46 of these files did not
pass: 25 did not compile and 21 timed out or crashed. Batch A taught me that this picture is
not exact for v0.3.95 (37 became 43), so the intervals are wider than in part 8.

50. The log's first line says 804 tests in 75 suites, and the programs built are the 75
    planned and no other, except one-file programs of a program that does not build as a
    whole.
51. Between 40 and 56 files do not pass.
52. At least 788 of the 804 files have the status (pass or not) they had in the second full
    run.
53. At least 23 of the 25 files that did not compile in the second run do not compile here.
54. Between 0 and 6 files that passed in the second run do not compile here. The one file of
    `core/assertions` is the likeliest: I give it one chance in two, with an undefined
    `assert_*` value as in the three files of the test library in batch A.
55. Of the 21 files that timed out or crashed in the second run, at least 15 do not pass
    here, and at least 2 change class or pass.
56. Between 0 and 5 files that passed in the second run time out, crash or fail here.
57. The runner prints "Skipped" with a count between 0 and 2 (files with no result).
58. Wall clock between 30 and 45 minutes. The run is bounded to end by 19:11:30 so that the
    request's hour holds; I give one chance in five that the bound cuts it.
59. The runner's exit code is not zero.
60. The compiler's identity and the inputs are unchanged after the run.

## Outcome of part 9 (added 2026-12-05 at 18:50, after the run of 18:25:17 to 18:46:48; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-B.md`. Of 804 files, 757
pass and 47 do not; every file has an outcome.

| Prediction | Outcome |
|---|---|
| 50. 804 tests in 75 suites; the 75 planned programs and no other, except one-file programs | held: 75 of 75, and the 6 one-file programs of `core_reflect` |
| 51. Between 40 and 56 files do not pass | held: 47 |
| 52. At least 788 files keep the status of the second full run | held: 799 |
| 53. At least 23 of the 25 compile failures of the second run stay | held: 24 |
| 54. 0 to 6 files newly fail to compile; the file of `core/assertions` one chance in two | held: none; that file compiles and passes |
| 55. Of the 21 timeouts and crashes of the second run, at least 15 do not pass, at least 2 change class or pass | held: 19 do not pass; 4 change class, 2 pass |
| 56. 0 to 5 files newly time out, crash or fail | held: 3, all timeouts |
| 57. "Skipped" between 0 and 2 | held: 0 |
| 58. Wall clock 30 to 45 minutes; one chance in five that the bound cuts the run | wrong: 21 min 31 s; the bound was not reached |
| 59. The runner's exit code is not zero | held: 1 |
| 60. Compiler identity and inputs unchanged | held |

What I had wrong:

- The time. After part A I took four programs at a time as the machine's rate, and told
  the judge that parts B and D "may take 35 to 40 minutes". This run built 124.2 minutes
  of programs in 21.5 minutes, close to six at a time. My first estimate, made before
  part A, was 28 minutes and was the better one. I corrected an estimate on one sample.
- Prediction 54 held only because its interval starts at zero. The one-in-two guess for
  the file of `core/assertions` rested on the name of the functions it calls. It imports
  them from their module, which is the form that still compiles; I had not read the file.

## Part 10: Cycle 3, reference batch C of the gate (request 028), recorded at 18:54, after the identity and input checks and before the batch was started

Batch C is 17 modules of `lib/std/tests/`, `aio` to `http`: 397 files, 17 groups, 28
programs. What I know before the run: in the second full run (12:55, sources older than
v0.3.94) 52 of these files did not pass: 14 did not compile and 38 failed when run, 30 of
those by a crash. 27 of the 52 are in `std/http` and 10 in `std/db`. These two folders are
the ones whose results moved between identical runs earlier today (file 09, G-136; file
13, G-180 and G-181), and a rule of the literal repair was corrected after that run. So I
expect more movement than in parts A and B.

61. The log's first line says 397 tests in 28 suites, and the programs built are the 28
    planned and no other, except one-file programs of a program that does not build as a
    whole.
62. Between 38 and 66 files do not pass.
63. At least 367 of the 397 files have the status (pass or not) they had in the second
    full run.
64. At least 9 of the 14 files that did not compile in the second run do not compile here.
65. Between 0 and 3 files that passed in the second run do not compile here.
66. Of the 38 files that failed when run in the second run, at least 24 do not pass here,
    and at least 5 change class or pass.
67. Between 0 and 10 files that passed in the second run time out, crash or fail here.
68. `std/db`: between 5 and 14 of its 33 files do not pass. `std/http`: between 18 and 34
    of its 161.
69. The runner prints "Skipped" with a count between 0 and 2.
70. Wall clock between 11 and 22 minutes. The run is bounded to end by 19:45:00; I give one
    chance in twenty that the bound cuts it.
71. The runner's exit code is not zero, and the compiler's identity and the inputs are
    unchanged after the run.

## Outcome of part 10 (added 2026-12-05 at 19:14, after the run of 18:54:12 to 19:07:54; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-C.md`. Of 397 files, 341
pass and 56 do not (13 do not compile, 38 crash, 4 time out, 1 fails a check); every file
has an outcome.

| Prediction | Outcome |
|---|---|
| 61. 397 tests in 28 suites; the 28 planned programs and no other, except one-file programs | held: 28 of 28, and no other program |
| 62. Between 38 and 66 files do not pass | held: 56 |
| 63. At least 367 files keep the status of the second full run | held: 385 |
| 64. At least 9 of the 14 compile failures of the second run stay | held: 13 |
| 65. 0 to 3 files newly fail to compile | held: none |
| 66. Of the 38 run-time failures of the second run, at least 24 do not pass, at least 5 change class or pass | held: 34 do not pass; 9 change class, 4 pass |
| 67. 0 to 10 files newly time out, crash or fail | held: 8, all heap corruption |
| 68. `std/db` 5 to 14 of 33 do not pass; `std/http` 18 to 34 of 161 | held: 10 and 33 |
| 69. "Skipped" between 0 and 2 | held: 0 |
| 70. Wall clock 11 to 22 minutes; one chance in twenty that the bound cuts the run | held: 13 min 42 s; the bound was not reached |
| 71. Exit code not zero; compiler identity and inputs unchanged | held: 1; identical |

What this scoring is worth:

- All eleven held, with wide intervals. I had written that I expected more movement than
  in parts A and B and widened them for it. Two outcomes sit at the edge: `std/http` has
  33 failures against a limit of 34, and 8 files that passed at midday crash now against
  a limit of 10. Intervals this wide are hard to miss and say little about my judgement.
- The time estimate used the rate measured in part B, about six programs at a time, and
  was right: 83.3 minutes of builds in 13.7 minutes. One sample had misled me in part 9;
  two samples agree now.
- What I did not predict and should name: all eight files that passed at midday and do not
  pass now end with heap corruption, and 26 of the 38 crashes of this part are of that
  class. I predicted a count of files, not their class.
