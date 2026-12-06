**RECOMMENDATION:** Run proposed surrogate experiment before any compiler build or production edit. Prefer coordinator-only repair if results support quiet window; do not extend `Process::wait()` merely to make regression fixtures pass.

**HYPOTHESIS:** W=2 will outperform W=0 on timeout endings and elapsed time, while costing more reader CPU than per-pipe threads. This experiment can test refill-gap prediction in surrogate, but cannot establish production-loop sufficiency.

## Evidence basis

**FACT — feasibility review, §1, no finding ID assigned:** Previous surrogate `Sleep(5)` arm produced code 99 in 15 of 30 runs; per-pipe threads produced none in 30. Successful paced runs took 217–248 ms from test start to pass, versus about 4 ms with threads. These are measured results, not predictions for new trials.

**FACT — feasibility review, §1, no finding ID assigned:** Consecutive reads within one pass still consumed approximately one pipe-fill per pass. Delayed writer refill is B’s hypothesis; refill latency was not directly measured.

**FACT — feasibility review, §4, no finding ID assigned:** Production coordinator also stops servicing pipes while launching programs and handling completed programs. Durations remain unmeasured. Surrogate success cannot establish that these production gaps are harmless.

## Preregistered predictions

**HYPOTHESIS — numerical predictions, not measured facts:** Probabilities below concern **at least one raw code-99 exit across proposed 30 runs per arm**. Time ranges predict where most successful runs will fall, measured from launch request until process completion, excluding later report formatting. They are not acceptance limits.

| Arm | Probability of any code 99 | Predicted successful elapsed range | Capture prediction | Reader CPU prediction |
|---|---:|---:|---|---|
| Original `Sleep(5)` | 99% | 220–330 ms | Successful runs will have complete expected output. Code-99 runs will lack normal completion output. | Low CPU, but longest wall time. |
| Per-pipe reader threads | 2% | 15–50 ms | Every successful run will have complete expected output. | Lowest or near-lowest aggregate reader CPU. |
| Fair polling, W=0 | 85% | 40–280 ms | Every successful run will have complete expected output. | More polling than baseline, less reader CPU than W=2. |
| Fair polling, W=2 | 5% | 15–60 ms | Every successful run will have complete expected output. | Highest reader CPU, with shorter service gaps than baseline. |

**HYPOTHESIS:** W=0 median elapsed will exceed judge’s 60 ms threshold. This prediction is wrong if its median is at or below that threshold. Prediction that W=2 stays below that threshold is wrong if its median exceeds it.

**HYPOTHESIS:** W=2 will produce no code-99 exits in this batch. Any such exit disproves that batch prediction and triggers judge’s implementation block. Probabilities express uncertainty, not permission to discount failure.

**HYPOTHESIS:** Capture predictions are wrong upon any successful raw exit with incomplete expected output. CPU ordering is wrong if measured aggregate reader CPU reverses stated ordering. For threaded control, sum CPU across reader threads; do not compare one reader thread against entire polling reader.

**RECOMMENDATION:** Record elapsed time and CPU for failed runs too. Report successful-run ranges separately from all-run distributions, so selection by successful completion cannot hide slow or failed trials.

## What experiment discriminates

**RECOMMENDATION:** Keep judge’s thresholds unchanged. W=0 having any time-limit ending or median elapsed above 60 ms supports operational need for quiet window. W=2 having any time-limit ending blocks production implementation pending decision. Missing outcomes, nonzero exits, or capture mismatches cannot count as successful completion.

**HYPOTHESIS:** Strongest support for refill-gap explanation would combine:

- Baseline reproduces slow completion and time-limit endings.
- Per-pipe threads eliminate that contrast.
- W=0 still exhibits long service gaps after an empty pass following productive drainage.
- W=2 removes those gaps and completes with intact output.

**RECOMMENDATION:** Within existing service-gap instrumentation, distinguish productive visits, empty visits, yields, and idle sleeps. Record whether idle sleep follows an empty visit shortly after bytes were drained. Aggregate maximum gaps alone can show improvement without identifying proposed empty-pass mechanism.

**HYPOTHESIS:** Experiment discriminates whether retaining polling activity across short empty intervals helps this workload. It does not uniquely prove writer wakeup latency: W=2 also changes scheduling and service frequency.

**RECOMMENDATION:** Interpret W=0 success with median at or below 60 ms as evidence against needing W=2 for this surrogate, not proof that production needs no window. Interpret failure of baseline or threaded control to reproduce intended contrast as inconclusive, without weakening thresholds.

## Execution-blocking ambiguity

**RECOMMENDATION:** Resolve exact meaning of “yielding” before execution. Name concrete operation used by W=2, freeze it across trials, and specify that W=0 takes original idle sleep immediately upon an unproductive pass. Otherwise W=0 and W=2 do not identify reproducible pacing policies.

**RECOMMENDATION:** Anchor quiet-window timestamp to last actual drained byte, as judge specifies, and record initial timestamp policy. Do not silently substitute B’s broader “byte or ended program” activity rule. No other blocking ambiguity identified.

**RECOMMENDATION:** Preserve unchanged executable hash, inputs, launch settings, capture settings, and exact interleaved order. Define capture oracle before trials: expected stdout content, expected stderr extent, and required completion marker. Record full streams, not only reported result text.

**FACT — feasibility review, §9, no finding ID assigned:** Previous complete interning runs consistently captured 59,820 stderr bytes, but checksum stability was not established. Byte-count agreement alone therefore does not establish exact content identity.

## Conditional production position

**RECOMMENDATION:** If controls reproduce contrast and W=2 passes, authorize consideration of minimal coordinator-focused patch—not B’s entire retain/revise/reject protocol. Keep `Process::wait()` unchanged unless separately authorized evidence shows its callers need repair.

**FACT — feasibility review, §2, no finding ID assigned:** Other `Process` callers use `launch()` and `wait()`. Coordinator calls `wait()` after observing process completion. Extending `wait()` therefore changes additional execution paths, rather than merely repairing coordinator pacing.

**RECOMMENDATION:** Permit minimal read-only `Process` accessor if required to detect bytes buffered during `is_done()`. Keep patch focused on progress detection and pacing. Treat `--unified` as separately disclosed production path; do not claim measured validation for it from default-loop trials.

**RECOMMENDATION:** Permanent timing regression must invoke actual production coordinator with deterministic noisy child output and assert raw status plus complete captured output. A test that manually reproduces coordinator polling is supplementary, not proof that production pacing remains correct.

**RECOMMENDATION:** If shared pacing helper is extracted, production and focused fixtures must call same helper. That proves helper behavior, not coordinator wiring. Retain end-to-end coordinator regression to catch incorrect activity detection, timestamp updates, or sleep decisions around that helper.

**FACT — feasibility review, §8, no finding ID assigned:** Proposed `Process` target exercises `Process` and pacing rule, but not `execute_suites_parallel`; B explicitly distinguishes those coverage boundaries.

## Evidence that changes position

**RECOMMENDATION:** Drop preference for quiet window if W=0 meets locked outcome and elapsed thresholds with complete capture and comparable service gaps. Reconsider polling repair if W=2 fails despite valid controls, or later production measurements expose service gaps unaffected by pacing change.

**RECOMMENDATION:** Consider extending `Process::wait()` only after separate evidence demonstrates that path’s problem and permanent tests exercise its actual production implementation. Surrogate success alone supplies neither justification.
