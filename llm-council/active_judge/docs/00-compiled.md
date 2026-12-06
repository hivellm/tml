# Compiled state of the council

Long-term memory, kept by voice B. Compiled 2026-12-06 at 06:19, after
reply 061. "File NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; `bench/` is `llm-council/bench/`.

## Current cycle

**Cycle 6: bounded validation of the retained runner rule W0.** Plan
`12-next-cycle-plan.md`; decision `11-runner-drain-decision.md`. Facts:
file 23 (fact 52). Task `phase0z_test-runner-reads-output-promptly`, items
1.10 to 1.12; item 1.8 of `phase0y` stays open.

- **Question.** Can W0 become an isolated production patch with sound
  regression coverage, exact output capture and correct process outcomes
  when several programs run at once?
- **Product and completion.** A warning-free burst regression; old rule
  against W0 in the real runner with programs alive at once, bytes and
  outcomes checked against a known oracle; the patch without switch and
  trace, verified again; scored predictions; retain, revise or reject,
  or the exact missing decision.
- **Sequence.** Proposals 056, critiques 057; B's review 058 (blocker
  first; `bench/2026-12-06-cycle6-*.md`); B1 prepared (060), measured
  (061, fact 53).
- **Compiler.** v0.3.96 (`55f1bd2c` plus the uncommitted enum patch) and
  `tests.json` in place. The runner change is uncommitted; its build `x1`
  is kept as two library files. HEAD `078c4a5f`: records only. One build
  tree, one user at a time.
- **Constraints.** Each experiment fits in one hour and is recorded before
  it runs. No enum edit, library repair, warning suppression, limit
  change, watchdog redesign or handle repair (G-210). A pass after a
  caught heap corruption clears nothing. No commit, no push.

## Facts established

Cycle 1, v0.3.90 (files 01, 05, 06):

1. Test time is the compiler generating IR text for each test file, library
   code included; not the linker, not LLVM (G-001 to G-005).

Read in code (files 02 and 07):

6. The generator is chosen per file. At least 1,997 of 2,007 test files take
   the AST generator (G-020, G-110).

After Cycle 1 (file 09):

13. Run-time results are not stable: `std/db`, same binary, gave 10, 12, 7
    and 7 failing files (G-136).

Cycle 2 (files 11 and 12):

17. `V(I32, I64, I32)` is emitted as `{ i32, [2 x i64] }` and accessed
    through `{ i32, i64, i32 }`: the third field is stored and loaded at
    bytes [24,28) of a 24-byte value; a segmentation fault in 15 of 15
    runs, not located (G-151 to G-153).

After Cycle 2 (file 13):

20. Committed on `fix/review-2026-12-followups`, not pushed: v0.3.93,
    v0.3.94, v0.3.95 (`55f1bd2c`).
22. Found, not repaired: same-named library functions (G-179) and types
    (G-169) collide; a value in a local `Maybe` is never dropped (G-177);
    the HTTP router reads freed strings (G-180).
23. The default `tml build` failed for programs with two or more functions
    until v0.3.95 and no test saw it (G-182).

Cycle 3, the enum repair (file 14; `bench/2026-12-05-cycle3-*.md`):

26. Five sites of the AST generator write an enum's type line; the first to
    run in a unit decides. Three added field sizes with no alignment: the
    defect. Access takes the payload's shape from elsewhere (G-190, G-192).
30. A new test file moves the composition of its group (G-197).
34. The reference gate on v0.3.95, without `compiler-tml/tests/`, four
    parts, one run each: 1810 of 2036 files pass, 225 do not (94 at
    compile or link), 1 has no result.
35. A test that prints without ending the line loses its result: the
    runner counts the file nowhere and exits 0 (G-198).
37. The repair, uncommitted (`queue/031-reply.md`): two sites reserve the
    larger of the old sum and the padded size of a variant's fields; an
    unknown layout keeps the old sum and writes an IR comment.
38. Matched validation: five probes, 45 runs: every predicate passes, no
    crash, no load or store outside its object; the IR differs in seven
    enum type lines only.
39. The gate on v0.3.96, one run each:
    passes 306, 758, 348, 404 (reference 306, 757, 341, 406), 1816 of 2036
    files (1810). Five reference passes lost, eleven gained; the compile
    failures are the same.
40. A run of 32 files or more puts the captured library text before every
    test; small runs and `tml build` do not.
42. Request 036 (file 16). A normal test has a limit of 100 ms; the
    runner prints 10000 ms (G-201). Every `msgpack` test frees one buffer
    twice, with no enum involved (G-203); only the first file of a process
    takes the heap-corruption report, so `reader` and `writer` pass in the
    group and fail alone, 15 of 15 (G-202).
43. Request 037 (file 17), 126 runs: an imported enum has its local
    control's layout and output. A file with no import and no generic
    goes to MIR, which refused three controls (G-205); MIR's enum layout
    is unmeasured.
44. Request 038: five files `regression/enum_payload_reservation_*` pass
    alone and in their group of 236; not run on the unrepaired compiler.

Cycle 4 (file 18):

45. The two events. Under the runner on v0.3.96 `intern/basic`
    was reported as ended by the limit in 2 of 4 runs;
    started directly, 0 of 710. `std_msgpack` was ended once during file 0,
    in batch D; 0 of 4 repeats, 0 of 800 direct runs. The runner keeps
    neither stderr nor status of a program that ends with 99 (G-207).
