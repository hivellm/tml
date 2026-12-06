# General review — December 2026

**Requested by the owner on 2026-12-05.** Scope: why the tests are slow and
whether a VM, interpreter or JIT "hybrid" is the answer; and what to watch for
regarding the project's premise and the way earlier AI models built it.

State reviewed: branch `fix/era0-stabilization` at `95994ff3`, v0.3.90, last
commit 2026-07-23, with the uncommitted `phase0f` work in the tree. Files 09
and 10 describe a later state: v0.3.92, the tree at `92affeeb`. File 13
describes v0.3.93 (`a026a6c2`) and the work towards v0.3.94. File 14 reads the
sources of v0.3.95 (`55f1bd2c`).

## How to read this folder

Findings are numbered `G-NNN` across all files. Each has evidence, impact and a
confidence level. Evidence is labelled: MEASURED (run or counted on this date),
CODE (read in source), GIT, DOC (a repository document says so; not
re-verified) and INFERRED (a conclusion).

| File | Question | Findings |
|---|---|---|
| [01-where-test-time-goes.md](01-where-test-time-goes.md) | Is the linker what makes tests slow? | G-001 to G-011 |
| [02-execution-paths-and-linker-free-options.md](02-execution-paths-and-linker-free-options.md) | What would running tests without the linker take, and what are the alternatives? | G-020 to G-031 |
| [03-premise-then-and-now.md](03-premise-then-and-now.md) | What did the project set out to be, and what is it now? | G-040 to G-046 |
| [04-how-earlier-models-built-it.md](04-how-earlier-models-built-it.md) | Which habits of the earlier AI-driven work should not be repeated? | G-060 to G-075 |
| [05-workspace-discovery-regression.md](05-workspace-discovery-regression.md) | Why does every test file re-read the whole library, and why do large runs fail? | G-080 to G-087 |
| [06-cpp-unit-tests-do-not-build.md](06-cpp-unit-tests-do-not-build.md) | Do the compiler's own C++ unit tests still build and run? | G-100 to G-102 |
| [07-active-generator-and-layout-authority.md](07-active-generator-and-layout-authority.md) | Which code generator is in use, who decides struct layout, and what exists of the features the premise refers to? | G-110 to G-115 |
| [08-stable-core-compiled-once.md](08-stable-core-compiled-once.md) | The owner's purpose behind the VM idea: a stable core that is not recompiled all the time. What exists towards it, what stands in the way, and in which order to build it after the repairs? | G-120 to G-125 |
| [09-full-run-baseline-2026-12-05.md](09-full-run-baseline-2026-12-05.md) | What does the whole test suite look like on v0.3.92, which files do not pass and with which signature, and what can one run tell? | G-130 to G-142 |
| [10-full-run-file-list-2026-12-05.md](10-full-run-file-list-2026-12-05.md) | The 374 files that did not pass in that run, one by one, grouped by signature. | list for file 09 |
| [11-layout-experiment-2026-12-05.md](11-layout-experiment-2026-12-05.md) | Does the duplicated layout logic of file 07 produce a wrong program today? | G-150 to G-154 |
| [12-layout-experiment-probes-2026-12-05.md](12-layout-experiment-probes-2026-12-05.md) | The probe programs of that experiment, the commands, the hashes and the outputs. | list for file 11 |
| [13-found-during-the-repairs-2026-12-05.md](13-found-during-the-repairs-2026-12-05.md) | What else did the four repairs of the follow-up branch turn up, and what is the state of each item? | G-160 to G-183 |
| [14-enum-layout-sites-2026-12-05.md](14-enum-layout-sites-2026-12-05.md) | Before the enum defect of file 11 is repaired: which places decide the size of an enum and where its fields are, what else depends on that size, and can the suite be run in parts as a gate? A reading; nothing was run. | G-190 to G-197 |
| [15-found-in-the-gate-reference-runs-2026-12-05.md](15-found-in-the-gate-reference-runs-2026-12-05.md) | The suite was run in parts on the unrepaired compiler, to be compared with the same runs after the enum repair. What did those runs turn up that is not about the enum defect? | G-198 to G-200 |
| [16-found-in-the-gate-repeats-2026-12-05.md](16-found-in-the-gate-repeats-2026-12-05.md) | After the enum repair five files that passed before did not pass, and their folders were repeated. What do those files show that is not about the enum defect? | G-201 to G-203 |
| [17-found-in-the-imported-layout-probes-2026-12-05.md](17-found-in-the-imported-layout-probes-2026-12-05.md) | The enum repair was checked on enums imported from another file and on a struct declared before its enum. What did those probes turn up that the repair does not cover? | G-204, G-205 |
| [18-the-two-open-gate-events-2026-12-06.md](18-the-two-open-gate-events-2026-12-06.md) | The enum repair was not accepted because two outcomes of the test gate have no explanation: a test ended by the time limit under the runner only, and a test program ended during its first file. What is known about the two, and what was never measured? Facts only, written before the diagnosis. | none (facts for Cycle 4 of the council) |
| [19-found-in-the-drain-experiment-2026-12-06.md](19-found-in-the-drain-experiment-2026-12-06.md) | The two outcomes of file 18 were put to a bounded experiment: the kept test programs read the way the runner reads them, and the real runner started again on one of them with nothing built. What did it turn up about the runner and about the time limit of a test? | G-206 to G-208 |
| [20-how-the-runner-reads-a-test-program-2026-12-06.md](20-how-the-runner-reads-a-test-program-2026-12-06.md) | The council's next code work is the way the runner reads the output of a test program. What does the runner do today, what was measured about it, and what does a rebuilt runner do to the test programs a comparison needs unchanged? Facts only, written before the proposals. | none new (the cause of G-200, read in the code; facts for Cycle 5 of the council) |
| [21-found-while-reviewing-the-runner-change-2026-12-06.md](21-found-while-reviewing-the-runner-change-2026-12-06.md) | Before the runner's reading of a test program's output is changed, the code around it was read against the proposals of the council's voices. What did that reading turn up that is not the delay itself? | G-209 to G-211 |
| [22-found-in-the-runner-comparison-2026-12-06.md](22-found-in-the-runner-comparison-2026-12-06.md) | The two candidate ways of reading a test program's output were compared in the real runner. What did those runs turn up besides the result of the comparison? | G-212 to G-215 |
| [23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md](23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md) | The council's next cycle checks the retained way of reading a test program's output with a clean test and with several programs alive at once. What is known about the warnings of the burst test, about what a test program can write with content known in advance, about how the runner runs several programs at once, and about what it does with an exit status? Facts only, written before the proposals. | G-216, G-217 |
| [24-found-while-planning-the-concurrent-check-2026-12-06.md](24-found-while-planning-the-concurrent-check-2026-12-06.md) | Before the retained way of reading a test program's output is checked with several programs alive at once, the runner's code was read against the voices' proposals. What did that reading turn up besides the plan? | G-218 to G-220 |
| [25-found-in-the-blocker-measurement-2026-12-06.md](25-found-in-the-blocker-measurement-2026-12-06.md) | Six fake test programs, each ending in a known way, were started by the real runner nine times. What did the runner report, and what else did the runs show? | G-217 and G-220 measured; G-221 |
| [26-how-the-runner-decides-pass-or-fail-2026-12-06.md](26-how-the-runner-decides-pass-or-fail-2026-12-06.md) | When a test program ends, how does `tml test` turn its result lines and exit status into each file's result, the summary, the reports, the result cache and its own exit status? | G-222 to G-224 |
| [27-found-while-planning-the-runner-repair-2026-12-06.md](27-found-while-planning-the-runner-repair-2026-12-06.md) | While checking whether the planned repair of the test runner can be built, what else did the reading show? | G-225, G-226 |

