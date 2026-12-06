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

Sole cross-critique. Read all attached proposals. Reply within 10000 characters. Label claims fact with source, hypothesis, or recommendation. Give strongest objection to each competing contract, factual corrections, remaining unmeasured claims, and smallest sound patch boundary. Resolve explicitly: sticky abnormal attempt versus E's absorption rule for retry_ok; preserve reported file passes versus aggregate unsuccessful execution; required raw status for every attempt versus one suite status; missing results after normal exit without expanding retry policy; fail-fast cancellation and stale successful cache entries; JUnit representation of process failure with internally consistent counts. Assess A's assertion that missing-result fixes alone repair JUnit when all files reported passes before abnormal exit. Assess E's retry rule against existing abnormal-only retry trigger and prohibition on clearing caught corruption. Distinguish expected contract choices from facts B1 measures. Unified options: integrate shared accounting now, explicitly defer with bounded acceptance claim, or refuse execution pending repair; state whether refusal changes subsystem availability beyond runner-local accounting mandate. Identify essential versus optional parser validation, quiet-report changes, timeout diagnostic changes and explicit outcome enums. Do not infer real corruption solely from status 3. Existing limits/watchdog/pacing stay untouched. Give minimal permanent regression seam and cheapest matched unchanged/patched protocol that distinguishes false aggregate success, file outcomes, report fields, raw attempt statuses and cache behavior. No final experiment predictions yet: B feasibility review precedes locked protocol. Preserve dissent; no new topic or second critique round.

---

# Attachment: llm-council/active_judge/outputs/063-cycle7-accounting-proposals-A.md

**Position.** The smallest sound repair is the judge's second option plus one addition: keep parsed file outcomes as evidence, but read the process status unconditionally, record an abnormal exit as an independent suite-level failure that blocks command success and the cache, and turn "no result line after exit 0" into a failure, never a pass or a hole. I reject invalidating already-reported passes (option one): it rewrites real evidence, and the B1 oracle shows the pass lines were genuinely emitted (file 26 §10). `--unified` is explicitly deferred.

**FACT basis.** Status is read only when a started file lacks a result (G-217); silence plus exit 0 passes every file (G-220); a resultless file after exit 0 is counted nowhere and `tml test` can exit 0 (G-198); branch A reports `exit_code` 0 and loses the raw status (G-221); fail-fast cancellation caches never-started suites as passed (G-222); false passes are cached and skipped later (G-223); JUnit writes a counted-nowhere file as passing (G-224).

## Proposed contract

Terminology: **entry return code** is the value a file's generated entry returns, carried by the fail line (file 26 §2); **raw process status** is what `wait()` returns. The report must carry both; today they are conflated (G-221).

1. Raw process status is read for every started program, in both the whole-file and one-file paths. Per suite, store `process_exit` (raw status, absent only if the process never launched) and `abnormal_exit = (status != 0)`, including 99.
2. Complete results (every file reported), exit 0: unchanged.
3. Complete results, abnormal exit: file outcomes stand. The suite gets `abnormal_exit`; the run's command exit becomes 1; the suite is never `all_passed`.
4. Partial results, exit 0: reported files keep outcomes; every file without a result — started or never started — becomes **failed**, error `[X005] NO RESULT: process exited 0 without reporting`. This kills G-220 and G-198. The counted-nowhere category disappears.
5. Partial results, abnormal exit: reported files keep outcomes; started-without-result files go through today's branch A unchanged (99 → failed `[X002] TIMEOUT`, else crashed `[X003]`); never-started files get the existing single retry; `abnormal_exit` is recorded regardless of retry outcomes.
6. Absent results (no lines), exit 0: rule 4 fails every file. Absent results, abnormal: today's branch A.
7. Retry: a retried file's own line decides the file (`--test-index` run, exit 0 + pass line → passed). The original process's abnormal status remains on the suite and still blocks command success and cache. Rule: a retry can clear a *file's* missing outcome; it can never clear a *process* failure.
8. Fail-fast cancellation: suites that never executed get no cache entry. Minimal form: `update_cache_entries` skips suites with no execution sign (no duration, no file outcome) when the run stopped. Fixes G-222.
9. Cache: `all_passed` gains `&& !abnormal_exit`. Since resultless files now count as failed, `passed == test_count` alone can no longer certify a G-220/G-198 suite. Fixes G-223 for these classes.
10. JSON: add per-suite `process_exit` and `abnormal_exit`. Per-file `exit_code` keeps its current meaning (entry return code) and gains nothing; the raw status lives at suite level except in the one-file path where it already does (file 26 §4). JUnit: resultless files now carry failure text, so they emit failure elements — G-224 is fixed transitively. No JUnit schema change.
11. Command exit: 1 if `failed || crashed || compilation_errors || any abnormal_exit`, else 0. Distinct from any raw process status; the runner never propagates a child status.

## retry_ok

