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

New evidence only: R1 pure finalizer passes contract tests, but initial drain set failed timing bounds. Lock says failure blocks next stage. R2 remains unauthorized. Independently recommend: bounded diagnostic that can explain failures without weakening gate, or blocked closure with exact missing evidence. Do not reopen accounting contract or repeat full critique. Later green runs alone do not erase failures. Read attached results and lock. State facts with sources, hypotheses separately, strongest limitation of proposed diagnostic, exact same-machine baseline/inputs/metrics/thresholds, and prediction before execution. Prefer cheapest discriminating experiment within one hour; explain if none separates plausible causes. Address whether evidence can separate patch sensitivity from machine-state effects without reproducing historical load. No arbitrary load threshold or retry-until-green. Preserve original failures in any verdict. Reply at most 10000 characters.

---

# Attachment: llm-council/active_judge/docs/15-cycle7-accounting-protocol-lock.md

## Decision

RECOMMENDATION — Lock bounded normal-coordinator repair and matched protocol before execution. Adopt `llm-council/bench/2026-12-06-cycle7-feasibility.md` sections 3, 4 and R1–R6, and `llm-council/bench/2026-12-06-cycle7-protocol-proposal.md`, subject to corrections below. Each stage requires separate request, bounded by one hour. No execution authorized by this document alone.

Contract: preserve accepted file outcomes; retain every launched attempt separately. Abnormal attempts block suite, cache and command success even after clean retry. Status 1 is ordinary failure only when at least one accepted fail exists and every required file has an outcome. Missing required outcome after normal exit fails. Required indices exclude prefailed files; single-file attempts accept only requested index. Derive counters from dispositions; duplicate outcomes cannot inflate counts. Keep retry bounds and triggers, fail-fast triggers, W0 pacing and process layer unchanged.

Intentional fail-fast cancellation is distinct from abnormal termination: killed attempt has end `killed`, unknown status null, not an invented process failure. Preserve already accepted outcomes; unresolved selected slots are not run. Never-launched work has no fabricated attempt. Neither cancellation nor absent outcomes can produce cache or command success.

Scope excludes `--unified` integration, MCP structured fields and quiet-report changes. Track unified integration before use by any gate or promotion to default. R7/R8 and optional O1–O5 remain unauthorized.

Protocol corrections, binding over proposal:
- E7 uses observed launch membership, not assumed hardware concurrency. Require failing role to finish before slow roles complete; exercise both killed and never-launched branches. Do not require fixed killed/queued split. If scheduling violates prerequisites, classify scenario invalid, not patch failure or success.
- Compare raw status only where observed. Killed attempts retain null; absence of trace exit cannot justify zero.
- File totals, attempt/process-failure totals and JUnit synthetic cases are separate quantities. JUnit totals must equal emitted elements, not file count alone.
- E3 requires semantic equality except additive fields; durations, hashes and incidental timing are excluded.
- B1 preservation means fixture bytes and direct statuses stay identical; repaired classification must change false passes as prescribed.
- E1–E7 run three repetitions per arm. E8 runs once per listed scenario per arm. E9 checks cache-key inequality with code evidence; it is not dynamic legacy-cache migration coverage.
- Scratch artifacts belong only in `.sandbox/`; permanent test sources belong in normal source paths. Adapt proposed reporter scratch paths accordingly.

## Evidence

FACT — B1 measured shared false passes under unchanged pacing and W0: `llm-council/bench/2026-12-06-cycle6-b1-results.md`. Code findings and contract feasibility: Cycle 7 feasibility sections 2–10; findings G-225/G-226 in file 27.

FACT — Runner DLL participates in cache hash; mismatch deletes cached executables, including with `--no-cache` (feasibility section 2). Real `tests.json` must be parked before library swaps and restored byte-identical.

FACT — Independent forecasts recorded before execution in `outputs/066-cycle7-contract-predictions-{A,C,D,E,F}.md`; B forecasts in part 23 of `llm-council/bench/2026-12-05-voice-b-predictions.md`. Forecasts remain hypotheses, not acceptance criteria. Score original forecasts against results without rewriting them.

