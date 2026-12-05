# Compiled state of the council

Long-term memory, kept by voice B. Last compiled 2026-12-05, at the opening of
Cycle 2 (after step 40). Sources: "file NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; other names are files of this folder.

## Current cycle

**Cycle 2, opened 2026-12-05 by voice B on the owner's approval.** Plan:
`03-next-cycle-plan.md`. Dossier: file 07 (G-110, G-111), and fact 10 below.

- **Question.** Does the duplicated layout logic produce an observable
  disagreement on the compilation paths in use?
- **Sequence.** Voices A, C, D, E and F each propose the smallest
  discriminating probe with a prediction, without voice B's reading. One
  cross-critique. Voice B checks feasibility and which generator each case
  takes. Cases, thresholds and predictions are recorded. Voice B runs the
  experiment within one hour.
- **Product.** Runnable minimal probes with commands, compiler identity, the
  generator taken per case and the results. One supported control case.
- **Completion.** One bounded experiment run and synthesised, or the exact
  reason it could not run. Three readings: a reproduced mismatch (a local bug
  to fix), agreement within the tested scope, or not measurable. No
  architecture decision: `owner-pending-semantic-spine.md` stays with the
  owner.
- **Constraints on the probes.**
  1. Run them as test files (`tml test <file>`) or with
     `tml build --stage=parser:cpp`. The default path of `tml build` and
     `tml run` is broken (fact 14).
  2. Give every integer literal its type by annotation or suffix when it
     passes through a call, a tuple, `Just(...)`, a struct field or a closure
     (fact 12). Otherwise a probe fails for a reason unrelated to layout.
  3. Run each case three times before reading it (fact 13).
  4. A file that declares or imports a `@packed`, narrowed `@repr` or `@flags`
     type always takes the AST generator (fact 10); it cannot compare the two
     generators.
  5. One build tree, shared with repair work in progress. Voice B runs the
     experiment when the tree is free and reports the compiler's identity:
     the commit, and whether uncommitted compiler changes were built in.

## Facts established

Cycle 1, measured on v0.3.90 (files 01, 05, 06):

1. Test time is the compiler generating IR text, once per test file, library
   code included (G-003). Not the linker (0.10-0.42 s, G-001), not LLVM
   (G-002). Fixed cost per call about 2.3 s (G-004). Warm runs take 2-3.5 s;
   every compiler change makes all tests cold (G-005, G-010).
2. The manifest defect of 2026-07-20 (G-080 to G-083) was measured by E1,
   repaired, reviewed, committed as v0.3.91 and merged into `main`. First
   runs were 28 to 45% slower with it.
3. The batch mode (on from 32 files) is slower than off on a 33-file suite:
   81 s against 53 s (G-085). Every voice had predicted the opposite.
4. The compiler's C++ unit tests (86 files) cannot be configured or compiled;
   the pre-push hook skips them and reports success (G-100 to G-102).
5. `tml test` ignores options it does not know (G-086).

Read in code (files 02 and 07):

6. **The code generator is chosen per file.** The MIR pipeline is used only
   when the file has no library import that needs code generation, no local
   generic and no `impl Drop`; otherwise the AST generator. At least 1,997 of
   2,007 test files take the AST generator, counted by import lines, not by a
   run (G-020, G-110).
7. **Struct layout has one origin and at least four reconstructions, matched
   by name;** the MIR side has its own. No wrong result was observed;
   hypotheses H1 and H2 of file 07 were never run (G-111).
8. Contracts are partly implemented: `pre` is enforced at run time, `post` is
   only type-checked (G-112). `decorator` and `quote` are reserved words only
   (G-113). `lowlevel` restricts nothing (G-114). Classes: two library areas
   and four test files (G-115).
9. IR is produced as text and parsed back in the same process (G-021). Each
   test object carries its own copy of the library code it uses (G-023). A
   JIT engine is in the tree, compiled out (G-024). No interpreter or VM
   exists (G-027, G-028).

After Cycle 1, 2026-12-05, branch `fix/review-2026-12-followups` (file 09):

10. **v0.3.92, on that branch and not on `main`.** `@inline(never)` gives
    `noinline`. `@repr(U8)` and `@repr(U16)` narrow an enum's tag. `@packed`
    works on generic and imported structs. AST generator only: a file that
    declares or imports a `@packed`, narrowed `@repr` or `@flags` type is
    routed to it. Known gaps: `docs/specs/25-DECORATORS.md` section 8.2.6 and
    task `phase0v_enum-and-struct-layout-leftovers`.
11. **First full run recorded file by file** (v0.3.92, 75 minutes): 2086 test
    files, 1711 pass, 374 do not. 95 of the 374 are outside the product (68
    in `compiler-tml`, out of the workspace since July and still scanned). In
    the product 279 of 1985 do not pass: 126 at compile time, 153 at run
    time (G-130, G-131). The list is file 10.