**RECOMMENDATION.** The B1 oracle records the *current* code passing `retry_ok`; it is a description, not a verdict to preserve. Under the patch: the file stays passed (the retry's pass line is real evidence), the suite records the original status 3 as `abnormal_exit`, command exit is 1, nothing is cached. Both attempts stay visible: attempt one in the suite's `process_exit`, attempt two in the file outcome. This matches the constraint that a pass after a caught corruption clears nothing: the corruption analogue here is the status-3 death of the first process, and the retry's pass does not erase it. **HYPOTHESIS:** this is the behavior the judge's "missing outcome never pass" intends for the aggregate even when a single file recovers.

## Patch boundary

In scope: the classification block (coordinator 547–682) and one-file path (700–785); the suite struct (header 82–123, two fields); the cache formula (1502–1503) and the cancellation skip in `update_cache_entries`; the exit computation (`cmd_test.cpp` 257); JSON and console reporters (the "Skipped" line loses its counted-nowhere population). **HYPOTHESIS:** under 300 lines including tests; one incremental build via `scripts\build.bat`.

Explicitly deferred: `--unified` (reads no status at all, file 26 §8; fixing it needs the program to report its own end state — a protocol change, not outcome accounting); coverage runs; the dead `timed_out` arm and unused per-program limit (G-200); the unchecked retry line index (file 26 §4); the flag hash omitting the optimization level (§7 "also seen"); the enum patch, W0 pacing, watchdog, handle lifetime.

## Regression seam

**RECOMMENDATION.** Extract classification into a pure function — `classify(file_states, reported_lines, raw_status) -> verdicts + suite_flags` — with no process or cache dependencies, and add permanent unit tests to a target that builds (per file 26 §9, `testing_coordinator_test.cpp` is in the non-building C++ program, G-100; `tml_process_tests` builds). Cover: the six B1 roles' input shapes, exit 0 with partial results, 99, and the cancellation-cache interaction as a formula-level test of `all_passed`.

## Experiment

Matched arms on one machine: unchanged runner (recorded b0 libraries) versus patched runner, same six fixture copies, same placeholders, same command shape as B1 (`--no-suite --no-fail-fast --no-color --output json:...`), trial `tests.json` removed between runs as the existing driver does, five runs per arm alternating to cancel drift, plus a fail-fast arm for G-222.

Metrics: per-role classification and error text; suite `process_exit`/`abnormal_exit`; command exit; `all_passed` written; relaunch count per retry role; wall time.

Predictions (to lock after B confirms feasibility):
1. Full six-role run: exit 1 in both arms (the real crash persists); patched arm shows `g217_exit3` file passed with `abnormal_exit`, `silent_exit0` failed `[X005]`, `retry_ok` file passed with `abnormal_exit`, `g217_ok` and `unresolved_exit3` byte-identical to the unchanged arm.
2. Five-role subset excluding `unresolved_exit3`: unchanged arm exits 0, patched arm exits 1. This is the decisive pair.
3. Retry relaunch counts identical across arms (exactly one per retry role, as B1 measured).
4. After a patched fail-fast run stopped at a failure, zero never-started suites in `tests.json`; unchanged arm writes them (G-222).
5. Median wall time within 10% across arms.

Disconfirming evidence: any classification change for `g217_ok` or `unresolved_exit3`; any relaunch-count change; patched arm failing to exit 1 in prediction 2; cache written for an abnormal suite. Risks: branch A is shared with genuine crash handling, so a bad edit misclassifies real crashes (control: `unresolved_exit3` invariance); cache entries gain a dependency, and a stale `tests.json` from the old arm must be excluded (control: the driver's hash-of-record checks); build time may exceed the hour — if so, split patch-and-build from the experiment into two tasks.

**What would change my position.** Measurement that real suites commonly exit nonzero after complete pass lines would force `abnormal_exit` to be warning-only; evidence that `--unified` is used in practice would promote it from deferred to in-scope.


---

# Attachment: llm-council/active_judge/outputs/063-cycle7-accounting-proposals-C.md

**RECOMMENDATION —** Preserve valid file results, but add independent, sticky execution-failure accounting that blocks command success and successful cache entries. `retry_ok` should remain file-passed after recovery, as B1 requires, while original process status remains visible and prevents suite success. Reject `--unified` explicitly until it uses equivalent accounting; leaving its current behavior silently available would leave repair incomplete.

### Evidence and interpretation

**FACT —** Complete file results currently hide nonzero process status in both grouped and single-file execution; missing results can become passes after status 0 (file 26, G-217 and G-220). Fail-fast can also turn unstarted suites into successful cache entries, while unresolved files can appear passed in JUnit (file 26, G-222 and G-224).

**FACT —** Generated fail-line `exit_code` represents file-entry return value, not process status. Generated dispatcher returns 1 when any file fails; status 99 also serves as in-program timeout status (file 26, §2 and G-201).

**FACT —** B1 preparation’s exact fixture emits only `suite_start` before initial status 3 for both retry roles. Neither file starts during that attempt. File 26’s shorthand description of `retry_ok` as “start line” must not override fixture bytes (B1 preparation, §2–3; file 26, §10).

**RECOMMENDATION —** Interpret “not a pass” for `g217_exit3` and `retry_exit3` as unsuccessful execution/suite, not permission to falsify their printed file results. Report distinction explicitly: “file reported pass; execution failed.” Preserve B1’s existing oracle and add separate expected execution outcomes rather than editing original oracle.

### Smallest sound accounting contract

**RECOMMENDATION —** Add explicit file outcome and append-only attempt records within runner result model. File outcome should distinguish pending, passed, failed, crashed, timed out, missing result, and cancelled/not run. Each attempt should retain requested file set, started files, accepted terminal results, raw process status when available, cancellation reason, and diagnostic output already captured. Derive sticky suite execution failure from attempt records; successful retries must not clear it.

**RECOMMENDATION —** Keep file-entry return value separate from raw process status. Retain existing `exit_code` meaning for parsed fail lines; add explicit process-status field to attempt records. Never write process status into field presented as entry return value. Unknown status must remain unavailable, not default to status 0.

**RECOMMENDATION —** Use following classification after each completed, non-cancelled attempt:

| Results received | Raw status 0 | Raw status nonzero |
|---|---|---|
| Complete | Preserve valid terminal file outcomes. Permit success only if every required file passed. | Preserve valid terminal file outcomes. Record execution failure independently. |
| Partial | Preserve reported outcomes. Mark started unresolved files “missing result”; mark never-started files “not run.” Record incomplete-execution failure. | Preserve reported outcomes. Mark started unresolved files crashed, or timed out for status 99. Record execution failure. Never-started files remain eligible for existing recovery rule. |
| Absent | Never infer passes. Started unresolved files become “missing result”; others become “not run.” Record incomplete-execution failure. | Record execution failure. Started unresolved files become crashed, or timed out for status 99. Never-started files remain eligible for existing recovery rule. |

**RECOMMENDATION —** “Complete” means every expected executable file has exactly one accepted terminal outcome, not merely enough protocol lines. Compile failures remain file failures and do not require subprocess output. Reject terminal indices outside attempt’s requested file set; require requested index on single-file retry. Duplicate or contradictory terminal outcomes produce protocol failure rather than extra counters or last-write-wins success.

**RECOMMENDATION —** Already-reported files retain their terminal results and are not retried. Preserve existing recovery eligibility: only never-started files from abnormal grouped attempts, while fail-fast has not stopped execution. Do not add retries for normal-status incomplete output or started unresolved files. Retried files may acquire final file outcomes, but every preceding attempt remains recorded.

**RECOMMENDATION —** Every nonzero raw status must latch unsuccessful execution. Status 1 accompanied by ordinary file failures may be described as “reported test failure,” rather than crash; it still blocks success. Nonzero status after exclusively passing file results must remain visible as process failure, regardless of status value.

**RECOMMENDATION —** Treat status 99 uniformly across grouped and single-file execution. Record raw status and timeout classification; do not claim watchdog killed process or quote configured runner limit unless evidence establishes that cause. If all files already reported, retain their results and report process-level timeout separately.

**FACT —** Existing status-99 diagnostic quotes runner’s configured limit rather than in-program limit, and single-file recovery classifies status 99 differently (file 26, §3–4, G-201 and G-221).

**RECOMMENDATION —** Do not interpret passing output after caught heap corruption as recovery. Any captured corruption diagnostic or existing failure classification must remain attached to attempt; later pass cannot clear it. Do not add speculative stderr-text matching in this repair. Corruption caught entirely inside child with no observable failure evidence remains outside runner’s knowledge.

### Fail-fast, retries, and B1 expectations

**RECOMMENDATION —** Apply fail-fast to execution failure as well as file failure. Under fail-fast, latch failure before scheduling recovery. Preserve all discovered file slots; mark untouched files cancelled/not run, rather than deleting them or setting suite size to zero.

**RECOMMENDATION —** Preserve existing kill and output-drain behavior during fail-fast. Where output is discarded, report affected pending files as cancelled with outcome unknown; do not claim they crashed or passed. Already accepted results remain visible. Cancellation must never create successful suite/cache state.

**RECOMMENDATION —** Under B1’s `--no-fail-fast`, expected outcomes should be:

| Role | Final file outcome | Independent execution evidence | Suite successful/cacheable |
|---|---|---|---|
| `g217_ok` | Passed | Successful attempt | Yes |
| `g217_exit3` | Reported passed | Status 3 failure | No |
| `retry_ok` | Passed after retry | Initial status 3, then status 0 | No |
| `retry_exit3` | Reported passed after retry | Initial and retry status 3 | No |
| `silent_exit0` | Not run; missing required result | Incomplete attempt, status 0 | No |
| `unresolved_exit3` | Crashed | Status 3 and captured stderr | No |

**FACT —** These statuses, retry eligibility, and output shapes come from B1 preparation, §2–3. Original oracle calls `retry_ok` passed; retaining that file outcome while denying aggregate success adds accounting rather than silently rewriting oracle.

### Cache, reports, and command status

**RECOMMENDATION —** Define successful suite positively: compilation succeeded, execution completed, every required file passed, and no attempt failed, timed out, became incomplete, or was cancelled. Cached success requires same predicate. Empty lists created by cancellation must never satisfy it.

**RECOMMENDATION —** Keep existing cache-write policy, but write unsuccessful entries for affected suites. Ensure prior success cannot survive replacement by failed/cancelled run. Reject cache entries lacking revised accounting version; alternatively verify compiler-hash invalidation covers every repaired artifact before relying on it.

**FACT —** `--no-cache` currently disables skipping, not cache writes. Compiler-hash changes invalidate entries, but attachment does not establish whether every runner-only artifact change affects that hash (file 26, §7, G-223).

**RECOMMENDATION —** Console must distinguish file totals from process-attempt failures. Report command success only when every required suite satisfies success predicate. Any execution failure or incomplete run must produce nonzero command exit; use existing failure exit value rather than introduce new command codes.

**RECOMMENDATION —** JSON must expose explicit file outcome, suite success/completeness, sticky execution-failure state, and attempt records with raw status. File `passed: true` must not imply suite success. Write requested reports even with `--quiet`; otherwise quiet mode hides required accounting evidence.

**FACT —** Current command exits according to failed/crashed/compilation totals; JSON lacks process status and is suppressed under `--quiet` (file 26, §6).

**RECOMMENDATION —** JUnit should retain reported file passes and emit synthetic execution test cases containing `<error>` for independently failed attempts. Identify them as runner execution records, not TML files. Recompute JUnit counts including those records. Emit missing-result files as errors and cancelled/not-run files as `<skipped>`; never emit bare passing test cases for unresolved outcomes. Derive root skipped count from actual report entries.

### Patch boundary and deferred paths

**RECOMMENDATION —** Necessary boundary comprises runner result structs, shared attempt finalization, grouped and single-file execution accounting, fail-fast result preservation, cache eligibility, reporters, and command exit predicate. Existing coordinator C++ changes satisfy runner-local requirement; no new C/C++ runtime code or TML/compiler changes are needed.

**RECOMMENDATION —** Route normal suites, `--no-suite`, coverage execution, and link-fallback single-file suites through same finalization logic. Gate `--unified` with explicit unsupported-until-repaired error before execution/cache access. If owner requires continued unified support, wire same accounting there before claiming repair complete; that expands patch boundary.

**FACT —** `--unified` independently ignores process status and lacks crash accounting. Link failures can fall back to per-file programs (file 26, §8).

**RECOMMENDATION —** Defer watchdog enforcement, process draining, handle lifetime, protocol emitters, optimisation cache-key issue, W0 pacing, enum patch, libraries, and warning policy. W0 and historical enum gates remain open. Accounting changes must not become evidence that either gate passed.

### Permanent regression seam

**RECOMMENDATION —** Extract deterministic attempt-finalization helper used by production runner. Test status/result matrix, requested-index validation, duplicates, recovery history, cancellation, cache predicate, JSON/JUnit rendering, and command-success predicate. Helper must return decisions rather than mutate counters opportunistically; derive counters from final states.

**FACT —** Existing tests do not exercise coordinator outcome classification or cache-success formula; coordinator tests belong to C++ test program reported not building (file 26, §9, G-100).

**RECOMMENDATION —** B should first verify runnable target for helper tests through `scripts\build.bat`. Bound seam implementation/build/test request to one hour. If unavailable, retain real-runner regression script as initial permanent protection; do not divert into repairing unrelated test infrastructure.

**RECOMMENDATION —** Synthetic children intentionally differ from generated user programs, but parent must remain unchanged production `tml test` execution path. Document substitution. Unit seam supplements real-runner test; it cannot replace it.

### Cheapest matched experiment

**RECOMMENDATION —** First request should verify feasibility and build patched runner, within one hour. Preserve baseline artifacts under `.sandbox/`, use only `scripts\build.bat`, and inspect driver guards before changing expectations. Do not alter fixture binaries, byte oracle, pacing, libraries, or original outcome oracle.

**RECOMMENDATION —** Second, separately bounded request should run baseline then patched runner against same B1 binaries, placeholders, inputs, selected W0 pacing, environment, and runner options. Use existing hash-checked installation/restoration mechanism. Change only authorized runner artifacts and additive report expectations. B must verify fixed libraries can support runner swap; otherwise stop rather than quietly rebuilding or replacing controls.

**RECOMMENDATION —** Measure per-role file outcomes, attempt statuses/order, retry launches, missing/cancelled counts, suite success, command exit, cache success flags, captured stream bytes/hashes, and JSON/JUnit semantic agreement. Existing combined command exit alone is insufficient because crash role already makes baseline fail.

**FACT —** All measured B1 commands exited 1 because crash role was present. Driver removes trial cache and rejects unrecorded executable identity, so cache persistence and patched identity need explicit harness authorization (file 26, §6 and §10; B1 preparation, §6–7).

**RECOMMENDATION —** Proposed acceptance thresholds are zero missing outcomes represented as passes, zero successful cache entries for unsuccessful suites, and exact agreement with table above. Require unchanged fixture identities and bytes, unchanged eligible retry launches, and report/exit consistency. Add isolated process-failure command to test aggregate exit, plus cache-enabled follow-up proving unsuccessful suite executes again. B should verify these additions fit hour before predictions lock.

**RECOMMENDATION —** Add partial-output, status-99, and fail-fast cancellation cases through deterministic seam first; B1 does not supply those complete scenarios. Real-runner coverage for those cases should be separate bounded request, not disguised as already measured.

**HYPOTHESIS —** Main risks are reporter/schema consumers treating file passes as aggregate success, stale cache acceptance, fail-fast changing recovery eligibility, and baseline/patch comparisons accidentally changing binary dependencies.

**RECOMMENDATION —** Evidence changing position would include inability to preserve execution evidence independently across reports/cache/exit within bounded patch, or production integration bypassing finalization helper. Then prefer conservative invalidation of abnormal-attempt file passes as smaller interim repair, explicitly disclose loss of B1 file-level compatibility, and retain original attempt evidence. Do not relax missing-outcome rule or erase initial failure to make `retry_ok` aggregate-successful.


---

# Attachment: llm-council/active_judge/outputs/063-cycle7-accounting-proposals-D.md

**RECOMMENDATION —** Preserve parsed file outcomes, but add sticky attempt failures that block suite success, command success and successful cache entries. Keep `retry_ok` passed after recovery, as B1 requires; retain original process failure independently, so recovered file does not make suite successful.

**RECOMMENDATION —** Treat this as outcome-accounting repair, not proof of runtime health or closure of W0 and historical enum gates.

### Evidence and chosen reading

**FACT —** Complete result lines currently bypass process-status checks in both whole-suite and retry paths; missing output with successful process exit can become passed (file 26, G-217, G-220). Unresolved files can disappear from counters or become passing JUnit cases (file 26, G-198, G-224).

**FACT —** Never-started suites can become successful cache entries after fail-fast; false passes can also persist through cache (file 26, G-222, G-223).

**FACT —** Exact `retry_ok` fixture initially emits only `suite_start`, then exits with status 3; retry emits start and pass, then exits with status 0. B1 oracle calls recovered file passed (B1 preparation, §§2–3; no finding ID assigned). This differs from file 26’s section 10 shorthand claiming initial start line.

**RECOMMENDATION —** Use exact fixture bytes. Interpret “not a pass” for abnormal complete-output cases as “not successful execution,” allowing retained file-level reported passes only when independent failure is explicit in every aggregate and report. Do not present retained pass as clean execution.

### Minimal state and invariants

**RECOMMENDATION —** Add runner-owned attempt evidence: expected file indices, attempt kind, raw process status when available, termination reason, and accounting failure reason. Keep evidence append-only through retries. Store diagnostic bytes without rewriting existing stderr.

**RECOMMENDATION —** Give every selected file explicit final disposition: reported pass, reported failure, crash, timeout, missing outcome, or not run/cancelled. Pending remains internal until scheduling ends. Derive file counters from final slots rather than incrementing them through competing branches.

**RECOMMENDATION —** Keep entry return code separate from raw process status. Protocol fail-line `exit_code` remains entry return code; process status belongs to attempt record. Missing entry code stays unknown, not fabricated from process status. Preserve legacy JSON field if compatibility requires it, but add explicit presence/source information.

**RECOMMENDATION —** Define success as: compilation succeeded, every required file explicitly passed, no cancellation or missing outcome remains, and every required attempt completed with status 0 and no accounting failure. Any nonzero raw status creates sticky attempt failure, even when reported assertion failure already explains it. Do not call every nonzero status heap corruption or crash.

### Exact completion contract

**RECOMMENDATION —** Apply following rules identically to whole-suite and single-file attempts. “Complete” means valid terminal outcomes cover expected files, not merely presence of `suite_end`.

| Results | Status 0 | Nonzero status |
|---|---|---|
| Complete | Keep reported outcomes. Success requires all passed. | Keep reported outcomes; record sticky process failure. Suite cannot succeed. |
| Partial | Keep reported outcomes. Mark missing expected outcomes as accounting errors. No new retry policy. | Keep reported outcomes; record sticky process failure. Classify unresolved started files; retry eligible never-started files only under existing retry policy. |
| Absent | Mark expected files missing outcome. Never infer pass from status. | Record sticky process failure. Classify started unresolved files; retry eligible never-started files only under existing retry policy. |

**RECOMMENDATION —** For abnormal attempts, unresolved started files become timeout on status 99, otherwise crash/process termination. Never-started files remain pending only while eligible retry exists; otherwise become explicitly not run. Never claim they crashed.

**RECOMMENDATION —** Already-reported files retain outcomes and are not retried. Their attempt association remains visible: reported pass from abnormal process is not independent evidence of clean execution.

**RECOMMENDATION —** Validate terminal indices against attempt’s expected set, including retry target. Duplicate or conflicting terminal outcomes produce accounting failure rather than extra counter increments. Ignore ordinary nonprotocol output; do not broaden parser work into log-format redesign.

**RECOMMENDATION —** Preserve existing retry scope: never-started files after abnormal whole-suite attempt, at most existing single-file retry, only while run continues. Retry with valid pass and status 0 yields passed file. Retry with no outcome never passes. Retry with pass and nonzero status retains reported pass plus new sticky attempt failure.

**RECOMMENDATION —** For `retry_ok`, final file passes; original status 3 remains visible and blocks suite success, cache success and command success. For `retry_exit3`, both abnormal attempts remain visible. This extends aggregate accounting without changing B1’s recovered-file oracle.

**FACT —** Status 99 denotes in-program limit termination, while current whole-suite diagnostic cites runner option instead; retry path currently classifies status 99 differently (file 26, G-201, G-221; §§2–4).

**RECOMMENDATION —** Classify status 99 consistently as timeout termination in both paths, including complete-output cases. State “process exited with status 99; runtime limit termination” rather than inventing elapsed limit. Preserve explicit runner timeout reason separately when available. Do not change limits or watchdog.

### Fail-fast, reports, cache and exit

**RECOMMENDATION —** Any new process/accounting failure triggers fail-fast when enabled. Parse already-captured completed-attempt output before finalizing its accounting; then stop scheduling. Do not change process termination or handle lifetime.

**RECOMMENDATION —** Suites never launched retain original file lists and counts; mark files not run due to fail-fast. Queued retries become not run. Running processes killed by coordinator become cancelled attempts, not independently diagnosed crashes. If existing kill path discards output, report cancellation without claiming outcomes were observed.

**RECOMMENDATION —** Console must show file totals and independent attempt-failure total separately. A suite with all files reporting pass but abnormal exit must visibly say unsuccessful. File totals must reconcile without counting process failures as extra source files.

**RECOMMENDATION —** JSON must expose file disposition, attempt association, raw status, termination reason, suite success and attempt failures. Preserve evidence across retries. Requested reports must be written under `--quiet`; quiet suppresses console, not requested artifacts.

**RECOMMENDATION —** JUnit must emit explicit `<error>` for missing outcomes and `<skipped>` for not-run/cancelled files. Emit synthetic runner-attempt testcase with `<error>` for each independent failed attempt, carrying raw status and reason. Distinguish synthetic cases by name/class and include them in JUnit counts. Reported file passes may remain ordinary testcases; synthetic error prevents whole report appearing successful. Root and suite totals must match emitted elements.

**RECOMMENDATION —** Cache success requires full success predicate above, plus actual completion or valid cache provenance. Never-started suites cannot qualify through empty counts. Write unsuccessful cache state for failed selected suites rather than leaving earlier successful entry usable. Cache loading must reject pre-repair success entries through explicit accounting-version invalidation unless B confirms existing compiler-hash invalidation covers every runner-only build.

**RECOMMENDATION —** Command exits unsuccessfully for compilation failure, file failure/crash/timeout, missing outcome, required cancellation, or sticky attempt failure. Existing failure exit value may remain 1. Later pass after caught heap corruption clears nothing; this repair cannot detect corruption that leaves neither status nor observable failure evidence.

### Patch boundary and deferred work

**RECOMMENDATION —** Necessary boundary: runner result structures, normal/retry completion accounting, fail-fast finalization, success/cache predicate, reporter serialization, and command exit predicate. Pure coordinator-only patch is insufficient because current consumers infer success differently.

**FACT —** `--unified` currently ignores process status; existing coordinator tests do not exercise completion accounting, and described C++ test program does not build (file 26, G-217, G-100; §§8–9).

**RECOMMENDATION —** Include `--unified` completion sites through same finalizer, without changing launch or scheduling. If integration cannot fit bounded task, defer unified implementation explicitly and make `--unified` refuse execution with clear unsupported-accounting error until follow-up. Do not leave silent false-success bypass while claiming command repaired.

**RECOMMENDATION —** Defer process draining, pacing, watchdog, limits, handle lifetime, runtime changes, compiler code generation, release-cache-key work and broader parser hardening. Leave W0, enum patch, warning policy and unrelated libraries untouched. No new C/C++ runtime code.

### Permanent regression seam

**RECOMMENDATION —** Extract production completion finalizer and success predicate into small runner-local unit callable by buildable test target. Tests provide parsed events, expected indices and completed-process metadata; production runner calls same code. This seam bypasses real launch only to test deterministic accounting, not to establish process-layer correctness.

**RECOMMENDATION —** Cover matrix above, both retry paths, exact B1 fixtures, status 99, wrong retry index, duplicate outcomes, fail-fast pending retries, never-launched suites, cache eligibility, JSON/JUnit serialization and quiet report output. Keep real-runner fixture regression alongside unit seam.

**RECOMMENDATION —** Split work into separately authorized tasks, each capped at one hour: feasibility and seam; accounting/cache/exit patch; reports and unified integration; matched experiment. Stop at cap and report remaining work. Partial patch is not acceptance.

### Cheapest matched real-runner experiment

**RECOMMENDATION —** B should first verify runner build/load boundary, baseline preservation, and fixture installation under current constraints. B1’s old driver swaps libraries, deletes trial cache and expects old outcomes; do not run it unchanged.

**RECOMMENDATION —** Use unchanged and patched runner with identical B1 fixture binaries, selected inputs, arguments, environment and fixed W0 pacing. Preserve baseline runner artifact in `.sandbox/`; change only authorized runner artifact between arms. If “libraries untouched” forbids replacing runner’s own DLL, stop and ask owner for clarification rather than bypassing restriction.

**RECOMMENDATION —** Run baseline then patch with cache disabled for skipping and isolated trial cache state. Retain each generated cache as evidence in `.sandbox/`. Request JSON and JUnit through matched launches if CLI cannot emit both together. Verify fixture routes and binary hashes before accepting results. Fixture substitution exercises real runner but bypasses compiler-generated test programs; justify it as controlled outcome-accounting experiment, not compiler validation.

**RECOMMENDATION —** Measure captured stdout/stderr bytes, raw statuses, launch/retry counts, file dispositions, attempt failures, report totals, command exit, cache eligibility and wall time. Acceptance thresholds: zero inferred passes for missing outcomes; zero successful suites/cache entries with abnormal required attempts; zero lost attempt records; zero mismatches between emitted JUnit counts and elements. Require exact fixture-byte/status equality between arms and unchanged retry launches under `--no-fail-fast`.

**RECOMMENDATION —** Existing B1 batch already contains crash, so aggregate exit alone cannot prove repair. Inspect suite success and cache entries; if feasible within same hour, add matched `g217_exit3`-only selection to demonstrate unsuccessful command independently. Treat thresholds as proposed acceptance criteria, not locked performance predictions.

**RECOMMENDATION —** Keep scratch exclusively in `.sandbox/`, builds exclusively through `scripts\build.bat`, and execution local. Preserve and restore existing state with identity checks. No W2, commits, pushes, worktrees, repository copies, destructive Git operations, `.env` reads or `compiler-tml/` changes.

### Evidence that changes position

**HYPOTHESIS —** Sticky attempt failure is smallest sound repair that preserves B1 recovery oracle without losing original failure evidence.

**RECOMMENDATION —** Reconsider design if B finds shared existing disposition/error mechanism that needs fewer changes, or if downstream consumers cannot reliably retain independent suite errors. In latter case, conservatively invalidate affected file passes while retaining original parsed events.

**RECOMMENDATION —** Reject patch if retry success erases original status, cancellation becomes pass, old false-success cache remains usable, reports disagree, or matched runs change captured bytes, pacing or launch behavior unexpectedly. None of these results closes W0 or historical enum gates.


---

# Attachment: llm-council/active_judge/outputs/063-cycle7-accounting-proposals-E.md

Position: take option two — preserve parsed per-file outcomes, add independent process-failure accounting that blocks aggregate success and cache — with one absorption rule for clean solo retries. Option one (blanket invalidation of reported passes) erases true evidence and buys no safety the cache block does not already buy. The patch stays inside the coordinator, the suite struct, the cache formula, the reporter, and one exit-code line; `--unified` is deferred explicitly.

**Chosen reading**: "not a pass" in the B1 oracle means the run/suite must not be a success and must not be cached; the file row may keep its parsed line. Judge listed this option as known, so I answer it directly.

## Contract

New per-suite fields (file 26, section 1 — none exist today): `process_status` (raw process exit status, distinct from file `exit_code` which stays the entry return code from protocol lines only, per file 26 section 2), `process_failed` (bool), `process_error` (string), `cancelled` (bool), `attempts` (list of per-launch status + outcome, evidence only). New run total `process_failures`.

Classification, run-all path (coordinator 547-682, working-tree numbering, file 26 header):

| Status | All files reported | Some reported | None reported |
|---|---|---|---|
| 0 | lines decide (unchanged, G-217 ok case) | reported lines decide; missing+started: failed, "[X005] NO RESULT: process exited 0 without reporting"; missing+never-started: requeue solo | same as middle column — G-220 dies (file 26, G-220) |
| ≠0 | lines decide; **plus** `process_failed=true`, error "[X006] PROCESS: exited N after reporting results" — G-217 exit3 case | branch A unchanged (X002/X003 classes kept) **plus** `process_failed=true` | branch A unchanged **plus** `process_failed=true` |

Solo path (700-785, file 26 section 4): pass/fail line + status 0 → parsed outcome, clean. Pass/fail line + status ≠0 → parsed outcome kept, `process_failed=true` (kills `retry_exit3` false pass, file 26 section 10). No result + any status (99 included, 0 now included) → failed, error keeps the status text; raw status goes to `process_status`, no longer into file `exit_code` (contract change to the one G-221 spot, file 26 G-221; error text unchanged). Status 99 everywhere: existing X002/X003 wording kept; `timed_out` totals stay unassigned — deferred.

Retries: unchanged trigger (never-started files, once, not stopping; file 26 section 4). **Absorption rule**: an abnormal attempt's `process_failed` is downgraded to evidence (kept in `attempts`, printed as note, written to JSON) only if that attempt emitted zero file outcome lines AND every file it left unresolved was later resolved by a solo run with a result line AND status 0.

**retry_ok decision**: original status-3 attempt remains independently visible in `attempts`/JSON/console note, but does not block aggregate success, because it reported nothing and the solo rerun was clean. This matches the B1 oracle (`retry_ok` correct outcome: pass, file 26 section 10) without erasing attempt evidence. `retry_exit3` blocks because its solo attempt reported a pass line then exited 3 — reported-then-died is never absorbed. `g217_exit3` blocks: the attempt emitted outcome lines before dying; "pass after caught heap corruption clears nothing" — the X006 record stands regardless of pass lines, cache is blocked, rerun happens next invocation. FACT basis for the corruption concern shape: heap-corruption-after-output is exactly the reported-then-died pattern (file 26 section 10, `g217_exit3`).

**Fail-fast / cancelled**: the 913-930 zeroing block (file 26 section 5) additionally sets `cancelled=true`; `update_cache_entries` skips cancelled suites; `all_passed` also requires `test_count > 0`. Kills G-222 (file 26, G-222) with no reporter change; "ABORTED" display unchanged.

**Cache** (1502-1503, file 26 section 7): `all_passed = compile_ok && failed==0 && crashed==0 && passed==test_count && test_count>0 && !process_failed && !cancelled`. Kills G-223 (file 26, G-223) for every false-pass class above.

**Command exit** (`cmd_test.cpp` 257, file 26 section 6): add `|| process_failures > 0`. **Console**: new "Process failures: N" line when N>0; failure details list a suite's `process_error` even when all its files passed. **JSON**: per suite add `process_status`, `process_failed`, `process_error`, `attempts`. **JUnit**: G-224 dies automatically — previously-unresolved files now carry failed+error, so they get a failure element (file 26, G-224); process failure emits one synthetic `<testcase name="__process__"><error .../></testcase>` per failed suite, `errors` attribute incremented, `tests` attribute left at file count (documented deviation; JUnit has no suite-level error element — EXTERNAL (unverified): most CI parsers tolerate extra error cases; B checks the project's JUnit consumer if one exists).

## Patch boundary

Touch: coordinator classification blocks (run-all 547-682, solo 700-785, stop block 913-930), suite struct + totals (`testing_coordinator.hpp` 82-123), cache formula and writer (1502-1503, 1516), reporter (104-193), JSON writer (287-333), JUnit writer (365-435), `cmd_test.cpp` 257. Status must be captured unconditionally — it is already in hand at 497/510 (file 26 section 3), only classification changes.

Deferred explicitly: `--unified` (never reads status, counts no crash — file 26 section 8; same accounting should follow, separate request); never-assigned `timed_out`/`skipped` totals; dead crash/timeout protocol lines; never-called argument-free `wait()` (G-200); `--release` flag-hash gap (file 26 "Also seen"); W0, enum, watchdog, handle lifetime — untouched per constraints.

## Regression seam

Promote the B1 apparatus into the tree as permanent integration test: role logic already lives in `testing_process_drain_test.cpp` (B1 prep section 2); move `.sandbox/c6_runner_stage.py` + oracle + six placeholders to `compiler/tests/runner_outcome/`, documented to run against the built `tml.exe`. This tests the exact code path that builds and judges user programs — no alternate path, satisfying the shared-path constraint. RECOMMENDATION.

## Experiment (one hour, owner machine)

Matched A/B: unchanged `tml.exe` vs patched (both via `scripts\build.bat`), same machine, same six role copies and placeholders, same driver, arm `w0` only (fixed pacing), `tests.json` removed per run except the cache pair. Requests: (1) patch + build, (2) runs. HYPOTHESIS: build of `tml_test.dll`/`tml.exe` fits one hour; B confirms feasibility first — B1 prep took ~18 min for far less (B1 prep section 9).

Runs: baseline arm reproduces file 26 section 10 exactly (control). Patched arm, 3 repeats, plus a cache pair (run twice, keep `tests.json`) and a fail-fast pair (default flags, then rerun).

Metrics and thresholds: per-role outcome vs contract, 6/6 match × 3 repeats; command exit 0 for a `g217_ok`-only filter, 1 for each bad role; cache pair: `g217_ok` skipped second run, all bad roles re-run (zero "cached (passed, skipping)" for them); fail-fast pair: never-started suites re-run second time; `retry_ok` shows pass + one absorbed-attempt note; `unresolved_exit3` error bytes still exactly the 228 stderr bytes (FNV `321b7cee127393c3`, B1 prep section 3); zero recompiles, zero copy changes, manifests equal except intended files.

Disconfirmers: `g217_ok` not passing (patch broke happy path); `retry_ok` failing (absorption rule wrong or mis-implemented); any bad role cached as passed; exit 0 on any bad role; JUnit missing failure element for a no-outcome file; negative "Skipped" arithmetic (reporter math at file 26 section 6 with process failures present).

Risks: absorption masking real flakiness — bounded, requires zero emitted outcomes plus clean solo status 0; JSON consumers surprised by new fields — additive only; JUnit synthetic case — documented; working-tree line drift from the Cycle 5 change (file 26 header) — patch against working tree, B re-verifies line anchors before editing.

What would change my position: evidence that real programs commonly exit non-zero after legitimately completing all files (would argue for absorbing more, or for option one being cheaper than feared); or B finding the solo path cannot observe status independently of the parsed line without restructuring — then option one becomes the smaller patch and I switch.


---

# Attachment: llm-council/active_judge/outputs/063-cycle7-accounting-proposals-F.md

I recommend preserve parsed file outcomes, then record every abnormal process as independent suite/process failure. This is smaller and sounder than rewriting passed files into crashes. A recovered retry may leave its file passed, but original abnormal process must remain visible and must block command success and cache reuse.

**FACT** `g217_exit3` and `retry_exit3` currently pass despite raw process status `3`; `silent_exit0` passes with no result. `retry_ok` passes only after relaunch. File 26, G-217, G-220; B1 preparation, section 3.

## Contract

**RECOMMENDATION** Define two separate values.

1. **Entry return code**: `test_fail` protocol line `exit_code`. This belongs to file test entry.
2. **Raw process status**: subprocess termination status. This belongs to one program attempt. It must never overwrite entry return code.

**RECOMMENDATION** Add suite-level attempt accounting, at minimum:

```cpp
bool process_failure;
int process_status;          // raw status, first abnormal status or retained attempt list
bool execution_incomplete;  // runner stopped/killed before normal accounting completed
```

Better: retain per-attempt records internally, then expose first status plus count if report schema must stay small.

```cpp
struct ProcessAttempt {
    int raw_status;
    bool abnormal;
    bool status_99;
    bool cancelled;
    bool had_complete_file_outcomes;
};
```

**RECOMMENDATION** Every started subprocess gets one attempt record after termination. Raw status nonzero means abnormal, including `99`. A normal raw status does not prove any file passed.

### Complete results

**RECOMMENDATION** If every expected file has parsed pass/fail outcome:

- Raw status `0`: file outcomes decide.
- Raw status nonzero: preserve parsed file outcomes exactly; set `process_failure = true`.
- Status `99`: set `process_failure = true`, classify process failure as timeout.
- Aggregate command fails whenever `process_failure` is true.
- Cache entry is never `all_passed` when `process_failure` is true.

**FACT** Current whole-file and one-file paths ignore nonzero status when every file has a result. File 26, G-217.

### Partial results

**RECOMMENDATION** Preserve every parsed file pass/fail outcome. Never infer pass for unresolved files.

- Started, no terminal result: mark unresolved file failed due to missing outcome. For raw status `99`, use timeout error; otherwise crash/missing-outcome error.
- Never started, run continues: retain current one-file retry route, once only.
- Never started, retry succeeds with parsed pass and raw status `0`: file passes.
- Never started, retry has parsed result but abnormal raw status: preserve parsed file outcome, record process failure.
- Never started, retry lacks terminal result: fail/crash that file; status `99` is timeout.
- Never started, fail-fast active: mark file cancelled/not run, not passed, and mark suite `execution_incomplete`.

**FACT** Existing retry occurs only for never-started files after abnormal whole-file termination, and only once. File 26, section 4.

### Absent results

**RECOMMENDATION** If no expected file has terminal result:

- Raw status `0`: every expected file is missing-outcome failure. Do not pass any file.
- Raw status nonzero: record process failure; classify each started unresolved file as crash or timeout; retry never-started files only when run continues.
- Raw status `99`: process timeout. Missing files remain non-passing even if no start line exists.

**FACT** Current code passes every file when no result exists and raw status is `0`. File 26, G-220.

### `retry_ok` and attempt evidence

**RECOMMENDATION** `retry_ok` file result remains passed after successful one-file retry. First whole-program status `3` remains recorded as abnormal process attempt. Suite has `process_failure = true`; command exits failure; cache cannot save or reuse it as passed.

This is deliberate. Successful retry proves file outcome, not health of first program attempt. Erasing first failure would retain false aggregate success under a different shape.

**FACT** `retry_ok` first attempt exits `3`, then one-file attempt emits pass and exits `0`. B1 preparation, section 3.

**RECOMMENDATION** `retry_exit3` likewise preserves parsed pass from retry, records both abnormal attempts, fails command, blocks cache. Do not rewrite B1 oracle. Extend oracle with separate file-outcome and process-attempt expectations.

## Aggregate, cache, reports

**RECOMMENDATION** Command exit must be nonzero when any of these holds:

```text
failed > 0
crashed > 0
compilation_errors > 0
process_failure == true for any suite
execution_incomplete == true for any suite
```

**FACT** Current command exit checks only failed, crashed, and compilation errors. File 26, section 6.

**RECOMMENDATION** Cache condition becomes:

```cpp
all_passed =
    compile_ok &&
    !process_failure &&
    !execution_incomplete &&
    failed == 0 &&
    crashed == 0 &&
    passed == test_count;
```

**FACT** Current cache condition lacks process and incomplete-execution state. File 26, section 7; G-222; G-223.

**RECOMMENDATION** Do not save cache entries for fail-fast-cancelled or never-started suites as passed. Retain original `test_count`; do not empty file lists. Every incomplete suite must rerun next command.

**FACT** Current fail-fast code empties never-started suites, making zero-of-zero `all_passed` and cacheable. File 26, G-222.

**RECOMMENDATION** JSON adds suite-level fields:

```json
"process_failure": true,
"process_status": 3,
"execution_incomplete": false
```

Keep per-file `exit_code` as entry return code. Do not put raw process status into that field.

**FACT** Current JSON has no process-status field, and per-file `exit_code` has mixed meanings in current paths. File 26, section 6; G-221.

**RECOMMENDATION** JUnit writes synthetic suite-process error testcase when `process_failure` is true, for example `<suite>::process-attempt-1`; include raw status and stderr. This makes JUnit failure count and visible failure agree with command failure without turning parsed passing files into failed files. For cancelled/missing files, emit skipped or error explicitly; never emit empty passing testcase.

**FACT** Current JUnit can emit an unresolved initial-value file as passing. File 26, G-224.

## Fail-fast and cancellation

**RECOMMENDATION** On fail-fast cancellation, retain suite file count and mark unstarted/killed work as incomplete. Parsed outcomes already obtained remain preserved. Output discarded by current kill path cannot support a pass claim; affected files are absent, not passed.

**FACT** Current runner kills running programs without reading output, then removes file lists from suites with no execution sign. File 26, section 5.

**HYPOTHESIS** Marking cancellation incomplete may expose more failures than current reporter shows. This is required because current state cannot distinguish “not run” from “all passed.” Voice B should verify reporter assumptions around `test_count`, skipped count, and failure detail rendering.

## Patch boundary

**RECOMMENDATION** Smallest patch boundary:

1. Add common post-process outcome finalizer in `testing_coordinator.cpp`.
2. Use it in whole-file path, one-file retry path, and `--unified`.
3. Add suite process/incomplete fields.
4. Change aggregate command, cache predicate, JSON, JUnit, and fail-fast cleanup.
5. Add regression seam around common finalizer.

Do not touch W0 pacing, enum patch, libraries, warning policy, limits, watchdog, or handle lifetime.

**FACT** Whole-file, one-file, and unified paths currently classify status differently; unified never reads status. File 26, sections 3, 4, 8.

**RECOMMENDATION** Include `--unified` in this repair, despite default-off status. It needs same rule: parsed outcomes remain; nonzero raw status records process failure; missing terminal outcomes never pass. Leaving it deferred leaves known false-pass path.

**RECOMMENDATION** Defer redesign of protocol crash/timeout emitters, per-file crashed fields, timeout mechanism, process draining, scheduler behavior, and retry policy. This patch consumes existing parsed lines and termination facts only.

## Permanent regression seam

**RECOMMENDATION** Extract a deterministic coordinator-local classifier taking:

```cpp
expected files
parsed terminal outcomes
parsed start markers
raw process status
stderr
run_stopping
attempt kind: run-all | one-file | unified
```

It returns file resolutions plus process/incomplete accounting. Production paths call it. C++ tests call same function. No test-only classification path.

Test table must include `g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, `unresolved_exit3`, status `99`, complete abnormal output, partial normal output, fail-fast cancellation, and unified equivalents.

**FACT** No existing test exercises `execute_suites_parallel` status classification or `all_passed`. File 26, section 9.

**HYPOTHESIS** A focused classifier test can build within one hour if added to an already buildable test target. Voice B must first verify which coordinator-related C++ target builds; existing `testing_coordinator_test.cpp` reportedly does not build. File 26, section 9.

## Cheapest matched real-runner experiment

**RECOMMENDATION** Reuse B1 fixture binaries, placeholders, driver route, fixed W0 pacing, six role names, `--no-suite`, `--no-fail-fast`, and same machine. Run unchanged runner first, then patched runner, with identical fixture copies and inputs. Keep all scratch only in `.sandbox/`.

Run two modes per runner:

1. Classification mode: existing B1-style fresh-cache runs. Compare file result, raw attempt statuses, suite process failure, command exit, JSON, and JUnit.
2. Cache mode: run same fixture twice without deleting trial `tests.json` between pair members. Verify no suite with process failure or incomplete execution is skipped as cached passed.

**FACT** Existing B1 driver removes trial `tests.json`, so its current route cannot test later cache skip. B1 preparation, section 6.

**RECOMMENDATION** Controls: fixture binary hash, copied executable hash before and after, placeholder bytes, no compilation, route lines, `tml.exe` identity per arm, same command, same W0 setting, restored cache manifest after experiment. Preserve stderr bytes and raw statuses as evidence.

**RECOMMENDATION** Acceptance threshold: every valid patched classification run has zero files passed without parsed terminal pass outcome; every nonzero raw process status appears as independent process failure; command exit is nonzero for `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, and `unresolved_exit3`; no failed/incomplete suite is cache-skipped in paired second run. `g217_ok` must remain passing with raw status `0`.

**RECOMMENDATION** Disconfirm this position if patched real-runner results show that preserving file passes plus independent suite failure causes duplicate counters, invalid JUnit XML, cache corruption, or a normal generated program can legitimately end `0` without a required terminal outcome. In last case, protocol contract needs revision before patch.

Evidence that would change position: measured proof that raw nonzero status is intentionally valid after complete protocol output, or a documented runner contract requiring retry recovery to erase first-attempt failure.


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


---

# Attachment: llm-council/bench/2026-12-06-cycle6-b1-results.md

# Cycle 6, stage B1: results (request 061)

Recorded 2026-12-06 at 06:19, by voice B. Stage B1 only, with the preparation of request 060
(`2026-12-06-cycle6-b1-preparation.md`), under `auth=061`. Labels: FACT (measured or read),
HYPOTHESIS, RECOMMENDATION. No B2, C or D; no build; no source change; nothing committed or
pushed. The preparation checks of reply 060 are not part of these measurements.

## 1. What ran

- 06:11:39 request. 06:12:18 manifest `before_b1`. Running before and after: `tml_daemon.exe`
  and `tml_mcp.exe`; neither had `tml_compiler.dll`, `tml_test.dll` or `tml_mcp.dll` loaded
  (Windows module list, checked before any library was replaced).
- 06:12:57 `install` (parked `tests.json`, six placeholders, six copies of the fixture
  `e248d91e...`). 06:12:58 first attempt of `run O 1`: refused by Windows before anything
  started (deviation 2).
- 06:13:16 to 06:13:24: O 1, O 2, O 3 (libraries of record, b0).
- 06:13:38 `swap x1`; 06:13:38 to 06:13:54: old 1, W0 1, old 2, W0 2, old 3, W0 3;
  06:13:54 `swap b0`.
- 06:14:03 `restore`: restored. 06:14:06 manifest `after_b1`.
- Each run, from the project folder: `<project>/build/debug/bin/tml.exe test
  --filter=runner_output_burst/c6_ --no-suite --no-fail-fast --no-color
  --output=json:.sandbox/c6_b1_<arm>_<n>.json`, console to `.sandbox/c6_b1_<arm>_<n>.log`;
  old and W0 with `TML_EXPERIMENT_POLL_ARM=<arm>` and
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_b1_trace_<arm>_<n>.txt`.

FACT: all nine runs valid. Every log has the six lines `[cache] Suite
compiler_runner_output_burst_c6_<role> exe found on disk (skip recompile)` and `0 suites
cached, 6 exe reusable, 0 need recompilation`; no build line and no
`C6-PLACEHOLDER-COMPILED`; every copy kept its hash; each run's trial `tests.json` was
removed; `g217_ok` passed with duration 1000. The runner exited 1 in every run (one crash),
after 2.2 to 2.9 s.

## 2. Results per role

FACT: identical in all nine runs (O, old and W0). Report = the JSON report; trace = the six
traced runs (old, W0), one line per launch: test index, exit status, class, requeued.

| Role | Correct outcome | Reported | Duration | Report `exit_code` | Trace (each traced run) |
|---|---|---|---|---|---|
| `g217_ok` | pass | passed | 1000 | 0 | -1, 0, passed, 0 |
| `g217_exit3` | not a pass | passed: FALSE PASS | 1000 | 0 | -1, 3, passed, 0 |
| `retry_ok` | pass | passed | 1000 | 0 | -1, 3, none, 1; then 0, 0, passed, 0 |
| `retry_exit3` | not a pass | passed: FALSE PASS | 1000 | 0 | -1, 3, none, 1; then 0, 3, passed, 0 |
| `silent_exit0` | not a pass (no outcome) | passed: FALSE PASS | 0 | 0 | -1, 0, passed, 0 |
| `unresolved_exit3` | crash | crash | 0 | 0 | -1, 3, crashed, 0 |

- `unresolved_exit3`'s error, decoded from the report, equals "[X003] CRASH: " followed by
  the 228 bytes of the oracle (ERR1, ERR2, TAIL_ERR, the tail without a line end) in 9 of 9.
- In the six traced runs, every launch's standard output and standard error byte counts and
  FNV-1a 64 equal the oracle (diagnostic only; not a byte verdict).
- Retries: one indexed relaunch per `retry_` role in each traced run. In O there is no trace:
  the reported duration 1000 implies at least one launch with `--test-index=0` (only that
  mode writes a result); "exactly once" is not observable in O.
- Console summary of every run: "Tests: 6, Passed: 5, Crashed: 1". The three false passes
  look exactly like real passes in the summary and in the report.

## 3. Comparisons and the locked reading

- FACT: O, old and W0 gave the same reported outcome, duration, error and report exit code
  for every role in every run. Old and W0 gave the same trace for every launch in all three
  matched pairs. No W0-only mismatch.
- Locked reading applied: any false pass blocks production acceptance, so production
  acceptance is blocked. The false passes are shared by O, old and W0, so they establish a
  baseline classification defect, not a W0 regression.
- Not shown by B1: exact captured bytes (counts and FNV only), programs alive at the same
  time, behaviour under several noisy programs, the cleaned patch.

## 4. A new fact: the report's exit code (G-221)

FACT: the report's `exit_code` was 0 for every test in every run, also for the three roles
whose programs exited 3, the crash included. In a whole-file run the branch that names a
started test without a result (`testing_coordinator.cpp` 642-657) sets `passed` and `error`
but never `exit_code`; only a fail event (582) or the one-test path without an event (770)
sets it. Filed as G-221 in review file 25; not repaired.

## 5. Identities and side effects

- FACT: manifest `before_b1` against `after_b1`: one entry differs,
  `build/debug/bin/plugins/tml_compiler.dll.bhash`: same 40 bytes and SHA-256
  (`71dfb4a2...`); its file time moved from 04:21:12 to 06:13:40, the second of the first x1
  run (old 1). Everything else equal: `tml.exe` `59f396b9...`, the libraries of record,
  the kept copies, `tests.json` `a3ddd6a3...`, no parked file, the cache folder (494 files by
  name, size and hash), git (diff hash, empty staged diff, 53 status entries: the records of
  request 060 and the judge's request 061, written before `before_b1`).
- FACT: the first run's log says `[incr] ... ir_gc=4 files/1MB`: the incremental compiler
  cache removed four files, about 1 MB, outside the manifest; later runs removed none.
  Which files is not known. HYPOTHESIS: the cleanup any first `tml` run after a pause does.
- Raw artifacts, kept in `.sandbox/` (local paths inside; not copied into the repository):

| Run | Console log | Report | Trace |
|---|---|---|---|
| O 1 | log 2167 bytes `eba2cf7f8cbefee8` | report 1970 bytes `14da68c6e28b9e7e` | trace none |
| O 2 | log 2165 bytes `832802251e3aca31` | report 1970 bytes `f5995b012ee7c6a9` | trace none |
| O 3 | log 2165 bytes `697951fae5e5bf20` | report 1969 bytes `93b8165de275d58c` | trace none |
| old 1 | log 2169 bytes `9eb61a814e306cd8` | report 1969 bytes `fa256ffa6199a63c` | trace 3484 bytes `7c6efe2a5aeb4c35` |
| w0 1 | log 2166 bytes `cbe4aa145c1d470f` | report 1970 bytes `99f14df852103de5` | trace 3477 bytes `8e80155897ab4ddd` |
| old 2 | log 2167 bytes `cf3de354cf81c7cc` | report 1970 bytes `fe41069314334b7a` | trace 3489 bytes `5383669df144ae0b` |
| w0 2 | log 2166 bytes `a5bcd9601707b0a5` | report 1970 bytes `c99abb21aa4708a2` | trace 3481 bytes `7d6eae091e24ee85` |
| old 3 | log 2167 bytes `83e139d77210d2cd` | report 1969 bytes `232dc14d8af36ec5` | trace 3481 bytes `510dfb9f38cce43d` |
| w0 3 | log 2166 bytes `87b7850bc9689344` | report 1970 bytes `91a6e8561d4e888f` | trace 3476 bytes `3dec76e9dd69b824` |

results table .sandbox/c6_b1_results.tsv: 54 rows, `df7b0732991e092b`

## 6. Predictions scored (B1 statements only, as written)

| Voice | Route and parser valid | `g217_exit3` false pass, all arms | `retry_exit3` false pass, all arms | `silent_exit0` false pass, all arms | `unresolved_exit3` exact crash | W0-only mismatch |
|---|---|---|---|---|---|---|
| A | 0.80, held | 0.90, held | 0.85, held | 0.90, held | 0.85, held | 0.05, did not occur |
| C | 95%, held | 99%, held | 98%, held | 99%, held | 97%, held | 3%, did not occur |
| D | 90%, held | 98%, held | 97%, held | 98%, held | 95%, held | 5%, did not occur |
| E | 0.85, held | 0.97, held | 0.93, held | 0.97, held | 0.90, held | 0.05, did not occur |
| F | 0.94, held | 0.98, held | 0.95, held | 0.99, held | 0.97, held | 0.03, did not occur |

Their per-role statements also held: C's raw statuses; D's table of retries and statuses and
the duration 0 of the crash; A's "no requeue" for `unresolved_exit3`; E's requeue entries in
the traces; F's single retry. Voice B, part 22: 207 held (93%); 208 held in the six traced
runs, in O only "at least once" is observable (85%); 209 held (93%); 210 held (88%); 211 held
(93%); 212 held (92%); 213 held (92%; see deviation 4 on when the libraries were checked);
224 held (70%): preparation in 13 minutes (the fixture by an agent, the oracle and the
driver by voice B), execution from authorisation to restoration in 2.5 minutes. Of 223
(overall) only the B1 part is observed (G-217 in O and both x1 arms); the rest is not
scored. B2 and later predictions are not scored.

## 7. Deviations

1. `--output json:<path>` was passed as `--output=json:<path>`: the parser takes this
   option only inline (`cmd_test_args.cpp` 283-287: "needs a value: --output=FORMAT:PATH").
   Same option, same value.
2. The first attempt of `run O 1` (06:12:58) failed before anything started: Windows did not
   resolve the relative program path; the driver now passes the absolute path of the same
   `build/debug/bin/tml.exe` (its hash checked before every run). The attempt's empty log
   was removed and the installed state checked unchanged before O 1 ran at 06:13:16.
3. The library paths corrected in reply 060 were used.
4. `tml.exe` and the libraries were checked before every run, at each swap and at the
   restoration, not after each run; the copies were checked after each run.
5. The retry count in O is implied, not observed (section 2).

## 8. Conclusion

- FACT: B1 is valid in 9 of 9 runs. Every run of every arm reports three programs that
  should fail as passed (`g217_exit3`, `retry_exit3`: G-217 in its whole-file and one-test
  forms; `silent_exit0`: G-220) and classes the unresolved program correctly. W0 changes no
  outcome.
- HYPOTHESIS: the false passes come from the classification code that O, old and W0 share
  (feasibility section 1); they predate W0.
- RECOMMENDATION: record G-217 (both forms), G-220 and G-221 as measured; repair nothing in
  this cycle's scope; run no B2, C or D on the strength of B1.
- Exact remaining blocker: under the locked contract W0 cannot be accepted for production
  while the runner counts a failing program as passed (G-217, G-220), a defect present in the
  binaries of record and outside the authorised repair scope. The missing decision, for the
  judge and the owner: either authorise a separate classification repair, validated on its
  own, before W0's acceptance is considered; or narrow W0's acceptance to the pacing change,
  with the classification defect tracked as a separate pre-existing blocker. Exact capture
  and programs running together (stage C) remain unmeasured either way.


---

# Attachment: llm-council/active_judge/docs/14-next-cycle-plan.md

# Next cycle: bounded runner outcome-accounting repair

## Question

Recommendation: determine smallest isolated runner change that prevents measured false passes and preserves abnormal process status, without changing W0 pacing or weakening acceptance gates.

Fact: Cycle 6 B1 found shared false passes in `g217_exit3`, `retry_exit3`, and `silent_exit0`; crash classification did not propagate into report `exit_code`. Sources: `llm-council/bench/2026-12-06-cycle6-b1-results.md`, findings G-217, G-220 and G-221 in `docs/analysis/general-review-2026-12/25-found-in-the-blocker-measurement-2026-12-06.md`.

Fact: W0-specific regression was not demonstrated. Production validation remains incomplete. Source: `13-w0-validation-blocked-decision.md`.

## Voices and sequence

1. Consult A, C, D, E and F independently. Supply factual dossier, B1 measurements and owner's constraints, excluding B's implementation recommendations. Request minimal repair boundary, explicit outcome contract, risks and disconfirming evidence. Responses at most 10,000 characters.
2. Conduct one cross-critique with proposals visible. Preserve dissent about attribution of process failures to already completed files and retry behavior.
3. Ask B for adversarial code review: exit-status collection, missing outcomes, report propagation, retry semantics, feasible patch boundary and bounded test cost. Distinguish report status from actual command exit status; do not infer one from other.
4. Lock experiment protocol and independent predictions before requesting code or measurements. Use Jev for discrete choices, including any choice dependent on D's proposal.
5. Request isolated code change and matched validation from B. Each request fits within one hour. If repair cannot fit authorized boundary, record exact missing decision and stop rather than expand silently.
6. Score predictions, obtain Jev classification and write synthesis. Resume W0 production validation only through separately locked authorization.

## Expected product

Recommendation: isolated, uncommitted outcome-accounting patch; permanent regression coverage; matched baseline and patched runs through real runner; raw process status, parsed outcomes, report fields and actual command exit status recorded separately. Preserve source and binary identities and exact fixture inputs.

Hypothesis: runner-local changes can repair measured outcome-accounting defects without changing producer protocol, watchdog or pacing. B must verify against code before authorization.

## Validation contract to lock before execution

Recommendation: use existing B1 fixtures and oracle as starting point. Compare unchanged and patched runner on same machine, same fixture binaries, same inputs and fixed pacing arm. Lock repetitions, controls, expected per-role outcomes, retry accounting and stop rules before execution.

Recommendation: acceptance requires no false pass for missing outcomes or abnormal termination; each scheduled result must be accounted for under explicit contract. Successful controls must remain successful. Process failure must remain visible even when completed file results are preserved. Report and command status must agree with their specified contracts. Any unexplained mismatch blocks acceptance; evidence cannot be replaced by aggregate counts alone.

Recommendation: add only cases needed to separate candidate fixes. Record exact output where capture correctness is claimed; lengths and FNV diagnostics alone do not establish exact capture. Do not claim concurrency coverage without measured simultaneous live processes.

Fact: existing locked gate says missing outcome is never pass, and pass after caught heap corruption clears nothing. These rules remain binding.

## Boundaries

Recommendation: do not modify enum patch, libraries, warning policy, timeout limits, watchdog design, handle lifetime or W0 pacing. No W2 tuning. Keep experimental binaries identifiable and preserve existing uncommitted work. No commit or push.

Repository constraints: scratch files only in `.sandbox/`; no temporary directories, repository copies, worktrees or destructive git operations. Build compiler only through `scripts\build.bat`. Keep `compiler-tml/` frozen. Never read `.env`. Use one build tree serially.

## Completion criterion

Recommendation: close with measured retain/revise/reject decision for bounded accounting patch, scored predictions and regression evidence, or exact unresolved decision with evidence. Documentation alone is not completion: cycle must produce code or new measurements unless blocked authorization requires explicit closure.

Fact: this work does not clear enum acceptance, historical timeout events, H12, or W0's outstanding warning-free burst, exact-capture, concurrent-run and cleaned-production-build gates. Those remain open under prior decisions.