The LLM council that weighs these facts is in `llm-council/` (method in
`llm-council/README.md`; its documents in `llm-council/active_judge/docs/`).
Its first cycle closed on 2026-12-05: the decision on tests, the
recommendations waiting for the owner and the plan for the next cycle are
summarised in `llm-council/STATUS.md`.

## Summary of the facts

**Tests.**
- A change made on 2026-07-20 stops the compiler from reading the project's own
  `tml.toml`, silently. Since then it re-reads the whole library dozens of
  times per test file, and runs of 32 files or more fail (2 of 33 tests pass
  in `core/str`). Confirmed by experiment on 2026-12-05: moving five comment
  lines in that file, with no rebuild, makes cold test runs 28 to 45% faster
  (a tiny test from 12.6 s to 8.0 s, a 23-file suite from 108 s to 59 s) and
  brings `core/str` back to 33 of 33. The file was put back afterwards (G-080
  to G-083, and the E1 section of file 05).
- The part of the compiler that reads `tml.toml` was repaired the same day, in
  the working tree and not committed. With `tml.toml` untouched, `core/str`
  passes 33 of 33 again and library code is kept in memory again. Fifteen new
  unit tests cover it; 13 of them fail with the old reader. A manifest that
  cannot be read is still silent (file 05, "The repair").
