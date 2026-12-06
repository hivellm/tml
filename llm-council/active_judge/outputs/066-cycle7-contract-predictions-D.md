**RECOMMENDATION — Position.** Proceed with bounded runner repair, but correct acceptance wording before execution. Choose explicit `--unified` deferral, separate MCP follow-up, and explicit quiet-report exclusion; do not claim complete command-surface coverage.

**HYPOTHESIS — Forecast.** P will meet corrected outcome oracle more often than not; cancellation/cache accounting is most likely concrete mismatch. No earlier statement from this voice appears in attachments, so no prior dissent can be reconstructed.

## Scope lock

**FACT — Sources.** Below, “feasibility” means `2026-12-06-cycle7-feasibility.md`; “protocol” means `2026-12-06-cycle7-protocol-proposal.md`. Findings have G identifiers where supplied; otherwise section numbers identify attached evidence. Code-read predictions remain unmeasured.

**RECOMMENDATION — Smallest viable boundary.** Include finalizer, required-index membership, disposition-derived file counters, attempt records, cancellation retention, success predicates, command exit, console, JSON, JUnit, and production-execution regression seam. Exclude process-layer changes, pacing changes, dispatcher changes, retry-policy changes, and new stop triggers. This boundary repairs accounting without changing execution policy.

**FACT — Boundary support.** Coverage and per-file link fallback share repaired execution loop; `--unified` does not. Structured MCP parses console output separately, while quiet disables every report. Sources: feasibility §§5–6, 9–10; file 27, G-226.

**RECOMMENDATION — `--unified`.** Choose bounded deferral with explicit acceptance exclusion. Track integration as prerequisite before any gate adopts this mode or it becomes default. Do not describe shared command-success predicate as complete protection: an abnormal exit after every file reports pass can still satisfy `passed == total_tests`, and zero-test link failure remains outside repaired accounting.

**RECOMMENDATION — MCP.** Choose separate follow-up for structured `exit_code` and `process_failures`. Current acceptance must exclude structured MCP correctness, not imply that new diagnostic text provides equivalent machine-readable success semantics. Separate follow-up requires separate authorization; optional R7 is not authorized here.

**RECOMMENDATION — Quiet.** Exclude quiet-report behavior explicitly. Do not combine its report-enablement change with accounting repair. Acceptance covers report-producing invocations specified by protocol, not `--quiet` combined with report options.

**RECOMMENDATION — Authority and limits.** These exclusions bound this repair, not freeze subsystems. Authorize essential work only, with each request capped at one hour, inside project folder on owner’s Windows machine. Build only through `scripts\build.bat`; leave `compiler-tml/` untouched. No optional scenarios, no gate relaxation, no new C++ runtime code.

## Contract versus execution policy

**RECOMMENDATION — Status-1 exception.** Accept B’s exception exactly: observed status 1 is non-abnormal only when that attempt accepted at least one fail outcome and every required file has accepted outcome. Exclude prefailed files from required set; enforce membership before evaluating completeness. Retain raw status 1 in attempt record. File failure already makes suite and command unsuccessful.

**FACT — Basis.** Dispatcher emits status 1 for complete failing runs; current retries depend on whole-file nonzero status, never-started files, and run not stopping. Sources: feasibility §3, points 3–5.

**RECOMMENDATION — Sticky failure.** Keep abnormal attempts sticky across successful retries. `retry_ok` must finish with passed file, unsuccessful suite, false cache success, process-failure record, and command exit 1.

**RECOMMENDATION — Retry and fail-fast.** Accept unchanged trigger logic for this repair. Missing results newly counted as failed can activate existing fail-fast check; abnormal attempts whose files all passed do not add a new stop trigger. Do not advertise this as “stop at first abnormal process.” That policy would change retry observability and needs separate decision.

## Blocking protocol corrections

**RECOMMENDATION — Correct these before execution.** Current wording has several acceptance ambiguities. Keep existing repetition thresholds and rejection gates; make comparisons exact as follows.

1. **E3 equivalence must exclude timing and arm identity.** Compare file outcomes, legacy semantic counters, command exit, and cache-success semantics. Permit new fields and expected compiler-hash differences. Record durations, trace timestamps, and byte hashes, but do not require cross-arm equality. “Any difference beyond new fields” otherwise rejects harmless timing variation.

2. **Separate file counters from attempt counters.** Replace “a counter not derivable from dispositions” with: “File counters must derive from file dispositions; process-failure counters must equal abnormal-attempt counts; JUnit counters must derive from emitted cases.” Sticky process failure cannot derive from passed file disposition alone.

3. **Define cancellation status comparison.** For attempts ending `exited`, require JSON status equal observed trace exit status. For killed attempts with no observed exit status, require JSON status `null`; never compare a synthetic trace exit value as observed status. Require no attempt record for never-launched work. If trace cannot distinguish observed status from synthetic value, use recorded end/observation evidence for this check and reject invented numeric status.

4. **Make E7 scheduling validity explicit.** Record effective concurrency. Require failing role to complete before any slow role produces accepted outcome. Require at least one killed attempt and at least one never-launched selected program to claim both cancellation branches were exercised. Expected killed count equals launched slow programs; expected never-launched count equals remaining selected slow programs. Do not hard-code seven killed unless concurrency and launch evidence support it. If scheduling violates this condition, mark E7 invalid, not accounting failure; use existing bounded revision rule.

5. **Preserve historical bytes, not historical defective P outcomes.** R4’s requirement that B1 roles “match `.sandbox/c6_oracle.json`” must mean fixture output bytes and raw statuses. P’s dispositions and suite outcomes must match new contract oracle. Historical false passes cannot simultaneously remain expected patched outcomes.

