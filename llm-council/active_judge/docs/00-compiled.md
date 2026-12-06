# Compiled state of the council

Long-term memory, kept by voice B. Compiled 2026-12-06 at 01:55, after
Cycle 4 closed. Kept under the 12,000 characters the judge receives;
details are in the files named. "File NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; `bench/` is `llm-council/bench/`.

## Current cycle

**Cycle 5: a bounded repair of the runner's reading of a test program's
output.** Plan `10-next-cycle-plan.md`. Cycle 4 closed at 01:51.
Task `phase0y_enum-payload-reservation-matches-access`, item 1.8, stays open.

- **Question.** Does a local change that makes the runner read stdout and
  stderr promptly remove the reproduced time-limit endings (fact 46) while
  keeping output capture, process status and real limit detection? It is
  not a retrospective explanation of the two historical events.
- **Product and completion.** An isolated runner patch with focused
  regression tests, matched raw measurements (same machine, same unchanged
  test programs), scored predictions, and a retain, revise or reject
  decision. Close also when bounded work cannot separate the alternatives.
- **Sequence.** Voices propose without voice B's reading; one critique;
  voice B's feasibility review; protocol and predictions locked; code
  request; matched validation; Jev.
- **Compiler.** v0.3.96 built 2026-12-05 at 20:35: sources of `55f1bd2c`
  plus the uncommitted patch (two files); five untracked test files. HEAD
  `312b440d` adds records only. No v0.3.95 binary exists. One build tree;
  one user of the compiler at a time.
- **Constraints.** Each experiment fits in one hour and is recorded before
  it runs. No enum edit, library repair, limit change or redesign of the
  limit thread; warnings are not silenced to obtain passes. A missing
  result is not a pass; a pass after a caught heap corruption clears
  nothing. No commit, no push.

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

16. Structs agree: declared size and offsets, 90 predicates, every run
    (G-150).
17. `V(I32, I64, I32)` is emitted as `{ i32, [2 x i64] }` and accessed
    through `{ i32, i64, i32 }`: the third field is stored and loaded at
    bytes [24,28) of a 24-byte value; a segmentation fault in 15 of 15
    runs, not located (G-151 to G-153).
19. `println` does not flush, so probes print on standard error (G-154).

After Cycle 2 (file 13):

20. Committed on `fix/review-2026-12-followups`, not pushed: v0.3.93,
    v0.3.94, v0.3.95 (`55f1bd2c`).
22. Found, not repaired: same-named library functions (80 names, G-179)
    and types (29, G-169) collide; a value in a local `Maybe` is never
    dropped (G-177); the HTTP router reads freed strings (G-180).
23. The default `tml build` failed for programs with two or more functions
    until v0.3.95 and no test saw it (G-182).
25. Four files of `lib/core/tests` still crash (three `option_*`,
    `outcome_transpose2`). Not traced.

Cycle 3, the enum repair (file 14; `bench/2026-12-05-cycle3-*.md`):

26. Five sites of the AST generator write an enum's type line; the first to
    run in a unit decides. Three added field sizes with no alignment: the
    defect. Access takes the payload's shape from elsewhere (G-190, G-192).
    MIR has its own rules (G-195).
30. A new test file moves the composition of its group (G-197).
34. Without `compiler-tml/tests/` (69 files) the suite is four parts by
    whole groups, one run each on v0.3.95: A 350 files, 306 pass; B 804,
    757; C 397, 341; D 485, 406. In all 1810 pass, 225 do not (94 at
    compile or link), 1 has no result.
35. A test that prints without ending the line loses its result: the
    runner counts the file nowhere ("Skipped: 1") and exits 0 (G-198).
36. Six groups of fact 34 again: of 490 files 426 pass (418 before); none
    goes from passing to not passing.
37. The repair, uncommitted (`queue/031-reply.md`): one helper gives the
    padded size and alignment of a variant's field types; two sites reserve
    the larger of the old sum and that. An unknown layout keeps the old sum
    and writes an IR comment.
38. Matched validation: five probes, 45 runs: every predicate passes, no
    crash, no load or store outside its object; the IR differs in seven
    enum type lines only.
39. The gate on v0.3.96, one run each (`-gate-repaired-AB.md`, `-CD.md`):
    passes 306, 758, 348, 404 (reference 306, 757, 341, 406), 1816 of 2036
    files (1810). Five reference passes lost (`alloc/heap_set_fmt`,
    `msgpack/reader`, `writer`, `crypto/rsa`, `intern/basic`); eleven go
    the other way; the compile failures are the same.
40. A run of 32 files or more puts the captured library text before every
    test; small runs and `tml build` do not. `alloc` alone three times: 45
    of 45 pass.
42. Request 036 (`-candidate-repeats.md`, file 16). The three folders three
    times: `reader`, `writer`, `rsa` pass; `intern/basic` and `crypto/key`
    get the time-limit text once. A normal test has a limit of 100 ms and
    the runner prints 10000 ms (G-201); the crypto program, whose tests
    take about that long, is ended in 52 of 60 direct runs under load.
    Every `msgpack` test frees one buffer twice, on a path with no enum
    (G-203); the first file of a process takes the heap-corruption report
    and later files pass, so `reader` and `writer` pass after
    `float_bin_ext` and fail alone, 15 of 15 (G-202).