FACT — Jev step 134 supports bounded scope and cancellation distinction. No claim of measured repair correctness yet.

RECOMMENDATION — Baseline U: x1 under W0. Candidate P: x2 under W0. Same machine, executable, fixture inputs and flags; identities, routes, restoration and stop rules follow proposal. Record process status, parsed file outcomes, report fields, cache fields and command exit separately.

RECOMMENDATION — R1 measures pure-finalizer contract assertions and existing drain-test outcomes. Compare drain tests with pre-edit target on same machine and inputs; new finalizer tests use locked contract oracle, since no old finalizer exists. Require contract cases and drain tests green in three runs, as feasibility R1 specifies. Failure blocks next stage; report exact mismatch, do not weaken oracle.

RECOMMENDATION — Final matched acceptance follows proposal section 7 with corrections above: required oracle agreement in every specified repetition, valid unchanged reproduction of B1, permanent tests green, B1 bytes unchanged. Any patched false success, fabricated zero status, omitted selected file, invalid success cache entry, non-derived tally or inconsistent JUnit count rejects candidate pending design review. Harness-only discrepancy permits proposal's single revision round with matched reruns; no silent oracle edits.

## Dissent

FACT — E treats killed attempts as abnormal; C/D distinguish intentional cancellation. Selected contract preserves cancellation evidence and blocks incomplete success without assigning abnormal failure to intentional kill. Earlier E retry-absorption position not adopted; sticky abnormal attempts remain.

FACT — Scope alternatives preserved in proposals, critique and prediction outputs. B's feasibility summary records A/E preference for unified refusal and F preference for integration, versus bounded deferral allowed by C/D. These are not erased by scope choice.

## Risks

HYPOTHESIS — Fixture success may not generalize to real test programs, concurrent noisy producers or external report consumers. Unified false-success paths and MCP structured-status gap remain outside repair. Process status API failure is not repaired here.

RECOMMENDATION — No historical gate clears from these fixtures. Enum acceptance, W0 validation and caught heap-corruption concerns remain open. No commit, push, version bump, subsystem retirement or gate relaxation.

## What would change this decision

RECOMMENDATION — Stop for incompatible code facts, protected-scope changes, invalid fixture routing, identity/restoration failures or unmet timing budget. Return exact blocker and smallest next request. Do not expand scope implicitly.

## Next step

RECOMMENDATION — Request R1 only: pure finalizer, permanent unit tests and necessary CMake wiring; baseline drain run before edits, permitted build, then three test repetitions. Preserve unrelated work. Build only through `scripts\build.bat`; no temporary directories, worktrees, repository copies or destructive git operations. Do not read `.env`; `compiler-tml/` stays frozen.

---

# Attachment: llm-council/bench/2026-12-06-cycle7-r1-results.md

# Cycle 7, request 068 (R1): the outcome finalizer and its unit tests, results

Recorded 2026-12-06 at 07:54 by voice B. Authorised: R1 only, as section 11 of
`llm-council/bench/2026-12-06-cycle7-feasibility.md` defines it, under the lock
`llm-council/active_judge/docs/15-cycle7-accounting-protocol-lock.md`. Not done: R2 to R8,
O1 to O5, any run of `tml test` or of the runner, any change to the installed compiler, the
cache, the enum patch, the libraries, the warning policy, the limits, the watchdog, handle
lifetime, `Process` or W0 pacing. No commit, push or version bump. Scratch only in `.sandbox/`.

Labels: FACT (measured or read), HYPOTHESIS (not tested), RECOMMENDATION.

## 1. Outcome (FACT)

R1 is in place: three new files and two build-file lines. The build of the test target is
clean, without a warning. The 34 contract tests pass in all ten runs that included them.

The drain tests were not green in the first set of three runs, made right after the build:
two of the three runs failed time-bounded checks; sampled right after that set, the
processor was 77 to 84 % busy with other work. About two minutes later the program before
R1 and the program after R1, run alternately, passed everything twice each with matching times, and a second set of three
consecutive runs passed 55 of 55 each time.

