# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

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

Propose smallest runner-local outcome-accounting repair. Answer independently, at most 10000 characters. Label claims FACT with source, HYPOTHESIS, or RECOMMENDATION. Attached file 26 supplies factual dossier; B1 preparation supplies exact fixtures. No B implementation proposal supplied. Known options: conservatively invalidate file passes from abnormal processes; preserve parsed file outcomes but record independent process/suite failure that blocks successful command and cache; propose narrower alternative if sound. Specify exact contract for complete/partial/absent results with normal/abnormal exit, already-reported files, never-started files, retries, status 99, fail-fast cancellation, cache, JSON/JUnit and command exit. Distinguish entry return code from raw process status. Address retry_ok: B1 oracle calls recovered file passed after initial status 3; decide whether original process failure must remain independently visible and block aggregate success. Do not silently rewrite this oracle or erase attempt evidence. Explain smallest necessary patch boundary versus explicitly deferred paths, including --unified. Recommend permanent regression seam and cheapest matched real-runner experiment using unchanged and patched runner, same machine/fixture binaries/inputs/fixed pacing. Name metrics, proposed thresholds, controls, disconfirming evidence and risks; predictions will be locked separately after B verifies feasibility. Each code/experiment request must fit one hour. Constraints: W0 pacing, enum patch, libraries, warning policy, limits, watchdog and handle lifetime untouched; no W2, commit, push, worktree, repository copies or destructive git operations; scratch only .sandbox/; compiler builds only scripts\build.bat; compiler-tml/ frozen; never read .env. Missing outcome never pass; pass after caught heap corruption clears nothing. W0 and historical enum gates remain open. Owner directs execution of council repair tasks, not redesign or gate relaxation.

---

# Attachment: docs/analysis/general-review-2026-12/26-how-the-runner-decides-pass-or-fail-2026-12-06.md

# 26 — How the test runner decides pass or fail

**Question this file answers:** when a test program ends, how does `tml test`
turn what the program printed and its exit status into the result of each
test file, the console summary, the JSON and JUnit reports, the result cache,
and the exit status of `tml test` itself? Written for Cycle 7 of the council
(`llm-council/active_judge/docs/14-next-cycle-plan.md`), whose question is the
smallest change to the runner after which a program that ends badly or
reports nothing is never counted as passed. Facts only: this file holds no
proposal on purpose.

**Short answer.** The runner reads a program's result lines only after the
program has ended, and reads its exit status only when a started file has no
result line. One result line decides a file: the status of a program whose
files all reported is never read (G-217); a program that writes no result line
and ends with 0 has every file counted as passed (G-220); a file left without a
result after an end with 0 is counted nowhere, shown as "Skipped", and
`tml test` can still exit 0 (G-198). The report carries a program's exit status
in one case only (G-221). Found while reading for this file, none reproduced: a
run stopped at the first failure, the default, saves the suites it never
started as passed with zero files, and the next run skips them (G-222); a false
pass is saved as passed and the next run skips the program (G-223); the JUnit
report writes a file counted nowhere as a passing test (G-224).

**How this was done.** Read on 2026-12-06 in the working tree of v0.3.96, which
holds the uncommitted runner change of Cycle 5; line numbers are the working
tree's. That change touches no classification line: its diff removes two lines
only, the record that starts a program and the 5 ms sleep. In the committed
file, lines 539 to 824 of the coordinator are 151 lower and lines after 904 are
221 lower. A helper drew the map; the author read sections 3 to 7 and the new
findings again in the source; the line references of sections 1, 2, 8 and 9 are
the helper's. Labels: **CODE** (read in source), **MEASURED**, **INFERRED**,
**NOT MEASURED**. Paths are under `compiler/src/testing/` unless given;
"coordinator" is `testing_coordinator.cpp`.

---

## 1. What a result belongs to

- CODE. A result belongs to a test *file*, not to a `@test` function. Each file
  is one slot in the suite's result list (coordinator 160-175). The program
  calls one generated entry per file; it runs the file's `@test` functions and
  stops at the first that returns non-zero (`compiler/src/codegen/mir_codegen.cpp`
  794-798; AST path `compiler/src/codegen/llvm/core/generate_entry.cpp` 682-688).
- CODE. Files per program: up to 25 by default, 1 with `--no-suite` or coverage
  (`compiler/src/cli/commands/cmd_test.cpp` 186). A program runs all its files
  in one start (`--run-all`); `run_all_mode` is true and no option changes it
  (`compiler/include/testing/testing_coordinator.hpp` 60).
