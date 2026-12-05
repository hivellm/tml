# 05 — A silent regression behind the per-file cost

**Question this file answers:** why does every test file spend seconds
re-reading the standard library, and why do test runs of 32 files or more fail
today?

**Short answer.** Since 2026-07-20 the compiler cannot read the project's own
`tml.toml`, and it does not say so. Two things follow. It no longer keeps
library code in memory between uses, so it re-reads all of it dozens of times
per test file. And the batch mode for large runs, switched on two days earlier,
lost every library function.

**Status.** Confirmed by experiment on 2026-12-05 (E1, end of this file). With
the five comment lines moved to the top of `tml.toml` and nothing else changed,
the same compiler keeps library code in memory again, the batch mode gets every
library function back, and test files compile 28 to 45% faster. One expectation
failed: the batch mode, once it works, is slower than not using it on a 33-file
suite (G-085). The manifest was put back after the experiment. The same day
the manifest reader itself was repaired in the working tree, uncommitted (see
"The repair" near the end of this file): with `tml.toml` untouched, the checks
give the same counts as E1. A review of the repair followed and found nothing
that prevents keeping it ("Review of the repair").

Labels as in file 01: **MEASURED** (today's logs in `.sandbox/perf_*` and
`.sandbox/e1_*`), **READ-IN-CODE**, **DOC**, **INFERRED**.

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

**Run in isolation on 2026-12-05.** Fifteen unit tests now exercise the parser
directly. With the old code 13 of them fail, the exact text of the root
manifest among them (see "The repair").

**Confidence.** High. E1 changed only the position of those five lines and
every symptom of G-081 to G-083 went away.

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

**Impact (MEASURED in E1).** With the cache working, each module is parsed once
(50 parses, then 1,591 reuses, for the tiny file). The time from the start of
compilation to the end of IR generation fell from 9.3 s to 4.8 s for the tiny
file and from 15.7 s to 10.5 s for the JSON file: 4.5 s and 5.3 s saved, close
to the 4.7 s estimated above for the tiny file and less than the 7.3 s
estimated for the JSON file.

**Confidence.** High.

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

- MEASURED in E1, same suite and same compiler with the comment lines moved:
  "Deferred bodies captured: 3265 methods, 1833 funcs; skipped: 0", 33 tests,
  33 passed, no compile error.

**Not done.** A full run was not measured. The one full run that was started
today, by mistake and in the broken state, crashed after 56 seconds (G-086).

**Confidence.** High. G-080 is the cause.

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

## G-085 — Once repaired, the batch mode is slower than not using it

**Evidence (MEASURED in E1).** Comment lines moved, `--suite=core/str`, 33
files, the same 33 tests passing in both runs:

| | Whole run | Preparation step | The 33 files after it |
|---|---|---|---|
| Batch mode on | 81.1 s | 37.8 s | 40.0 s |
| Batch mode off | 53.3 s | none | 50.2 s |

**Evidence (READ-IN-CODE).** The batch mode switches itself on from 32 files
(`compiler/src/testing/testing_compile_parallel.cpp:78-95`), and its
preparation step is repeated in every run because its result cannot be saved
(file 01, G-011).

**Impact.** At the size where it switches on by default, the batch mode spends
38 seconds to save 10. INFERRED: if the saving stays at about 0.3 s per file,
it pays for itself only from about 120 files in one run. That was not measured.

The 0.6 s per file reported in file 01 (G-011) for the batch mode was an
effect of the fault, not of the design: the files were quick because the
library code was missing from them. With the code present, the first file takes
4.4 s.

**Not done.** Larger suites and the full run. Each figure is one observation.

**Confidence.** High that on is slower than off at 33 files (28 s apart).
Low for the break-even estimate.

---

## G-086 — `tml test` drops options it does not know; `--help` runs everything

**Evidence.**
- READ-IN-CODE: an argument that starts with `--` and matches no known option
  is ignored without a message
  (`compiler/src/cli/commands/cmd_test.cpp:188-190`). `--help` is not a known
  option of `tml test`.
- MEASURED: `tml test --help`, typed during E1 to read the option list, started
  the full run: 2,085 tests, 175 suites to compile, batch mode on.
- MEASURED: that full run, in today's broken state, ended with a segmentation
  fault 56 seconds after it started, before printing any result.

**Impact.** A mistyped option silently runs something else, up to everything.
And the one full run started today did not finish. Its cause was not
investigated; the batch mode without library functions (G-083) is the obvious
suspect, not a finding.

**Confidence.** High for the first two points. One observation for the crash.

---

## G-087 — The manifest reader accepts a line with an empty key

Found on 2026-12-05 while reviewing the repair (see "Review of the repair").
It is older than the repair and not caused by it.

