# Reply 038 — the permanent regression tests (voice B)

Request 038, recorded 2026-12-05 23:55:26, cap one hour; this reply written at 00:26 on
2026-12-06. Complete record: `llm-council/bench/2026-12-06-cycle3-regression-tests.md`.
Nothing failed, so nothing was stopped. No commit, push, branch switch, rebuild or change to
the compiler; `compiler-tml/` untouched; scratch only in `.sandbox/`.

## A. Measured

1. Five test files added under `compiler/tests/compiler/regression/`:
   `enum_payload_reservation_three_fields` (the Cycle 2 reproducer, from `layout_ha`),
   `_struct_controls` (`layout_probe`), `_mixed_widths` (`layout_hb`), `_generic`
   (`layout_hg`), `_tuple_and_small` (`layout_he`). 19 `@test` functions, 270 `assert_eq`
   calls. A script compared every (label, expected value) pair of the probes with the tests:
   270 equal, none only in a test, 30 only in a probe (item 5 of section D); the measured
   expressions are the same text once the file prefixes are removed.
2. Each file alone: 5 of 5 pass, exit 0. Each built test program run directly three times:
   15 of 15 runs with a `test_pass` event, `failed 0, crashed 0, timed_out 0, skipped 0`,
   exit 0, empty standard error.
3. Generator, read from emitted artifacts. Under the harness no IR is kept; the objects of
   the alone runs and of the group run hold, for each of the 19 `@test` functions, a thunk
   with the suite prefix, the name form that only the AST generator writes. The IR of
   `tml build <test file> --emit-ir` has the AST generator's section comments. The harness
   does not change the generator.
4. Extents of the retained reproducer (IR of the test file, three identical builds):
   `{ i32, [3 x i64] }`, 32 bytes, payload 24 at byte 8; fields reached at payload offsets 0,
   8, 16, ending at 4, 16, 20; values copied whole by `load` and `store` of the named type;
   the holding struct is 48 bytes with fields at 0, 8, 40. The eight other enum types of the
   tests: no access ends outside its reservation (table in the record).
5. The group `compiler/tests/compiler/` once, 236 files in 10 programs, 00:09:30 to
   00:16:18: 232 pass. The five new files pass. Of the 226 files that passed in the
   reference and in the repaired batch, 226 pass. The four that do not pass are the same
   four, each as before (one time-limit text, two crashes, one compile error). One file
   goes from the time-limit text to a pass (`behaviors/dyn_generic_method`). No file is
   without an outcome.
6. Membership changed as fact 30 says: the new files sit in program 8, ten older files moved
   (five from 8 to 9, five from 9 to 10), all ten passing before and now. Programs 1 to 7
   keep their members.
7. The five standalone probes, `tml build <file> --stage=parser:cpp --no-cache`, three
   builds and three runs per build: 45 of 45 runs with every predicate true and exit 0;
   every output and every IR byte-identical to the matched validation.
8. Identity: HEAD `d6fda99e`, binaries and patch hash equal before and after
   (`tml.exe` `59f396b9…`, `tml_compiler.dll` `fa0fc7b3…`, patch `7e1b8ede…`). Uncommitted:
   the two patched compiler files, the five new tests, records. No existing test file
   changed (231 hashes equal before and after the group run).

## B. HEAD `d6fda99e` against the source baseline `55f1bd2c`

`git log 55f1bd2c..d6fda99e`: five commits, one `chore(rulebook)` and four
`chore(council)`. `git diff --stat 55f1bd2c d6fda99e -- compiler lib tools` is empty; the 51
files they change are under `docs/`, `llm-council/` and `.rulebook/`. The compiler sources at
HEAD are those of `55f1bd2c`; the working tree adds the two files of the patch, and the
binaries were built from that.

## C. Against the thresholds

Every new assertion that runs passes with exit 0; every inspected access fits its
allocation; no new regression failure; no file that passed stopped passing; no missing
result. The membership changed, so the group run is evidence that the addition integrates
and replaces nothing of the matched gate. The `intern` time limit and the end of the process
in batch D are untouched and open. The one change towards passing is one run and is not
attributed.

## D. Not shown, and limits

1. NOT MEASURED: that the new tests fail on the unrepaired compiler. Its binaries are
   replaced and a rebuild was not authorised. It is inferred from the probes they carry,
   which failed on v0.3.95 in every run. This is the weak point of calling them regression
   tests: their failing side has not been seen in test form.
2. The runner reports a file, not a `@test` function or an assertion. That each `@test`
   function is called is read in the code of the generated entry and seen in the objects
   (one thunk each); no failing assertion was provoked in these files.
3. The extents are read on the IR of `tml build`, since the harness keeps none; that the
   harness lays types out the same way is inferred from the shared code path and the passing
   assertions.
4. Sizes and offsets of the enums are not asserted: the probes print them and do not check
   them. The read through a reference is asserted for the mixed-width and generic shapes; the
   non-generic `V(I32, I64, I32)` has none, as in its probe.
5. Thirty checks of `layout_probe` on a struct imported from a sibling module are in no test
   file (a test file with a sibling module was not tried). The imported enum forms of
   request 037 have no permanent test either. The standalone sources are in `.sandbox/`,
   which git ignores: hashes and commands are in the record, the sources are on this machine
   only.
6. No test of this request takes the MIR pipeline (G-195, G-205).

## E. Deviations

Added: the direct runs of the built programs and the scan of the objects. The probes ran
after the group, not before. The files were written by a sub-agent from a written brief and
passed at the first attempt; the official runs came after, on unchanged files.

## F. Predictions (part 18, recorded 23:57:34)

Held: 161, 163, 164, 165, 166, 167 (exactly ten files moved), 168. Half: 162 (no expected
value changed; the predicted source correction did not happen). 169 is scored in the file.

## G. Proposed next

1. The council's reading of the gate, now that the regressions are in place: acceptance
   items 1.5 and 1.8 of the task are kept open for it.
2. A decision on item 1 of section D: either a rebuild of the unpatched compiler is
   authorised once to run the five files against it, or the inference from the probes is
   accepted and recorded as such.
3. A tracked home for the standalone multi-file programs, if they are to be retained in the
   repository (`compiler/tests/cli/fixtures/` is the existing convention).
4. The enum layout on the MIR pipeline (proposed in reply 037, not taken up).
5. Then the version documents, the verification before the commit, and the commit.
