**Position.** Choose bounded fair polling first, but do not force a sleep after fixed active-pass cap while pipes remain backpressured. Dedicated readers have stronger single-program evidence, yet add unmeasured lifecycle risk across shared `Process` callers. Final choice must follow B’s code review and matched real-runner feasibility check.

**FACT** — Current Windows coordinator sleeps after every pass where no child ended, even if reads made progress. One thread also parses completed JSON and handles coverage, during which no other pipe is serviced. `Sleep(5 ms)` measured median `15.6 ms`. [file 20, §3]

**FACT** — Prompt reader threads had `0/30` code-99 endings for `std_intern.exe`; real runner showed limit text in `20/30`. This establishes output-service-sensitive outcomes, not production reader correctness or sole causation. [file 20, §6]

**FACT** — Slow reads can also leave tests running beyond their limit without code 99. Therefore, no drain repair proves watchdog correctness or explains every timing outcome. [file 20, §6, G-208]

## Critique of bounded activity-aware polling

**RECOMMENDATION** — Preferred first patch: bounded fair polling, coordinator-local activity scheduling, no public `Process` API change unless code inspection makes internal progress reporting impossible.

**RECOMMENDATION** — Each live process gets bounded stdout and stderr service per fair round. Rotate first process and first pipe. Return internal read-progress state. After a pass with progress, begin next fair pass without normal idle sleep. After fully idle pass, retain current sleep initially.

**HYPOTHESIS** — This removes repeated sleep gaps that reproduce pipe blockage while avoiding unbounded service of a continuous producer.

**Strongest objection.** **HYPOTHESIS** — Polling remains coupled to coordinator work. JSON parsing, coverage work, launches, and result classification can create service gaps regardless of per-pipe fairness. [file 20, §3] A successful single-child polling trial would not establish safety under concurrent noisy children or completed-result stalls.

**RECOMMENDATION** — Instrument longest inter-service gap and time spent in completed-result handling before claiming polling is enough. Service rate alone does not decide outcome; worst-case service latency, pipe fill state, writer scheduling, and in-EXE watchdog behavior also matter.

### F’s active-pass cap

**RECOMMENDATION** — Reject F’s unconditional “four active passes, then sleep/yield” rule as first design.

**HYPOTHESIS** — If writers continue producing after cap, forced sleep recreates recurring backpressure. A `4096`-byte quantum can unblock one writer once, but does not establish that all pipes remain below full capacity through imposed sleep. [file 20, §2, §6]

**RECOMMENDATION** — If CPU protection is needed, retain fairness budgets but make backoff conditional on a full fair round finding no bytes, or first measure a cap policy against continuous output. Do not present constants `4096`, `16384`, or four passes as validated thresholds. They are design parameters only.

**RECOMMENDATION** — Do not use unbounded drain-until-empty. A continuously replenished pipe can monopolize coordinator and starve other pipes, processes, completion detection, and result work.

## Critique of dedicated readers

**FACT** — Thread-per-pipe experiment is not production `Process`; ownership, synchronization, destruction, cancellation, and buffer-transfer behavior were not validated. [file 20, §6]

**Strongest objection.** **HYPOTHESIS** — Dedicated readers move existing EOF blocking into joins, then add thread lifetime hazards. Direct child exit does not prove pipe EOF: inherited write handles can keep pipe alive. Current final drain already blocks until every writer closes. [file 20, §4]

**RECOMMENDATION** — Do not accept “join after job-object close” as preserving current behavior without code proof. Job close timing, `Process` destruction, direct `wait(timeout)`, startup failure, explicit termination, and normal exit need ordered handle ownership review.

**RECOMMENDATION** — Reader design must distinguish: direct child exited; exit code captured; stdout EOF; stderr EOF; read error; capture complete. Do not convert missing EOF into success, partial JSON, or silently truncated capture.

**RECOMMENDATION** — Do not add EOF grace deadline, forced truncation, new kill timing, or new coordinator timeout to make joins bounded. Those are lifecycle-policy changes outside scope.

**EXTERNAL (unverified)** — Blocking `ReadFile` readers usually avoid polling CPU cost, but threads do not cost “nothing.” They consume handles, stacks, scheduling, synchronization, and shutdown complexity. B must measure idle CPU and inspect thread/handle cleanup paths before any claim about cost.

**FACT** — `Process` serves pipeline, query, normal coordinator, and unified coordinator callers. Unchanged API does not prove unchanged behavior: asynchronous capture changes timing, buffer visibility, destruction requirements, and repeated-read semantics. [file 20, §1, §3]

**RECOMMENDATION** — If readers become necessary, make them explicit opt-in for tested coordinator paths only, unless B proves all callers’ lifecycle expectations. Unified mode needs separate validation; it has its own loop. [file 20, §1, §5]

## Capture versus coordinator reporting

**FACT** — At `Process` level, exit code and final stdout/stderr capture exist before coordinator classification. At coordinator level, code 99 discards code and stderr from reported test result; it emits timeout text based on runner option. [file 20, §4, G-201, G-207]

