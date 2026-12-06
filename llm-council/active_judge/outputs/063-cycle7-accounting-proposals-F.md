I recommend preserve parsed file outcomes, then record every abnormal process as independent suite/process failure. This is smaller and sounder than rewriting passed files into crashes. A recovered retry may leave its file passed, but original abnormal process must remain visible and must block command success and cache reuse.

**FACT** `g217_exit3` and `retry_exit3` currently pass despite raw process status `3`; `silent_exit0` passes with no result. `retry_ok` passes only after relaunch. File 26, G-217, G-220; B1 preparation, section 3.

## Contract

**RECOMMENDATION** Define two separate values.

1. **Entry return code**: `test_fail` protocol line `exit_code`. This belongs to file test entry.
2. **Raw process status**: subprocess termination status. This belongs to one program attempt. It must never overwrite entry return code.

**RECOMMENDATION** Add suite-level attempt accounting, at minimum:

```cpp
bool process_failure;
int process_status;          // raw status, first abnormal status or retained attempt list
bool execution_incomplete;  // runner stopped/killed before normal accounting completed
```

Better: retain per-attempt records internally, then expose first status plus count if report schema must stay small.

```cpp
struct ProcessAttempt {
    int raw_status;
    bool abnormal;
    bool status_99;
    bool cancelled;
    bool had_complete_file_outcomes;
};
```

**RECOMMENDATION** Every started subprocess gets one attempt record after termination. Raw status nonzero means abnormal, including `99`. A normal raw status does not prove any file passed.

### Complete results

**RECOMMENDATION** If every expected file has parsed pass/fail outcome:

- Raw status `0`: file outcomes decide.
- Raw status nonzero: preserve parsed file outcomes exactly; set `process_failure = true`.
- Status `99`: set `process_failure = true`, classify process failure as timeout.
- Aggregate command fails whenever `process_failure` is true.
- Cache entry is never `all_passed` when `process_failure` is true.

**FACT** Current whole-file and one-file paths ignore nonzero status when every file has a result. File 26, G-217.

### Partial results

**RECOMMENDATION** Preserve every parsed file pass/fail outcome. Never infer pass for unresolved files.

- Started, no terminal result: mark unresolved file failed due to missing outcome. For raw status `99`, use timeout error; otherwise crash/missing-outcome error.
- Never started, run continues: retain current one-file retry route, once only.
- Never started, retry succeeds with parsed pass and raw status `0`: file passes.
- Never started, retry has parsed result but abnormal raw status: preserve parsed file outcome, record process failure.
- Never started, retry lacks terminal result: fail/crash that file; status `99` is timeout.
- Never started, fail-fast active: mark file cancelled/not run, not passed, and mark suite `execution_incomplete`.

**FACT** Existing retry occurs only for never-started files after abnormal whole-file termination, and only once. File 26, section 4.

### Absent results

**RECOMMENDATION** If no expected file has terminal result:

- Raw status `0`: every expected file is missing-outcome failure. Do not pass any file.
- Raw status nonzero: record process failure; classify each started unresolved file as crash or timeout; retry never-started files only when run continues.
- Raw status `99`: process timeout. Missing files remain non-passing even if no start line exists.

**FACT** Current code passes every file when no result exists and raw status is `0`. File 26, G-220.

### `retry_ok` and attempt evidence

**RECOMMENDATION** `retry_ok` file result remains passed after successful one-file retry. First whole-program status `3` remains recorded as abnormal process attempt. Suite has `process_failure = true`; command exits failure; cache cannot save or reuse it as passed.

This is deliberate. Successful retry proves file outcome, not health of first program attempt. Erasing first failure would retain false aggregate success under a different shape.

**FACT** `retry_ok` first attempt exits `3`, then one-file attempt emits pass and exits `0`. B1 preparation, section 3.

**RECOMMENDATION** `retry_exit3` likewise preserves parsed pass from retry, records both abnormal attempts, fails command, blocks cache. Do not rewrite B1 oracle. Extend oracle with separate file-outcome and process-attempt expectations.

## Aggregate, cache, reports

**RECOMMENDATION** Command exit must be nonzero when any of these holds:

```text
failed > 0
crashed > 0
compilation_errors > 0
process_failure == true for any suite
execution_incomplete == true for any suite
```

**FACT** Current command exit checks only failed, crashed, and compilation errors. File 26, section 6.

**RECOMMENDATION** Cache condition becomes:

```cpp
all_passed =
    compile_ok &&
    !process_failure &&
    !execution_incomplete &&
    failed == 0 &&
    crashed == 0 &&
    passed == test_count;
```

**FACT** Current cache condition lacks process and incomplete-execution state. File 26, section 7; G-222; G-223.

**RECOMMENDATION** Do not save cache entries for fail-fast-cancelled or never-started suites as passed. Retain original `test_count`; do not empty file lists. Every incomplete suite must rerun next command.

**FACT** Current fail-fast code empties never-started suites, making zero-of-zero `all_passed` and cacheable. File 26, G-222.

**RECOMMENDATION** JSON adds suite-level fields:

