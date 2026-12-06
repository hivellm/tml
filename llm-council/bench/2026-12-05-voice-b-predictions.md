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

## Part 11: Cycle 3, reference batch D of the gate (request 029), recorded at 19:24, after the identity and input checks and before the batch was started

Batch D is the other 36 modules of `lib/std/tests/`, `ia` to `zlib`: 485 files, 36 groups,
44 programs. What I know before the run: in the second full run (12:55, sources older than
v0.3.94) 80 of these files did not pass: 38 did not compile and 42 failed when run, 28 of
those by a crash (14 with heap corruption). 16 of the 80 are in `std/protobuf` (of 17
files), 15 in `std/net`, 14 in `std/thread`, 9 in `std/ia`. Two of the 38 compile failures
were "Codegen timed out after 60s", and five of the run-time failures hit the 100 ms
limit of a single test (four TLS tests and one of thread parking). After part 10 I wrote
that wide intervals say little, so these are narrower and the main ones have a central
guess.

72. The log's first line says 485 tests in 44 suites, and the programs built are the 44
    planned and no other, except one-file programs of a program that does not build as a
    whole.
73. Between 68 and 90 files do not pass. Central guess: 78.
74. At least 462 of the 485 files have the status (pass or not) they had in the second
    full run. Central guess: 471.
75. At least 33 of the 38 files that did not compile in the second run do not compile
    here. I give one chance in three that one of the two "Codegen timed out" files
    compiles.
76. Between 0 and 2 files that passed in the second run do not compile here. Central
    guess: none.
77. Of the 42 files that failed when run in the second run, at least 32 do not pass here,
    and at least 7 change class or pass.
78. Between 1 and 8 files that passed in the second run time out, crash or fail here.
    Central guess: 4.
79. `std/protobuf`: between 13 and 17 of its 17 files do not pass. `std/thread`: between
    11 and 17 of its 34. `std/net`: between 11 and 19 of its 65.
80. The runner prints no "Skipped" line, or one with a count of 1. I give one chance in
    six of a count above zero.
81. Wall clock between 13 and 25 minutes. Central guess: 18. The run is bounded to end by
    20:05:00; I give one chance in twenty that the bound cuts it.
82. The runner's exit code is not zero, and the compiler's identity and the inputs are
    unchanged after the run.
83. A class, not a count: if any file that passed in the second run does not pass here,
    more than half of those files end with heap corruption (0xC0000374). Two chances in
    three.

## Outcome of part 11 (added 2026-12-05 at 19:48, after the run of 19:24:07 to 19:45:49; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-D.md`. Of 485 files, 406
pass and 79 do not (37 do not compile, 27 crash, 13 time out, 2 fail a check); every file
has an outcome.

| Prediction | Outcome |
|---|---|
| 72. 485 tests in 44 suites; the 44 planned programs and no other, except one-file programs | held: 44 of 44, and no other program |
| 73. Between 68 and 90 files do not pass; central guess 78 | held: 79 |
| 74. At least 462 files keep the status of the second full run; central guess 471 | held: 482 |
| 75. At least 33 of the 38 compile failures of the second run stay; one chance in three that a "Codegen timed out" file compiles | held: 37; one of the two compiles (`tcp_echo`) |
| 76. 0 to 2 files newly fail to compile; central guess none | held: none |
| 77. Of the 42 run-time failures of the second run, at least 32 do not pass, at least 7 change class or pass | held: 41 do not pass; 8 change class, 1 passes |
| 78. 1 to 8 files newly time out, crash or fail; central guess 4 | held at its lower edge: 1 |
| 79. `std/protobuf` 13 to 17 of 17 do not pass; `std/thread` 11 to 17 of 34; `std/net` 11 to 19 of 65 | held: 16, 14 and 14 |
| 80. No "Skipped" line, or a count of 1 | held: no line |
| 81. Wall clock 13 to 25 minutes, central guess 18; one chance in twenty that the bound cuts the run | held: 21 min 42 s; the bound was not reached |
| 82. Exit code not zero; compiler identity and inputs unchanged | held: 1; identical |
| 83. If any file newly fails, more than half of those end with heap corruption (two chances in three) | wrong: the one such file ends with a timeout |

What I had wrong:

- The class (83). In part C all eight newly failing files ended with heap corruption, and
  I carried that to this part. The one newly failing file here is a timeout. One sample
  set the expectation: the mistake of part 9 again, about another quantity.
- The amount of movement. I guessed that about fourteen files would change between
  passing and not passing since midday; three did. I had taken part C as the model for
  the rest of the standard library, and part C holds the two unstable folders.
- The rate. I guessed 18 minutes from six programs at a time; the run took 21.7 at about
  five at a time, with one program of `std/stream` taking 13 minutes by itself.

What held and was worth something: the central guess of the failing count, 78 against 79.

## Part 12: Cycle 3, one more pass of the six groups of item 1.8 and the four files alone (request 030), recorded at 19:54, after the identity, input and listing checks and before anything was started

The six groups are `compiler/compiler` (231 files), `core/option` (28), `core/result` (20),
`std/db` (33), `std/http` (161) and `std/protobuf` (17): 490 files in 23 programs, the
programs of the reference runs A to D by the runner's own listing. Same binaries, same
inputs: whatever differs from the reference is instability of the baseline and nothing
else. In the reference 418 of these files pass and 72 do not: 15 do not compile, 48
crash (32 with heap corruption), 6 time out and 3 fail a check. What I know about
repeats on one binary: `std/db` gave 10, 12, 7 and 7 failing files in four runs this
morning (G-136). I have no such repeat for `std/http`.

84. The log's first line says 490 tests in 23 suites, and the programs built are the 23
    planned and no other, except one-file programs of a program that does not build as a
    whole.
85. Between 60 and 84 files do not pass. Central guess: 72.
86. At least 474 of the 490 files have the status (pass or not) of the reference.
    Central guess: 482, eight files moving.
87. The 15 files that do not compile in the reference do not compile here, each with the
    same class, and no other file fails to compile. Nine chances in ten.
88. Of the 57 files that fail when run in the reference, at least 47 do not pass here,
    and at least 6 change class or pass. Central guesses: 52 and 10.
89. Between 1 and 9 files that pass in the reference time out, crash or fail here.
    Central guess: 4. More than half of them are in `std/http` or `std/db`.
90. None of the four files of item 1.8 passes in the group run.
91. Files that do not pass, by group: `std/http` between 28 and 38 (33 in the reference),
    `std/db` between 7 and 13 (10), `std/protobuf` 15 to 17 (16), `compiler/compiler`
    between 3 and 8 (5).
92. The runner prints no "Skipped" line. Five chances in six.
93. Wall clock between 14 and 22 minutes. Central guess: 17.5 (90.4 minutes of builds in
    the reference, five to six programs at a time). The run is bounded to end by
    20:27:00; I give one chance in twenty that the bound cuts it.
94. The runner's exit code is not zero, and the compiler's identity and the inputs are
    unchanged after the run.
95. The four files alone, three runs each, if time permits: at least 10 of the 12 runs do
    not pass, and a file that crashes ends with the same code in its three runs. I give
    one chance in four that some file passes alone at least once.
96. Each run of a file alone takes between 60 and 110 seconds.

## Outcome of part 12 (added 2026-12-05 at 20:24, after the group run of 19:54:40 to 20:17:54 and the runs of the four files alone of 20:18:20 to 20:20:58; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-repeat.md`. Of 490 files, 426
pass and 64 do not (15 do not compile, 43 crash, 3 time out, 3 fail a check); every file
has an outcome. 472 end as in the reference; 8 that did not pass there pass here, none
that passed there fails here, and 10 fail in another way. The four files alone crash in
12 of 12 runs.

| Prediction | Outcome |
|---|---|
| 84. The first line says 490 tests in 23 suites; the 23 planned programs and no other, except one-file programs of a program that does not build as a whole | held: 23 of 23, and no other program |
| 85. Between 60 and 84 files do not pass; central guess 72 | held: 64 |
| 86. At least 474 files keep the status (pass or not) of the reference; central guess 482, eight files moving | held: 482; the eight all moved from not passing to passing |
| 87. The 15 files that do not compile stay, each with the same class, and no other file fails to compile (nine chances in ten) | held |
| 88. Of the 57 files that fail when run in the reference, at least 47 do not pass and at least 6 change class or pass; central guesses 52 and 10 | held: 49 do not pass; 10 change class and 8 pass |
| 89. Between 1 and 9 files that pass in the reference time out, crash or fail here; central guess 4; more than half in `std/http` or `std/db` | wrong: none |
| 90. None of the four files of item 1.8 passes in the group run | held |
| 91. Do not pass: `std/http` 28 to 38, `std/db` 7 to 13, `std/protobuf` 15 to 17, `compiler/compiler` 3 to 8 | held: 30, 8, 15 and 3; the last two at the lower edge |
| 92. No "Skipped" line (five chances in six) | held |
| 93. Wall clock between 14 and 22 minutes, central guess 17.5; one chance in twenty that the bound cuts the run | wrong: 23 min 14 s. The bound did not cut it; a stuck test program held it for 6 min 52 s until it was ended by hand. Up to that program's start the run took 16 min 21 s |
| 94. Exit code not zero; compiler identity and inputs unchanged | held: 1; identical |
| 95. The four files alone: at least 10 of the 12 runs do not pass; a file that crashes ends with the same code in its three runs; one chance in four that some file passes alone at least once | half held: 12 of 12 do not pass and no file passes; `option_inspect` ends with two codes |
| 96. Each run of a file alone takes between 60 and 110 seconds | wrong: 9 to 10 seconds |

