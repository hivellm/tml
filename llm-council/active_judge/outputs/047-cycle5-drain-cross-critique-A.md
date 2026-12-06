## Position

Bounded activity-aware polling first patch. Cheap, local, kills measured backpressure cause. Dedicated readers hold as fallback, not first: lifecycle risk under shared `Process` callers outweighs benefit while polling unproven.

## Strongest objections

**Bounded polling.** FACT (file 20 §3): parse and coverage work sit on same thread; while result handled, no program read. Polling cannot fix that gap — eight noisy children plus one ended program recreates full-pipe stall during parse burst. Polling fixes sleep gap only.

**Dedicated readers.** FACT (file 20 §1): `Process` shared by `tml_stage.cpp`, `query_core.cpp`, unified loop. Threads change destruction and `wait()` semantics for all callers unless opt-in; opt-in adds constructor surface and per-caller flag wiring. FACT (file 20 §4): final blocking read-to-EOF requires every write-end holder to close. Reader blocked on EOF after child exit hangs join exactly like today’s final drain, but now inside thread teardown — cancellation path is new code, unproven.

## Factual overclaims

E: “drain rate alone decides.” Overclaim. FACT (file 20 §6): 28 slow-reader runs took two to three times limit with no limit line (G-208) — watchdog coverage varies independently of drain rate. Drain rate is necessary condition for reproduced intern endings, not sole decider. HYPOTHESIS only.

E: “threads cost nothing.” Overclaim. EXTERNAL (unverified): blocked `ReadFile` idles, but creation, context switches, and join cost are unmeasured at 16 threads. B measures CPU and wall on 60 s sleeper before claim stands.

E: “parent already closes write-end copies, else final read would hang; it does not.” Overclaim. Final read never hangs in observed runs because no test program spawns handle-inheriting descendants today. FACT (file 20 §2): job object setup exists; inheritance flags read at `testing_process.cpp:245-353` not yet verified. Assertion requires code read, not inference from absence of observed hang.

E: “API unchanged, so callers untouched.” Judge correct: unchanged signature proves nothing. Threaded `drain_pipes()` changes timing of buffer handover; caller looping `read_stdout()` until nonzero could spin differently, or miss tail bytes if handover races append. HYPOTHESIS: no caller depends on drain timing; B greps and smoke-tests each, does not assume.

F: forced sleep after 4 immediate active passes reintroduces measured 15.6 ms gap on recurring producer. FACT (file 20 §6): intern run needed 15–17 passes at one pipe-fill each; recurring output across capped passes hits sleep mid-run. Fix: sleep only after pass with zero progress across all children; no cap on active passes, or cap high enough that steady producer never reaches it. Yield, not `Sleep`, after cap.

A: “eight concurrent intern-like children, no child exceeds 2× thread-per-pipe median” as polling acceptance — threshold fine, but A also claims “parse from completed buffer only after EOF join/capture-complete flag” preserves behavior. FACT (file 20 §3): stdout parsed only after program ended, yes; but today parse reads buffer handed over incrementally via `read_stdout()` calls during run. Coordinator collects through `read_stdout()` per pass (:355-376). Reader design must feed same handover, not only final buffer, else coordinator sees empty stdout until exit — behavior change.

## Process capture versus coordinator reporting

FACT (file 20 §4, G-207): exit code 99 result keeps neither code nor stderr. FACT (file 20 §5): `timed_out` cannot be true on coordinator path. So runner-reported TIMEOUT text is classification artifact, not capture truth. Raw validation must read `Process`-layer exit code and stderr bytes directly; coordinator JSON alone cannot distinguish code 99 from crash. All proposals recording only runner-visible outcomes miss this. RECOMMENDATION: harness records exit code and stderr hash at Process layer per trial; runner classification recorded separately and never used as pass/fail oracle.

## Inherited-writer EOF and join ordering

