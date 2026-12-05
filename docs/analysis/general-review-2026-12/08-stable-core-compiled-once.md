# 08 — A stable core compiled once: what the VM idea was for

**Question this file answers:** on 2026-12-05, after the report of council
cycle 1, the owner said what the VM idea was meant to achieve: take what is
already stable (`core`, `std`, the other standard libraries, and the C and C++
code reached through FFI) into a nucleus that does not have to be recompiled
all the time, and recompile only what changes. What do the measurements of
this review say about that goal, what exists towards it, what stands in the
way, and in which order could it be built after the repairs?

**Short answer.** The goal is aimed at the measured cost. After the repair of
v0.3.91 most of a cold test run is still the compiler producing library code
again for every test file; the test's own code is about 1% of what is
produced. The goal does not need a VM. A VM is one of four ways to get a core
that is compiled once, and the most expensive one. The cheapest is native:
compile the library once into an artifact kept on disk, and let each test
compile only its own code. In the test path, compiled library code is never
shared between test files today; four other things are already reused. The
hard part is the same in every form: the boundary between the core and the
code compiled later (generic code, linkage, layout, and knowing when the core
is out of date).

This is recorded for later. The owner asked for it to come after the repairs
and measurements already listed (`llm-council/STATUS.md`, "The owner's
answer").

**How this was done.** Written on 2026-12-05. No new measurement was made for
this file. Every number comes from files 01, 02 and 05 of this folder, from
the test log of the v0.3.91 verification run, and from three short code reads
made for this file (the runtime archive, the batch mode's emission, the
resident process). `tml build` for user programs was not examined. Labels as
in the README, plus **AGENT** (reported by a reading agent and not re-read by
the reviewer) and **HYPOTHESIS** (a prediction nobody has run). Estimates show
their arithmetic.

**Relation to the council's decision.** The council rejected "VM or
interpreter replacement" as a current test-speed measure
(`llm-council/active_judge/docs/02-test-loop-decision.md`). The same decision
ranks "persistent library artifacts with correct invalidation" fourth, after
the repair and two measurements. The owner's clarification does not change
that ranking, which rests on measurements. It changes what the rejected item
stood for: the purpose behind it is the fourth-ranked option, not the
rejected one.

---

## G-120 — The goal targets the cost that was measured

**Evidence.**
- MEASURED (file 01, G-009): for a tiny test file the compiler produces 501
  functions of IR. Ten are the test's own (146 lines, 1.3% of the bytes,
  up to 20 ms). 491 are library code, 98.4% of the function bytes.
- MEASURED (file 05, G-082, experiment E1): with the manifest readable, the
  same file takes 8.0 s cold. 4.8 s of that run from the start of compilation
  to the end of IR generation. Type check and borrow check of the file took
  0.57 s when measured before the repair (G-003).
- MEASURED (G-001, G-002, G-004): LLVM 0.09 s, link 0.10-0.12 s, running the
  test 0.014 s, and about 2.3 s of fixed cost per call before any work.
- MEASURED (G-010): changing the value in one assertion costs the cold price
  of the whole file. Measured before the repair (13.5 s); not measured again.
- CODE (file 02, G-023): each test object holds its own copy of the library
  definitions it uses, with internal linkage
  (`compiler/src/testing/testing_compile.cpp:1105`).

**Impact.** What changes from one test run to the next is about 1% of what the
compiler produces. The other 99% is library code that did not change, produced
again per file. That is the owner's observation, with numbers on it.

INFERRED ceiling for the tiny file, not a forecast: of the 4.8 s, about 4.2 s
(4.8 minus the 0.57 s front end and the 0.02 s of own code) is library work
inside code generation. A core compiled once could remove at most that:
8.0 s to about 3.8 s. The next block is then the 2.3 s of fixed cost, which a
different measure addresses (form B in G-122). How much of the 4.2 s must stay,
because generic library code has to be produced for the test's own types, is
not known (G-125).

**Confidence.** High for the measurements. The ceiling is arithmetic on single
observations of one file.

---

## G-121 — Four things are already shared; compiled library code is not

**Evidence.**

| What | Shared how | Lifetime | Source |
|---|---|---|---|
| Signatures of library items | 378 `.tml.meta` files on disk | across runs | MEASURED, G-003 |
| C runtime | one static archive, `tml_test_runtime.lib` (28 objects), rebuilt only when a C source is newer | across runs | CODE: `compiler/src/testing/testing_compile.cpp:186-214`; log of 2026-12-05 |
| Parsed library sources | in-process cache; works again since v0.3.91 (1,591 reuses for the tiny file) | one process | MEASURED, G-082 |
| Code-generator state for the library | the batch mode captures it once, 35-38 s | one process, runs of 32+ files | MEASURED, G-085; log of 2026-12-05 |
| Compiled library code | not shared between test files. It is kept only inside the cached object of a test file that did not change | until that file, the library or the compiler changes | CODE, G-023 and below; MEASURED, G-005 |

