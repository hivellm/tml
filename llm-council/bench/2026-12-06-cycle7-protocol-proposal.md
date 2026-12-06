# Cycle 7: matched protocol, unchanged against patched runner (proposal for request 065)

Recorded 2026-12-06 at 07:25 by voice B, before anything is written, built or run for it.
Labels as in `2026-12-06-cycle7-feasibility.md`. Every expected value carries a tag:
MEASURED (B1, request 061), CODE (predicted from the code read for request 065) or
CONTRACT (what the repair must do). Nothing here has been run.

## 1. Arms and identity

- U, unchanged: libraries x1 (`.sandbox/c5_bin_x1__plugins__tml_compiler.dll` `d1f3d0d2...`,
  `.sandbox/c5_bin_x1__plugins__tml_test.dll` `a103c478...`) with
  `TML_EXPERIMENT_POLL_ARM=w0`, so the pacing is W0's. MEASURED: x1 classes the six B1 roles
  exactly as b0 does (9 of 9 runs identical across O, old and W0).
- P, patched: libraries x2 from request R5 (x1's sources plus R1 to R3), same environment.
- Both arms: the same `tml.exe` (b0, `59f396b9...`), the same fixture binary after R4 (its
  new hash recorded in R5), the same copies, placeholders, flags and machine. Every run sets
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c7_trace_<arm>_<id>_<n>.txt`; the trace's `exit=` per
  launch is the status reference shared by both arms.
- Order in blocks: install, swap x1, every U run, swap x2, every P run, swap b0, restore.
  Two swaps. No interleaving: B1 found the classification deterministic (9 of 9).

## 2. Inputs

Roles. The six B1 roles keep their bytes (`.sandbox/c6_oracle.json`, kept as history):
`g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`, `silent_exit0`, `unresolved_exit3`,
copies named `compiler_runner_output_burst_c6_<role>.exe`. New roles (request R4) are
chosen by the marker `_c7_` in the copy's name; the suite-mode role comes from the
environment variable `TML_C7_ROLE` when the name has no marker (children inherit the
runner's environment). Lines as in B1, with CRLF: `ss` suite start, `ts` start of file 0,
`tp` pass of file 0, `tf` fail of file 0 with `exit_code` 1, `se` suite end.

| Role | Whole-file run (`--run-all`) | Alone (`--test-index=0`) |
|---|---|---|
| `started_silent0` | ss, ts; exit 0 | not used |
| `fail_exit1` | ss, ts, tf, se (failed 1); exit 1 | not used |
| `slow_ok_<k>` | waits 3 s, then ss, ts, tp, se; exit 0 | not used |
| `retry_silent0` | ss; exit 3 | nothing; exit 0 |
| `retry_unresolved3` | ss; exit 3 | ts; exit 3 |
| `partial_exit0` (environment) | ss (2 files), ts and tp of file 0 only; exit 0 | not used |

Any other role and mode: "C7-UNEXPECTED <role> <arguments>" on standard error, exit 97.

Placeholders (written by the driver, removed at restore) in
`compiler/tests/runner_output_burst/`: the six `c6_<role>.test.tml` of B1 and 14
`c7_<name>.test.tml` (`started_silent0`, `fail_exit1`, `slow_ok_1` to `slow_ok_8`,
`retry_silent0`, `retry_unresolved3`, `partial_a`, `partial_b`), each a valid test that
prints "C7-PLACEHOLDER-COMPILED" and is never built in the essential scenarios.

Copies of the fixture in `build/debug/cache/tests/`: six `..._c6_<role>.exe`, twelve
`compiler_runner_output_burst_c7_<role>.exe` (all new roles but `partial_exit0`), and
`compiler_runner_output_burst.exe` for the suite-mode scenario. A file of that last name
exists (written at 04:24 by a run of the real burst test): it is parked first and restored.

## 3. Scenarios and commands

From the project folder, with the absolute path of `build/debug/bin/tml.exe`:
`tml.exe test <filters> <mode flags> --no-color --output=json:.sandbox/c7_<arm>_<id>_<n>.json`,
console to `.sandbox/c7_<arm>_<id>_<n>.log`. A filter is
`--filter=runner_output_burst/<name>` (a substring of the path; several are joined by OR).
Every run removes its trial `tests.json` afterwards, except E7a (below).

Essential, three runs per arm:

- E1, the B1 set: filter `c6_`; `--no-suite --no-fail-fast`.
- E2, B1 without `unresolved_exit3`: filters `c6_g217_ok`, `c6_g217_exit3`, `c6_retry_ok`,
  `c6_retry_exit3`, `c6_silent_exit0`; `--no-suite --no-fail-fast`. Shows the exit status.
- E3, clean control alone: filter `c6_g217_ok`; `--no-suite --no-fail-fast`.
- E4, the sticky rule alone: filter `c6_retry_ok`; `--no-suite --no-fail-fast`.
- E5, the new one-file roles: filters `c7_started_silent0`, `c7_fail_exit1`,
  `c7_retry_silent0`, `c7_retry_unresolved3`; `--no-suite --no-fail-fast`.
- E6, partial results at a normal end (suite mode): `TML_C7_ROLE=partial_exit0`; filter
  `c7_partial`; `--no-fail-fast`, without `--no-suite` (one program for both files, named
  after the suite).
- E7, the stop and the cache, a pair per repetition. E7a: filters `c7_fail_exit1`,
  `c7_slow_ok`; `--no-suite`, fail-fast on (the default). Its trial `tests.json` is kept.
  E7b: filter `c7_slow_ok`; `--no-suite`. Then the trial `tests.json` is removed. Nine
  programs, at most min(8, hardware threads) at once (146-152): with 8, the failing
  program and seven slow ones start, the eighth waits; the failing one ends first.
- E8, JUnit, one run per arm of each: E1, E6 and E7a with `--output=junit:<path>.xml` in
  place of the JSON option.
- E9, legacy entries, no extra run: the `compiler_hash` stored by each arm's E7a
  `tests.json` must differ (with the code facts of the review, section 2, this settles
  whether old successes can survive the patched runner).

Optional: O1, a third run of E7 (what each arm serves after E7b); O2, cross-arm legacy
run (U's E7a `tests.json` kept, swap x2, run E7b: expect "Compiler/runtime changed -
invalidating all cached EXEs", the named copies deleted and the eight placeholders built;
the only scenario that compiles, copies reinstalled after); O3, a suite-mode retry of file
1 (needs a `--test-index=1` mode); O4, a launch failure through the runner (a copy that is
not a program); O5, all results then status 99.

## 4. Oracles

- History, not rewritten: `.sandbox/c6_oracle.json` and B1's measured results.
- New: `.sandbox/c7_oracle_bytes.json`, the bytes and status of each new role and mode,
  generated from the table of section 2 by `.sandbox/c7_make_oracle.py`; and
  `.sandbox/c7_oracle_outcomes.json`, per arm and scenario, the values below with their
  tags. "PF" = process failures; "missing" = missing result, counted under failed.

| Scenario | U, unchanged | P, patched (CONTRACT) |
|---|---|---|
| E1 | 5 passed, `unresolved_exit3` crashed; Tests 6, Passed 5, Crashed 1; exit 1 (MEASURED) | passed: `g217_ok`, `g217_exit3`, `retry_ok`, `retry_exit3`; `silent_exit0` missing; `unresolved_exit3` crashed with B1's error; PF 5 (1 + 1 + 2 + 1); exit 1 |
| E2 | 5 passed; exit 0 (CODE, from B1's per-role results) | Passed 4, Failed 1, PF 4; exit 1 |
| E3 | passed; exit 0 (CODE; the pass itself MEASURED) | passed; PF 0; exit 0 |
| E4 | passed; exit 0 (CODE) | passed; PF 1; suite not succeeded; exit 1 |
| E5 | `started_silent0` passed, `retry_silent0` passed, `fail_exit1` failed with `exit_code` 1, `retry_unresolved3` crashed with report `exit_code` 3; Tests 4, Passed 2; exit 1 (CODE) | `started_silent0`, `retry_silent0` missing; `fail_exit1` failed, its status-1 attempt not abnormal; `retry_unresolved3` crashed, `exit_code` 0, two attempts at status 3; Passed 0, Failed 3, Crashed 1, PF 3; exit 1 |
| E6 | Tests 2, Passed 1, Skipped 1; exit 0; entry not `all_passed` (CODE, G-198) | file b missing; Failed 1; exit 1; entry not `all_passed` |
| E7a | `fail_exit1` failed; eight slow suites with no files (`test_count` 0); entries `all_passed` true with `test_count` 0; exit 1 (CODE, G-222) | eight not run: killed attempts with status null, one never launched (7 and 1 with 8 threads); `test_count` 1 each; entries false; exit 1 |
| E7b | eight "is cached (passed, skipping)", nothing runs; exit 0 (CODE) | eight "exe reusable", run, passed; exit 0; entries true, `test_count` 1 |
| E8 | E1: the crash written as "Test assertion failed" while `errors="1"`; E6: file b as a passing case (G-224); E7a: no cases for the eight (CODE) | every count equals the elements written; no file that did not pass appears as passing; one `[process]` case per abnormal attempt; not run as `<skipped/>` |
| E9 | the two hashes differ (CODE) | same |

## 5. Procedure: driver `.sandbox/c7_runner_stage.py` (from B1's)

Actions: `selfcheck`, `install`, `status`, `swap x1|x2|b0`, `run <arm> <id> <n> auth=<request>`,
`restore`.

- `selfcheck`: record the fixture's hash; run each role directly in each of its modes (no
  runner) and compare bytes and status with the oracles; the six B1 roles must also equal
  `c6_oracle.json`.
- `install`: write a manifest (`tml.exe`, every plugin, the kept libraries b0, x1 and x2,
  the fixture, `tests.json`, `compiler_runner_output_burst.exe` and `.lib`,
  `plugins/tml_compiler.dll.bhash` with a kept copy, the cache folder by name, size and
  hash, the git status hash); park `tests.json` as `.sandbox/c7_tests_cache_original.json`
  and the suite program as `.sandbox/c7_parked_compiler_runner_output_burst.exe`; write the
  20 placeholders and 19 copies.
- `run`: refuses when a real `tests.json` is in place (E7b requires the trial file its E7a
  wrote, checked by hash) or when the installed libraries are not the arm's; sets the
  environment; runs; checks the routes; extracts the metrics; removes the trial
  `tests.json` unless the scenario keeps it.
- `restore`: remove copies and placeholders; put both parked files back; swap b0; compare
  with the manifest; put the kept `.bhash` back if its content changed (B1 saw only its
  time change).

## 6. Metrics, per run

- File: passed, disposition (P), error class, report `exit_code`, duration.
- Launch: test index, `exit=`, requeued (trace, both arms); attempts with end, status and
  abnormal (P's JSON).
- Suite: `test_count` (P's JSON; U from the console and the cache), counters, succeeded.
- Command: exit status; console lines Tests, Passed, Failed, Crashed, Skipped, Process
  failures, ABORTED; the FAIL lines.
- Cache (E6, E7): per entry `all_passed`, `test_count`, `passed_count`, `failed_count`,
  `compiler_hash`, program present.
- JUnit (E8): counts per suite and root against elements; the child of each case.
- Routes: "exe found on disk", "exe reusable" or "is cached (passed, skipping)" as
  expected; no build line; no placeholder or UNEXPECTED text.

## 7. Acceptance, revision, rejection

A run is valid when its routes are as expected and `tml.exe`, the arm's libraries, the
copies and the fixture are unchanged; the U arm must reproduce B1's measured
classification in 3 of 3 E1 runs.

- Accept the repair when P equals the outcome oracle in 3 of 3 runs of E1 to E7 and in E8
  and E9 (dispositions; attempt statuses equal to the trace's `exit=`; counts; exit
  status; cache entries; JSON fields; JUnit counts); U shows each predicted defect (G-217,
  both forms of G-220, G-198, G-222, G-224) in 3 of 3, else that scenario does not
  discriminate and is revised; `tml_process_tests` passes 3 of 3 (finalizer, execution
  and drain tests); the B1 roles are byte-identical.
- Revise when a difference traces to the harness (oracle, driver, role, filter): fix it and
  rerun that scenario three times in both arms. One revision round; then the judge.
- Reject, back to design, on any of: a false pass in P; an unknown status written as 0; a
  selected file missing from a report; a success entry saved for a suite with a not-run,
  missing or abnormal record; a counter not derivable from dispositions; a JUnit count
  unequal to its elements; any difference between the arms on E3 beyond the new fields.

## 8. Stop rules: stop, restore, report

- A hash change of `tml.exe`, of the installed libraries against the arm's, of a copy or
  of the fixture.
- A build line, "need recompilation" above 0, placeholder text or UNEXPECTED text (O2
  excepted).
- A real `tests.json` present when a run starts; `tests.json` or the parked program not
  restored byte-identical.
- A run longer than 60 s; any other process with `tml_compiler.dll` loaded (module list,
  as in B1).
- U differing from B1 on E1: stop before any P run.

## 9. Cost

Self-check and install about 5 minutes; 27 runs per arm of 2 to 6 s (B1: 2.2 to 2.9 s;
E7b waits for the slow roles, about 4 s); two swaps; restore about 2 minutes. About 20 to
30 minutes in all. O2 adds a build of eight placeholders.

## 10. What it cannot show

Real test programs (the fixture stands for them); `--unified`; coverage runs (same code
path, not run); several noisy programs at once (Cycle 6, stage C); external JUnit
readers; the MCP tool's view (request R7).

## 11. Assumptions of B1's harness that change

- Names: `_c7_` besides `_c6_`, and one suite-mode copy named after its suite, its role
  taken from the environment.
- B1 removed every trial `tests.json`; E7 keeps E7a's for E7b of the same arm and
  repetition.
- B1 expected exit 1 in every run (one crash); here the exit status is measured.
- Arms O, old and W0 become U and P, both under W0; O is dropped (B1: W0 changes no class).
- The trace's class token is computed from counter changes; in P the counters come from
  the tally, so the token compares files only; process failures are read from P's JSON;
  the trace's `exit=` remains the shared status reference.
- The fixture binary changes (new roles, new tests): new hash, the B1 roles checked
  byte-identical before any run.
