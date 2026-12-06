**RECOMMENDATION** — Proceed with selected bounded replica only after loader-equivalence check and saved-bound lock. Treat symmetric response as observation, not proof of sufficiency or historical cause; original failures still block R1 and do not authorize R2.

### Locked forecasts

**HYPOTHESIS** — Probabilities for section 6 outcomes, including invalid or stopped execution under (d):

| Outcome | Probability |
|---|---:|
| (a) Symmetric reproduction | 0.24 |
| (b) Both normal throughout | 0.56 |
| (c) P-only sensitivity | 0.05 |
| (d) Inconclusive, invalid, or stopped | 0.15 |
| **Total** | **1.00** |

**HYPOTHESIS** — Modal prediction is (b). Any valid classification other than (b) disproves that categorical prediction; one experiment cannot calibrate probability assignments.

**HYPOTHESIS** — Conditional on child inflation occurring during valid execution, probability that `cmd.exe` timings also inflate in **every child-inflated run** is **0.70**. One run with child inflation but no control inflation disproves predicted universal co-occurrence. No child inflation leaves this conditional forecast untested, not confirmed.

**RECOMMENDATION** — Define inflation using metric-specific saved upper bounds fixed before execution. For co-occurrence forecast, count control inflation when at least one recorded `cmd.exe` timing exceeds its corresponding saved bound; count child inflation when at least one recorded child-end metric exceeds its corresponding saved bound. Do not substitute aggregate run duration for either.

**FACT** — Historical window contained slow `cmd.exe` launches alongside slow children, while later execution of unchanged P returned to normal timings. This supports predicting shared inflation but does not establish its recurrence. Citation: `070-reply.md`, §3, window-control and run-4 findings. Attachments supply section findings rather than finding IDs.

### Execution-blocking validity checks

**RECOMMENDATION** — Before creating scheduled images, validate appended-tail execution using disposable U and P copies inside `.sandbox/`, with scheduled tail format and filenames lacking `_c6_`. Run full W0 invocation on these validation copies only. Verify executable prefixes byte-for-byte against originals, appended bytes exactly, expected case inventory, and child-role execution. Retain output; exclude validation timings from experimental classification.

**EXTERNAL (unverified)** — Appended bytes can leave executable loading unchanged, but this does not establish behavior for these binaries, their self-launch logic, or this toolchain. Voice B must check loader acceptance and inspect self-file access and child-launch routing. Successful case enumeration alone does not validate child execution.

**RECOMMENDATION** — Do not create or launch scheduled images during validation. Validation copies may exercise shared system state, so record validation end time; do not claim this avoids all warming. It avoids pre-executing scheduled images. Loader or routing mismatch makes replica invalid, classified (d); timing assertion failures remain reported evidence, not automatic proof of loader mismatch.

**RECOMMENDATION** — Before execution, save exact per-metric normal bounds with source log paths, case names, units, and selected normal-run membership. Save unchanged original assertion predicates separately. Summary ranges in attachments do not provide complete metric-specific bounds. Missing bounds block outside-normal classification until recovered from saved logs, not newly measured runs.

**RECOMMENDATION** — Make original assertion failures primary in outcome reporting and classification. Separately identify any section 6 classification reached through controls-and-children excursions without assertion failures. Preserve “both” within qualifying cycles; do not combine U excursions from one cycle with P excursions from another. Conflicting or otherwise unclassified patterns belong under (d).

### Interpretation and evidence that changes position

**FACT** — Original W0 set contained timing assertion failures, and protocol requires unchanged drain-test acceptance rather than clearance through later clean runs. Citations: `2026-12-06-cycle7-r1-results.md`, §4, first-set failure findings; `15-cycle7-accounting-protocol-lock.md`, Decision, R1 acceptance requirement.

**RECOMMENDATION** — Reject section 6’s phrase “then a sufficient condition” as causal interpretation. Replica lacks matched no-write cycles. Symmetric response establishes observed response under scheduled conditions, not that writes caused it, not historical attribution, and not exclusion of transient patch interaction.

**HYPOTHESIS** — Valid symmetric original-bound failures would reduce confidence in a purely P-specific explanation. Valid P-only original-bound failures meeting locked cycle criterion would increase confidence in P-specific sensitivity. Both-normal execution would weaken this particular freshness replica without resolving historical failures.

**RECOMMENDATION** — Keep dissent limited to interpretation and evidentiary value; do not reopen selected experiment. No additional spending dissent asserted here. Regardless of outcome, preserve failed R1 record and keep R2 unauthorized.
