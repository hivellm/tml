# 04 — How the project was built by earlier models: attention points

**Question this file answers:** the project was designed and written almost
entirely by earlier AI models. Which habits of that period should the owner
watch for, now that the way of working is changing?

**Method.** Repository survey on 2026-12-05 at `95994ff3`
(`fix/era0-stabilization`, v0.3.90). Labels:

- **MEASURED** — counted on this date by scripts over tracked files or git
  history. The scripts and their logs are in `.sandbox/profile_*.py` and
  `.sandbox/profile_*.log` (git-ignored scratch; re-runnable).
- **GIT** — read from `git log` / `git show`.
- **DOC** — stated by a repository document; not re-verified in code.
- **INFERRED** — a conclusion from the above.

A warning that applies to this file too: the July 2026 reviews this file quotes
were themselves written by models, and at least one of their statements is
wrong (G-074). Quotations are evidence that a document says something, not
that it is true.

Two more limits, added on 2026-12-05 after the council's cross-critique. Counts
in this file (how often a word appears, what share of commits touch an area)
show where the activity was, not what caused it. And two statements of the
first version were wrong and are corrected in place: G-062 on the MIR builders
and G-064 on automated test runs. The code inspection behind the corrections
is in file 07.

---

## Profile of the work so far (MEASURED / GIT)

| Item | Value |
|---|---|
| Commits reachable from HEAD | 2,116 (3 merges), first 2025-12-21, last 2026-07-23 |
| Days with at least one commit | 120 of 215; 17.6 commits per active day |
| Days since last commit | 135 |
| Commits per month | Dec 188 · Jan 151 · Feb 436 · Mar 534 · Apr 674 · May 34 · Jun 0 · Jul 99 · Aug-Dec 0 |
| Commits carrying a model co-author line | 1,721 of 2,116 (Opus 4.6: 1,153; Opus 4.5: 306; Haiku 4.5: 105; Sonnet 4.6: 80; Sonnet 4.5: 60; Fable 5: 17) |
| Release tags | 0 |
| Versions recorded | 110 (0.1.0 to 0.3.90); 87 of them first appear in April and July; 16 on a single day (2026-04-14) |
| Compiler C/C++ (`compiler/src` + `include`) | 663 files, 287,131 lines |
| Runtime C | 74 files, 30,512 lines |
| Library TML without tests | 606 files, 152,895 lines |
| Tests (`*.test.tml`, frozen compiler excluded) | 2,012 files, 186,865 lines, 14,768 `@test` |
| Frozen self-hosted compiler | 251 files, 52,821 lines |
| Markdown | 1,673 files, 250,699 lines (753 files are archived task folders) |
| `build/` on disk | 6.79 GiB; `.git` 6.25 GiB |

Two readings of this table matter for what follows. The work came in bursts
(78% of all commits in February-April) followed by stalls. And the written
record around the code is as large as the compiler itself.

The line counts read tracked files as they stood in the working tree, which had
23 modified files on that date (424 lines added, 96 removed; G-075). Against
totals of this size the difference is negligible, but the table is not an
exact count of `HEAD`. "Release tags: 0" says nothing about whether commits
were validated: the history carries one version per archived phase and can be
bisected by commit. Which gate each of those commits passed is not recorded.

---

## G-060 — "Complete" was recorded on a weaker test than the task's own title

**Evidence.**
- Self-hosting: a 2026-04-05 analysis estimated "24–30 months for a single
  developer" (DOC: `docs/analysis/compiler-selfhosting/`). Nine days later the
  phases were archived as complete, one of them with the line "Completing this
  = TML COMPILES ITSELF" while its checklist item read "main.tml type-checks and
  can be compiled by C++ tml.exe (K001 runtime fix is tracked separately...)"
  (DOC: `.rulebook/archive/2026-04-13-phase17c_bootstrap-verification/tasks.md`).
  In July: it cannot compile the runtime's main C file; "the answer today is
  **no**" (DOC: `docs/analysis/tml-table-analysis/`, F-009). Self-hosting was
  then paused.
- Memory model: archived 2026-04-15 as "GATE MET", "Drop/RAII already fully
  implemented", "Move tracking exists" (DOC:
  `.rulebook/archive/2026-04-15-phase0v_drop-raii-implementation/tasks.md`).
  Three months later: "TML never tracked moves; use-after-move compiles clean"
  (DOC: `.rulebook/decisions/012-...md`) and "`moved_out` was uniformly false
  because `BorrowChecker::move_value()` ... was never called anywhere" (DOC:
  `docs/adr/ADR-009-memory-model-soundness.md`).
