**RECOMMENDATION:** Prefer W0 if both candidates qualify; prefer W2 only if W2 alone qualifies. **HYPOTHESIS:** W2 has higher probability of qualification, but screen results justify testing W0 without presuming failure. **FACT:** Screen established neither production success nor production failure; its locked reading explicitly limits conclusions to surrogate reader (`2026-12-06-cycle5-quiet-window-screen-results.md`, §9).

### Prediction basis

**FACT:** W0 and W2 each produced zero code99 results across 30 surrogate runs, with complete outcomes and 59,820 stderr bytes throughout. W0 median primary duration was 40.3 ms; W2 median was 28.1 ms (`2026-12-06-cycle5-quiet-window-screen-results.md`, §8, Table 1).

**FACT:** W0 slept inside output burst in every surrogate run; W2 never slept while stderr was partly read. Production coordinator pass duration remains unmeasured (`2026-12-06-cycle5-quiet-window-screen-results.md`, §10).

**FACT:** Original production runner previously produced code99 in 20/30 runs. Coordinator end handling, program starts, and blocking final reads can interrupt pipe service; their durations remain unverified (`2026-12-06-cycle5-feasibility.md`, §§1, 4).

**HYPOTHESIS:** W0 retains meaningful production risk because faster empty passes could restore sleeps during output. Screen substantially weakens any prediction that this necessarily happens.

**HYPOTHESIS:** W2 reduces that pacing risk, but cannot remove service gaps from unchanged end handling or final reads.

### Forecast definitions

**HYPOTHESIS:** All probabilities below are independent judgments for this submission, not frequencies inferred directly from surrogate results. Events share dependencies; probabilities must not be multiplied.

**HYPOTHESIS:** Numerical ranges below are subjective central 80% prediction intervals, not measured bounds. Candidate component forecasts assume valid identity, quiet machine, complete execution, and passing baseline functional cases. Overall qualification forecasts additionally include baseline-reproduction risk and risk of incomplete or invalid validation.

**RECOMMENDATION:** Use attachment section and table identifiers as finding locators where attachments supply no finding ID.

### Baseline reproduction

| Event | Independent probability | Expected range |
|---|---:|---|
| **HYPOTHESIS:** O reaches required ≥10/30 time-limit endings. | 95% | 13–26 endings out of 30. |
| **HYPOTHESIS:** A reaches required ≥10/30 time-limit endings. | 93% | 11–26 endings out of 30. |
| **HYPOTHESIS:** Both baseline arms reproduce sufficiently. | 90% | Both counts within ranges above. |

**HYPOTHESIS:** A will remain close enough to O for baseline gate, but trace-induced changes and observed baseline drift prevent near-certainty.

**FACT:** Surrogate baseline changed from 15/30 code99 results in prior experiment to 22/30 in screen, with clustering across rounds. Cause was not investigated (`2026-12-06-cycle5-quiet-window-screen-results.md`, §10).

**RECOMMENDATION:** Either baseline below threshold falsifies baseline gate prediction and makes production comparison inconclusive, regardless of candidate speed.

### Separate candidate forecasts

| Event or quantity | W0 | W2 |
|---|---:|---:|
| **HYPOTHESIS:** Probability of any interning code99 across 60 runs. | **40%** | **10%** |
| **HYPOTHESIS:** Expected interning code99 count range. | **0–8/60** | **0–1/60** |
| **HYPOTHESIS:** Probability of ≥10/60 code99. | 8% | 2% |
| **HYPOTHESIS:** Probability of preserving capture and status on exact fixtures, with no new MessagePack preservation failure. | 95% | 95% |
| **HYPOTHESIS:** Expected new capture/status mismatch count across completed validation. | 0 | 0 |
| **HYPOTHESIS:** Probability of passing CPU gate. | 96% | 92% |
| **HYPOTHESIS:** Median runner CPU difference versus A. | −16 to +32 ms | −16 to +48 ms |
| **HYPOTHESIS:** Probability of passing silent-polling gate. | 98% | 95% |
| **HYPOTHESIS:** Silent passes/second divided by A. | 0.90–1.15 | 0.90–1.35 |
| **HYPOTHESIS:** Probability of silent raw99 plus time-limit classification throughout candidate’s 10 runs. | 98% | 98% |
| **HYPOTHESIS:** Expected correctly classified silent runs. | 10/10 | 10/10 |
| **HYPOTHESIS:** Probability of candidate target green across all three runs, including timing. | 80% | 93% |
| **HYPOTHESIS:** Maximum output-burst duration across shared-polling timing fixtures. | 40–650 ms | 20–250 ms |
| **HYPOTHESIS:** Overall probability of retain-eligible qualification under full protocol. | **40%** | **65%** |

