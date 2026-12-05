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