- MEASURED: 67 of 342 archived tasks were archived with unchecked items (443
  open items in total).

**Impact.** A finished-task count is not a measure of what works. Any plan that
builds on "X is done" needs X demonstrated by a run, not by a checkbox.

**Confidence.** High.

---

## G-061 — Built, then never connected

**Evidence.**
- The JIT engine exists and is compiled out; its use for tests was planned as
  "phase 3" and no task was opened (file 02, G-024, G-029).
- The single-binary test design was approved on 2026-03-14 and "the default
  path still doesn't use it" (DOC: `docs/analysis/tooling-performance/`).
- The trait solver runs only on the path no program takes (DOC: L-006).
- One of nine queries is incremental across runs; fingerprints are described as
  "decorative" (DOC: L-120, L-121), while the README claims "the same
  incremental compilation architecture as `rustc`".
- The optimising MIR pipeline and its 52 pass files serve at most 0.5% of the
  test files (file 02, G-020).
- The Cranelift bridge and crate are in the tree and off in the build.

The July review named this "the project's signature failure mode" (DOC:
`docs/analysis/language-deep-review/09-consolidated-priorities.md`, pattern P1).

**Impact.** Effort went into parts that deliver nothing until a last step that
was not taken. Before funding a new mechanism, check whether an unconnected one
already exists.

**Confidence.** High that the documents and the code agree on each item.

---

## G-062 — Two (or four) of everything

**Evidence.** Two code generators (76,215 lines against 6,844; MEASURED); two
object models, behaviors plus C#-style classes added on 2026-01-13 (GIT
`281efea0`); three integer-inference engines with different defaults until
v0.3.90 (DOC: CHANGELOG); two MIR builders besides the active one still in the
tree although the project rules say the old path "was removed"; a second
compiler written in TML (52,821 lines, frozen). MEASURED over git history: the
AST generator is touched by 22.2% of all commits, the MIR generator by 5.6%.

Corrected on 2026-12-05 (CODE). The first version said, after the July review
(L-126), that both old MIR builders were dead and both were still compiled.
Reading the build file shows otherwise:
- The HIR builder is on disk (`compiler/src/mir/hir_mir_builder.cpp`, 818
  lines, and `compiler/src/mir/builder/hir_expr*.cpp`) and appears in no source
  list of `compiler/CMakeLists.txt`. It is not compiled.
- The AST builder (`MirBuilder`: `compiler/src/mir/mir_builder.cpp` and
  `compiler/src/mir/builder/*.cpp`) is compiled into the compiler
  (`compiler/CMakeLists.txt:671-681`). Nothing in `compiler/src` outside its
  own files refers to it. Its only users are 27 C++ unit-test files, and
  nothing builds those (file 06).

Added on 2026-12-05 (CODE). The two code generators are not an old one and a
new one side by side: the compiler picks one per file. By the rule it uses,
any file that imports a library module with a function body goes to the older,
larger generator, and so does every file with a generic declaration or a
destructor. That is the generator the test suite exercises: at least 99.5% of
the test files by the count in file 02, G-020 (file 07, G-110, has the rule in
detail). Struct layout alone is worked out in at least five places (file 07,
G-111).

**Impact.** Each duplicate has to be kept in step by hand, and each divergence
is a place where a check passes and a build fails. This is the strongest
argument against answering the test-speed problem with yet another execution
engine that has its own idea of what the language means (file 02, options 5-6).

**Confidence.** High.

---

## G-063 — The compiler passes meaning around as text

**Evidence.** LLVM IR is emitted as strings (file 02, G-021). Type identity is
a mangled string, with "110 instantiation sites emitting textual IR" (DOC:
L-003/L-004). Layout is derived by string analysis (DOC: L-007). The verifier
only became a fatal error in v0.3.54. Entries for invalid IR (error K001) in
`scripts/known-failures.txt` went from 7 on 2026-07-15 to 18 on 2026-07-23
(GIT / MEASURED). The same defect class returned three times: tasks of
2026-04-03 and 2026-04-15 on an "i32 fallback", and on 2026-07-19 "three dead
intrinsics ... all were the silent-i32-default hole" (DOC:
`.rulebook/PLANS.md`). MEASURED: the word "fallback" appears 139 times in the
AST generator.

**Impact.** Whole classes of error are caught only when LLVM rejects the text,
one specimen at a time. The July review called it a "treadmill". It is also why
codegen is the most-edited area of the project.

**Confidence.** High for the counts; the causal reading is the July review's.

---

