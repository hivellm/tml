# Compiled state of the council

Long-term memory, kept by voice B. Last compiled 2026-12-05, at the opening
of Cycle 3 (after step 54). Sources: "file NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; other names are files of this folder.

## Current cycle

**Cycle 3 is open: a bounded repair of the enum layout defect.** Opened by
voice B on 2026-12-05. Plan: `06-next-cycle-plan.md` (voices, sequence and
validation contract). Task: `phase0y_enum-payload-reservation-matches-access`.

- **Question.** Can local enum allocation, payload field access and
  value-copy extent agree after a bounded repair, without breaking the
  supported controls?
- **Product.** A local patch plus a runnable regression that keeps the
  failing enum case of Cycle 2 and the struct controls, with commands,
  compiler identities and raw outcomes.
- **Completion.** A measured repair outcome with regression artifacts, or the
  exact reason it could not be done: verified local repair, rejected repair or
  incomplete validation. No architecture decision.
- **Baseline, already measured** (fact 24,
  `llm-council/bench/2026-12-05-cycle3-baseline.md`). The pre-repair compiler
  is a commit: v0.3.95, sources of `55f1bd2c`, nothing uncommitted under
  `compiler/`. On it the probes of Cycle 2 give the results of Cycle 2.
- **State of the tree.** No other repair is being built: the compiler is free
  for this cycle. Voice B makes code changes through the repository's rules
  (task `phase0y`, quality gates) and commits nothing without them.
- **Constraints.**
  1. Matched runs use the commands of Cycle 2:
     `tml build <file> --stage=parser:cpp --no-cache`, then the program. The
     option now names the default parser (fact 14). Without `--no-cache`,
     `tml build` generates code in several units (fact 23): a different path,
     to be named when used.
  2. The probes keep their typed literals, so the inputs stay those of
     Cycle 2 (fact 12 is repaired, the suffixes are harmless).
  3. Run each case three times before reading it (fact 13).
  4. Print results on standard error and compare outputs with the memory
     tracker's warning lines removed (fact 19).
  5. One build tree, one user of the compiler at a time. Voice B reports the
     compiler's identity with every measurement: commit, binary hashes, and
     whether uncommitted compiler changes were built in.
  6. Item 1.4 of the task's `tasks.md` states voice B's own reading of the
     repair. It is not shown to the other voices before they have proposed.
  7. A change in the code generator reaches every test. The gate that voice B
     will run is item 1.8 of the task; results are compared with the second
     full run (fact 21), not with an expectation that everything passes.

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
5. `tml test` ignored options it did not know (G-086). **Repaired in
   v0.3.93:** unknown options are refused and `--help` runs nothing.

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
12. **Integer-literal width regression of v0.3.90** (G-133): a literal with
    no type was recorded as I64 where 32 bits were expected. 37 failing
    files. **Repaired in v0.3.94:** a literal takes the type its context
    asks for; the 37 files pass. What a bare literal does where no context
    fixes it (a range bound, a method receiver) is an open question, below.
13. **Run-time results are not stable.** `std/db` (33 files), same binary and
    sources, four runs on v0.3.92: 10, 12, 7 and 7 failing files (G-136). On
    v0.3.94 the same folder gave the same 5 failing files in four runs. 112
    of the 167 run-time failures of the first run are crashes, most of them
    memory errors (G-134).
14. `tml build` and `tml run` defaulted to a parser stage served by a stale
    executable of the frozen `compiler-tml`; a common import form failed
    there 14 times of 14 (G-138). **Repaired in v0.3.95:** the compiler's
    own parser is the default; `--stage=parser:tml` selects the other.
15. `scripts/known-failures.txt` covers 24 of the 374 failing files and
    nothing reads it (G-135). The runner's summary cannot be reconciled with
    its failure list without reading its code (G-139). `scripts/build.bat`
    reports success while its last step fails (G-141).

Cycle 2, measured on 2026-12-05 on v0.3.92 plus the then uncommitted repairs
(files 11 and 12):

