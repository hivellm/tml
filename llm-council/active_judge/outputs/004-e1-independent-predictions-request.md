# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It has been idle since 2026-07-23, at
v0.3.90, in the middle of a stabilisation effort ("ERA 0").

## This debate

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the debate recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Prediction phase only, not second cross-critique. New B code/log evidence identifies manifest parser regression; see attachment. Assess proposed bounded E1 independently, without other voices' answers. E1 moves existing consecutive root tml.toml comments to parser-safe position, same debug binary, then restores exact original text. Compare fresh original versus repaired manifest on same machine, inputs, flags and thread counts: tiny int_literal_inference, json.test.tml, std/json with fast-path off; core/str with fast-path off/on in both manifest states if safely feasible. Measure wall time including bootstrap, IR-generation time, discovery/cache hits, captured bodies, compile errors, executed test IDs and outcomes. Verify cold via incremental/object logs, not --no-cache alone. Fast-path deletes obj_cache; authorization requires safe preservation/restoration of cache artifacts only in .sandbox, no repository copy or loss of preexisting caches. Budget at most one hour; prioritize causal and correctness comparison over broad matrix. Proposed interpretation gates: discovery restored plus bodies >0 supports parser/cache mechanism; disappearance of identified undefined-value errors supports correctness repair, but full test-ID/outcome comparison required; tiny repaired cold wall <8 s supports practical speed claim, >=9.5 s contradicts B's prediction, intervening range inconclusive; repaired core/str on must reduce total wall at least 25% versus repaired off with matching test IDs/outcomes to qualify fast-path speed recommendation. Thresholds are proposed decision rules, not measurements. Record your own predictions for mechanism, correctness, timing ratios/ranges, and explicit falsifiers before results. Flag any necessary protocol correction, cheapest sufficient subset and accepted risk. Distinguish facts, hypotheses, recommendations. Do not treat old timing baselines as matched controls or prior post-run predictions as prospective. Answer <=10000 characters.

---

# Attachment: docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md

# 05 — A silent regression behind the per-file cost

**Question this file answers:** why does every test file spend seconds
re-reading the standard library, and why do test runs of 32 files or more fail
today?

**Short answer.** Since 2026-07-20 the compiler cannot read the project's own
`tml.toml`, and it does not say so. Two things follow. It no longer keeps
library code in memory between uses, so it re-reads all of it dozens of times
per test file. And the batch mode for large runs, switched on two days earlier,
lost every library function.

**Status.** The mechanism is read in the code and matches today's logs line by
line. The repair has not been run yet: experiment E1 at the end of this file
either confirms or refutes it in about ten minutes, without rebuilding the
compiler.