**Evidence (MEASURED).** A manifest line that starts with `=`, such as
`= "x"`, is read without complaint by the reader as it was and by the repaired
one. Under `[dependencies]`, `= "9.9"` registers a dependency with an empty
name: `tml update` prints `skip:  9.9 (registry not available)`.

**Impact.** Small. A mistyped line in a manifest is accepted instead of
reported. With the repair, such a line is also reached when it follows a block
of comment lines; before, that case was rejected only by accident of the
comment defect.

**Confidence.** High; four sample manifests, both binaries.

---

## What this does and does not explain

- It does not explain the July figures. The 62-minute full run and the
  factor of two between the debug and the optimised compiler were recorded on
  2026-07-17, before the change.
- It does explain part of every number in file 01, all taken today, and the
  failures of the 33-file suite.
- It is not the linker and it is not the absence of a VM. It is a parser that
  stops at the second comment line.
- It is not the whole cost either. With the fault removed, the smallest test
  file still takes 8 seconds: about 1.8 s before any compilation starts and
  about 4.8 s from the start of compilation to the end of IR generation. 98%
  of the IR produced for that file is library code, produced again for each
  test file (file 01, G-009); how the 4.8 s divide was not measured again.
  That part is untouched by the repair, and the batch mode does not remove it
  (G-085).

---

## Experiment E1 (run on 2026-12-05, 02:55 to 03:15)

No compiler build. One tracked file was edited and then restored: the five
comment lines of the root `tml.toml` were moved to the top of the file, where
the parser handles consecutive comments (`build_config.cpp:825-831, 915-920`).
Nothing was added or removed. Every run was cold, and both columns were
measured in the same session with the same compiler and options.

| What was compared | Manifest as it is | Comment lines moved | Predicted before the run | Outcome |
|---|---|---|---|---|
| Library code reused from memory, tiny file | 0 times | 1,591 times | more than 0 | confirmed |
| Batch mode: library functions captured | 0 | 3,265 methods, 1,833 functions | over 3,000 methods | confirmed |
| `--suite=core/str`, batch mode on | 2 of 33 pass, 24 compile errors | 33 of 33 pass, no error | at most 2 errors | confirmed |
| Tiny file, batch mode off (median of 3) | 12.6 s | 8.0 s | 5.8-7.6 s | faster, by less than predicted |
| `json.test.tml`, batch mode off | 19.1 s | 13.8 s | 8.0-10.5 s | faster, by less than predicted |
| `--suite=std/json` (23 files), batch mode off | 108.1 s | 59.4 s | 50-75 s | confirmed |
| `--suite=core/str` (33 files), batch mode off | 94.0 s | 53.3 s | 70-110 s | faster than predicted |
| `--suite=core/str`, batch mode on against off | not comparable | on 81.1 s, off 53.3 s | on 20-45% faster | wrong: on is 52% slower |

The threshold agreed before the run for the tiny file was a median under 8.0 s.
The median was 8.02 s, so by that rule the speed claim for the tiny file is
"not decided", although every one of the three pairs improved by a third.

Only the tiny file was measured three times; the other rows are one
observation each. The fresh "as it is" figures are slower than the same
commands earlier the same night (file 01); only the pairs above are compared.

The complete record (every observation, commands, hashes, what was restored and
how) is `llm-council/bench/2026-12-05-e1-results.md`. Predictions were recorded
before the run in `llm-council/bench/2026-12-05-voice-b-predictions.md` (part 2) and
`llm-council/active_judge/outputs/004-e1-independent-predictions-*.md`.

After the experiment the manifest and every cache file were put back exactly
as they were, and checked.

---

## The repair (2026-12-05, 03:19 to 03:48)

Asked for by the judge of the council cycle after E1 (request 007), with a
one-hour limit. The change is in the working tree, uncommitted, for the owner
to review. `tml.toml` was not touched.

**What changed.**
- The manifest reader now skips any number of comment lines in a row
  (`SimpleTomlParser::skip_comment` in
  `compiler/src/cli/builder/build_config.cpp`: six lines added, one removed).
  All 28 places that call it were read.
- A new test file, `compiler/tests/cli/manifest_parser_test.cpp`, with 15
  cases; one of them is the exact text of the root `tml.toml`.
- In the test section of `compiler/CMakeLists.txt`, 24 lines: a small separate
  test program for that file (`tml_manifest_tests`), and nine lines without
  which no C++ test can be configured with the default toolchain (file 06).

**What was checked (MEASURED).** The "as it was" column comes from three
places: for the unit tests, the test program built with the old function body;
for the next two rows, the compiler binary E1 used, archived before the rebuild
and put back for a few seconds; for the last three rows, E1's own results.