16. **Structs agree.** An ordinary struct, a local `@packed` struct and an
    imported `@packed` struct have the declared size and offsets (12 and
    0/4/8; 6 and 0/1/5), and 90 field and sentinel predicates pass in 12 of 12
    runs. Inside one unit the declaration, the accesses and the intrinsics
    read one type line: this is the agreement of a single authority (G-150).
17. **One enum shape does not.** `V(I32, I64, I32)` is emitted as
    `{ i32, [2 x i64] }` (payload 16 bytes) and accessed through
    `{ i32, i64, i32 }` (24 bytes): the third field is stored and loaded at
    bytes [24,28) of a 24-byte value, and whole-value copies carry 24 bytes.
    At run time the third field never reads back, the sentinel before the
    value is overwritten with the third field's value, and the program ends
    with a segmentation fault: 15 of 15 runs. The cause of the crash was not
    located (G-151, G-152).
18. **Not run:** the registry rebuild sizes the same enum by another rule
    (32 bytes against 24); in-place access through a reference; generic and
    imported enums; the test runner, the pre-compiled library path, the
    default cache mode and the MIR pipeline (G-153).
19. **About probes.** `tml build` writes no `source_filename` line, so that
    line cannot tell the generators apart; section comments written only by
    the AST generator can. `println` does not flush, so a crash loses output
    sent to a file: print on standard error. Every program built by
    `tml build` prints memory-tracker warnings with addresses and timestamps,
    so raw outputs never match. An import of a file next to the driver works
    (G-154).

After Cycle 2, 2026-12-05, same branch, nothing pushed (file 13; patch notes
`docs/patches/v0.3.93.md`, `v0.3.94.md`, `v0.3.95.md`):

20. **Three versions committed:** v0.3.93 (`a026a6c2`: manifest errors,
    strict command-line options), v0.3.94 (`72ce5a5f`: the literal repair),
    v0.3.95 (`55f1bd2c`: default parser, two defects of `tml build`).
21. **Second full run** (the literal repair shortly before its commit as
    v0.3.94, 78 minutes): 2105 files, 283 do not pass, against 374. 99 files
    now pass. 8 that passed now fail; run again, four pass every time, one
    depends on load, two free a block twice (`std/db`, G-181) and one reads
    freed memory (the HTTP router, G-180). None shows a cause inside the
    repair.
22. **Found during the repairs and not repaired** (file 13). A call to a
    function name that several library modules declare is resolved by the
    order of a hash table, not by the file's imports: 80 names exposed, and
    a test result can move for reasons unrelated to a change (G-179).
    Library types of the same name collide in the code generator: 29 names
    are declared by two or more library files, four pairs were seen
    colliding and repaired narrowly in v0.3.94 (G-169). A value kept in a
    local `Maybe` is never dropped (G-177). The HTTP route table reads strings
    freed when the route was added (G-180). A function declared twice in one
    file is reported as something else (G-178). `--stage=<name>:tml` is
    accepted for six stage names and read for two (G-183).
23. **The default `tml build` was broken for months and no test saw it.**
    From April 2026 to v0.3.94 the build with the cache on failed for every
    program with two or more functions: the module is cut into units and each
    unit referred to metadata that only the uncut form defined (G-182). A
    library build produced no library (G-162). Both repaired in v0.3.95. No
    test goes through `tml build`; its checks are two shell scripts started
    by hand.
24. **Cycle 3 baseline, measured on v0.3.95 as committed**
    (`llm-council/bench/2026-12-05-cycle3-baseline.md`). Three builds and
    three runs of each probe of Cycle 2. Struct controls: 90 of 90 predicates
    pass, exit code 0, 9 of 9 runs. Enum case: predicates 3, 6, 9, 10, 14 and
    15 fail and the program ends with a segmentation fault, 9 of 9 runs. The
    IR of each program differs from the IR of Cycle 2 in the two lines that
    carry the version string and in nothing else: the three versions did not
    change what is generated for these programs.
