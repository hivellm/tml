Position, two sentences: B's refill-gap challenge is the right question and step 0 is the right cheap test. My predictions: W=0 fails like baseline, W=2 passes, and the arm pair cleanly discriminates the hypothesis.

## Predictions per arm (all HYPOTHESIS, not measured)

Basis (FACT, file cycle5-feasibility, section 1): Cycle 4 gave Sleep(5)=15/30 code99, reader-threads=0/30, 1.5 ms polling=0/20 at ~21 ms, refill ~0.3 ms per emptied pipe, 59,820 stderr bytes in every complete run.

**Arm 1, Sleep(5) baseline.**
- P(at least one code99 in 30 runs) ≈ 0.97. Cycle 4 rate was 15/30 (FACT, section 1); binomial with true rate 0.5 gives P(≥1) ≈ 1.
- Median elapsed when passing: 210–260 ms. FACT: Cycle 4 passed at 217–248 ms.
- Complete capture on exit-0 runs: yes, 59,820 bytes stderr, probability ~1.0 conditional on exit 0.
- Reader CPU: lowest of all arms; no number, Cycle 4 did not record it.
- Falsifier: zero code99 in 30 runs kills the baseline; then everything downstream is inconclusive per the locked rule.

**Arm 2, per-pipe reader threads (positive control).**
- P(any code99) ≈ 0.03. FACT: 0/30 in Cycle 4.
- Elapsed: 14–28 ms (FACT: pass at 16–23 ms, start at 12–19 ms).
- Complete capture: probability ~1.0.
- CPU: highest per byte, but absolute value small; no defensible number without measurement.
- Falsifier: any code99 here means machine noise dominates and no arm contrast is interpretable.

**Arm 3, fair polling, W=0.**
- P(any code99) ≈ 0.85. Reasoning (HYPOTHESIS): with one writer, a productive pass is followed microseconds later by an empty pass; W=0 makes the yield branch unreachable, so the loop sleeps ~15.6 ms after one fill. One fill per sleep, same as arm 1. Slight speedup possible because the productive pass itself costs less than a sleep, so I put the rate a little below baseline's 0.5 per run: expect 8–20 of 30 code99.
- Median elapsed when passing: 150–250 ms.
- Complete capture on exit-0 runs: yes.
- CPU: near baseline.
- Prediction against B's threshold: the "W=0 any time-limit ending or median >60 ms" condition trips. If W=0 shows zero endings and median <60 ms, the refill-gap hypothesis is wrong and the window is unnecessary — that outcome would change my position.

**Arm 4, fair polling, W=2 ms.**
- P(any code99) ≈ 0.03. Reasoning (HYPOTHESIS): after a drained byte the loop yields; writer refills in ~0.3 ms (FACT: inferred 15 KB/ms, section 1), well inside 2 ms, so passes chain until the writer finishes. 59,820 bytes at ≤4,180 per pass (FACT, section 1) means roughly 15–16 productive passes per stream; at ~0.3–0.5 ms refill each, drain takes ~5–10 ms.
- Elapsed: 18–40 ms. Above the reader-thread arm because refill is serialized with polling, far below the 60 ms threshold.
- Complete capture: probability ~1.0.
- CPU tradeoff: coordinator thread busy-spins during drain plus 2 ms tail. Prediction: runner reader CPU per trial exceeds arm 1 median by 5–40 ms, inside B's +100 ms limit. If it exceeds +100 ms, the window rule survives on endings but the processor budget in the later protocol fails — that is a revise, not a reject, under B's own table (FACT, section 9 verdict table).
- Falsifier: any code99 in this arm. Per B's locked threshold that blocks production implementation; I agree and would not weaken it.

## Does the experiment discriminate the refill-gap hypothesis?

Yes, and only because W=0 is in the matrix (RECOMMENDATION endorsed). W=0 and W=2 differ in exactly one variable: whether an idle pass immediately after a productive pass sleeps. Three outcomes, three conclusions:
- W=0 fails, W=2 passes: refill-gap confirmed; quiet window is the active ingredient. My predicted outcome.
- Both pass: refill-gap refuted; writer wake is fast enough; simpler no-window rule suffices; B's section 1 hypothesis dies.
- Both fail: neither rule works at the imitation level; per B's own conservatism (FACT, section 1: imitation slower than C++ pass, so imitation failure implies runner failure is likely but not proven) the whole polling line weakens and reader-threads move up.

Baseline/positive-control failure: if arm 1 shows no code99 or arm 2 shows one, causal reading is inconclusive. That is the locked rule and correct; no threshold weakening.

## Execution-blocking ambiguity

Only one: the surrogate's time-limit value and clock are not restated in the request. Cycle 4's numbers (21 ms at 1.5 ms polling vs 217+ ms and code99 at Sleep(5)) imply a limit somewhere between ~72 ms and ~217 ms, but the exact limit the imitation enforces to declare "time-limit ending" must be written into the locked protocol before run 1, or arms cannot be compared to the >60 ms median threshold on equal footing. Everything else is non-blocking: "yield" primitive (Sleep(0) vs SwitchToThread) should be recorded but either is fine; pass visit order should match Cycle 4's imitation (FACT, section 1: three reads per pipe per pass) and Cycle 4 presumably already fixes it.

## Conditional position on B's later plan

**Coordinator-only patch first (RECOMMENDATION).** Take section 3 parts 1 and 2, defer part 3 (`wait(timeout)` change). Reasons:
- `wait()` serves `tml_stage.cpp` and `query_core.cpp` (FACT, section 2), code paths outside the reproduced failure. Changing wait semantics there widens blast radius for zero measured benefit in this cycle.
- The failure lives in the coordinator loop; the smallest change that addresses it is parts 1+2.
- Part 3's stated purpose (fixtures running "at speed through wait()") is convenience, not correctness; fixtures can poll the coordinator's way, as B's own fallback says (FACT, section 3).
- If step 0 confirms W=2, I would still gate part 3 behind a separate measurement: does any real caller of `wait()` show the drain stall? HYPOTHESIS: none does at failing volume.

**Permanent tests exercising production pacing (RECOMMENDATION).** Two requirements:
1. The pacing rule must exist as one shared function called by both coordinator loops (FACT, section 3 proposes exactly this), so test case e (eight programs polled one thread, section 8) exercises the shipped code, not a copy. If the fixture reimplements the pass loop in test code, it tests a duplicate and rots; reject that form.
2. Keep the real-runner replay (section 6 method) as the integration check, plus the in-tree TML test writing ~60 KB in one function (section 8, INFERRED ~50% failure today) as the permanent end-to-end sentinel through `execute_suites_parallel`. The sentinel is the only piece that would catch a future regression in the coordinator itself rather than in `Process`.

What would change my position overall: W=0 passing clean (refill-gap dead, window unjustified), or W=2 CPU cost above B's +100 ms bound (pushes toward the Sleep(1)/timer-resolution alternative B keeps as second choice, FACT section 1, despite its process-wide effect).
