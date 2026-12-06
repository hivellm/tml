**RECOMMENDATION:** Run proposed surrogate experiment without compiler build or production edit, preserving locked thresholds. Favor coordinator-only repair if evidence supports quiet window; do not extend `Process::wait` to make tests convenient.

### Predictions

**HYPOTHESIS:** Probabilities below predict **at least one raw code 99 across 30 runs**, not per-run failure rates. Time ranges predict successful runs’ test-start-to-pass intervals, matching Cycle 4’s reported interval; they do not predict whole launch-to-exit time. Numerical values are predictions, not measurements.

| Arm | **HYPOTHESIS:** Probability of any code 99 | **HYPOTHESIS:** Likely successful completion interval | **HYPOTHESIS:** Capture | **HYPOTHESIS:** Reader CPU tradeoff |
|---|---:|---:|---|---|
| Original `Sleep(5)` | 99% | 200–270 ms | Successful runs preserve expected output. Code-99 runs may stop before producing full success output. | Sleeping keeps active reader CPU low but prolongs execution. |
| Per-pipe reader threads | 2% | 3–15 ms | Every exit-0 run has complete expected output. | Blocking readers avoid quiet-window polling; reader CPU stays below W=2. |
| Fair polling, W=0 | 80% | 100–260 ms | Every exit-0 run has complete expected output. | Reader CPU stays below W=2, but refill misses retain long service gaps. |
| Fair polling, W=2 | 5% | 4–30 ms | Every run exits 0 with complete expected output. | Reader CPU rises above W=0 and threaded control because yielding continues during quiet window. |

**FACT:** Prediction basis is attachment `2026-12-06-cycle5-feasibility.md`, §1, Cycle 4 measurement table: threaded reading produced no code 99 in 30 runs, while surrogate `Sleep(5)` produced 15 in 30; successful test intervals were approximately 4 ms and 217–248 ms respectively. This finding has no assigned finding ID; section and table identify it.

**HYPOTHESIS:** W=0 will trigger at least one locked need-for-window criterion: time-limit ending or median elapsed above 60 ms. W=2 will produce no time-limit ending and complete expected output throughout.

**RECOMMENDATION:** Score those categorical predictions directly. W=0 with no time-limit ending and median at or below 60 ms disproves my predicted threshold outcome. Any W=2 time-limit ending disproves my predicted clean outcome and blocks production implementation pending decision. Any exit-0 capture mismatch disproves corresponding capture prediction and cannot pass.

**RECOMMENDATION:** Score timing ranges against successful-run medians, while retaining every individual duration and failure. Probability predictions cannot be disproved by one batch alone; report observed batch events without treating them as measured failure probabilities.

### What experiment distinguishes

**HYPOTHESIS:** Experiment can discriminate operational need for quiet window on this artifact and surrogate. Baseline failure, threaded success, W=0 threshold failure, and W=2 clean success would support refill-gap explanation.

**HYPOTHESIS:** That contrast would not uniquely establish writer wakeup latency as mechanism. W=2 changes both polling frequency and scheduling behavior; elapsed time and service gaps cannot alone separate those effects.

**RECOMMENDATION:** Include timestamps for productive reads, subsequent empty visits, yield periods, and sleep boundaries within service-gap records. Keep instrumentation identical across polling arms. Evidence that W=0 repeatedly sleeps after empty visits immediately following productive reads, while W=2 resumes productive reading without sleeping, would strengthen refill-gap explanation.

**FACT:** Surrogate and production pacing are different code paths. Attachment `2026-12-06-cycle5-feasibility.md`, §1, identifies slower surrogate passes as potentially favoring W=0; §4 identifies production coordinator work that can interrupt pipe service. Neither finding has assigned finding ID.

**RECOMMENDATION:** Accept surrogate only as bounded screening experiment. Reject attachment’s categorical inference that surrogate W=0 failure necessarily implies runner failure; failure supports concern but does not prove transfer across implementations.

**RECOMMENDATION:** Preserve baseline/positive-control contrast requirement. Failed contrast makes causal interpretation inconclusive, including when W=2 looks fast. Missing outcomes, limit text without matching raw-status records, or capture mismatches cannot become successes.

### Execution-blocking ambiguity

**RECOMMENDATION:** Before execution, specify elapsed-time endpoints used for locked 60 ms median threshold. I read threshold as Cycle 4’s test-start-to-pass interval, but “elapsed time” could instead mean launch-to-exit. Record both when available; do not choose threshold metric after seeing results.

**RECOMMENDATION:** Execution record must also name exact yield primitive and complete-output oracle inherited from Cycle 4. If surrogate already fixes these, no additional blocker exists. If not, unresolved yield behavior or undefined expected stdout prevents reproducible implementation or success classification.

**FACT:** Attachment `2026-12-06-cycle5-feasibility.md`, §9, specifies 59,820 stderr bytes for completed interning runs but says output-checksum stability was not established. This finding has no assigned finding ID.

**RECOMMENDATION:** Do not invent fixed checksum requirement for variable output. Require expected result records, expected stream counts, and all other established stable content checks. Preserve captured bytes so expected-output failure can be distinguished from reader truncation.

### Conditional implementation and permanent coverage

**RECOMMENDATION:** If W=2 passes screening, authorize separate proposal for minimal coordinator pacing change, including buffer-activity accessor if required. Preserve existing reads and exit handling. Treat `Process::wait` extension as separate scope requiring evidence from its callers, not prerequisite for coordinator repair.

**FACT:** Attachment `2026-12-06-cycle5-feasibility.md`, §2, `P:376-425`, describes `wait(timeout)` as distinct drain-and-wait loop; §3 proposes extending it partly so fixtures run quickly through `wait()`. These findings have no assigned finding IDs.

**RECOMMENDATION:** Permanent timing regression must invoke production coordinator polling path or production pass-and-pacing function shared with coordinator. Sharing only quiet-window arithmetic while test duplicates visit order, activity detection, and sleep calls leaves integration behavior untested.

**RECOMMENDATION:** Keep `Process` capture/status fixtures, but label them component tests rather than proof of coordinator repair. Add noisy TML regression through normal `tml test` execution to exercise actual coordinator wiring and production pacing. Shared-helper tests may supplement that regression, not replace it.

**RECOMMENDATION:** Do not require coordinator-only patch to accelerate unchanged `wait()` fixtures. Revise proposed fixture routing before authorization rather than widening production patch to satisfy mismatched tests. Build any authorized targets only through `scripts\build.bat`.

**RECOMMENDATION:** Keep later retain/revise/reject protocol proposed, not authorized. Successful surrogate screening earns production validation, not retention.

### Evidence that changes position

**RECOMMENDATION:** Prefer W=0 if it clears locked thresholds and later production comparison confirms complete capture, prompt service, and acceptable CPU cost. Withdraw quiet-window implementation support if W=2 produces any time-limit ending, capture defect, or missing result. Reconsider polling if production measurements show coordinator handling dominates service gaps despite successful surrogate results; revisit `Process::wait` only when separate caller evidence establishes need.