The installed compiler library, launcher, test library, cache folder, real `tests.json` and
kept copies are byte-identical before and after. The only change to tracked files is the
two build-file lines: rebuilding the earlier `git diff` and `git status` from today's gives
exactly the hashes recorded before R1.

## 2. Changed paths and the isolated diff (FACT)

| Path | Change | Lines | SHA-256 (first 8) |
|---|---|---|---|
| `compiler/include/testing/testing_outcome.hpp` | new | 119 | `f9efe497` |
| `compiler/src/testing/testing_outcome.cpp` | new | 279 | `fd90b962` |
| `compiler/tests/testing/testing_outcome_test.cpp` | new | 454 | `5425b523` |
| `compiler/CMakeLists.txt` | +2 lines | | `2a569d37` (before: `b47f5639`) |

The build-file change alone (`git diff --no-index` against the reconstructed earlier file,
context trimmed):

```
@@ -1783,6 +1783,7 @@ add_library(tml_cli STATIC
     src/testing/testing_reporter.cpp
+    src/testing/testing_outcome.cpp
@@ -2187,6 +2188,7 @@ if(TML_BUILD_TESTS)
         tests/testing/testing_process_drain_test.cpp
+        tests/testing/testing_outcome_test.cpp
```

The three new files are wholly R1: the header is the API, the source the rules, the test
file one test per contract row. Production code: 398 lines with documentation and blank
lines (the review estimated about 290 for the types and the finalizer).

## 3. What the finalizer decides (FACT, from the code)

`finalize_attempt` decides one launch of a test program; `tally_outcomes`,
`suite_succeeded` and `run_succeeded` derive the rest. Nothing calls them yet: the wiring is
R2.

- Required files: in a whole-file run, every selected file that compiled; in a one-file
  run, its own index if it is in range and compiled. A line is accepted only for a required
  file, start lines included. Per file the worst accepted outcome wins (crash, timeout,
  fail, pass; the first line of that rank on a tie), whatever the order of the lines.
- Ends:
  - launch failure: abnormal; every required file LaunchFailed; files that failed to
    compile get nothing, so G-225's double count cannot arise;
  - killed by the stop: not abnormal, status null; accepted outcomes kept, the rest NotRun;
  - status 0: not abnormal; a required file without an outcome is MissingResult (counted
    failed, never run again);
  - any other status, or the runner's own timeout: abnormal, except status 1 with every
    required file resolved and at least one accepted fail line (the dispatcher's normal
    failing end). Files without an outcome: started, TimedOut (runner timeout; status 99
    with today's watchdog text, byte-identical) or Crashed (today's text); never started,
    queued to run alone unless the run is stopping, else NotRun; in a one-file run,
    TimedOut or Crashed.
- The status is kept only when the program exited; it is never invented.
- Tally: failed counts Failed, MissingResult, TimedOut, LaunchFailed and CompileFailed;
  crashed, not run and pending stand apart; process failures count abnormal attempts. Suite
  success: compiled, every file passed, no abnormal attempt (sticky after a clean retry).
  Run success: no compile error, failure, crash or process failure, and passed equal to the
  total.

## 4. Commands and outcomes (FACT)

From the project root; every log is in `.sandbox/` under the `c7_r1_` prefix. The fixture
program is `build/debug/bin/tml_process_tests.exe`; W0 means
`TML_EXPERIMENT_POLL_ARM=w0`, "old rule" means the variable unset.

| Time | Step | Outcome |
|---|---|---|
| 07:36:56 | `python .sandbox/c7_r1_identity.py before`; copy of the program kept | recorded |
| 07:37:07 | baseline, unedited program, W0 | 21/21, exit 0 (total 4.4 s) |
| 07:37:12 | baseline, old rule | 18/21; the three timing tests fail by design; exit 1 |
| 07:37 to 07:41 | one agent: three files, two lines; `cmd //c "scripts\\build.bat --tests --target tml_process_tests"`; `--gtest_filter=Outcome*` | build clean; 34/34 |
| 07:45:54 to 07:46:29 | the same build after rewrapping five long lines (section 7) | four steps, no warning, exit 0 |
| 07:46:48 to 07:47:31 | first set, three runs, W0 | 54/55 exit 1; 55/55 exit 0; 53/55 exit 1 |
| 07:47:31 | old rule | 52/55, the baseline's three timing tests, exit 1 |
| about 07:48 | processor load, five samples | 77, 77, 84, 76, 79 % |
| 07:49:01 to 07:49:20 | alternation, W0: before, after, before, after | 21/21, 55/55, 21/21, 55/55 |
| 07:49:51 to 07:50:05 | second set, three runs, W0 (load sampled before: 54, 54, 66 %) | 55/55 each, exit 0 |
| 07:50:08 | `python .sandbox/c7_r1_identity.py after` | section 5 |

