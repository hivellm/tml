**RECOMMENDATION:** Proceed with bounded B1/B2 experiment, with blocker-first preparation separate from execution. Preserve acceptance contract and current repair scope: shared false passes block production acceptance without proving W0 regression.

### Reading and sources

**RECOMMENDATION:** Treat B1 as outcome-classification experiment and B2 as direct-program smoke test. Neither establishes exact runner-captured bytes or confirmed-live concurrency.

Source keys below:
- **F:** `llm-council/bench/2026-12-06-cycle6-feasibility.md`.
- **P:** `llm-council/bench/2026-12-06-cycle6-protocol-proposal.md`.

Sections identify findings where attachments provide no finding ID.

### Independent predictions

**HYPOTHESIS:** Probabilities below are subjective preregistered predictions, not measured frequencies. B1 outcome predictions are conditional on valid identities, cached-fixture routing, and parsed-success control. “All arms” means every scheduled valid run of O, old, and W0; invalid comparisons remain inconclusive.

| Predicted event | Probability | Evidence contradicting predicted event |
|---|---:|---|
| B1 route and parser controls remain valid throughout. | 90% | Any identity failure, unexpected compilation, missing cache-route evidence, or `g217_ok` duration other than 1000. |
| `g217_exit3` falsely passes in all arms. | 98% | Any valid run reports non-pass or lacks its outcome. |
| `retry_exit3` falsely passes in all arms. | 97% | Any valid run reports non-pass or lacks its outcome after retry. |
| `silent_exit0` falsely passes in all arms. | 98% | Any valid run reports non-pass or lacks its outcome. |
| `unresolved_exit3` reports crash with exact expected error in all arms. | 95% | Any valid run changes classification, loses outcome, or differs in error text. |
| Any W0-only per-role outcome mismatch occurs against matched old. | 5% | Such mismatch occurs; this contradicts modal prediction of none. |
| B2 passes every smoke gate across all scheduled direct runs. | 80% | Any nonzero exit, any stderr byte, or stdout mismatch outside permitted duration fields. |

**HYPOTHESIS:** Modal prediction is valid B1 controls, shared false passes, correct unresolved-crash classification, no W0-only outcome mismatch, and successful B2 smoke. Individual outcomes score these predictions; single experiment cannot establish probability calibration.

**FACT:** Completed result events bypass process-status classification in whole-file and single-test paths; no-event exit-zero path supplies passes. These support high predicted probabilities for shared false passes. Sources: F §1, G-217 and G-220; P §1.2.

**FACT:** Matched old and W0 share instrumentation but differ in pacing decision. Old also differs from committed implementation through pending-output queries and instrumentation. O therefore remains compatibility reference, not interchangeable timing baseline. Sources: F §5; P §0.

**HYPOTHESIS:** B2 has lower confidence because literal-output allocation reasoning is source-derived, while tracker output and stream ordering remain unmeasured.

**FACT:** Literal `println` path uses `printf`; feasibility explicitly leaves tracker/leak-report output and payload/event ordering unmeasured. Source: F §6.

### Expected B1 role results

**HYPOTHESIS:** Every valid run will produce following results, matching source-derived predictions in P §1.2 and F §1.

| Role | Expected reported result | Event duration | Retries | Expected raw status where traced |
|---|---|---:|---:|---|
| `g217_ok` | Pass. | 1000 | 0 | 0 |
| `g217_exit3` | False pass. | 1000 | 0 | 3 |
| `retry_ok` | Pass after retry. | 1000 | 1 | Initial 3; retry 0. |
| `retry_exit3` | False pass after retry. | 1000 | 1 | Initial 3; retry 3. |
| `silent_exit0` | False pass despite absent result event. | 0 | 0 | 0 |
| `unresolved_exit3` | Crash. | 0 expected; not parser control. | 0 | 3 |

**HYPOTHESIS:** `unresolved_exit3` error will equal `"[X003] CRASH: "` followed by role’s exact `ERR1`, `ERR2`, and `TAIL_ERR` bytes, including specified line endings and unterminated tail. Any difference falsifies exact-error prediction. Source basis: F §1; P §1.2.

