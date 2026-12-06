I support Step 0. It can reject W=2 before compiler edits and can test whether quiet window, not faster polling alone, breaks refill-gap stalls. I would not extend `Process::wait` unless coordinator-only replay passes and separate callers need repair.

**FACT** — Cycle 4 showed `Sleep(5)` ended by code 99 in 15 of 30 surrogate runs, while per-pipe readers had 0 of 30 code-99 endings. Complete surrogate runs had about 59,820 stderr bytes. `Sleep(5)` passes took 217–248 ms; reader-thread passes took about 4 ms from test start to pass. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, section 1.

**FACT** — Cycle 4 also showed one polling pass drains only one pipe-fill, and immediate second and third reads find nothing. `testing_coordinator.cpp` sleeps 5 ms after a pass with no ended program. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, sections 1–2.

**HYPOTHESIS — prediction: baseline `Sleep(5)`.** Probability of at least one code-99 ending in 30 runs: 0.98. Likely code-99 count: 10–20. Successful completion time: 210–260 ms. Complete expected capture conditional on exit 0: probability 0.99. CPU tradeoff: lowest among polling arms; probability 0.95 that its reader CPU is below W=2. This prediction is wrong if baseline has no code-99 ending, or if median successful elapsed time is at most 60 ms.

**HYPOTHESIS — prediction: one reader thread per pipe.** Probability of any code-99 ending in 30 runs: 0.01. Likely completion time: 15–35 ms. Complete expected capture conditional on exit 0: probability 0.999. CPU tradeoff: reader CPU likely above baseline but below or comparable to W=2; probability 0.70 that it uses less reader CPU than W=2. This prediction is wrong if any code-99 ending occurs, capture differs, or median completion exceeds 60 ms.

**HYPOTHESIS — prediction: fair polling, W=0.** Probability of at least one code-99 ending in 30 runs: 0.75. Likely successful completion time: 180–260 ms if yields fail to let writer refill before next idle decision; 20–60 ms if yielding reliably schedules writer promptly. Complete expected capture conditional on exit 0: probability 0.99. CPU tradeoff: higher than baseline; probability 0.90 that reader CPU exceeds baseline. This arm is decisive for need for quiet window. This prediction is wrong if it has no code-99 endings and median elapsed time is at most 60 ms.

**HYPOTHESIS — prediction: fair polling, W=2 ms.** Probability of any code-99 ending in 30 runs: 0.03. Likely completion time: 20–60 ms. Complete expected capture conditional on exit 0: probability 0.999. CPU tradeoff: highest of baseline, W=0, and W=2; probability 0.85 that reader CPU exceeds W=0. This prediction is wrong if any time-limit ending occurs. Per locked protocol, one such ending blocks production implementation pending decision.

**RECOMMENDATION** — Record raw exit status, limit text, exact stdout and stderr byte counts, elapsed time, reader CPU time, service-gap maxima, arm order, executable SHA-256 before and after, and capture hashes where expected bytes are known. A run with exit 0 but incomplete or mismatched capture fails. A missing result fails. Do not turn a control failure into threshold relaxation.

**RECOMMENDATION** — Interleave in repeating four-arm blocks, with exact random or fixed recorded order chosen before first launch. Do not run all baseline trials first. This limits time-drift and machine-state confounding.

**FACT** — B’s stated Step 0 criterion is: W=0 has any time-limit ending or median elapsed above 60 ms supports quiet-window need; W=2 has any time-limit ending returns design to council before C++ work. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, section 9.

**RECOMMENDATION** — Keep those criteria unchanged. Baseline must reproduce failure, and reader-thread control must reproduce success. If either intended contrast fails, outcome is inconclusive even if W=2 passes.

**HYPOTHESIS** — This experiment can discriminate refill-gap hypothesis at surrogate level. Strong support requires baseline failures, reader-thread success, W=0 failure or median above 60 ms, and W=2 clean completion with full capture. That pattern isolates delay after an emptied pipe as material, and shows a 2 ms no-sleep window fixes it in this pacing model.

**HYPOTHESIS** — W=2 success alone does not prove actual coordinator repair. Surrogate pass cost differs from C++ coordinator pass cost, and real coordinator has blocking end handling, process start, and final reads. B identifies these unmeasured stalls. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, sections 1 and 4.

**RECOMMENDATION** — Only execution-blocking ambiguity: define exact W=0 and W=2 yield primitive and clock. State whether “yield” is `SwitchToThread`, `Sleep(0)`, or another call; state monotonic clock source and whether `last_activity` updates once per pass or per byte-read event. These choices can change writer scheduling and W=0 result. No other ambiguity should block Step 0.

**RECOMMENDATION** — If Step 0 passes W=2 threshold, choose coordinator-only production pacing first. Permit narrow `Process` read-activity reporting only if coordinator cannot otherwise see bytes drained during `is_done()`. Do not change `wait(timeout)` in first patch.

**FACT** — `wait(timeout)` has other callers in pipeline and query code, while coordinator loop is reproduced failure location. `wait(timeout)` reads pipes once, then waits up to 50 ms. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, section 2.

**RECOMMENDATION** — Keep `Process::wait` extension separate because it widens affected callers and validation surface. Extend it only after coordinator patch passes matched real-runner replay, and only if a focused `wait()` fixture demonstrates same throughput defect. Shared pacing helper is acceptable only if coordinator and `wait()` both use identical production code, not copied rules.

**RECOMMENDATION** — Permanent regression must exercise actual production coordinator pacing. Add noisy child/process fixtures for byte integrity and termination, but treat them as `Process` coverage only. Add at least one integration regression through `execute_suites_parallel` or normal `tml test`, using actual coordinator loop, actual pipe polling, and unchanged test-program output path. It must assert exit status plus exact expected output, not elapsed time alone. A duplicated surrogate or standalone imitation cannot be permanent proof of coordinator behavior.

**FACT** — B proposes `tml_process_tests` through production `Process`, but states it does not cover `execute_suites_parallel`; B proposes real-runner replay and possibly one noisy TML test for that gap. `llm-council/bench/2026-12-06-cycle5-feasibility.md`, section 8.

Evidence changing this position: W=0 cleanly completes within 60 ms in all 30 runs with full capture would remove case for quiet window. Any W=2 code-99 ending blocks patch authorization. W=2 clean surrogate results followed by real-coordinator failures would favor dedicated readers or investigation of coordinator blocking sections, not automatic `wait()` expansion.
