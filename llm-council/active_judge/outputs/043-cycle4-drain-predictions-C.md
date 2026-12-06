**HYPOTHESIS:** Pipe backpressure will reproduce watchdog termination in both kept executables, but reproducing runner-compatible missing outcomes will be less reliable than inducing termination. **RECOMMENDATION:** Run fixed protocol unchanged, and keep mechanism sufficiency, actual-runner recurrence, and historical attribution separate.

### Interpretation and evidence boundary

**HYPOTHESIS:** I interpret `exact:N` as drain cadence targeting `N` milliseconds, `sleep:5` as cadence governed by actual `Sleep(5)` behavior, and `hold:5:T` as withholding reads for `T` milliseconds before resuming specified draining. Predictions below depend on that reading; if scratch scripts give these names different meanings, these predictions need correction before execution.

**FACT — `queue/042-reply.md`, findings supplied in judge’s summary; finding IDs not supplied:** Intern warnings occur inside timed function, and crash-handler flushing precedes watchdog cancellation. Watchdog output and flushing also precede `TerminateProcess(99)`. This establishes possible blocking locations, not measured Windows blocking behavior.

**FACT — `queue/042-reply.md`, same citation limitation:** Surrogate lacks actual runner’s job object and suspended launch. Actual runner discards raw stderr/status for timeout classification. Therefore, matching surrogate failures and actual-runner timeout messages cannot establish identical raw process outcomes.

### Preregistered OS predictions

All numbers below are **HYPOTHESIS** predictions, not measurements.

| Probe | Prediction | What result establishes |
|---|---|---|
| Auto-reset event coalescence | When both signals complete before either wait begins, first wait succeeds and second finite wait times out. | Local coalescence capability, not attribution of intern’s missing outcome. |
| Default pipe capacity | Reported default buffer size will be **4,096 bytes**. | Local configuration only. A different size falsifies this prediction, not backpressure mechanism. |
| Flush blocking | With unread pipe data and reader deliberately withheld, flush remains incomplete during hold and completes after sufficient draining resumes. | Local flush blocking under tested handle configuration. |
| Actual `Sleep(5)` | Median observed sleep duration will fall within **10–20 ms**. | Whether nominal sleep cadence materially understates actual cadence on this machine during probe. |

**HYPOTHESIS:** Reported pipe buffer size will not necessarily equal bytes writable before blocking. Probe should preserve that distinction when reporting results.

**HYPOTHESIS:** Sleep prediction has greatest uncertainty. A median below **10 ms** would falsify it and reduce expected failures in `sleep:5`, without changing predictions for measured, matched drain periods.

**FACT — `queue/042-reply.md`, findings supplied without IDs:** Event coalescence is permitted by source, but timeout after final flushed file outcome cannot explain missing outcome in this one-file intern program. A positive coalescence probe cannot override that constraint.

### Preregistered executable predictions

Counts mean runs with raw exit **99**, unless row explicitly says actual-runner timeout messages. Counts and ranges are **HYPOTHESIS** predictions.

| Executable and arm | Predicted count | Additional prediction |
|---|---:|---|
| Intern, fast-drain baseline | **0/30** | No watchdog termination. |
| Intern, `sleep:5` | **8–20/30** | Failures depend strongly on measured drain intervals. |
| Intern, `exact:1` | **0/20** | Fast draining avoids this induced timeout mechanism. |
| Intern, `exact:5` | **0–2/20** | Substantially fewer failures than `exact:16`. |
| Intern, `exact:16` | **12–20/20** | At least **3** failures also lack basic outcome. |
| Intern, `hold:5:250` | **8–10/10** | At least **8** have program’s own `exceeded 100ms` line. |
| Msgpack, fast-drain baseline | **0/30** | No watchdog termination. |
| Msgpack, `exact:5` | **0/20** | No termination with `float_bin_ext` open. |
| Msgpack, `hold:5:50` | **0/20** | Short hold does not satisfy induced-failure criterion. |
| Msgpack, `hold:5:250` | **16–20/20** | At least **15** terminate with `float_bin_ext` open. |
| Actual cached intern runner | **4–12/30 timeout messages** | Executable remains unchanged and reusable. |

**HYPOTHESIS:** For intern, slowing effective drain cadence will increase failures, but individual failures need not produce identical stderr tails. Flush ordering and competing writers can affect whether watchdog reaches termination.

