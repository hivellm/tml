# Voice C — prediction round

Position: the pipe-blocking hypothesis is credible and the protocol is mostly sound. I predict intern hold:5:250 passes its threshold, msgpack hold:5:250 passes, and the cached-runner recurrence is the arm most likely to miss. One validity defect needs correction before results: the "natural drain arm" must be named in advance.

## FACTS relied on (file 042-reply.md)

- Each kept intern run emits 59,317 stderr bytes in 504 lines, 500 INVALID FREE warnings, inside the timed test function.
- Crash handler writes and calls `FlushFileBuffers(stderr)` before watchdog cancellation; watchdog prints and flushes before `TerminateProcess(99)`; runner discards raw stderr/exit status on timeout.
- Kept msgpack executable differs from historical batch D artifact, so historical attribution is excluded regardless of outcome.
- Timeout after the final flushed outcome cannot explain a missing outcome in the one-file intern program.

## EXTERNAL (unverified) assumptions behind my predictions

- Default anonymous-pipe capacity on Windows is one page, 4096 bytes, when `CreatePipe` gets `nSize=0`. Voice B must confirm on the owner machine; if the probe shows capacity ≥ 59,317 bytes, no hold arm can block and the whole blocking hypothesis fails in this form.
- `FlushFileBuffers` on a pipe write handle blocks until the reader consumes the data; an auto-reset event coalesces multiple `SetEvent` calls into one wake. Both are standard Windows semantics but must be confirmed by the OS probe, as the judge already requires.
- `Sleep(5)` with default timer resolution (~15.6 ms tick) can return anywhere from ~5 to ~16 ms. Predict measured mean under 20 ms; if the probe shows Sleep(5) landing near or above 100 ms, the sleep:5 arm is invalid as designed.

## Predictions per arm

**OS probes.** Event coalescence confirmed, probability > 0.9. Flush blocking confirmed under delayed-reader probe, probability > 0.8. Default capacity: predict 4,096 bytes, acceptable range 4,096–65,536; falsifier for the whole protocol is capacity ≥ 59,317.

**Fast-drain baseline, intern, 30 runs.** Predict 0/30 exit 99, all runs emit ~59,317 bytes. A dedicated reader thread keeps the pipe empty, so warnings never block. Any baseline exit 99 would falsify "blocking is necessary" and leave attribution unresolved, exactly as the protocol says. Baseline msgpack: same prediction, 0/30.

**Intern sleep:5, 30 runs.** Predict 0–2/30 exit 99. Brief reader pauses add latency per flush but total added time should stay under the 100 ms budget. Falsifier for my direction: ≥ 5/30 would mean even mild drain latency is destabilizing, strengthening the natural-drain arm beyond my estimate.

**Intern exact:1, 20 runs.** Predict 12–18/20 exit 99. Byte-at-a-time drain maximizes writer blocking.

**Intern exact:5, 20 runs.** Predict 6–14/20 exit 99. This is the arm I would designate as the natural-drain arm (see defect below). Of the exit-99 cases, predict only 1–4 show the basic outcome absent, because the crash handler and watchdog both flush before termination (FACT, file 042). Probability that this arm alone satisfies "≥3 exit 99 with basic outcome absent": about 0.4.

**Intern exact:16, 20 runs.** Predict 1–6/20 exit 99.

**Intern hold:5:250, 10 runs.** Predict 9–10/10 exit 99 with the program's own "exceeded 100 ms" line. With 4,096-byte capacity, the pipe fills after roughly 30–40 warnings (~118 bytes each, derived from 59,317/504, FACT file 042); the writer then blocks past 100 ms. Threshold ≥8/10 met. If this arm fails, the blocking hypothesis is dead in its current form and capacity is the first thing to re-examine.

**Msgpack exact:5, 20 runs.** Predict 0/20 exit 99, matching the required threshold. If msgpack writes large binary payloads in few writes, even 5 ms drain gaps should not accumulate 100 ms of blocking.

**Msgpack hold:5:50, 20 runs.** Predict 0/20, threshold 0/20 met. Risk: if the msgpack deadline is close to 50 ms of effective blocking, this arm produces failures and the protocol's own mechanism-sufficiency gate fails. I cannot check the deadline; B must. This is a design risk, not a fatal defect.

**Msgpack hold:5:250, 20 runs.** Predict 16–19/20 exit 99 with `float_bin_ext` open; threshold ≥15/20 met. Establishes mechanism sufficiency only; never historical attribution, since the kept exe differs from batch D (FACT, file 042).

**Cached actual intern runner, 30 runs.** Predict 1–6/30 timeout messages. Probability of reaching the ≥3/30 threshold: about 0.5. This is the weakest predicted arm because the restored metadata path skips execution on cache hit and the timeout historically may have depended on first-run conditions the metadata restore cannot recreate. If it returns ≥3/30, that establishes that a fresh link is unnecessary, which is a real and useful result. If it returns 0/30, that does not refute the mechanism; it only says the cached-rerun harness does not reproduce it, leaving runner-level recurrence unresolved.

**Duration overlap** between cached-runner timeouts and the matching-period arm: predicted to hold if exact:5 fails at all, since both should cluster just above 100 ms.

## What results can and cannot establish

- hold arms passing plus clean baselines establishes pipe blocking is a sufficient mechanism for exit 99 on this machine. Nothing more.
- Natural-drain arm with ≥3 absent-outcome failures would establish runner-compatible symptom reproduction. Given the flush-before-terminate facts, I consider this the least likely sub-threshold to pass and the most informative if it does.
- Cached runner ≥3/30 establishes unchanged-artifact recurrence and that a fresh link is unnecessary. 0/30 establishes nothing negative.
- No arm clears the enum gate or measures repair sensitivity (FACT per judge's constraints).
- Msgpack arms can never attribute batch D (FACT, file 042).

## Fatal defect flag

One defect requiring correction before results: the protocol says "natural drain arm has at least 3 exit 99 with basic outcome absent" but does not name which arm is the natural-drain arm. If the arm is chosen after seeing results, the threshold is post hoc and invalid. Designate it now; I recommend exact:5 as the designation. This is a specification fix, not scope expansion. I find no other fatal feasibility defect; all other concerns above are falsification risks, not design errors.