FACT (file 20 §4): blocking EOF read ends only when every writer closes. HYPOTHESIS: descendant inheriting write end delays EOF after direct-child exit. Polling patch leaves final drain untouched — risk pre-exists, unchanged, and judge correctly forbids new lifecycle policy. Reader design: join only after EOF or established cancellation; never join while read blocked with no cancel path. EXTERNAL (unverified): `CancelSynchronousIo` or closing read handle from owning thread can unblock `ReadFile`; B verifies which works on anonymous pipes in this SDK before any reader patch. Order: exit observed → record exit code → readers reach EOF → seal buffers → parse. No detached threads.

## Preferred first bounded patch

Inside `drain_pipes()` Windows path only: loop `PeekNamedPipe`/`ReadFile` per pipe with per-call budget (proposed: 4 rounds × 4,096 bytes per pipe, alternating first pipe), return activity flag. Coordinator: skip `sleep_for(5 ms)` when any drain in pass reported progress; keep sleep on idle pass. No cap-then-sleep (F’s flaw). No timeout, watchdog, enum, grouping change. G-200 stays open; no historical closure claimed.

Prediction: intern code-99 0/30, stderr 59,820 bytes 30/30. Falsifier: any code-99 in 30 patched trials with complete capture → switch to dedicated readers; backpressure necessary but not sufficient → G-208 next.

Evidence changing choice: polling hits 0/30 with complete capture and idle CPU within 1 point of baseline → keep polling, drop readers. Polling leaves code-99 only under concurrency or parse stalls → readers preferred, scope narrowed to coordinator-instantiated flag.

## Regression and replay

Minimum feasible regression: extend existing small gtest target pattern (FACT file 20 §8: three small targets build via `scripts\build.bat --tests --target <name>`; large `tml_tests` broken since March, G-100/G-101). Cases: >4,096 bytes stderr burst then exit 0; interleaved both pipes; exit 99 with FATAL line preserved; `wait(2 s)` kills 60 s sleeper (`timed_out=true`); descendant-closes-with-parent. Deterministic fixtures generate expected bytes in code; exact byte and hash equality asserted against fixture definition, not against prior warning output — warning stability not assumed (G-206 shows warning volume is incidental).

Matched real-runner validation: FACT (file 20 §7): DLL CRC change deletes all 200 cached programs; run on failed cached folder reruns without compiling, 3 s per trial, 30/30. Protocol: baseline 30 intern + 20 msgpack trials pre-rebuild with kept exes, save raw exes and `tests.json` as single files in `.sandbox`. Post-rebuild, restore saved exe bytes plus narrowly patched `tests.json` carrying current compiler hash; verify exe hash unchanged every trial; stop on any recompile. HYPOTHESIS (E): cache validates presence and metadata, not per-exe content hash — B confirms in `testing_test_cache.cpp:560-585, 643-705` before relying on restore. If per-exe hashing blocks restore, comparison collapses to post-rebuild recompiled exes; byte-identity of recompiled exes must then be demonstrated, not assumed. Thresholds above are acceptance proposals; final protocol and sample sizes follow B feasibility review.

## Code questions B must settle

1. `testing_process.cpp:245-353`: pipe handle inheritance flags — does parent close its write-end copies; can descendants inherit?
2. `testing_test_cache.cpp:560-585, 643-705`: does cache validate per-exe content hash or presence plus metadata only?
3. `Sleep(1)` actual duration on this machine; `PeekNamedPipe` cost per call.
4. Cancel path for blocked synchronous pipe `ReadFile` in this SDK.
5. Each `Process` caller (`tml_stage.cpp` ×2, `query_core.cpp`, unified loop :886-916): dependence on drain timing or buffer handover cadence.
6. Whether small gtest target can instantiate `Process` directly and assert exit code plus stderr bytes at Process layer, bypassing G-207 classification loss.
7. Runner-only rebuild wall time via `scripts\build.bat`.