Nine held, three are wrong (89, 93, 96) and one is half wrong (95).

- 89, the direction. I expected files to move both ways, as between the midday run and
  part C, where eight files went from passing to heap corruption. Here every file that
  moved between passing and not passing moved to passing: eight, and none the other way.
  My count of moving files was right and my picture of them was not.
- 96, by a factor of eight. I took the cost of a run of one file from this morning's
  runs, about a minute. A run of one file uses the runtime archive already on disk and
  skips the capture of the library state. I did not check before predicting. The mistake
  reached the plan: twelve runs were budgeted at 24 minutes and took two.
- 93. The interval would have held without the stuck program. I gave odds for the bound
  cutting the run and none for a test program that neither ends nor is ended.
- 95. A crash code is not a property of a file: `option_inspect` gave two codes alone
  and a timeout in a group.

## Outcome of part 6 on the repaired compiler (added 2026-12-05 at 20:57, after the runs of 20:51:53 to 20:55:14; the predictions above are unchanged)

Request 032 of the judge: the five probe programs on the repaired compiler (v0.3.96, the patch of
request 031, uncommitted), three builds and three runs each, 45 runs. Record:
`llm-council/bench/2026-12-05-cycle3-matched-validation.md`. Predictions 16 to 22, 25 and 26 concern
the baseline compiler and were scored at 17:40; Hf and Hi (25, 26) were never built.

| # | Prediction | Result | Verdict |
|---|---|---|---|
| 12 | The IR of the enum probe differs from the baseline in the line of `%struct.Three`, which becomes `{ i32, [3 x i64] }`, and in the version lines; in nothing else | exactly that, in the three builds | held |
| 13 | `Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40; 16 of 16 predicates in 9 of 9 runs | 32, 48, 40; 16 of 16 in 9 of 9 | held |
| 14 | Exit code 0 in 9 of 9 runs (85%) | exit code 0 in 9 of 9; the baseline ended with a segmentation fault in 9 of 9 | held |
| 15 | Struct controls: IR equal to the baseline except the version lines; 90 of 90, exit code 0, 9 of 9 | exactly that | held |
| 23 | S1 to S6, `Wrap` and `Small`: the type lines of the table of part 6; every predicate passes; exit code 0 | `[3 x i64]` for `HbSa`, `HbSb`, `HbSd`, `HgGt__I64` and `Wrap`; `HbCtl` and `HgGc__I64` unchanged; `Small` is `{ i32, i64 }`; every predicate, exit code 0, 27 of 27 runs | held |
| 24 | `Small` grows from 8 to 16 bytes | 16 bytes, its box 32, the last sentinel at 24 | held |
| table | Sizes after the repair: 32 bytes, box 48, last sentinel at 40 for the 24-byte payloads; the controls unchanged | as printed by the programs (section 5) | held |

Six of six held, and the table of layouts. Nothing here was uncertain except prediction 14, and
one outcome does not measure its 85%. What part 6 did not predict and the repair as built adds:
the layouts the helper reports as unknown (reply 031, section C). No probe has one.

## Part 13: Cycle 3, batches A and B of the gate on the repaired compiler (request 033), recorded at 21:01, after the input check and before either batch was started

The repaired compiler is v0.3.96 (the patch of request 031, uncommitted; binaries of reply 031). The
reference is one run of each batch on v0.3.95: A, 350 files in 29 programs, 306 pass, 43 do not
(20 at compile or link, 14 crash, 6 time out, 3 fail), 1 has no outcome; B, 804 files in 75
programs, 757 pass, 47 do not (24 at compile, 16 crash, 7 time out). What is known about noise:
the second pass of six groups on the same binaries changed 18 of 490 files, none from passing to
not passing. What I do not know: how many enums of the libraries get a larger reservation, and
how many "payload layout unknown" comments the library IR receives. The voices' gate predictions
in outputs 023 are not touched. Numbers continue part 12.

| # | Prediction | Wrong if |
|---|---|---|
| 97 | A and B: the planned programs are the observed ones, 29 and 75, with the files of the reference | a program or a file differs |
| 98 | A: no file goes from passing to not passing (70%); at most 2 do | 3 or more do |
| 99 | A: between 0 and 4 files go from not passing to passing, all among the run-time failures (crash, timeout) | a file that did not compile passes, or 5 or more change |
| 100 | A: the 20 files that fail at compile or link are the same 20 with the same class; the file with no outcome has no outcome again | the set or a class changes |
| 101 | B: no file goes from passing to not passing (65%); at most 3 do | 4 or more do |
| 102 | B: between 0 and 6 files go from not passing to passing | 7 or more |
| 103 | B: the 24 files that fail at compile are the same 24 with the same class: the IR comment for an unknown layout breaks no build | the set or a class changes |
| 104 | B: the four files of item 1.8 still do not pass (75%); if one passes it is `option_zip` or `option_zip_with2`, which build a tuple inside `Maybe` | stated uncertainty |
| 105 | No test program has to be ended by the watchdog (90%) | stated uncertainty |
| 106 | Elapsed: A 10 to 15 minutes, B 19 to 26 minutes | outside either range |
| 107 | Totals: A 304 to 310 passing, B 755 to 763 passing | outside either range |

A file that passes in the reference and not here is run three more times with its whole group in
a later request; a file that fails there and passes here is not attributed to the repair without
repeats.

## Outcome of part 13 (added 2026-12-05 at 21:39, after the runs of 21:01:45 to 21:14:12 and 21:14:30 to 21:35:58; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-repaired-AB.md`. One run of each batch on the
repaired compiler, compared file by file with the reference.