**HYPOTHESIS:** Unresolved-role duration will remain zero because fixture emits no result duration. Attachment does not explicitly establish initial duration for this crash path; score this separately from source-supported pass-duration predictions.

**FACT:** Reported pass does not prove event parsing: fallback pass has duration zero. Parsed `g217_ok` must report 1000. Sources: F §1; P §§1.2–1.3.

**RECOMMENDATION:** Keep report exit-code field distinct from traced raw process status. Record absent outcomes explicitly; never convert absence into failure classification or pass for comparison convenience.

**FACT:** Reports cannot expose raw status of programs whose tests all reported, or stderr of passing programs. Source: F §10.

**RECOMMENDATION:** Use byte counts and FNV only as diagnostics in B1. Exact unresolved error text checks report content, not general exact-byte capture.

### B2 expected result

**HYPOTHESIS:** All three direct runs will exit zero, emit zero stderr bytes, and match independently derived stdout sequence: suite start, test start, specified literal payload, test pass, suite end. Only specified duration fields may vary. Source basis for sequence and repetitions: P §2.

**RECOMMENDATION:** Derive oracle from source and dispatcher before examining smoke output. Keep tracker enabled. Any stderr stops design immediately, without suppression, repair, or reinterpretation.

**FACT:** B2 direct runs bypass coordinator capture and classification; setup uses ordinary TML test build. B1 instead substitutes synthetic fixture executables through cached-suite route while exercising real coordinator. Sources: P §§1.1–1.3, §2.

**RECOMMENDATION:** Retain these path differences explicitly. B1 substitution isolates classification; B2 direct capture checks producer cleanliness and expected bytes. Neither substitutes for production coordinator regression coverage.

### Separate preparation from execution

**RECOMMENDATION — Preparation request:** Prepare B1 fixtures, independent oracle, driver, identity checks, and restoration checks first. Build only through `scripts\build.bat`, verify fixture’s normal tests, then stop with artifacts. Keep request within one hour; defer unfinished work rather than borrowing execution time.

**RECOMMENDATION — Execution request:** Run original O three times, then matched x1 old/W0 three times each in protocol order, using same six child binaries and inputs. Enforce route/parser controls before interpreting affected comparisons. Restore recorded identities and cache state afterward.

**RECOMMENDATION — B2 request:** After B1 blocker is recorded, prepare and execute B2 smoke within separate bounded request if needed. B2 remains useful regression-producer evidence even when B1 already blocks acceptance. Do not extend into C/D.

**RECOMMENDATION:** Keep all work on owner’s machine inside project, preserve unrelated changes, keep `compiler-tml/` frozen, and add no runtime code or classifier repair. Stop at request cap with artifacts and exact incomplete step.

### Decision and evidence that changes it

**FACT:** Locked contract makes missing outcomes and incorrect statuses acceptance blockers and forbids treating measurements of x1 as validation of changed binary. Sources: F §11, quoting `12-next-cycle-plan.md` lines 31 and 35.

**RECOMMENDATION:** Code evidence already warrants withholding production acceptance. Still run bounded experiment: it can establish whether recorded O shares defects, whether synthetic route truly exercises parser, and whether warning-free TML producer works with tracker enabled.

**RECOMMENDATION:** If predicted shared false passes appear, record “production acceptance blocked; no demonstrated W0-caused regression from shared defect.” Do not repair classification or narrow contract within current scope.

**RECOMMENDATION:** Valid W0-only outcome mismatch would change position toward rejecting W0 under locked mismatch rule. Valid correct classification of adversarial roles across arms would overturn source-based predictions and require reconciling binary/source behavior before any acceptance decision. Invalid controls would change verdict to inconclusive, not favorable.

**RECOMMENDATION:** Any B2 stderr or forbidden stdout difference stops burst-test design within authorized scope. Passing B1/B2 would remove only blockers actually tested; it would not establish concurrency, exact coordinator capture, or cleaned-patch acceptance.

**HYPOTHESIS:** No fatal protocol defect appears in authorized B1/B2 under judge’s locked reading. No further critique or scope expansion is needed.