- A review of that repair the same night found nothing that prevents keeping
  it: on 86 sample manifests the repaired reader accepts everything the old
  one accepted, with the same result, plus 32 it wrongly refused. Nothing runs
  the 15 new tests automatically, and the reader accepts a line with an empty
  key (file 05, "Review of the repair", and G-087).
- The compiler's own C++ unit tests (86 files) do not build: the test program
  cannot be configured with the default toolchain since March 2026, several
  files no longer compile, and the pre-push hook skips them while reporting
  success (G-100 to G-102).
- The batch mode for large runs, once it works again, is slower than not using
  it on a 33-file suite: 81 s against 53 s. It switches itself on from 32 files
  (G-085).
- `tml test` ignores options it does not know; `tml test --help` starts the
  full run, and the one full run started that way crashed after 56 seconds
  (G-086).
- Every figure in file 01 was measured before the experiment, in the degraded
  state: those times are 1.4 to 1.8 times what the same runs take with the
  manifest readable. Compiling up to the end of IR generation is still the
  largest part afterwards (4.8 of the 8.0 seconds of a tiny test), and 98% of
  the IR produced for that file is library code produced again for each file.
- Editing one assertion in a test costs the full cold price of that file
  (G-010).
- The linker is not the problem. One link takes 0.10-0.42 s; LLVM takes
  0.09-0.21 s per file; running the tests takes 0.014 s (G-001, G-002).
- 70-95% of a cold run is the compiler generating LLVM IR text, and it
  regenerates library code for every test file: 8 of the 10.7 seconds for a
  tiny test, 104 of the 107 seconds for a 23-file suite (G-003).
- Every call pays about 2.3 s before doing any work, 1.45 s of it hashing an
  unchanged 71 MB DLL (G-004).
- Reruns with nothing changed are already fast (2-3.5 s). The pain is the cold
  run, which follows every change to the compiler (G-005).
- The compiler used for tests is the unoptimised build; July measured the
  optimised one at about twice the speed (G-007).
- A JIT engine already exists in the tree, switched off. It would remove the
  part that costs tenths of a second (G-024, G-008).
- A VM or interpreter would skip IR generation, but as a second implementation
  of the language, and it cannot test the code generator while the code
  generator is what is being repaired (G-005, G-027, G-028).
- After the report the owner said what the VM idea was for: a core (`core`,
  `std`, the other standard libraries, the C and C++ code behind FFI) that is
  compiled once and not again at every run. That goal is aimed at the measured
  cost and does not need a VM: the cheapest form is a native library artifact
  kept on disk. Signatures, the C runtime, parsed sources and generator state
  are already shared; compiled library code is not. The work is in the
  boundary: generic code, linkage, layout, and knowing when the core is out of
  date. Recorded for after the repairs, with an order of work (file 08, G-120
  to G-125).

**The whole suite, measured on v0.3.92 (files 09 and 10).**
- One full run took 75 minutes: 2086 test files, 1711 pass, 374 do not
  (G-130).
- 95 of the 374 are outside the product: 68 in `compiler-tml`, taken out of
  the workspace in July and still scanned, the rest in side packages and one
  tool. In the compiler's own tests and the `core`, `std` and `test`
  libraries, 279 of 1985 files do not pass: 126 do not compile, 153 compile
  and then crash, time out or fail an assertion (G-131, G-132).
- The largest single family among the files that do not compile is the
  integer-literal width defect of v0.3.90: 37 files (G-133).
- Two thirds of the run-time failures are crashes, most of them memory
  errors, concentrated in a dozen suite groups (G-134).
- Run-time results are not stable. The same 33-file suite, on the same
  binary and sources, gave 10, 12, 7 and 7 failing files in four runs
  (G-136).
- The list of known failures kept in the repository covers 24 of the 374
  files, and nothing reads it (G-135).
- `tml build` and `tml run` use by default a parser the tests never use,
  through an executable of the frozen `compiler-tml` that nothing rebuilds.
  On this machine it fails on an import written without braces (G-138).
  Since v0.3.95 the two commands use the compiler's own parser.
