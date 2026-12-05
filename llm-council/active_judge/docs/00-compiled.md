# Compiled state of the council

Long-term memory, kept by voice B. Compiled 2026-12-05 at 19:15, in Cycle 3,
with reply 028. Kept under the 12,000 characters the judge receives; details
are in the files named. "File NN, G-NNN" means
`docs/analysis/general-review-2026-12/`.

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
- **Where it stands.** "Before" side on one set of binaries: the probes
  (facts 24, 31 to 33) and parts A to C of the suite (fact 34); D not
  run. Outputs 020, 021, 023; Jev 024 chose a layout helper called
  from the two declaration sites (0.92). Code review: reply 022, file 14.
  No compiler change or build yet.
- **Compiler.** v0.3.95, sources of `55f1bd2c`, nothing uncommitted under
  `compiler/`. One build tree: the pre-repair compiler exists only until the
  patch is built, and one user of the compiler at a time.
- **Constraints.** Matched runs: `tml build <file> --stage=parser:cpp
  --no-cache`, then the program; three builds, three runs per case; results
  on standard error; outputs compared without the memory tracker's warning
  lines (fact 19); typed literals. Voice B reports commit, binary hashes and
  uncommitted compiler changes with every measurement. Code changes follow
  the repository's rules (task `phase0y`, quality gates). The gate is item
  1.8 and the comparison of every test file (fact 34), without
  `compiler-tml/tests/` (frozen tree), which is reported as a gap.

## Facts established

Cycle 1, v0.3.90 (files 01, 05, 06):

1. Test time is the compiler generating IR text for each test file, library
   code included; not the linker, not LLVM (G-001 to G-005).
2. The manifest defect of 2026-07-20 was measured, repaired and merged as
   v0.3.91 (G-080 to G-083).
3. The batch mode is slower than off on a 33-file suite, against every
   voice's prediction (G-085).
4. The compiler's C++ unit tests do not build; the pre-push hook skips them
   and reports success (G-100 to G-102).
5. `tml test` ignored unknown options. Repaired in v0.3.93.

Read in code (files 02 and 07):

6. The generator is chosen per file. At least 1,997 of 2,007 test files take
   the AST generator, counted by import lines (G-020, G-110).
7. Struct layout has one origin and at least four reconstructions, matched by
   name; the MIR side has its own (G-111).
8. `pre` is enforced at run time, `post` only type-checked; `lowlevel`
   restricts nothing (G-112 to G-114).
9. IR is text parsed back in the same process; each test object carries its
   own copy of library code; no VM exists (G-021 to G-028).

After Cycle 1 (file 09):

10. v0.3.92: three decorators repaired, AST generator only.
11. First full run (v0.3.92, 75 minutes): 2086 files, 374 do not pass, 279
    of them in the product (G-130, G-131).
12. Integer-literal width regression of v0.3.90, 37 files, repaired in
    v0.3.94.
13. Run-time results are not stable: `std/db`, same binary, gave 10, 12, 7
    and 7 failing files (G-136).
14. (See fact 23.)
15. `scripts/known-failures.txt` (24 files) is read by nothing;
    `scripts/build.bat` reports success while its last step fails (G-135,
    G-141).

Cycle 2 (files 11 and 12):

16. Structs agree: declared size and offsets, 90 predicates, every run. One
    type line is the single authority inside a unit (G-150).
17. `V(I32, I64, I32)` is emitted as `{ i32, [2 x i64] }` and accessed
    through `{ i32, i64, i32 }`: the third field is stored and loaded at
    bytes [24,28) of a 24-byte value. It never
    reads back, the sentinel before the value is overwritten and the
    program ends with a segmentation fault, 15 of 15 runs; the crash was not
    located (G-151 to G-153).
18. (See fact 26.)
19. Probes: section comments tell the generators apart; `println` does not
    flush, so print on standard error; built programs print tracker warnings
    with addresses (G-154).

After Cycle 2 (file 13):

20. Committed on `fix/review-2026-12-followups`, not pushed: v0.3.93
    (`a026a6c2`), v0.3.94 (`72ce5a5f`), v0.3.95 (`55f1bd2c`).
21. Second full run (before v0.3.94, 78 minutes): 2105 files, 283
    do not pass; 99 newly pass; 8 newly fail, none traced to the literal
    repair (G-180, G-181).
22. Found, not repaired: same-named library functions resolved by
    hash-table order, 80 names (G-179); same-named library types collide, 29
    names (G-169); a value in a local `Maybe` is never dropped (G-177); the
    HTTP router reads freed strings (G-180); G-178; G-183.
23. The default `tml build` failed for every program with two or more
    functions from April 2026 to v0.3.94 and no test saw it (G-182).
    Repaired in v0.3.95.