| # | Result |
|---|---|
| 97 | held: 29 and 75 programs, every file in the program of the reference |
| 98 | held: no file of A goes from passing to not passing |
| 99 | held: none goes the other way either |
| 100 | held: the same 20 files with the same class; `test_report` again has one file with no outcome, which the batch alone does not name |
| 101 | the 65% case did not happen: `lib/core/tests/alloc/heap_set_fmt.test.tml` passes in the reference and is stopped by the 10-second limit here; inside the bound of 3 |
| 102 | held: 2 (`array_try_from_slice_error`, `ops_arith_assign`), both stopped by the 10-second limit in the reference only |
| 103 | held: the same 24 files with the same class |
| 104 | held: the four files do not pass, each with the reference's kind of failure |
| 105 | held: the watchdog ended nothing |
| 106 | held: 12 min 27 s and 21 min 28 s |
| 107 | held: 306 (the runner's count) and 758 |

Not foreseen:

- `ptr_ops_advanced` and `reflect_field_access` crashed with 0xC0000409 in three runs before the
  repair and are stopped by the 10-second limit here. I expected the failing files to keep their
  kind of failure or to move the way they had moved before.
- In 17 of the 44 compile failures the same message sits 11 lines further down. I had written
  that I did not know how many "payload layout unknown" comments the library code receives; the
  shift suggests 11 in the types every test loads. That is a reading of line numbers, not a
  measurement.
- I gave no number for files of A that fail in another way: three did, and the day's earlier logs
  show each of them changing before the repair.

## Part 14: Cycle 3, the unknown-layout comments and three repeats of `lib/core/tests/alloc/` (request 034), recorded at 21:44, before any program was built or run for it

Compiler: v0.3.96 as in part 13, unchanged. What I know: 17 compile errors of batches A and B
report their message 11 lines further down than in the reference, in files of different
programs; the patch adds a line only where it keeps an old reservation. `heap_set_fmt` passed in
the reference and in both full runs and was stopped by the 10-second limit once, in batch B on
the repaired compiler; its two tests set and read a `Heap[I32]` and use no enum of their own; two
other files of batch B were stopped by the same limit in the reference only. What I do not know:
which enums the comments name, whether a plain `tml build` of a scratch program loads the types
a test run loads, and how a test of the group behaves when the group runs alone, under less
load than inside the batch. The voices' gate predictions in outputs 023 are not touched. Numbers
continue part 13.

| # | Prediction | Wrong if |
|---|---|---|
| 108 | No generated code of the gate runs is kept on disk: the inspection needs a new build | a kept file of a gate test is found |
| 109 | The generated code of a gate test that fails to compile holds "payload layout unknown" comments, and exactly 11 of them stand before the line of the error (80%) | another count, or none |
| 110 | The scratch program built with `tml build` holds fewer comments than the gate test, possibly none: it loads fewer library types (60%) | it holds the same comments |
| 111 | At least 8 of the comments of the gate test give the reason "no recorded field list" for a named type; none gives a union, a packed or SIMD type, or an alignment above 8 (70%) | another reason dominates |
| 112 | None of the commented variants has two or more fields (65%); if one has, it holds a named type declared after the enum in the same unit | stated uncertainty |
| 113 | `heap_set_fmt` passes in all three repeats of its group (80%); it fails in all three with 10%, and is mixed with 10% | stated uncertainty |
| 114 | The other 44 files of the group pass in every repeat (90%) | one of them does not pass in some repeat |
| 115 | Each repeat builds the two programs of the batch, `core_alloc_1` with 25 files and `core_alloc_2` with 20, and takes between 1.5 and 5 minutes | another grouping, or a time outside the range |
| 116 | The watchdog ends nothing (95%) | stated uncertainty |

Three passes of `heap_set_fmt` will show that the failure did not come back; they will not show
that the patch had no part in it, because the group alone runs under less load than the batch.

## Outcome of part 14 (added 2026-12-05 at 22:03, after the runs of 21:44:55 to 21:47:28 and the three repeats of 21:49:09 to 21:56:03; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-unknown-layouts-and-alloc-repeats.md`.

| # | Result |
|---|---|
| 108 | held: nothing of the gate runs is kept on disk |
| 109 | held: 11 comments before the line of the error, in the text built the way the gate builds it (error at line 4934, the position of batch A) |
| 110 | held: the scratch program holds none |
| 111 | held: 11 of 11 give "no recorded field list" for a named type |
| 112 | held: every commented variant has one field (ten `Err(E)` of `Outcome`, one `Just(T)` of `Maybe`) |
| 113 | held: `heap_set_fmt` passes in the three repeats |
| 114 | held: the other 44 files pass in every repeat |
| 115 | held: `core_alloc_1` with 25 files and `core_alloc_2` with 20; 2 min 01 s, 2 min 05 s, 2 min 05 s |
| 116 | held: the watchdog ended nothing |

Not foreseen:

- A small run does not build the text of a large one. The library text is put in front of a
  test only when the run has 32 files or more, so the same test fails at line 574 in a small run
  and at line 4934 in a batch. I had expected "fewer library types", not another text; the first
  three sources I tried were empty for that reason.
- `Maybe__T`, an instance named after a type parameter, in the library text.
- `option_unit` compiles and passes alone and fails to compile inside its group.

All nine held, which says little: the numbers I gave were between 60% and 95%, and the two I was
least sure of (110, 112) are the ones the request turned on.

## Part 15: Cycle 3, batches C and D of the gate on the repaired compiler (request 035), recorded at 22:05, before either batch was started

The repaired compiler is the unchanged v0.3.96 of parts 13 and 14. The reference is one run of
each batch on v0.3.95: C, 397 files in 28 programs, 341 pass, 56 do not (13 at compile, 38
crash, 4 time out, 1 fails); D, 485 files in 44 programs, 406 pass, 79 do not (37 at compile, 27
crash, 13 time out, 2 fail). What is known about noise in these folders: the second pass on the
same binaries changed 12 of the 211 files of `std/db`, `std/http` and `std/protobuf`, 6 of them
from not passing to passing and none the other way; but 8 files of `db` and `http` that passed
in the full run of midday crash in reference C, and one program of `std/http` kept running for
seven minutes in the second pass (G-200). Batch B showed that a 10-second limit can stop a file
under the load of a batch and not when its folder runs alone. So a file that passes in the
reference and not here is expected by noise alone in C; it would say nothing by itself, and the
repeats decide. The voices' gate predictions in outputs 023 are not touched. Numbers continue
part 14.

| # | Prediction | Wrong if |
|---|---|---|
| 117 | C and D: the planned programs are the observed ones, 28 and 44, with the files of the reference | a program or a file differs |
| 118 | C: at least one file goes from passing to not passing (55%); every such file is in `std/db` or `std/http` (80%); at most 6 do | 7 or more do, or one outside the two folders (stated uncertainty) |
| 119 | C: between 1 and 8 files go from not passing to passing, all in `std/db` or `std/http`, none among the 13 that do not compile | none, 9 or more, or a file that did not compile passes |
| 120 | C: the 13 files that fail at compile are the same 13 with the same class | the set or a class changes |
| 121 | C and D: no file that compiles in the reference fails to compile here (90%) | stated uncertainty |
| 122 | C and D: where a compile message names a position in the generated code after the library text, the position is 11 lines further down than in the reference, as in A and B (75%) | stated uncertainty |
| 123 | C: the watchdog ends nothing (60%); if it ends a program, it is one of `std/http` | it ends a program of another folder |
| 124 | D: no file goes from passing to not passing (55%); at most 4 do; any that does is in a folder with crashes or time-outs in the reference (`net`, `thread`, `sync`, `ia`, `observable`, `json`, `protobuf`) (75%) | 5 or more do |
| 125 | D: between 0 and 6 files go from not passing to passing, none among the 37 that do not compile | 7 or more, or a file that did not compile passes |
| 126 | D: the 37 files that fail at compile are the same 37 with the same class; `std/protobuf` has at most 2 passing files of 17 (reference: 1) | the set or a class changes; 3 or more pass |
| 127 | D: the watchdog ends nothing (85%) | stated uncertainty |
| 128 | Elapsed: C 12 to 18 minutes, D 19 to 27 minutes, when nothing is ended by the watchdog | outside either range |
| 129 | Totals: C 335 to 348 passing, D 400 to 412 passing | outside either range |
| 130 | Commit, binaries, patch and inputs are identical before and after each batch (95%) | stated uncertainty |
| 131 | Both batches end before the cap of 23:03:37 (80%) | stated uncertainty |

Expected status changes, in one line: in C a handful of files of `db` and `http` change in both
directions, as they did between runs of the same binaries; in D few or none change. I expect no
change that the repair explains in either direction, and I would not be able to tell one from
noise in these two folders without the repeats.

A file that passes in the reference and not here is a regression candidate until its whole group
has been run three more times in a later request; a file that fails there and passes here is not
attributed to the repair without repeats.

## Outcome of part 15 (added 2026-12-05 at 22:52, after the runs of 22:05:05 to 22:19:27 and 22:19:50 to 22:42:24; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-gate-repaired-CD.md`.

| # | Result |
|---|---|
| 117 | held: 28 and 44 programs, every file in the program of the reference |
| 118 | one file goes from passing to not passing, inside the bound of 6; the 80% part is wrong: it is `crypto/rsa`, not a file of `db` or `http` |
| 119 | held, at the edge: 8 files, all of `std/http` |
| 120 | held: the same 13 |
| 121 | held: no new compile failure in either batch |
| 122 | held: 35 of 35 positions are 11 lines further down |
| 123 | held: the watchdog ended nothing in C |
| 124 | wrong twice: three files go from passing to not passing (inside the bound of 4), and they are in `msgpack` (two) and `intern` (one), folders I had not named |
| 125 | held: 1 file (`sync/once_lock_get`) |
| 126 | held: the same 37; one file of `std/protobuf` passes |
| 127 | held: the watchdog ended nothing in D |
| 128 | held: 14 min 22 s and 22 min 34 s |
| 129 | held: 348 (at the edge) and 404 |
| 130 | held |
| 131 | held: D ended at 22:42:24 |

Not foreseen:

- A pass that becomes a memory error. `msgpack/reader` and `msgpack/writer` passed in three
  earlier runs and end with heap corruption here, and the third file of their program changed
  its kind of failure in the same run. I had written that I expected no change the repair
  explains; I cannot say from this run whether it explains this one.
- Where the noise is. I had put it in `db` and `http`. `db` did not move at all; the changes
  outside `http` are in `crypto`, `intern`, `msgpack` and `sync`.

Two wrong out of fifteen, and both wrong ones are the predictions about where a lost pass would
be: my picture of which folders are unstable came from two runs and was too narrow.

## Part 16: Cycle 3, the repeats of the three folders with a lost pass (request 036), recorded at 22:55, before any run

Request 036 (recorded 22:53:39, cap 23:53:39): `lib/std/tests/msgpack/` three times, a
conditional diagnosis if `reader` or `writer` fails, then `lib/std/tests/crypto/` and
`lib/std/tests/intern/` three times each, on the unchanged v0.3.96.

Known before the runs, from the runner's code (`testing_compile_parallel.cpp`, the condition
`total_files_for_fastpath >= 32`): the three folders have 3, 25 and 1 files, so none of these
runs builds the captured library text that every test of batches C and D received. The repeats
therefore build the library code by the other path. I cannot remove that difference with the
flags of the batch; an environment variable (`TML_STDLIB_FASTPATH=1`) forces the text on, and
the batch did not use it.

I hold two readings of the `msgpack` result with about equal weight, and they predict
differently: (a) the failure needs the captured library text, where the type lines of an
`enum` are written in another order: then the small runs pass; (b) the repair enlarged
`MsgPackValue` (its `Bin` and `Ext` variants hold a struct, which the old rule counted short)
and some code still sizes the value by another rule: then the small runs fail every time.

| # | Prediction |
|---|---|
| 132 | `msgpack`, three runs: `reader` and `writer` both pass in all three (50%). The three runs agree with each other for these two files, whichever way (85%) |
| 133 | `msgpack/float_bin_ext` does not pass in any of the three runs (70%): a memory error or the 10-second limit |
| 134 | If `reader` or `writer` fails in a repeat: alone (`--no-suite`) each of the three files ends as it does in the group (80%); the type line of `MsgPackValue` in the generated code reserves at least the padded size of `ExtValue` (90%); the generated code shows at least one store, load or copy of a `MsgPackValue`, or of an `enum` instance holding one, wider than the room of its destination (45%) |
| 135 | If that file is run under the allocator quarantine: it still fails (60%); the quarantine reports a double free (10%) |
| 136 | `crypto`, three runs: `rsa` passes in all three (75%); every file of the folder that passes in reference C passes in all three (65%). If `rsa` does not pass, it is the 10-second limit again, not a crash (90%) |
| 137 | `intern`, three runs: `basic` passes in all three (80%) |
| 138 | Each run plans and builds the programs of the reference for its folder: one program of 3 files, one of 25, one of 1 (90%) |
| 139 | Elapsed per run: `msgpack` under 90 s, `crypto` under 240 s, `intern` under 60 s (70%); everything ends before the cap (85%) |
| 140 | Commit, binaries, patch and inputs identical before and after every run (95%); the watchdog ends nothing (90%) |
| 141 | If `reader` and `writer` pass in the three small runs and time is left after `crypto` and `intern`, I add one run of the `msgpack` folder with the captured library text forced on, outside the three protocol repeats and reported as a deviation. In that run `reader` and `writer` fail as in batch D (65%) |

