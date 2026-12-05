Project documents worth reading (paths from the repository root; a read returns at most 24,000 characters per file, up to 4 files per step):

Facts gathered for this cycle (start here):
- docs/analysis/general-review-2026-12/README.md — summary and index of the December 2026 review
- docs/analysis/general-review-2026-12/01-where-test-time-goes.md — measured test timings, stage by stage (G-001..)
- docs/analysis/general-review-2026-12/02-execution-paths-and-linker-free-options.md — how tests are compiled, linked and run; JIT/VM/interpreter options (G-020..)
- docs/analysis/general-review-2026-12/03-premise-then-and-now.md — the founding premise against the current state (G-040..)
- docs/analysis/general-review-2026-12/04-how-earlier-models-built-it.md — habits of the earlier AI-driven work (G-060..)
- docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md — the manifest the compiler cannot read since 2026-07-20, what it costs per test file, experiment E1 and its results, the repair of the manifest reader made on 2026-12-05 and the review of that repair (G-080..G-087); file 01 gained G-009..G-011 on the same day
- docs/analysis/general-review-2026-12/06-cpp-unit-tests-do-not-build.md — the compiler's C++ unit tests cannot be configured or compiled, and the hook skips them silently (G-100..G-102)
- docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md — the read-only inspection for Question B: the per-file choice of code generator, one struct's layout followed through five places, contracts partly implemented, two specified features that exist only as reserved words, what `lowlevel` restricts, where classes are used (G-110..G-115); files 03 and 04 carry corrections dated 2026-12-05
- docs/analysis/general-review-2026-12/08-stable-core-compiled-once.md — written after cycle 1, by voice B alone: the owner's purpose behind the VM idea (a stable core that is not recompiled at every run), what is already shared and what is not, four forms of such a core, the boundary problems common to all of them, and an order of work for after the repairs (G-120..G-125); no new measurement
- docs/analysis/general-review-2026-12/09-full-run-baseline-2026-12-05.md — written after cycle 1, by voice B alone: the first full test run recorded file by file, on v0.3.92 (2086 files, 374 do not pass), the signatures of the failures, the integer-literal width regression of v0.3.90, the run-to-run variation of run-time results, the check of the `@repr` change on `std/db`, and the default path of `tml build` and `tml run` that no test takes (G-130..G-142)
- docs/analysis/general-review-2026-12/10-full-run-file-list-2026-12-05.md — the 374 files of that run, one by one, grouped by signature
- docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md — the experiment of Cycle 2: three struct cases agree in every run; an enum variant `(I32, I64, I32)` is given 16 bytes and accessed as 24, its third field is lost, a neighbouring value is overwritten and the program crashes (G-150..G-154); hypotheses H3 and H4 were not run
- docs/analysis/general-review-2026-12/12-layout-experiment-probes-2026-12-05.md — the probe programs of that experiment, the commands, the hashes and the outputs
- docs/analysis/general-review-2026-12/13-found-during-the-repairs-2026-12-05.md — written after cycle 2, by voice B alone: what the four repairs turned up (G-160..G-183), among them the default path of `tml build` losing the entry point of a one-line program in 8 of 40 builds (out of the default path since v0.3.95), the default `tml build` failing for every program with two or more functions from April 2026 to v0.3.94 (repaired in v0.3.95), `alloc` reserving items or bytes depending on the width of its argument, library structs with the same name colliding in the code generator (29 names exposed, four pairs seen), a value kept in a local `Maybe` that is never dropped, a call to a function name that several modules declare being resolved by the order of a hash table (80 names exposed), the route table of the HTTP library reading strings that were freed when the route was added, and two database test files that free a block twice and pass or crash depending on which files share their test program
- docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md — written in Cycle 3 for request 022, a reading with nothing run: the five sites that write an enum's type line and their four rules, the three size functions that disagree, where construction, matching and the drop code take the payload's shape from, the fixed 32-byte result slot of `when`, what in the probe's IR depends on the enum's size, the MIR rules, and how the test runner forms its programs so that the suite can be run in parts (G-190..G-197); hypotheses H6 to H11, none run; the author's reading of what the repair has to change
- docs/analysis/general-review-2026-12/15-found-in-the-gate-reference-runs-2026-12-05.md — written in Cycle 3 by voice B alone, from the reference runs of the gate: the test runner loses the result of a test that prints without ending the line and still exits 0 (G-198, mechanism read in code, not confirmed on the program's raw output); three tests of the test library do not compile on v0.3.95 (G-199, cause not traced)
- docs/specs/25-DECORATORS.md — the decorator specification; section 8.2 says what `@repr`, `@packed` and `@flags` do since v0.3.92 and lists the known gaps (8.2.6)
- .rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md — layout defects recorded while v0.3.92 was written and not fixed (explicit discriminants, `@flags` of an imported module, `align_of`, `size_of` on the MIR path, and others)
- .rulebook/tasks/phase0y_enum-payload-reservation-matches-access/proposal.md and tasks.md — the task filed from the decision of Cycle 2. Item 1.4 of tasks.md states voice B's own reading of what the repair is: do not pass it to the other voices before they have proposed
- docs/patches/v0.3.93.md — what changed in the compiler after the experiment of Cycle 2: manifest errors, strict command-line options, tool lookup from a project folder; its last section lists the defects found and not repaired
- docs/patches/v0.3.94.md — the repair of the integer-literal width regression, the second full run (2105 files, 283 do not pass) and the eight files that got worse, one by one
- docs/patches/v0.3.95.md — `tml build` and `tml run` use the compiler's own parser by default; two older defects of `tml build` repaired (the default build of any program with two or more functions, and library output); what was not exercised
- llm-council/bench/2026-12-05-e1-results.md — complete record of experiment E1 (16 cold runs, commands, hashes, gates, scored predictions, restoration)
- llm-council/bench/2026-12-05-voice-b-predictions.md — voice B's predictions, recorded before each measurement, with outcomes (E1 and the parser repair). Parts 5 to 7 are for Cycle 3: the layouts derived for each enum shape before and after the repair, predictions 1 to 38, and the outcome of the ones the added baseline tested (the ones about the repaired compiler have no outcome yet). Part 8 is the prediction for reference batch A of the gate (39 to 49), with its outcome. Part 9 is the prediction for reference batch B (50 to 60), with its outcome. Part 10 is the prediction for reference batch C (61 to 71), with its outcome
- llm-council/bench/2026-12-05-cycle3-baseline.md — the baseline of Cycle 3: the two probes of Cycle 2 run again on the committed compiler (v0.3.95), three builds and three runs each, with the compiler's identity. The results are those of Cycle 2 and the IR differs only in the version string
- llm-council/bench/2026-12-05-cycle3-added-baseline.md — the added baseline of Cycle 3 (request 025), on the same binaries: three more drivers, nine enum cases (three controls, six affected shapes), every predicate and exit code of 27 runs, the type lines, the byte range of every field, the 63 loads and stores that end outside their object with their IR lines, the copies found in the IR stage by stage, what a read through a reference does, the first version of two drivers that `tml build` refused, and the voices' predictions of outputs 023 scored. About 48,000 characters: a read returns the first half (sections 1 to 6.1 and part of 6.2); the copies (6.3), the reference reads (6.4), the generator (6.5), the outputs (7) and the scored predictions (8) come after the cut, so ask voice B for one of those sections
- llm-council/bench/2026-12-05-cycle3-gate-reference-A.md — the reference run of the test gate before the repair, part A (request 026), on the same binaries: the cut of the suite into four parts by whole groups without `compiler-tml/tests/`, checked against the runner's own listing, with the filters of each part; the command and the outcome of part A (350 files: 306 pass, 43 do not, 1 has no outcome), by group, by program and file by file; what differs from the second full run; voice B's prediction scored. About 35,000 characters: a read returns sections 1 to 7 (result, identity, partition, command, outcome, programs, the files that do not pass); the members of every program (8), the comparison with the second full run (9), the predictions (10) and the limits (11) come after the cut
- llm-council/bench/2026-12-05-cycle3-gate-reference-B.md — the reference run of the test gate before the repair, part B (request 027), on the same binaries: `lib/core/tests/`, 804 files in 75 programs (757 pass, 47 do not, every file has an outcome); identity and inputs before and after, planned against observed programs, the outcome by group, by program and file by file; what differs from the second full run; voice B's prediction scored. About 47,000 characters: a read returns sections 1 to 8 (result, identity, programs planned and observed, command, rule and totals, by group, programs, the files that do not pass); the members of every program (9), the comparison with the second full run (10), the predictions (11) and the limits (12) come after the cut
- llm-council/bench/2026-12-05-cycle3-gate-reference-C.md — the reference run of the test gate before the repair, part C (request 028), on the same binaries: 17 modules of `lib/std/tests/`, `aio` to `http`, 397 files in 28 programs (341 pass, 56 do not, every file has an outcome; 38 of the 56 are crashes, 26 of them heap corruption); the sections of part B. About 36,000 characters: a read returns sections 1 to 8 and the first lines of the members of every program (9); the comparison with the second full run (10), the predictions (11) and the limits (12) come after the cut
- llm-council/active_judge/queue/007-reply.md — the parser repair: gates, changed files, build identity, measurements, deviations
- llm-council/active_judge/queue/008-reply.md — review of the parser repair: exact diff, old and repaired binaries on 86 manifests, findings, build-system scoping, what was not run, residual risks
- llm-council/active_judge/queue/011-reply.md — voice B's adversarial review of Question B with the code inspection. One statement there is weaker than the record: it calls the suite's use of the AST generator a hypothesis "not counted", while file 02, G-020, counts it (at least 1,997 of 2,007 test files)

Earlier analyses (written by models in 2026; treat as claims, not facts):
- docs/analysis/tooling-performance/01-measurements.md — July 2026 timings
- docs/analysis/tooling-performance/04-test-framework-performance.md — test aggregation, stdlib fast-path
- docs/analysis/compiler-internals/jit-execution-analysis.md — March 2026 scoring of VM / MIR interpreter / ORC JIT / incremental link
- docs/analysis/compiler-internals/single-binary-test-compilation.md — single-binary test design
- docs/analysis/architecture-performance-review/README.md and 02-test-speed-architecture.md — July 2026 architecture review
- docs/analysis/language-deep-review/09-consolidated-priorities.md — July 2026 priorities, tiers and the four decisions left with the owner (D1-D4)
- docs/analysis/language-deep-review/06-runtime-concurrency.md — runtime, panic and test-process facts
- docs/papers/llm-ir-debugging/sections/05-results.md — April 2026 usage data (test = 52.7% of tool calls, ~37 s each)

Plans and state:
- .rulebook/PLANS.md — project state as of July 2026
- .rulebook/tasks/phase0l_inprocess-parallel-tests-megabinary/proposal.md and tasks.md — the pending July plan for test speed
- docs/adr/ADR-009-memory-model-soundness.md — the memory-model decision and its same-day reversal
- scripts/known-failures.txt — catalogue of known failing tests

Code entry points (large files; a read shows only the first 24,000 characters, so ask voice B for a specific range instead):
- compiler/src/backend/lld_linker.cpp — linker lookup and command line
- compiler/src/backend/jit_engine.cpp — the existing ORC JIT engine (compiled out)
- compiler/src/testing/testing_compile.cpp — per-suite compile and link
- compiler/src/query/query_core.cpp — the AST/MIR gate
- compiler/runtime/core/essential.c — panic, watchdog, crash capture
- compiler/src/codegen/llvm/decl/enum.cpp — how the AST generator declares an enum and its instantiations (the reserved payload)
- compiler/src/codegen/llvm/expr/call_enum.cpp — how a variant is built (the field writes)
- compiler/src/codegen/llvm/control/when.cpp — how a variant is matched (the field reads)
- compiler/src/codegen/llvm/core/llvm_types.cpp and compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp — the rules that rebuild an enum's type from the registry
- compiler/src/codegen/mir_codegen.cpp — the enum rule of the MIR generator
- compiler/src/codegen/llvm/core/drop.cpp — the drop code of an enum, with its own table of field types
- compiler/src/testing/testing_discovery.cpp and compiler/src/testing/testing_coordinator.cpp — how the test runner finds the test files, groups them and cuts each group into programs

Cycle 1 (closed 2026-12-05; the owner's answers are in 00-compiled.md):
- llm-council/active_judge/docs/02-test-loop-decision.md — the decision on the test loop
- llm-council/active_judge/docs/03-next-cycle-plan.md — the plan for Cycle 2, the layout check (closed)
- llm-council/active_judge/docs/owner-pending-*.md — eleven recommendations; the "keep" and "defer" ones stand as written
- llm-council/STATUS.md — the cycles in plain language, with the table of decisions

Cycle 2 (closed 2026-12-05 at 10:18):
- llm-council/active_judge/docs/04-layout-experiment-preregistration.md — the protocol fixed before the run, with the predictions
- llm-council/active_judge/queue/018-reply.md — voice B's report of the run
- llm-council/active_judge/docs/05-layout-experiment-decision.md — the decision: a reproduced local defect, to be repaired where it is

Cycle 3 (opened 2026-12-05; the open cycle):
- llm-council/active_judge/docs/06-next-cycle-plan.md — the plan: the question, the voices and the sequence, the validation contract to lock before execution, the constraints and the completion criterion
- llm-council/bench/2026-12-05-cycle3-baseline.md — the "before" side of the validation, already measured on the committed compiler
- docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md and 12-layout-experiment-probes-2026-12-05.md — the defect with its IR lines (G-151, G-152), what was predicted and not run (G-153, hypotheses H3 to H5), and the probe programs
- .rulebook/tasks/phase0y_enum-payload-reservation-matches-access/tasks.md — the task: sites to verify (1.3), regression shapes (1.5), hypotheses H3 and H4 (1.6), matched validation (1.7) and the gate voice B will run (1.8). Item 1.4 is voice B's own reading of the repair: not for the other voices before they have proposed
- The enum rules in the code are the lines of "Code entry points" above that name an enum
- llm-council/active_judge/queue/022-reply.md — voice B's review before the repair: facts, hypotheses and recommendations (the boundary of the repair, the regression drivers, the gate in four parts, six requests proposed)
- docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md — the evidence of that review, with every line number
- llm-council/bench/2026-12-05-voice-b-predictions.md, parts 5 to 10 — the layouts derived from the code and the predictions, recorded before the runs they concern; an outcome section follows each of parts 7 to 10
- llm-council/active_judge/outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md and 024-jev-enum-repair-boundary.json — the voices' choice of repair with their predictions, and Jev's probabilities
- llm-council/active_judge/queue/025-reply.md — voice B's report of the added baseline: result table, IR evidence, thresholds applied, predictions scored with the disagreements kept, artifacts, requests proposed
- llm-council/bench/2026-12-05-cycle3-added-baseline.md — the complete record of that baseline
- llm-council/active_judge/queue/026-reply.md — voice B's report of reference batch A of the gate: identity, the partition and its reconciliation, the outcome by status and file, the file with no outcome, the comparison with the second full run, predictions scored, thresholds applied, requests proposed
- llm-council/bench/2026-12-05-cycle3-gate-reference-A.md — the complete record of that batch
- llm-council/active_judge/queue/027-reply.md — voice B's report of reference batch B of the gate: identity, command, planned against observed programs, the outcome by status and file, the reconciliation with the runner's totals, the comparison with the second full run, predictions scored, deviations, remaining gates
- llm-council/bench/2026-12-05-cycle3-gate-reference-B.md — the complete record of that batch
- llm-council/active_judge/queue/028-reply.md — voice B's report of reference batch C of the gate: identity, command, planned against observed programs, the outcome by status and file, the reconciliation with the runner's totals, the comparison with the second full run, predictions scored, deviations, the local commit of the council's records, remaining gates
- llm-council/bench/2026-12-05-cycle3-gate-reference-C.md — the complete record of that batch; part D is not run

Method:
- llm-council/README.md — how this structure works, with the lessons of Cycle 1
