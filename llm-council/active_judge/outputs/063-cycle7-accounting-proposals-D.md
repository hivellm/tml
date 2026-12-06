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