The five voices' predictions of outputs 023 are not touched.

## Outcome of part 16 (added 2026-12-05 at 23:26, after the runs of 22:55:50 to 23:10:39 and the direct runs that ended 23:22; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-05-cycle3-candidate-repeats.md`.

| # | Result |
|---|---|
| 132 | held: `reader` and `writer` pass in the three runs, and the runs agree |
| 133 | held: `float_bin_ext` ends with heap corruption in the three runs |
| 134 | not triggered by the repeats. In the direct runs the 80% part is wrong: alone `reader` and `writer` end with heap corruption, in the group they pass. On the path read, the generated code shows no store wider than its destination; it shows two drops of one pointer |
| 135 | it still fails under the quarantine; the quarantine reports a double free, which I had put at 10% |
| 136 | first part held: `rsa` passes three times. Second part wrong: `key`, a reference pass, is ended once |
| 137 | wrong: `intern/basic` is ended in the third run |
| 138 | held |
| 139 | held: 19 s, 140 to 152 s, 11 to 12 s; the last runner run ended at 23:10:39 |
| 140 | held |
| 141 | wrong: with the captured library text forced on, `reader` and `writer` pass |

Not foreseen:

- That the limit named in a time-limit message is not the limit applied: the message says
  10,000 ms, the program ends a normal test at 100 ms. I had explained three results of the
  day by "the load of the batch" without asking how a program that runs for two seconds
  could wait ten.
- That a file's outcome depends on its place in the process: `reader` and `writer` pass after
  a file that crashed and fail alone.

Neither of my two readings of `msgpack` was what was found. Both looked for the cause in the
change under test. The cause was in the way the result is produced, and I found it only when
I ran the test program itself and read what it printed.

## Part 17 — request 037: the imported enum and the declaration order (recorded 2026-12-05 at 23:35, before any build of these cases)

Nothing of this part has been compiled or run when it is recorded: no check, no build, no
IR. The six prepared sources were written in an earlier request and never built.

### Case inventory (twelve programs, four modules; SHA-256 of each source)

| SHA-256 | Bytes | Predicates | Source |
|---|---|---|---|
| `cd654b0ec541fb5141199e1ec88d854dd6823d26ad8c40c71b78acee43beda09` | 1575 | 0 | `.sandbox/layout_h3_mod.tml` |
| `9da81c662b16a6cfbf6ea9c247b324c8c1ddb93ad8d70ca40d05613c0774930e` | 4692 | 17 | `.sandbox/layout_h3a.tml` |
| `9b63531550dec0bdfd71e4da0c8c4196a7f9d6b0a12e66a5f27cc37b08b536a9` | 6174 | 17 | `.sandbox/layout_h3a_loc.tml` |
| `40084cae9613f3a040648fc02127ea0b1e60af36ea57f2bced2c6fbbb809363f` | 5421 | 22 | `.sandbox/layout_h3b.tml` |
| `7dd31e8d9f837bf1c5d0411ed4f9c967e31775f965096c2e9e5a12363aea63a1` | 6903 | 22 | `.sandbox/layout_h3b_loc.tml` |
| `4a1655592a672dbe5e7b436445c51e258c26911318a3990e45cd0df8022d3a00` | 4983 | 20 | `.sandbox/layout_h3c.tml` |
| `7f064066063c83b506c24ba16355d28216920b8b0c4ef857abfb5000831c078d` | 6465 | 20 | `.sandbox/layout_h3c_loc.tml` |
| `284a6db1ab244babfafd0b2ecddb818aacee94e759e1cc4c845af0774a38d6b2` | 954 | 0 | `.sandbox/layout_h3g_mod.tml` |
| `2e51ca062b903ff96af9c275837973d90db82b6cbe2770664bbeed7cc440e6ef` | 6326 | 26 | `.sandbox/layout_h3g.tml` |
| `80e39b3abab1391a224139fd45c7a6e839d286a2b6aa47fd7dc178477de3953b` | 7269 | 26 | `.sandbox/layout_h3g_loc.tml` |
| `c587fdb1be9523664a806f8c1ac8bc5e9dbb5e87f7f1909617189eabf42637c4` | 1277 | 0 | `.sandbox/layout_h3e_mod.tml` |
| `cd1a66cbc4f7cf29a2c9b7faa635d44ea8cde5eedce3da77407e04c60a28067b` | 4790 | 21 | `.sandbox/layout_h3e.tml` |
| `315982bb76e0051647d4eb6eea9d3a8d186b1692c8784115b7ce76525cfe53f4` | 5986 | 21 | `.sandbox/layout_h3e_loc.tml` |
| `db7e1bb69071841b1fbfa5c1297b66fd1d840ed8343995aa6f2750e8b8d9ebc5` | 1268 | 0 | `.sandbox/layout_h3d_mod.tml` |
| `226f2b3ca40dd877ccdfacc80d8db9235c80226ef35b3336ff5907652233e5e8` | 4761 | 21 | `.sandbox/layout_h3d.tml` |
| `2276cac972c0c6f898cc74fbee2fcd12151128b768db9e269b2108135a9dc804` | 5957 | 21 | `.sandbox/layout_h3d_loc.tml` |

Every program prints one line per predicate to stderr and exits with the number of the first
failed predicate. The values are explicitly typed and the same on both sides of a pair; the
two sentinels are `1229782938247303441i64` and `2459565876494606882i64`.

| Pair | Control | Subject | What differs | Comparison of request 037 |
|---|---|---|---|---|
| P1 | `layout_h3a_loc` | `layout_h3a` + `layout_h3_mod` | the two enums and their helper functions are in the same file, or imported | local declaration against imported enum, non-generic, in locals and across calls (no sentinel in this pair) |
| P2 | `layout_h3b_loc` | `layout_h3b` + `layout_h3_mod` | the same | the same, with the enum held by a struct of the using file between two sentinels |
| P3 | `layout_h3c_loc` | `layout_h3c` + `layout_h3_mod` | the same | the same, with the enum held by an instance of a generic struct between two sentinels |
| P4 | `layout_h3g_loc` | `layout_h3g` + `layout_h3g_mod` | the same | local declaration against imported enum, generic enum used with `I64` |
| P5 | `layout_h3e_loc` | `layout_h3e` + `layout_h3e_mod` | the same | local against imported, the enum declared before the struct that holds it |
| P6 | `layout_h3e` + `layout_h3e_mod` | `layout_h3d` + `layout_h3d_mod` | the order of two declarations in the imported module | imported enum declared before the containing struct against the struct declared first |
| P7 | `layout_h3e_loc` | `layout_h3d_loc` | the order of two declarations in one file | the same order change with no import: tells an effect of the order from an effect of the import |

Reused unchanged: `layout_h3_mod`, `layout_h3a`, `layout_h3b`, `layout_h3c`, `layout_h3d_mod`,
`layout_h3d`. Written for this request by `.sandbox/c037_make_cases.py`: each `_loc` file is
its importer with the `use <module>::{...}` line replaced by the text of the module without
`pub`; `layout_h3e_mod` is `layout_h3d_mod` with the two type declarations swapped;
`layout_h3e` is `layout_h3d` importing it; `layout_h3g_mod` and `layout_h3g` are new. In a
`_loc` file the declarations stand where the import stood, so the enum is declared before the
struct of the using file in every `_loc` file except `layout_h3d_loc`.

### Layouts derived from the code of v0.3.96

- `V(I32, I64, I32)`, `L(I32, I64, I32)`, `GV(I32, I64, I32)`: fields at payload bytes 0, 8
  and 16, extent 24; the old sum is 16. Declaration site A1 or instance site A2 writes
  `{ i32, [3 x i64] }`: 32 bytes.
- `W(I8, I64, I8)`: fields at 0, 8 and 16, extent 24; the old sum is 10. `{ i32, [3 x i64] }`.
- A struct `{ i64, <enum>, i64 }`: 48 bytes, the enum at 8, the second sentinel at 40.
- Site A5 writes `{ i32 }` for a non-generic enum of an imported module that has no type
  line yet when a struct that holds it is declared. With that line the enum is 4 bytes, the
  struct `{ i64, { i32 }, i64 }` is 24 bytes, and a store of the third field ends 24 bytes
  after the start of the payload, past the end of the struct.

### Predictions (voice B)

142. `layout_h3a_loc` compiles; 17 of 17 predicates hold and the exit is 0 in nine of nine
     runs; both enums have `{ i32, [3 x i64] }`. 90%.
143. `layout_h3a` gives the same result as its control, with the same two type lines. 75%.
     It fails to compile for a reason that is not the layout: 15%.
144. `layout_h3b_loc`: 22 of 22, nine of nine; the struct is 48 bytes with the second
     sentinel at 40. 88%.
145. `layout_h3b` gives the same result as its control. 70%. The struct of the using file
     makes site A5 write a tag-only line for the imported enum, and a sentinel or a size
     predicate fails: 20%.
146. `layout_h3c_loc`: 20 of 20, nine of nine. 85%.
147. `layout_h3c` gives the same result as its control. 70%.
148. `layout_h3g_loc`: 26 of 26, nine of nine; the instance has `{ i32, [3 x i64] }`. 85%.
149. `layout_h3g` gives the same result as its control. 60%. The compiler refuses it (an
     imported generic enum built with a qualified variant, or its size asked from another
     file): 25%. It compiles and a predicate fails: 15%.