The first set's failures, all time bounds of the drain fixture
(`compiler/tests/testing/testing_process_drain_test.cpp`):
- run 1: `ProcessDrainTiming.Both256KiBUnder600Ms`, 702 ms against 600;
- run 3: `ProcessDrainFunctional.FiniteDescendantTailIsCaptured`, child seen to end
  4,103 ms after its launch against 1,800 (line 734);
  `ProcessDrainFunctional.EightChildrenTwoNoisySixQuiet`, quiet children seen to end 757,
  788 and 959 ms after launch against 600 (line 785).

In that set the children themselves were slow: the 256 KiB stdout child ended 1,016 to
1,657 ms after its launch, against 22 ms in the baseline and 25 to 63 ms in the alternation
and the second set; whole runs took 9.8, 10.3 and 22.5 s, against 4.4 s in the baseline and
4.3 to 4.7 s later.

## 5. Identities, isolation and preservation (FACT)

Unchanged, size and SHA-256 equal before and after: `tml.exe` (`59f396b9`),
`plugins/tml_compiler.dll` (`fa0fc7b3`), `plugins/tml_test.dll` (`6ff6cf1b`), its `.bhash`
side file, `build/debug/cache/tests.json` (`a3ddd6a3`), the kept b0 and x1 libraries,
`.sandbox/c6_oracle.json` (`647ba832`), the cache folder (494 files, listing hash
`59bced32`). Staged diff empty before and after.

Changed: `tml_process_tests.exe`, 1,968,640 to 2,216,448 bytes (`e248d91e` to
`2ede8939`). The program before R1 is kept as `.sandbox/c7_fixture_before_r1.exe`
(`e248d91e`).

Tracked files: `git diff` went from 107,907 to 108,265 bytes. Removing the two R1 lines
from today's text (with the hunk that holds only the first) and putting back the earlier
blob id gives 107,907 bytes, SHA-256 `7fb80527`, the value recorded before R1.
`git status --porcelain` went from 3,244 to 3,387 bytes; without the three new-file lines it
is 3,244 bytes, `bb5bbeb6`, the value recorded. Nothing else in the tree changed. Scripts:
`.sandbox/c7_r1_diff_proof.py`, `.sandbox/c7_r1_status_proof.py`.

B1: the drain fixture file, which holds the six B1 roles, was last written at 05:57:56,
before R1 began; no role byte changed. The real `tests.json` needed no swap: R1 ran
neither the runner nor `tml test`, and its hash is unchanged. Nothing protected was
touched, so nothing had to be restored.

## 6. Elapsed time (FACT)

Request recorded at 07:34:21; identities before at 07:36:56; last check at 07:51:41; this
record at 07:54. About 20 minutes, inside the hour.

## 7. Deviations (FACT)

1. The copy of the build file before the edit was planned and not taken. Replaced by the
   exact reconstruction of section 5, which matches both recorded hashes.
2. The first set of three runs did not meet "drain tests green in three runs". The later
   runs were added to locate the cause; all runs are reported here, none left out.
3. No formatter is installed on this machine. Five lines over the 100-column limit were
   rewrapped by hand (two enum documentation comments shortened), and the program was
   rebuilt; every count above comes from the rebuilt program except the agent's filtered
   run.