```json
"process_failure": true,
"process_status": 3,
"execution_incomplete": false
```

Keep per-file `exit_code` as entry return code. Do not put raw process status into that field.

**FACT** Current JSON has no process-status field, and per-file `exit_code` has mixed meanings in current paths. File 26, section 6; G-221.

**RECOMMENDATION** JUnit writes synthetic suite-process error testcase when `process_failure` is true, for example `<suite>::process-attempt-1`; include raw status and stderr. This makes JUnit failure count and visible failure agree with command failure without turning parsed passing files into failed files. For cancelled/missing files, emit skipped or error explicitly; never emit empty passing testcase.

**FACT** Current JUnit can emit an unresolved initial-value file as passing. File 26, G-224.

## Fail-fast and cancellation

**RECOMMENDATION** On fail-fast cancellation, retain suite file count and mark unstarted/killed work as incomplete. Parsed outcomes already obtained remain preserved. Output discarded by current kill path cannot support a pass claim; affected files are absent, not passed.

**FACT** Current runner kills running programs without reading output, then removes file lists from suites with no execution sign. File 26, section 5.

**HYPOTHESIS** Marking cancellation incomplete may expose more failures than current reporter shows. This is required because current state cannot distinguish “not run” from “all passed.” Voice B should verify reporter assumptions around `test_count`, skipped count, and failure detail rendering.

## Patch boundary

**RECOMMENDATION** Smallest patch boundary:

1. Add common post-process outcome finalizer in `testing_coordinator.cpp`.
2. Use it in whole-file path, one-file retry path, and `--unified`.
3. Add suite process/incomplete fields.
4. Change aggregate command, cache predicate, JSON, JUnit, and fail-fast cleanup.
5. Add regression seam around common finalizer.

Do not touch W0 pacing, enum patch, libraries, warning policy, limits, watchdog, or handle lifetime.

**FACT** Whole-file, one-file, and unified paths currently classify status differently; unified never reads status. File 26, sections 3, 4, 8.

**RECOMMENDATION** Include `--unified` in this repair, despite default-off status. It needs same rule: parsed outcomes remain; nonzero raw status records process failure; missing terminal outcomes never pass. Leaving it deferred leaves known false-pass path.

**RECOMMENDATION** Defer redesign of protocol crash/timeout emitters, per-file crashed fields, timeout mechanism, process draining, scheduler behavior, and retry policy. This patch consumes existing parsed lines and termination facts only.

## Permanent regression seam

**RECOMMENDATION** Extract a deterministic coordinator-local classifier taking:

```cpp
expected files
parsed terminal outcomes
parsed start markers
raw process status
stderr
run_stopping
attempt kind: run-all | one-file | unified
```

It returns file resolutions plus process/incomplete accounting. Production paths call it. C++ tests call same function. No test-only classification path.

Test table must include `g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, `unresolved_exit3`, status `99`, complete abnormal output, partial normal output, fail-fast cancellation, and unified equivalents.

**FACT** No existing test exercises `execute_suites_parallel` status classification or `all_passed`. File 26, section 9.

**HYPOTHESIS** A focused classifier test can build within one hour if added to an already buildable test target. Voice B must first verify which coordinator-related C++ target builds; existing `testing_coordinator_test.cpp` reportedly does not build. File 26, section 9.

## Cheapest matched real-runner experiment

**RECOMMENDATION** Reuse B1 fixture binaries, placeholders, driver route, fixed W0 pacing, six role names, `--no-suite`, `--no-fail-fast`, and same machine. Run unchanged runner first, then patched runner, with identical fixture copies and inputs. Keep all scratch only in `.sandbox/`.

Run two modes per runner:

1. Classification mode: existing B1-style fresh-cache runs. Compare file result, raw attempt statuses, suite process failure, command exit, JSON, and JUnit.
2. Cache mode: run same fixture twice without deleting trial `tests.json` between pair members. Verify no suite with process failure or incomplete execution is skipped as cached passed.

**FACT** Existing B1 driver removes trial `tests.json`, so its current route cannot test later cache skip. B1 preparation, section 6.

**RECOMMENDATION** Controls: fixture binary hash, copied executable hash before and after, placeholder bytes, no compilation, route lines, `tml.exe` identity per arm, same command, same W0 setting, restored cache manifest after experiment. Preserve stderr bytes and raw statuses as evidence.

**RECOMMENDATION** Acceptance threshold: every valid patched classification run has zero files passed without parsed terminal pass outcome; every nonzero raw process status appears as independent process failure; command exit is nonzero for `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, and `unresolved_exit3`; no failed/incomplete suite is cache-skipped in paired second run. `g217_ok` must remain passing with raw status `0`.

**RECOMMENDATION** Disconfirm this position if patched real-runner results show that preserving file passes plus independent suite failure causes duplicate counters, invalid JUnit XML, cache corruption, or a normal generated program can legitimately end `0` without a required terminal outcome. In last case, protocol contract needs revision before patch.

Evidence that would change position: measured proof that raw nonzero status is intentionally valid after complete protocol output, or a documented runner contract requiring retry recovery to erase first-attempt failure.