150. `layout_h3e_loc`: 21 of 21, nine of nine. 88%.
151. `layout_h3e` gives the same result as its control. 70%.
152. `layout_h3d_loc` (struct first, one file): 21 of 21. 65%. I have not read what the
     struct declaration does with a local enum that has no line yet.
153. `layout_h3d` (struct first, imported module) does not pass: its IR holds a tag-only
     line for `LateEnum`, the size predicate (number 3) fails, and a sentinel predicate
     fails or the program is ended. 60%. It passes: 25%. It fails to compile: 15%.
154. Every case is deterministic: its three IR files are identical apart from lines that
     name the build, and its nine outputs are identical once the memory-tracker warning
     lines are removed. 85%.
155. For every pair in which both sides pass, the two outputs are identical line for line
     (the labels are the same on both sides). 60%.
156. In every case whose enum lines are `{ i32, [3 x i64] }`, no load or store of a payload
     field ends after byte 24 of the payload. 85%.
157. The line of an imported non-generic enum is written by the repaired declaration site
     (A1), reached through the module path, in `layout_h3a`, `layout_h3b`, `layout_h3c` and
     `layout_h3e`. 65%. I cannot tell the producer from the artifacts alone with certainty:
     30% that the attribution stays ambiguous for at least one case.

### Addition to part 17 (recorded 2026-12-05 at 23:45, after the twelve cases of the inventory were built and run, before any build of the three programs added here)

What is already known when this is recorded: the twelve cases were built and run and their
IR was read (the outcome section below says what was found); three local twins were refused
by the compiler and replaced by a second form with one added import line (`_loc2`, hashes in
the table). The code of the type sites was then read: the struct-before-enum cases do not
reach the tag-only branch of site A5, because an earlier phase writes the enum's line for
every struct of an imported module. By that code, the branch is reached when the imported
module declares only types (it has no function, so its declarations are not generated) and
a struct of the importing file is the first thing that needs the enum's line. Nothing of
the three programs below has been compiled.

| SHA-256 | Bytes | Predicates | Source |
|---|---|---|---|
| `84a0e7670952aed9f356e4916012423682de0db6467474e26117c375a2a40e7e` | 6308 | 17 | `.sandbox/layout_h3a_loc2.tml` |
| `a6e83967c7c30cfa75a129c4b2803ab35b08235cfc6d182fee1ee062a3e44a9f` | 6120 | 21 | `.sandbox/layout_h3e_loc2.tml` |
| `c8e6a76ee45c9a28b792655794cae82df829ac88aedf32dd646dec259d442163` | 6091 | 21 | `.sandbox/layout_h3d_loc2.tml` |
| `76d862f089016960608bdc9f2003e2b4b637a5670a679805f2273a9515c8bba3` | 275 | 0 | `.sandbox/layout_h3t_mod.tml` |
| `b955ccff194e4ca7c62b753b8a66103c38468cbca4f15d386d830c05e1477f06` | 3424 | 12 | `.sandbox/layout_h3t.tml` |
| `3ad92ed5efa53d35e17645c1d5b9acd41c1485bb645ea44008f21a26c27b2cdc` | 3751 | 12 | `.sandbox/layout_h3t_loc.tml` |
| `ba108ab66f2b0dc47810848f54cdab8271c00ec463cdce410b9e6170e4e6877f` | 339 | 0 | `.sandbox/layout_h3u_mod.tml` |
| `876a441a087eba0cd81b4267d91f64cbda90b0445f17a5987bc79e7811078171` | 3424 | 12 | `.sandbox/layout_h3u.tml` |

| Pair | Control | Subject | What differs |
|---|---|---|---|
| P8 | `layout_h3t_loc` | `layout_h3t` + `layout_h3t_mod` | the enum is declared in the same file, or in an imported module that declares nothing else |
| P9 | `layout_h3u` + `layout_h3u_mod` | `layout_h3t` + `layout_h3t_mod` | the imported module has one function besides the enum, or none |

158. `layout_h3t_loc`: 12 of 12 predicates, nine of nine runs; `{ i32, [3 x i64] }`. 88%.
159. `layout_h3u` gives the same result as that control. 75%.
160. `layout_h3t`: its IR holds `%struct.OnlyEnum = type { i32 }`, written by site A5, and
     either the executable is refused (a field address names a payload the type does not
     have) or it builds and a predicate fails. 50%. The line is complete and everything
     passes, because another site writes it first: 40%. The compiler refuses the program
     for another reason: 10%.

### Outcome of part 17 (added 2026-12-05 at 23:54, after the runs of request 037)

Record: `llm-council/bench/2026-12-05-cycle3-imported-layout-probes.md`. Fourteen held, four
were wrong, one half.

- 142 wrong as written. `layout_h3a_loc` did not compile: a file with no import and no
  generic declaration is built by the MIR pipeline, which refused it with an internal
  error, three builds of three. Its second form, with one import line added, passes 17 of
  17 in nine of nine runs with the two expected type lines.
- 143 held. `layout_h3a` gives the output of that second form, line for line.
- 144 held. 22 of 22, nine of nine; the struct is 48 bytes, the second sentinel at 40.
- 145 held. The tag-only alternative (20%) did not happen in this form.
- 146 held. 147 held. 148 held.
- 149 held (60%). The imported generic enum compiles with a qualified variant and its size
  can be asked from the other file; the 25% refusal did not happen.
- 150 wrong as written, as 142: refused by the MIR pipeline; the second form passes 21 of 21.
- 151 held.
- 152 wrong as written, as 142; the second form passes 21 of 21. What I said I had not read
  is now read: for a local enum the struct declaration writes nothing, and the enum's own
  declaration writes the full line afterwards.
- 153 wrong (60%). The struct-first imported module passes, 21 of 21 in nine of nine runs;
  the 25% alternative held. A phase before the declarations walks the structs of an
  imported module, and the registry site writes the enum's line with aligned fields, so the
  tag-only site is never asked.
- 154 held. Three identical IR files for each of the fifteen programs that produced IR;
  nine identical outputs for each of the fourteen that ran.
- 155 held, for every pair with both sides built.
- 156 held. The largest end is 20 (17 for the `I8` shape).
- 157 half. By the code the line is the declaration site's in `layout_h3a`, `h3b` and `h3c`;
  in `layout_h3e` it is the registry site's, because that module has a struct that holds the
  enum. The artifacts cannot tell the two sites apart on v0.3.96, as I had allowed for.
- 158 held. 159 held.
- 160 held (50%). `layout_h3t`: the tag-only line, and the executable refused three times of
  three with `invalid getelementptr indices`.

What I got wrong and why. Twice I reasoned about one pipeline only. For 142, 150 and 152 I
did not ask which pipeline builds a file with no import; the answer was in fact 6 of the
compiled state (the generator is chosen per file). For 153 I took the hypothesis of reply
035, which rested on reading one site, and did not read the phase that runs before it. The
prediction that held at 50% was made after reading that phase.

## Part 18 — request 038: the regression tests in the tree (recorded 2026-12-05 at 23:57, before any test file is written or run)

Request 038 asks for the permanent regression tests under
`compiler/tests/compiler/regression/`, each new file run alone, the group
`compiler/tests/compiler/` run once, and the standalone probes built and run again; the
compiler and its binaries stay as they are. Planned files, each converted from a measured
probe with every predicate kept as an assertion: three fields (`layout_ha`, the Cycle 2
reproducer in its five stages), struct controls (the struct part of `layout_probe`), mixed
widths (`layout_hb`), generic (`layout_hg`), tuple and small fields (`layout_he`).

161. Every new test file, run alone, passes with every assertion true and exit 0. 70% for
     all of them together; about 88% for each one.
162. At least one converted file needs a correction of the test source before it compiles
     or passes (a name collision, a type in an assertion, a form the test framework does
     not take); none needs a change of an expected value. 70% that a correction is needed;
     90% that no expected value changes.
163. Every new test file is built by the AST generator, as the section comments of its IR
     show. 90%.
164. In the IR of the three-fields test the enum has `{ i32, [3 x i64] }` and no payload
     access ends after byte 24. 90%.
165. In the run of the whole group the new files pass. 80%.
166. In that run, every file that passed in the repaired gate run of part A passes again.
     65%. One to three files change their outcome, none of them an enum test: 28%. More: 7%.
     A changed file would most likely carry the time-limit text (fact 42 of the compiled
     state).
167. The new files change which test program holds which file for at least ten older files
     of the group. 70%.
168. The five standalone probes, three builds and three runs each, give the outputs of the
     matched validation: every predicate true, exit 0, in 45 of 45 runs. 92%.
169. The work fits the hour, including the record. 55%. If it does not, the tests that are
     in the tree are reported with what was run and the rest is named as not done.

### Outcome of part 18 (added 2026-12-06 at 00:26, after the runs of request 038)

Record: `llm-council/bench/2026-12-06-cycle3-regression-tests.md`. Eight held, one half.

- 161 held. Five files, five passes alone, exit 0; the built programs run directly give a
  pass event in 15 of 15 runs.
- 162 half. No expected value changed: 270 pairs of label and expected value equal to the
  probes'. The predicted correction of a test source (70%) did not happen: the five
  conversions compiled and passed at the first attempt. The estimate rested on no measured
  rate.
- 163 held. Not only by the section comments of the IR of `tml build`: under the harness,
  where no IR is kept, the objects hold the thunk names that only the AST generator writes,
  one per `@test` function, in the alone runs and in the group run.
