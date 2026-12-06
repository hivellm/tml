**RECOMMENDATION** — Proceed with fixed protocol; no fatal defect follows from supplied description. **HYPOTHESIS** — Delayed draining will reproduce watchdog termination, but full runner-compatible threshold will remain unmet because missing-outcome recurrence will be less reliable than induced exit 99. **HYPOTHESIS** — Cached actual runner will fail at least once without fresh linking.

### Reading and evidence boundary

**RECOMMENDATION** — Read `sleep:5` as natural polling arm, and `exact:N` as controlled drain-period arms whose achieved intervals must be measured. Predictions below assume that reading; if scratch scripts define different behavior, those predictions do not apply.

**FACT** — Supplied summary reports warnings inside timed intern function, stderr flushing before watchdog cancellation, watchdog output before termination, and loss of raw status during runner timeout classification (`queue/042-reply.md`, supplied summary; finding IDs not supplied).

**FACT** — Supplied summary distinguishes kept msgpack executable from historical batch D artifact and distinguishes surrogate launch from actual runner launch (`queue/042-reply.md`, supplied summary; finding IDs not supplied).

**HYPOTHESIS** — Predictions below are prospective counts, not measured frequencies. Point predictions record expected results; ranges record uncertainty. Counts and thresholds defining protocol come from judge’s supplied protocol, which has no finding IDs.

### OS probe predictions

| Probe | Prediction and falsifier |
|---|---|
| Event coalescence | **HYPOTHESIS** — Two completed signals before any wait will yield one successful consumption, not two. Two successful waits without intervening signal would falsify this prediction. |
| Default pipe capacity | **HYPOTHESIS** — Effective unread capacity will be below reported 59,317-byte intern stderr total. Measured capacity at or above that total would falsify this prediction, but would not exclude lock contention or blocking flushes. |
| Flush blocking | **HYPOTHESIS** — Pipe flush with unread data will remain blocked during imposed 250 ms reader hold, then return after sufficient draining. Return before reader resumes would falsify that prediction for tested handle and setup. |
| Actual `Sleep(5)` | **HYPOTHESIS** — Median observed sleep will lie between 5 ms and 20 ms; individual sleeps will vary. Median outside that interval would falsify prediction. Actual runner drain intervals need not equal isolated sleep durations. |

**RECOMMENDATION** — Interpret flush probe only if it records handle type and return/error result. Immediate failure of `FlushFileBuffers` is not evidence that successful flushing cannot block. This is validity requirement for existing probe, not added experiment.

**HYPOTHESIS** — Coalescence probe will establish local possibility, not intern missing-outcome mechanism. Passing pipe probe will establish local backpressure behavior, not prove identical behavior under actual runner’s launch and handle setup.

### Executable-arm predictions

**HYPOTHESIS** — Following counts concern program exit 99, except actual-runner row, which concerns runner timeout messages. Program-owned timeout text and required open/missing outcomes remain separate qualifying conditions.

| Executable and arm | Point prediction | Predicted range | Expected direction |
|---|---:|---:|---|
| Intern fast drain, 30 runs | 0 | 0–1 | Lowest failure rate. |
| Intern `sleep:5`, 30 runs | 2 | 0–5 | More failures than fast drain, but weak recurrence. |
| Intern `exact:1`, 20 runs | 0 | 0–1 | Near fast-drain behavior. |
| Intern `exact:5`, 20 runs | 1 | 0–4 | Occasional failures. |
| Intern `exact:16`, 20 runs | 5 | 1–10 | More failures than shorter periods. |
| Intern `hold:5:250`, 10 runs | 9 | 8–10 | Strong induced failure. |
| Msgpack fast drain, 30 runs | 0 | 0–1 | Lowest failure rate. |
| Msgpack `exact:5`, 20 runs | 0 | 0–2 | Near fast-drain behavior. |
| Msgpack `hold:5:50`, 20 runs | 0 | 0–3 | Usually below watchdog-triggering delay. |
| Msgpack `hold:5:250`, 20 runs | 17 | 14–20 | Strong induced failure. |
| Cached actual intern runner, 30 runs | 3 | 1–7 | Recurrence without linking. |