12. **Integer-literal width regression of v0.3.90.** The checker does not
    carry the expected type to a literal through most expression forms and
    records I64; the generator then emits 64 bits into a 32-bit slot. 37
    failing files. `sum_pair((3, 7))`, `f(Just(7))` and `write_i32(ptr, 42)`
    are enough (G-133). A repair is written, not yet compiled or committed
    (task `phase0w`).
13. **Run-time results are not stable.** `std/db` (33 files), same binary and
    sources, four runs: 10, 12, 7 and 7 failing files (G-136). 112 of the 167
    run-time failures are crashes, most of them memory errors (G-134).
14. **`tml build` and `tml run` default to a parser stage served by a stale
    executable of the frozen `compiler-tml`.** An import without braces
    (`use a::b::C`) fails there with a damaged module path, 14 of 14 tries.
    `--stage=parser:cpp` and `tml test` are not affected (G-138). Task
    `phase0x`.
15. `scripts/known-failures.txt` covers 24 of the 374 failing files and
    nothing reads it (G-135). The runner's summary cannot be reconciled with
    its failure list without reading its code (G-139). `scripts/build.bat`
    reports success while its last step fails (G-141).

## Decided; do not reopen

- Method: this structure, with the rules in `rules.md` (the owner's order).
- Everything written in the repository is in English (the owner's order).
- Repository rules in rule 8 of `rules.md` are constraints, not topics.
- **Question A of Cycle 1** (`02-test-loop-decision.md`): repair the native
  test loop first; a VM or interpreter is rejected as a current test-speed
  measure; a supplementary engine is a separate decision for the owner.
  Reopen only with new matched measurements.
- Do not change the batch mode's threshold from one suite. Do not start the
  one-executable-on-threads work to solve cost that comes before linking.
- Withdrawn statements, not to be repeated: "contracts were never built";
  "two dead MIR builders are still compiled"; "no automated gate ever ran
  the TML suite"; "a missing keyword proves a missing mechanism".

## The owner's answers (2026-12-05)

- Approved and done: the reader repair committed (v0.3.91) and merged into
  `main`; the decorator work finished as its own commit (v0.3.92); the full
  run recorded; claims name scope and evidence (README and specifications
  corrected, task `phase0r`).
- Approved, in progress as tasks: an unreadable manifest is an error
  (`phase0o`); `tml test` refuses unknown options (`phase0p`); the C++ tests
  run automatically (`phase0q`); measure the optimised compiler (`phase0s`);
  profile IR generation (`phase0t`). Approved: open Cycle 2.
- The owner's rule: a task exists only for what the council recommended.
  "Keep" and "defer" recommendations get no task and stand as written in the
  `owner-pending-*` documents: premise, acceptance scope, semantic spine,
  stable IDs, effects, contracts, classes, metaprogramming, vocabulary; also
  the batch default and a supplementary engine.
- The owner explained the VM idea: a stable core compiled once and not at
  every run. Voice B's analysis is file 08 (G-120 to G-125), not yet seen by
  the other voices. It comes after the repairs, as a candidate for a later
  cycle.

## Open questions

- The question of Cycle 2.
- What corrupts memory in the suites of G-134 (`std/ia`, `std/protobuf`,
  `std/http`, `std/db`)? The runner reports the kind of crash, not the place.
- Does the narrowed `@repr` tag add failures in `std/db`? The runs cannot
  tell (G-137).
- Should a value of one integer width be accepted where another is expected,
  with no conversion? The checker accepts it today. No voice has examined it;
  a candidate decision for the owner.
- How fast the optimised compiler is (`phase0s`); what the remaining seconds
  of a tiny test are made of (`phase0t`); library code generated once and
  reused (file 08).
- Which generator each test takes when it runs: no census exists.

## Recurring traps

- **"Tests are slow because of the linker."** Measured false (fact 1).
- **Documents disagree with the code** (file 02, G-031; file 04, G-067). Ask
  voice B to check the code.
- **Earlier analyses contain errors,** the July ones (G-074) and voice B's own
  dossier: four statements were corrected on 2026-12-05, and two conclusions
  about the full run were corrected the same day after repeating a run. A
  statement that a recommendation rests on is read again in the code first.
- **"Done" by checkbox** (G-060). A result counts when voice B ran it.
- **Agreement among voices is not evidence** (fact 3).
- **A passing suite says nothing about the generator it did not go through**
  (fact 6).
- **One run is one sample** (fact 13). A run-time result is repeated before
  it is read.
- **A probe can fail for a reason unrelated to its question** (facts 12 and
  14). Check the control case first.
- **Lopsided choices put to Jev return 1.0 and add little.** Put to Jev the
  options the voices disagree about.
- **The loop that produces only documents.** See the brake in `rules.md`.
