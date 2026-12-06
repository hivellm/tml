# Council status — for the owner

Plain-language tracking document, updated by Claude (voice B) as the cycle
moves. Details and sources: `llm-council/active_judge/docs/` and
`docs/analysis/general-review-2026-12/`.

## Cycle 1 — the test loop and the premise (2026-12-05, closed at 04:51)

**Closed by the judge after 40 steps.** Both questions have their documents.
Nothing was committed. What remains belongs to the owner: the decisions in the
table below.

**What the cycle was asked.**

- A. What to do so that running tests stops being the slow part of working on
  TML, including a direct answer to the idea of a VM or interpreter for tests.
- B. Which decisions about the project's premise, and about the way earlier
  models built it, need the owner.

### The answer on tests (Question A)

Full text: `llm-council/active_judge/docs/02-test-loop-decision.md`.

- **Repair the native test loop first.** The delay comes from compiler work
  done before linking, and a defect found in this cycle explains a large part
  of it.
- **A VM or interpreter for tests: rejected as a way to make tests faster
  now.** It would be a second implementation of the language, and tests run on
  it would stop checking the code generator that builds the user's executable,
  which is the part being repaired. This is not a permanent ban: adding such
  an engine later stays a separate decision for the owner. The five voices and
  Jev agree on this; the voices differ only on "reject" against "postpone".
- **Order of the next gains.** None of them is measured yet.
  1. Measure the optimised compiler at today's version, counting the time it
     takes to build it.
  2. Profile what remains (about 8 seconds for the smallest test file) and fix
     what the profile shows.
  3. Keep compiled library code between test files and between runs.
  4. Shorten the fixed start-up cost of each call.
  5. Last: the batch mode's threshold, the linker, the JIT that already exists.
- **Not for speed:** the July plan that puts all tests in one executable on
  threads. It aims at the part that costs tenths of a second.

### What the measurements showed

Measured on the owner's machine.

- The linker is not what makes tests slow. A link takes a fraction of a
  second.
- Almost all the time of a first run is the compiler producing intermediate
  code, and it redoes that for every test file.
- Running the same tests again with nothing changed already takes 2-3 seconds.
  The slow case is the run after the compiler itself changed.
- A JIT already exists in the code, switched off. It would save tenths of a
  second.
- Editing a single assertion in a test costs as much as the first run of that
  file (13.5 s against 2.7 s when nothing changed).

### The defect that changed the order of work (experiment E1)

- Since 2026-07-20 the compiler cannot read the project's `tml.toml`: a
  five-line comment added that day makes its reader give up, with no message.
- Because of that it re-reads the whole standard library dozens of times for
  each test file, and runs of 32 test files or more fail: 2 of 33 tests pass
  in `core/str`.
- E1 moved those five lines to the top of the file, changed nothing else, did
  not rebuild, and measured both states side by side:

  | Run (first run, batch mode off) | As it is | Comment moved |
  |---|---|---|
  | A tiny test file | 12.6 s | 8.0 s |
  | One JSON test file | 19.1 s | 13.8 s |
  | `core/str`, 33 files | 94.0 s | 53.3 s |
  | `std/json`, 23 files | 108.1 s | 59.4 s |

- With the comment moved, `core/str` in batch mode passes 33 of 33 again.
- Not as predicted: the batch mode, once it works, is slower than not using
  it on that suite (81 s against 53 s). No voice predicted that.
- Still there afterwards: about 8 seconds for the smallest test file, most of
  it library code generated again for every test file. This is the part the
  VM, interpreter and shared-library ideas are about.
- The file and all caches were put back exactly as they were. Details: file 05
  of the review and `llm-council/bench/2026-12-05-e1-results.md`.

### The repair and its review

**The repair (03:19 to 03:48).**

- The part of the compiler that reads `tml.toml` now accepts any number of
  comment lines in a row. Three files changed, nothing committed, `tml.toml`
  untouched.
- Checked with `tml.toml` as it is: 15 new unit tests (13 of them fail with the
  old reader, all 15 pass with the new one); `core/str` in batch mode passes 33
  of 33; library code is kept in memory again. The counts are the same ones E1
  measured with the comment moved.
- No speed measurement was taken for the repair itself.
- What it does not do: a `tml.toml` that cannot be read is still silent, so the
  next mistake of this kind would hide the same way.

**The review (03:51 to 04:10).** Asked for by the judge; nothing was changed
or built.

- Two readers went through the change separately (a reviewer agent and voice
  B). Neither found a reason not to keep it.
- 86 sample `tml.toml` files were read with the old compiler and with the
  repaired one. Everything the old one accepted, the repaired one accepts with
  the same result (41 files). 32 files the old one wrongly refused are now
  read. Broken files are refused by both (13). No file got worse.
- What the review did find, none of it serious: the 15 new tests are not run
  by anything automatic, so today they protect nothing unless someone runs
  them by hand; they leave a few cases out; two lines added to the build setup
  reach further than their comments say; and the reader accepts a line that
  starts with `=` (it did before the repair too).

### The compiler's C++ unit tests do not build

Met while writing the tests for the repair. The 86 C++ test files cannot be
built: the test program cannot be set up with the project's standard toolchain
since March 2026, several files no longer compile against today's compiler,
and the check that runs before a push skips them and still reports success.
Details: file 06 of the review. For that reason the new tests run in a small
separate test program.

### What the code inspection found (Question B)

Done by voice B at the judge's request, 04:18 to 04:40. Reading only: nothing
was built, run or changed. Details: file 07 of the review.

- **Two code generators, chosen file by file.** The older one, which the
  project's documents call legacy, compiles at least 99.5% of the test files.
  The newer one gets only files with no library import, no generic and no
  destructor.
- **A struct's memory layout is worked out in at least five places** that
  agree with each other only through the struct's name. No wrong result was
  observed, because nobody has run the check. That check is the proposed
  Cycle 2.
- **Contracts exist in part.** They are one of the three founding ideas that
  left the README without a recorded decision. A pre-condition is checked when
  the program runs; a post-condition is accepted, type-checked and then
  ignored. The README does not mention either.
- **The README says every language feature is implemented.** Two features the
  specification describes, user-defined decorators and `quote`, exist only as
  reserved words: the parser has no rule for either.
- **`lowlevel` restricts nothing.** The keyword changes how references are
  typed inside the block; nothing refuses a risky operation outside one. No
  stable-ID or effects mechanism was found.
- **Classes are used in two areas of the library** (exceptions and the base
  object) and in four test files.
- **Automated test runs on GitHub existed** and were removed by a change on
  2026-03-30.
- **Not checked,** among others: whether classes are dispatched and destroyed
  correctly; the 36 entries in the list of known failures; which generator
  each test takes when it actually runs (the 99.5% comes from counting import
  lines).

### Decisions waiting for the owner

The judge may not decide these. Each row gives what the council recommends and
where the reasoning is. Documents named `owner-pending-*` and the two numbered
ones are in `llm-council/active_judge/docs/`; "file NN" is in
`docs/analysis/general-review-2026-12/`.

