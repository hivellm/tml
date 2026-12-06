**Position.** W2 retains with roughly even odds; W0 retains with roughly one-in-four. The screen proved the window rule is not needed at the surrogate's pass speed, but the judge is right that this binds nothing in production: the runner's pass is compiled code and likely several times faster (file 050, §10, HYPOTHESIS), and a pass shorter than the writer's line interval is exactly the case where W0 sleeps. W2 is robust to pass speed; W0 is not.

## Probabilities and expected ranges (independent per gate)

**Baseline reproduction (O and A each need ≥10/30 code99).**
FACT: real runner 20/30 in Cycle 4 (file 048, §1); surrogate baseline 22/30 here, 15/30 in Cycle 4, same file (file 050, §10 — rate not steady).
- P(O ≥10/30) = 0.93. Expected 17–24 of 30.
- P(A ≥10/30) = 0.90. Expected 16–24. HYPOTHESIS: the trace's two clock reads per pass do not measurably move the pacing; falsified if A's median duration drifts >10 ms from O's.
- P(both reproduce) ≈ 0.84. Correlated machine state makes true independence unlikely; joint range 0.75–0.88.

**Code99 in candidates (retain requires 0/60).**
- W0: P(0/60) = 0.50; P(1–9/60) = 0.30; P(≥10/60) = 0.20. Rationale: surrogate empty-follow fraction was 1.4% at ~30 µs pass gaps (file 050, §9–10); writer produces ~120 B per 9 µs unheld (file 050, §10, INFERRED). HYPOTHESIS: runner pass gap 5–15 µs, so most passes still find bytes — but the failure mode needs only ~14 sleeps of 15.6 ms against the 100 ms internal limit, and the accessor mandated by the contract removes the is_done() blind spot, which helps W0. The trace's pass-gap histogram is the falsifier: if median gap <9 µs and empty-follow >10%, expect code99 in W0.
- W2: P(0/60) = 0.85; P(1–9) = 0.10; P(≥10) = 0.05. Surrogate: 0/30, never slept mid-burst, start-to-outcome equal to the threaded control (file 050, §8–9). Residual risk: end-of-program handling and process start block the loop (file 048, §4, FACT) and are unchanged; a slow handling event during another program's burst can starve it regardless of pacing.

**Capture/status preservation (raw exit 0 and 59,820 stderr bytes in all 60).**
FACT: every code-0 run in all cycles had exactly 59,820 bytes; checksums vary by addresses, counts only (file 050, §8). Conditional on no code99, capture is near-certain since final reads block (file 048, §5).
- W0: P(all 60 exit0 + 59,820 B) ≈ 0.48. W2: ≈ 0.82. These ride on the code99 numbers above plus ~0.96 for stray events (heap-corruption exits, missing outcomes).

**CPU gate (median runner CPU ≤ A median +100 ms; silent passes/s ≤1.5× A).**
FACT: Windows CPU time quantizes to 15.6 ms; 16–21 of 30 surrogate runs reported 0 (file 050, §10).
- W0: P(pass) = 0.90. Its pacing adds no spin; the gate is nearly unlosable.
- W2: P(pass) = 0.85. Cost is ~2 ms of yields after each program's last byte plus the pre-first-byte window (~205 yields, ~10 µs each, file 050, §10); at 8 programs per suite that is a few quanta, under +100 ms. Falsified if trace shows many programs ending within the same window, stacking spins.
- Silent passes/s ≤1.5×A: W0 0.95, W2 0.93. Silent programs give progressed=false; both candidates reduce to today's sleep after at most one 2 ms window (reasoning from the locked rule, file 048 §1).

**Silent 1 s gate (raw99 + time-limit, 10/10 per arm).**
- A: 0.90; W0: 0.90; W2: 0.90. The kill is the program's internal limit thread, untouched. Residual risk is FACT that the limit is not always enforced (file 050, §10: no code-0 run showed the limit line despite >200 ms outcomes against a 100 ms limit; H12 unmeasured). A silent sleeper has no polling interaction, so arm differences should be nil; any arm failing 10/10 points at the limit thread, not the pacing.

**Timing target (candidate green 3/3; 600 ms on shared-poll fixture only).**
- W0: 0.70. 256 KiB = 64 fills; one sleep per fill is the 1 s failure mode, same mechanism as the coordinator question.
- W2: 0.92.
Baseline cases a–e on build A passing: 0.90 (FACT: ten existing Process cases unbuilt since March, file 048 §8, G-100/G-101 — first-run breakage possible).

## Overall qualification

- **W0 retain-eligible: 0.25** (product of ~0.50 × 0.90 × 0.90 × 0.70 × 0.90 MessagePack-not-below-A).
- **W2 retain-eligible: 0.48** (~0.85 × 0.85 × 0.90 × 0.92 × 0.90).
- **Inconclusive (weak baseline, missing proof, disturbed machine): 0.15–0.20.**
- **Neither retains: ~0.25**, dominated by W0 code99 plus a W2 CPU or unlucky-burst event.

Expected durations when passing (interning replay): W0 median 20–50 ms; W2 median 20–32 ms; O/A passing runs 217–248 ms (file 048, §1).

## What changes my preference

Default per contract: prefer W0 if both qualify — simpler, no spin, and screen showed no service-gap advantage for W2 at surrogate speed. I would switch to W2 if **any** of:
1. W0 shows ≥1/60 code99 while W2 is 0/60 — even inside the revise band, because the mechanism (empty pass → 15.6 ms sleep) is then confirmed in production, and a repaired W0 is a guess, not a measurement.
2. Trace shows W0 sleeping inside bursts (passes >1 ms apart during output) even without code99 — the failure survives at lower output volume.
3. W2's median duration matches the threaded control (≤5 ms start-to-outcome equivalent) while W0's does not.

Nothing moves me off W2→W0 other than the contract's own rule (both qualify → W0), provided W2's CPU gate passes by the measured margin, not by the 15.6 ms quantum hiding the difference; if W2 passes only because both medians read 0, I would ask for the passes-count row before accepting the gate as evidence.

## Ambiguity

None execution-blocking. "Silent passes/second" is countable from the trace's pass field; the MessagePack "not below A" comparison is defined by section 9's raw code and byte counts.

**Evidence that would change my position:** the trace's pass-gap histogram (if runner gaps are ≥30 µs, W0's clean probability rises to ~0.8); a measured empty-follow fraction <3% in the runner; or a W2 CPU median more than two quanta above A's.
