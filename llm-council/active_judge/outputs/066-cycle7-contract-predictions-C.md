**RECOMMENDATION:** Proceed with bounded runner repair, but correct protocol validity rules before execution. Defer `--unified` integration and MCP structured fields to separate requests, explicitly exclude `--quiet` reporting, and retain retry and fail-fast triggers.

**HYPOTHESIS:** Corrected protocol will distinguish file outcomes from process outcomes without changing pacing. Highest-risk mismatch concerns cancellation accounting and its trace oracle, not ordinary status-1 failures.

## Sources and scope

**FACT:** Source references below use `feasibility §N` for `2026-12-06-cycle7-feasibility.md`, `protocol §N` for `2026-12-06-cycle7-protocol-proposal.md`, and finding IDs from file 27. Section references identify attachment claims without assigned finding IDs.

**RECOMMENDATION:** Treat this response as prospective scope lock. No earlier response from this voice is supplied, so no specific earlier dissent can be reconstructed.

## Blocking protocol corrections

**RECOMMENDATION:** Accept thresholds only after these exact changes. These changes clarify validity and oracles; they do not relax existing gates.

1. **Make E7 cancellation validity explicit.** Record actual executor concurrency and launch membership. Let `L` mean slow programs launched before cancellation. Valid E7a requires `fail_exit1` to launch and fail before any slow program completes, at least one slow program to be killed, and at least one slow program never to launch. P must report eight not-run files, `L` killed attempts with null status, and `8 − L` never-launched files without attempts. Do not hard-code seven killed and one never launched unless launch evidence establishes that split. An invalid scheduling pattern requires harness correction within the existing revision allowance, not reinterpretation as passing cancellation evidence.

2. **Limit trace status equality to observed exits.** For attempts ending `exited`, JSON status must equal trace `exit=`. For attempts ending `killed`, JSON status must be null; any trace value obtained during termination must not become an observed exit status. Never-launched work must have no attempt. Pure tests must likewise require null when launch failure or runner timeout leaves status unobserved.

3. **Separate file counters from attempt counters.** Replace “a counter not derivable from dispositions” with: “File counters must be derivable from file dispositions; process-failure counters must be derivable from abnormal attempt records; run counters must equal their suite aggregates.” Otherwise valid sticky failures violate literal rejection rule.

4. **Resolve repetition wording.** E1–E7 retain three repetitions per arm. E8 retains one run per listed scenario per arm, as specified in protocol §3. E9 compares recorded hashes from each paired E7 repetition. Acceptance must say this explicitly rather than imply three E8 repetitions.

**FACT:** E7’s proposed split is conditional on concurrency, while acceptance currently requires attempt statuses to equal trace `exit=` without distinguishing killed attempts. Process failures also arise from attempts rather than file dispositions. These conflicts occur in protocol §§3, 4, 7 and feasibility §§3–4.

**RECOMMENDATION:** Keep existing stop rules, route checks, immutable fixture checks, restoration checks, clean-control equality and rejection conditions otherwise unchanged. Optional O1–O5 remain unauthorized.

## Recorded predictions

**HYPOTHESIS:** Probabilities below express confidence before execution, not measured rates. “Agreement” means complete corrected oracle agreement across prescribed repetitions, not selected counters.