- 164 held. `{ i32, [3 x i64] }`; the largest end of a payload access is 20 of 24.
- 165 held. Five of five pass in the group, all in one program.
- 166 held. 226 of 226. One file went the other way, from the time-limit text to a pass.
- 167 held. Exactly ten older files changed program: the estimate was at its lower edge.
- 168 held. 45 of 45, every output and every IR identical to the matched validation.
- 169 held. The runs ended at 00:19:56 and the reply was written at the time in this
  heading, before 00:55:26.

All nine predictions were on the passing side: this part does not show whether voice B can
predict a failure of these tests. The one that would, their behaviour on the unrepaired
compiler, was not run.

## Part 19 — Cycle 4, request 042: the protocol proposed for the two gate events (recorded 2026-12-06 at 01:21, before any program was started or anything was measured for Cycle 4)

Reply 042 (`llm-council/active_judge/queue/042-reply.md`, section 6) proposes six steps: a
check of three Windows behaviours; the two kept test programs read by one thread per pipe
(the control) and read the runner's way at set cadences; and the real runner started again
on the kept `std_intern.exe` with no build. The judge may change the protocol; these are
voice B's predictions for the one proposed. Inputs: `std_intern.exe` `d89e9235…`,
`std_msgpack.exe` `6dc0c028…`, `tml.exe` `59f396b9…`.

170. An auto-reset event set twice satisfies one wait: two waits return 0, then 258. 97%.
171. A pipe created with size 0 lets 4,096 bytes be written before a write blocks. 80%.
172. `FlushFileBuffers` on the write end of such a pipe returns only after the reader has
     taken the bytes. 75%.
173. Controls, 30 runs of each program with one thread per pipe: no exit code 99. 93%.
174. `intern`, nothing read for 250 ms: exit code 99 with the program's own "exceeded
     100ms" line in at least 8 of 10 runs. 80%.
175. `intern`, one pass every 16 ms: exit code 99 in at least 10 of 20 runs. 65%.
176. `intern`, one pass every 1 ms: no exit code 99 in 20 runs. 75%.
177. `msgpack`, nothing read for 250 ms: exit code 99 with `float_bin_ext` lacking its
     outcome in at least 15 of 20 runs. 60%.
178. `msgpack`, nothing read for 50 ms: no exit code 99 in 20 runs. 85%.
179. The real runner on the kept `std_intern.exe`, 30 runs with no build: the time-limit
     text in at least 3 runs, 60%; in none, 20%.
180. In the runs of 179 that pass, the duration the runner saves for the program lies
     between 150 and 300 ms in more than half. 60%. This one is not in the reply; it is
     added here, before any run.

What would count against the reading of voice B: an exit code 99 in a control; no exit code
99 in any arm with a slow reader; or the slow reader ending the program while the real
runner never writes the time-limit text on the same file.

### Outcome of part 19 (added 2026-12-06 at 01:49, after the runs of request 044)

Record: `llm-council/bench/2026-12-06-cycle4-drain-experiment.md`. The judge ran the protocol
with one more arm (`sleep:5` for 30 runs, named the primary natural arm before the runs) and
without step 5. Ten held, one failed.

- 170 held. The two waits returned 0 and 258.
- 171 held. 4,096 one-byte writes complete and the next does not return; a write of 118
  bytes that does not fit whole does not return either (34 complete, 4,012 bytes).
- 172 held. 0.0, 100.3 and 300.2 ms for a reader that came after 0, 100 and 300 ms.
- 173 held. `intern` 30 of 30 exit code 0; `msgpack` 30 of 30 exit code 1 (the known caught
  heap corruption).
- **174 failed.** 6 of 10, where at least 8 were predicted at 80%. The four other runs passed
  with nothing read for 250 ms and wrote no limit line. This prediction carried a locked
  threshold, which is therefore not met.
- 175 held. 11 of 20.
- 176 held. 0 of 20.
- 177 held. 20 of 20, `float_bin_ext` started and without outcome in each.
- 178 held. 0 of 20.
- 179 held. The time-limit text in 20 of 30 trials, on the reused, unchanged file.
- 180 held. The ten passing trials: 216.8 to 239.7 ms.

What was to count against voice B's reading did not occur: no exit code 99 in a control;
exit code 99 in three arms with a slow reader; the real runner writes the text on the same
file. What voice B did not foresee, and no voice did: about half of the runs with a slow
reader pass with no limit line at all, the held ones included. The reading of reply 042 said
the ending "races the end of the test"; the runs do not show that. The replacement is a new
hypothesis, H12 of the record (the two "start" signals of the limit thread merge and the
second test function runs unwatched), stated after the results and not measured.

The 80% of prediction 174 rested on the belief that the limit is always enforced once the
function is slow. Nothing had measured that belief.

## Part 20 — Cycle 5, request 048: the protocol proposed for the runner's drain repair (recorded 2026-12-06 at 02:36, before anything was implemented, built or run for Cycle 5)

Reply 048 (`llm-council/active_judge/queue/048-reply.md`; in full,
`llm-council/bench/2026-12-06-cycle5-feasibility.md`, section 9) proposes: step 0, the
imitation of two pacing rules with no compiler; build 1 (the trace and a new small test
target, old pacing) and build 2 (build 1 plus the change); the real runner on the kept
`std_intern.exe` in arms O (binaries of record), A (build 1) and B (build 2). The judge may
change the protocol; these are voice B's predictions for the one proposed. Inputs:
`std_intern.exe` `d89e9235…`, `std_msgpack.exe` `6dc0c028…`, `tml_compiler.dll` of record
`fa0fc7b3…`. "The window" is the quiet window of 2 ms after the last byte, the amendment of
the reply; "W = 0" is the rule as request 048 words it, with no window.

181. Step 0, imitation with W = 0: at least one exit code 99 in 30 runs, 50%; the median
     duration of its passing runs above 60 ms, 55%. The imitation's pass is slower than the
     runner's, which favours this rule here.
182. Step 0, imitation with the window: no exit code 99 in 30 runs and a median duration
     below 40 ms. 85%.
183. Build 1 and build 2 each finish in under 8 minutes through `scripts\build.bat`. 75%.
     `tml.exe` keeps its SHA-256 through both. 80%.
184. With no `tests.json` in place, the runner of build 1 starts the kept `std_intern.exe`
     with the line "exe found on disk", builds nothing, and no file of the cache folder is
     removed or changed. 85%.
185. The offline compiler hash of each rebuilt library equals the `compiler_hash` the runner
     of that build then writes. 93%.
186. Arm O: the time-limit text in 12 to 26 of 30 runs. 85%. Arm A: 12 to 26 of 30. 80%.
187. Arm B, change built with the window: 0 of 60 with exit code 99. 80%. The median
     duration the runner saves for the program in B is below 60 ms (217 to 240 ms in the
     passing runs of Cycle 4). 85%.
188. If the change is built with W = 0 instead: at least one exit code 99 in 60 runs. 60%.
     Scored only if that variant is built.
189. The new target on build 1: every capture, exit-status, time-limit and descendant case
     passes and the drain-timing cases fail. 70% for all of it together (the first group
     alone 80%, the timing cases failing 90%).
190. The new target on build 2: every case passes in three runs out of three. 75%.
191. The ten existing `Process` cases compile and pass unchanged in the new target. 60%.
192. The silent control (one function that sleeps 1 s and writes nothing): raw exit code 99
     and the time-limit text in 10 of 10 runs, in A and in B. 85%.
193. MessagePack through the real runner: raw exit code 1 and the crash reported in at least
     8 of 10 runs, in A and in B. 80%. Its output is 5.7 KB, less than two pipe-fills.
194. Processor time of the runner per interning trial: B's median at most A's median plus
     100 ms. 85%.
195. Step 1 fits in 60 minutes and step 2 fits in 60 minutes, builds and implementation
     included. 70% each.

What would count against the reading of voice B: arm B ending the program at a rate like
arm A's although the trace shows no gap above a few milliseconds; the imitation with the
window ending the program; or arm A not reproducing what arm O shows.

### Outcome of predictions 181 and 182 (added 2026-12-06 at 03:34, after the runs of request 050; the predictions above are unchanged)

Record: `llm-council/bench/2026-12-06-cycle5-quiet-window-screen.md` and
`...-screen-results.md`. The judge ran step 0 alone, interleaved (30 rounds of four arms), with
the rule worded as in request 050. Predictions 183 to 195 are for later steps and are not
scored yet.

- **181, first part, did not occur.** W = 0: no exit code 99 in 30 runs (50% had been put on
  at least one).
- **181, second part, did not occur.** The median duration of the passing runs of W = 0 is
  40.3 ms, not above 60 (55% had been put on it). All 30 runs passed, so this is also the
  judge's median over all completed runs.
- 182 occurred. W = 2: no exit code 99 in 30 runs, median 28.1 ms.

The baseline gave exit code 99 in 22 of 30 runs and the threaded control in none, so the
screen is valid. Under the reading locked before the runs, the need for the quiet window is
not demonstrated on the surrogate.