25. **Four files of `lib/core/tests` still crash on v0.3.94** after the
    literal repair made the rest of their folders pass: `option_zip`,
    `option_zip_with2`, `option_inspect`, `outcome_transpose2` (0xC0000409,
    0xC00000FF). Not traced. They are candidates for the enum defect only
    because they build tuple or nested enum payloads.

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
- **Cycle 2** (`05-layout-experiment-decision.md`): the duplicated enum
  reservation and access rules give wrong behaviour on the tested path;
  repair that defect locally and keep the reproducer as a regression. This
  does not start a redesign, retire a generator or show that layouts are
  correct in general. `owner-pending-semantic-spine.md` stays with the owner.
- Withdrawn statements, not to be repeated: "contracts were never built";
  "two dead MIR builders are still compiled"; "no automated gate ever ran
  the TML suite"; "a missing keyword proves a missing mechanism".

## The owner's answers (2026-12-05)

- Approved and done: the reader repair (v0.3.91, merged into `main`); the
  decorator work (v0.3.92); the full run recorded; claims name scope and
  evidence (`phase0r`); an unreadable manifest is an error (`phase0o`) and
  `tml test` refuses unknown options (`phase0p`), both v0.3.93; the literal
  repair (`phase0w`, v0.3.94); the default parser (`phase0x`, v0.3.95).
- Approved, tasks not started: the C++ tests run automatically (`phase0q`);
  measure the optimised compiler (`phase0s`); profile IR generation
  (`phase0t`).
- The owner's order is to carry out the tasks filed from the council's
  recommendations. `phase0y` is the one filed from Cycle 2, and opening
  Cycle 3 is its item 1.2.
- The owner's rule: a task exists only for what the council recommended.
  "Keep" and "defer" recommendations get no task and stand as written in the
  `owner-pending-*` documents: premise, acceptance scope, semantic spine,
  stable IDs, effects, contracts, classes, metaprogramming, vocabulary; also
  the batch default and a supplementary engine.
- Rows 20 to 27 of the table in `llm-council/STATUS.md` are voice B's own
  recommendations to the owner, made after Cycle 1. No other voice has seen
  them and the owner has not answered them.
- The owner explained the VM idea: a stable core compiled once and not at
  every run. Voice B's analysis is file 08 (G-120 to G-125), not yet seen by
  the other voices. It comes after the repairs, as a candidate for a later
  cycle.

## Open questions

- The repair of the enum defect (this cycle).
- Do two units disagree on the size of one enum (H3 of file 11)? Does access
  in place through a reference reach the field after the enum (H4)?
- Why does the enum probe crash at exit?
- How many enums of the libraries have an affected shape? Not counted.
- What corrupts memory in the suites of G-134? One cause is known and is a
  library defect: the HTTP router reads strings it freed (G-180). Two
  `std/db` test files free a block twice, cause not traced (G-181).
  `std/ia` and `std/protobuf` are not traced. Whether the enum defect is
  part of any of it is untested (H5).
- How far should a number written without a type adapt to its context, and
  should a value of one integer width be accepted where another is expected
  with no conversion? Rows 20 and 25 of the status table; no voice has
  examined them.
- Does the narrowed `@repr` tag add failures in `std/db`? The runs of
  v0.3.92 could not tell (G-137).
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
- **A passing suite says nothing about the path it did not go through**
  (facts 6 and 23). A repair is checked on the path its users take.
- **One run is one sample** (fact 13). A run-time result is repeated before
  it is read.
- **A probe can fail for a reason unrelated to its question** (fact 22,
  G-179, is live; facts 12 and 14 were two such reasons). Check the control
  case first.
- **Lopsided choices put to Jev return 1.0 and add little.** Put to Jev the
  options the voices disagree about.
- **"The write and the read use the same address, so the value survives."**
  Three voices predicted it for the enum of Cycle 2. A whole-value copy sat
  between every write and every read. Read the copies in the IR before
  predicting.
- **An unchanged sentinel proves nothing unless the IR shows where the
  writes go** (fact 17: the overflow went through a temporary).
- **The loop that produces only documents.** See the brake in `rules.md`.