- CODE. Per file the runner keeps `passed` (false at the start), `exit_code`
  (0), `error` (empty) and `duration_us` (0); per suite `test_count` (the number
  of files), `passed`, `failed`, `crashed`, `compile_ok` and `cached` (header
  82-123). No per-file "crashed" or "timed out" flag, no per-suite exit status.
  The run's `timed_out` and `skipped` totals are never assigned.

## 2. What a program writes

- CODE. Per file, a start line, then a pass line or a fail line; at the end a
  suite-end line; then the program returns 1 if a file failed, else 0
  (`testing_dispatcher_gen.cpp` 540-612, 647-652). The fail line's `exit_code`
  is the return value of the file's entry, not a process status (588-590). The
  suite-end line's `crashed` is always 0 (605); the coordinator ignores the
  suite lines (620).
- CODE. The coordinator also understands crash, timeout, skip, output and
  coverage lines (`testing_protocol.cpp` 563-670), but nothing writes them: no
  emitter exists in the generated code or the runtime. Its branches for crash
  and timeout lines are never reached by a real program.
- CODE. The in-program limit ends the process with status 99
  (`compiler/runtime/core/essential.c` 1277; 100 ms per test, G-201). An AST-path
  `@should_panic` test that does not panic ends the process with status 1 after
  its start line (`generate_entry.cpp` 636-639).
- CODE. Lines are read only after the program has ended (coordinator 497); a
  line that does not parse is skipped (559-562).

## 3. The whole-file run

CODE, coordinator 547-682. The set of resolved files starts with the files that
failed to compile (548). A pass line marks its file passed (`passed++`); a fail
line marks it failed with the line's `exit_code` (`failed++`). Then, with an
abnormal end meaning any status other than 0 (631-632):

| Status | Every file has a result | Some files have one | No file has one |
|---|---|---|---|
| 0 | the lines decide | the others keep their initial values and are in no counter (G-198) | every file passed, a started one included (G-220); with a file that failed to compile: as in the middle column |
| not 0 | the lines decide; the status is not read (G-217) | branch A | branch A |

Branch A (633-675), for each file without a result:

- Started (a start line, no result): the offender. Status 99: failed, error
  "[X002] TIMEOUT: test exceeded 10000ms limit — killed" (the runner's option,
  not the program's 100 ms, G-201). Any other status: crashed, error
  "[X003] CRASH: " plus all the program wrote on standard error, or "Process
  crashed with exit code N" if it wrote none. `exit_code` stays 0 (G-221).
  Every started file without a result is classed so, not only the first.
- Not started, run not stopping: queued to run alone (section 4).
- Not started, run stopping: "NOT RUN", failed for 99, crashed otherwise.

Further:

- CODE. The `timed_out` arm of these tests is never true: the status comes from
  `wait(100 ms)` called after `is_done()` has seen the end (497, 510), and
  `wait` sets `timed_out` only while the process runs (`testing_process.cpp`
  382-407). The per-program limit set at 358-379 (the per-test option times
  the files plus 2 s, or plus 1 s for one file; at most 60 s per file) is used
  only by the argument-free `wait()`, which the coordinator never calls (G-200).
- CODE. A passed file slower than the per-test option gets the error
  "SLOW: ..." and stays passed (684-695).

## 4. The second chance: a file run alone

- CODE. Only from branch A, for files never started, while the run is not
  stopping (658-662); at most once per run, since the one-file path never
  queues (696-785). It runs with `--test-index=N`.
- CODE, 700-785. Any pass or fail line decides and the status is then not read
  (G-217, one-file form). With no result line: a status other than 0, 99
  included, gives crashed, `exit_code` = the status, error "[X003] " plus
  standard error (768-779), the only place where a process status reaches the
  report; status 0 gives passed (780-784; G-220, one-file form). The line's
  index is not checked against the file.
- CODE. The result goes into the same slot and the counters add (700, 789);
  branch A had left those files uncounted, so nothing is counted twice.

## 5. Stopping at the first failure (the default)

- CODE. `fail_fast` is on by default (`cmd_test.hpp` 176); off with
  `--no-fail-fast` and in coverage (`cmd_test.cpp` 197). The run is set to stop
  by a fail line (587-590; one file 731-734), by crash or timeout lines (never
  written), by a one-file run with no result and a status other than 0
  (776-779), by any suite with `failed > 0` (793), and by compile errors
  (1694-1696). A crash classed in branch A does not stop it; a one-file crash
  does. The comment at 791-792 says crashes never stop the run.
- CODE. After a status-99 offender its siblings are queued (661) before 793
  stops the loop, so they never start: initial values, no counter, "Skipped".
- CODE. On stop, running programs are killed and their output is not read
  (907-911). Then every suite that compiled, has no execution time and has no
  file with a sign of execution gets its file list emptied and `test_count = 0`
  (913-930).

## 6. What leaves the runner

**The exit status of `tml test`.** CODE: 1 if `failed`, `crashed` or
`compilation_errors` is above 0, else 0 (`cmd_test.cpp` 257); 1 on an argument
error. Files counted nowhere and the stop flag do not change it. MEASURED (B1):
1 in all nine runs, from the one crash. INFERRED: it is 0 when every failure of
a run is of the G-217, G-220 or G-198 kind.

**The console summary** (`testing_reporter.cpp` 104-148). CODE: "Tests" is the
sum of `test_count`; then "Passed", "Failed", "Crashed", "Timeout" (never set);
"Skipped" = tests − passed − failed − crashed, where files counted nowhere
appear; "ABORTED" when the run stopped. The failure details (150-193) list a
file only if it is not passed and shows a sign of execution (duration, exit
code, error): files counted nowhere are never listed. MEASURED (B1): "Tests: 6,
Passed: 5, Crashed: 1"; the three false passes look like real ones.

**The JSON report** (`--output=json:<path>`, 287-333). CODE: one line per
suite: name, group, passed, failed, crashed, compile_ok, cached, compile error;
per file: name, passed, exit_code, duration_us, error if any. No `test_count`,
no process status. A file's `exit_code` is the fail line's entry value, the
status of a one-file run without a result, or 0 (G-221). Written only without
`--quiet` (`cmd_test.cpp` 208-244).

**The JUnit report** (`--output=junit:<path>`, 365-435). CODE: per suite
`tests` = `test_count`, `failures` = failed, `errors` = crashed, `skipped`
computed; the root's `skipped` is the never-set total (0). A file not passed,
with `exit_code` 0 and no error, gets no failure element (G-224); a crash with
`exit_code` 0 is written as "Test assertion failed".

## 7. The result cache

- CODE. `build/debug/cache/tests.json`, one entry per suite (coordinator
  1402-1403; fields `testing_test_cache.cpp` 441-454). `all_passed` =
  `compile_ok && failed == 0 && crashed == 0 && passed == test_count`
  (1502-1503). Written after execution by `update_cache_entries` (1539, 1712),
  whose save (1516) does not depend on `--no-cache`: the cache is always loaded
  first (1257-1282) and `--no-cache` only stops it from skipping work.
- CODE. A later run skips a suite whose entry is `all_passed`, with the same
  flag hash (coverage and files per program only, `testing_test_cache.cpp`
  745-754) and the same source hashes (493-519): it builds the result from the
  entry, with no file list and `crashed = 0`, and logs "is cached (passed,
  skipping)" (1321-1343). A new compiler hash invalidates every entry
  (1274-1280). Coverage runs re-run cached suites (1325-1329).