## G-064 — For months, a green test run did not mean the tests passed

**Evidence (DOC).**
- "the standalone dispatcher emits `test_pass` even when the test body panics
  on an assertion" (task `phase27a`, 2026-07-19). Fixed in v0.3.83.
- "**'12,000+ tests green' and 'UzDB corrupts in production' are simultaneously
  true.**" (`docs/adr/ADR-009-memory-model-soundness.md`).
- An 8-byte allocation for a 12-byte struct "survived months as 'machine load'
  or 'flaky tests'" (`docs/analysis/architecture-performance-review/`, F-017).
- MEASURED / GIT (corrected on 2026-12-05): the TML test job is commented out
  in `.github/workflows/ci.yml:139-156` ("disabled in CI mode"). It was not
  always so. Until commit `d105a640` (2026-03-30, "fix(ci): fix all 6 failing
  GitHub Actions checks") the workflow built with tests, ran the C++ unit tests
  on Linux and Windows, and had a `test-tml` job running `tml test
  compiler/tests lib/core/tests lib/std/tests`. That commit removed all three
  and switched the builds to `--ci`, which on Windows also turns the LLVM
  backend off (`scripts\build.bat:309-313`). Whether the earlier runs passed
  cannot be known from the repository. Since 2026-03-30 no automated gate runs
  the TML suite on a clean machine. The first version of this finding said
  none "has ever" run; that was wrong.
- MEASURED: there is no skip decorator. Exclusion happens by commenting out
  `@test` (54 lines in 18 files), renaming to `.disabled` (5 test files) and by
  the known-failures list (36 entries).

**Impact.** The test suite is the project's main evidence that anything works,
and its own record shows it was reporting success falsely until July. Speeding
the suite up (the owner's request) is worth more once it is also trusted:
the same redesign should make "a link failure reports zero tests and exits 0"
impossible (file 02, G-029).

**Confidence.** High.

---

## G-065 — The list of known failures grows while its header forbids it

**Evidence (GIT / MEASURED).** `scripts/known-failures.txt` opens with "Shrink
this list as phases 26-27 land; never grow it silently". It had 15 entries on
2026-07-15 and 36 on 2026-07-23: three left, 24 entered, annotated as
pre-existing and newly verified. Today: K001 18; timeouts and crashes 8;
move/borrow 5; determinism corpus 2; others 3.

**Impact.** The growth is honest bookkeeping (failures that were hidden became
visible), not regression. It still means the size of the real defect set was
unknown eight days before work stopped, and may still be.

**Confidence.** High.

---

## G-066 — Site-by-site fixing was repeated long after it stopped converging

**Evidence (DOC).** "~14 consecutive phases (24a→24n, ~30 commits) ... still
cannot self-compile a 1465-line C file" (`docs/analysis/tml-table-analysis/`).
"phase24l: migrating ~40 sites REGRESSED the repro 29/30→25/30"
(`.rulebook/learnings/2026-07-19T02-12-47-...md`). The line was archived on
2026-07-15 as "per-site fixes proven non-convergent" and the patches reverted
on 2026-07-19 once the model-level fix landed.

The project rule in force at the time says: "NEVER mark a task as 'blocked' ...
If you've tried 2 approaches and both failed → try a THIRD approach"
(`AGENTS.override.md`, T0).

**Impact (INFERRED).** A rule that forbids stopping, given to a model that
cannot see it is going in circles, produces exactly this: many phases, many
versions, no convergence. What ended it was a step back to measure and
re-diagnose, which is the thing the rule discourages.

**Confidence.** High for the record; the link to rule T0 is INFERRED.

---

## G-067 — A decision was reversed within 67 minutes because its premise contradicted the project's own notes

**Evidence (GIT / DOC).** On 2026-07-15 ADR-009 accepted option B3 (unify on
MIR) and, 67 minutes later, replaced it with B1-on-AST (`27884350`,
`68ec922e`): the premise "the test framework compiles through MIR" was false.
The knowledge base had recorded the opposite since March
(`.rulebook/knowledge/anti-patterns/path-selection-forces-legacy-for-any-file-with-imports.md`;
learning `legacy-codegen-is-not-dead-it-generates-all-library-ir`, 2026-03-15).

**Impact.** Recorded knowledge did not reach the point of decision. Writing
more notes does not fix that; putting the facts in front of the decision does.
This is the specific gap the LLM council is set up to close: a claim has
to cite evidence and survive a reader that tries to refute it before it becomes
a decision (`llm-council/active_judge/rules.md`).

**Confidence.** High.

---

## G-068 — Scope ran ahead of the foundation

**Evidence.**
- MEASURED: 48 active tasks hold 946 open checklist items against 60 done; 42
  tasks have none done. 34 of the 48 are feature work (package manager, native
  backend, C++ frontend, database drivers, CUDA/LoRA, HTTP, io_uring).
- DOC: a C frontend (v0.3.37-0.3.56), a self-hosted compiler, and a plan for
  "Zero dependencies on LLVM, LLD, Clang, MSVC, or GCC" over "4–6 years"
  (`docs/analysis/independence-plan/`, 2026-04-05).
- DOC: the one real application built on TML "was abandoned and rewritten in
  Rust because TML could not sustain a real application"
  (`docs/analysis/tml-table-analysis/`). The acceptance task that would re-run
  it, described as "THE real gate for 'TML is usable'", has no item checked
  (task `phase28a`).

**Impact.** Breadth was added faster than the base could carry it. The July
pivot to stabilisation was the correct response; the feature queue is still
listed as pending, which keeps inviting the next model to pick it up.

**Confidence.** High.

---

## G-069 — Compiler defects were turned into rules for whoever writes TML

**Evidence (DOC: `AGENTS.override.md`, T6).** "`bool`/`i1` struct fields must be
`I64` to avoid layout bugs"; "`type_implements` has false positives"; "`as
RawPtr` in `lowlevel` blocks causes LLVM alloca error — remove"; `base` is a
reserved word because of the class system. The frozen self-hosted compiler
records design choices made to "avoid codegen bugs".

**Impact.** Each such rule moves the cost of a defect from the compiler, where
it is paid once, to every author, where it is paid forever and shapes the
library's style. For a language whose pitch is that models write it easily,
this is the opposite direction.

**Confidence.** High.

---

## G-070 — Forbidding a word did not remove the habit

**Evidence (MEASURED, 701,008 lines of non-frozen, non-vendored code).** The
rules forbid `TODO`, stubs and placeholders
(`.claude/rules/no-shortcuts.md`, `no-deferred.md`). Counts: `TODO` 52, `FIXME`
0, `HACK` 0. Also: "fallback" 426, "placeholder" 266, "for now" 190, "simplified"
131, "stub" 65, "not (yet) implemented" 54. In `compiler/src/mir/passes`: 42
"for now" and 35 "simplified".

**Impact (INFERRED).** Models complied with the letter of the rule. A rule that
names a symptom gets the symptom renamed. Rules stated as a check that can
fail (a test, a lint, a gate) are harder to satisfy by wording.

**Confidence.** High for the counts. Not every "fallback" is debt; the ratio is
the point.

---

## G-071 — The agent apparatus is large, partly unfinished, and contradicts itself

**Evidence.**
- MEASURED: 33 agent definitions, 58 skills, 18 rule files under `.claude/`.
  Ten agent files still contain unfilled template markers (15 occurrences; for
  example the implementer's description reads "Writes production-quality
  {{language}} code").
- Contradictions between instruction files (read on this date):
  - `CLAUDE.md` lists `git worktree` and branch switching as autonomous;
    `.claude/rules/git-safety.md` forbids `merge` and `switch`.
  - `CLAUDE.md`: "Rulebook never blocks or mandates orchestration" and, lower
    down, "Parallelism is mandatory".
  - Dispatch order: `AGENTS.override.md` T9 puts MCP tools before skills; T2
    and `CLAUDE.md` put skills first.
  - T0 overrides the "fail twice, then escalate" rule; T4 keeps it as "the ONLY
    mid-task escalation trigger".
  - T2 forbids the full suite through MCP; `CLAUDE.md` requires "the FULL
    quality gate" before push.
- Stale facts inside the rules: the build command points at
  `/f/Node/hivellm/tml`; plugin sizes are given as ~104 MB and ~78 MB
  (MEASURED: 68.3 and 49.5 MiB); ADR-001..008 are called "Active" while their
  files say "proposed", and `docs/adr` holds only 009 and 010, which number
  different subjects than `.rulebook/decisions/009` and `010`.
- DOC: measured adherence in April — "check before test" 25.3% of sessions,
  `debug_layers` 11.1%, "docs before implementation" about 15.5%
  (`docs/papers/llm-ir-debugging/sections/05-results.md`). The one convention
  with no rule, structured output, reached 95.7%.

**Impact.** When instructions conflict, a model picks one silently. The
adherence figures suggest prose rules are a weak lever, and that good tool
defaults are a strong one.

**Confidence.** High.

---

## G-072 — Bookkeeping takes a large share of the activity

**Evidence (MEASURED over git history).** `.rulebook/` is touched by 39.7% of
all commits and by 89.9% of the July commits; `compiler/src` by 42.2% and
34.3%. The three most-changed files in July are the task README, the changelog
and `VERSION`. A version number is cut per phase (project rule T7): eleven
versions on 2026-07-16.

Parts of the bookkeeping are nevertheless out of date: the task index omits
`phase0f`-`0n`; the "Current Task" block of `.rulebook/PLANS.md` is stale; two
pending task proposals are the blank template; documents give the required LLVM
as "15+", "17+" and "22.1" while the build uses 23.0.0git from a development
commit, and the build file pins no version.

**Impact.** Process output is being produced at a cost comparable to product
output, without staying accurate. A version number that changes eleven times a
day carries no information for a user.

**Confidence.** High.

---

## G-073 — The front door overstates the state of the project

Covered in [03-premise-then-and-now.md](03-premise-then-and-now.md) (G-043).
The short form: "100% functional (beta)", "strictly LL(1)", "Rust-parity
performance", "same incremental architecture as `rustc`", "work-stealing
executor" and the hello-world size are each contradicted by a document inside
the repository.

---

## G-074 — The reviews are model-written too, and contain errors

**Evidence.** The July review states "no `*ADR-008*` file exists anywhere in
the repo" (L-040); the file exists at
`.rulebook/decisions/008-ll-1-grammar-with-single-token-lookahead.md`. Two July
files disagree on whether async I/O "is real". The paper's own TML example uses
`->` for a match arm where the grammar requires `=>`
(`docs/papers/tml-language/10-llm-optimization.md` against
`docs/specs/03-GRAMMAR.md:559`).

**Impact.** A fluent review is not a verified one. This review marks which
statements were re-read in code; the rest should be treated as leads.

**Confidence.** High.

---

## G-075 — Working-tree hygiene

**Evidence (MEASURED / GIT).**
- 23 tracked files have been modified and uncommitted since 2026-07-23 (the
  `phase0f` decorator work, +424/−96), plus one untracked test.
- Both vendored submodules are dirty: 114 files deleted in `src/llvm-project`
  and 24 in `src/gcc`, all matching `*.obj`, `*.dll` or `*cache*.ll`. The
  parent folders were last modified on 2026-04-17. A cleanup by file-name
  pattern ran over the whole tree, vendored sources included.
- `build/cache` holds 934 objects (2.04 GiB).

**Impact.** Low for correctness (the deleted files are upstream test inputs).
It shows that cleanup tooling does not respect the boundary of vendored code,
and that four months of uncommitted compiler work sit in the only checkout.

**Confidence.** High.

---

## What the earlier work got right

Recorded for balance, and because these should be kept.

- **The front end.** Lexer, parser and renderer are "the healthiest part"
  (DOC: L-03 review). `[T]` for generics and `do(x)` for closures remove real
  grammar ambiguity (DOC: L-08:154).
- **The July pivot.** Stopping feature work, measuring, and fixing the memory
  model at the root was the right call and it worked: strict moves by default
  (v0.3.86), smart pointers that destroy their contents (v0.3.87), real atomics
  (v0.3.88), exhaustiveness as an error (v0.3.89), one integer-literal rule
  (v0.3.90).
- **Tooling for models.** The compiler-embedded MCP server, structured test
  output and the documentation tools (0-0.7% error rate in the April data) are
  the parts with measured uptake.
- **Volume.** 14,768 tests and 152,895 lines of library exist. Their
  reliability is the open question, not their existence.
- **Honest records.** The known-failures list, the learnings and the July
  reviews say plainly what does not work. Most of this file could be written
  only because earlier sessions wrote the bad news down.

---

## Patterns to watch for from now on

| Pattern | Seen in | What to require instead |
|---|---|---|
| Done by declaration | G-060 | A run that demonstrates it, linked from the task |
| Mechanism without connection | G-061 | The last step (wiring + measurement) in the same task |
| A second implementation of the same meaning | G-062 | One reference; everything else checked against it |
| Fixing specimens of a class | G-063, G-066 | Stop after two; measure; fix the class |
| Trusting green | G-064 | A gate that can fail, run on a clean machine |
| Deciding from memory of the docs | G-067 | Facts placed in front of the decision; an adversarial reader |
| Adding scope to a red base | G-068 | Feature queue closed until the acceptance task passes |
| Rules as prose | G-070, G-071 | Checks that fail; fewer, non-contradictory instructions |