| Scenario | Forecast for U | Forecast for P | Agreement probability, U / P |
|---|---|---|---|
| E1 | Five files pass; `unresolved_exit3` crashes. Command exits 1. | Four files pass; `silent_exit0` becomes missing and counts failed; `unresolved_exit3` crashes. Five process failures remain recorded. Command exits 1. | 0.97 / 0.90 |
| E2 | Five files pass; command exits 0. | Four pass, one missing/failed, four process failures. Command exits 1. | 0.96 / 0.92 |
| E3 | Clean pass; command exits 0. | Same file outcome and command exit; no process failures. Only authorized additive fields differ. | 0.99 / 0.97 |
| E4 | Retry produces file pass and command exit 0. | Retry produces file pass, but first abnormal attempt remains sticky. One process failure; suite success and cache success false; command exits 1. | 0.97 / 0.94 |
| E5 | Two pass, `fail_exit1` fails with file `exit_code` 1, and `retry_unresolved3` crashes with reported file `exit_code` 3. Command exits 1. | Three failed files, including two missing results; one crashed file. Three process failures. Ordinary complete status-1 failure adds none. Crashed file retains file `exit_code` 0 rather than borrowing process status. Command exits 1. | 0.92 / 0.85 |
| E6 | One pass and one skipped; command exits 0; cache success false. | One pass and one missing/failed; no process failure from status 0; command exits 1; cache success false. | 0.94 / 0.93 |
| E7a | Failing file remains failed; cancellation clears slow suites’ selected files, permitting false cache successes with zero test counts. Command exits 1. | Failing file remains failed. Eight slow files remain selected and not run; killed attempts carry null status; never-launched files have no attempt. All slow cache successes false. Command exits 1. | 0.86 / 0.83 |
| E7b | Eight false cached successes skip execution; command exits 0. | Eight reusable programs execute and pass; successful entries contain one selected file each. Command exits 0. | 0.91 / 0.91 |
| E8 | Existing malformed accounting persists: crash presentation disagrees with error accounting; missing file appears passing; canceled files disappear. | JSON-independent JUnit accounting matches emitted elements; missing files have failures, canceled files have skipped children, and abnormal attempts have separate process-error cases. | 0.93 / 0.85 |
| E9 | Stored compiler hash differs from P’s. | Stored compiler hash differs from U’s. | 0.99 / 0.99 |

**FACT:** Expected counts and U behavior above come from protocol §4, whose entries distinguish prior measurements from code predictions. They are not new measurements.

**HYPOTHESIS:** Joint probability that U matches every corrected scenario oracle is 0.80. Joint probability that P passes every corrected acceptance check on first matched execution is 0.70. These are joint judgments, not products of independent scenario probabilities.

**HYPOTHESIS:** Most likely concrete mismatch is an E7 attempt record retaining a numeric status for a killed child, or a stopped suite losing a selected file during tally/application. Probability that this cancellation family causes first P mismatch is 0.15. Any such result rejects P; correct file totals alone cannot compensate.

### File dispositions versus process evidence

**RECOMMENDATION:** Preserve these oracle distinctions exactly:

- Accepted pass remains pass even when its process ends abnormally.
- Accepted fail remains fail; ordinary dispatcher failure is not automatically process failure.
- Missing outcome after normal completion becomes missing/failed, without retry.
- Abnormal attempts remain sticky after successful retry.
- Cancellation produces not-run files, not fabricated passes or missing-result failures.
- Process status belongs to attempt records, never to file return-code fields.
- Cache success requires complete successful file accounting and no abnormal attempts.
- Command success requires successful run accounting, not merely zero failed assertions.

**FACT:** These distinctions are specified in feasibility §3. One-file process-status copying and launch-failure double counting are existing defects; launch-failure double counting is file 27, G-225.

**HYPOTHESIS:** P’s JSON will expose E4 most clearly: passed file, unsuccessful suite, initial status 3 marked abnormal, retry status 0 marked normal, and command exit 1. U will expose no equivalent attempt structure and will return success. Probability of this complete P representation matching oracle is 0.94.

### JUnit details

**HYPOTHESIS:** P’s E1 JUnit output will contain six file cases and five additional process-error cases. Its file children will include one missing-result failure and one crash error. P’s E6 output will contain two file cases, including one missing-result failure. P’s E7a output will contain nine file cases, including eight skipped children and one ordinary failure, without process-error cases for cancellation.

**FACT:** These expected elements follow protocol §4 and feasibility §§3–4: only abnormal attempts receive `[process]` cases; cancellation is recorded separately.

**RECOMMENDATION:** Assert each emitted case’s identity and child type, not only root arithmetic. Matching totals can conceal replacement of a missing file with a synthetic case.

## Status 1, retries and fail-fast

**RECOMMENDATION:** Accept B’s status-1 exception exactly as written: status 1 is non-abnormal only when that attempt accepted at least one fail outcome and accounted for every required file. Apply membership validation before evaluating completeness.

**HYPOTHESIS:** This exception avoids duplicate process blame for ordinary test failure without hiding the failure: file disposition still prevents suite, cache and command success. A status-1 attempt with missing outcomes must remain abnormal, even if it accepted another file’s fail line.

**FACT:** Dispatcher-generated failure exits support this exception; retries currently depend on nonzero whole-file status, never-started files and absence of stopping. Fail-fast does not currently stop on every abnormal process. Sources: feasibility §§3, 7–8.