- CODE. A suite with a file counted nowhere is not `all_passed`: it runs again.

## 8. Other paths

- CODE. Launch failure: "[X004] Failed to launch subprocess" (446-459). A file
  that failed to compile: failed and resolved (176-187); a suite that failed to
  compile adds its `test_count` to failed (1750-1752). A suite that fails at
  link stage is split into one program per file (1636-1678).
- CODE. `--unified` (off by default, 1023-1234): one program for all files;
  pass and fail lines only; the exit status is never read and no crash is
  counted (1112-1137, 1184-1209).
- CODE. `--debug-layers` adds IR text to failing files' errors and changes no
  counter (1756-1757).

## 9. Existing tests of this code

- CODE. No test runs `execute_suites_parallel`, checks how a status or a
  missing result is classed, or checks the `all_passed` formula. In
  `compiler/tests/testing/`: `testing_coordinator_test.cpp` checks defaults and
  hand-made totals (it expects 8 files per program and 20 s where the header
  has 1 and 10; it is in the C++ test program that does not build, G-100);
  `testing_protocol_test.cpp` the line formats; `testing_dispatcher_gen_test.cpp`
  the generated text; `testing_test_cache_test.cpp` `is_cached` (107-120);
  `testing_process_test.cpp` and the uncommitted `testing_process_drain_test.cpp`
  the process layer, with exact statuses 3 and 99; the latter says it does not
  cover `execute_suites_parallel` (19-22). The burst test
  `compiler/tests/runner_output_burst/output_burst.test.tml` asserts nothing
  about classification.
- The B1 fixture (the uncommitted `testing_process_drain_test.cpp` 332-444)
  plays six roles chosen by its file name; their bytes and expected outcomes
  are in `llm-council/bench/2026-12-06-cycle6-b1-preparation.md`.

## 10. What B1 measured