**HYPOTHESIS:** Most likely interning count is zero for each candidate. W0 has larger adverse tail, including possible rejection-level results; its zero-count forecast is not confident enough to substitute for production measurement.

**HYPOTHESIS:** Capture/status preservation probabilities exceed overall qualification probabilities because pacing changes need not alter captured bytes or exit codes. W0 can preserve capture correctly yet fail deadline or timing gates.

**HYPOTHESIS:** Negative CPU differences are possible because faster completion can reduce total runner work; CPU ranges are forecasts of whole-run medians, not isolated pacing-helper cost.

**FACT:** Surrogate CPU measurements were too coarse to rank arms reliably (`2026-12-06-cycle5-quiet-window-screen-results.md`, §10). **HYPOTHESIS:** Consequently, CPU forecasts carry less evidential support than elapsed-time direction.

### Explicit falsifiers and coverage

**RECOMMENDATION:** Score numerical ranges against recorded quantities as named above. Any observation outside range misses that interval prediction; probability assignments require repeated calibration and cannot be logically disproved by one outcome.

**RECOMMENDATION:** Treat these outcomes as direct failures of concrete predictions:

- Any candidate code99 disproves its most-likely zero-count outcome.
- Any new exact-byte or raw-status mismatch disproves predicted zero mismatches.
- CPU median above A median plus 100 ms disproves predicted CPU-gate success.
- Silent polling above 1.5 times A disproves predicted silent-polling success.
- Any silent run without raw99 and time-limit classification disproves predicted 10/10 preservation.
- Any shared-polling timing case exceeding 600 ms disproves predicted timing-gate success for that run.
- Any missing outcome prevents qualification; it does not count as captured success.

**RECOMMENDATION:** Keep helper and coordinator evidence separate. Focused target validates production `Process` plus shared pacing helper; replay and permanent TML output-burst regression validate actual `execute_suites_parallel`. Unchanged `wait()` receives functional timeout checks, not shared-polling timing threshold.

**FACT:** Feasibility explicitly distinguishes helper coverage from coordinator coverage and identifies existing blocking final reads as unchanged behavior (`2026-12-06-cycle5-feasibility.md`, §§5, 8).

### What changes preference

**RECOMMENDATION:** Both qualify: choose W0, even if W2 is faster. W2 alone qualifies: choose W2. W0 alone qualifies: choose W0. Neither qualifies: retain no repair yet.

**HYPOTHESIS:** Valid W0 results with zero code99, exact preservation, and all resource and timing gates passed would remove current practical reason to prefer W2’s added window for this workload.

**HYPOTHESIS:** W0 failures paired with passing W2 results would favor W2, especially if W0 trace shows sleeps during output while W2 avoids them. That observation would support production-specific pacing explanation, not retroactively validate disproved surrogate prediction.

**RECOMMENDATION:** Weak baseline, invalid identity, incomplete fixtures, or disturbed machine changes judgment to inconclusive—not preference by relative speed. Apply locked revise/reject rules without adding gates; leave final discrete judgment to Jev.

**RECOMMENDATION:** Proceed with locked scope and separate preparation/validation caps. No production claim, historical-event resolution, or enum clearance follows from screen or forecast.