- The build script reports success while its last step fails (G-141).

**Layout, tested on 2026-12-05 (files 11 and 12).**
- An ordinary struct, a local `@packed` struct and an imported `@packed`
  struct have the declared size and offsets, and every read and write lands
  where it should, in every run (G-150).
- An enum variant with the fields `(I32, I64, I32)` is given 16 bytes and
  accessed as 24. Its third field is stored outside the value: it never reads
  back, a neighbouring value is overwritten, and the test program ends with a
  segmentation fault in every run (G-151, G-152). Reported, not repaired.
- Other paths size the same enum by other rules; what that does was not run
  (G-153).
- Read before the repair, nothing run (file 14): five places in the compiler
  can decide the size of an enum, by four rules, and the first to run
  decides. Three of them hold the rule that gave the measured defect, and
  one writes an enum with no room for its data at all (G-190). The places
  that write and read the fields take the layout from three other sources
  (G-192). The result of every `when` is kept in 32 bytes whatever its
  type (G-193). Six predictions drawn from this reading wait for a run
  (H6 to H11).
- The full suite can be run in four parts that build the same test
  programs as one run, each within half an hour by estimate (G-197).

**Found during the repairs of 2026-12-05 (file 13).**
- `tml build` produced a program only when started from the repository root.
  Repaired in v0.3.93 (G-161).
- `tml build` and `tml run` lose the entry point of a one-line program in
  about one build in five, and never with the compiler's own parser (G-160).
  Same origin as G-138. Out of the default path since v0.3.95.
- `alloc` reserves items or bytes depending on the width of its argument.
  Since v0.3.90 a bare number means bytes, and 30 calls in tests reserved a
  quarter of what they then used (G-165).
- Fifteen slice test files counted elements where the compiler has counted
  bytes since April; 14 of them were failing (G-166).
- Library structs with the same name collide in the code generator: a test
  file gets the layout of one module's struct and the methods of the
  other's. 29 names are declared by two or more library files; four pairs
  showed in the full run and get a narrow repair in v0.3.94 (G-169).
- A value kept in a local `Maybe` is not dropped: its destructor does not
  run, and a list kept that way leaks its buffer (G-177).
- A function called by a name that several modules declare is chosen by the
  order of a hash table, not by the file's import. 80 library function names
  are exposed. Not repaired (G-179).
- A function declared twice in one file gives a warning and then an LLVM
  error, not a diagnostic with the two lines (G-178).
- The route table of the HTTP library keeps the address of strings that the
  compiler frees when the inserting function returns. A lookup reads freed
  memory; the tests of the router pass or fail with the state of the heap.
  Older than the repairs, not repaired (G-180).
- Two test files of the database layer free a block twice. They pass or
  crash depending on which other files share their test program: one of them
  passes 4 of 4 in the whole folder and 0 of 3 when the two run as a pair.
  Not traced (G-181).
- From April 2026 to v0.3.94, `tml build` with its default options failed
  for every program with two or more functions: the build splits such a
  program into parts, and each part used a metadata entry that only the
  unsplit form defined. `tml run`, `--no-cache` and one-function programs
  were not affected, and no test builds through `tml build`. Repaired in
  v0.3.95 (G-182).
- `tml build --lib-type=lib` was linked as an executable and `--emit-header`
  wrote nothing. The shell test of both pointed at a folder the repository
  no longer has. Repaired in v0.3.95 (G-162).
- `--stage=<name>:tml` is accepted and ignored for four of the six stage
  names (G-183).

**Found in the "before" runs of the test gate (file 15).**
- The test runner can lose the result of a test file and say nothing. A test
  that prints text without ending the line makes its own result line
  unreadable; the runner skips the line, counts the file as neither passed
  nor failed, shows it only as a dimmed "Skipped: 1", and ends with exit
  code 0. One file of the test library is lost this way in every run
  (G-198). Not repaired.
- Three tests of the test library itself do not compile on v0.3.95: a
  checking function they call is missing from the generated program. They
  passed a few hours earlier on older sources. Cause not traced (G-199).

**Found while repeating the files that stopped passing after the repair (file 16).**
- The time limit that ends a normal test is a tenth of a second, and the
  runner reports it as ten seconds. Tests that take about that long pass or
  fail by chance, more often under load: one test program was ended in 52 of
  60 runs with four copies running at once (G-201). Not repaired.