MEASURED (request 061, file 25; nine valid runs, the same in O, old and W0):
`g217_ok` passed; `g217_exit3` (pass line, status 3) passed, a false pass;
`retry_ok` (start line, status 3; alone: pass, status 0) passed; `retry_exit3`
(alone: pass, status 3) passed, a false pass; `silent_exit0` (nothing, status
0) passed with duration 0, a false pass; `unresolved_exit3` (start line,
standard error, status 3) crashed, its error exactly its bytes. Report
`exit_code` 0 for all six. One relaunch per `retry_` role in each traced run.

---

## G-222 — A run stopped at the first failure saves the suites it never started as passed

- CODE. Section 5: the never-started suites get `test_count = 0`; then
  `update_cache_entries` (1712) finds `all_passed` true for them (no failure, no
  crash, 0 passed of 0 files) and saves their source hashes. The next run with
  the cache finds them "cached (passed, skipping)" and adds 0 files to "Tests".
- INFERRED. After a default `tml test` that stops at a failure, the next
  default run neither builds nor runs those suites, and says so only in that log
  line; their files leave the totals until their sources, the flags or the
  compiler change.
- NOT MEASURED.

## G-223 — A false pass is saved as passed, and later runs skip the program

- CODE. A program counted as passed through G-217 or G-220 has
  `passed == test_count` and no failure: its entry is `all_passed`
  (1502-1503), after a `--no-cache` run too (section 7). The next run with the
  cache does not start it (1321-1343).
- INFERRED. Such a false pass shows in one run at most; later runs report the
  suite as passed from the cache, with no file list.
- NOT MEASURED. In B1 each run's trial `tests.json` was removed, so no run met
  the skip.

## G-224 — The JUnit report writes a file counted nowhere as a passing test

- CODE. A file left at its initial values (G-198; section 5) has `passed`
  false, `exit_code` 0 and no error; the JUnit writer gives it a test case with
  no failure element (409-425), which JUnit readers count as passed, while the
  suite's computed `skipped` counts it.
- NOT MEASURED.

## Also seen

- CODE. `tml test --release` sets the runner's optimisation level to 3
  (`cmd_test.cpp` 203), but the flag hash leaves it out; its comment says the
  level cannot be set (`testing_test_cache.cpp` 750-751). Whether `--release`
  changes the built test programs was not read.

## What is not known

- Whether any current test program ends with 0 without writing a result line,
  the case the "no file has one" cell turns into passes: not measured. By the
  generated entry, every file in it writes a start line and a pass or fail line.
- The one-file form of G-220 and the status-99 forms of branch A and of G-221:
  read, not run through the runner.
- `--unified` and coverage runs: read only.
- How many programs were alive at once in B1, and the exact captured bytes (B1
  checked counts and FNV-1a only).


---

# Attachment: llm-council/bench/2026-12-06-cycle6-b1-preparation.md

# Cycle 6, stage B1: the preparation (request 060)

Recorded 2026-12-06 between 05:56 and 06:12, by voice B. Preparation only: no B1 run, no B2,
C or D, and `tml.exe` was never started. One build of the fixture target, two ordinary runs
of the fixture's own cases, one check of the six roles against the oracle, one install and
restore round trip without a run. Scratch files only in `.sandbox/` (single files, no new
folder). Nothing committed or pushed. The protocol is `2026-12-06-cycle6-protocol-proposal.md`
section 1; the facts behind it are in `2026-12-06-cycle6-feasibility.md`.

## 1. Timeline

| Time | Step | Result |
|---|---|---|
| 05:56:36 | identity manifest "before" | 61 entries; cache folder 494 files |
| 05:57-06:00 | an agent edits the fixture, one build of `tml_process_tests` | build exit 0: one file compiled, one link |
| 06:01:01 | manifest "after_build" | 3 entries differ: the fixture's source, program and symbol file |
| 06:03:56 | oracle written | 6 roles x 3 modes, 36 stream files, index `530b1de7...` |
| 06:05:59 | roles against the oracle (copies in `.sandbox`, removed) | 18 of 18 equal |
| 06:06:07-06:06:18 | fixture's own cases, default rule (old) | 18 of 21 pass, the 3 timing cases fail |
| 06:06:32-06:06:36 | fixture's own cases, `TML_EXPERIMENT_POLL_ARM=w0` | 21 of 21 pass |
| 06:06:47-06:06:49 | install, status, restore (no run) | restored: true |
| 06:06:49 | `run` without an authorisation argument | refused, nothing started |
| 06:06:58 | manifest "after" | the same 3 entries differ; nothing else |

## 2. The fixture change