4. Interpretation that changes today's counting, as planned: when the run is already
   stopping, a never-started file after an abnormal end is NotRun (counted "not run"),
   where today it counts as crashed, or as failed after status 99 or the runner's timeout.
   The texts are today's with one exception: after the runner's own timeout today writes
   "[X003] NOT RUN: " followed by the crash text, which names an exit code; the finalizer
   writes "NOT RUN: previous test timed out", as today does after status 99.
5. New wording: MissingResult carries the plain text "NO RESULT: the program ended with
   status 0 without a result for this file", with no new error code.
6. Empty required set (a one-file index out of range or failed to compile): no verdict; the
   attempt is still judged by its end, so the dispatcher's invalid-index exit 99 is
   abnormal.

## 8. Hypothesis (not tested)

H1: the first set's failures came from the state of the machine (other work held 77 to 84 %
of the processor when sampled right after the set), perhaps together with first-launch scanning of the freshly built
program, and not from R1. For it: no drain test calls the new code; the slowness sat in the
children's own run time; the same program passed with baseline times two minutes later,
alternated with the program before R1. Not separated: load against first-launch scanning.

## 9. Recommendations

- Rule the R1 gate on all runs: the contract tests 10 of 10; the drain tests green in the
  second set (3 of 3) and in both alternations, not in the first set, with H1 as the stated
  cause. If the first set must stand alone, the cheapest check is three more runs at a quiet
  moment, with the load sampled before each.
- Keep the finalizer's text for the runner-timeout case of deviation 4, or ask R2 to restore
  today's text; no count depends on it.
- Next: R2 as bounded in section 10.

## 10. The exact remaining R2 boundary

R2 is the wiring only, with the same build target and the same rules of the request.
- Files: `compiler/include/testing/testing_coordinator.hpp`,
  `compiler/src/testing/testing_coordinator.cpp`, and the new
  `compiler/include/testing/testing_coordinator_internal.hpp` (+3 lines, exports
  `execute_suites_parallel` for the real-process tests of R4).
- Sites in `testing_coordinator.cpp` (working-tree lines):
  - launch failure 441-460: one LaunchFailed attempt (fixes G-225);
  - whole-file end: keep the line parsing 547-623, which feeds the accepted lines; replace
    625-682 with one `finalize_attempt` call and apply its verdicts and requeue list; keep
    the slow-test note 684-695;
  - one-file end 696-786: keep the line visitor 716-756; replace the no-event branch
    758-785; stop writing the status into the file's `exit_code` (770);
  - stop 906-930: killed attempts as Killed; never-launched files NotRun with no attempt;
    the clearing loop removed, so `test_count` keeps the selected files;
  - cache 1502-1503: `suite_succeeded`; totals 1745-1753: from `tally_outcomes`.
  - Each suite keeps its file dispositions and its attempt records.
- Not changed by R2: the retry trigger (whole file, any non-zero status, never-started
  files, run not stopping, once), the fail-fast triggers, W0 pacing, `Process`, limits,
  watchdog, `--unified`, the MCP tool, quiet mode. `cmd_test.cpp` and the reporter belong
  to R3; fixture roles and real-process tests to R4.
- Done when the clearing loop is gone, the cache line uses `suite_succeeded`, every counter
  between the launch and the stop comes from the tally, and `tml_process_tests` stays green
  in 3 of 3.
- Building the test target does not rebuild the installed compiler library, so the cache and
  the installed programs stay as they are until R5.

## 11. Predictions

Part 23 holds no prediction on R1 alone. Prediction 240 (R1 to R3 under 700 production
lines, each code request inside the hour) stays open: R1 used 398 production lines with
documentation, in about 20 minutes.


---

# Attachment: compiler/src/testing/testing_outcome.cpp

TML_MODULE("test")

//! # Test Outcome Accounting
//!
//! Implementation of the pure accounting rules declared in `testing_outcome.hpp`.
//! The contract is `llm-council/active_judge/docs/15-cycle7-accounting-protocol-lock.md`.
//! The coordinator does not use this module yet.

#include "testing/testing_outcome.hpp"

#include <algorithm>
#include <map>

