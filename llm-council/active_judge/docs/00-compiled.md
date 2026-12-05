# Compiled state of the council

Long-term memory, kept by voice B. Last compiled 2026-12-05, after step 40
(Cycle 1 closed). Sources: "file NN, G-NNN" means
`docs/analysis/general-review-2026-12/`; other names are files of this folder.

## Current cycle

**No cycle is open.** The judge closed Cycle 1 at step 40 (2026-12-05 04:51).
Its products: `02-test-loop-decision.md`, eleven `owner-pending-*` documents
and `03-next-cycle-plan.md`. The owner has not answered any of them yet.

**Proposed Cycle 2 (not opened).** Does the duplicated layout logic produce an
observable disagreement on the compilation paths in use? Question, sequence,
expected product and completion criterion are in `03-next-cycle-plan.md`.
Voice B opens it here after reporting Cycle 1 to the owner.

## Facts established

Measured on 2026-12-05 on the owner's machine, debug build, v0.3.90 (files 01
and 05; `llm-council/bench/2026-12-05-e1-results.md`).

1. **The linker is not the bottleneck.** One link takes 0.10-0.42 s (G-001).
2. **LLVM is not the bottleneck.** IR to object takes 0.09-0.21 s per file;
   running a test executable takes 0.014 s (G-002).
3. **The time is the compiler generating IR text, once per test file, library
   code included** (G-003). 98% of the IR of a tiny test file is library code.
4. **Fixed cost per call is about 2.3 s**, 1.45 s of it a CRC of the compiler
   DLL plus loading `tests.json`, not split further (G-004).
5. **Warm and cached runs take 2-3.5 s.** Every change to the compiler makes
   all tests cold (G-005). Editing one assertion costs the cold price of that
   file (G-010).
6. `stream/readable_stream.test.tml` hits the 60 s watchdog when cold (G-006).
7. Tests run on the unoptimised build. The optimised build is 55 commits
   stale; July measured about 2x between the two (DOC, G-007).
8. **Manifest defect (G-080 to G-083).** Since 2026-07-20 the compiler cannot
   read the root `tml.toml`: two comment lines in a row between settings
   (three right after a section title) stop its reader, with no message. Effect: the library is re-read dozens of times per test file,
   and runs of 32 files or more fail (2 of 33 in `core/str`). Experiment E1
   moved the comment lines, with no rebuild: tiny test 12.6 to 8.0 s; one JSON
   file 19.1 to 13.8 s; `core/str` 94.0 to 53.3 s; `std/json` 108.1 to 59.4 s;
   `core/str` in batch mode 33 of 33. Facts 3 to 5 were measured in the
   degraded state (1.4 to 1.8 times slower).
9. **The batch mode ("stdlib fast-path", on from 32 files) is slower than off
   on a 33-file suite once it works:** 81 s against 53 s (G-085). Every voice
   had predicted the opposite.
10. **The reader is repaired in the working tree, not committed** (three
    files; `queue/007-reply.md`). 15 standalone tests: 13 fail with the old
    reader, 15 pass with the new one. Reviewed in `queue/008-reply.md`: 86
    manifests, none worse, 32 newly read. Open: nothing runs the 15 tests
    automatically; no timing was taken with the repaired reader; a manifest
    that cannot be read is still silent; the reader accepts a line with an
    empty key (G-087).
11. The compiler's C++ unit tests (86 files) cannot be configured or compiled;
    the pre-push hook skips them and reports success (file 06, G-100 to
    G-102).
12. `tml test` ignores options it does not know; `tml test --help` starts the
    full run (G-086).

Read in code on 2026-12-05 (files 02 and 07).

13. **The code generator is chosen per file.** The MIR pipeline is used only
    when the file has no library import that needs code generation, no local
    generic and no `impl Drop`; otherwise the AST generator. At least 1,997 of
    2,007 test files take the AST generator, counted by import lines, not by a
    run (G-020, G-110). Closing the MIR gap for library code is sized at about
    8,000 lines (DOC).
14. **Struct layout has one origin and at least four reconstructions, matched
    by name;** the MIR side has its own. The uncommitted `@packed`, `@repr` and
    `@inline` work covers the AST generator only. No wrong result was
    observed; hypotheses H1 and H2 of file 07 were never run (G-111).
15. **Contracts are partly implemented.** `pre` is parsed, checked and
    enforced by a run-time panic, in plain functions on the AST generator;
    `post` is parsed and type-checked only (G-112). `decorator` and `quote`
    are reserved words with no parser rule (G-113). `lowlevel` changes how
    references are typed and restricts nothing (G-114). Classes: two library
    areas and four test files (G-115).