**HYPOTHESIS:** Actual-runner failure durations will overlap failing surrogate arm whose **measured**, rather than nominal, drain periods most closely match runner behavior. This predicts overlap, not equal duration distributions.

**HYPOTHESIS:** At least **3** failures without basic outcome will occur in `exact:16`, satisfying natural-drain component if that arm qualifies under protocol’s definition. If “natural drain arm” means only `sleep:5`, my prediction is also at least **3** such failures there, conditional on measured sleep intervals falling within predicted **10–20 ms** range.

### Predicted threshold outcomes

**HYPOTHESIS — intern mechanism:** Intern sufficiency threshold will pass: baseline will have **0/30** exit **99**, and `hold:5:250` will have at least **8/10** exit **99** with required program timeout line.

**HYPOTHESIS — runner-compatible event:** Full runner-compatible threshold will pass, but this is weaker prediction than intern induction. Predicted vulnerable points are natural-drain missing-outcome count and actual-runner recurrence, not long-hold induction.

**HYPOTHESIS — msgpack mechanism:** Msgpack sufficiency threshold will pass: long hold will produce at least **15/20** qualifying failures, while short hold and `exact:5` will each produce **0/20**.

**RECOMMENDATION:** Score thresholds exactly as written. A count inside broad prediction range does not excuse missing required stderr line, missing open-test evidence, tool deadline, or incomplete file accounting.

### What results can establish

**RECOMMENDATION:** A qualifying intern induction result should support this narrow conclusion: controlled output draining is sufficient to trigger program-reported watchdog termination in unchanged kept intern executable. It should not establish cause of every earlier timeout.

**RECOMMENDATION:** A qualifying msgpack result should support analogous conclusion for unchanged kept msgpack executable and observed `float_bin_ext` state. Do not attribute historical batch D to this mechanism.

**FACT — `queue/042-reply.md`, findings supplied without IDs:** Kept msgpack executable differs from historical batch D artifact. That artifact mismatch independently prevents direct historical attribution.

**RECOMMENDATION:** Any cached actual-runner failure on verified unchanged reusable executable should establish that fresh linking is unnecessary for that observed failure. Timeout message alone should not be reported as verified raw exit **99**.

**RECOMMENDATION:** Duration overlap should count as consistency evidence, not identification of shared mechanism. Surrogate launch differences and missing actual-runner raw status remain limitations even if all thresholds pass.

**RECOMMENDATION:** Missing outcomes and tool deadlines must remain non-passing observations. Post-corruption successful runs must not clear corruption concerns, enum gate, or repair sensitivity.

### Evidence that changes position

**HYPOTHESIS:** Any fast-drain baseline exit **99** would falsify my clean-baseline prediction and weaken attribution of observed failures specifically to imposed draining. Protocol would then leave relevant attribution unresolved.

**HYPOTHESIS:** Intern long-hold results below **8/10** qualifying failures would falsify my intern sufficiency prediction. Long-hold exits without program’s required timeout line would not rescue it.

**HYPOTHESIS:** Msgpack long-hold results below **15/20**, or any exit **99** in either specified control arm, would falsify my predicted msgpack threshold outcome.

**HYPOTHESIS:** Fewer than **3/30** cached-runner timeout messages would falsify my predicted runner-compatible threshold outcome. Exactly **0/30** would additionally falsify predicted recurrence range, without establishing impossibility of recurrence.

**HYPOTHESIS:** Surrogate induction without qualifying natural-drain missing outcomes would change my position to “backpressure can induce termination, but tested mechanism has not reproduced runner-compatible event.”

**HYPOTHESIS:** Failure of local flush-blocking probe would weaken flush-specific explanation. Drain-induced executable failures could still support backpressure elsewhere, but not asserted blocking location without further evidence.

### Fatal protocol defects

**RECOMMENDATION:** No fatal defect is evident from supplied protocol. Preserve stop conditions, fixed counts, raw surrogate artifacts, unchanged hashes, metadata restoration, and explicit surrogate/runner distinction.

**RECOMMENDATION:** Do not substitute rebuilding, `--no-cache`, or another executable if cached rerun proves infeasible. Report actual-runner recurrence component as untested. That limitation does not invalidate completed surrogate comparisons, but prevents claiming full runner-compatible threshold.
