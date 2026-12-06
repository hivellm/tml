Position: Pipe backpressure inside the timed test function is the sufficient mechanism for intern exit 99; drain cadence decides, and hold:5:250 will show it cleanly. Cached runner reruns will reproduce timeouts without a fresh link, at a low rate. Msgpack sufficiency arm likely passes on the kept artifact, and historical attribution stays impossible regardless.

## Predictions: OS probe

- Event coalescence confirmed: multiple sets before one wait collapse to a single wake. Probability 0.9. **EXTERNAL (unverified)**: documented auto-reset semantics; probe verifies locally.
- Default pipe capacity: writer blocks after 4,096 unread bytes. **EXTERNAL (unverified)**: 4,096 is the common default for `CreatePipe` with size 0; B must measure. Any value ≤ 8,192 still supports the mechanism given the 59,317-byte volume (**FACT**, queue/042-reply.md). Falsifier: capacity ≥ 65,536, which kills the backpressure mechanism for intern.
- `FlushFileBuffers` on the pipe write end blocks until the reader drains. Probability 0.85. **EXTERNAL (unverified)**: documented pipe flush semantics; probe verifies.
- Actual `Sleep(5)`: median 15–16 ms if nothing requests a higher timer resolution; ~5 ms if the runtime or host requests 1 ms. I predict 15–16 ms. **EXTERNAL (unverified)**: Windows default resolution 15.6 ms; B must check whether the TML runtime calls a resolution API.

## Predictions: baseline

- Fast-drain intern: 0/30 exit 99. Fast-drain msgpack: 0/30 exit 99. Probability 0.85. **HYPOTHESIS**: fast drain keeps the pipe empty, so the timed function never stalls. Any baseline exit 99 leaves intern attribution unresolved per protocol (**FACT**), and would point at load or a watchdog startup race instead.

## Predictions: intern treatments

- sleep:5, 30 runs: 20–30/30 exit 99 with the exceeded-100 ms line; point estimate 26/30. Reasoning (**HYPOTHESIS**): with ~4 KB effective capacity, 59,317 bytes need ~15 drain cycles; 15 × 15.6 ms ≈ 230 ms > 100 ms budget. If the probe shows capacity ≥ 64 KB, I predict 0/30 instead. I read "natural drain arm" in the thresholds as this arm; under that reading, ≥3 exit 99 with basic outcome absent: probability 0.9.
- exact:1, 20 runs: 0/20 exit 99. Drain keeps the pipe empty; total stall ≈ 15 ms.
- exact:5, 20 runs: 0/20 exit 99, probability 0.7; accept 0–2/20. Boundary risk: 15 × 5 ms ≈ 75 ms plus warning-formatting time may cross 100 ms. Formatting cost is unmeasured (**HYPOTHESIS**).
- exact:16, 20 runs: 20/20 exit 99 with exceeded line; ≥18/20 probability 0.9. 15 × 16 ms ≈ 240 ms > 100 ms.
- hold:5:250, 10 runs: 10/10 exit 99 with exceeded line; ≥8/10 probability 0.9, which meets the mechanism-sufficient threshold. Writer blocks after capacity bytes; the timed function stalls well past 100 ms. Caveat (**EXTERNAL (unverified)**): the watchdog's own stderr flush may block on the same full pipe until the reader resumes at 250 ms; exit 99 still lands, but the kill timestamp shifts. Recorded durations will show this. Not a validity failure.

## Predictions: msgpack treatments

- exact:5, 20 runs: 0/20 exit 99.
- hold:5:50, 20 runs: 0/20 exit 99, probability 0.8. A 50 ms stall sits under the 100 ms budget with recovery headroom. Risk: if the msgpack test's own runtime is near budget, 50 ms crosses it; recorded durations decide.
- hold:5:250, 20 runs: ≥15/20 exit 99 with float_bin_ext open, probability 0.6. Conditional (**HYPOTHESIS**): the kept msgpack executable must write more than the effective pipe capacity to the held pipe. Byte volume for this artifact is unmeasured, and the kept executable differs from the historical batch D artifact (**FACT**, queue/042-reply.md). If recorded held-pipe bytes fall below capacity, I predict 0/20, the sufficiency threshold fails, and that says nothing about the mechanism in general.

## Predictions: cached actual runner, 30 runs

- Executable reused unchanged, hash stable, no Building line: probability 0.9, given the metadata-restore path B described (**FACT**).
- Timeout messages: 3–10/30; ≥3/30 probability 0.6. The real drain loop mixes event waits with sleep cadence; coalescence plus ~15.6 ms effective sleep produces stalls straddling 100 ms (**HYPOTHESIS**).
- The runner discards raw stderr and status for timeout classification (**FACT**), so runner timeout messages cannot prove exit code 99. Only the surrogate arms with raw capture prove the kill code. The surrogate lacks job object and suspended launch (**FACT** per request), so kill-path conclusions stay bound to the surrogate.

## What results establish and cannot

- Clean baseline plus intern hold:5:250 ≥8/10 with exceeded line: mechanism sufficient. Pipe backpressure inside the timed region inflates measured duration past 100 ms. Establishes nothing about historical batch D.
- Additionally sleep:5 ≥3 exit 99 with basic outcome absent, cached runner ≥3/30, and duration overlap: runner-compatible event reproduced. Still cannot establish the runner's exit-status path, because status is discarded (**FACT**).
- ≥1 cached runner failure on the unchanged artifact: fresh link unnecessary (**FACT** per threshold logic).
- Msgpack hold:5:250 ≥15/20 with both controls 0/20: mechanism sufficient for the kept artifact only. Never historical attribution (**FACT**: artifact differs).
- Any baseline exit 99, absent induced failure, or unmet threshold: unresolved, not universally refuted (**FACT** per protocol). No arm clears the enum gate or measures repair sensitivity (**FACT**).

Coalescence note: the probe will confirm coalescence exists, but **HYPOTHESIS**: coalescence alone cannot drop a persistent signal; it merges redundant sets, and the event stays signaled until one wait consumes it. That matches the **FACT** that coalescence cannot explain the missing outcome in this one-file program. Losing the outcome requires the writer blocked with the outcome write never attempted, i.e., backpressure, not event semantics.

## Defects

None fatal. One ambiguity: "natural drain arm" is undefined in the threshold text; I chose the sleep:5 reading and stated it. If the judge means another arm, threshold mapping shifts but the per-arm predictions stand. Post-corruption passes clearing nothing and missing-outcome never counting as pass are already in the protocol (**FACT**); no correction needed.

## What would change my position

- Any baseline exit 99: abandon clean attribution; investigate machine load or watchdog startup timing.
- exact:16 at 0/20 while hold:5:250 ≥8/10: cadence model wrong; stall duration matters but throughput does not; reexamine reader chunk size.
- Cached runner 0/30: single-run reproduction insufficient; historical trigger likely concurrency or load; deprioritize single-file repro.
- Probe capacity ≥ 65,536: intern backpressure mechanism dead; redirect to the event/lock path.
- sleep:5 at 0/30 with capacity ≤ 8,192 confirmed: effective per-wake read size exceeds 4 KB; cadence thresholds for exact:N shift accordingly.
