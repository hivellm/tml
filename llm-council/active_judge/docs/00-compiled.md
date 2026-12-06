# Compiled state of the council

Long-term memory, kept by voice B. Compiled 2026-12-06 at 00:26, in Cycle 3,
with reply 038. Kept under the 12,000 characters the judge receives; details
are in the files named. "File NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; `bench/` is `llm-council/bench/`.

## Current cycle

**Cycle 3 is open: a bounded repair of the enum layout defect.** Plan
`06-next-cycle-plan.md`; task `phase0y_enum-payload-reservation-matches-access`.

- **Question.** Can enum allocation, payload field access and value-copy
  extent agree after a bounded repair, without breaking the supported
  controls?
- **Product and completion.** A local patch and a runnable regression (the
  failing case of Cycle 2 and the struct controls) with commands, compiler
  identities and raw outcomes. A measured outcome: verified local repair,
  rejected repair or incomplete validation, with the reason. No architecture
  decision.
- **Where it stands.** "Before" side on v0.3.95: the probes
  (facts 24, 31) and the suite (facts 34, 36). Review: reply 022,
  file 14.
  Patch built (fact 37), validated on the probes (fact 38); the four gate
  parts run once (fact 39); the five lost passes repeated and
  traced to two causes outside the repair (fact 42, file 16); imported
  forms checked (fact 43); regression tests added (fact 44). The council
  has not yet read the gate.
- **Compiler.** v0.3.96 since 20:36: sources of `55f1bd2c` plus the
  uncommitted patch, two files. One build tree: the v0.3.95 binaries are
  replaced; one user of the compiler at a time.
- **Constraints.** Matched runs: `tml build <file> --stage=parser:cpp
  --no-cache`, then the program; three builds, three runs per case; results
  on standard error; outputs compared without the memory tracker's warning
  lines (fact 19). Voice B reports commit, binary hashes and
  uncommitted compiler changes with every measurement. The gate is item
  1.8 and the comparison of every test file (fact 34), without
  `compiler-tml/tests/` (frozen tree), which is reported as a gap.

## Facts established

Cycle 1, v0.3.90 (files 01, 05, 06):

1. Test time is the compiler generating IR text for each test file, library
   code included; not the linker, not LLVM (G-001 to G-005).
3. The batch mode is slower than off on a 33-file suite, against every
   voice's prediction (G-085).

Read in code (files 02 and 07):

6. The generator is chosen per file. At least 1,997 of 2,007 test files take
   the AST generator, counted by import lines (G-020, G-110).

After Cycle 1 (file 09):

13. Run-time results are not stable: `std/db`, same binary, gave 10, 12, 7
    and 7 failing files (G-136).

Cycle 2 (files 11 and 12):

16. Structs agree: declared size and offsets, 90 predicates, every run. One
    type line is the single authority inside a unit (G-150).
17. `V(I32, I64, I32)` is emitted as `{ i32, [2 x i64] }` and accessed
    through `{ i32, i64, i32 }`: the third field is stored and loaded at
    bytes [24,28) of a 24-byte value: never read back, the sentinel
    before the value overwritten, a segmentation fault in 15 of 15 runs,
    not located (G-151 to G-153).
19. Probes: section comments tell the generators apart; `println` does not
    flush, so print on standard error; built programs print tracker warnings
    with addresses (G-154).

After Cycle 2 (file 13):

20. Committed on `fix/review-2026-12-followups`, not pushed: v0.3.93,
    v0.3.94, v0.3.95 (`55f1bd2c`).
22. Found, not repaired: same-named library functions (80 names, G-179)
    and types (29, G-169) collide; a value in a local `Maybe` is never
    dropped (G-177); the HTTP router reads freed strings (G-180).
23. The default `tml build` failed for every program with two or more
    functions from April 2026 to v0.3.94 and no test saw it (G-182).
    Repaired in v0.3.95.
24. Cycle 3 baseline on v0.3.95
    (`bench/2026-12-05-cycle3-baseline.md`): as facts 16 and 17, 9 of 9
    runs.