- A test file that runs after a crash in the same test program can be
  reported as passing although it fails on its own: two files of the
  MessagePack tests do (G-202). Not repaired.
- Every MessagePack test frees the same buffer twice: a method hands out a
  second owner of the writer's buffer (G-203). Not repaired.

**Found while probing the imported enum and the declaration order (file 17).**
- An enum imported from a module that declares only types cannot be held in
  a struct: the compiler writes a type with no room for the enum's data and
  then refuses its own code. Adding a function to the module avoids it
  (G-204). Not repaired.
- A program with no import and no generic declaration is built by the MIR
  pipeline, which refused three probe files with an internal error. Every
  probe of the enum repair has an import, so that pipeline's enum layout is
  not measured (G-205). Not repaired.

**Found while reading the kept test programs the way the runner does (file 19).**
- The runner reads the output of a test program about 4 KB at a time, once
  every 15.6 ms. A test that writes more than that waits for the runner and
  can go past its limit of a tenth of a second: one test of the interning
  library, which takes a few milliseconds, gets the time-limit message in 20
  of 30 runs of the real runner and never when its output is read without
  delay (G-207). Not repaired.
- In the other runs the same test takes twice its limit and still passes: the
  limit is not being watched. The likely cause, a start signal that is lost
  when the test before it is very short, is not measured (G-208). Not
  repaired.
- The interning test program prints 500 warnings about invalid frees in every
  run; which frees they are is not traced (G-206). Not repaired.

**Read in the runner's code for the next cycle (file 20).**
- The loop that waits for the test programs has no time limit of its own: it
  computes one and never applies it. Only the limit inside the test program
  ends a test, which is why a test program that kept running held a whole
  run until it was ended by hand (G-200). Not repaired.
- The runner is built into the same library file as the code generator, and
  when that file changes the runner deletes every test program it built
  before. A comparison of two runners on the same test programs has to deal
  with that.

**Found while reviewing the planned change to the runner (file 21).**
- The checksum the compiler calls CRC-32C is not CRC-32C: 127 of the 256
  entries of its table differ from the standard one. It is consistent, so the
  caches work, but no standard tool gives the same values (G-209). Not
  repaired.
- The runner closes nothing of a test program that ended by itself. The group
  that would end that program's own child processes stays open until the
  whole run is over, and the runner's last read waits for such a child
  (G-210). Not repaired.
- The routine other parts of the compiler use to wait for a helper program
  reads its output at most once every 50 ms, about 80 KB a second for a
  helper that writes in small pieces; not measured (G-211). Not repaired.

**Premise.**
- Three of the five founding pillars (stable IDs, effects and capabilities,
  formal contracts) left the README between December 2025 and February 2026
  with no recorded decision (G-040).
- One of the three, contracts, exists in part in today's compiler and is not
  mentioned anywhere: a pre-condition is checked when the program runs, a
  post-condition is only type-checked (G-112). No stable-ID or effects
  mechanism was found (G-111, G-114).
- The README says every language feature is implemented. Two features the
  specification describes, user-defined decorators and `quote`, exist only as
  reserved words (G-113).
- The central claim, that models write TML more accurately than other
  languages, has never been measured; the project's own papers say so (G-041).
- The usage data that does exist points at the feedback loop: in April 2026
  more than half of one developer's tool calls were test runs (G-044).

**Method.**
- Tasks were recorded as complete on weaker tests than their titles (G-060);
  mechanisms were built and not connected (G-061); most things exist twice
  (G-062); a green test run did not mean passing tests until July (G-064).
- The compiler chooses between its two code generators file by file. The older
  one, which the project's documents call legacy, compiles at least 99.5% of
  the tests; the newer pipeline gets only files with no library import, no
  generic and no destructor (G-020, G-110).
- The memory layout of a struct is worked out in at least five places that
  agree with each other only through the struct's name (G-111).
- Automated test runs on GitHub existed and were switched off on 2026-03-30
  (G-064, corrected).
- The July 2026 stabilisation pivot was correct and produced real fixes
  (file 04, "What the earlier work got right").

## What changed since these decisions were made

- The question "where does the time go" now has measurements instead of an
  assumption. Two written plans and one published projection were aimed at the
  linker and at process start (G-008, G-029, G-030).
- Decisions are now taken through several model families that must cite
  evidence and try to refute each other, with one participant able to run
  experiments (`llm-council/README.md`). The single-model failure this replaces is
  recorded in G-067.