What voice B got wrong. The challenge of reply 048 said that the pass right after a pass with
bytes finds the pipe empty, so that skipping the sleep alone would leave one pipe-fill per
sleep. On this reader that happened after 36 of 2,667 such passes (1.4%): the held writer
was back within one pass in 71 of 90 runs, and the reader, not the writer, was the slower
side. The sentence of the feasibility review the challenge rested on ("the second and third
read, microseconds after the first, found nothing") was written as a fact and was an
inference: the tool of Cycle 4 recorded the largest single read and the number of passes,
not the bytes of each pass. The five other voices put more on a code 99 at W = 0 than voice
B did (0.75 to 0.95 against 0.50), reading voice B's own review.

What stays open, written before the runs and not changed by them: the runner's pass is
compiled code and its length is not measured, so the screen does not show that W = 0 holds
in the runner. What would count against the reading of voice B did not occur ("the imitation
with the window ending the program").

## Part 21 — Cycle 5, request 053: the production comparison as locked in request 052 (recorded 2026-12-06 at 03:53, before any build of the change and before any test program, fixture or runner was started for it)

The locked protocol (`llm-council/active_judge/outputs/052-cycle5-production-predictions-request.md`,
the judge's part): one experimental build with arms A (old pacing), W0 (no sleep after
progress) and W2 (quiet window of 2 ms), arm O the binaries of record; the interning program
in blocks O 10, A 10, W0 20, W2 20, three times; fixtures, silent control, MessagePack,
processor gates. Voice B recorded these without opening the five forecasts of the other
voices (files `052-cycle5-production-predictions-{A,C,D,E,F}.md`, hashed only). Predictions
183 to 195 stand as recorded for the protocol of request 048 and are not revised; where a
number here differs, both stay on record.

What the screen changed and what it did not: the surrogate passed W = 0 in 30 of 30, against
prediction 181. Its pass took 30 to 50 µs. The coordinator's pass for one program is six
peeks and one wait, which voice B expects at 5 to 15 µs (HYPOTHESIS, not measured). After a
sleep the first pass empties the pipe and the held writer must be woken and write its next
line; if that takes longer than one pass, the next pass is idle and W0 sleeps again: one
pipe-fill per sleep, as today. The surrogate was too slow to show this either way.

196. Baseline. Arm O: exit code 99 in at least 10 of 30, 85%; expected 13 to 24. Arm A: at
     least 10 of 30, 82%; expected 13 to 24. Both: 75%.
197. W0 on the real coordinator: at least one exit code 99 in 60 runs, 60%. Split: 0 of 60,
     40%; 1 to 9, 12%; 10 or more, 48%. In the W0 runs the summary line shows 8 or more
     sleeps per run in at least half of them, 55%. Proved wrong by: 0 of 60 with at most 3
     sleeps per run inside the burst.
198. W2: 0 of 60 with exit code 99, 92%. The median duration the runner records for the
     program below 60 ms, 88%. The longest gap between two visits below 20 ms in at least 55
     of 60 runs, 85%.
199. Capture and status. W2: raw exit code 0 and 59,820 stderr bytes in all 60, 88%. W0: in
     all 60, 38%. Every run of any arm that ends with code 0 shows 59,820 stderr bytes, 93%.
     Every run that ends with code 99 shows fewer, 90%.
200. Fixtures. Old rule: the functional cases all pass in the delivered state, 70%; the three
     timing cases all fail, 90%. W2: the whole target green three times of three, 72%. W0:
     green three times of three, 35% (voice B expects about 1 s for 256 KiB, as under the
     old rule, whenever the first idle pass sleeps). The ten existing `Process` cases compile
     and pass, 60%.
201. Silent control: raw exit code 99 and the time-limit classification in 10 of 10, 82% for
     each of A, W0 and W2; all three, 75%.
202. Processor gate (median per interning run at most A's plus 100 ms): W0 within, 95%; W2
     within, 88%; expected W2 minus A between 5 and 40 ms.
203. Silent-polling gate (passes per second in the silent control at most 1.5 times A's): W0
     within, 75%. W2 within, 7%. W2 is expected to exceed it by construction: the 2 ms
     window after the launch and after each of the program's few lines holds some hundreds of
     yield passes, against about 64 passes per second for A, and the control lasts a fraction
     of a second; expected ratio above 5. Voice B proposed this gate (feasibility record,
     section 9) without seeing this. It is reported to the judge before the measurement and
     is no reason to change a gate after a result.
204. MessagePack: raw exit code 1 and the crash reported in at least 8 of 10 runs, 78% for
     each of A, W0 and W2. Each candidate's raw exit code and stderr bytes not below A's as
     the contract words it, 80%.
205. Overall, with the contract read as written. W0 retain-eligible, 15%. W2 retain-eligible,
     6%; W2 "revise" for a processor-only failure (the silent-polling gate alone), 45%. If
     that gate were read on processor time, or on a silent stretch, W2 retain-eligible about
     45%. Inconclusive for a weak baseline or an identity failure, 27%.
206. Preparation. The experimental build finishes in under 8 minutes, 75%; `tml.exe` keeps
     its SHA-256, 80%; request 053 ends inside its hour with the build done and the target
     built, 60%. With no `tests.json` in place the experimental runner starts the kept
     interning program with "exe found on disk" and builds nothing, 85%.

Preference and what changes it. The contract prefers W0 if both qualify, and voice B agrees
with that order. Voice B's own expectation is that W2 is the one that holds. Towards W2: any
exit code 99 under W0, or a timing case failing under W0, with the trace showing sleeps
inside the burst. Towards W0: 0 of 60 under W0, at most a few sleeps per run, and the timing
cases green; the window then buys nothing and costs processor time. Against both: a W2 run
ending with code 99 while its longest gap stays under a few milliseconds, which would put the
cause outside the pacing.

### Outcome of part 21 (recorded 2026-12-06 at 04:43, after the runs of request 054)

The predictions above are unchanged; the file's SHA-256 before this section was
`6bc08acf519d2bfa...`. Source: `llm-council/bench/2026-12-06-cycle5-production-results.md`
and `-2`.

196. HELD. O 21 of 30 and A 15 of 30, both inside 13 to 24; both baselines valid.
197. WRONG. W0: 0 of 60 with exit code 99 (the branch given 40%). Sleeps per run: 2 in 49
     runs, 3 in 9, 4 in 2; none with 8 or more. The stated disproof is met: in the
     compiled loop the pass after an emptied pipe is not usually idle (74 to 156 passes
     per run).
198. HELD, all three: 0 of 60; median 20.7 ms; longest gap under 20 ms in 58 of 60.
199. W2 HELD (60 of 60). W0: all 60 complete, which voice B gave 38%. Code 0 always with
     59,820 bytes: HELD in the 135 traced code-0 runs (arm O has no trace). Code 99 always
     with fewer: HELD (the 15 of arm A, 29,585 to 35,057).
200. Old rule HELD again (18 pass; the 3 timing cases fail at 898 to 921 ms). W2 green
     three times: HELD. W0 was green three times, which voice B gave 35%; its expectation
     of about 1 s for 256 KiB under W0 was wrong: 30 to 60 ms.
201. HELD: 10 of 10 in A, in W0 and in W2.
202. HELD: W0 +16 ms, W2 +31 ms against A.
203. HELD: W0 at 1.09 times A; W2 at 28.0 times, above 5 as expected and for the reason
     given.
204. HELD: raw exit code 1 in 10 of 10 per arm and the crash named in every report (the
     trace classes the program as failed, not crashed); neither candidate below A (5,702
     bytes at the least in every arm).
205. W0 is retain-eligible by the gates as measured, which voice B gave 15%: WRONG lean.
     W2 is not, by the silent-polling gate alone: HELD (6% on eligible; 45% on this
     pattern). Inconclusive, 27%: not on the grounds named (baseline and identities
     valid); the rest is the judge's.
206. As scored at request 053: all four held.

Calibration. Every line about W0 leaned the wrong way. Voice B kept its mechanism for W0
at 60% after the screen had already failed to show it (prediction 181), on the argument
that the screen's reader was too slow to show it, and with no measurement of the runner's
pass. A mechanism that has failed one test deserves less than even odds until it is
measured. On ten events all six voices gave a number for, voice B had the largest error
(0.171 mean squared; the best, voice F, 0.062); it was alone in pricing the
silent-polling gate. Next prediction number: 207.

## Part 22 — Cycle 6, request 058: the staged protocol proposed for the validation of W0 (recorded 2026-12-06 at 05:44, before anything was written, built or run for Cycle 6)

The file's SHA-256 before this part was `510ec2a9f975300f...`. Reply 058
(`llm-council/active_judge/queue/058-reply.md`; in full
`llm-council/bench/2026-12-06-cycle6-protocol-proposal.md`) proposes four stages. B1: six
synthetic children made by the existing C++ fixture program, each chosen by the name of its
copy in the cache folder and started by the real runner, to show how the runner classes a
complete pass followed by a non-zero exit; arms O, old and W0, three runs each. B2: the
permanent output-burst test rewritten with literal lines only, run directly three times. C:
a build `x2` (x1 plus an export of the captured buffers and steady-clock stamps, inside the
trace only) and eight children at once, old rule against W0, 20 runs each, plus the burst
test alone 10 times per arm. D: the cleaned build `x3` and its checks. The judge may change
the protocol; these are voice B's predictions for the one proposed. Voice B read the five
proposals and critiques (056, 057) before writing them.

What I know: the classification code (file 23, G-217; G-220 in file 24); the fixture program
imports only two system libraries; the watchdog writes one line of 73 bytes before it ends
the program with 99 (31 of 31 silent-control runs). What I do not know: whether a literal
`println` makes the tracker write anything; whether eight programs at once change what the
runner captures; how long a pass of the runner takes with eight programs.

B1 (each run starts the six roles at once):

207. `g217_exit3` (every result reported as passed, then exit 3) is counted as passed, with
     the duration its event gives, in 9 of 9 runs; in the 6 traced runs the trace shows exit
     3 beside the class "passed". 93%.
208. `retry_exit3` (no test started in the whole-file run, exit 3; then started alone, result
     passed, exit 3) is started again exactly once per run with `--test-index=0` and counted
     as passed, in 9 of 9 runs. 85%.
209. `silent_exit0` (no output, exit 0) is counted as passed with duration 0 in 9 of 9 runs
     (G-220). 93%.
210. Controls: `g217_ok` and `retry_ok` pass with their events' durations in 18 of 18;
     `unresolved_exit3` is classed as a crash whose report text is "[X003] CRASH: "
     followed by exactly the bytes it wrote to standard error, in 9 of 9. 88%.
211. O and the old arm give the same classification, role by role, in every run. 93%.
212. In the 6 traced runs the FNV-1a of each stream equals the value computed from the
     oracle file, for every program the runner started. 92%. Equal hashes are a diagnostic,
     not the byte verdict.
213. Each role starts from its copy ("exe found on disk"), nothing is built, and every copy,
     `tml.exe` and both libraries keep their SHA-256, in 9 of 9 runs. 92%.

B2:

214. The literal-only burst test, run directly three times: exit 0, 0 bytes on standard
     error, standard output equal to the oracle line for line except the two duration
     numbers. 85%. If not, most likely a line from the tracker or the leak report on standard
     error (8%), then the order of the output (4%).

C (`x2`):

215. Burst test alone: the old arm is ended by the limit in at least 8 of 10 runs, 82%; W0
     passes 10 of 10 with the exported output exact (durations aside) and nothing on standard
     error, 85%.
216. Batch, bytes: every synthetic child's exported streams equal the oracle files in 20 of
     20 runs: old arm 90%, W0 90%.
217. Batch, overlap: the confirmed-live intervals of the quiet child and of each noisy child
     intersect in 20 of 20 runs, in each arm. 88%.
218. Batch, service: in 20 of 20 runs per arm at least one delivery of the quiet child's
     standard error falls inside its overlap with a noisy child. 80%.
219. Batch, the TML burst child (started last): W0 passes in 20 of 20, 75%; the old arm ends
     it by the limit in at least 15 of 20, 78%.
220. Batch, limit child: exit 99, the watchdog line as its whole standard error, no result,
     the exit-99 text of the runner, in 20 of 20 runs of each arm. 90%.
221. Batch, processor: W0's median runner thread time exceeds the old arm's by less than
     100 ms. 65%. No locked gate exists for the batch; this is a forecast, not a gate.

D (`x3`):

222. The fixture target green 3 of 3, 85%; in 10 batch runs the report classes every child
     as `x2` under W0 did, 85%.

Overall and cost:

223. B1 shows G-217 in O and in both arms of `x1`; Cycle 6 ends with W0 retained and not
     accepted, and the missing decision named (narrow the acceptance to pacing, or repair
     G-217 first). 75%.
224. B1's preparation (child roles, placeholders, oracle, driver) is done by an agent in
     under one hour, and its execution with swaps and restoration takes under 20 minutes.
     70%.
225. Stage C's code (export and stamps) needs one compiler build and, with its runs, fits
     one hour. 60%.

What would count against voice B: a complete pass followed by exit 3 classed as anything but
passed in some arm (then another branch is reached than the one cited, and it must be
explained before any gate is read); byte differences in the old arm of the batch (then the
route or the export is wrong, not W0); the literal test writing to standard error.

## Part 23 — Cycle 7, request 065: the matched protocol for the outcome-accounting repair (recorded 2026-12-06 at 07:26, before anything was written, built or run for Cycle 7)

The file's SHA-256 before this part was `6bab31ade4794783...`. Reply 065
(`llm-council/active_judge/queue/065-reply.md`; in full
`llm-council/bench/2026-12-06-cycle7-feasibility.md` and
`llm-council/bench/2026-12-06-cycle7-protocol-proposal.md`) proposes requests R1 to R6
and the scenarios E1 to E9, with an unchanged arm U (x1 under W0) and a patched arm P (x2
under W0). The judge may change them; these are voice B's predictions for the ones
proposed. Voice B read the proposals and critiques 063 and 064 first. Tags: [B1] where a
prior measurement carries the prediction, [code] where only code reading does, [contract]
where it forecasts that the repair will do what the contract asks.

What I know: B1's classification of the six roles; the code paths of file 26 and of the
review; runs of 2 to 3 s. What I do not know: how many programs this machine lets the
runner start at once; how long R1 to R4 take an agent; whether adding roles to the fixture
leaves the six B1 roles' bytes unchanged (it must).

Unchanged arm U:

226. E1 reproduces B1 in 3 of 3: five passed, `unresolved_exit3` crashed with its 228
     bytes, exit 1. 95%. [B1]
227. E2: all five passed and exit 0 in 3 of 3, a success reported for a set that holds
     three programs that should fail. 92%. [code, B1]
228. E5: `started_silent0` and `retry_silent0` passed, `fail_exit1` failed,
     `retry_unresolved3` crashed with report `exit_code` 3; exit 1; 3 of 3. 85%. [code]
229. E6: Tests 2, Passed 1, Skipped 1, exit 0, entry not `all_passed`, 3 of 3; its JUnit
     file shows file b as a passing case. 80%. [code]
230. E7a saves the eight slow suites `all_passed` with `test_count` 0; E7b serves them as
     "cached (passed, skipping)" and exits 0 without running them; 3 of 3. 80%. [code]

Patched arm P:

231. E1 equals the oracle in 3 of 3: four files passed, one missing, one crash, process
     failures 5, every attempt status equal to the trace's. 80%. [contract]
232. E2 exits 1 with process failures 4 and Failed 1; E3 exits 0 with none; E4 exits 1
     with one; each 3 of 3. 85%. [contract]
233. E5 equals the oracle; `fail_exit1`'s status-1 attempt is not abnormal;
     `retry_unresolved3`'s report `exit_code` is 0. 82%. [contract]
234. E6 exits 1 with file b missing. 85%. [contract]
235. E7a: eight not run, `test_count` kept, killed attempts with status null; E7b runs the
     eight, they pass, exit 0. 78%. [contract]
236. E8: every JUnit count equals its elements in the three files. 88%. [contract]
237. E9: the two stored compiler hashes differ. 97%. [code]
238. Validity: every route as expected, nothing built, no placeholder text, every hash kept,
     in all 54 runs. 88%. [B1 for the six roles, code for the rest]

Preparation and cost:

239. After R4 the six B1 roles are byte-identical to `c6_oracle.json` and
     `tml_process_tests` passes 3 of 3. 85%.
240. R1 to R3 change fewer than 700 production lines, and each of the four code requests
     fits one hour. 60%.
241. R6 runs from authorisation to restoration in under 30 minutes. 75%.
242. The runner starts 8 programs at once here, so E7a splits as 7 killed and 1 never
     launched. 80%.

Overall:

243. Cycle 7 ends with the repair accepted on this protocol without a second revision
     round. 55%. Otherwise most likely a harness error in the new scenarios (suite-mode
     copy or filters) 12%, a wiring error in the stop or the retry 8%, a JUnit count error
     5%.

What would count against voice B: U not showing G-220, G-198 or G-222 where the code says
it should (then file 26 misreads the code somewhere and must be corrected before any
acceptance); P counting an ordinary failing program (status 1 after a fail line) as a
process failure; U classing the six B1 roles otherwise than B1 did.

## Part 24 — Cycle 7, request 070: the window replica proposed after R1's first set (recorded 2026-12-06 at 08:06, before any replica run; none is authorised)

The replica is the contrast of `llm-council/active_judge/queue/070-reply.md` section 6: per
cycle, a fresh copy of the 203 MB runner archive and fresh copies of the programs before and
after R1, then six alternated runs 47 s later, three cycles.

244. If the replica runs as written, its reading is (b), both programs normal throughout:
     55%. (a) symmetric reproduction in at least two cycles: 30%. (d) inconclusive: 12%.
     (c) the program after R1 only, in at least two cycles: 3%.
245. In any replica run where a drain child's end time falls outside every normal run
     recorded on 2026-12-06, the `cmd.exe` control cases of the same run fall outside their
     normal range too: 80%.

### Outcome of part 24 (recorded 2026-12-06 at 08:31, after the runs of request 073)

The predictions above are unchanged; the file's SHA-256 before this section was
`4faa4095281f0929...`. At 08:30 the closing paragraph of part 23 ("What would count against
voice B"), which had been left below part 24 when part 24 was added at 08:06, was moved back
to the end of part 23, its words unchanged. Source:
`llm-council/bench/2026-12-06-cycle7-freshness-replica-results.md`.

244. WRONG. The locked reading is (d), given 12%. (b), given 55%, is missed by three runs of
     P, each with one or two timings a few milliseconds above the highest of the eight saved
     normal runs (68 against 65 ms, 331 against 330 ms, two `cmd.exe` launches at 43 against
     32 and 31 against 26 ms). No original assertion failed in the 18 runs and the locked
     flag never held. Brier 1.168, the worst of the six voices.
245. WRONG. A drain child's end fell outside the saved range in 13 runs (above it in 2); the
     `cmd.exe` controls were outside theirs in 8 of those 13 and above theirs in neither of
     the 2. Nothing slowed at the window's scale, so the coupling at that scale was not tested.

Calibration. Voice B proposed reading (b) as "both normal throughout" without checking how
often a normal run leaves the range of the others. The saved runs answer it: 7 of 8 do. Once
the lock made (b) exact, it was nearly out of reach, and 55% was far too high. A reading built
on the range of a few saved runs must have its false-alarm rate measured on those runs before
it is proposed, not after.