25. Four files of `lib/core/tests` still crash: `option_zip`,
    `option_zip_with2`, `option_inspect`, `outcome_transpose2`. Not traced.

Read in code for request 022 (file 14); nothing was run:

26. Five sites of the AST generator write an enum's type line; the first to
    run in a unit decides. The declaration site (A1), the generic-instance
    site (A2) and the generic-struct dependency site (A4) add field sizes
    with no alignment: the measured defect. The registry site (A3) aligns
    fields. A5 writes a tag and no payload (G-190).
28. Access takes the payload's shape from elsewhere: construction from the
    argument values' types, `when` from the declared types, drop code from
    its own table (G-192). Every `when` result lives in a fixed 32-byte slot
    (G-193). MIR has its own rules (G-195).
30. A new test file moves the composition of its group (G-197).

Added baseline, request 025
(`bench/2026-12-05-cycle3-added-baseline.md`), 9 of 9 runs:

31. Three controls pass. Six shapes, `(I8, I64, I8)` and a tuple field
    among them, lose every field at or beyond the reservation, in every
    stage; no crash. IR: 63 loads and stores end outside their object,
    none on a control.

Reference gate, requests 026 to 030
(`bench/2026-12-05-cycle3-gate-reference-A.md` to `-D.md`, `-repeat.md`):

34. Without `compiler-tml/tests/` (69 files) the suite is four parts by
    whole groups, one run each on v0.3.95: A 350 files, 306 pass; B 804,
    757; C 397, 341; D 485, 406. In all 1810 pass, 225 do not (94 at
    compile or link), 1 has no result.
35. A test that prints without ending the line loses its result: the
    runner counts the file nowhere ("Skipped: 1") and exits 0 (G-198).
36. Six groups of fact 34 again: of 490 files 426 pass, 418 before; 18
    end differently, 8 from not passing to passing, none the other way,
    so fail-then-pass after the repair needs repeats.

The repair, uncommitted (`queue/031-reply.md`):

37. One helper gives the padded size and alignment of a variant's field
    types; A1 and A2 reserve the larger of the old sum and that. An unknown
    layout keeps the old sum and writes an IR comment.
38. Matched validation (`bench/2026-12-05-cycle3-matched-validation.md`):
    five probes, 45 runs: every predicate passes, exit code 0, no crash,
    no load or store outside its object; the IR differs in seven enum
    type lines only. Crash cause not located.
39. The gate on v0.3.96, one run each
    (`bench/2026-12-05-cycle3-gate-repaired-AB.md`, `-CD.md`): passes
    306, 758, 348, 404 (reference 306, 757, 341, 406), 1816 of 2036 files
    (1810). Five reference passes lost (`alloc/heap_set_fmt`,
    `msgpack/reader`, `writer`, `crypto/rsa`, `intern/basic`; fact 42);
    eleven go the other way; the compile failures are the same.
40. Request 034
    (`bench/2026-12-05-cycle3-unknown-layouts-and-alloc-repeats.md`): a
    run of 32 files or more puts the captured library text before every
    test, with 11 unknown-layout comments (one field each, 8 bytes kept,
    none too small); small runs and `tml build` do not. `alloc` alone
    three times: 45 of 45 pass.
42. Request 036 (`bench/2026-12-05-cycle3-candidate-repeats.md`, file
    16). The three folders three times: `reader`, `writer`, `rsa` pass;
    `intern/basic` and `crypto/key` get the time-limit text once. Run
    directly, a normal test has a limit of 100 ms and the runner prints
    10000 ms (G-201); the crypto program is ended in
    52 of 60 runs under load. Every `msgpack`
    test frees one buffer twice, on a path with no enum (G-203); the
    first file of a process takes the heap-corruption report and later
    files pass, so `reader` and `writer` pass after `float_bin_ext` and
    fail alone, 15 of 15 (G-202). Not explained: the process ended
    during file 0 in batch D; `intern/basic` ended under the runner
    only.
