**RECOMMENDATION:** Execute locked comparison without widening scope, and prefer W0 if both candidates qualify. **HYPOTHESIS:** W2 has higher qualification probability, but surrogate results do not establish production need for quiet window.

### Evidence used

**FACT — `2026-12-06-cycle5-quiet-window-screen-results.md`, §8, Table 1; §9:** Both surrogate candidates completed all runs without code99, with complete outcomes and expected stderr counts. W0’s median duration was 40.3 ms; W2’s was 28.1 ms. Screen contradicted strong claim that immediate extra pass usually finds nothing; it did not establish either production candidate’s qualification.

**FACT — `2026-12-06-cycle5-quiet-window-screen-results.md`, §10:** W0 slept during output burst in every surrogate run, whereas W2 never slept while stderr was partly read. Production pass duration remains unmeasured, and surrogate CPU measurements cannot rank candidates.

**FACT — `2026-12-06-cycle5-feasibility.md`, §2:** `Process` can retain bytes drained during `is_done()` until next pass. Locked accessor accounting therefore addresses relevant production difference without changing `wait()`.

**FACT — `2026-12-06-cycle5-feasibility.md`, §4–5, including G-210:** Pacing change leaves end handling, launches, blocking final reads, and normal-exit handle lifecycle unchanged. Qualification cannot imply those hazards are repaired.

### Forecast definitions

**HYPOTHESIS:** Following probabilities are independent judgments recorded before production execution, not frequencies inferred from surrogate trials. Events share machine and implementation risks; probabilities must not be multiplied as though events were independent.

**HYPOTHESIS:** Ranges below are central 80% subjective prediction intervals, not confidence intervals or guaranteed bounds. Qualification probabilities include risk of inconclusive execution under locked protocol.

### Baseline reproduction

| Event | Independent forecast |
|---|---|
| **HYPOTHESIS:** O reaches required baseline threshold. | Probability: **95%**. Expected code99 count: **12–26/30**. |
| **HYPOTHESIS:** A reaches required baseline threshold. | Probability: **93%**. Expected code99 count: **11–26/30**. |
| **HYPOTHESIS:** Both baselines qualify simultaneously. | Probability: **90%**. |

**FACT — `2026-12-06-cycle5-feasibility.md`, §1:** Earlier real-runner replay produced code99 in 20/30 runs. **FACT — `2026-12-06-cycle5-quiet-window-screen-results.md`, §10:** Surrogate baseline rate changed between experiments and drifted within latest experiment.

**HYPOTHESIS:** Baseline reproduction remains likely, but trace perturbation and baseline drift warrant material inconclusive probability. Either O or A below locked 10/30 threshold falsifies baseline-success prediction; it does not demonstrate candidate repair.

### Candidate forecasts

| Event or quantity | W0 | W2 |
|---|---:|---:|
| **HYPOTHESIS:** Any interning code99 across candidate’s 60 trials. | **35%** | **8%** |
| **HYPOTHESIS:** Expected interning code99 count. | **0–5/60** | **0–0/60** |
| **HYPOTHESIS:** Every interning trial preserves raw exit0, 59,820 stderr bytes, and required outcome. | **63%** | **90%** |
| **HYPOTHESIS:** Capture/status gates pass, conditional on no interning code99 and passing baseline functional cases. | **96%** | **96%** |
| **HYPOTHESIS:** CPU gate passes. | **96%** | **92%** |
| **HYPOTHESIS:** Candidate median interning runner CPU minus A median. | **−15 to +35 ms** | **−15 to +60 ms** |
| **HYPOTHESIS:** Silent-polling gate passes. | **98%** | **96%** |
| **HYPOTHESIS:** Silent passes/second divided by A. | **0.90–1.10** | **0.90–1.20** |
| **HYPOTHESIS:** Silent raw99 and time-limit classification both hold throughout candidate control runs. | **98%** | **98%** |
| **HYPOTHESIS:** Focused target is green in all required candidate runs, conditional on passing baseline functional cases. | **80%** | **94%** |
| **HYPOTHESIS:** MessagePack preservation gate passes, conditional on complete A observations. | **95%** | **95%** |
| **HYPOTHESIS:** Candidate earns retain eligibility under every locked gate. | **48%** | **72%** |

**HYPOTHESIS:** W2’s zero-only count interval is intentional: its probability of any code99 lies below interval’s excluded probability mass. It does not predict impossibility.

**HYPOTHESIS:** W0 remains more exposed to repeated idle sleeps between productive passes. Accessor accounting removes hidden-progress error, but cannot prevent genuinely empty passes.

**HYPOTHESIS:** W2 should suppress most burst-time sleeps, with modest CPU cost for this workload. Larger concurrency and unchanged end handling remain reasons not to assign near-certainty.

**HYPOTHESIS:** Silent polling should remain close to A after initial quiet window expires. Persistent extra polling on silent child would contradict this mechanism, not constitute acceptable performance tradeoff.

**HYPOTHESIS:** Capture/status preservation is more likely than complete qualification because locked repair changes pacing rather than read, termination, or classification logic. Timing-dependent exposure of existing defects remains possible.

### Duration and timing forecasts

**HYPOTHESIS:** Among complete production interning trials, median launch-to-outcome duration will fall within **25–100 ms for W0** and **20–65 ms for W2**. These forecasts concern traced launch-to-outcome interval, not whole command duration or runner’s saved test duration.

**HYPOTHESIS:** Largest median duration risk for W0 is repeated sleep during burst; largest shared tail risk is unchanged launch/end handling. W0 median above **100 ms**, or W2 median above **65 ms**, falsifies corresponding duration forecast even if qualification gates pass.

**HYPOTHESIS:** Shared coordinator-style bulk polling will meet locked **600 ms** threshold throughout required target runs with probability **82% for W0** and **95% for W2**, conditional on valid fixtures and baseline functional success. Any threshold failure contradicts corresponding all-runs prediction.

**RECOMMENDATION:** Keep helper and coordinator evidence separate. Focused target establishes production `Process` plus shared pacing-helper behavior; cached replay and permanent TML burst regression establish actual coordinator behavior. Do not apply bulk polling timing forecast to unchanged `wait()`.

### Falsifiers and preference

**RECOMMENDATION:** Apply locked verdicts without substituting surrogate success, elapsed improvement, or numeric exit-code ordering for missing evidence. MessagePack remains failed after heap corruption; retain exact raw status and stderr observations.

**HYPOTHESIS:** Any W2 code99 contradicts modal zero-failure prediction. W0 code99 count above **5/60** falls outside predicted range; locked rejection threshold still controls verdict.

**HYPOTHESIS:** CPU difference above **+35 ms for W0** or **+60 ms for W2** falls outside forecast, even below locked CPU ceiling. Silent-polling ratio above **1.10 for W0** or **1.20 for W2** similarly contradicts forecast without necessarily failing gate.

**RECOMMENDATION:** Prefer W0 if both qualify, regardless of W2’s shorter burst duration. Prefer W2 only if W2 qualifies and W0 does not; neither qualifies means no retained repair.

**RECOMMENDATION:** Change preference to W2 upon valid W0 failure alongside complete W2 qualification, especially repeated W0 code99 or bulk timing failure with trace showing burst-time sleeps. Do not change preference from weak baseline, missing results, disturbed machine, or identity failure; those make comparison inconclusive.

**RECOMMENDATION:** Treat preparation and validation as separate capped requests. Stop with artifacts when cap expires, restore original binaries/cache with hash proof, and leave permanent experimental switch unapproved. No execution-blocking ambiguity requires protocol change.