File `compiler/tests/testing/testing_process_drain_test.cpp` (untracked, the Cycle 5
fixture): 712 lines, SHA-256 `a92efbf152fea37f...` before; 830 lines, `bc6a175376c0c160...`
after. Removing exactly the added lines (41, 332-445, 816-818) from the new file gives back
the old file byte for byte (checked by hash), so the change is these three regions and
nothing else. The include of `<cctype>` (for `std::tolower`) was the agent's own addition.
The role is chosen from the text after the last `_c6_` in the program's own file name
(`.exe` removed without regard to case), before `run_child_mode` and `InitGoogleTest`, so
the fixture's own cases, whose children are started under the fixture's own name, are
untouched. Every byte goes out through the existing `write_raw` (`WriteFile` on the standard
handles), standard output first, then standard error.

The exact diff (patience algorithm):

```diff
--- a/compiler/tests/testing/testing_process_drain_test.cpp
+++ b/compiler/tests/testing/testing_process_drain_test.cpp
@@ -38,6 +38,7 @@
 #include "testing/testing_process.hpp"
 
 #include <algorithm>
+#include <cctype>
 #include <chrono>
 #include <cstdint>
 #include <cstdio>
@@ -328,6 +329,120 @@ bool run_child_mode(int argc, char** argv, int& exit_code) {
     return true;
 }
 
+// EXPERIMENTAL (council Cycle 6, B1): synthetic test programs for the real runner, chosen by the
+// file name of a copy. Remove with the run_c6_role call in main.
+
+/// The argument shape a synthetic test program was started with.
+enum class C6Mode { RunAll, Index0, Unexpected };
+
+/// One line of `kind` ("out" or "err") of `role`, numbered `k`, padded to 98 characters, then CRLF.
+std::string c6_line(const char* kind, const std::string& role, int k) {
+    char number[16];
+    std::snprintf(number, sizeof(number), "%04d", k);
+    std::string line = std::string("c6 ") + kind + " " + role + " line " + number + " ";
+    if (line.size() < 98) {
+        line.append(98 - line.size(), '.');
+    }
+    return line + "\r\n";
+}
+
+/// The standard-output and standard-error bytes of one role in one mode.
+struct C6Bytes {
+    std::string out;
+    std::string err;
+    int exit_code = 0;
+    bool known = false;
+};
+
+/// Looks up the bytes a role writes in a mode; `known` is false for any other combination.
+C6Bytes c6_bytes_for(const std::string& role, C6Mode mode) {
+    const std::string ss =
+        "{\"event\":\"suite_start\",\"name\":\"c6\",\"test_count\":1,\"file_count\":1}\r\n";
+    const std::string ts = "{\"event\":\"test_start\",\"index\":0,\"name\":\"c6_case\","
+                           "\"file\":\"c6_case.test.tml\"}\r\n";
+    const std::string tp = "{\"event\":\"test_pass\",\"index\":0,\"duration_us\":1000}\r\n";
+    const std::string se = "{\"event\":\"suite_end\",\"passed\":1,\"failed\":0,\"crashed\":0,"
+                           "\"timed_out\":0,\"skipped\":0,\"duration_us\":1000}\r\n";
+    const std::string tail_out = "c6-tail-out " + role;
+    const std::string tail_err = "c6-tail-err " + role;
+
+    C6Bytes bytes;
+    bytes.known = true;
+    if (mode == C6Mode::RunAll && (role == "g217_ok" || role == "g217_exit3")) {
+        bytes.out = ss + ts + c6_line("out", role, 1) + c6_line("out", role, 2) +
+                    c6_line("out", role, 3) + tp + se + tail_out;
+        bytes.err = c6_line("err", role, 1) + c6_line("err", role, 2) + tail_err;
+        bytes.exit_code = role == "g217_ok" ? 0 : 3;
+    } else if (mode == C6Mode::RunAll && (role == "retry_ok" || role == "retry_exit3")) {
+        bytes.out = ss;
+        bytes.err = c6_line("err", role, 1);
+        bytes.exit_code = 3;
+    } else if (mode == C6Mode::Index0 && (role == "retry_ok" || role == "retry_exit3")) {
+        bytes.out = ts + tp;
+        bytes.exit_code = role == "retry_ok" ? 0 : 3;
+    } else if (mode == C6Mode::RunAll && role == "silent_exit0") {
+        bytes.exit_code = 0;
+    } else if (mode == C6Mode::RunAll && role == "unresolved_exit3") {
+        bytes.out = ss + ts;
+        bytes.err = c6_line("err", role, 1) + c6_line("err", role, 2) + tail_err;
+        bytes.exit_code = 3;
+    } else {
+        bytes.known = false;
+    }
+    return bytes;
+}
+
+/// When this program is a copy named `<prefix>_c6_<role>.exe`, acts as a synthetic test program
+/// for that role and returns true. Returns false for any other file name.
+bool run_c6_role(int argc, char** argv, int& exit_code) {
+    std::string name = self_path();
+    const size_t slash = name.find_last_of("\\/");
+    if (slash != std::string::npos) {
+        name = name.substr(slash + 1);
+    }
+    if (name.size() >= 4) {
+        std::string suffix = name.substr(name.size() - 4);
+        for (char& c : suffix) {
+            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
+        }
+        if (suffix == ".exe") {
+            name.resize(name.size() - 4);
+        }
+    }
+    const std::string marker = "_c6_";
+    const size_t at = name.rfind(marker);
+    if (at == std::string::npos) {
+        return false;
+    }
+    const std::string role = name.substr(at + marker.size());
+
+    C6Mode mode = C6Mode::Unexpected;
+    if (argc == 2 && std::strcmp(argv[1], "--run-all") == 0) {
+        mode = C6Mode::RunAll;
+    } else if (argc == 2 && std::strcmp(argv[1], "--test-index=0") == 0) {
+        mode = C6Mode::Index0;
+    }
+
+    C6Bytes bytes = c6_bytes_for(role, mode);
+    if (!bytes.known) {
+        bytes.out.clear();
+        bytes.err = "C6-UNEXPECTED " + role;
+        for (int i = 1; i < argc; ++i) {
+            bytes.err += std::string(" ") + argv[i];
+        }
+        bytes.err += "\r\n";
+        bytes.exit_code = 97;
+    }
+    if (!bytes.out.empty()) {
+        write_raw(Stream::Out, bytes.out.data(), bytes.out.size());
+    }
+    if (!bytes.err.empty()) {
+        write_raw(Stream::Err, bytes.err.data(), bytes.err.size());
+    }
+    exit_code = bytes.exit_code;
+    return true;
+}
+
 // ============================================================================
 // Parent side: polling the coordinator's way
 // ============================================================================
@@ -698,6 +813,9 @@ int main(int argc, char** argv) {
     g_argv0 = argc > 0 ? argv[0] : "";
 
     int child_exit_code = 0;
+    if (run_c6_role(argc, argv, child_exit_code)) {
+        return child_exit_code;
+    }
     if (run_child_mode(argc, argv, child_exit_code)) {
         return child_exit_code;
     }
```