| Check | Reader as it was | Reader repaired |
|---|---|---|
| The 15 new unit tests | 2 pass, 13 fail | 15 pass |
| 14 sample manifests through `tml update` | 2 are read, 12 are not | 14 are read |
| `tml update` at the root (it only loads `tml.toml`) | "Could not parse tml.toml", exit 1 | exit 0 |
| `--suite=core/str`, batch mode on, `tml.toml` as it is | 2 of 33 pass, 24 compile errors | 33 of 33 pass, in two runs |
| Batch mode: library functions captured | 0 | 3,265 methods, 1,833 functions |
| Library code reused from memory, tiny file | 0 times | 1,591 times |

The right-hand counts are the same ones E1 measured with the comment lines
moved.

**Corrected by the tests.** Between two keys, or before the next section
header, the defect starts at two comment lines in a row, not three: the
two-line case also fails with the old reader. Directly after a section header
the old reader coped with two lines and failed from three (established in the
review below; an earlier version of this paragraph said two for both
positions). A single comment line, and comments inside an array, always
worked. Of the seven `tml.toml` files tracked in the repository, the root one
is the only one the old reader fails to read.

**Not done.**
- A manifest that cannot be read is still silent (G-084). The request did not
  cover it.
- No speed figure was taken for this patch. The E1 times belong to the comment
  relocation. For the record, the two `core/str` runs took 81.3 s and 81.8 s
  and the two tiny-file runs 8.0 s and 8.1 s, one observation each.
- The existing C++ test program was not run: it does not build (file 06).
- Nothing above 33 files was run.

**Seen on the way (MEASURED).** Every compiler build ends with "SKIP ir-diff
(build failed, non-fatal)". The project's own `ir-diff` tool does not compile:
the compiler produces invalid code for it (`load %struct.Str`, unresolved
`Str::duplicate`). The old binary fails the same way, so it is not an effect
of the repair. The build script discards the error text.

**Left on the machine.** The debug compiler was rebuilt, so test programs
cached for the previous binary were rebuilt on first use. The binaries and
caches from before the rebuild are archived in `.sandbox/`
(`r007_prefix_bin.tar`, `r007_prefix_cache.tar`). The complete account is
`llm-council/active_judge/queue/007-reply.md`.

---

## Review of the repair (2026-12-05, 03:51 to 04:10)

Asked for by the judge (request 008): review only, no code change, no build.
Two readers: a reviewer agent that was given the three files and none of the
conclusions above, and the author of the repair, with a run of the old and the
repaired compiler on the same inputs. The complete account is
`llm-council/active_judge/queue/008-reply.md`.

**The reader (MEASURED).** 86 sample manifests went through `tml update` with
both binaries. The command only loads the manifest and prints one line per
dependency, so the names and versions that were read are visible.

| Outcome | Manifests |
|---|---|
| Both read it, with the same output | 41 |
| Both read it, with different output | 0 |
| Both reject it | 13 |
| The old reader rejects it, the repaired one reads it | 32 |
| The old reader reads it, the repaired one rejects it | 0 |

All 32 contain a block of comment lines longer than the old reader coped
with. Broken manifests (a missing `=`, an unterminated string or array, a
stray line of text) are rejected by both, with or without comment lines in
front. A `#` inside quotes is kept as text by both. Neither reader of the code
found a way for the new loop to consume anything other than comment text and
blank space.

**Found; nothing that prevents keeping the repair.**
- The reader accepts a line with an empty key (G-087). Older than the repair.
- The 15 unit tests do not cover a `#` inside quotes, broken manifests, a
  comment on a section-header line, or the `[lib]`, `[[bin]]`, `[build]` and
  `[native-deps]` sections. The run above covers them once; nothing permanent
  does.
- Nothing runs the new tests automatically: they are not registered with
  CTest, not part of `tml_tests`, not seen by the pre-push hook, and CI builds
  with the tests switched off (file 06).
- Two build workarounds reach further than their comments say: the lines that
  declare the older C++ standards apply to the whole `compiler/` directory,
  and the extra link library is tied to Windows where it should be tied to the
  Zig toolchain. Neither changes the default build, which does not process the
  test section at all.

**Still not run.** The existing C++ tests; any test run above 33 files; other
commands that use the workspace now that the manifest can be read again.

---

## What is for the owner to decide

1. Accept the repair above (commit it). With it in, moving the comment lines in
   `tml.toml` is not needed. The review lists a small follow-up to apply first:
   a few more test cases, and three corrections to the build lines.
2. Make a manifest that cannot be read an error with a message. The reader is
   repaired; the silence is not (G-084).
3. The batch mode's default. It now works but costs more than it saves at the
   size where it switches on (G-085). Raising the threshold or switching the
   default off needs one measurement on a large run first.
4. Make `tml test` refuse unknown options and answer `--help` (G-086).
5. What to do with the C++ unit tests (file 06). Until something runs them,
   the new tests for the reader protect nothing.
6. Make the reader reject a line with an empty key (G-087). Small.