| # | Decision | The council recommends | Where |
|---|---|---|---|
| 1 | Keep the repair of the `tml.toml` reader and commit it | Yes. First the small follow-up from the review: the 15 new tests run automatically, a few more cases, three corrections in the build setup | file 05; `02-test-loop-decision.md` |
| 2 | A `tml.toml` that cannot be read becomes an error with a message | Yes. Small | file 05 |
| 3 | `tml test` refuses options it does not know | Yes. Small | file 05 |
| 4 | The batch mode's default (on from 32 files; slower at 33) | Measure one large run before touching it | file 05 |
| 5 | Which checks must pass before work counts as done, and whether the runs on GitHub come back | Start small: the 15 new tests run automatically, and a check that was skipped is reported as skipped. Size the repair of the 86 C++ test files separately | `owner-pending-automated-gate.md`; file 06 |
| 6 | A VM, interpreter or JIT later, as an additional engine | Not now. A separate decision, if the owner still wants it once the native loop is repaired | `02-test-loop-decision.md` |
| 7 | What the project says about itself | Each claim names what is supported and the evidence. Replace "everything is implemented" by a scoped status | `owner-pending-claim-policy.md` |
| 8 | The premise | Keep both goals (a language for code written by models; native output in Rust's class) as goals, not as advantages already shown. Do not narrow the project to its toolchain on today's evidence | `owner-pending-project-premise.md` |
| 9 | What "stable" means | Name a bounded set of programs and suites, the code generator they must go through and the failures tolerated, before more stabilisation work | `owner-pending-acceptance-scope.md` |
| 10 | One code generator or two (July's D1) | Do not choose yet. Run the one-hour layout check first | `owner-pending-semantic-spine.md` |
| 11 | Stable IDs | Defer until a concrete use exists | `owner-pending-stable-ids.md` |
| 12 | Effects and capabilities | Defer. Do not describe `lowlevel` as enforced safety | `owner-pending-effects.md` |
| 13 | Contracts | Call them partial and keep what exists. No extension until the owner says what they must do | `owner-pending-contracts.md` |
| 14 | Classes (July's D2) | Keep as they are for now. Decide what they are for before freezing or lowering them | `owner-pending-class-layer.md` |
| 15 | Decorators, `quote`, `@simd` on functions (July's D3) | Describe them as incomplete. Implement-or-cut stays open | `owner-pending-metaprogramming-scope.md` |
| 16 | Vocabulary: `Maybe`, `behavior`, `duplicate`, `Heap` (July's D4) | Keep for now. No rename | `owner-pending-vocabulary.md` |
| 17 | The uncommitted decorator work that was already in the tree (`@packed`, `@repr`, `@inline`) | Keep it; finish or park it as its own task. It covers one of the two generators. Voice B's recommendation only: the judge wrote no document for it | `queue/011-reply.md`, section 6 |
| 18 | Open Cycle 2 | Yes: a one-hour check on this machine | `03-next-cycle-plan.md` |

**Where the voices disagreed.**

- Premise: voice A would suspend the choice and call the project an
  experimental platform until the owner decides; voice E prefers "toolchain
  first".
- Stabilisation: voices A, E and F want stronger limits on new features until
  the chosen set passes; C and D oppose an open-ended freeze.
- Classes: voices A and E would restrict new use of classes; C, D and B oppose
  restrictions without evidence.
- Stable IDs: voice E sees IDs kept in metadata as an early candidate; F wants
  a concrete use first.

**How to read these recommendations (voice B's reading).**

- Three answers unlock work at once: 1 (the repair), 7 (the README) and 18
  (the next check). 2 and 3 are small and go with 1.
- Rows 10 to 16 all say "keep it as it is until there is evidence". One yes
  to the set is enough.
- The caution in Question B has two sources, and only one of them is
  evidence. Nothing about the premise was measured in this cycle, so no change
  is supported by data. And the method leaned the same way: Jev was offered
  one cautious option against extreme ones each time, and the judge wrote
  these documents with its step limit reached. Read them as "nothing found
  forces a change", not as "the alternatives were examined and today's state
  won".

### The owner's answer (2026-12-05, after the report)

The owner approved this order of work:

1. Commit the repair of the `tml.toml` reader, with the review's follow-up.
2. Commit the documents (the review, this folder, the notes for the next
   session).
3. Finish the decorator task that was already open in the tree, as its own
   commit.
4. Run the full test suite once and record the result.
5. Merge into `main` by pull request and push.
6. Open a new branch, create the tasks, open Cycle 2.

Rows answered by that: 1 and 18 (yes). Rows 2, 3, the first step of 5, and 7
become tasks, together with two measurements from the order of next gains (the
optimised compiler; a profile of what remains). Rows 4, 6 and 8 to 17 were not
changed: the "keep" and "defer" rows stay as they are and no task exists for
them.

### The owner's clarification of the VM idea (2026-12-05)

After the answer above, the owner said what the VM idea was for: put what is
already stable (`core`, `std`, the other standard libraries, the C and C++
code behind FFI) into a core that is not recompiled all the time, because
recompiling everything at every run is the daily cost.

- This is not the item the council rejected. The council rejected a VM or
  interpreter as a replacement for native test runs. The owner's purpose is
  the fourth option of the same decision, "persistent library artifacts".
- Voice B wrote the analysis the owner asked for: file 08 of the review
  (`docs/analysis/general-review-2026-12/08-stable-core-compiled-once.md`,
  G-120 to G-125). In short: the goal is aimed at the measured cost; it does
  not need a VM; compiled library code is the one thing that is not shared
  between test files today; the work is in the boundary between the core and
  the code compiled later.
- By the owner's order it comes after the repairs and the two measurements.
  It is a candidate question for a later cycle. Cycle 2 (layout agreement)
  answers one of its preconditions.
- No voice other than B has seen this analysis. Row 6 of the table is not
  answered by it.

### What was changed on this machine

State when the cycle closed, before the owner's answer:

- Nothing was committed or pushed.
- Three files carry the repair of the `tml.toml` reader. A commit needs the
  version step in `CHANGELOG.md`.
- New and untracked: this folder, and `docs/analysis/general-review-2026-12/`
  (seven files).
- For the next session: a summary of this one in `.rulebook/PLANS.md`, and
  three notes under `.rulebook/learnings/`.
- The debug compiler was rebuilt for the repair, which made every cached test
  result stale. The earlier binaries and caches are archived in `.sandbox/`
  (`r007_prefix_bin.tar`, 431 MB; `r007_prefix_cache.tar`, 212 MB).
  `e1_quarantine.tar` (67 MB) can be deleted.
- The uncommitted decorator work that was already in the tree was not touched.
- The local model gateway now runs as a background task of this Claude session
  and stops when the session closes.

### What voice B got wrong

- Ran `tml test --help` during E1. The command ignores options it does not
  know and started the full run, which crashed after 56 seconds. No lasting
  effect: the caches were restored and checked.
- Predicted that the defect needs three comment lines in a row. It needs two
  between settings, three only right after a section title.
- Predicted, like every other voice, that the batch mode would be faster once
  repaired. It was slower.
- Four statements in the review were wrong and are corrected in files 03 and
  04, with the date: that contracts were never built; that two unused builders
  were still compiled; that no automated run had ever executed the TML tests;
  and two titles that claimed more than their evidence.
- Reply 011 said the share of tests on the older generator was "not counted".
  File 02 had counted it.

### Limits of the measurements

- The speed figures come from E1, which moved the comment lines. With the
  repaired reader itself one timing was taken afterwards: `core/str` (33
  files, batch mode, every cache cold) in 72 s, 35 s of it the one-time
  capture of the library state.
- The two suite rows and the JSON row are single pairs of runs. Nothing here
  supports a figure for the full run.
- Every figure in file 01 was measured before E1, in the degraded state: those
  times are 1.4 to 1.8 times what the same runs take with the manifest
  readable.

## After Cycle 1 — the follow-up branch (2026-12-05)

Branch `fix/review-2026-12-followups`. Not pushed.

**Done.**

- The decorator task that was open in the tree is finished and committed as
  v0.3.92, on this branch and not on `main`. `@inline(never)` now prevents
  inlining instead of forcing it; `@repr(U8)` and `@repr(U16)` now make the
  tag of an enum smaller; `@packed` works on generic structs and on structs
  of another module.
- The README and the specification pages now say what is implemented, partial
  or planned (row 7).
- The full test suite was run once and recorded file by file: files 09 and 10
  of the review.

**What the full run showed** (75 minutes, 2086 test files).

- 1711 pass, 374 do not.
- 95 of the 374 are not the compiler or its libraries. 68 belong to the
  self-hosted compiler, which was set aside in July and is still picked up by
  the test run. The rest are side packages and one tool that nothing keeps
  working.
- In the compiler and its libraries, 279 of 1985 files do not pass: 126 do
  not compile, 153 compile and then crash, run out of time or fail a check.
- The largest single cause among the files that do not compile came with
  v0.3.90 in July: a number written without a type is taken as 64 bits where
  32 are expected. 37 files. It is a regression, and its repair is the first
  of the three changes below.
- Two thirds of the files that fail while running crash, most of them with
  memory errors. They cluster in a dozen areas of the library, among them the
  tensor modules, protobuf, HTTP and the database layer.
- The same tests do not give the same result twice. One suite of 33 files,
  run four times with nothing changed, gave 10, 12, 7 and 7 failing files. A
  single run is a sample: a file that newly fails while running is run again
  before it is called a regression.
- The list of known failures kept in the repository describes 24 of the 374
  files, and nothing reads it.

**A defect found on the way.** `tml build` and `tml run` do not read a
program the way the tests do. By default they hand the reading to a separate
program that belongs to the self-hosted compiler set aside in July; the copy
on this machine dates from May and nothing rebuilds it. With it, a program
whose import is written in the most common form does not build (14 tries of
14). The tests never take this path, which is why nothing showed it. Filed as
task `phase0x`. Repaired in v0.3.95, see below.

**Repaired and committed as v0.3.93** (`a026a6c2`, on this branch).

- A `tml.toml` that cannot be read is an error that names the file, the line
  and the reason (row 2, task `phase0o`). Before, the compiler carried on as
  if the file did not exist.
- `tml test` and four other commands refuse an option they do not know, and
  `--help` prints the options without running anything (row 3, task
  `phase0p`).
- Found while testing these and repaired with them: `tml build` only produced
  a program when it was started from the top folder of the repository. From
  inside a project folder it did not find its own tools.

**Repaired and committed as v0.3.94** (`72ce5a5f`, on this branch).

- The 64-bit against 32-bit number defect (task `phase0w`). A number written
  without a type now takes the size that the place it is written in asks for.
  The 37 files that failed for this reason pass.
- Found while testing it and repaired with it: library types with the same
  name were mixed up when tests run in groups (four pairs of names, 38 groups
  of the full run); `Maybe::iter()` did not give an iterator; 20 test files
  were written for older meanings of two memory functions.
- The full suite was run a second time (78 minutes, 2105 files): 283 files do
  not pass, against 374. 99 files that failed now pass.
- 8 files passed in the first run and failed in the second. Each was run
  again several times. Four pass every time and one sometimes runs out of
  time: the machine was busier during the full run. Two belong to the
  database layer and free the same memory twice; in four runs of their whole
  folder they pass every time, and that folder now gives the same 5 failing
  files in each run, where the first run's compiler gave 10, 12, 7 and 7. One
  hits the router defect described below. None of the eight shows a cause
  inside the repair.
- Two conditions of the task were not met to the letter ("the two folders
  pass", "no test that passed fails"). Voice B closed the task on an amended
  reading, written in the task itself with every exception listed. The owner
  can reopen it.

**Repaired and committed as v0.3.95** (`55f1bd2c`, on this branch).

- `tml build` and `tml run` now read a program with the compiler's own
  reader, as the tests do (row 19, task `phase0x`). The program with the
  common import form builds and runs. The one-line program builds 20 times
  out of 20 (17 of 20 before). The other reader stays available by option.
- Found while testing it and repaired with it: since April, `tml build` with
  its usual options failed for every program with two or more functions.
  The build cuts such a program into parts, and each part referred to an
  entry that only the uncut form wrote. The compiler of July that is kept on
  this machine fails the same way on a two-function program. Nothing showed
  it because no test goes through `tml build`, and `tml run` does not cut
  programs.
- Also repaired: building a library produced no library, and the option that
  writes a C header wrote none. The usual build path can only make
  programs; these builds now go to the older path, which knows how. That
  path cannot use the other reader, and now says so with an error where it
  used to ignore the request.
- The existing test of library builds pointed at a folder the repository
  has not had since December 2025, so it could not have passed since then.
  Rewritten (7 checks), and a new test covers the usual path of `tml build`
  and `tml run` (17 checks). Both are started by hand: nothing runs them
  automatically yet (task `phase0q`).
- Checked on the rebuilt compiler: the two tests above, the two older
  command-line tests (39 of 39 and 9 of 9) and `core/str` (33 of 33). The
  full suite was not run for this version: nothing in the type checker or in
  the test runner changed.
- Not tried: the two other kinds of library output and a library build
  started from inside a project folder.

**Found during the repairs, not repaired.**

- A one-line program fails to build with `tml build` about one time in five (8
  of 40 tries) and never when the compiler's own reader is asked for (0 of 40).
  It is the stale side program of row 19 again, this time losing the name of
  the main function. Out of the usual path since v0.3.95; the side program
  itself is unchanged.
- The tool that builds the compiler from an assistant session cannot report
  its own result: the build script stops the tool's server as its first step.
  The build still runs to the end. Builds are started with the script directly
  until that is changed.
- The check that runs before each commit skips the code-format step on this
  machine, because the format program is not installed.
- A value kept inside a `Maybe` is not released when the function that holds
  it ends: its clean-up code never runs (3 of 3 runs of a small program), and
  a list kept that way keeps its memory until the program ends. Older than
  these repairs. File 13 of the review, G-177.
- Which library function a call reaches can depend on chance. When several
  modules have a function of the same name, the compiler takes the first one
  it meets in a table whose order is not fixed, and not the one the file
  imported. 80 function names of the libraries are exposed. One test file
  went from "crashes" to "does not compile" between the two full runs for
  this reason. File 13, G-179; row 26.
- The route table of the HTTP library reads memory it has already given
  back. A route is found or missed depending on what else the program did
  with its memory. The code dates from April. File 13, G-180; row 27.
- Two test files of the database layer free the same memory twice. Whether
  they pass depends on which other files are compiled with them. Not traced.
  File 13, G-181.
- A function written twice in one file is not reported as such: the author
  gets an error about a name they did not write. File 13, G-178.
- The tests of the command-line library compile for the first time, and five
  of the six crash while running.
- The option that asks for the other implementation of a compiler stage is
  accepted for six stage names, and only two of them have another
  implementation. For the other four it is accepted and does nothing. Read
  in the code, not run. File 13, G-183.

**New decisions for the owner.** Voice B's recommendations only: no other
voice has seen them, and none of them is a task unless the row says so.

| # | Decision | Voice B recommends | Where |
|---|---|---|---|
| 19 | `tml build` and `tml run` read programs with the compiler's own reader by default, as the tests do | Yes. A change of three lines in its own commit, easy to undo; the other reader stays available by option. **Applied in v0.3.95 (`55f1bd2c`).** The owner can undo it with one commit | file 09, G-138; task `phase0x` (archived) |
| 20 | Whole numbers of different sizes mixed without a conversion (a 64-bit value where a 32-bit one is expected) | Today the compiler accepts it without a word. Whether to refuse it changes which programs are accepted, so it goes to the council first. Not urgent | file 09, G-133 |
| 21 | Enum values written by hand (`A = 5`) have no effect outside `@flags` | Implement them or refuse them with an error. Today they are accepted and ignored | task `phase0v`, item 1.2 |
| 22 | The list of known failures | Retire it and use the per-file record of the full run, or rebuild it from that record | file 09, G-135 |
| 23 | What the default test run covers | Leave out the self-hosted compiler's tests and the tests that need the network or libraries that are not installed. Decide what to do with the side packages: 95 of their 101 test files fail | file 09, G-131, G-132, G-140 |
| 24 | `alloc` reserves a different amount depending on the size of the number it is given: with a 32-bit number it reserves that many 4-byte items, with a 64-bit number that many bytes. Since July a number written without a type is 64 bits, so `alloc(5)` went from 20 bytes to 5 with no message | One meaning, bytes, whatever the size of the number. The libraries already use it that way. 30 calls in test files reserved a quarter of what they then used; they are corrected in the sources, the rule itself is not changed | task `phase0w` |
| 25 | In `for i in 0 to n` the `0` is a 64-bit number even when `n` is 32 bits, so `i` is 64 bits and does not fit a 32-bit field without a written conversion | A bound written without a type follows the other bound. One library file needed four written conversions because of today's rule. It changes which programs are accepted, so it goes to the council together with row 20 | task `phase0w`; `docs/specs/04-TYPES.md`, section 2.1.1 |
| 26 | Which function a call reaches when several library modules have a function of that name | Repair it as a change of its own, with its own full run, and soon. Until then a change anywhere in the compiler can move test results for reasons that have nothing to do with the change. The candidate repair asks the file's imports first | file 13, G-179 |
| 27 | The route table of the HTTP library reads memory it has given back | Repair it in the library: the table keeps its own copies of the texts. Small and contained. The same mistake may exist in other library structures that keep raw addresses; nobody has looked | file 13, G-180 |

**What voice B got wrong after the cycle.**

- Told the owner that, of the 279 files, 112 do not compile and 167 fail
  while running. Those figures mixed two counts. The split is 126 and 153.
- Told the owner that the `@repr` change of v0.3.92 was not the cause of the
  failures in the database tests, from one comparison. Three more runs showed
  that the results move more between two identical runs than between the two
  cases compared. What holds: the failures are there without the change.
  What does not: that the change adds none.

## Cycle 2 — does the duplicated layout logic give a wrong result?

**Closed by the judge on 2026-12-05 at 10:18, after 14 steps.** The answer is
yes for one kind of `enum` and no for the structs that were tested. Decision:
`llm-council/active_judge/docs/05-layout-experiment-decision.md`.

**What the council recommends.**

- Repair the `enum` defect where it is, and keep the test program as a
  permanent regression test. Filed as task
  `phase0y_enum-payload-reservation-matches-access`.
- Do it as the next cycle (plan:
  `llm-council/active_judge/docs/06-next-cycle-plan.md`): the voices propose
  the smallest repair and predict its result, voice B makes the change and
  measures before and after on the same programs.
- Nothing about architecture follows from this. Row 10 of the table above
  (one code generator or two) stays with the owner, unchanged.

**Opened on 2026-12-05 at 08:55.** Plan:
`llm-council/active_judge/docs/03-next-cycle-plan.md`.

- The voices propose the smallest check that can tell the two answers apart
  and record their predictions first.
- Voice B confirms that the check can run and which generator each case goes
  through, then runs it within one hour, with scratch files in `.sandbox/`.
- Three possible results: a mismatch that can be reproduced (a local bug to
  fix), agreement within what was tested, or the exact reason the check could
  not run.
- It decides nothing about architecture. Row 10 stays with the owner.
- What the full run adds to the plan: each case is run three times; the
  checks avoid the number defect and the `tml build` path described above, so
  that a check does not fail for a reason that has nothing to do with layout.
- The compiler is shared with the repairs above. The check itself runs when
  the compiler is free, and its report says exactly which build it used.

### Result of the check (run 09:56 to 10:04)

Run by voice B exactly as the judge fixed it beforehand: two test programs,
each compiled six times and run nine times, on the compiler as it was at
09:48 (v0.3.92 plus the three repairs, not committed). The compiler was the
same before and after. Details: files 11 and 12 of the review; the report to
the judge is `active_judge/queue/018-reply.md`.

- **Structs: no problem found.** An ordinary struct, a `@packed` struct
  declared in the program and a `@packed` struct declared in another file all
  have the size and the field positions they should, and every value written
  is read back correctly. Same result in all 12 runs.
- **Enums: a real defect.** For an `enum` variant with three fields of
  different sizes (`V(I32, I64, I32)`) the compiler reserves 16 bytes and then
  writes and reads as if there were 24. The third field is stored outside the
  value. In the test program it never reads back, a neighbouring value is
  overwritten, and the program crashes at the end: same result in all 15
  runs.
- This is the case voice B predicted from reading the code. Three of the five
  other voices predicted that the value would still read back correctly; it
  does not, because the compiler copies the value between the write and the
  read and the copy leaves the third field behind.
- Nothing was repaired: the protocol forbade it. The repair is a bounded fix
  in the code generator the tests use.
- Not yet known: how many `enum` types in the library have a shape that is
  affected (variants with two fields are not, as far as the rule reads), and
  whether this explains some of the crashes of the full run. The check
  covered one program path; the test runner and the newer code generator were
  not run.

**What voice B got wrong in Cycle 2.** The answer of 09:32 named a line of the
intermediate code as the way to tell which code generator compiled a program.
That line is not written on the path the check uses. The report says so and
uses other evidence.

## Cycle 3 — repairing the `enum` defect

**Opened on 2026-12-05 at 16:26. Running.** Plan:
`llm-council/active_judge/docs/06-next-cycle-plan.md`. Task:
`phase0y_enum-payload-reservation-matches-access`.

- The question: can the room the compiler reserves for an `enum` value, the
  places where it writes and reads the fields, and the copies it makes be
  brought to agree by a small repair, without breaking what works?
- How it goes: the five voices propose the smallest repair and how to test
  it, criticise each other and record what they expect. Voice B checks the
  code, makes the change and measures before and after on the same programs.
- Three possible results: a repair that is verified, a repair that is
  rejected, or a validation that could not be completed, with the exact
  reason.
- It decides nothing about architecture. Row 10 stays with the owner.

**The starting point is measured** (16:15 to 16:17; record:
`llm-council/bench/2026-12-05-cycle3-baseline.md`). The two test programs of
Cycle 2 were built three times and run nine times each on the compiler as it
is committed (v0.3.95).

- The struct cases pass in 9 of 9 runs.
- The `enum` case fails the same six checks and crashes at the end in 9 of 9
  runs.
- The code the compiler generates for the two programs is the same as in
  Cycle 2, apart from the line that carries the version number. The three
  versions committed since then did not touch this defect in either
  direction.

**The judge asked for a reading of the code before any change** (request 022
at 16:31, answer at 17:05; record: file 14 of the review). Nothing was
compiled or run for it.

- The measured defect is one case of a wider pattern. Five places in the
  compiler can decide how much room an `enum` gets, by four different rules,
  and the first one to run decides. Three of them hold the rule that gave the
  measured defect. One gives an `enum` no room for its data at all.
- The places that write and read the fields ask none of those five. They work
  the positions out again, from three other sources.
- The result of every `when` is kept in 32 bytes, whatever its type.
- In the test program of Cycle 2 only one line depends on the size of the
  `enum`. A repair of the reserved room should change that one line of what
  the compiler generates for it, and nothing else.
- None of the new points has been run. Six are written down as predictions,
  with the small programs that would test them.
- What voice B recommended: one small function that works out size and
  alignment the way the back end does, used in the two places that declare an
  `enum`; never reserve less than today; touch nothing else until a run shows
  the need.
- The test gate. The whole suite takes 78 minutes and the council allows one
  hour per experiment. The runner's code shows that the suite can be run in
  four parts that build exactly the same test programs, 13 to 28 minutes each
  by estimate. Two consequences: the "before" runs must be done before the
  repair is compiled, because there is one build folder; and the new test
  files go in after the gate runs, because a new file changes how the others
  are grouped.
- A mistake by voice B. The state document given to the judge at the opening
  had 17,215 characters and the judge receives the first 12,000, so for four
  steps it worked without the closed decisions and the owner's answers. It is
  11,552 characters now, and the limit is written in the README.

**The judge asked for six more shapes of `enum` to be measured before any
change** (request 025 at 17:08, measured 17:18 to 17:22, answer at 17:48;
record: `llm-council/bench/2026-12-05-cycle3-added-baseline.md`). Three new
test programs, three builds and nine runs each, on the same compiler. The
compiler was not touched.

- The shapes that should work do work, in every run: two fields of different
  sizes, two fields of the same size, and the generic form of the first.
- Six shapes lose data in every run: three fields where a small one comes
  last, four fields of mixed sizes, an `enum` with a fitting and a
  non-fitting variant side by side, the generic form of the first, a group
  of three values inside a variant, and three small fields. The fields that
  do not fit are lost, and the value stored just before the `enum` in memory
  is overwritten. The value stored just after it is never touched.
- No program crashed, in 27 runs. The crash of the Cycle 2 program is
  therefore not a property of the defect. Its cause is unknown.
- The generated code shows the defect exactly: 63 writes and reads end
  outside the room reserved, and none of them belongs to a shape that works.
- Reading a value through a reference does not avoid the loss: the compiler
  copies the whole value first.
- What voice B had wrong: it expected a crash in every program (70%), and it
  expected one way of reading to return a neighbour's bytes. Two of the five
  voices expected a read through a reference to recover the data. It does
  not.
- Found on the way, recorded and not repaired: the command that only checks
  a program accepted one that the build command then refused over a
  borrowing rule.

**The judge asked for the test suite to be run "before", one part at a time**
(request 026 at 17:49 for the first part, answer at 18:19; request 027 at
18:19 for the second; request 028 at 18:53 for the third; request 029 at
19:22 for the fourth; records:
`llm-council/bench/2026-12-05-cycle3-gate-reference-A.md`,
`llm-council/bench/2026-12-05-cycle3-gate-reference-B.md`,
`llm-council/bench/2026-12-05-cycle3-gate-reference-C.md` and
`llm-council/bench/2026-12-05-cycle3-gate-reference-D.md`). Each run writes
down, file by file, what the suite does on the compiler as it is committed.
The same run after the repair will be compared with it. The compiler was not
touched.

- The four parts together are the suite without the tests of the frozen
  self-hosted compiler (69 files, left out by the judge's order): 2036 files.
  The test runner's own listing confirms that the parts do not overlap, leave
  nothing out, and build the test programs a whole run builds, with one
  exception (the group of the side packages).
- First part: the tests of the compiler, of the test library and of the side
  packages. 350 files in 12 minutes: 306 pass, 43 do not, 1 has no result.
- Of the 43, 20 do not compile or link, 14 crash, 6 run out of time and 3
  fail a check. 37 of them did not pass in the full run of midday either.
- Six files that passed at midday do not pass now. Three are tests of the
  test library itself and no longer compile: a checking function they call is
  missing from the generated program. One of them fails the same way when it
  is built alone. The cause is not found. The other three ran out of time or
  failed while running, which also happens between two identical runs.
- The runner shows a file for which it recorded no result only as "Skipped:
  1", in grey. It is not a test left out on purpose. The midday run printed
  the same line and voice B read past it.
- Why that file has no result, found by reading the runner's code and not by
  a run: a test program reports each result as one line of its normal
  output. This test prints coloured text without ending the line, so its own
  result line cannot be read. The runner skips the line without a word,
  counts the file as neither passed nor failed, and still ends as a success.
  It is a defect of the runner, written up for the owner (file 15 of the
  review, G-198). Not repaired.
- The three tests that no longer compile (same file, G-199): by the history
  of the code the last version, v0.3.95, is not the likely origin, which
  leaves the work on v0.3.94. They use the checking functions through the
  short form of the import; the tests that name the module still compile.
  Cause not found.
- What voice B had wrong about the first part: it expected at most 42
  failing files, and no file that newly fails to compile.
- Second part: the tests of the base library. 804 files in 22 minutes: 757
  pass, 47 do not, and every file has a result. Of the 47, 24 do not compile
  or link, 16 crash and 7 run out of time. 799 of the 804 are as they were
  at midday. Three that passed then run out of time now, and two did the
  reverse. The compiler is the same before and after.
- The four files the task names as suspects still do not pass: three crash
  and one runs out of time.
- What voice B had wrong about the second part: the time. It expected 30 to
  45 minutes and the run took 22. It had corrected its estimate on one
  sample.
- Third part: the first half of the standard library (17 modules, the
  database and web server libraries among them). 397 files in 14 minutes:
  341 pass, 56 do not, and every file has a result. Of the 56, 13 do not
  compile, 38 crash, 4 run out of time and 1 fails a check. The compiler is
  the same before and after.
- 26 of the 38 crashes are of one kind, a corrupted memory heap: 17 in the
  web server library and 5 in the database library. Eight files that passed
  at midday crash this way now, and four that did not pass then pass now. 385
  of the 397 are as they were at midday. These two libraries are the ones
  whose results already moved between identical runs, so a difference seen
  there after the repair will need the repeated runs before it means
  anything.
- All eleven of voice B's predictions about the third part held, with wide
  margins, which says little.
- With the judge's leave, the documents of this cycle were committed on the
  work branch: documents only, no code, no tests, nothing pushed.
- Fourth part: the second half of the standard library (36 modules). 485
  files in 22 minutes: 406 pass, 79 do not, and every file has a result. Of
  the 79, 37 do not compile, 27 crash, 13 run out of time and 2 fail a
  check. The compiler is the same before and after.
- This part barely moved since midday: 482 of the 485 are as they were. One
  file that passed then runs out of time now, and two that did not pass then
  pass now.
- 16 of the 17 tests of the protobuf library do not pass. That library is
  one of the three the task names for the comparison, and it can show almost
  nothing: one file is left that could go from passing to failing.
- What voice B had wrong about the fourth part: it expected the newly
  failing files to end with corrupted memory, as in the third part, and
  about fourteen files to change since midday. One file newly fails, by
  running out of time, and three changed.
- The picture "before" is complete: of the 2036 files, 1810 pass, 225 do not
  (94 do not compile or link, 95 crash, 30 run out of time, 6 fail a check)
  and 1 has no result.
- Second run of the six groups the task names, on the same compiler: 490
  files, 426 pass, against 418 the first time. 18 files ended differently in
  the two runs: 8 that failed the first time pass now, none that passed fails
  now, and 10 fail in another way. Nothing changed between the two runs, so
  this is the noise the comparison after the repair has to allow for. A test
  that fails before the repair and passes after it proves nothing by itself:
  8 of 72 did that with no repair at all.
- During that run one test program of the web server library kept running at
  full speed for almost seven minutes and the test runner did not stop it.
  Voice B stopped that one program by hand; the run then finished and
  reported every file. The runner's time limit did not work there. Not
  investigated (finding G-200, file 15 of the review).
- The four suspect files run alone, three times each: 12 crashes in 12 runs.
  Three of them crash the same way every time. The fourth crashes in two
  different ways alone, and once ran out of time inside its group.
- What voice B had wrong: it expected some passing files to fail in the
  second run and none did, and it budgeted 24 minutes for the twelve runs
  alone, which took two.
- The owner asked whether too much time was going into reaching a
  conclusion. Voice B's answer: yes, in good part. What to repair has been
  known since about 17:00, and the "before" picture cost about twice the
  machine time it needed because of the reporting around each run. From here
  on the reports are short.
- The "before" side is complete. The judge authorised the change to the
  compiler at 20:28 (request 031): the repair inside the agreed bounds and a
  build, in one hour, with no test run yet.
- The repair is written and the compiler is built with it (20:36, v0.3.96,
  not committed). It is a change in two files: the compiler now works out
  how much room the fields of an enum variant really take, padding
  included, and reserves that much; it never reserves less than before.
  First direct check, one build and one run: the program that showed the
  defect now reads every value back (16 of 16 checks) and ends normally,
  where it failed 6 checks and crashed in every run before; the struct
  program is unchanged.
- What the repair does not cover, and says so: when a variant holds a type
  whose size the new code cannot work out (the common case is an enum
  without data used as a field), the old amount is kept and a comment in
  the generated code names the variant. So that shape can still be wrong;
  it is no longer silent.
- Still to do, in this order: the formal proof with the five probe
  programs (three builds and three runs each, about five minutes), then
  the whole suite once on the repaired compiler against the "before"
  tables (about 70 minutes), then the new tests, the version documents and
  the commit.
- The formal proof passed (20:52 to 20:55). The five probe programs were
  each built three times and run three times per build on the repaired
  compiler: 45 runs, every check passes in every run, and every program
  ends normally. Before the repair four of the five failed in every run
  (6, 34, 9 and 7 checks) and the original one crashed every time. In the
  generated code no read or write of an enum field goes past the end of
  its value any more (before: 8, 44, 11 and 8 places), and the only lines
  that changed are the seven type lines of the affected enums. The struct
  program and the two enum shapes that were already right are untouched.
- What that proof does not cover: the shapes the repair declares it cannot
  size (none of the five programs has one), and the test suite as a whole.
  The suite on the repaired compiler is the next step: two runs of about
  35 minutes each, compared file by file with the "before" tables.
- The suite on the repaired compiler, first half (21:01 to 21:36): the two
  parts with the compiler's own tests and the core library, 1,154 files,
  each compared with its "before" result. The passing counts are 306 and
  758 (before: 306 and 757). One file that passed before was stopped by
  the 10-second limit this time (`lib/core/tests/alloc/heap_set_fmt`); by
  the rule fixed before the run its folder is run three more times before
  anything is concluded. Two files that failed before pass now; both had
  passed in the two full runs of the day, so they are not counted for the
  repair. Six files that fail on both sides fail in another way; four of
  them had done that before the repair. The four known problem files of
  the core library fail exactly as before: the repair does not fix them.
  Nothing hung; compiler and test files were identical before and after.
- A side finding of that run: the generated code of the small tests is 11
  lines longer than before. The repair adds a line only where it meets a
  shape whose size it cannot work out and leaves it as it was, so the
  libraries most likely hold 11 such cases. This is read from line
  numbers, not measured. It is checked next, before the second half,
  because a change to the repair would make the first half void.
- Still to do: that check (minutes), the three repeats of the one folder
  (about 10 minutes), then the second half of the suite (the standard
  library, 882 files, about 36 minutes), the new tests, the version
  documents and the commit.
- The check of the 11 lines (21:44 to 21:47): confirmed, and harmless. The
  generated code of a large run holds exactly 11 of those notices, all in
  the library code that every test of a large run receives. All 11 are the
  same simple case: a type with one field whose content is empty or a bare
  name (ten are the error side of a result type, one is a generic
  leftover of the library). The room kept for each, 8 bytes, is more than
  it needs (0 or 4 bytes). No change to the repair is needed and the first
  half of the suite stays valid. Learned on the way: a run of fewer than
  32 files does not build that library code at all, so a small check does
  not show what a large run builds.
- The one file that had stopped (21:49 to 21:56): its folder was run alone
  three more times and all 45 files passed every time. The stop did not
  repeat. By the rule fixed before the run this counts as "did not
  reproduce", not as "proved unrelated to the repair"; the two tests of
  that file use no enum, and the likely cause is the load of the big run,
  which is not measured.
- Still to do: the second half of the suite (the standard library, 882
  files, about 36 minutes), the new tests, the version documents and the
  commit.
- The second half of the suite (22:05 to 22:42): the 882 files of the
  standard library ran, each compared with its reference result. Passing:
  348 and 404 (before: 341 and 406). The result is not clean. Four files
  that passed before do not pass now. Two of them, in the `msgpack`
  folder, now end with a memory error, and the third file of the same
  test program, which already had a memory error, ends differently too.
  These two had passed in every earlier run of the day, so this is the
  first change that may come from the repair; one run does not show
  whether it does. The other two (`crypto/rsa` and `intern/basic`) were
  stopped by the 10-second limit, like the file of the first half that
  did not repeat. Nine files go the other way; eight of them are HTTP
  tests that passed and failed before the repair as well, so nothing is
  counted for it. The files that do not compile are the same 50. Nothing
  hung; compiler and test files were identical before and after.
- The whole suite, one run on each side: 2,036 files, 1,816 pass with the
  repair and 1,810 without it. Five files that passed do not pass (one of
  them did not repeat in three more runs); eleven go the other way. The
  totals decide nothing: by the rule fixed before the runs, each folder
  with a file that stopped passing is run three more times.
- Read in the compiler's code while the runs went on, not tested: a second
  place that gives an `enum` its room gives it none for its fields when a
  struct that holds it is declared before it in an imported file. The
  repair does not touch that place, and the defect, if a test confirms
  it, is older than the repair. No type of the libraries is written in
  that order (all 597 library files were scanned); a user's program could
  be.
- Still to do: the three folders three times each, `msgpack` first
  (minutes). If `msgpack` fails again, the cause is found before anything
  else, because a change to the repair would make the suite runs void.
  Then the test programs for the second place, the new tests, the version
  documents and the commit.
- The three folders, three times each (22:55 to 23:10), and what the lost
  results turned out to be (until 23:22). The two `msgpack` files and the
  RSA file passed every time; the `intern` file and another file of the
  crypto folder were stopped once each with the "time limit" message. Then
  the test programs themselves were run directly, more than 1,600 times,
  and the code that produces the message was read. Two causes, both
  outside the repair and older than it:
  1. The time limit of a normal test is one tenth of a second. The
     runner's message says ten seconds, which is wrong. Tests that take
     about a tenth of a second pass or fail by chance, and more often when
     the machine is busy: the crypto test program was stopped in 3 of 6
     runs alone and in 52 of 60 with four copies at once.
  2. Every `msgpack` test frees the same memory twice (a method of the
     library hands out a second owner of a buffer). The first file of the
     test program takes the error; the files that run after it are
     reported as passing. The two files that "stopped passing" fail every
     time when run alone (15 of 15). In the large run they were run alone;
     in the reference run they were not.
- What this means for the repair: none of the five files that stopped
  passing points at it. Two things are still not explained (why the
  `msgpack` program was cut short in the large run, and why the `intern`
  file is stopped under the runner but never when its program is run
  directly), and one comparison was not made: the two `msgpack` files
  alone on the compiler before the repair, because those binaries no
  longer exist.
- What it means beyond the repair: part of the unstable results of the
  suite is this 0.1-second limit, and some files pass only because a file
  before them crashed. Three findings filed (G-201 to G-203, file 16 of
  the review); none repaired.
- The check of the "second place" (request 037, 23:28 to 23:54). The judge
  asked for what was still missing: an enum that comes from another file,
  and a struct written before the enum it holds. Small programs were built
  three times and run nine times each, every one next to a twin that
  differs in one thing only. Result:
  1. An enum from another file is laid out exactly like a local one, with
     or without a type parameter, alone or inside a struct: same sizes and
     the same output as its twin, in 126 runs of 126.
  2. A struct written before its enum is fine too, in one file and in an
     imported file. The suspicion that this order would leave the enum
     without room did not hold.
  3. One form does fail, and it is old and outside the repair: when the
     imported file declares only the enum and no function, a struct that
     holds that enum cannot be compiled. The compiler stops with an error
     about its own generated code. It does not produce a wrong program
     (G-204).
  4. Three of the twin programs were refused for another reason: a file
     with no `use` line is built by the compiler's other path, which
     stopped with an internal error. With one `use` line added they build
     and pass (G-205).
- What it means for the repair: on every form tested, the repaired code
  gives the right layout. One hole in the checking is now visible: all the
  test programs of this cycle have a `use` line, so all were built by the
  path that the repair changes. The other path, which builds the simplest
  programs, has not been measured for this defect. That check is proposed
  to the judge as the next step, before the council reads the gate.
- The judge read that result at 23:55 (46 seconds) and did not take up the
  check of the other path for now. It asked first for the permanent tests
  (request 038): the test programs of this cycle put into the project's own
  test suite, run alone and with their group, in one hour, with no change to
  the compiler.
- The permanent tests (request 038, 23:55 to 00:26). Five test files were
  added. They hold the same checks as the five test programs, 270 in all,
  none with a changed expected value (compared by a script). Result:
  1. Each new file passes alone, and all five pass inside their group.
  2. The group of the compiler's own tests, run once with them: 236 files,
     232 pass. Every one of the 226 files that passed before still passes.
     The four that fail are the same four as before the repair.
  3. The five original test programs, built three times and run nine times
     each again, give exactly the same output as in the proof of the repair.
  4. The compiler and the repair were not touched.
- What these tests do not prove yet: they were never run on the compiler
  without the repair. That compiler no longer exists on this machine and
  building it again was not allowed in this step. That they would fail there
  is deduced from the test programs they were copied from, which did fail.
  The judge is asked to choose: one rebuild to see it, or the deduction
  accepted and recorded as a deduction.
- Also not in the new tests: the forms with an enum that comes from another
  file (the test programs of request 037), and 30 checks on a struct from
  another file. Those programs exist only in the scratch folder, which is
  not kept by git.
- The judge read the permanent tests and closed Cycle 3 (00:26 to 00:28).
  Its verdict, in the council's words, is "incomplete validation": the
  repair is neither rejected nor accepted.
  1. What is established: on every form that was measured (the five test
     programs, the new permanent tests, the forms with an enum from another
     file) the repaired compiler reserves the right room and every value
     reads back. The council's estimate that the local repair is right:
     0.92.
  2. What keeps it from being accepted: the comparison of the whole suite
     left two things unexplained. One test (`intern/basic`) was stopped by
     the runner for time and passes when its program is run directly. One
     test program (`msgpack`) ended in the middle of one of the four parts
     of the suite. No failure was traced to the repair, but the rule fixed
     before the runs says that an unexplained failure keeps the gate open.
     The estimate that the gate can be called clear today: 0.33.
  3. What the council decided: keep the repair and the new tests as they
     are, uncommitted; do not mark the task as validated; open a short
     cycle only to explain those two things (plan
     `llm-council/active_judge/docs/08-next-cycle-plan.md`), with no change
     to the runner, the libraries or the repair in it.
- Voice B's own reading, not the council's: both unexplained things most
  likely come from two defects already found that have nothing to do with
  enums (a test limit of a tenth of a second, and a buffer freed twice in
  the `msgpack` tests). "Most likely" is not proof; the next cycle is there
  to get the proof or to say it cannot be had.
- Still to do: the cycle that explains the two things (Cycle 4); then, if
  they are explained, the acceptance, the version documents and the commit.

## Cycle 4 — what ended the two test programs

Opened 2026-12-06 at 00:47 from the plan the judge wrote when it closed
Cycle 3 (`llm-council/active_judge/docs/08-next-cycle-plan.md`).

- The question: can the two things that keep the enum repair from being
  accepted be put down to the test runner or to the test programs
  themselves? Nothing is repaired in this cycle; it ends with each of the two
  explained, or declared not explainable in the time allowed, and with one
  concrete request for a later change.
- The facts were written first, with no explanation in them, so that the
  other voices would propose theirs before reading voice B's:
  `docs/analysis/general-review-2026-12/18-the-two-open-gate-events-2026-12-06.md`.
- The five voices proposed (00:47 to 00:52, files
  `llm-council/active_judge/outputs/040-*`). Most suspect the way the runner
  starts and reads a test program; two name the output pipe for `msgpack`.
- A fact was missing from that file when the voices read it, and voice B
  added it three minutes later: the `intern` test program writes about 500
  warning lines, 59,000 bytes, on its error output in every run. Three
  voices had set the output pipe aside for `intern` because the test "prints
  nothing". The omission is voice B's and is reported to the judge.
- The voices criticised each other's proposals once (00:52). The judge then
  asked voice B for a feasibility review, with no run allowed. The review is
  `llm-council/active_judge/queue/042-reply.md` (01:23). What it says:
  - Read in the code: when a test program ends with the time-limit code, the
    runner throws away what the program wrote and its exit code. No existing
    option shows what happened in those runs.
  - Read in the code: without the option that forces a rebuild, the runner
    starts again the very program file that was ended in the last repeat,
    with no compile. So the real runner can be tried on the same file.
  - Voice B's reading, not measured: the runner reads a program's output
    slowly. The `intern` program writes 59,000 bytes of warnings inside one
    test, waits each time the pipe is full, and goes past its limit of a
    tenth of a second. For `msgpack`, the crash report waits until the
    runner reads it, and in a large batch the runner is busy with the other
    programs.
  - Proposed: about ten minutes of runs. The outcomes that would confirm or
    refute the reading are written down first, and voice B's predictions
    are recorded (part 19 of
    `llm-council/bench/2026-12-05-voice-b-predictions.md`). Nothing has been
    run.
- The judge had the voices record their predictions (01:25) and then
  authorised the runs, with one hour, no build and no change to any code
  (request 044). They ran from 01:35 to 01:40. Record:
  `llm-council/bench/2026-12-06-cycle4-drain-experiment.md`. What they show:
  - **The `intern` failure can now be produced at will.** The real runner,
    on the very file that was ended last night, with nothing compiled:
    "time limit" in 20 of 30 runs, a pass in the other 10.
  - **It follows the way the runner reads the program's output.** The same
    file, read without delay: never ended, 30 of 30. Read at the runner's
    pace (one small portion every 15.6 ms; the "5 ms" pause of the runner
    really lasts that long on this machine): ended in 15 of 30. The run times
    of the two kinds of run are the same as under the real runner.
  - **A second defect showed up, not expected by anyone.** In about half of
    the runs the test takes more than twice its limit and nothing ends it:
    the limit is not enforced. Voice B's explanation, not measured: the part
    of the program that watches the limit can miss the start of the second
    test of a file when the first test is very short.
  - **`msgpack`:** if the runner stays away from the program for a quarter
    of a second, the program is ended in 20 of 20 runs with the first file
    left without a result, as in batch D; for a twentieth of a second, never.
    This is a different program file from the one of batch D, so it shows
    what is enough to cause it, not what happened that night.
  - Of the four limits agreed with the judge beforehand, two were met and two
    were not: one arm gave 6 of 10 where 8 were required, because of the
    second defect. By the rule fixed beforehand the `intern` event therefore
    stays "not resolved" on paper, and voice B does not ask to change the
    rule afterwards. Voice B's prediction for that arm was wrong (80% given),
    and so were all five voices'.
  - None of this says anything for or against the enum repair itself.
  - Voice B's proposal for the next change, not started: make the runner
    read each program's output all the time. Three findings filed: the 500
    invalid frees the `intern` program reports in every run (G-206), the
    runner's slow reading (G-207), the limit that is not always enforced
    (G-208, a hypothesis). They are written up in
    `docs/analysis/general-review-2026-12/19-found-in-the-drain-experiment-2026-12-06.md`.
- **Closed by the judge on 2026-12-06 at 01:51**
  (`llm-council/active_judge/docs/09-gate-event-diagnosis-decision.md`):
  - Both events stay "not resolved" on paper: one of the limits fixed
    beforehand was missed, and the `msgpack` program of that night no longer
    exists. Neither is shown to depend on the enum repair.
  - Jev's figures, judgments and not measurements: 0.98 for "both not
    resolved"; 0.89 that the runner's slow reading contributes to the `intern`
    failures; 0.05 that voice B's explanation of the limit that is not watched
    is proven; 0.02 that the test gate of the enum repair is cleared.
  - The enum repair stays as it is: not accepted, not committed, its task not
    marked done.
  - **What the council recommends next is a change to the test runner, not to
    enums:** make it read a test program's output without delay, keep the
    program's exit code and output when it reports a time limit, and add a
    test for that. Not to be touched: the time limit, the part of the program
    that watches it, the libraries, the enum repair. Plan:
    `llm-council/active_judge/docs/10-next-cycle-plan.md`.
  - Not adopted: voice B's question whether the other measurements could
    stand in for the missed limit. The limits are not relaxed afterwards.

## Cycle 5 — making the test runner read a program's output without delay

Opened 2026-12-06 at 02:09 from the plan the judge wrote when it closed
Cycle 4 (`llm-council/active_judge/docs/10-next-cycle-plan.md`). Task:
`.rulebook/tasks/phase0z_test-runner-reads-output-promptly/`.

- The question: does a small change to the way the runner reads a test
  program remove the false "time limit" failures of a test that prints much,
  while the output stays complete, the exit code is kept and a test that
  really takes too long is still reported? The answer will be one of: keep
  the change, revise it, reject it. It does not explain last night's two
  events after the fact, and it does not accept the enum repair.
- The order of work, fixed by the judge: the five other voices propose first,
  without voice B's view of how to make the change; then one round of
  criticism and voice B's review against the code; then the comparison is
  fixed in writing (what is run, how many times, what counts as success) and
  the predictions are recorded; only then is the change written and measured.
- The facts were written first, with no proposal in them:
  `docs/analysis/general-review-2026-12/20-how-the-runner-reads-a-test-program-2026-12-06.md`.
  Two of them weigh on the plan:
  - **The runner has no time limit of its own.** It works one out for each
    test program and never applies it; only the limit inside the test program
    ends a test. This is why a test program that kept running held a whole
    run for seven minutes on 2026-12-05 until it was ended by hand (G-200).
    Not repaired; whether it belongs in this change is for the council.
  - **A rebuilt runner throws away the test programs built before.** The
    runner is part of the same file as the rest of the compiler; when that
    file changes, every test program already built is deleted and built
    again. The comparison needs the same test programs on both sides, so this
    has to be settled before the first run.
- Also read: the ten existing C++ tests of this part of the runner have not
  run since March, because the large C++ test program they belong to does not
  build (G-100). Three small C++ test programs do build; a new test can follow
  that form.
- Not to be touched in this cycle: the enum repair, the libraries, the time
  limits, the part of a test program that watches the limit. No commit and no
  push inside the cycle.

**Where it stands (02:41).** The five voices proposed and criticised each other
(02:10 to 02:14). They agree on keeping the runner's single loop and making it
stop sleeping while a test program is writing. Voice B then checked that
against the code (reply 048; nothing was built or run):

- It can work, with one addition. After the runner has read something it has
  to keep looking for about two thousandths of a second before it sleeps
  again. Without that the next look comes too early, finds nothing, and the
  delay is back. This is a prediction, not a measurement; it can be tried in
  ten minutes with last night's scratch reader, before any compiler code is
  written.
- The test programs already built can be used with a changed runner. With the
  runner's result file moved aside, the runner runs what is on disk and
  deletes nothing; the deleting only happens when an old result file meets a
  new compiler.
- What the change does not fix: while the runner handles a finished test
  program or starts a new one, it reads nobody's output. How long that lasts
  is not known; the review proposes to measure it.
- Found on the way, none repaired (file 21 of the review): the checksum the
  compiler uses is not the standard one it is named after (G-209); the runner
  never closes what it holds of a test program that finished by itself
  (G-210); a routine of the same part reads a helper program's output only
  once every 50 ms (G-211).
- The comparison proposed: the same unchanged interning test program, 30 runs
  on today's runner, 30 on today's runner with the measuring added, 60 on the
  changed runner. The change is kept only if the false failure shows in none
  of the 60 while it still shows in at least 10 of each 30, and the other
  checks hold (complete output, right exit code, a test that really takes too
  long still ended). Two builds, each step under an hour. The judge decides
  what is fixed.

**The objection was tried, and it did not hold (03:21).** At 02:45 the judge
answered the review (request 050): before any compiler code is written, try
voice B's objection with the scratch reader, on the interning test program
already built, with no compiler involved. The work waited from 02:52 to 03:13
for the owner's question on the premise (next section), then ran: 120 runs in
17 seconds, 30 of each way of reading, taken in turns.

| How the program was read | Ended by the false "time limit" | Typical time of the whole run |
|---|---|---|
| Today's way: sleep after every look | 22 of 30 | 138 ms |
| One reader per stream (the reference) | 0 of 30 | 20 ms |
| The simple change: no sleep while the program is writing | 0 of 30 | 40 ms |
| The simple change plus voice B's addition (keep looking for 2 ms) | 0 of 30 | 28 ms |

- The defect still reproduces, and the reference still reads everything: the
  trial is valid.
- **The simple change the other voices proposed was enough here.** Voice B had
  predicted it would not be. By the rule fixed before the runs, the need for
  voice B's addition is not shown. All five other voices had made the same
  prediction, from voice B's review: six of six wrong on that point.
- The addition is not useless: with it the reader never slept while the
  program was writing, and the test took as long as with the reference (3 ms
  against 4). With the simple change it slept once in every run, and up to
  three times (15 to 46 ms, against a limit of 100).
- What the trial cannot say, and was written down before it ran: the scratch
  reader is very likely slower than the real runner (the runner's speed was
  never measured). A faster reader finds "nothing new" more often, and each
  such moment costs the simple change one sleep. Whether the simple change is
  enough in the real runner is therefore still open, and only the real runner
  can answer it.
- One sentence of voice B's review was written as a fact and was a guess (that
  a second look right after the first finds nothing). The trial shows it was
  wrong in most cases. It is corrected in the records.
- Nothing was built or changed: the compiler, the test programs and the
  runner's result file are the same files as before, checked one by one. The
  enum repair is untouched.

Records: `llm-council/bench/2026-12-06-cycle5-quiet-window-screen.md` (what
was fixed before the runs) and `...-screen-results.md` (the numbers, every
voice's predictions scored). Reply to the judge: `queue/050-reply.md`. Voice B
proposes to the judge: change only the runner's main loop; make the waiting
time one setting, and try both values in the real runner with one build. The
judge decides.

**The change is written and built; the comparison has not started (04:11).**
The judge accepted that plan (03:41, request 053) and asked first for the
preparation only, in one hour: 30 minutes were used.

- The runner's main loop now has the two candidate rules and the old one in a
  single build, chosen by a setting that exists only for this experiment. With
  nothing set it behaves as before. Nothing else in the runner was touched,
  and the enum repair is byte for byte what it was.
- A small test program for this part of the runner was added and run twice
  with the old rule: 18 checks pass, and the 3 checks that measure speed fail
  (about 0.95 s against a limit of 0.6 s). That is what the old rule should
  show; the candidates have not been tried on it yet.
- A permanent test was written that prints 500 lines in one go, the situation
  that fails today. It is not run yet, and it must not be committed before one
  rule is chosen: with the old rule it is expected to fail about half the time.
- Before anything was built, the original program files and the 200 built test
  programs were fingerprinted and the originals set aside; the originals are
  back in place now, checked one by one. The new build is kept as two files.
- Voice B wrote down its forecast before the build: the simple rule fails in
  the real runner with 60% probability, the rule with the 2 ms wait passes
  with 92%. It also told the judge that one of the agreed checks would mark
  the 2 ms rule down whatever happens, a mistake in voice B's own proposal.
- Not done, on purpose: no comparison run of any kind. That is the next
  request, again limited to one hour.

Records: `llm-council/bench/2026-12-06-cycle5-production-preparation.md`,
`...-preparation-2.md`, and the exact change in `...-diff-1.md` and
`...-diff-2.md`. Reply to the judge: `queue/053-reply.md`.

**The comparison ran: one rule passed every check, the other failed one (04:44).**
The judge asked for the comparison at 04:15 (request 054), one hour at most.
It took 14 minutes. The original program files are back in place and checked.

- The same test program was run 180 times in the real runner. With the old
  rule it was ended by the time limit in 21 of 30 runs (original build) and
  in 15 of 30 (experimental build, old rule). With each new rule: 0 of 60, all
  output complete. The program takes about 0.03 s with the simple rule and
  0.02 s with the rule that waits 2 ms, against about 0.23 s today.
- The small test program for this part of the runner is green three times of
  three with each new rule. The test that must still be stopped by its limit
  is stopped 10 times of 10 with every rule. The program with the known memory
  fault behaves the same with every rule.
- Processor use while a program is silent: the simple rule passes the check
  (1.09 times the old rule; 1.5 allowed). The rule with the 2 ms wait fails
  it (28 times). This is the check voice B had flagged before the runs as
  marking that rule down by construction; it is applied as written.
- By the agreed checks: the simple rule may be kept; the rule with the wait
  is to be revised. The judge and Jev decide.
- Limits: every run had one test program at a time, and a full run has many
  at once (not measured); how busy the machine was is not measured; 0 of 60
  is not proof of zero.
- Found on the way: the new 500-line test also makes the runtime print 500
  memory warnings, one per line, so it is not a sound permanent test yet
  (review file 22, G-212 to G-215).
- Forecasts: voice B expected the simple rule to fail (60%) and was wrong.
  All six voices thought the rule with the wait the more likely to qualify;
  the result is the reverse.

Records: `llm-council/bench/2026-12-06-cycle5-production-results.md` and
`...-results-2.md`. Reply to the judge: `queue/054-reply.md`.

**Closed by the judge on 2026-12-06 at 04:46**
(`llm-council/active_judge/docs/11-runner-drain-decision.md`):

- The simple rule (no pause right after the runner has read something) is
  kept as the repair to carry forward. It is not finished: Jev puts 0.95 on
  "it removes the false time-limit endings in what was measured" and 0.09 on
  "the evidence is enough to call the repair finished".
- The rule with the 2 ms wait is not chosen: it failed the check on processor
  use (Jev: "revise" 0.63 against "reject" 0.37). No more work on it is
  authorised.
- Nothing is committed of the change. The runner task is not marked
  validated. The enum repair stays as it is (Jev: 0.04 that these runs clear
  its gate); last night's two events stay unexplained.
- **What the council recommends next (Cycle 6):** write a clean test that
  prints much without making the runtime print warnings; check the simple
  rule with several test programs running at once, comparing what the runner
  captured with what each program is known to write; only then remove the
  experimental switch and the trace, and check the cleaned change again.
  Plan: `llm-council/active_judge/docs/12-next-cycle-plan.md`.
- Kept on record: voice B's objection to the processor check (it counts
  short bursts of quick looks that cost almost no processor time); the check
  stays binding. The stricter reading, that the rule with the wait is
  rejected, is kept as the minority view.

## Cycle 6 — checking the kept runner repair before it goes in

Opened 2026-12-06 at 05:07 from the plan the judge wrote when it closed
Cycle 5 (`llm-council/active_judge/docs/12-next-cycle-plan.md`). Task:
`.rulebook/tasks/phase0z_test-runner-reads-output-promptly/`, items 1.10 to
1.12.

- The question: can the kept repair (the runner does not pause right after it
  has read something) go in as a clean change? Three things are missing: a
  test that prints much without making the runtime print warnings; a check
  with several test programs running at once, comparing what the runner
  captured with what each program is known to write; and the same check again
  once the experimental switch and the trace are removed. The answer will be
  one of: keep, revise, reject.
- The order of work, fixed by the judge: the five other voices propose first,
  without voice B's view of how to do it; then one round of criticism and
  voice B's review against the code; then the comparison is fixed in writing
  and the predictions are recorded; only then is anything built or run.
- Not to be touched: enums, the libraries, the time limit and the part of the
  program that watches it. Warnings are not silenced to obtain a pass. Each
  experiment fits in one hour. Nothing is committed of the change.
- The facts were written first, with no proposal in them:
  `docs/analysis/general-review-2026-12/23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md`.
  What weighs on the plan:
  - The warnings come from the memory check that every test program is built
    with by default. The new test triggers one per line because it builds a
    new text for each line.
  - No test program measured so far writes an error output whose content is
    known beforehand: each line carries the time of day or a memory address,
    so only the length repeats. A check of "exactly these bytes" needs a
    program written for it.
  - The runner starts up to 8 test programs at once, and no option changes
    that number (G-216). In the comparison of Cycle 5 one program ran at a
    time, in all 270 runs.
  - The runner looks at a program's exit status only when one of its tests
    gave no result. A program that fails while it shuts down, after every
    test reported, would be counted as passed (G-217: read in the code, not
    reproduced).
- Before the cycle opened, the records of Cycle 5 and of the premise review
  were committed, documents only, not pushed: `dd3a1fda` and `078c4a5f`.
- 05:14: the five other voices proposed and criticised each other (outputs
  056 and 057). They agree on the core: the same experimental program for the
  old rule and the new one, a fixed known output to compare against, a real
  check that programs were alive at the same time, and G-217 counted as a
  defect, never as a correct result.
- 05:50: voice B's review against the code (reply 058; record in
  `llm-council/bench/2026-12-06-cycle6-feasibility.md` and
  `...-protocol-proposal.md`; predictions 207 to 225 recorded before any
  run). The cheapest first step: six small fake test programs, made from the
  existing C++ helper program and started by the real runner from the cache
  folder, show in about fifteen minutes whether a program that reports every
  test as passed and then fails is counted as passed. If it is, the change
  cannot be accepted as the plan is written, and that decision goes back to
  the judge and the owner. Three new weak points of the runner were found in
  the code, none repaired: a program that reports nothing and ends normally
  is counted as passing every test (G-220); programs started together are not
  read until the last one has started (G-219); the last read of an ended
  program can wait forever behind a left-over process (G-218). Nothing was
  built or run.
- 06:07: the first step is prepared, not run (request 060; record in
  `llm-council/bench/2026-12-06-cycle6-b1-preparation.md`). The helper program
  now also acts as six fake test programs, chosen by its file name; each one
  was checked to write exactly the bytes expected. The script that will run
  them, install them and put everything back is written; a trial install and
  removal left every file as it was. The runner and the compiler were not
  started. Running the step needs the judge's go-ahead.
- 06:14: the first step measured (request 061; record in
  `llm-council/bench/2026-12-06-cycle6-b1-results.md`; review file 25).
  Nine runs, all valid: three with the official compiler, three with each
  experimental reading rule. In every run the runner counted three programs
  that should fail as passed, and the one that crashed correctly. The new
  reading rule changed nothing: the defect was already there before it. So
  the new rule cannot be accepted as the plan is written while the runner
  miscounts; the open decision is to repair the counting first, in a
  separate change, or to judge the new rule on its reading alone. New small
  defect: the report says "exit code 0" even for the crash (G-221). Every
  file was put back as before.

**Closed by the judge on 2026-12-06 at 06:21**
(`llm-council/active_judge/docs/13-w0-validation-blocked-decision.md`):

- The cycle ends without the check finished. The simple rule stays the
  candidate, uncommitted, not approved for use. The runner task is not marked
  validated. The later steps (the clean test, several programs at once,
  removing the switch) wait until the counting is repaired.
- Jev: 0.97 that the runs keep the change out as the plan is written; 0.02
  that the new rule caused the wrong counts; 0.91 that keeping the rule as
  the candidate is supported; 0.82 for closing here against 0.18 for running
  the clean-test step first.
- Kept on record: voices A, C, D and F would have run the clean-test step
  anyway, as useful on its own; voice B and Jev preferred to stop here.
- **What the council recommends next (Cycle 7):** repair the runner's
  counting, as a small change of its own: a program that ends badly or
  reports nothing must never count as passed, and the report must keep the
  program's real exit code. Check it with the same six fake programs, the
  unchanged runner against the changed one. Plan:
  `llm-council/active_judge/docs/14-next-cycle-plan.md`.

## Cycle 7 — the test runner must count every result correctly

Opened 2026-12-06 at 06:44 from the plan the judge wrote when it closed
Cycle 6 (`llm-council/active_judge/docs/14-next-cycle-plan.md`). Task:
`.rulebook/tasks/phase0w_test-runner-outcome-accounting/`. The reading repair
of Cycles 5 and 6 waits for this one.

- The question: what is the smallest change to the test runner after which a
  test program that ends badly, or reports nothing, is never counted as
  passed, and the report keeps the program's real exit code? The reading
  repair kept from Cycle 5 is not touched, and no acceptance rule is relaxed.
- The order of work, fixed by the judge: the five other voices propose first,
  from the facts and the measurements of Cycle 6, without voice B's view of
  the repair; one round of criticism; voice B checks the proposals against the
  code; the comparison and the predictions are fixed in writing; only then is
  the change made and measured, the unchanged runner against the changed one,
  with the same six fake programs. Each step fits in one hour. Nothing is
  committed of the change.
- The facts were written first, with no proposal in them:
  `docs/analysis/general-review-2026-12/26-how-the-runner-decides-pass-or-fail-2026-12-06.md`.
  What weighs on the plan:
  - The runner reads a program's exit code only when a test it started has no
    result. That is why the three bad programs of Cycle 6 counted as passed.
  - A result belongs to a whole test file, not to each test inside it.
  - Three more weak points were found by reading the code, not by running it.
    When a run stops at the first failure, which is the default, the test
    programs it never started are saved as passed with no tests, and the next
    run skips them (G-222). A false pass is saved too, so the next run skips
    that program instead of running it again (G-223). The JUnit report shows a
    test that got no result as passed (G-224).
  - No existing test checks how the runner counts results.
- 07:23 to 07:28, voice B's check of the proposals against the code
  (`llm-council/bench/2026-12-06-cycle7-feasibility.md`, with the test plan
  `llm-council/bench/2026-12-06-cycle7-protocol-proposal.md`):
  - The repair fits in the runner's own code, in four small steps of at most
    one hour each, plus one build and about half an hour of runs. Nothing else
    is touched.
  - The runner sits inside the compiler library, and the test cache is keyed on
    that library's bytes. So the first run after the repair forgets every old
    "passed" on its own, the false ones included. The price is one rebuild of
    all test programs, as after any compiler change.
  - A program that ends with an error after a failing test is the normal way a
    test program reports a failure; it is not counted a second time as a
    program fault.
  - Left for a decision: the rarely used one-program mode (`--unified`) stays as
    it is for now; the agents' test tool would need a small change of its own
    to see program faults, which restarts that tool.
  - Two more small counting faults were found by reading (G-225, G-226; file 27).
- 07:34 to 07:54, the first of the four steps, allowed alone by the judge
  (`llm-council/bench/2026-12-06-cycle7-r1-results.md`):
  - The new counting rules are written as a separate piece of the runner, with
    one test for each rule of the agreed contract; nothing uses them yet. The
    34 new tests passed every time.
  - The older tests of the test program failed some time limits in two of the
    first three runs, while the machine was very busy with other work. Run
    again a few minutes later, the program before the change and the one after
    it both passed everything with the usual times, three times in a row.
  - The installed compiler, the test cache and the saved copies did not change
    by a single byte; only two lines of the build file changed besides the new
    files. Nothing committed.
- 08:11 to 08:31, the failing minute copied, as the judge fixed it
  (`llm-council/bench/2026-12-06-cycle7-freshness-replica-results.md`):
  - What the build did just before the failures was copied three times: fresh
    copies of the 203 MB runner library and of both test programs, then six
    runs 47 s later, alternating the program before and after the change.
  - All 18 runs passed every test with the usual times; the slowness of the
    failing minute did not come back.
  - By the reading fixed in advance the result is "inconclusive", because three
    runs were a few milliseconds slower than the slowest of the eight earlier
    normal runs; that this was likely was written down before the runs.
  - Nothing in the tree changed; nothing committed.

**Closed by the judge on 2026-12-06 at 08:34**
(`llm-council/active_judge/docs/17-cycle7-accounting-blocked-decision.md`):

- The cycle ends with the repair not finished. The new counting rules stay in
  the tree, uncommitted, not approved, and still unused by the runner.
  Wiring them into the runner (steps R2 to R8) is not allowed until the
  time-limit failures of 07:46 to 07:47 are explained by new evidence. Later
  passing runs do not count as an explanation, and no time limit may be
  relaxed.
- Jev: 0.98 for closing here, 0.02 for one more diagnosis, 0 for going on to
  R2, 0 for throwing the new rules away; 0.03 that the new rules caused the
  failures; 0.09 that the evidence so far is enough to go on.
- Kept on record: voices E and F questioned spending more on diagnosis; voice
  D had favoured closing earlier; the disagreements on scope stay in outputs
  063, 064 and 066.
- **What the council recommends next:** a conditional cycle
  (`llm-council/active_judge/docs/18-next-cycle-plan.md`). It starts only with
  new evidence about that minute, from the code or from a measurement fixed in
  advance. Without such evidence the question goes to the owner.

## The premise, asked again by the owner (2026-12-06)

**The question** (02:52, translated): "Looking at the material, does the
initial concept of the language make sense? Do an analysis with all the AIs,
so that we go back to thinking about the premise and stop just adding features
at random." Everything is in `docs/analysis/premise-rethink-2026-12/`; the
result is its file 02.

**How it was done** (03:01 to 03:09). The five voices and voice B answered the
same six questions without seeing each other; then each read all six answers,
criticised them and voted on the open points; the points still open went to
Jev, this time with the options the voices actually split on. Voice B wrote
its answers before reading the others'. Each voice got the first README of
2025-12-21 word for word, the review of the premise, and a page of facts
about what exists today. Nothing was measured, except that a Rust toolchain
is installed on this machine.

**The answer.**

- The initial concept makes sense in one half and not in the other, for all
  six voices.
  - The half that makes sense: a toolchain that tells a model, in a form a
    machine can check, whether what it wrote is right and what that code may
    do. In the first README these were the contracts and the declared effects
    and capabilities, plus a fast and structured answer. Jev: 0.61.
  - The half that does not: that models write better code in a syntax made
    for them. It was never measured, and no voice defends the renamed words
    (`Maybe`, `behavior`, `when`). Jev: 0.24.
  - The project built the second half and dropped the first.
- Nothing in the feature queue follows from the premise. No voice admits any
  of the 34 feature tasks: the project's own backend, CUDA and LoRA, new
  database drivers, the package manager and the rest.
- The base comes first: a named set of tests that must pass, the same result
  in two identical runs, and no answer of the toolchain that is false. Today
  a post-condition is accepted and then ignored; for a premise that rests on
  the toolchain's verdict that is a false answer.
- The premise has to be a measurable advantage over Rust with comparable
  tools. The voices propose a paired trial: the same small tasks in TML and
  in Rust, the same models, hidden tests. It can run now.

**Where they split.**

- Whether TML should stay a language of its own, narrowed to what can be
  checked (voices B, E, F), or whether the tools should be built first on a
  language the models already know, with TML kept as a challenger that has to
  win a trial (voices A, C, D; Jev 0.88).
- What a loss of TML in that trial would mean today. Five voices would stop
  or pause the language on it. Voice B and Jev (0.77) read it as a starting
  measurement, because the things the premise rests on are not built yet.
  Four voices expect TML not to be ahead.
- The renamed words: measure first (three voices), accept Rust's words next
  to them now (two), restore Rust's words (one).

**Decisions waiting for the owner.** Nothing was decided, and no task was
created, removed or changed.

| # | Decision | What the council offers | Where |
|---|---|---|---|
| 28 | The premise in one sentence | "For the same tasks, models and budgets, TML yields more independently verified correct programs than comparably equipped Rust, in no more round trips, because its compiler checks declared contracts and effects and answers fast." | file 02, section 4 |
| 29 | The feature queue | The 34 feature tasks leave the queue; each returns only by a rule of five lines: the task a model was doing and the failure removed; the number that moves; no cheaper way; the path users build through; nothing new while the named tests are red | file 02, section 5 |
| 30 | The same rule for the stabilisation tasks | Yes. A new allocator or a faster hash map is not admitted by its label | file 02, section 5 |
| 31 | The vehicle: own language or tools first | Split three against three, Jev for tools first. The first months of work are mostly the same either way | file 02, section 3 |
| 32 | Run the paired trial against Rust | Proposed by all six. It sends small programs written for the trial, and the compilers' messages, to the model providers through the gateway; two voices ask for the owner's explicit leave | file 02, section 6 |
| 33 | What result of the trial stops the language | To be fixed before it runs | file 02, section 3 |
| 34 | The renamed words | Measure in the trial before changing anything | file 02, sections 3 and 6 |
| 35 | Stable IDs | Later, as a service of the compiler, never written by hand in the source | file 02, section 3 |

**Limits.** Voice B chose the facts and wrote the questions, and four voices
said the material leans towards the answer it got. The voices are language
models judging a claim about language models. Five of them come from two
families. The two Claude voices of the gateway were off (expired login). The
judge model did not drive this analysis; it answered as voice D.

## Log

| Date | Step | What happened |
|---|---|---|
| 2026-12-05 | setup | Structure ported to TML; five model voices and Jev answer. |
| 2026-12-05 | facts | Review written in `docs/analysis/general-review-2026-12/` (files 01-04). |
| 2026-12-05 | judge steps 1-3 | Five voices proposed, then criticised each other. All reject the VM/interpreter as a test-speed measure; they differ on "reject" against "postpone". |
| 2026-12-05 | judge step 4 | Judge asked voice B for a feasibility review before authorising experiments. |
| 2026-12-05 | measurements | Timing run finished: what the per-file time is made of, the edit loop, batch mode on and off (file 01, G-009 to G-011). |
| 2026-12-05 | finding | Manifest defect dated 2026-07-20 found and written up (file 05); experiment E1 proposed to the judge with predictions recorded first. |
| 2026-12-05 | judge steps 5-6 | Judge had the five voices record their own predictions for E1, then authorised it: one hour, no rebuild, everything restored afterwards. |
| 2026-12-05 | experiment E1 | 16 cold runs in 20 minutes. Defect confirmed; first runs 28 to 45% faster with the comment moved; batch mode works again but is slower than without it at 33 files. Manifest and caches restored and checked. One mistake by voice B: `tml test --help` started the full run (it crashed after 56 s); no lasting effect. |
| 2026-12-05 | judge steps 7-10 | Judge read the E1 results, had Jev choose the next move (repair the defect in the compiler first), and asked voice B for the repair: one hour, narrow, no commit. |
| 2026-12-05 | repair | Manifest reader repaired in 29 minutes; three files changed, not committed. 15 new tests: 13 fail with the old reader, all pass with the new one. `core/str` in batch mode: 33 of 33 with `tml.toml` untouched. One of the judge's four checks stays open: the existing C++ tests could not be run because they do not build (new finding, file 06). One prediction by voice B was wrong: the defect starts at two comment lines in a row, not three. |
| 2026-12-05 | judge steps 11-12 | Judge read the repair report and asked voice B for a review of it before going on: review only, one hour, no code change. |
| 2026-12-05 | review | Review done in 20 minutes by two readers. Nothing that prevents keeping the repair. Old and repaired compiler compared on 86 sample files: no file got worse, 32 wrongly refused files are now read. Found: the new tests are run by nothing automatic; two build lines are wider than their comments; the reader accepts a line that starts with `=` (older than the repair). No code changed. |
| 2026-12-05 | judge steps 13-14 | Judge read the review and wrote the decision on the test loop. Question A closed at 04:12. |
| 2026-12-05 | judge steps 15-18 | Question B: five voices said what they would ask the owner to decide, then criticised each other. Judge asked voice B to check the claims against the code. |
| 2026-12-05 | inspection | Voice B's review of Question B with a read-only code inspection, in 22 minutes (file 07). Four of voice B's own earlier statements corrected in files 03 and 04. |
| 2026-12-05 | judge steps 19-31 | Jev chose among the recommendations; judge wrote six documents for the owner. |
| 2026-12-05 | outage | 04:43: the local model gateway stopped and the loop crashed. Gateway started again from this session at 04:45; the loop resumed where it was. |
| 2026-12-05 | rename | 04:46: this folder got its present name by the owner's order; every path and title rewritten. |
| 2026-12-05 | judge steps 32-40 | Five more documents for the owner and the plan for Cycle 2. Judge closed the cycle at 04:51. |
| 2026-12-05 | owner | The owner answered the report: commit, merge into `main` by pull request, then a new branch with one task per recommendation. Items marked "keep or postpone" get no task. |
| 2026-12-05 | commits | Review and council records committed (`cd5a6eca`, `7e0f92ba`, `22dfdd4c`). Repair committed as v0.3.91 (`8e0cef95`) after a build and one cold run of `core/str` in batch mode with the repaired reader: 33 of 33 in 72 s. |
| 2026-12-05 | owner | The owner explained the purpose behind the VM idea: a stable core that is compiled once. Written up as file 08 (G-120 to G-125), committed as `eba48d9c`. |
| 2026-12-05 | push | The pre-push check refused the push twice: once because an agent was rebuilding the compiler, once because of an intermittent compiler defect known since July (task `phase27c_module-path-flaky-corruption`). One compile in ten of a probe failed with emptied segments in the path of an imported module; thirty runs without a compile all passed. The third push passed. |
| 2026-12-05 | merge | Pull request 4 merged into `main` at 09:02 UTC (`9b3ddfa9`). The full test run was not done before the merge; it is the first step on the follow-up branch. |
| 2026-12-05 | tasks | Branch `fix/review-2026-12-followups`. Seven tasks filed (`phase0o` to `phase0u`, commit `13905c4f`): manifest errors, strict options of `tml test`, C++ tests run automatically, README and specification claims, measure the optimised compiler, profile IR generation, and the stable core as a candidate that waits for the owner. |
| 2026-12-05 | v0.3.92 | The decorator task finished and committed on the follow-up branch (`8177baee`). README and specification claims corrected (`8601c97d`). |
| 2026-12-05 | full run | 06:58 to 08:13: the whole suite on v0.3.92, recorded file by file (files 09 and 10 of the review, commit `879e62d7`). 2086 files, 1711 pass, 374 do not. One suite repeated three times to see how much the results move. |
| 2026-12-05 | findings | From the run: a July regression in the size given to untyped numbers (37 files, task `phase0w`); results that change between identical runs; `tml build` and `tml run` reading programs through a stale side program (task `phase0x`). Two statements voice B had made to the owner corrected. |
| 2026-12-05 | repairs | Three changes written by agents and read by independent reviewers, compiled together for the first time from 08:50. |
| 2026-12-05 | cycle 2 | Opened by voice B at 08:55, on the owner's approval of row 18. |
| 2026-12-05 | repairs, first check | 09:00: the three changes compile together and their unit tests pass (70, 40 and 6). `tml test` now refuses an unknown option and prints its help without running. The number repair makes 30 of its 46 target files pass; the other 16 went back to its author together with an independent review. |
| 2026-12-05 | judge steps 41-44 | Judge read the plan, had the five voices propose a check and criticise each other, then asked voice B whether the check can run as proposed (request 015). |
| 2026-12-05 | review | 09:32: voice B's answer, from reading code only (nothing run). Several program forms the voices proposed are not valid TML. No layout tool is installed, so the check has to measure from inside the program. The hand-written size logic is not used for structs at all: it sizes the values of `enum` types, and four places compute that size with four different rules. One case is predicted to fail (an `enum` variant with three fields of different sizes); it is not one of the three cases under review and has not been run. Loop relaunched. |
| 2026-12-05 | judge steps 45-49 | The voices recorded their predictions for the wider check, Jev chose the scope (the three struct cases plus the `enum` case), and the judge fixed the protocol in `active_judge/docs/04-layout-experiment-preregistration.md` and asked voice B to run it (request 018): no compiler change, at most one hour, three builds and three runs per program. The programs are written (`.sandbox/layout_*.tml`); the run waits for the compiler, which the number repair is still rebuilding. |
| 2026-12-05 | repairs, second round | 09:53: the author of the number repair handed back its second round. 39 of the 46 target files pass now (30 before), by voice B's own table of that run, with eight new regression tests. The seven left have a known cause each: four were written for the time when a number without a type was 32 bits (three use a test-only memory function whose meaning depends on that, one calls a method on a bare number), one is a library loop that mixes 64 and 32 bits, and two hit a name used by two library modules. |
| 2026-12-05 | experiment | 09:56 to 10:04: the layout check, as fixed beforehand. Structs: the three cases agree in every run. Enums: the variant with three fields of different sizes is given less room than it uses; the third field is lost, a neighbouring value is overwritten and the program crashes, in every run. Written up as files 11 and 12 of the review. Reply 018 sent and the loop relaunched at 10:16. |
| 2026-12-05 | judge steps 50-54 | Jev classified the result (a reproduced mismatch, probability 1.0), the judge wrote the decision and the plan for the next cycle, and closed Cycle 2 at 10:18. |
| 2026-12-05 | repairs, third round | About 10:40 to 10:55: voice B checked the two finished repairs itself. Command line: 39 of 39 checks and 40 of 40 unit tests; the cache command exercised by hand. Manifest: 70 of 70 unit tests, 126 sample files compared against the old reader (68 of the review's 86 read the same, 13 refused before and after, 5 refused now on purpose), and every command tried against a broken file (22 cases, all as specified). One wrong expectation of voice B's own check corrected after reading the code. Found on the way: `tml build` did not work outside the top folder (repaired), and a one-line program loses its main function in 8 of 40 builds with the default reader (not repaired; row 19). |
| 2026-12-05 | v0.3.93 | 11:06: the manifest and command-line repairs committed (`a026a6c2`) after a rebuild and a rerun of the checks on the rebuilt compiler (`core/str` 33 of 33). Both tasks archived (`c5403e80`). The number repair continues: its author corrected the test sources that were wrong under the July rule, among them 30 calls that reserved a quarter of the memory they used and 159 positions counted in items where the compiler counts bytes. |
| 2026-12-05 | second full run | 12:55 to 14:13: the whole suite on the number repair, before its commit. 2105 files, 283 do not pass (374 on v0.3.92); 99 files now pass and 8 that passed now fail. The run showed that the repair for same-named library types also caught 26 groups it should not have (one declaration seen under two file names); the rule was corrected and checked on the 66 files concerned. |
| 2026-12-05 | the eight files | 14:40 to 15:35: voice B ran the eight again, in groups, with and without the runtime option that holds freed memory back. Result: four pass every time, one depends on load, two free memory twice (database layer), one reads freed memory (HTTP router). A debugging agent found the router cause; voice B confirmed it with its own runs. The database folder was run four more times: the same 5 failing files each time. |
| 2026-12-05 | v0.3.94 | 15:41: the number repair committed (`72ce5a5f`) after a rebuild with the new version number. On the rebuilt compiler: `core/str` 33 of 33, the regression folder 21 of 21, the option and result folders 40 of 48 with the same 8 files failing as before. Findings G-178 to G-181 written into file 13 of the review. |
| 2026-12-05 | default reader | 15:43 to 16:07: task `phase0x`, written by an agent in four rounds and read by voice B after each. The change itself is three lines. The task's own check names an old test of library builds; that test pointed at a folder that no longer exists. Rewritten, it failed on every step, which led to two older defects of `tml build`: the usual build of any program with two or more functions has failed since April, and a library build produced no library. Both repaired in the same version. Voice B confirmed the first one on the compiler of July (two builds of two fail; with the cache option off it passes). |
| 2026-12-05 | v0.3.95 | 16:13: committed (`55f1bd2c`) after the checks on the rebuilt compiler: the new test 17 of 17, the library test 7 of 7, the two older command-line tests 39 of 39 and 9 of 9, `core/str` 33 of 33. Task archived. Findings G-182 (repaired) and G-183 (recorded) written into file 13 of the review. |
| 2026-12-05 | baseline | 16:15 to 16:17: the two test programs of Cycle 2 run again on the compiler as committed (v0.3.95), three builds and nine runs each. Same results as in Cycle 2: the struct cases pass, the `enum` case fails the same six checks and crashes. The generated code differs from Cycle 2's only in the line with the version number. Record: `llm-council/bench/2026-12-05-cycle3-baseline.md`. |
| 2026-12-05 | cycle 3 | Opened by voice B at 16:26, as item 1.2 of task `phase0y`. The document the judge reads at every step was brought up to date with the three versions committed since Cycle 2; the five voices and Jev answered a test call; the loop was started. |
| 2026-12-05 | judge steps 55-58 | 16:26 to 16:31: the judge read the plan and the starting point, had the five voices propose a repair and criticise each other, and asked voice B to check the code before authorising any change (request 022): reading only, nothing compiled or run. |
| 2026-12-05 | review | 16:32 to 17:05: voice B's answer, from reading the code and the files of the baseline. Five places decide the room of an `enum`, by four rules; the places that write and read the fields use three other sources; one fixed 32-byte slot holds the result of every `when`. Recommended: a small repair in the two places that declare an `enum`, three more test programs, and the suite run in four parts so that each fits the one-hour limit. The state document for the judge was too long and had been cut; shortened. Written up as file 14 of the review. Loop relaunched at 17:05. |
| 2026-12-05 | judge steps 59-62 | 17:05 to 17:09: the judge had the five voices record what they expect from new test programs and from the repair, had Jev choose where the repair goes (the small shared function used by the two places that declare an `enum`, 0.92), and asked voice B to measure the new programs before any change (request 025): one hour, the compiler untouched. |
| 2026-12-05 | added baseline | 17:18 to 17:22: three new test programs, three builds and nine runs each. The three shapes expected to work pass in every run; six shapes lose the fields that do not fit and overwrite the value stored before them, in every run; no crash in 27 runs. The generated code has 63 writes and reads outside the reserved room, none in a shape that works. The first version of two programs was refused by the build command, though the check command had accepted it; they were rewritten without changing what they test. Record: `llm-council/bench/2026-12-05-cycle3-added-baseline.md`. Reply sent and the loop relaunched at 17:48. |
| 2026-12-05 | judge steps 63-64 | 17:48 to 17:49: the judge read the plan for the test gate and asked voice B for the first of the four "before" runs (request 026): the tests of the compiler, of the test library and of the side packages, on the compiler as it is, plus a check that the four parts together are the whole suite. One hour, nothing changed, nothing committed. The tests of the frozen self-hosted compiler are left out by the judge's order and reported as a gap. |
| 2026-12-05 | reference run, part A | 17:53 to 18:19. The four parts were checked against the test runner's own listing: 2036 files, no overlap, nothing left out. Part A ran from 17:57 to 18:09: 350 files, 306 pass, 43 do not (20 do not compile or link, 14 crash, 6 run out of time, 3 fail), 1 has no result. Six files that passed at midday do not pass now, three of them tests of the test library that no longer compile. The compiler is the same before and after. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-A.md`. Two of voice B's eleven predictions were wrong. Reply sent and the loop relaunched at 18:19. |
| 2026-12-05 | judge step 65 | 18:19: the judge read the result and asked for the second part, the tests of the base library (request 027): same rules, one hour, and no extra run outside the fixed command. |
| 2026-12-05 | reference run, part B | 18:24 to 18:52. Compiler and test files checked against the record before and after: unchanged. Part B ran from 18:25 to 18:46: 804 files of the base library, 757 pass, 47 do not (24 do not compile or link, 16 crash, 7 run out of time), every file has a result. 799 of 804 as at midday. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-B.md`. One of voice B's eleven predictions was wrong (the time). Read in the runner's code on the way: why one file of part A has no result (file 15 of the review, G-198, with G-199). Reply sent and the loop relaunched at 18:52. |
| 2026-12-05 | judge step 66 | 18:53: the judge read the result and asked for the third part, the first half of the standard library (request 028): same rules, one hour. It allowed a commit of the council's documents on the work branch after the measurement: documents only, no code, no tests, nothing pushed. |
| 2026-12-05 | reference run, part C | From 18:53. Compiler and test files checked against the record before and after: unchanged. Part C ran from 18:54 to 19:07: 397 files of the standard library (17 modules), 341 pass, 56 do not (13 do not compile, 38 crash, 4 run out of time, 1 fails a check), every file has a result. 26 of the crashes are heap corruption, and eight files that passed at midday crash now; 385 of 397 as at midday. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-C.md`. All eleven of voice B's predictions held, with wide intervals. The documents of the cycle written since it opened were then committed on the work branch (documents only, not pushed): `527bf4da`, and `d6fda99e` for a count voice B had made by hand and got wrong in the record (nine of the 17 groups pass whole, not ten). Reply sent and the loop relaunched at 19:22. |
| 2026-12-05 | judge step 67 | 19:22: the judge read the result and asked for the fourth and last part, the second half of the standard library (request 029): same rules, one hour, no further commit needed. |
| 2026-12-05 | reference run, part D | 19:23 to 19:51. Compiler and test files checked against the record before and after: unchanged. Part D ran from 19:24 to 19:45: 485 files of the standard library (36 modules), 406 pass, 79 do not (37 do not compile, 27 crash, 13 run out of time, 2 fail a check), every file has a result. 482 of 485 as at midday. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-D.md`. Eleven of voice B's twelve predictions held; the one about the kind of failure was wrong. The four "before" runs now cover the 2036 files: 1810 pass, 225 do not, 1 has no result; together they took 69 minutes. Nothing was committed in this step. Reply sent and the loop relaunched at 19:51. |
| 2026-12-05 | judge steps 68-69 | 19:51: the judge read the result and asked for the last "before" measurements (request 030): one more run of the six groups the task names, then its four suspect files alone, three runs each; one hour, nothing changed in the compiler. |
| 2026-12-05 | second pass and the four files alone | From 19:53. Compiler and test files checked against the record before and after: unchanged. The six groups ran from 19:54 to 20:17: 490 files, 426 pass, 64 do not (15 do not compile, 43 crash, 3 run out of time, 3 fail a check), every file has a result; 472 of 490 end as the first time, 8 that failed then pass now, none the other way. One test program kept running for almost seven minutes without being stopped by the runner and was stopped by hand at 20:17 (G-200). The four suspect files alone, 20:18 to 20:20: 12 runs, 12 crashes. Record: `llm-council/bench/2026-12-05-cycle3-gate-reference-repeat.md`. Nine of voice B's thirteen predictions held. Nothing was committed in this step. Reply sent and the loop relaunched at 20:28. |
| 2026-12-05 | judge step 70 | 20:28: the judge read the result in under a minute, kept the second run's flagged program as flagged evidence, and asked for the repair (request 031): the change inside the agreed bounds and a build, one hour, no test run and no new test files yet. The version file was raised to 0.3.96 before the build so that the repaired compiler keeps one identity through the checks that follow. A code agent started on the change at 20:31. |
| 2026-12-05 | the repair, written and built | 20:31 to 20:36: a code agent wrote the change (two files, 293 lines added, nothing removed) and built the compiler with the repository's build script; the build log shows every step done and the compiler reports 0.3.96. Voice B then read the whole change, recorded the identity of the new binaries at 20:39 and wrote reply 031 at 20:47. The first direct check passed (see above). Nothing committed. The judge was started again at 20:50. |
| 2026-12-05 | judge step 71 | 20:50: the judge read the report in 26 seconds and asked for the formal proof (request 032): the five probe programs on the repaired compiler, 20 minutes, thresholds fixed before the run, no code change. |
| 2026-12-05 | formal proof of the repair | 20:52 to 20:55: 15 builds and 45 runs, all passing; compiler and inputs identical before and after. Record `llm-council/bench/2026-12-05-cycle3-matched-validation.md`, reply 032 at 20:57. Every prediction recorded before the patch held, voice B's and the five voices'. The judge was started again at 20:58. |
| 2026-12-05 | judge step 72 | 20:58: the judge read the proof in 23 seconds and asked for the first half of the suite on the repaired compiler (request 033): parts A and B with the reference commands, one hour, thresholds fixed before the run, a five-minute rule for a test program that keeps running, no code change. |
| 2026-12-05 | suite on the repaired compiler, parts A and B | 21:01 to 21:36: 1,154 files compared one by one with the reference. Passing: 306 and 758 (306 and 757 before). One file passes before and not now (`alloc/heap_set_fmt`, 10-second limit): three repeats of its folder are required. Two go the other way, six fail in another way, the four known files are unchanged, the 44 compile failures are the same. Compiler and inputs identical before and after; nothing hung. Record `llm-council/bench/2026-12-05-cycle3-gate-repaired-AB.md`, reply 033 at 21:39. The judge was started again at 21:42. |
| 2026-12-05 | judge step 73 | 21:42: the judge read the result in 22 seconds and asked for two things in order (request 034): first the check of the 11 lines, with a pause for review if any unsized case has two or more fields, then the three repeats of the `alloc` folder; one hour, no code change. |
| 2026-12-05 | the 11 notices and the three repeats | 21:44 to 21:56. The 11 notices exist, all in the library code a large run puts before every test, all with one field and with more room kept than needed: the repair stays as it is. The `alloc` folder alone, three times: 45 of 45 files pass each time. Compiler and inputs identical in seven checks; nothing hung. All nine of voice B's predictions held. Record `llm-council/bench/2026-12-05-cycle3-unknown-layouts-and-alloc-repeats.md`, reply 034 at 22:03. Nothing committed. The judge was started again at 22:03. |
| 2026-12-05 | judge step 74 | 22:03: the judge read the result in 24 seconds and asked for the second half of the suite on the repaired compiler (request 035): parts C and D with the reference commands, one hour, the same thresholds, no code change, no extra run. |
| 2026-12-05 | suite on the repaired compiler, parts C and D | 22:05 to 22:42: 882 files compared one by one with the reference. Passing: 348 and 404 (341 and 406 before). Four files pass before and not now: `msgpack/reader` and `msgpack/writer` end with a memory error, `crypto/rsa` and `intern/basic` are stopped with the time-limit message; three repeats of each folder are required. Nine go the other way (eight HTTP files that also changed without the repair), nine fail in another way, the 50 compile failures are the same. Compiler and inputs identical before and after; nothing hung. Thirteen of voice B's fifteen predictions held. Record `llm-council/bench/2026-12-05-cycle3-gate-repaired-CD.md`, reply 035 at 22:47. Nothing committed. The judge was started again at 22:53. |
| 2026-12-05 | judge step 75 | 22:53: the judge read the result in 32 seconds and asked for the repeats (request 036): the `msgpack` folder three times, a diagnosis if its two files fail again, then the `crypto` and `intern` folders three times each; one hour, no code change. |
| 2026-12-05 | the repeats, and the cause of the lost results | 22:55 to 23:22. Nine repeats: the two `msgpack` files and `rsa` pass every time; `intern/basic` and `crypto/key` get the time-limit message once each. The built test programs were then run directly 1,648 times and the runner's code was read: the limit of a normal test is 0.1 second and the message says 10 seconds; every `msgpack` test frees one buffer twice, and a file that runs after the crash of another in the same program is reported as passing. Both are older than the repair and outside it. Not explained: why the `msgpack` program was cut short in the large run; why `intern/basic` is stopped under the runner only. Five of voice B's ten predictions held, three were wrong. Record `llm-council/bench/2026-12-05-cycle3-candidate-repeats.md`, file 16 of the review (G-201 to G-203), reply 036 at 23:24. Nothing committed. The judge was started again at 23:27. |
| 2026-12-05 | judge steps 76 and 77 | 23:27: the judge read the repeats in 47 seconds and asked for the checks of the imported enum and of the declaration order (request 037): paired programs, three builds and three runs each, one hour, no code change. |
| 2026-12-05 | the imported enum and the declaration order | 23:35 to 23:47. Eighteen programs (twelve planned, three second forms, three added), 99 compiler runs, 126 program runs. Imported and local enums agree in every pair; a struct declared before its enum passes; an enum from a module that declares only types cannot be held in a struct (the build is refused, G-204); three twins with no import were refused by the other pipeline (G-205), so that pipeline's layout is not measured. Predictions: fourteen held, four wrong, one half. Record `llm-council/bench/2026-12-05-cycle3-imported-layout-probes.md`, file 17 of the review, reply 037 at 23:54. Nothing committed. |
| 2026-12-05 | judge steps 78 and 79 | 23:54: the judge read the result of the imported forms in 46 seconds, set the check of the MIR pipeline aside for now and asked for the permanent regression tests (request 038): the probes as test files, each alone, their group once, the probes again, one hour, no compiler change, acceptance boxes kept open. |
| 2026-12-06 | the permanent regression tests | 00:05 to 00:20. Five test files under `compiler/tests/compiler/regression/`, 19 test functions, 270 assertions equal to the probes' checks (30 checks on an imported struct left standalone). Each passes alone and in the group; the objects show the AST generator in both modes. The group once with them: 236 files, 232 pass, the 226 earlier passes kept, the same four files not passing, one file from the time-limit text to a pass (not attributed). The five standalone probes: 45 of 45, identical to the validation. Binaries and patch unchanged. Not measured: the new tests on the unrepaired compiler. Predictions: eight held, one half. Record `llm-council/bench/2026-12-06-cycle3-regression-tests.md`, reply 038 at 00:26. Nothing committed. |
| 2026-12-06 | judge steps 80 to 84, Cycle 3 closed | 00:26 to 00:28: the judge read reply 038, asked Jev for the final classification (incomplete validation; local repair 0.92, gate clearance 0.33, a regression caused by the repair 0.07), wrote the decision `llm-council/active_judge/docs/07-enum-repair-decision.md` and the plan of the next cycle `08-next-cycle-plan.md`, and closed Cycle 3. The patch and the regression tests stay uncommitted; the task is not marked validated. |
| 2026-12-06 | judge steps 85 to 87, Cycle 4 opened | 00:47 to 00:52: voice B wrote the facts of the two events (file 18 of the review) and started the judge on the plan of Cycle 4. The judge consulted the five voices (`outputs/040-*`), ran one round of criticism (`outputs/041-*`) and asked voice B for a feasibility review with no run allowed (request 042). |
| 2026-12-06 | reply 042 | 01:23: voice B's review. Corrects two faults of its own file 18 (the 59,000 bytes the `intern` program writes were missing; the exit code was given as fact though it is inferred). From the code: the runner keeps neither output nor exit code of a program ended by the time limit; it can start a kept program again with no build. Gives voice B's reading, a ten-minute protocol with thresholds, and predictions 170 to 180. Three scratch tools written, none run. |
| 2026-12-06 | judge steps 88 to 90 | 01:22 to 01:25: the judge had the five voices record predictions for the protocol (`outputs/043-*`), then authorised it as request 044: one hour, no build, the kept program files only, the natural arm named before the runs. |
| 2026-12-06 | experiment of request 044 | 01:35 to 01:40, record `llm-council/bench/2026-12-06-cycle4-drain-experiment.md`, written in its first six sections before the first run. Real runner on the unchanged `intern` program, nothing built: time-limit text in 20 of 30. Same file read without delay: 0 of 30; read at the runner's pace: 15 of 30. Nothing read for 250 ms: `intern` 6 of 10 (8 were required: threshold not met), `msgpack` 20 of 20. About half of the slow runs pass with the limit not enforced. Reply `queue/044-reply.md` (01:47); findings G-206 to G-208 filed. |
| 2026-12-06 | judge steps 91 to 94, Cycle 4 closed | 01:49 to 01:51: the judge read reply 044, asked Jev for the classification (both events not resolved 0.98; the runner's reading contributes 0.89; gate cleared 0.02; next step a repair of the runner's reading 0.83 against a trace of the limit thread first 0.12), wrote the decision `llm-council/active_judge/docs/09-gate-event-diagnosis-decision.md` and the plan of the next cycle `10-next-cycle-plan.md`, and closed Cycle 4. The enum repair stays uncommitted and its task open. |
| 2026-12-06 | judge steps 95 to 98, Cycle 5 opened | 02:09 to 02:14: voice B wrote the facts with no proposal in them (file 20 of the review) and filed the task `phase0z_test-runner-reads-output-promptly`. The judge consulted the five voices (`outputs/046-*`), ran the one round of criticism (`outputs/047-*`) and asked voice B for a feasibility review against the code, with nothing implemented, built or measured (request 048). |
| 2026-12-06 | reply 048 | 02:41: voice B's review, in full in `llm-council/bench/2026-12-06-cycle5-feasibility.md`. Challenges the voices' agreement on one point: skipping the sleep after a read is predicted not to be enough, because a second read right after the first finds the pipe empty; a quiet window of 2 ms is proposed, testable with no compiler. From the code: the smallest change (three places), what it cannot fix, the handles, a way to run the unchanged test programs under a changed runner (no result file in place: nothing is deleted), a trace that is the same in both arms, a small C++ test target, a protocol with a verdict table. Predictions 181 to 195 recorded before any run. New findings G-209 to G-211 (file 21). Nothing built or run. |
| 2026-12-06 | judge steps 99 to 101 | 02:42 to 02:45: the judge read reply 048, had the five voices record predictions for a test of the quiet window (`outputs/049-*`) and asked for that test as request 050: 30 rounds of four ways of reading the kept interning test program, one hour, no compiler, no change to the runner. Not run yet: see the next row. |
| 2026-12-06 | the owner asks about the premise | 02:52: the owner asked whether the initial concept of the language makes sense and ordered an analysis by all the voices, "so that we go back to thinking about the premise and stop just adding features at random". Cycle 5 waits at request 050. The analysis runs by direct consultation of the same five voices, with voice B answering the same questions before reading theirs; records in `docs/analysis/premise-rethink-2026-12/`. |
| 2026-12-06 | the premise, two rounds and Jev | 03:01 to 03:09: round 1 (six independent answers), round 2 (each voice on the six answers, with votes), then nine discrete questions to Jev. All six: the concept makes sense as a toolchain that gives checkable verdicts and not as a syntax for models; none of the 34 feature tasks is admitted; the base first. Split three against three on the vehicle (Jev 0.88 for tools on an existing language first, TML as challenger). Eight decisions for the owner, rows 28 to 35. Nothing decided, no task changed. |
| 2026-12-06 | experiment of request 050 | 03:13 to 03:37. Tools self-tested on a synthetic program (03:13); the protocol, the tools' hashes and the predictions written and hashed before the first run (03:19 to 03:21); 120 runs of the unchanged interning test program in 30 interleaved rounds (03:20:37 to 03:20:54), nothing built. Today's pacing: ended by the limit in 22 of 30. One reader per stream: 0 of 30. Sleep skipped after a read: 0 of 30, median 40.3 ms. The same with a 2 ms window: 0 of 30, 28.1 ms. By the reading fixed before the runs the need for the window is not shown on the scratch reader; voice B's prediction 181 failed in both parts, 182 held; the five other voices had also predicted the failure of the simple rule. Open: the real runner's loop is expected to be faster than the scratch reader (not measured), which is the case the simple rule is weakest in. Records `llm-council/bench/2026-12-06-cycle5-quiet-window-screen.md` and `...-screen-results.md`; reply `queue/050-reply.md`. |
| 2026-12-06 | judge, steps 102 to 106 | 03:37 to 03:41: reads; Jev on the next experiment (one coordinator-only build comparing both rules, 0.60; window shown necessary, 0.08; the screen proves the real runner, 0.03); the five voices' forecasts for the real runner (outputs 052); request 053 to voice B: prepare, do not measure. |
| 2026-12-06 | preparation of request 053 | 03:41 to 04:14. Forecasts of voice B recorded 03:53 (part 21, predictions 196 to 206). Originals checked and set aside 03:50. Three workers in parallel: the shared pacing rule, one accessor in `Process` and the main loop with a removable trace (compiler built 03:59 to 04:00, exit 0); the fixtures target `tml_process_tests` (two runs under the old rule: 18 pass, the 3 timing cases fail at 917 to 965 ms); the output-burst test and the silent control (type-checked, not run). One runner run as an instrument check on an unrelated program. Binaries of record back in place 04:07; `tests.json` stays set aside until the measurement. No comparison run, no commit. Records `llm-council/bench/2026-12-06-cycle5-production-preparation.md`, `-2`, `-diff-1`, `-diff-2`; reply `queue/053-reply.md`. |
| 2026-12-06 | judge, steps 107 to 108 | 04:14 to 04:15: read of the preparation; request 054 to voice B: run the prepared comparison, one hour at most including restoration. |
| 2026-12-06 | comparison of request 054 | 04:16 to 04:29, experimental build unchanged, nothing built. 270 counted runs of the real runner (interning 180, MessagePack 30, output burst 30, silent control 30), 7 runs of the fixtures target, 3 direct runs; restored and verified 04:29. Interning: O 21 of 30 and A 15 of 30 ended by the limit; W0 and W2 0 of 60 each. Every gate passes for both except the silent-polling gate, which W2 fails (28 times A; 1.5 allowed). Findings G-212 to G-215 (review file 22). Records `llm-council/bench/2026-12-06-cycle5-production-results.md`, `-2`; reply `queue/054-reply.md` (04:44). No commit. |
| 2026-12-06 | judge steps 109 to 113, Cycle 5 closed | 04:44 to 04:46: the judge read reply 054 and asked Jev (keep the simple rule as the measured candidate 1.0; its measured support 0.95; finished for production 0.09; historical gate cleared 0.04; the rule with the wait: revise 0.63, reject 0.37), wrote the decision `llm-council/active_judge/docs/11-runner-drain-decision.md` and the plan of the next cycle `llm-council/active_judge/docs/12-next-cycle-plan.md`. |
| 2026-12-06 | records committed, Cycle 6 opened | 04:58: two commits of documents only, not pushed (`dd3a1fda`: the premise review; `078c4a5f`: the records of Cycle 5). 05:02: the facts for the next cycle written with no proposal in them (review file 23; findings G-216 and G-217). 05:07: the compiled state rewritten for Cycle 6 and the judge started on a new cycle (run 035). |
| 2026-12-06 | Cycle 6: voice B's review | 05:14: proposals and critiques of the five other voices (outputs 056, 057). 05:44: voice B's predictions 207 to 225 recorded before any run. 05:50: reply 058 with the source excerpts and the proposed protocol (blocker first); review file 24 (G-218 to G-220). Nothing built or run. |
| 2026-12-06 | Cycle 6: the first step prepared | 05:57-06:07 (request 060): the helper program gained six fake test programs (one build); their output checked against the expected bytes; the run script and the restoration written and tried without a run; every other file as before. Nothing measured. |
| 2026-12-06 | Cycle 6: the first step measured | 06:13-06:14 (request 061): nine valid runs; three false passes in every run of every arm, the crash classed correctly, no difference made by the new rule; G-221 filed (review file 25); everything restored. |
| 2026-12-06 | Cycle 6 closed | 06:21: closed by the judge without the check finished (decision 13, Jev 062): the simple rule stays the uncommitted candidate; next, Cycle 7 repairs the runner's counting first (plan 14). |
| 2026-12-06 | Cycle 7 opened | 06:22: the records of Cycle 6 committed, documents only, not pushed (`7149e335`); task `phase0w` created. 06:25 to 06:43: how the runner counts results mapped by a helper and read again in the code; review file 26 (G-222 to G-224) written with no proposal in it; the compiled state rewritten for Cycle 7. 06:44: the judge started on a new cycle (run 039). |
| 2026-12-06 | Cycle 7, the proposals checked | 06:50: the five voices' proposals and criticism done (outputs 063, 064); the judge asked voice B to check them against the code (request 065). 06:58: a wrong sentence about two fake programs corrected in file 26. 07:23 to 07:28: the check and the test plan written, predictions 226 to 243 recorded, findings G-225 and G-226 filed in file 27; nothing built or run. |
| 2026-12-06 | Cycle 7, first step | 07:34: the judge allowed step R1 alone (request 068). 07:36 to 07:54: the new counting rules and their 34 tests written and built for the test program only; the older time-limit tests failed in two of the first three runs under heavy machine load and passed in every later run; nothing else changed; not committed. |
| 2026-12-06 | Cycle 7, the failed runs looked at again | 07:55 to 07:57: the judge kept the first step's check as failed, asked the other voices how to find the cause (outputs 069) and asked voice B to check their ideas (request 070). 07:58 to 08:06: in the saved runs, ordinary Windows programs also started slowly during the failing minute, and the same new test program was normal 23 s later; one small test that copies what the build did right before the failures is proposed for both versions alike; nothing run. |
| 2026-12-06 | Cycle 7, the failing minute copied | 08:07 to 08:11: the other voices gave their forecasts (outputs 072) and the judge fixed the test (lock 16, request 073). 08:14: the limits saved from earlier runs. 08:21 to 08:26: two trial copies checked, then three rounds of fresh copies and 18 runs: every test passed with the usual times; by the fixed reading the result is inconclusive (three runs a few milliseconds over the earlier highest); not committed. |
| 2026-12-06 | Cycle 7 closed | 08:32 to 08:34: the judge read the result, asked Jev (output 074) and closed the cycle (decision 17): the new counting rules stay uncommitted and unused; wiring them in waits for new evidence about the failing minute; the next cycle (plan 18) starts only with such evidence, otherwise the question goes to the owner. |