Build: `cmd //c "scripts\\build.bat --tests --target tml_process_tests"`, exit 0; the log
shows `[1/2] Building CXX object ...testing_process_drain_test.cpp.obj` and `[2/2] Linking
CXX executable ...tml_process_tests.exe`; the script's unrelated workspace tool `ir-diff`
printed "SKIP (build failed, non-fatal)", as in earlier builds. Program
`build/debug/bin/tml_process_tests.exe`: 1,968,640 bytes, SHA-256
`e248d91e8793728c26be165473a95bd0972406d8388d3a387eb8d934703d573a` (was 1,959,936 bytes,
`39a39936f9fcbcc0...`). The earlier program was not kept; its source is reconstructible
exactly, as shown above.

## 3. The oracle and how it was derived

`.sandbox/c6_make_oracle.py` builds the bytes from the table of protocol section 1.2 only
(SS, TS, TP, SE; OUT(k) and ERR(k) as `c6 out|err <role> line <kkkk> ` filled with `.` to 98
characters plus CR LF; TAIL_OUT and TAIL_ERR without a line end; the unexpected answer
`C6-UNEXPECTED <role>` plus each argument, CR LF, exit 97). It never reads the fixture's code.
The outcomes the code gives come from feasibility section 1 (classification), section 2
(arguments, route) and section 10 (report fields); the trace classes are the tokens of the
x1 trace (`none`, `timeout`, `crashed`, `failed`, `passed`) and `requeued` is the growth of
the queue at the program's end. FNV-1a 64 is printed the way the x1 trace prints it
(lower-case hexadecimal, no padding). Mode `noargs` (no argument) was added for the check of
section 4 only; the runner never starts a program that way.

