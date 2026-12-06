**Position.** The smallest sound repair is the judge's second option plus one addition: keep parsed file outcomes as evidence, but read the process status unconditionally, record an abnormal exit as an independent suite-level failure that blocks command success and the cache, and turn "no result line after exit 0" into a failure, never a pass or a hole. I reject invalidating already-reported passes (option one): it rewrites real evidence, and the B1 oracle shows the pass lines were genuinely emitted (file 26 §10). `--unified` is explicitly deferred.

**FACT basis.** Status is read only when a started file lacks a result (G-217); silence plus exit 0 passes every file (G-220); a resultless file after exit 0 is counted nowhere and `tml test` can exit 0 (G-198); branch A reports `exit_code` 0 and loses the raw status (G-221); fail-fast cancellation caches never-started suites as passed (G-222); false passes are cached and skipped later (G-223); JUnit writes a counted-nowhere file as passing (G-224).

## Proposed contract

Terminology: **entry return code** is the value a file's generated entry returns, carried by the fail line (file 26 §2); **raw process status** is what `wait()` returns. The report must carry both; today they are conflated (G-221).

1. Raw process status is read for every started program, in both the whole-file and one-file paths. Per suite, store `process_exit` (raw status, absent only if the process never launched) and `abnormal_exit = (status != 0)`, including 99.
2. Complete results (every file reported), exit 0: unchanged.
3. Complete results, abnormal exit: file outcomes stand. The suite gets `abnormal_exit`; the run's command exit becomes 1; the suite is never `all_passed`.
4. Partial results, exit 0: reported files keep outcomes; every file without a result — started or never started — becomes **failed**, error `[X005] NO RESULT: process exited 0 without reporting`. This kills G-220 and G-198. The counted-nowhere category disappears.
5. Partial results, abnormal exit: reported files keep outcomes; started-without-result files go through today's branch A unchanged (99 → failed `[X002] TIMEOUT`, else crashed `[X003]`); never-started files get the existing single retry; `abnormal_exit` is recorded regardless of retry outcomes.
6. Absent results (no lines), exit 0: rule 4 fails every file. Absent results, abnormal: today's branch A.
7. Retry: a retried file's own line decides the file (`--test-index` run, exit 0 + pass line → passed). The original process's abnormal status remains on the suite and still blocks command success and cache. Rule: a retry can clear a *file's* missing outcome; it can never clear a *process* failure.
8. Fail-fast cancellation: suites that never executed get no cache entry. Minimal form: `update_cache_entries` skips suites with no execution sign (no duration, no file outcome) when the run stopped. Fixes G-222.
9. Cache: `all_passed` gains `&& !abnormal_exit`. Since resultless files now count as failed, `passed == test_count` alone can no longer certify a G-220/G-198 suite. Fixes G-223 for these classes.
10. JSON: add per-suite `process_exit` and `abnormal_exit`. Per-file `exit_code` keeps its current meaning (entry return code) and gains nothing; the raw status lives at suite level except in the one-file path where it already does (file 26 §4). JUnit: resultless files now carry failure text, so they emit failure elements — G-224 is fixed transitively. No JUnit schema change.
11. Command exit: 1 if `failed || crashed || compilation_errors || any abnormal_exit`, else 0. Distinct from any raw process status; the runner never propagates a child status.

## retry_ok

**RECOMMENDATION.** The B1 oracle records the *current* code passing `retry_ok`; it is a description, not a verdict to preserve. Under the patch: the file stays passed (the retry's pass line is real evidence), the suite records the original status 3 as `abnormal_exit`, command exit is 1, nothing is cached. Both attempts stay visible: attempt one in the suite's `process_exit`, attempt two in the file outcome. This matches the constraint that a pass after a caught corruption clears nothing: the corruption analogue here is the status-3 death of the first process, and the retry's pass does not erase it. **HYPOTHESIS:** this is the behavior the judge's "missing outcome never pass" intends for the aggregate even when a single file recovers.

## Patch boundary

In scope: the classification block (coordinator 547–682) and one-file path (700–785); the suite struct (header 82–123, two fields); the cache formula (1502–1503) and the cancellation skip in `update_cache_entries`; the exit computation (`cmd_test.cpp` 257); JSON and console reporters (the "Skipped" line loses its counted-nowhere population). **HYPOTHESIS:** under 300 lines including tests; one incremental build via `scripts\build.bat`.

Explicitly deferred: `--unified` (reads no status at all, file 26 §8; fixing it needs the program to report its own end state — a protocol change, not outcome accounting); coverage runs; the dead `timed_out` arm and unused per-program limit (G-200); the unchecked retry line index (file 26 §4); the flag hash omitting the optimization level (§7 "also seen"); the enum patch, W0 pacing, watchdog, handle lifetime.

## Regression seam

**RECOMMENDATION.** Extract classification into a pure function — `classify(file_states, reported_lines, raw_status) -> verdicts + suite_flags` — with no process or cache dependencies, and add permanent unit tests to a target that builds (per file 26 §9, `testing_coordinator_test.cpp` is in the non-building C++ program, G-100; `tml_process_tests` builds). Cover: the six B1 roles' input shapes, exit 0 with partial results, 99, and the cancellation-cache interaction as a formula-level test of `all_passed`.

## Experiment

Matched arms on one machine: unchanged runner (recorded b0 libraries) versus patched runner, same six fixture copies, same placeholders, same command shape as B1 (`--no-suite --no-fail-fast --no-color --output json:...`), trial `tests.json` removed between runs as the existing driver does, five runs per arm alternating to cancel drift, plus a fail-fast arm for G-222.

Metrics: per-role classification and error text; suite `process_exit`/`abnormal_exit`; command exit; `all_passed` written; relaunch count per retry role; wall time.

Predictions (to lock after B confirms feasibility):
1. Full six-role run: exit 1 in both arms (the real crash persists); patched arm shows `g217_exit3` file passed with `abnormal_exit`, `silent_exit0` failed `[X005]`, `retry_ok` file passed with `abnormal_exit`, `g217_ok` and `unresolved_exit3` byte-identical to the unchanged arm.
2. Five-role subset excluding `unresolved_exit3`: unchanged arm exits 0, patched arm exits 1. This is the decisive pair.
3. Retry relaunch counts identical across arms (exactly one per retry role, as B1 measured).
4. After a patched fail-fast run stopped at a failure, zero never-started suites in `tests.json`; unchanged arm writes them (G-222).
5. Median wall time within 10% across arms.

Disconfirming evidence: any classification change for `g217_ok` or `unresolved_exit3`; any relaunch-count change; patched arm failing to exit 1 in prediction 2; cache written for an abnormal suite. Risks: branch A is shared with genuine crash handling, so a bad edit misclassifies real crashes (control: `unresolved_exit3` invariance); cache entries gain a dependency, and a stale `tests.json` from the old arm must be excluded (control: the driver's hash-of-record checks); build time may exceed the hour — if so, split patch-and-build from the experiment into two tasks.

**What would change my position.** Measurement that real suites commonly exit nonzero after complete pass lines would force `abnormal_exit` to be warning-only; evidence that `--unified` is used in practice would promote it from deferred to in-scope.
