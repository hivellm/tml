I support sticky unsuccessful execution for every nonzero raw process status. Preserve reported file outcomes, but never let retry, cancellation, or incomplete output turn suite, command, cache, JSON, or JUnit into success.

**FACT — file 26, G-217, G-220, G-221.** Current runner ignores nonzero status after complete result lines, infers passes from absent output plus status 0, and conflates raw process status with file `exit_code` in one retry path only. **FACT — B1 results, §2.** `retry_ok` has first status 3 with no file result, then indexed pass with status 0; `g217_exit3` and `retry_exit3` report passes despite status 3.

## Contract choice

**RECOMMENDATION.** Select A/C/D/F contract: every started attempt retains raw status; every nonzero status latches suite-level unsuccessful execution. A clean retry may resolve final file outcome, but cannot erase earlier attempt failure. This is required by binding rule: “pass after caught heap corruption clears nothing.” **FACT — plan file 14, Validation contract.**

**RECOMMENDATION.** Reject E absorption rule. E permits `retry_ok` aggregate success after status 3 because first attempt emitted no terminal file result. Existing retry trigger is abnormal grouped termination plus never-started files. **FACT — file 26, §3–4.** First `retry_ok` attempt ended abnormally; clean retry proves file outcome only, not health or validity of prior execution. Absorption creates special exception without evidence that status 3 is harmless. **HYPOTHESIS.** It can hide launch/runtime faults which occur before first test start.

**FACT — B1 preparation, §3; B1 results, §2.** B1 measures current classifications and statuses. It does not establish intended semantic meaning of “correct outcome: pass” for aggregate suite health. Thus E cannot treat B1’s file-pass oracle as proof that original abnormal attempt may be cleared.

**RECOMMENDATION.** Preserve `retry_ok` file pass. Mark suite unsuccessful, command exit 1, cache ineligible. Report both attempts. This preserves B1 file evidence and binding sticky-failure rule.

## File outcomes versus aggregate execution

**RECOMMENDATION.** Separate:
- File terminal disposition: pass, fail, crash, timeout, missing result, not-run/cancelled.
- Attempt record: expected indices, started indices if known, accepted terminal results, raw status if process launched, cancellation reason.
- Suite success: all required files passed, no missing/cancelled file, no abnormal/incomplete/cancelled required attempt.
- Command success: all selected suites successful.

**FACT — file 26, §1–4.** File fail-line `exit_code` is file-entry return code; raw process status is separate and currently not retained generally. **RECOMMENDATION.** Never place raw status into legacy file `exit_code`.

**RECOMMENDATION.** Require raw status for every launched attempt, not merely one suite status. A suite may have grouped attempt plus indexed retries with different statuses. Suite-level summary may expose first abnormal status and failure count, but cannot replace attempt records. This is essential for `retry_ok`, `retry_exit3`, and diagnosis.

## Missing results after normal exit

**RECOMMENDATION.** Status 0 plus missing required terminal result is incomplete execution and unsuccessful. Preserve accepted file lines. Mark each unresolved expected file `missing result` if launched/started; mark never-launched or cancelled slots `not run/cancelled`. Do not retry either class merely because status was 0.

**FACT — file 26, §3–4, G-198, G-220.** Current status-0 paths leave partial results uncounted or mark absent results passed. **RECOMMENDATION.** Fix both without expanding retry policy: existing retry remains only never-started files after abnormal grouped attempt, once, while run is not stopping.

**Correction to A.** A proposes marking all missing files after normal exit as failed. That prevents false pass, but loses distinction between “started but no terminal result” and “never launched.” **RECOMMENDATION.** Use explicit missing/not-run dispositions internally; reporters may render both as errors where needed. This distinction matters for fail-fast and future diagnostics.

## Fail-fast and cache

**FACT — file 26, §5, G-222.** Stop path kills running programs without reading output, then empties never-started suite file lists and sets `test_count = 0`; cache can store zero-of-zero as passed.  

**RECOMMENDATION.** Do not empty file lists. Preserve expected slots and mark untouched work `cancelled/not run`; mark killed attempts cancelled with unknown terminal output. Existing accepted outcomes remain. Fail-fast must trigger on execution failure and incomplete execution, not only file failures.

**RECOMMENDATION.** Cache success predicate must require: compilation success, all required files explicitly passed, no cancelled/missing outcome, and no failed/incomplete/abnormal attempt. Cache writer should not create successful entries for unexecuted suites. Existing old successful cache entries need invalidation/versioning unless B verifies runner artifact hash invalidates them. **FACT — file 26, §7, G-223.** Current cache predicate lacks these conditions; compiler hash invalidates entries, but attachment does not prove runner-only change changes it.

**Objection to A minimal cancellation skip.** Skipping cache write only for suites with “no execution sign” may leave partly cancelled suites or killed running suites ambiguously successful. **RECOMMENDATION.** Make cancellation/incompletion explicit in success predicate, not only cache-writer skip.

## JUnit and reports

**FACT — file 26, G-224.** JUnit can emit a counted-nowhere file as passing.  

**Assessment of A claim.** **HYPOTHESIS.** A is correct only for missing-result cases: once every missing file gets a failure/error disposition, existing per-file JUnit emission should no longer render that file as pass. It does not repair JUnit for all-files-reported then abnormal exit, because every file can remain a pass and JUnit has no existing process-failure testcase. **FACT — file 26, §6.** JUnit counts only file failure/crash fields and has no process status field. Therefore A’s “fixed transitively” claim is insufficient for `g217_exit3` and `retry_exit3`.