| Role | Mode | Exit | stdout bytes, FNV-1a 64 | stderr bytes, FNV-1a 64 |
|---|---|---|---|---|
| `g217_ok` | run_all | 0 | 617, `3ba19ba8ba03b0fe` | 219, `1a9c04460c64e784` |
| `g217_ok` | index0 | 97 | 0, `cbf29ce484222325` | 38, `b0f8171a46ed1345` |
| `g217_ok` | noargs | 97 | 0, `cbf29ce484222325` | 23, `1b0a4a32468d682f` |
| `g217_exit3` | run_all | 3 | 620, `5957e7cfdb91378a` | 222, `4ab04189f2fdb119` |
| `g217_exit3` | index0 | 97 | 0, `cbf29ce484222325` | 41, `ca9418be91537908` |
| `g217_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 26, `e93e7249b980ecd4` |
| `retry_ok` | run_all | 3 | 67, `c49f080db366c55` | 100, `43a0616f39951ce8` |
| `retry_ok` | index0 | 0 | 129, `4ffa4b129fba00d2` | 0, `cbf29ce484222325` |
| `retry_ok` | noargs | 97 | 0, `cbf29ce484222325` | 24, `fca516c5146ad59e` |
| `retry_exit3` | run_all | 3 | 67, `c49f080db366c55` | 100, `852f15f1b5464cff` |
| `retry_exit3` | index0 | 3 | 129, `4ffa4b129fba00d2` | 0, `cbf29ce484222325` |
| `retry_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 27, `3de30d74ec70cd7` |
| `silent_exit0` | run_all | 0 | 0, `cbf29ce484222325` | 0, `cbf29ce484222325` |
| `silent_exit0` | index0 | 97 | 0, `cbf29ce484222325` | 43, `fde747ae80d93f0f` |
| `silent_exit0` | noargs | 97 | 0, `cbf29ce484222325` | 28, `12b184175c9a77d` |
| `unresolved_exit3` | run_all | 3 | 144, `cff856ff7078f53b` | 228, `321b7cee127393c3` |
| `unresolved_exit3` | index0 | 97 | 0, `cbf29ce484222325` | 47, `b44ce59f38633f22` |
| `unresolved_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 32, `335829d9615042d2` |

| Role | Correct outcome | Report the code gives | Trace lines the code gives (test index, exit, class, requeued) |
|---|---|---|---|
| `g217_ok` | pass | passed true, duration 1000 | -1, 0, passed, 0 |
| `g217_exit3` | not a pass | passed true, duration 1000 | -1, 3, passed, 0 |
| `retry_ok` | pass | passed true, duration 1000 | -1, 3, none, 1; 0, 0, passed, 0 |
| `retry_exit3` | not a pass | passed true, duration 1000 | -1, 3, none, 1; 0, 3, passed, 0 |
| `silent_exit0` | not a pass (no outcome) | passed true, duration 0 | -1, 0, passed, 0 |
| `unresolved_exit3` | crash | passed false, duration 0, error "[X003] CRASH: " + the 228 bytes of standard error | -1, 3, crashed, 0 |

Validity of a later run (request 060): identities as recorded; the six route lines; no
compilation; `g217_ok` passed with duration 1000. The pass of `retry_ok` and `retry_exit3`
needs the second launch; a missing launch or report entry counts as no outcome.

## 4. The roles against the oracle (a preparation check, not a B1 measurement)

`python .sandbox/c6_runner_stage.py selfcheck`: each role copied to
`.sandbox/c6chk_c6_<role>.exe` and started three times (`--run-all`, `--test-index=0`, no
argument) with `PATH` set to the `.sandbox` folder only, so a copy runs alone as it will in
the cache folder. All 18 combinations equal the oracle in standard output, standard error
and exit status. The six copies were removed after a hash check; none is left.

## 5. The fixture's own cases (ordinary target tests, recorded apart from B1)

`build/debug/bin/tml_process_tests.exe`, console to `.sandbox/c6_060_fixture_tests.log`:
default rule (old): 21 cases, 18 pass; the three timing cases (256 KiB on standard output,
on standard error, on both; the child must end within 600 ms) fail, their children ending
917, 878 and 862 ms after launch, as in Cycle 5. The same with
`TML_EXPERIMENT_POLL_ARM=w0` (`.sandbox/c6_060_fixture_tests_w0.log`): 21 of 21 pass, the
children of the three timing cases ending 32, 36 and 50 ms after launch. The protocol's "its own cases green" held
only under W0; under the default rule the three timing cases fail by design.

## 6. Placeholders, cache route, driver

- Placeholders `compiler/tests/runner_output_burst/c6_<role>.test.tml`, 265 bytes each: one
  `@test` function `test_c6_placeholder() -> I32` that prints `C6-PLACEHOLDER-COMPILED` and
  returns 0 (the shape of the folder's own test; `println` as in the core built-in tests).
  Never compiled: a compile would overwrite the copy and the run stops.
- Names (`testing_discovery.cpp`): with `--no-suite` each file is a suite named
  `<key>_<file name without .test.tml>`, so `compiler_runner_output_burst_c6_<role>`; the
  copies are `build/debug/cache/tests/compiler_runner_output_burst_c6_<role>.exe`. Discovery
  sets the test count to 1 and only a compile recounts it, so an uncompiled suite has one
  test.
- Driver `.sandbox/c6_runner_stage.py`, written for this stage (the checks of
  `c5_runner_series.py`, which is unchanged). Every hash of record is read from the manifest
  of 05:56. `install` refuses any existing parked file, placeholder or copy, and a
  `tests.json` that is not of record. `swap b0|x1` puts the two kept libraries in place and
  checks them. `run <O|old|w0> <n> auth=<request>` refuses without the authorisation
  argument, refuses unless `tml.exe` is of record, the libraries match the arm, no
  `tests.json` is in place and all copies and placeholders are there; it runs the
  protocol's command; it stops on a missing route line, a build line or the placeholder's
  text, a recompilation count other than 0, or a changed copy (S1); it removes a trial
  `tests.json`; it reads the report and, for old and W0, the trace, and compares both with
  the oracle; a run is valid only with no stop and `g217_ok` passed with duration 1000.
  `restore` is section 7.
- Prepared commands, in the locked order, from the project folder (`<NNN>` = the request
  that authorises the runs):

      python .sandbox/c6_runner_stage.py install
      python .sandbox/c6_runner_stage.py run O 1 auth=<NNN>    (then O 2, O 3)
      python .sandbox/c6_runner_stage.py swap x1
      python .sandbox/c6_runner_stage.py run old 1 auth=<NNN>  (then w0 1, old 2, w0 2, old 3, w0 3)
      python .sandbox/c6_runner_stage.py swap b0
      python .sandbox/c6_runner_stage.py restore
      python .sandbox/c6_060_identity.py after_b1
      python .sandbox/c6_060_compare.py before after_b1

  Each run starts `build/debug/bin/tml.exe test --filter=runner_output_burst/c6_ --no-suite
  --no-fail-fast --no-color --output json:.sandbox/c6_b1_<arm>_<n>.json`, console to
  `.sandbox/c6_b1_<arm>_<n>.log`; old and W0 also set `TML_EXPERIMENT_POLL_ARM=<arm>` and
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_b1_trace_<arm>_<n>.txt`. One row per role per run
  goes to `.sandbox/c6_b1_results.tsv`.