Labels as in file 01: **MEASURED** (today's logs in `.sandbox/perf_*`),
**READ-IN-CODE**, **DOC**, **INFERRED**.

---

## G-080 — The root manifest fails to parse, without a message

**Evidence (READ-IN-CODE, git).**
- The root `tml.toml` has five consecutive comment lines between the keys of
  `[package]` and the `[workspace]` header. They were placed there by commit
  `1683ae1b` (2026-07-20 06:16), which moved them out of the `members` array,
  where the previous commit (`4fc9d99e`, 06:02) had put them and where they made
  the parser loop forever.
- `SimpleTomlParser::parse_package_section`
  (`compiler/src/cli/builder/build_config.cpp:423-478`) skips one comment line
  at the end of each pass and one at the start of the next. With two or more
  comment lines in a row it then reads an empty key, finds `#` where it expects
  `=`, records "Expected '=' after key" and returns nothing.
- `SimpleTomlParser::parse` gives up on the whole file when a section fails
  (lines 873-876). The error text is stored and never printed.
- `PackageRegistry::load_impl`
  (`compiler/src/package/package_registry.cpp:81-91`) returns with no packages
  when the root manifest does not load.
- The check that commit `1683ae1b` ran was: a probe manifest with a comment
  inside an array, a type-check of `lib/std`, 14 tests of `core/hash`, and the
  list of suites. None of them depends on the workspace being found.

**Not done.** The parser was traced by reading, not run in isolation.

**Confidence.** High for the code path. The link to today's symptoms is
G-081 to G-083.

---

## G-081 — Without a workspace, library code is no longer kept in memory

**Evidence.**
- READ-IN-CODE: both in-process caches accept a module only if the workspace
  knows its package: `GlobalASTCache::should_cache`
  (`compiler/src/codegen/llvm/core/generate_cache.cpp:80-89`) and
  `GlobalModuleCache::should_cache` (`compiler/src/types/module.cpp:526-539`).
  With no packages registered the answer is "no" for every `core`, `std` and
  `test` module, and `GlobalASTCache::put` drops what it is given (lines
  47-58).
- MEASURED: three debug-level logs of cold single-file runs contain 184 lines
  "Not in local impls, searching 63 modules" and not one "AST cache hit" line.

**Confidence.** High.

---

## G-082 — Each lookup re-reads the whole library: about 4 of 11 seconds

**Evidence.**
- READ-IN-CODE: when a method of a library type is not among the file's own
  implementations, the generator walks every module and needs each module's
  parsed form. It takes it from the cache if the cache accepts the module;
  otherwise it lexes and parses the module's source again
  (`compiler/src/codegen/llvm/core/generic_instantiate_impl.cpp:813-882`).
  The same get-or-parse pattern appears 28 times in 8 code-generation files.
- MEASURED, tiny test file (`int_literal_inference.test.tml`): 54 such lookups
  over 63 modules, about 86 ms each, 4,660 ms in total. The whole run is
  10.7-12.1 s.
- MEASURED, `lib/std/tests/json/json.test.tml`: 7,294 ms of lookups in a
  15.6 s run.

**Impact (INFERRED).** With the cache working, only the first lookup parses.
The expected saving is about 4 s for the tiny file and about 7 s for the JSON
file, and more in a suite, where all files of one process share the cache.

**Confidence.** High that the time is spent there today. The size of the saving
is a prediction until E1 runs.

---

## G-083 — The batch mode for large runs lost every library function

**Evidence.**
- DOC: the "shared-stdlib fast-path" was switched on on 2026-07-18 (commit
  `0f56cdd0`), on by default for runs of 32 files or more. Its recorded check
  with the fast-path on: `core/str` 33 of 33, `std/json` 23 of 23
  (`docs/analysis/tooling-performance/04-test-framework-performance.md:10`).
- READ-IN-CODE: the fast-path keeps the body of a library function only for
  modules the in-process cache accepts
  (`compiler/src/codegen/llvm/core/generate_support.cpp:771-817`).
- MEASURED: every fast-path start today logs "Deferred bodies captured: 0
  methods, 0 funcs; skipped (not AST-cached): 3283 methods, 1881 funcs across
  187 modules".
- MEASURED: `--suite=core/str` today, fast-path on by default: 33 tests, 2
  passed, 31 failed, 24 compile errors, every one "use of undefined value" for
  a library function. Two runs, 53.1 s and 52.4 s.

**Impact.** Any run of 32 files or more, the full run included, is compiled
against a state with no library function in it. Small runs stay below the
threshold and pass, which is why this went unseen.

**Not done.** The full run was not executed today.

**Confidence.** High for the two measurements and for the difference from the
July record. That G-080 is the cause is what E1 tests.

---

## G-084 — Three places where a failure stays quiet

**Evidence (READ-IN-CODE).**
- A manifest that fails to parse is treated as "no manifest" (G-080).
- `tml cache invalidate <file>` edits `incr/incr.bin`
  (`compiler/src/cli/commands/cmd_cache.cpp:663`). The compiler writes
  `incr.<hash>.bin` and deletes the old name
  (`compiler/src/query/query_incr.cpp:844-857`). The command reports success
  and leaves the incremental cache untouched.
- `tml test --no-cache` copies the flag into the compile settings
  (`compiler/src/testing/testing_coordinator.cpp:816, 1330`), and nothing reads
  it there. Only the result cache is skipped.

**Impact.** Each of these tells the user that something was done when it was
not. Together with file 04 (G-064: the test job in CI is switched off) they
explain how a change on 2026-07-20 could cost seconds on every test file and
break large runs for the remaining week of work without anyone being told.

**Confidence.** High; not executed.

---

## What this does and does not explain

- It does not explain the July figures. The 62-minute full run and the
  factor of two between the debug and the optimised compiler were recorded on
  2026-07-17, before the change.
- It does explain part of every number in file 01, all taken today, and the
  failures of the 33-file suite.
- It is not the linker and it is not the absence of a VM. It is a parser that
  stops at the second comment line.

---

## Experiment E1 (not yet run)

No compiler build. One tracked file is edited and then restored: the five
comment lines of the root `tml.toml` move to the top of the file, where the
parser handles consecutive comments (`build_config.cpp:825-831, 915-920`).

| Run (same debug compiler, cold) | Today | Predicted after the edit | The prediction is wrong if |
|---|---|---|---|
| Fast-path start: bodies captured | 0 | over 3,000 methods | still 0 |
| `--suite=core/str`, fast-path on: compile errors | 24 | at most 2 | 10 or more "undefined value" errors |
| Tiny file, fast-path off | 10.7-12.1 s | 5.8-7.6 s | 9.5 s or more |
| `json.test.tml`, fast-path off | 15.6 s | 8.0-10.5 s | |
| `--suite=std/json`, fast-path off | 107.0 s | 50-75 s | |
| `--suite=core/str`: fast-path on against off | not comparable today | on is 20-45% faster | under 10% faster |

Predictions were recorded before the run in
`llm-council/bench/2026-12-05-voice-b-predictions.md` (part 2).

Keeping the edit, and fixing the parser so that a manifest it cannot read is an
error, are changes to the repository and are for the owner to decide.