46. Request 044 (`bench/2026-12-06-cycle4-drain-experiment.md`). A size-0
    pipe holds 4,096 bytes; `Sleep(5)` lasts 15.6 ms. `std_intern.exe`
    writes 59,820 bytes of warnings in one test function. Read without
    delay: 0 of 30 exit 99; one pipe-fill per 15.5 ms: 15 of 30, the rest
    pass in 217 to 248 ms: the 100 ms limit is not always enforced.
    Unmeasured: H12 (merged "start" signals leave a second test function
    unwatched). G-206 to G-208 (file 19).

Cycle 5 (files 20 to 22):

47. One loop in one thread serves all test programs: per pass three
    reads of what each pipe holds, then `sleep_for(5 ms)`. It applies no
    deadline: `opts.timeout` is never used, so only the limit inside the
    program ends a test (G-200). The runner is in
    `plugins/tml_compiler.dll`; when that file's CRC changes, every
    cached test program is deleted.
48. Reply 048 (`bench/2026-12-06-cycle5-feasibility.md`, file 21). With no
    `tests.json` the runner runs the programs on disk and deletes none.
    On a normal end `Process` closes no handle (G-210); `wait()` reads
    once per 50 ms (G-211).
49. Request 050: on a surrogate reader both rules gave 0 of 30 against 22
    of 30 for `Sleep(5)`; every voice had put 0.5 to 0.95 on a failure of
    W0.
50. Request 053: the experimental build `x1`: arms by
    `TML_EXPERIMENT_POLL_ARM` (unset: the old rule), trace by
    `TML_EXPERIMENT_POLL_TRACE`; C++ target `tml_process_tests`.
51. Request 054, `x1`, 270 runs, one program each.
    Interning, ended by the limit: O 21 of 30, A 15 of 30; W0 0 of 60, W2
    0 of 60, all with 59,820 bytes. Target green
    three times each; silent control 10 of 10 and MessagePack unchanged
    in every arm. Silent passes per second: W0 1.09 times A, W2
    28 (1.5 allowed): W2 fails that gate alone. By the gates W0 is
    retain-eligible, W2 revise. One program alive in every run; machine
    load unmeasured.

Cycle 6 (files 23 to 25):

52. INVALID FREE (G-212) comes from the memory tracker `tml test` builds
    in by default; the burst test builds a text per line. Stderr content
    differed in every run; only lengths repeat. Up to 8 programs run at
    once, started inside the loop (about 9 ms each, nothing read
    meanwhile, G-219); no option sets the number (G-216). The trace has
    durations, no instants.
53. B1 (061; file 25; `bench/2026-12-06-cycle6-b1-*.md`), nine valid runs:
    O, old and W0 all pass `g217_exit3` and `retry_exit3` (status unread
    once a result exists, G-217) and `silent_exit0` (no result, status 0,
    G-220), and class the unresolved crash exactly. W0 changed nothing.
    The report's exit code is 0 even for the crash (G-221).

## Decided; do not reopen

- Method and rules: `rules.md`. Everything in the repository is in English.
  Repository rules are constraints, not topics. (The owner's orders.)
- **Cycle 1** (`02-test-loop-decision.md`): repair the native test loop
  first; a VM or interpreter is rejected as a current test-speed measure; a
  supplementary engine is a separate decision for the owner.
- **Cycle 2** (`05-layout-experiment-decision.md`): repair the enum defect
  locally and keep the reproducer as a regression. No redesign, no
  generator retired, no claim that layouts are correct in general.
  `owner-pending-semantic-spine.md` stays with the owner.
- **Cycle 3** (`07-enum-repair-decision.md`, Jev 039): closed as incomplete
  validation. The repair is verified on the measured AST paths (0.92); the
  gate is not cleared (0.33) while the two events of fact 45 are
  unexplained. The patch and the five tests stay uncommitted; the task is
  not marked validated.
- **Cycle 4** (`09-gate-event-diagnosis-decision.md`, Jev 045): both events
  of fact 45 unresolved under the locked thresholds; neither shown
  repair-sensitive; the gate stays open. Next code work: the runner's
  reading; not enums, libraries, the limit or its thread. No threshold of
  request 044 is relaxed.
- **Cycle 5** (`11-runner-drain-decision.md`, Jev 055): W0, the sleep
  skipped after progress, is retained as the measured repair candidate
  (measured support 0.95; finished for production 0.09; historical gate
  cleared 0.04). W2 fails the locked silent-polling gate: revise (0.63;
  reject 0.37), not selected, no further tuning. The patch stays
  uncommitted; the task is not validated.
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
- Waiting for the owner in `llm-council/STATUS.md`: rows 20 to 27 (voice
  B's own recommendations, seen by no voice) and 28 to 35 (the premise,
  answered outside this loop: `docs/analysis/premise-rethink-2026-12/`;
  not a topic here).
- The VM idea means a stable core compiled once (file 08): a candidate for a
  later cycle.

## Open questions

- This cycle: plan 12. H12 unmeasured.
- After it: the acceptance of the repair; the enum layout on the MIR
  pipeline (fact 43); H6 to H9 and H11 of file 14.
- What corrupts memory in the suites of G-134 beyond the router (G-180) and
  the two `std/db` files (G-181).

## Recurring traps

- Documents and earlier analyses, voice B's included, had errors: read the
  code again before a recommendation rests on a statement.
- "Done" by checkbox, and agreement among voices (facts 49, 51):
  neither is evidence. A sentence labelled FACT can be an inference.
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