**RECOMMENDATION — E9 interpretation.** Keep hash inequality as essential check, but name it “cache identity changed,” not measured cross-arm invalidation. Cross-arm deletion and rebuild remain code-supported inference, not demonstrated behavior; optional O2 remains unauthorized.

**FACT — Cache evidence.** Runner DLL content participates in compiler hash; mismatched stored hash clears success and deletes referenced programs. Sources: feasibility §2. This supports boundary without adding cache-format version, but makes real-cache parking mandatory.

## Recorded predictions

**HYPOTHESIS — Probability meaning.** Probabilities below are subjective forecasts, not measured frequencies. Each row predicts agreement across its prescribed repetitions, conditional on valid harness routes and corrections above. Desired P contract remains mandatory regardless of forecast probability.

| Scenario | U forecast | P forecast and desired contract | Oracle agreement probability, U / P |
|---|---|---|---|
| E1 | Five files pass; `unresolved_exit3` crashes; command exits 1. | Four files pass; `silent_exit0` is missing/failed; `unresolved_exit3` crashes. Five abnormal attempts remain recorded; command exits 1. | 98% / 88% |
| E2 | Five pass; command exits 0 despite abnormal processes. | Four pass, one missing/failed, four process failures; command exits 1. | 96% / 90% |
| E3 | Clean pass; command exits 0. | Clean pass, no process failures, successful suite; command exits 0. | 99% / 98% |
| E4 | File passes; command exits 0. | File passes after retry; attempt statuses are 3 then 0. First failure stays sticky; suite unsuccessful, cache success false, command exits 1. | 97% / 94% |
| E5 | Two pass, ordinary fail remains failed, unresolved retry crashes with report `exit_code` 3; command exits 1. | Two missing results plus ordinary failed file give Failed 3; unresolved retry crashes. Three process failures. Ordinary complete status-1 failure is not abnormal. Crashed file’s report `exit_code` stays 0; process statuses remain in attempts. Command exits 1. | 90% / 84% |
| E6 | One passes, other is skipped; command exits 0; cache success false. | One passes, other is missing/failed; no abnormal process; command exits 1; cache success false. | 94% / 94% |
| E7a | Ordinary fail remains; slow suites lose selected slots and save zero-test success entries; command exits 1. | Ordinary fail remains without process failure. All slow selected slots remain not run; killed attempts have null status, never-launched programs have no attempt. Cache success false; command exits 1. | 85% / 78% |
| E7b | Eight false cached successes suppress execution; command exits 0. | Eight programs execute through reusable executables, pass, and save successful entries with retained file counts; command exits 0. | 87% / 83% |
| E8 | Historical crash/category inconsistency remains; missing suite member looks passed; cancelled slots disappear. | JUnit represents every selected file, adds process-error cases, marks not-run files skipped, and has exact element-derived counts. | 91% / 82% |
| E9 | Stored arm hashes differ. | Stored arm hashes differ. This does not itself execute migration. | 99% / 99% |

**FACT — Numeric oracle provenance.** Outcome counts and statuses in table come from protocol §4, with role behavior from §2. G-198, G-220, G-222 and G-224 are cited there; process/file distinction comes from feasibility §3. Probability values are forecasts supplied here.

**HYPOTHESIS — JSON and command forecast.** P will retain file disposition independently of attempt status, emit null for unobserved killed status, and use unsuccessful suite/run predicates for sticky failures. Command exits will match table even where file pass counts alone appear clean. Probability of all required JSON fields and command exits matching across essential scenarios: **85%**.

**HYPOTHESIS — Most likely concrete mismatch.** E7 will retain eight selected slots correctly but leave one cache count or not-run tally inconsistent after stop, or harness will assume launch distribution not established by trace. Second concern is E8 aggregate counts treating synthetic process cases as file cases.

**HYPOTHESIS — Whole-protocol forecast.** Probability of complete corrected oracle agreement on first valid matched execution: **65%**. Any valid semantic mismatch falsifies forecast of complete agreement; it does not justify weakening acceptance.

## R1, drain tests, and evidence

**HYPOTHESIS — R1.** Probability that R1 finalizer tests pass all prescribed three runs after bounded implementation: **85%**. Most likely failure is required-set handling around prefailed files or complete status-1 exception. Desired result remains every contract row passing, including sticky failures, membership, conflicts, killed and never-launched cases.

**HYPOTHESIS — Drain tests.** Probability existing drain tests remain green across prescribed three runs under unchanged W0 pacing: **95%**. Any drain failure contradicts forecast and must be investigated without changing pacing or relaxing existing gate.

**FACT — Test-path limitation.** Pure finalizer tests bypass process execution; exported-loop tests invoke production execution loop with fabricated compile results, bypassing discovery, compilation and cache. Matched CLI runs use fixture executables instead of compiler-produced user programs. Sources: feasibility §10; protocol §10.

**RECOMMENDATION — Justification.** Accept these seams for accounting repair because they exercise production finalization and execution paths deterministically. Do not claim end-to-end compiler correctness, real-program coverage, or external JUnit compatibility.

**RECOMMENDATION — Evidence that changes position.** Reject current repair boundary if production paths can still save success after missing, not-run, or abnormal records, or if required-index membership cannot be enforced locally. Reconsider deferrals if a current gate requires `--unified`, quiet reports, or structured MCP success interpretation. Attachment evidence currently supports exclusions, not subsystem freezes.

**RECOMMENDATION — Execution decision.** After exact corrections above, accept protocol thresholds unchanged. Any valid false pass, invented status, omitted selected file, false cache success, or reporter-count mismatch blocks acceptance; optional scenarios remain unauthorized.