- CODE: the batch mode shares state, not code. Its preparation emits no body:
  "The bootstrap emitted ZERO bodies; it recorded every library
  method/function here instead", and each compilation unit then emits "exactly
  the bodies THIS compilation unit references — the same reference-driven set
  the normal non-cached path emits"
  (`compiler/src/codegen/llvm/core/generate.cpp:804-809`). The run of
  2026-12-05 logged 3,265 methods and 1,833 functions captured this way, and
  121 KB of shared IR.
- MEASURED (G-085): that is why the batch mode saves little once it works. On
  33 files it spends 38 s preparing and saves 10 s.
- CODE (G-011): the batch mode's preparation cannot be saved; in that mode the
  incremental cache is off and the object cache is deleted at every run.
- CODE and DOC: a resident compiler process exists
  (`compiler/src/main_daemon.cpp`,
  `compiler/src/cli/commands/cmd_daemon.cpp`; `CHANGELOG.md`, 0.3.67-0.3.76:
  "MCP tools route through the warm compile daemon"). Only the existence of
  the files was checked; it was not read or exercised in this review.

**Impact.** The project already has the pieces of a nucleus that stays put:
signatures and the C runtime on disk, parsed sources and generator state in
memory. The piece that costs the time, the compiled bodies of library
functions, is the one that is produced again in every compilation unit, in
both modes.

One observation is not explained and matters here. MEASURED (G-011): in the
broken state, with no library body available, the tiny file still compiled to
a 3.3 KB object and passed; in the normal mode the same file gives a 91 KB
object with 491 library functions. Which of the 491 the test needs was not
established. If most are not needed, not producing them is cheaper than any
core (G-125, step 1).

**Confidence.** High for the table. The unexplained observation is one file in
a faulty mode.

---

## G-122 — A VM is one of four ways to get the core, and the most expensive

| Form | What is kept | What it removes | What it costs |
|---|---|---|---|
| A. Native core on disk | Library compiled once to objects, per compiler identity and library content. Each test declares what it uses and links against it | The repeated production of library bodies | A linkage mode the generator does not have (G-123); correct invalidation |
| B. Resident process | The captured library state, in a compiler process that stays up | The 35-38 s preparation per process, and part of the 2.3 s per call (not split, G-004) | A daemon that must notice every change; bodies are still produced per file unless combined with A |
| C. JIT session | A, plus loading into a running process | Link and process start: tenths of a second (G-001, G-002) | The engine exists and is switched off; it has never run a library-using program (G-024). Failing tests unwind through code Windows knows nothing about (G-025, not reproduced). Isolation is lost unless one process per suite stays (G-026) |
| D. VM or interpreter | A native core; only the changing code is interpreted | IR generation for the changing code | A third implementation of the language's meaning (G-028); native memory, dynamic FFI, SIMD and atomics, since the library is written against the machine (G-027: 1,027 `@extern`, 185 intrinsics, 2,414 `lowlevel`). The code under test no longer passes through the code generator |

**Impact.**
- The stability the owner wants comes from A. Forms B and C add to A; form D
  needs A as well, because interpreted test code calls library code.
- INFERRED: form D does not remove the hard part. A test calls generic library
  code with its own types (`assert_eq[T]`, `List[T]`). Either the interpreter
  also runs library bodies, and then the core is not native, or those
  instances are compiled ahead, which is the open problem of form A.
- Form D is the only one in which a passing test says nothing about the code
  generator. For a project whose current work is repairing that generator,
  this is the reason the council gave for rejecting it as today's measure.
- A VM has uses that are not test speed: a REPL, scripts, evaluation at
  compile time. Those are a separate decision for the owner (row 6 of the
  table in `llm-council/STATUS.md`).

**Confidence.** High for what exists and what does not. The effort ranking is
INFERRED; nothing was prototyped.

---

## G-123 — The hard part is the boundary, in every form

**Evidence and reasoning.**

1. **Linkage.** CODE (G-023): library definitions go into each test object
   with internal linkage. A core needs the opposite: bodies emitted once with
   external linkage, and only declarations in the unit that uses them. The
   batch mode's preparation already separates the two (it emits no body), so
   part of the mechanism exists; it stops before emitting the bodies anywhere
   shared.
2. **Generic code.** A generic library function has no code until its type
   arguments are known. Three cases, in rising cost: not generic (compile
   once); generic over library or built-in types only (compile once per set of
   arguments, cache by function and arguments); generic over a type the test
   declares (must be compiled with the test). The share of each in what a test
   pulls in is not measured.