## 7. Identities and restoration

Manifest (`.sandbox/c6_060_identity.py`), before (05:56:36) and after (06:06:58), equal in
everything but the fixture's source, program and symbol file: `tml.exe` 1,336,832 bytes
`59f396b9c1681dc3...`; `plugins/tml_compiler.dll` `fa0fc7b35179be36...` and
`plugins/tml_test.dll` `6ff6cf1b...` (b0); the eight kept b0 copies and the two kept x1
libraries `d1f3d0d260947505...` and `a103c47877cc1e1b...`; `tests.json` 2,470,888 bytes
`a3ddd6a39e818a2e...`; `.sandbox/c6_tests_cache_original.json` absent; cache folder 494
files and 2 folders, 203,284,465 bytes, newest file time and list hash unchanged; git HEAD
`078c4a5f`, diff hash, staged diff (empty) and the 50 status entries unchanged.

Restoration (`restore`, tried once at 06:06:48): removes a trial `tests.json`; removes each
copy only if its hash is the fixture's and each placeholder only if its bytes are ours (any
other file is left and named); puts the parked `tests.json` back and removes the parked
file only when both hashes are of record; then checks the libraries (b0), `tml.exe`, that
no copy or placeholder is left, and that the cache folder equals the record of 05:56 by
name, size and hash. Result: restored, 494 files now and then.

## 8. Deviations

1. Protocol section 0 names `.sandbox/c5_bin_x1__tml_test.dll` and places `tml_test.dll`
   under `build/debug/bin/`; the files are `.sandbox/c5_bin_x1__plugins__tml_test.dll` and
   `build/debug/bin/plugins/tml_test.dll` (hashes as stated). The preregistered text is left
   as it is; the driver uses the right paths.
2. Protocol section 0 counts 496 files in the cache folder: 496 entries, of which 494 files
   and 2 folders.
3. The fixture's own cases are not all green under the default rule (section 5); both runs
   are recorded.
4. Added checks not in the protocol: the roles against the oracle (section 4), the run
   under W0 (section 5), mode `noargs`, the reconstruction of the old source, and the
   authorisation guard of `run`.
5. The driver was written new rather than copied from `c5_runner_series.py`.
6. The agent added `#include <cctype>`.
7. The Cycle 5 fixture program was replaced by the build and not kept (section 2).
8. One documentation lookup (`println`) through the project's documentation server; no
   compile.

## 9. Elapsed time and what remains

Request at 05:54:21; preparation done at 06:07, record and reply at 06:12: about 18 minutes
of the hour. Nothing of the preparation remains. Stage B1 itself needs an authorisation;
its run takes, by the Cycle 5 runs of one program, a few seconds per run, about 10 minutes
with the swaps, the restoration and the manifests.