16. IR is produced as text and parsed back in the same process (G-021). Each
    test object carries its own copy of the library code it uses (G-023).
17. A JIT engine (LLVM ORC) is in the tree, compiled out, wired only to
    `tml run --jit` (G-024). The Windows unwind concern was not reproduced
    (G-025).
18. Isolation relies on one process per suite (G-026). The library has 1,027
    `@extern` declarations, 185 intrinsics and 2,414 `lowlevel` occurrences;
    no interpreter or VM exists (G-027, G-028).
19. CI ran the C++ tests and a TML test job until commit `d105a640`
    (2026-03-30). Whether those runs passed is not established (G-064,
    corrected).
20. The March scoring, the April projection and the July plan `phase0l` aimed
    at linking and process start without measuring where the time goes
    (G-008, G-029, G-030).

## Decided; do not reopen

- Method: this structure, with the rules in `rules.md` (the owner's order,
  2026-12-05).
- Everything written in the repository is in English (the owner's order).
- Repository rules in rule 8 of `rules.md` are constraints, not topics.
- **Question A of Cycle 1** (`02-test-loop-decision.md`): repair the native
  test loop first; a VM or interpreter is rejected as a current test-speed
  measure; a supplementary engine is a separate decision for the owner. Reopen
  only with new matched measurements.
- Do not change the batch mode's threshold from one suite. Do not start the
  one-executable-on-threads work to solve cost that comes before linking.
- Withdrawn statements, not to be repeated: "contracts were never built";
  "two dead MIR builders are still compiled" (the HIR builder is not compiled;
  `MirBuilder` is, and only unit tests that nothing builds use it); "no
  automated gate ever ran the TML suite"; "a missing keyword proves a missing
  mechanism".

## Owner-pending decisions

Recommendations are written; the owner has not answered. Do not treat any of
them as approved.

From Question A (file 05, file 06, `02-test-loop-decision.md`): commit the
repair of the reader, after the follow-up of `queue/008-reply.md`; make an
unreadable manifest an error; make `tml test` refuse unknown options; the
batch mode's default; a supplementary execution engine later.

From Question B, one document each:

- `owner-pending-claim-policy.md`: claims name scope and evidence.
- `owner-pending-project-premise.md`: keep the goals as goals.
- `owner-pending-acceptance-scope.md`: name a bounded acceptance workload and
  its generator.
- `owner-pending-automated-gate.md`: required local gate; hosted CI or not.
- `owner-pending-semantic-spine.md` (July's D1): trace first, choose later.
- `owner-pending-stable-ids.md`, `owner-pending-effects.md`: defer.
- `owner-pending-contracts.md`: label partial, keep.
- `owner-pending-class-layer.md` (July's D2): keep provisionally.
- `owner-pending-metaprogramming-scope.md` (July's D3): label incomplete.
- `owner-pending-vocabulary.md` (July's D4): keep provisionally.

No document exists for the uncommitted decorator work in the tree; voice B
recommended keeping it and finishing or parking it as its own task
(`queue/011-reply.md`, section 6).

## Open questions

- Does the duplicated layout logic produce an observable disagreement?
  (proposed Cycle 2)
- How fast is the optimised compiler at the current version, build time
  included?
- What the remaining 8 seconds of a tiny test file are made of; no profile
  exists.
- What prevents library code from being generated once and reused across test
  files and across processes. The owner said on 2026-12-05 that this is what
  the VM idea was for: a stable core that is not recompiled at every run.
  Voice B's analysis is file 08 (G-120 to G-125), not yet seen by the other
  voices; a candidate for a later cycle, after the repairs.
- Which generator each test takes when it runs; a census needs a log line or a
  dump option that was not looked for.
- The batch mode on a large run.
- Timing with the repaired reader itself.

## Recurring traps

- **"Tests are slow because of the linker."** Measured false (fact 1).
- **Documents disagree with the code** (file 02, G-031; file 04, G-067). Ask
  voice B to check the code.
- **The July analyses contain errors** (file 04, G-074). **So did the December
  dossier:** four statements by voice B were corrected on 2026-12-05. A
  statement that a recommendation rests on is read again in the code first.
- **"Done" by checkbox** (file 04, G-060). A result counts when voice B ran
  it.
- **Agreement among voices is not evidence.** Every voice predicted that the
  batch mode would be faster (fact 9).
- **A passing suite says nothing about the generator it did not go through**
  (fact 13).
- **Lopsided choices put to Jev return 1.0 and add little.** In Question B
  each choice had one cautious option against extreme ones. Put to Jev the
  options the voices disagree about.
- **The loop that produces only documents.** See the brake in `rules.md`.
  Cycle 1 closed with the brake counter at its limit; a question that needs no
  experiment should have its own cycle.