43. Request 037 (`bench/2026-12-05-cycle3-imported-layout-probes.md`,
    file 17), 126 runs: an imported enum, generic or not, has
    `{ i32, [3 x i64] }` and its local control's output; so does a
    module with the struct declared before its enum (A3 writes that
    line, not A5). A5 is reached when the module declares only the
    enum: the build is refused (G-204). A file with no import and no
    generic goes to MIR, which refused three controls with an internal
    error (G-205); MIR's enum layout is unmeasured.
44. Request 038 (`bench/2026-12-06-cycle3-regression-tests.md`): five
    test files `regression/enum_payload_reservation_*` carry the probes'
    checks, 270 assertions; each passes alone and in its group, built by
    the AST generator (read from the objects). The group with them, 236
    files: 232 pass, the 226 earlier passes kept. Not run on the
    unrepaired compiler.

## Decided; do not reopen

- Method and rules: `rules.md`. Everything in the repository is in English.
  Repository rules are constraints, not topics. (The owner's orders.)
- **Cycle 1** (`02-test-loop-decision.md`): repair the native test loop
  first; a VM or interpreter is rejected as a current test-speed measure; a
  supplementary engine is a separate decision for the owner. Do not change
  the batch threshold from one suite; do not start the
  one-executable-on-threads work.
- **Cycle 2** (`05-layout-experiment-decision.md`): the duplicated enum
  reservation and access rules give wrong behaviour on the tested path;
  repair that defect locally and keep the reproducer as a regression. No
  redesign, no generator retired, no claim that layouts are correct in
  general. `owner-pending-semantic-spine.md` stays with the owner.
- Withdrawn, not to be repeated: "contracts were never built"; "two dead MIR
  builders are still compiled"; "no automated gate ever ran the TML suite";
  "a missing keyword proves a missing mechanism".

## The owner's answers (2026-12-05)

- Done with approval: v0.3.91 to v0.3.95.
- Approved, not started: the C++ tests run automatically (`phase0q`); measure
  the optimised compiler (`phase0s`); profile IR generation (`phase0t`).
- The order: carry out the tasks filed from the council's recommendations
  (`phase0y` is Cycle 2's). "Keep" and "defer" items get no task and stand
  as written in the `owner-pending-*` documents.
- Rows 20 to 27 of `llm-council/STATUS.md` are voice B's own recommendations;
  no voice has seen them and the owner has not answered them.
- The VM idea means a stable core compiled once (file 08): a candidate for a
  later cycle.

## Open questions

- This cycle: how the gate is read given fact 42; the enum layout on
  the MIR pipeline (fact 43, G-195); H6 to H9 and H11 of file 14.
- What corrupts memory in the suites of G-134 beyond the router (G-180) and
  the two `std/db` files (G-181); whether the enum defect is part of it (H5).
- `phase0s`, `phase0t`, file 08; which generator each test takes when it
  runs.

## Recurring traps

- "Tests are slow because of the linker": measured false (fact 1).
- Documents and earlier analyses, voice B's included, had errors: read the
  code again before a recommendation rests on a statement.
- "Done" by checkbox, and agreement among voices (fact 3): neither is
  evidence.
- A passing suite says nothing about the path it did not take (facts 6, 23).
- One run is one sample (fact 13).
- A probe can fail for a reason unrelated to its question (fact 22): check
  the control case first.
- A crash seen in one probe is not a property of the defect (fact 31).
- An unchanged sentinel proves nothing unless the IR shows where the writes
  go (fact 17).
- "No failure entry" is not "passed" (fact 35).
- A small run is not a small batch (fact 40).
- A control can take another generator than its subject (fact 43).
- A time-limit text is a limit of 100 ms; a pass after a caught crash in
  the same process is no evidence (fact 42). Run the built program first.
- The loop that produces only documents: see the brake in `rules.md`. The
  owner asked at 20:15 if too much time goes into a conclusion; no
  order.
