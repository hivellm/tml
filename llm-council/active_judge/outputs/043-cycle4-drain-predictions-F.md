**RECOMMENDATION:** Protocol can distinguish pipe-backpressure mechanism from unrelated instability. No fatal feasibility defect appears. I predict intern induced failures reproduce strongly; cached-runner recurrence reaches threshold less certain.

**FACT:** Kept intern runs emit 59,317 stderr bytes and 500 `INVALID FREE` warnings inside timed test function. Crash handler writes and flushes stderr before watchdog cancellation. Watchdog also writes and flushes before `TerminateProcess(99)`. Raw runner stderr and status are discarded. `queue/042-reply.md`, B source/artifact facts.

**HYPOTHESIS:** Held stderr reader fills pipe, blocks warning writes or later flushes, delays watchdog-related output, and makes timeout classification sensitive to draining. This can explain induced failures, but cannot alone prove historical root cause.

## OS probes

**HYPOTHESIS:** Auto-reset event coalescence probe reports coalescence in every repeated paired signal case. Probability: 0.90. A non-coalescing result changes this prediction and weakens any event-loss explanation.

**HYPOTHESIS:** Default anonymous-pipe capacity measures 4,096 bytes. Probability: 0.70. Any other measured capacity does not invalidate pipe-backpressure theory; it changes expected fill timing.

**HYPOTHESIS:** `FlushFileBuffers(stderr)` blocks while pipe reader is held and writer has pending data. Probability: 0.85. No measurable blocking under deliberate no-read condition would substantially weaken proposed intern mechanism.

**HYPOTHESIS:** `Sleep(5)` lasts at least 5 ms and commonly exceeds 5 ms. Probability: 0.95. A material early return below requested duration would invalidate timing assumptions behind `exact:5`.

## Fast-drain baseline

**PREDICTION / HYPOTHESIS:** Intern fast-drain baseline: 0/30 exit 99. Probability: 0.80. Msgpack fast-drain baseline: 0/30 exit 99. Probability: 0.85.

**FACT:** Any baseline exit 99 leaves relevant attribution unresolved rather than universally refuted. `queue/042-reply.md`, B protocol thresholds.

**RECOMMENDATION:** Treat even one baseline exit 99 as protocol contamination for that executable. Preserve raw streams and timing, then do not claim induced mechanism sufficiency from that executable.

## Intern surrogate arms

**PREDICTION / HYPOTHESIS:** `sleep:5`, 30 runs: 0–2 exit 99. Probability: 0.75. This arm should resemble active draining more than held-reader behavior.

**PREDICTION / HYPOTHESIS:** `exact:1`, 20 runs: 0–1 exit 99. Probability: 0.80.

**PREDICTION / HYPOTHESIS:** `exact:5`, 20 runs: 0–2 exit 99. Probability: 0.65. This is nearest timing comparator, so rare failures remain plausible.

**PREDICTION / HYPOTHESIS:** `exact:16`, 20 runs: 0–1 exit 99. Probability: 0.80. Longer exact timing should reduce deadline pressure if pipe draining remains prompt.

**PREDICTION / HYPOTHESIS:** `hold:5:250`, 10 runs: 8–10 exit 99, with program’s own exceeded-100-ms line in each counted failure. Probability: 0.75 for threshold success. Fewer than 8 exit 99, or exit 99 without own exceeded line, fails mechanism-sufficiency threshold.

**FACT:** Intern mechanism threshold requires zero fast-drain exit 99 and at least 8/10 `hold:5:250` exit 99 with program’s own exceeded-100-ms line. `queue/042-reply.md`, B protocol thresholds.

**RECOMMENDATION:** If this threshold passes, conclude only that held stderr draining can cause this kept executable’s timeout path. Do not conclude event coalescence caused failure, or that this was historical batch-D cause.

## Cached actual intern runner

**PREDICTION / HYPOTHESIS:** Actual cached runner produces 3–7 timeout messages in 30 restored-metadata runs. Probability: 0.55 for at least 3/30. I assign lower confidence than held-reader result because natural runner draining, process launch timing, and runner status loss add uncontrolled variation.

**FACT:** Cached executable can rerun unchanged through actual runner after restoring saved result metadata; cache pass otherwise skips execution. Runner drops raw stderr and exit status for timeout classification. `queue/042-reply.md`, B source/artifact facts.

**FACT:** At least 3/30 cached-runner timeout messages on unchanged reusable artifact is required for runner-compatible event reproduction. `queue/042-reply.md`, B protocol thresholds.

**RECOMMENDATION:** If at least 3 messages occur and durations overlap matching-period surrogate arm, report fresh compilation unnecessary for recurrence. Do not report raw exit-99 confirmation for actual runner, because runner does not retain it.

**RECOMMENDATION:** If cached runner has 0–2 timeout messages, report runner-compatible recurrence unresolved. Do not use this to reject surrogate backpressure result.

## Msgpack arms

**PREDICTION / HYPOTHESIS:** Msgpack `exact:5`, 20 runs: 0/20 exit 99. Probability: 0.85.

**PREDICTION / HYPOTHESIS:** Msgpack `hold:5:50`, 20 runs: 0/20 exit 99. Probability: 0.70. This arm may be near boundary, so confidence is lower.

**PREDICTION / HYPOTHESIS:** Msgpack `hold:5:250`, 20 runs: 15–20 exit 99 while `float_bin_ext` remains open. Probability: 0.65 for threshold success.

**FACT:** Msgpack threshold requires at least 15/20 `hold:5:250` exit 99 with `float_bin_ext` open, and zero failures in both `hold:5:50` and `exact:5`. It cannot support historical attribution because kept executable differs from batch-D artifact. `queue/042-reply.md`, B protocol thresholds and artifact facts.

**RECOMMENDATION:** A passing msgpack threshold establishes only induced susceptibility of kept msgpack executable under held stderr draining. It cannot establish cause of historical batch D.

## Validity limits

**FACT:** Surrogate lacks job object and suspended launch. `queue/042-reply.md`, B protocol.

**RECOMMENDATION:** Keep surrogate and actual-runner claims separate. Surrogate can establish pipe/drain mechanism. Actual runner can establish recurrence through production path. Neither alone establishes all runner semantics.

**FACT:** Timeout after final flushed file outcome cannot explain missing outcome in one-file intern program. No measurement clears enum gate or measures repair sensitivity. `queue/042-reply.md`, B source/artifact facts.

**RECOMMENDATION:** Do not connect results to enum gate, missing final outcome, or repair sensitivity. Those claims remain out of scope.

**HYPOTHESIS:** Evidence changing position: zero fast-drain failures plus passing intern hold threshold would raise confidence in backpressure mechanism. Failure of flush-block probe, fewer than 8/10 intern held failures, or induced failures without own exceeded line would lower confidence and leave attribution unresolved.