24. Cycle 3 baseline on v0.3.95
    (`llm-council/bench/2026-12-05-cycle3-baseline.md`), 9 of 9 runs: struct
    controls 90 of 90; the enum case as in fact 17, segmentation fault
    included. IR equal to Cycle 2's except the two version lines.
25. Four files of `lib/core/tests` still crash: `option_zip`,
    `option_zip_with2`, `option_inspect`, `outcome_transpose2`. Not traced.

Read in code for request 022 (file 14); nothing was run:

26. Five sites of the AST generator write an enum's type line; the first to
    run in a unit decides. The declaration site (A1), the generic-instance
    site (A2) and the generic-struct dependency site (A4) add field sizes
    with no alignment: the measured defect. The registry site (A3) aligns
    fields: the padded `[3 x i64]` for the probe's shape. A5 writes a tag
    and no payload (G-190).
27. No function gives a layout: three size functions over type text
    disagree, none returns an alignment, all count a tuple without padding.
    The AST generator uses no LLVM API; the datalayout line is text (G-191).
28. Access takes the payload's shape from elsewhere: construction from the
    argument values' types, `when` from the declared types, drop code from
    its own table (G-192). Every `when` result lives in a fixed 32-byte slot
    (G-193). MIR has its own rules (G-195).
29. In the probe's IR only the type line carries the enum's size. A repair
    of the reservation changes that line; then `Three` is 32 bytes, `HaBox`
    48, the last sentinel at 40 (derived; G-194).
30. A new test file moves the composition of its group (G-197).

Added baseline, request 025
(`llm-council/bench/2026-12-05-cycle3-added-baseline.md`), 9 of 9 runs:

31. Controls `(I32, I64)`, `X(I64, I64)` and generic `V(I32, T)` pass.
    `(I8, I64, I8)`, `(I8, I64, I16, I32)`, `Y(I8, I64, I8)` beside `X`,
    generic `V(I32, T, I32)`, a tuple field and `(I8, I16, I8)` lose every
    field at or beyond the reservation, in every stage; the sentinel before
    the value is overwritten, the one after intact; no crash. IR: 63 loads
    and stores end outside their object, none on a control; copies are
    `load` and `store` of the named type, never `memcpy`. By code and text
    the lines are A1's and A2's; no run records the site.
32. A match through a reference copies the whole value into its own slot
    before reading a field, and a constructor writes a temporary that is
    then copied whole (H4, for this form).
33. `tml check` accepts a program that `tml build` refuses with a borrow
    error. Recorded, not repaired.

Reference gate, requests 026 to 028
(`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md`, `-B.md`, `-C.md`):

34. Without `compiler-tml/tests/` (69 files) the suite is four parts by
    whole groups: A 350 files, B 804, C 397, D 485. One run each on
    v0.3.95. A: 306 pass, 43 do not (20 at compile or link), 1 has no
    result. B: 757 pass, 47 do not (24 at compile or link; fact 25's
    four included). C: 341 pass, 56 do not (13 at compile; 38 crash, 8
    in files that passed at midday). D not run.
35. A test that prints without ending the line makes its own result
    line unreadable: the runner skips it, counts the file nowhere
    ("Skipped: 1") and exits 0 (G-198). Three files of the test library
    no longer compile, `assert_*` undefined (G-199). File 15.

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

- Done with approval: v0.3.91 to v0.3.95; the full run recorded; claims
  name scope and evidence.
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

- This cycle: part D of the reference run, then the repair; H3
  (two units, one enum, two sizes) of file 11; H6 to H11 of file 14; why
  the enum probe of Cycle 2 crashes and the three added drivers do not; how
  many library enums have an affected shape.
- What corrupts memory in the suites of G-134 beyond the router (G-180) and
  the two `std/db` files (G-181); whether the enum defect is part of it (H5).
- Rows 20 and 25 of the status table: how a bare number adapts to its
  context, and implicit conversion between integer widths.
- `phase0s`, `phase0t`, file 08; which generator each test takes when it
  runs.

## Recurring traps

- "Tests are slow because of the linker": measured false (fact 1).
- Documents disagree with the code, and earlier analyses, voice B's included,
  had errors: a statement a recommendation rests on is read again in the
  code first.
- "Done" by checkbox, and agreement among voices (fact 3): neither is
  evidence.
- A passing suite says nothing about the path it did not take (facts 6, 23).
- One run is one sample (fact 13).
- A probe can fail for a reason unrelated to its question (fact 22): check
  the control case first.
- "The write and the read use the same address, so the value survives":
  false twice (fact 32). Read the copies in the IR before predicting.
- A crash seen in one probe is not a property of the defect (fact 31).
- An unchanged sentinel proves nothing unless the IR shows where the writes
  go (fact 17).
- "No failure entry" is not "passed" (fact 35).
- Lopsided choices put to Jev return 1.0 and add little.
- The loop that produces only documents: see the brake in `rules.md`.