**RECOMMENDATION** — Validate raw `Process` capture separately from coordinator-visible reports. “Code 99 stderr preserved” can be true in `Process` yet false in final coordinator output by existing policy. Do not call this a drain regression unless raw capture changed.

**FACT** — `std_msgpack.exe` delayed reading changed observed outcome, including missing outcome for crashed file under long delay. [file 20, §6]

**RECOMMENDATION** — Record raw child exit code, raw stdout/stderr bytes and hashes, then separately record coordinator classification, started/outcome counts, and discarded status/stderr behavior for code 99.

## Final output, inherited writers, cancellation order

**FACT** — Current completion records exit code, then drains pipes to EOF with blocking reads; EOF requires all write-end holders to close. [file 20, §4]

**RECOMMENDATION** — Preserve finite-writer behavior: record exit code independently, capture trailing bytes until EOF, only then publish complete capture for parse. Preserve per-stream ordering only; do not assert cross-stream order.

**RECOMMENDATION** — Minimum inherited-writer regression: parent exits after starting descendant that retains inherited output handle, writes deterministic trailing marker, then closes handle after finite delay. Assert marker captured and completion occurs. Separate controlled cleanup fixture required for writer that never closes; it must not become production timeout policy.

**RECOMMENDATION** — For readers, settle cancellation/join order before coding: stop or terminate child under existing path; close/cancel only handles whose ownership permits it; wait readers; seal buffers; then free buffers/handles. No detached reader threads.

## Minimum feasible regression and real-runner validation

**FACT** — Existing `Process` tests cover only one-line output and sit in unbuilt `tml_tests`. Existing small C++ targets can build through `scripts\build.bat --tests --target <name>`. [file 20, §8]

**RECOMMENDATION** — Minimum focused runnable regression: production `Process`, deterministic child fixture, both streams each beyond measured `4096`-byte capacity, distinct tail markers, normal and nonzero exit, exact per-stream expected bytes/hash, `wait(timeout)` prefix preservation, and finite inherited-writer tail. Add concurrent noisy-plus-quiet fixture if target wiring permits. This tests capture path, not coordinator scheduling.

**RECOMMENDATION** — Matched real-runner validation remains mandatory for scheduling claim: unchanged `std_intern.exe` through real coordinator before and after patch; separately `std_msgpack.exe` to detect outcome/capture classification shifts. Focused harness cannot replace this because it does not exercise coordinator sleeps and result-processing stalls.

**FACT** — Changing runner DLL changes compiler hash and causes cache deletion. Saved executable and metadata artifacts exist, but cache metadata is rewritten during trials. [file 20, §7]

**RECOMMENDATION** — Do not state that restoring saved files “permits” safe replay until B verifies cache schema and launch path. Safe replay requires: record executable hash before every launch; prove no compile occurred; prove launched path hash equals baseline; preserve only needed existing single files; adjust metadata only after B confirms exact fields. Any metadata substitution is experimental cache bypass, not normal behavior.

**RECOMMENDATION** — Recompiled executable byte equality is not fallback proof unless hashes match. Exact stdout/stderr hash equality also needs deterministic fixture or demonstrated stable reference. Do not assume warning output stability from one `59,820`-byte observation. [file 20, §6]

## Prediction versus acceptance

**HYPOTHESIS / prediction** — Bounded fair polling will remove reproduced `std_intern` code-99 endings in a matched unchanged-executable single-child replay batch.

**Falsifier** — Any reproduced code-99/time-limit-text result in repaired arm, with verified same executable hash and no recompilation, disproves this prediction for chosen polling design.

**RECOMMENDATION / provisional acceptance** — Final protocol and numeric thresholds follow B review. Minimum correctness gates: zero deterministic-fixture byte/hash mismatches; zero wrong raw exit codes; preserved controlled `wait(timeout)` outcome; no new failure to capture finite inherited-writer tail; baseline and repaired arms prove executable identity.

**RECOMMENDATION** — Choose readers next if polling passes deterministic capture but retains backpressure endings, shows long coordinator service gaps correlated with result work, or fails concurrent noisy-plus-quiet fairness. Reject readers if lifecycle review cannot establish safe cancellation/join and shared-caller behavior.

**Evidence changing position.** **RECOMMENDATION** — Choose polling if matched replay removes endings and concurrency trace shows bounded service gaps without capture/status regressions. Choose readers if polling’s residual gaps cause failures and reader prototype passes finite-EOF, termination, destruction, unified-mode, pipeline, and query smoke checks. Stop rather than broaden scope if inherited-handle completion requires new lifecycle policy.

## Code questions B must settle

1. Can `Process` expose internal drain progress without changing public caller semantics?
2. Exact `Process` handle ownership on normal exit, `wait(timeout)`, destruction, start failure, and job closure?
3. Are child write handles inherited only where intended; can descendant retain them after parent exit?
4. Can current cache metadata safely replay saved executable after DLL-hash invalidation, with no compile?
5. Which small target can instantiate production `Process` and self-host deterministic child modes?
6. What do pipeline, query, and unified callers assume about repeated reads, `is_done()`, `wait()`, moves, and destruction?
7. During real coordinator runs, what are longest pipe-service gaps and completed-result-processing pauses?
