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
