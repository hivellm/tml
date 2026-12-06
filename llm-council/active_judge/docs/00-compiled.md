# Compiled state of the council

Long-term memory, kept by voice B. Compiled 2026-12-06 at 06:45, when
Cycle 7 opened. "File NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; `bench/` is `llm-council/bench/`.

## Current cycle

**Cycle 7: the runner's outcome accounting, repaired as a change of its
own.** Plan `14-next-cycle-plan.md`; decision
`13-w0-validation-blocked-decision.md`. Facts: file 26 (fact 54), B1
(fact 53). Task `phase0w_test-runner-outcome-accounting`; `phase0z` items
1.10 to 1.12 wait for it; item 1.8 of `phase0y` stays open.

- **Question.** The smallest runner-local change after which a program
  that ends abnormally or reports nothing never counts as passed and the
  report keeps the real status; W0's pacing untouched, no gate relaxed.
- **Product and completion.** An isolated, uncommitted patch; permanent
  regression coverage; the unchanged and the patched runner on the B1
  fixtures, with process status, parsed outcomes, report fields and the
  command's exit status recorded apart; scored predictions; retain, revise
  or reject, or the exact missing decision. Documents alone do not
  complete it.
- **Sequence.** Proposals of A, C, D, E and F from file 26 and B1, without
  B's view; one critique, keeping dissent on files already reported and
  on retries; B's adversarial review; protocol and predictions locked;
  code and matched runs, each request within one hour; score, Jev,
  synthesis.
- **Compiler.** v0.3.96 (`55f1bd2c` plus the uncommitted enum patch and
  W0; `x1` kept as two library files); `tests.json` in place; the fixture
  program with the six B1 roles built. HEAD `7149e335`: records only. One
  build tree, one user at a time.
- **Constraints.** No change to the enum patch, libraries, warning policy,
  limits, watchdog, handle lifetime or W0 pacing; no W2. A missing outcome
  is never a pass; a pass after a caught heap corruption clears nothing.
  No commit, no push.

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
39. The gate on v0.3.96, one run: 1816 of 2036 files pass (reference
    1810); five reference passes lost, eleven gained; same compile failures.
40. A run of 32 files or more puts the captured library text before every
    test; small runs and `tml build` do not.
42. Request 036 (file 16). A test's limit is 100 ms; the runner prints
    10000 ms (G-201). Every `msgpack` test frees one buffer twice (G-203);
    only a process's first file takes the heap-corruption report, so
    `reader` and `writer` pass in the group and fail alone (G-202).
43. Request 037 (file 17), 126 runs: an imported enum has its local
    control's layout and output. A file with no import and no generic
    goes to MIR, which refused three controls (G-205); MIR's enum layout
    is unmeasured.
44. Request 038: five files `regression/enum_payload_reservation_*` pass
    alone and in their group of 236; not run on the unrepaired compiler.

Cycle 4 (file 18):

45. The two events on v0.3.96: `intern/basic` ended by the limit in 2 of
    4 runner runs, 0 of 710 direct; `std_msgpack` once in batch D, 0 of 4
    repeats, 0 of 800 direct. The runner keeps neither stderr nor status
    of a program that ends with 99 (G-207).
46. Request 044 (`bench/2026-12-06-cycle4-drain-experiment.md`, file 19):
    `std_intern.exe` writes 59,820 bytes of warnings; read without delay,
    0 of 30 end with 99; one pipe-fill per 15.5 ms, 15 of 30. H12 (a
    test function left unwatched) unmeasured.

Cycle 5 (files 20 to 22):

47. One loop in one thread serves all test programs: three reads per
    pass, then `sleep_for(5 ms)`. No deadline is applied (G-200). The
    runner is in `plugins/tml_compiler.dll`; a new CRC of that file
    deletes every cached test program.
48. Reply 048 (`bench/2026-12-06-cycle5-feasibility.md`, file 21): with
    no `tests.json` the runner runs the programs on disk. `Process` closes
    no handle on a normal end (G-210).
49. Request 050, surrogate reader: both rules 0 of 30, `Sleep(5)` 22 of
    30; the voices had put 0.5 to 0.95 on a failure of W0.
50. Request 053: build `x1`; arm by `TML_EXPERIMENT_POLL_ARM` (unset: old
    rule), trace by `TML_EXPERIMENT_POLL_TRACE`; C++ target
    `tml_process_tests`.
51. Request 054, `x1`, 270 runs, one program alive each: interning ended
    by the limit O 21 of 30, A 15 of 30, W0 and W2 0 of 60; controls
    unchanged; W2 alone fails the silent-polling gate.

Cycle 6 (files 23 to 25):

52. INVALID FREE (G-212) comes from the memory tracker built into test
    programs by default; the burst test builds a text per line. Stderr
    content differs per run; only lengths repeat. Up to 8 programs run at
    once, started inside the loop, nothing read meanwhile (G-219); no
    option sets the number (G-216).
53. B1 (061; file 25; `bench/2026-12-06-cycle6-b1-*.md`), nine valid runs:
    O, old and W0 all pass `g217_exit3` and `retry_exit3` (status unread
    once a result exists, G-217) and `silent_exit0` (no result, status 0,
    G-220), and class the unresolved crash exactly. W0 changed nothing.
    The report's exit code is 0 even for the crash (G-221).

Cycle 7 (file 26):

54. One result line decides a file; the status is read only for a started
    file without one and reaches the report only in a one-file run without
    one. After an end with 0, files without a result are in no counter
    (G-198), or all pass if none has one (G-220); `tml test` can exit 0.
    Read, not run: a stop at the first failure (the default) caches the
    never-started suites as passed with 0 files (G-222); a false pass is
    cached and later skipped (G-223); JUnit writes an uncounted file as a
    pass (G-224). No test covers this classification.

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
- **Cycle 3** (`07-enum-repair-decision.md`, Jev 039): incomplete
  validation: the repair verified on the measured AST paths (0.92), the
  gate not cleared (0.33) while the events of fact 45 are unexplained;
  patch and five tests uncommitted, task not validated.
- **Cycle 4** (`09-gate-event-diagnosis-decision.md`, Jev 045): both events
  of fact 45 unresolved under the locked thresholds, neither shown
  repair-sensitive; the gate stays open; no threshold of 044 relaxed.
- **Cycle 5** (`11-runner-drain-decision.md`, Jev 055): W0, the sleep
  skipped after progress, retained as the measured candidate (support
  0.95; finished 0.09; historical gate 0.04). W2: revise (0.63), not
  selected, no tuning. Patch uncommitted; task not validated.
- **Cycle 6** (`13-w0-validation-blocked-decision.md`, Jev 062): closed
  without the validation finished. The runs keep W0 out as the plan stood
  (0.97); W0 did not cause the false passes (0.02 that it did); W0 stays
  the candidate (0.91), uncommitted, not approved. B2, C and D stopped
  (close 0.82; dissent of A, C, D and F, who would have run B2 first).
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

- This cycle: plan 14.
- After it: W0's four open gates (plan 12, decision 13); the acceptance
  of the enum repair; the enum layout on MIR (fact 43); H6 to H9, H11
  (file 14), H12.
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