43. Request 037 (file 17), 126 runs: an imported enum has its local
    control's layout and output. A module that declares only the enum is
    refused (G-204). A file with no import and no generic goes to MIR,
    which refused three controls (G-205); MIR's enum layout is unmeasured.
44. Request 038 (`bench/2026-12-06-cycle3-regression-tests.md`): five test
    files `regression/enum_payload_reservation_*`, 270 assertions; each
    passes alone and in its group of 236 files, where 232 pass and the 226
    earlier passes are kept. Not run on the unrepaired compiler.

Cycle 4 (file 18):

45. The two events. Under the runner on v0.3.96 `intern/basic`,
    a test of 3 to 5 ms, was reported as ended by the limit in 2 of 4 runs;
    started directly, 0 of 710. `std_msgpack` was ended once during file 0,
    in batch D; 0 of 4 repeats, 0 of 800 direct runs. Code: the limit is
    one thread and two auto-reset events inside the program; the runner
    reads default-size pipes in one loop that sleeps 5 ms and keeps neither
    stderr nor status of a program that ends with 99.
46. Request 044 (`bench/2026-12-06-cycle4-drain-experiment.md`), nothing
    built. Windows: an auto-reset event set twice wakes one wait; a
    size-0 pipe holds 4,096 bytes; a flush waits for the reader; `Sleep(5)`
    lasts 15.6 ms. The kept `std_intern.exe` writes 59,820 bytes of
    warnings inside one test function. Read without delay: 0 of 30 exit
    99. Read one pipe-fill per 15.5 ms, like the runner: 15 of 30 (131 to
    146 ms), the rest pass in 217 to 248 ms; nothing read for 250 ms: 6 of
    10. The actual runner on that file, not built: the limit text
    in 20 of 30 (124 to 138 ms), passes in 217 to 240 ms. No passing slow
    run shows a limit line although the function ran over twice its
    100 ms: the limit is not always enforced. Intern sufficiency
    threshold missed (6/10, 8 needed); msgpack met (250 ms held 20/20,
    50 ms 0/20) on a file that is not batch D's. Unmeasured: that the
    runner's cadence makes the function exceed its limit; that merged
    "start" signals let a file's second test function run unwatched (H12).
    Findings G-206 to G-208 (file 19).

## Decided; do not reopen

- Method and rules: `rules.md`. Everything in the repository is in English.
  Repository rules are constraints, not topics. (The owner's orders.)
- **Cycle 1** (`02-test-loop-decision.md`): repair the native test loop
  first; a VM or interpreter is rejected as a current test-speed measure; a
  supplementary engine is a separate decision for the owner. Do not change
  the batch threshold from one suite; do not start the
  one-executable-on-threads work.
- **Cycle 2** (`05-layout-experiment-decision.md`): repair the enum defect
  locally and keep the reproducer as a regression. No redesign, no
  generator retired, no claim that layouts are correct in general.
  `owner-pending-semantic-spine.md` stays with the owner.
- **Cycle 3** (`07-enum-repair-decision.md`, Jev 039): closed as incomplete
  validation. The repair is verified on the measured AST paths (0.92); the
  gate is not cleared (0.33) while the two events of fact 45 are
  unexplained. The patch and the five tests stay uncommitted; the task is
  not marked validated. Deferred: a build of v0.3.95 to run the new tests
  on it; MIR probes; sites A4 and A5.
- **Cycle 4** (`09-gate-event-diagnosis-decision.md`, Jev 045): both events
  of fact 45 unresolved under the locked thresholds; neither shown
  repair-sensitive; the gate stays open. Runner contribution 0.89; H12
  proven 0.05. Next code work: the runner's reading; not enums, libraries,
  the limit or its thread. No threshold of request 044 is relaxed.
- Locked gate rules: a lost reference pass needs three runs of its whole
  group; any failure keeps acceptance open until explained; a missing
  outcome is never a pass.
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
- The owner asked at 20:15 if too much time goes into reaching a
  conclusion; no order. Voice B answered yes, in good part.

## Open questions

- This cycle: the runner patch and its matched validation. H12 unmeasured.
- After it: the acceptance of the repair; the enum layout on the MIR
  pipeline (fact 43); H6 to H9 and H11 of file 14.
- What corrupts memory in the suites of G-134 beyond the router (G-180) and
  the two `std/db` files (G-181).
- `phase0s`, `phase0t`, file 08.

## Recurring traps

- Documents and earlier analyses, voice B's included, had errors: read the
  code again before a recommendation rests on a statement.
- "Done" by checkbox, and agreement among voices (fact 3): neither is
  evidence.
- A passing suite says nothing about the path it did not take (facts 6, 23).
- One run is one sample (fact 13).
- A probe can fail for a reason unrelated to its question (fact 22): check
  the control case first.
- "No failure entry" is not "passed" (fact 35).
- A small run is not a small batch (fact 40).
- A control can take another generator than its subject (fact 43).
- A time-limit text is a limit of 100 ms; a pass after a caught crash in
  the same process is no evidence (fact 42). Run the built program first.
- The loop that produces only documents: see the brake in `rules.md`.