**RECOMMENDATION.** Emit:
- One testcase per file.
- Missing-result file: `<error>` or `<failure>`, consistently chosen.
- Cancelled/not-run file: `<skipped>`.
- One synthetic runner-attempt testcase per abnormal/incomplete/cancelled required attempt: `<error>` with raw status and reason.

**RECOMMENDATION.** Count synthetic testcases in root and suite `tests`; count `<failure>` in failures and `<error>` in errors; count skipped only from emitted skipped cases. Do not leave `tests` at file count while adding synthetic testcase, as E proposes. That makes XML element count disagree with attributes. **EXTERNAL (unverified).** JUnit consumers often validate or display totals from attributes. B must inspect project CI/report consumers and parse generated XML to confirm compatibility.

**RECOMMENDATION.** JSON needs file disposition, suite success/completeness, and attempts with raw status. Console must show file totals separately from attempt failures. Quiet mode should still write explicitly requested JSON/JUnit artifacts. **FACT — file 26, §6.** Current `--quiet` suppresses JSON output. This is report correctness, not optional polish, if requested artifacts are validation evidence.

## Competing boundaries

**Objection to A/E smallest patch.** Suite booleans plus one status can block command/cache, but cannot faithfully represent multiple attempts, cancellation, and JUnit process failures. **HYPOTHESIS.** Their boundary risks reporter/cache consumers independently rebuilding incompatible success rules.

**Objection to C/D/F broad contract.** Full explicit outcome enums, attempt lists, parser validation, unified routing, and synthetic JUnit can exceed “smallest” patch. Still, common finalization and explicit terminal state are sound minimum architecture.

**RECOMMENDATION.** Smallest sound permanent boundary:
1. Add runner-local `AttemptRecord` and explicit final file disposition.
2. Add one shared finalizer for grouped and indexed attempts.
3. Derive suite success, command exit, cache eligibility, JSON, console, and JUnit from final states.
4. Preserve slots during fail-fast; no scheduler, watchdog, pacing, process-drain, runtime, compiler, or retry-policy change.

**RECOMMENDATION.** Essential parser validation: terminal index belongs to attempt’s requested set; indexed retry must report requested index; duplicate/conflicting terminal lines become protocol/accounting failure. This prevents unrelated line from satisfying missing slot.  
**RECOMMENDATION.** Optional now: broader malformed-log redesign, ordinary nonprotocol-output changes, and changing ignored suite-end semantics.  
**RECOMMENDATION.** Explicit outcome enums are essential internally; public JSON string schema can be additive. Boolean-only state cannot distinguish missing, cancelled, crash, and pass.

**RECOMMENDATION.** Timeout diagnostic wording change is optional except consistency: status 99 must retain raw status and unsuccessful execution in all paths. Do not claim watchdog kill or configured elapsed limit. **FACT — file 26, G-201, G-221.** Existing message cites runner limit though status 99 comes from in-program limit; paths differ. Limits, watchdog, and pacing stay untouched.

## `--unified`

**FACT — file 26, §8.** `--unified` never reads process status and lacks crash accounting.  

**RECOMMENDATION.** Do not claim runner repair while leaving `--unified` silently false-successful. Either route it through shared finalizer now, or refuse `--unified` before execution/cache access with clear unsupported-accounting error. This refusal changes only runner-local availability of known-unsound `--unified`; it does not change compiler, runtime, libraries, W0, watchdog, or normal test subsystem availability.

## Unified decision

**RECOMMENDATION.** Integrate shared accounting now if B confirms bounded patch and build feasibility. If not feasible within authorized task, explicitly defer only with bounded acceptance claim: normal grouped and indexed paths repaired; `--unified` refused; coverage/link-fallback paths audited for shared finalizer use. Do not accept silent deferral with `--unified` enabled.

**RECOMMENDATION.** Refuse execution pending repair only if shared finalizer cannot cover normal and indexed paths without duplicated classification. This refusal is runner-local accounting protection, not subsystem shutdown.

## Regression seam and protocol

**RECOMMENDATION.** Permanent seam: deterministic production `finalize_attempt(...)` returning file dispositions, attempt record, suite flags, and cache eligibility inputs. Production grouped/indexed paths call it. Buildable test target required; existing coordinator tests do not build. **FACT — file 26, §9, G-100.**

**RECOMMENDATION.** Cheapest matched unchanged/patched protocol, after B feasibility review:
- Same B1 fixture binaries, placeholders, command route, inputs, W0 setting, and runner execution path.
- Fresh-cache classification arm plus retained-cache pair.
- Record per-role file disposition, every raw attempt status, attempt order/count, suite success/completeness, command status, JSON, JUnit element counts/attributes, and cache skip on second run.
- Add isolated abnormal-complete role selection and isolated silent-normal selection. Existing six-role aggregate already exits 1 due to crash. **FACT — B1 results, §1–2.**
- Add fail-fast arm for cancellation/cache behavior. **FACT — file 26, G-222 is not measured.**

No prediction should lock before B confirms patch and protocol feasibility. Evidence changing position: documented contract that clean retry erases prior abnormal attempt; measured legitimate nonzero status after valid suite completion; or B finding common finalization cannot reach all normal paths within boundary.
