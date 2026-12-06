Position: W=2 arm passes clean, W=0 arm fails like baseline; step 0 discriminates refill-gap hypothesis if baselines reproduce. Authorize coordinator-only patch first; defer `Process::wait(timeout)` change. One ambiguity blocks execution: W=2 arm must keep draining during window, not bare-yield, or arms collapse.

## Predictions per arm (numbers are predictions, not measurements)

**Baseline Sleep(5).** FACT: Cycle 4 gave 15/30 code 99 with imitation, 20/30 with real runner; passes took 217–248 ms (file 048, section 1). HYPOTHESIS: per-run code 99 rate ≈ 0.5, so P(any code 99 in 30) ≈ 0.98. Median pass elapsed 210–250 ms. Complete capture (59,820 stderr bytes) in every pass; code 99 runs may truncate. Lowest reader CPU; service gaps ≈ 15.6 ms.

**Threads-per-pipe control.** FACT: 0/30 code 99, start-to-pass 16–23 ms (file 048, section 1). HYPOTHESIS: P(any code 99) ≤ 0.05; predict 0/30. Elapsed 15–25 ms. Complete capture 30/30. CPU cost: thread wakeups per fill; small absolute.

**W=0 (skip sleep after progress, no window).** HYPOTHESIS: fails. Pass after drain re-reads microseconds later, before writer woken; refill takes ≈ 0.3 ms (INFERRED in file 048, section 1, from 15 KB/ms write rate). Empty re-read counts idle, loop sleeps 15.6 ms. One fill per sleep remains — same as baseline. Predict: per-run code 99 rate 0.4–0.55, P(any) ≥ 0.95; median pass elapsed 200–260 ms; capture complete on passes. CPU: near baseline. Proves me wrong: 0 code 99 in 30 AND median elapsed < 60 ms — then plain skip-sleep suffices, window unneeded, B's hypothesis refuted.

**W=2.** HYPOTHESIS: passes. Window of 2 ms covers ≈ 6 refill intervals (7× measured 0.3 ms refill); drains stay dense while output flows, like 1.5 ms arm but tighter (no fixed pacing gap). FACT: 1.5 ms arm gave 0/20 at ≈ 21 ms. Predict: 0/30 code 99; any code 99 blocks production per locked threshold, correct outcome if so. Median elapsed 5–25 ms (below 1.5 ms arm, since drain-to-drain latency ≈ one pass time, not fixed 1.5 ms). Complete capture 30/30. CPU: coordinator busy during flow plus ≤ 2 ms tail after last byte; total reader CPU highest of polling arms but bounded by short run; passes/sec far above baseline. Idle programs unchanged — sleep path untouched (file 048, section 1 pseudocode).

Inconclusive rule agreed: baseline or control failing to reproduce contrast makes causal reading void; thresholds stay (RECOMMENDATION, matches file 048 section 9 logic — with true rate 0.5, ≥10/30 occurs 98/100).

## Does step 0 discriminate refill-gap hypothesis?

Yes, with condition. W=0 and W=2 share identical idle-sleep behavior; differ only in dense re-polling after progress. W=0 fails + W=2 passes isolates the window as causal factor — i.e., gap between drains during active writing, not total pacing overhead, drives code 99. Threads control corroborates: dense service, no code 99. Condition: baselines reproduce (Sleep(5) shows endings, threads clean). If both W arms pass, window not shown needed; if both fail, hypothesis survives but polling design itself indicted — go back before C++.

## Execution-blocking ambiguity (one)

W=2 arm definition: "fair polling yielding until 2 ms since last drained byte." Ambiguous whether window loop performs full drain passes (read both pipes each iteration) or bare processor yields with timer. Bare yields never see refill, window always expires empty, W=2 degenerates into W=0 — arms identical, experiment measures nothing. Must be locked before run: during window, each iteration = full pass (drain both pipes), window timer resets on any byte from any pipe; yield only fills time between passes. FACT: B's pseudocode implies this (file 048, section 1) but arm wording in request does not state it. Second, lesser point, not blocking: initial `last_activity` must be set at child start, else silent-then-loud programs skip window on first burst.

## Conditional position: coordinator-only vs extending `Process::wait`

RECOMMENDATION: authorize coordinator-only first — parts 1 + 2 of B's minimal change (accessor + loop rule, file 048 section 3). Defer part 3 (`wait(timeout)` zero-wait). Reasons: (a) reproduced failure lives in coordinator loop (`C:680-682`, file 048 section 2); (b) other `wait()` callers — `tml_stage.cpp:146-151`, `query_core.cpp:279-285` (FACT, file 048 section 2) — show no reproduced defect; changing spin behavior there is unmeasured risk on compile/query paths; (c) CPU ceiling for zero-wait spin under noisy long compiles is unmeasured (HYPOTHESIS: noisy compile could hold coordinator-equivalent thread busy for compile duration — needs trace data B's section 7 line would give). Extend `wait()` only after coordinator arm retained AND trace shows `wait()`-path gap matters, or fixtures cannot reach speed otherwise. If judge insists on part 3 now, lock a pass-count or CPU-time ceiling into verdict table first.

## Permanent tests exercising production pacing

RECOMMENDATION: factor pacing decision into one shared helper — inputs: progressed flag, `last_activity`, now; output: yield / sleep 5 ms — plus B's read-only buffered-bytes accessor on `Process`. Coordinator calls helper; `tml_process_tests` case e drives eight real `Process` objects through fixture loop that calls same helper and same accessor. Pacing logic then production code, not imitation (FACT: B proposes exactly this sharing, file 048 section 3). Honest limit: fixture still duplicates loop *shape* (read, `is_done`, handle-end order); only decisions come from production. Acceptable if helper is sole place sleep duration is chosen. Case f timing threshold (< 600 ms for 256 KiB) locks behavior numerically — old code needs ≈ 1 s coordinator-way, ≈ 3.2 s via `wait()` (INFERRED, file 048 section 8). Add one in-tree TML test writing ≈ 60 KB in one test function to cover `execute_suites_parallel` end-to-end through real runner; fixture target alone never touches that loop (FACT: fixture covers `Process` + pacing, not `execute_suites_parallel`, file 048 section 8). Note: nothing runs new target automatically until `phase0q` (FACT, file 048 section 8) — regression protection is manual until then; flag, not blocker.

## Evidence that changes my position

- W=0 clean at < 60 ms median → drop window, simpler rule.
- W=2 any code 99 → refill model wrong or wake latency ≫ 0.3 ms; support B's fallback (timer resolution + 1 ms sleep) before reader-per-pipe.
- Trace showing end-handling or `CreateProcessA` gaps > 15 ms (file 048 section 4, unmeasured) → polling repair insufficient for multi-program fairness; reopen reader-per-pipe.
- Thread control showing code 99 → environment shifted since Cycle 4; all Cycle 4 priors void, re-baseline.