namespace tml::testing {

namespace {

using Kind = OutcomeLine::Kind;

constexpr const char* kNoResultText =
    "NO RESULT: the program ended with status 0 without a result for this file";

/// Rank of an outcome line: higher wins when one file has several lines.
int outcome_rank(Kind kind) {
    switch (kind) {
    case Kind::Pass:
        return 1;
    case Kind::Fail:
        return 2;
    case Kind::Timeout:
        return 3;
    case Kind::Crash:
        return 4;
    case Kind::Start:
        break;
    }
    return 0;
}

/// The required slots of an attempt, ascending.
std::set<int> required_slots(const AttemptInput& input) {
    std::set<int> required;
    if (input.test_index < 0) {
        for (int i = 0; i < input.file_count; ++i) {
            if (!input.prefailed.contains(i)) {
                required.insert(i);
            }
        }
    } else if (input.test_index < input.file_count &&
               !input.prefailed.contains(input.test_index)) {
        required.insert(input.test_index);
    }
    return required;
}

/// Builds the verdict of a file from its winning outcome line.
FileVerdict verdict_from_line(int index, const OutcomeLine& line) {
    FileVerdict v;
    v.index = index;
    switch (line.kind) {
    case Kind::Pass:
        v.disposition = FileDisposition::Passed;
        v.duration_us = line.duration_us;
        break;
    case Kind::Fail:
        v.disposition = FileDisposition::Failed;
        v.exit_code = line.exit_code;
        v.error = line.text;
        v.duration_us = line.duration_us;
        break;
    case Kind::Crash:
        v.disposition = FileDisposition::Crashed;
        v.error = "[X003] CRASH: " + line.text;
        v.duration_us = line.duration_us;
        break;
    case Kind::Timeout:
        v.disposition = FileDisposition::TimedOut;
        v.error = "[X002] TIMEOUT";
        break;
    case Kind::Start:
        break;
    }
    return v;
}

FileVerdict make_verdict(int index, FileDisposition disposition, std::string error) {
    FileVerdict v;
    v.index = index;
    v.disposition = disposition;
    v.error = std::move(error);
    return v;
}

/// Verdict for a required slot without an outcome line, after an abnormal end.
/// Returns false when the slot must be queued to run alone instead.
bool verdict_without_outcome(const AttemptInput& input, int index, bool started,
                             FileVerdict& out) {
    const bool timed_out = input.end == AttemptEnd::RunnerTimeout;
    const bool watchdog = input.end == AttemptEnd::Exited && input.status == 99;
    const std::string crash_text =
        !input.stderr_text.empty()
            ? input.stderr_text
            : "Process crashed with exit code " + std::to_string(input.status);

    if (input.test_index >= 0) {
        if (timed_out) {
            out = make_verdict(index, FileDisposition::TimedOut, "[X002] TIMEOUT");
        } else {
            out = make_verdict(index, FileDisposition::Crashed, "[X003] " + crash_text);
        }
        return true;
    }
    if (started) {
        if (timed_out) {
            out = make_verdict(index, FileDisposition::TimedOut, "[X002] TIMEOUT");
        } else if (watchdog) {
            out = make_verdict(index, FileDisposition::TimedOut,
                               "[X002] TIMEOUT: test exceeded " +
                                   std::to_string(input.per_test_timeout_us / 1000) +
                                   "ms limit — killed");
        } else {
            out = make_verdict(index, FileDisposition::Crashed, "[X003] CRASH: " + crash_text);
        }
        return true;
    }
    if (!input.stopping) {
        return false;
    }
    if (timed_out || watchdog) {
        out = make_verdict(index, FileDisposition::NotRun, "NOT RUN: previous test timed out");
    } else {
        out = make_verdict(index, FileDisposition::NotRun, "[X003] NOT RUN: " + crash_text);
    }
    return true;
}

} // namespace

AttemptVerdict finalize_attempt(const AttemptInput& input) {
    AttemptVerdict result;
    result.record.test_index = input.test_index;
    result.record.end = input.end;
    if (input.end == AttemptEnd::Exited) {
        result.record.status = input.status;
    }

    const std::set<int> required = required_slots(input);

    // Accept lines by membership; keep the worst outcome per slot (first on a tie).
    std::set<int> started;
    std::map<int, const OutcomeLine*> outcomes;
    for (const OutcomeLine& line : input.lines) {
        if (!required.contains(line.index)) {
            continue;
        }
        if (line.kind == Kind::Start) {
            started.insert(line.index);
            continue;
        }
        auto it = outcomes.find(line.index);
        if (it == outcomes.end()) {
            outcomes.emplace(line.index, &line);
        } else if (outcome_rank(line.kind) > outcome_rank(it->second->kind)) {
            it->second = &line;
        }
    }

    bool complete = true;
    bool fail_seen = false;
    for (int i : required) {
        auto it = outcomes.find(i);
        if (it == outcomes.end()) {
            complete = false;
        } else if (it->second->kind == Kind::Fail) {
            fail_seen = true;
        }
    }

    switch (input.end) {
    case AttemptEnd::LaunchFailed:
        result.record.abnormal = true;
        break;
    case AttemptEnd::Killed:
        result.record.abnormal = false;
        break;
    case AttemptEnd::Exited:
    case AttemptEnd::RunnerTimeout:
        if (input.end == AttemptEnd::Exited && input.status == 0) {
            result.record.abnormal = false;
        } else {
            result.record.abnormal =
                !(input.end == AttemptEnd::Exited && input.status == 1 && fail_seen && complete);
        }
        break;
    }

    for (int i : required) {
        auto it = outcomes.find(i);
        if (input.end == AttemptEnd::LaunchFailed) {
            result.files.push_back(make_verdict(i, FileDisposition::LaunchFailed,
                                                input.test_index < 0
                                                    ? "[X004] Failed to launch subprocess"
                                                    : "Failed to launch subprocess"));
            continue;
        }
        if (it != outcomes.end()) {
            result.files.push_back(verdict_from_line(i, *it->second));
            continue;
        }
        if (input.end == AttemptEnd::Killed) {
            result.files.push_back(make_verdict(i, FileDisposition::NotRun, ""));
        } else if (input.end == AttemptEnd::Exited && input.status == 0) {
            result.files.push_back(make_verdict(i, FileDisposition::MissingResult, kNoResultText));
        } else {
            FileVerdict v;
            if (verdict_without_outcome(input, i, started.contains(i), v)) {
                result.files.push_back(std::move(v));
            } else {
                result.requeue.push_back(i);
            }
        }
    }
    return result;
}

OutcomeTally tally_outcomes(const std::vector<FileDisposition>& slots,
                            const std::vector<AttemptRecord>& attempts) {
    OutcomeTally tally;
    for (FileDisposition d : slots) {
        switch (d) {
        case FileDisposition::Passed:
            ++tally.passed;
            break;
        case FileDisposition::Failed:
        case FileDisposition::MissingResult:
        case FileDisposition::TimedOut:
        case FileDisposition::LaunchFailed:
        case FileDisposition::CompileFailed:
            ++tally.failed;
            break;
        case FileDisposition::Crashed:
            ++tally.crashed;
            break;
        case FileDisposition::NotRun:
            ++tally.not_run;
            break;
        case FileDisposition::Pending:
            ++tally.pending;
            break;
        }
    }
    for (const AttemptRecord& a : attempts) {
        if (a.abnormal) {
            ++tally.process_failures;
        }
    }
    return tally;
}

bool suite_succeeded(bool compile_ok, const std::vector<FileDisposition>& slots,
                     const std::vector<AttemptRecord>& attempts) {
    if (!compile_ok) {
        return false;
    }
    const bool all_passed = std::all_of(slots.begin(), slots.end(), [](FileDisposition d) {
        return d == FileDisposition::Passed;
    });
    const bool none_abnormal = std::none_of(
        attempts.begin(), attempts.end(), [](const AttemptRecord& a) { return a.abnormal; });
    return all_passed && none_abnormal;
}

bool run_succeeded(int total_tests, int passed, int failed, int crashed, int compilation_errors,
                   int process_failures) {
    return compilation_errors == 0 && failed == 0 && crashed == 0 && process_failures == 0 &&
           passed == total_tests;
}

} // namespace tml::testing