**RECOMMENDATION:** Preserve those retry and fail-fast triggers. Do not silently substitute “abnormal” for “nonzero” in retry logic. Missing-result failures may activate existing failed-count trigger; all-pass abnormal attempts must still fail final command without newly latching fail-fast.

**RECOMMENDATION:** Do not claim this repair makes fail-fast stop on first process fault. That stronger behavior remains separate policy work.

## R1 and unchanged drain tests

**HYPOTHESIS:** Probability that completed R1 finalizer tests pass all prescribed repeated runs is 0.92. Most likely R1 defect is required-set handling: prefailed files incorrectly satisfy completeness, receive duplicate launch failures, or accept outcomes outside membership.

**HYPOTHESIS:** Probability that existing drain tests remain green across prescribed repetitions under unchanged pacing is 0.97. Any new repeatable drain failure disproves this forecast and blocks progression; no timing threshold may be widened.

**FACT:** R1 adds pure outcome logic and unit tests; process layer and pacing remain outside repair boundary. Production execution seam calls `execute_suites_parallel`. Sources: feasibility §§4, 10–11.

**RECOMMENDATION:** Keep both test layers. Pure tests do not exercise production orchestration. Execution tests bypass discovery, compilation and cache, but call production executor; this narrower path is justified for deterministic cancellation and launch-failure coverage. Matched CLI runs must retain responsibility for command exit, routing, reporters and cache behavior.

## Smallest viable scope

### `--unified`: bounded deferral

**RECOMMENDATION:** Choose bounded deferral with explicit exclusion: “Acceptance covers default executor, not `--unified` outcome accounting.” Track integration before any gate adopts it or before default status changes. This is release-scope exclusion, not owner-only subsystem freeze.

**FACT:** `--unified` uses separate execution path, lacks current gate consumers, and has unresolved false-success cases, including zero-test link failure. Sources: feasibility §5; file 27, G-226.

**HYPOTHESIS:** Global `passed == total_tests` check does not cure every unified crash: a crash after all accepted passes can still satisfy equality. No claim of complete unified crash protection is justified.

### MCP structured fields: separate follow-up

**RECOMMENDATION:** Choose separate follow-up, not optional work during this experiment. Acceptance must exclude structured MCP success accounting. Follow-up should add actual command `exit_code` and `process_failures`, with tests proving an all-pass abnormal process cannot appear as structured success.

**FACT:** Structured MCP currently parses counters and failure lines without returning command status; text mode uses status. Updating server requires separate rebuild/restart step. Source: feasibility §6.

**RECOMMENDATION:** Do not use structured MCP counters alone to judge this repair. New failure diagnostic helps visibility but does not replace machine-readable outcome fields.

### Quiet reporting: exclusion

**RECOMMENDATION:** Exclude `--quiet` report generation now. State explicitly that report guarantees require reporting enabled and do not cover `--quiet --output=...`. Quiet command exit must still use shared success predicate; exclusion must not permit false exit 0.

**FACT:** `--quiet` disables every report at command layer. Source: feasibility §9.

**RECOMMENDATION:** Keep follow-up narrow: explicit report-output behavior under quiet mode, not reporter redesign.

## Execution boundary and evidence that changes position

**RECOMMENDATION:** Authorize only staged bounded requests already needed for R1–R6. Each coding or experiment request must fit one hour, remain inside project folder, and build only through `scripts\build.bat`. If boundary cannot fit, stop and return scope decision rather than silently extend request. Do not touch `compiler-tml/`, add runtime code, run optional scenarios, or relax existing gates.

**RECOMMENDATION:** Change acceptance position if P shows any sticky failure erased by retry, canceled success cached, unobserved status serialized as zero, selected file omitted, or JUnit case/count inconsistency. Reject patch rather than reinterpret contract.

**RECOMMENDATION:** Reconsider bounded deferrals if B finds an existing gate using `--unified`, acceptance tooling depending solely on MCP structured success, or required automation depending on quiet structured output. Those findings would make exclusions operationally insufficient.

**HYPOTHESIS:** Exact corrected oracle agreement, unchanged clean control, green drain tests and byte-identical restoration would support accepting this bounded accounting repair. They would not establish correctness for excluded modes, real compiled-program behavior, or external report consumers.