**HYPOTHESIS** — Counts outside stated ranges falsify corresponding range predictions. Directional prediction fails if longer-delay arms show no greater failure frequency than paired fast-drain controls; small differences alone will remain inconclusive.

**HYPOTHESIS** — Intern long-hold arm will produce nine qualifying exit-99 failures with program’s own exceeded-100ms line, not merely nine non-completions. Msgpack long-hold arm will produce seventeen qualifying exit-99 failures with `float_bin_ext` open. Tool deadlines, missing exit statuses, or failures lacking required text do not satisfy these predictions.

**HYPOTHESIS** — Intern `sleep:5` will produce one qualifying exit 99 with basic outcome absent, with range zero through three. `exact:5` will also produce one such event, with range zero through three; `exact:16` will produce three, with range zero through seven. Backpressure can trigger watchdog without reliably winning race against outcome emission.

**HYPOTHESIS** — Cached-runner timeout durations will overlap failure durations from matching-period surrogate arm when both produce failures. Non-overlap falsifies this prediction; absence of surrogate failures leaves comparison unavailable rather than successful.

### Threshold predictions

**HYPOTHESIS — Intern mechanism sufficient: PASS.** Fast drain will achieve required zero exit-99 failures, and long hold will achieve at least eight qualifying failures. Any baseline exit 99 or fewer than eight qualifying long-hold failures falsifies this threshold prediction.

**HYPOTHESIS — Runner-compatible event reproduced: FAIL.** Natural `sleep:5` arm will fall short of three qualifying missing-outcome events, even if actual runner reaches three timeout messages. Prediction is wrong only if every stated conjunct passes, including matching-period duration overlap.

**HYPOTHESIS — Fresh link unnecessary: ESTABLISHED.** At least one actual cached-runner trial will time out while executable remains reusable and unchanged. Zero qualifying cached failures, cache-only skips, or artifact changes would leave this prediction unfulfilled.

**HYPOTHESIS — Msgpack mechanism sufficient: PASS.** Long hold will reach at least fifteen qualifying failures, while short hold and `exact:5` will each remain at zero. Any violation falsifies this composite prediction. This is less secure than intern prediction because supplied facts give direct intern stderr evidence but no comparable msgpack output-volume evidence.

### What results establish

**RECOMMENDATION** — Treat clean intern baseline plus qualifying long-hold failures as evidence that imposed reader delay is sufficient to trigger observed watchdog mechanism in kept executable. Do not infer that ordinary runner necessarily imposes equivalent delay.

**RECOMMENDATION** — Treat full runner-compatible threshold as reproduction of compatible failure pattern, not unique causal identification. Actual-runner timeout messages still lack retained raw exit status, and surrogate omits job object and suspended launch.

**RECOMMENDATION** — Treat unchanged cached executable failure as evidence against fresh linking being necessary for that failure. Do not infer linking never matters elsewhere, or that warning-producing executable is otherwise sound.

**RECOMMENDATION** — Treat msgpack threshold pass as mechanism evidence for kept executable only. Historical batch D attribution remains unsupported.

**FACT** — Supplied protocol says post-corruption passes clear nothing, measurements do not clear enum gate, and experiment does not measure repair sensitivity (`judge’s supplied protocol`, unnumbered).

**RECOMMENDATION** — Preserve those boundaries even if every predicted mechanism threshold passes.

### Evidence that changes position

**RECOMMENDATION** — Change position toward runner-compatible attribution if natural arm, actual cached runner, missing-outcome accounting, and matching-period durations jointly meet prescribed threshold.

**RECOMMENDATION** — Reduce confidence in backpressure sufficiency if long-hold arms fail to induce qualifying watchdog exits despite verified unread output and achieved hold durations. Treat result as unresolved under protocol, not universal refutation.

**RECOMMENDATION** — Abandon clean-baseline prediction if any fast-drain run exits 99. Reader delay could still amplify failure, but proposed clean separation would be absent.

**RECOMMENDATION** — If cached executable cannot be reused unchanged, stop actual-runner arm as specified. Surrogate results cannot substitute for missing actual-runner evidence; no cache-bypass fallback is warranted.