3. **Layout.** Code in the core and code compiled later must agree on the
   layout of every type that crosses between them. CODE (file 07, G-111): the
   layout of a struct is worked out in at least five places that find each
   other through the type's name. AGENT, 2026-12-05, audit of the decorator
   work then uncommitted: the state shared by the batch mode did not carry the
   tag width of an enum, so code restored from it could disagree with the type
   it writes to. A core kept on disk makes this class of fault outlive the
   process. Council cycle 2 asks whether such a disagreement can be observed
   (`llm-council/active_judge/docs/03-next-cycle-plan.md`).
4. **Knowing when the core is out of date.** MEASURED (G-005): today every
   change to the compiler makes every test cold, by a checksum of the compiler
   DLL (G-004). A core needs a key of its own: compiler identity plus the
   content of each library module and of what it depends on. CODE (file 05,
   G-084): the command that invalidates the incremental cache reports success
   and changes nothing; `--no-cache` skips only the result cache; a manifest
   that cannot be read is treated as absent. Invalidation is where this
   project has failed quietly before, and a stale core is worse than a slow
   one.
5. **Which generator builds it.** CODE (G-110): the generator is chosen per
   file, and the AST generator compiles at least 99.5% of the tests. The core
   and the code that calls it must come from generators that agree.
6. **Isolation.** CODE (G-026): tests rely on one process per suite. An
   archive or a DLL keeps that. An engine inside the compiler process does
   not.

**Impact.** None of these is solved by choosing a VM, and all of them have to
be solved for a VM. They are the work. Points 3 and 5 are open questions of
this review that council cycle 2 and decision D1 already address; a core
should not be built before they are answered.

**Confidence.** High that each point applies. No point was tested.

---

## G-124 — Where it helps and where it does not

INFERRED from G-005, G-010 and G-123.

| Loop | Today | With a core compiled once |
|---|---|---|
| Editing a test or a program; library and compiler unchanged | Cold price of the file (G-010) | Only the file's own code and its own generic instances. The largest gain; this is the loop of someone writing TML |
| Editing one library module | Every test file that uses it is cold | That module and what depends on it are rebuilt once; every test reuses the result |
| Changing the compiler | Everything is cold | The core is rebuilt once, then reused by every test file. A full run produces the library once instead of once per file |
| One test right after a compiler change | Cold price of that file | Can be slower than today if the whole core is rebuilt first. Needs building on demand, module by module |

**Impact.**
- The gain is largest where the project wants users to be: writing programs
  and tests against a library that is not changing.
- During work on the compiler itself the core does not stay valid; it is
  rebuilt after each change. That still removes the repetition per file, and
  the rebuild is also the fresh pass through the code generator that the
  council asked to keep.
- Keeping a core across compiler changes would be faster and unsound, unless
  a fingerprint of layout and calling rules proves the old core compatible.
  That fingerprint needs point 3 of G-123 first.

**Confidence.** Medium. The table is reasoning from measured behaviour; no row
was run.

---

## G-125 — Order of work, each step with what it must show first

HYPOTHESIS throughout. Each step records its prediction before it runs, as in
`llm-council/active_judge/rules.md`.

1. **Measure what a test really needs** (hours; no design). For three files
   (the tiny one, `json.test.tml`, one `core/str` file): how many of the
   library functions produced are referenced by the test; how many are not
   generic, generic over library types, generic over the test's types. This
   settles the unexplained observation of G-121 and sizes form A. If most of
   what is produced is not needed, stop here and fix that first.
2. **The measurements already planned**: the optimised compiler including its
   build time, and a profile of what remains of IR generation. Either can
   change the size of the prize.
3. **Layout agreement** (council cycle 2), and after it a single fingerprint
   of layout that both the core and later code can check.
4. **Spike of form A on `core` only** (days): non-generic functions, built
   once per compiler identity, external linkage, one switch to turn it off.
   Compare the tiny file and the `core/str` suite with and without it, same
   machine, cold. Keep one process per suite.
5. **Extend**: `std`, then a cache of generic instances keyed by function,
   type arguments and the layout fingerprint.
6. **Fixed cost**: the 2.3 s per call, by splitting it first (G-004) and then
   by a resident process (form B) if the split supports it.
7. **Form C** only if what remains is link and process start; today that is
   tenths of a second.
8. **Form D** only for a use other than test speed, by the owner's decision.

The existing task `phase0l_inprocess-parallel-tests-megabinary` aims at link
and process start (G-030) and leaves the repetition in place (G-023). The
order above goes after the cost that task was created to remove. The task
itself was not changed; keeping or dropping it is the owner's decision.

**What would change this analysis.**
- Step 1 showing that the test's own generic instances are most of the cost:
  form A then gives little, and the profile of step 2 leads.
- The optimised compiler making cold runs short enough that the repetition
  stops mattering.
- Cycle 2 finding layout disagreements: step 3 grows, and the rest waits.

**Not measured.** The split of the 4.8 s after the repair; the edit loop after
the repair; the time to produce the whole library once; link time against a
large archive; anything about forms B, C and D.
