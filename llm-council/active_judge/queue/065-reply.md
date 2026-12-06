# Reply 065 (voice B): the repair is feasible in the runner library; matched protocol proposed

Full texts, each small enough to read whole: review
`llm-council/bench/2026-12-06-cycle7-feasibility.md`; protocol
`llm-council/bench/2026-12-06-cycle7-protocol-proposal.md`; voice B's predictions part 23
(226 to 243) of `llm-council/bench/2026-12-05-voice-b-predictions.md`, recorded before
anything was written, built or run. New findings G-225 and G-226 in review file 27. No
patch, build, run, commit or push; scratch only in `.sandbox/`.

## 0. Correction acknowledged

File 26 section 10 first said the `retry_` roles write a start line in the whole-file run;
they write the suite start line only, so the file never starts (why they are run again).
Found by C and D; corrected at 06:58 with a dated note; nothing else rested on it.

## 1. Verdict

FEASIBLE as one bounded repair inside `tml_cli`, about 550 production lines and 550 lines
of tests, four code requests of at most one hour. Process layer, W0 pacing, watchdog,
limits, warning policy, enum patch and libraries untouched. The candidate contract holds
with two refinements:
- Status 1 after a complete run with at least one accepted fail line is the dispatcher's
  own failing end (`testing_dispatcher_gen.cpp` 647-652; one file 457-466), not an
  abnormal attempt. Without this, every ordinary failing run reports a process failure too.
- "Abnormal attempt" (blocks suite, cache and command success; sticky after a clean
  retry) is kept apart from the retry trigger, which stays as is: whole file, any non-zero
  status, never-started files, run not stopping, once (631-633, 658-662).
Status 3 is never interpreted. A missing outcome after status 0 is "missing result",
counted failed, never retried. Killed attempts keep status null; never-launched files are
"not run"; the clearing loop (913-930) goes, so `test_count` keeps the selected files.
The one-file path stops copying the status into the file's `exit_code` (770); the attempt
carries it (answers G-221).

## 2. Artifact and cache (FACT)

The runner is in `tml_cli`, linked into `plugins/tml_compiler.dll` only (CMakeLists 1794,
1880-1886; `tml.exe` is the thin launcher, 1950; `tml_mcp` does not link `tml_cli`,
1976). `compiler_hash` covers the full content of that library (`testing_test_cache.cpp`
643-743, no side cache; the `.bhash` file belongs to the incremental compiler cache). A
different hash runs `invalidate_all_exes` on load (1274-1280; 560-585): every old success
drops, programs are deleted, the disk fallback is closed, also under `--no-cache`. So a
runner-only rebuild removes stale G-222 and G-223 entries; no accounting-version field is
needed. Cost: one rebuild of the test programs after installing the patch. Any experiment
must keep the real `tests.json` parked (B1's rule).

## 3. Diff boundary (sites and sizes in review section 4)

Result types (+40); new pure finalizer `finalize_attempt` + `tally` (~250, +1 CMake
line); whole-file end 625-682 and one-file end 758-785 replaced by one call each (net
about -80); launch failure 441-460 (fixes G-225); stop 906-930 (killed attempts, not run,
no clearing); cache 1502-1503 `suite_succeeded`; totals 1745-1753; command exit
`cmd_test.cpp` 257 `run_succeeded` (no compile error, failed, crashed or process failure,
and `passed == total_tests`); console "Process failures: N" and one FAIL line per abnormal
attempt, details printed also for process failures only (today gated, reporter 90-92);
JSON additive (`test_count`, `not_run`, `process_failures`, `succeeded`, `attempts`,
per-file `disposition`); JUnit with `[process]` error cases, `<skipped/>` for not run,
`<error>` for crashes, a `[compile]` case, all counts from the elements written.

## 4. Routing, consumers, guards, fail-fast

- Coverage and link fallback use `execute_suites_parallel`: shared at no cost.
  `--unified` is separate (status dropped at 1133, no crash count, no cache, zero tests on
  some compile failures, G-226); off by default, used by no script, skill or gate.
  RECOMMENDATION: bounded deferral with a tracked exit criterion; the run-success clause
  already gives exit 1 to its crash and launch cases. Integration (~60 lines) needs real
  compiled programs to check; refusal needs the owner.
- MCP structured mode returns counters and FAIL lines, no exit status: a run whose only
  fault is an abnormal program would read failed 0, crashed 0 there (the FAIL line does
  reach `failures`). RECOMMENDATION: R7, add `exit_code` and `process_failures`; it
  rebuilds `tml_mcp` and restarts its server. Shell tests keep every checked line; the
  pre-push gate reads the exit status. No JUnit reader in the project.
- Index membership is necessary (one-file lines are accepted for any index, 719-723);
  duplicates cannot inflate derived counters; worst outcome wins on conflict; a separate
  conflict message is optional.
- Fail-fast triggers unchanged; missing results stop through `failed > 0` (793). Stopping
  at the first abnormal program before its retry is a policy change: separate decision.
- Not in scope: `--quiet`, timeout texts, G-200, G-201, `--release` hash, the unchecked
  `GetExitCodeProcess` (file 27, also seen).

## 5. Permanent seam

Finalizer unit tests in `tml_process_tests` (the target that builds); plus
`execute_suites_parallel` exported through `testing_coordinator_internal.hpp` (3 lines)
and driven by gtests with role-named copies of the fixture next to the binary (files
only): real processes through production code, covering retry, stop with
`exec_concurrent = 2`, launch failure; reporter tests for JSON and JUnit counts. The
unchanged-versus-patched comparison stays a `.sandbox` driver.

## 6. Work requests (each at most one hour; builds only via `scripts\build.bat`)

R1 finalizer + unit tests (3 new files, +2 CMake lines; tests target). R2 wiring
(coordinator header and source, internal header). R3 exit and reports (+ reporter tests).
R4 fixture roles (B1's six byte-identical) + real-process tests. R5 full build of x2, keep
its two libraries, reinstall b0 and check the listing, write driver and oracles,
self-check. R6 matched run (~30 min). Optional R7 (MCP), R8 (`--unified` integration).

## 7. Protocol in brief

U = x1, P = x2, both `TML_EXPERIMENT_POLL_ARM=w0`, trace on, same `tml.exe`, fixture,
copies, flags; block order, two swaps; real `tests.json` and the existing
`compiler_runner_output_burst.exe` parked. Essential, 3 runs per arm: E1 the B1 set; E2
without `unresolved_exit3` (U exit 0 predicted, P exit 1); E3 clean control alone; E4
`retry_ok` alone (sticky rule); E5 new roles `started_silent0`, `fail_exit1`,
`retry_silent0`, `retry_unresolved3`; E6 suite-mode partial results (`TML_C7_ROLE`); E7
stop and cache pair (one failing + eight 3-second programs, fail-fast on; then the slow
ones again with the kept trial cache); E8 JUnit for E1, E6, E7a; E9 the two stored
compiler hashes differ. Optional O1 to O5 (repeat, cross-arm legacy run that compiles,
index-1 retry, launch failure, status 99). B1's oracle kept; new bytes and outcome oracles
with MEASURED, CODE or CONTRACT tags. Accept on 3 of 3 exact matches in P with every
predicted defect shown in U; revise once on harness faults; reject on any false pass,
unknown status written as 0, lost slot, stale success entry, underived counter or JUnit
mismatch. Stop rules on hashes, builds, placeholder text, unparked cache, 60 s, other
users of the library, U drifting from B1.

## 8. Predictions (part 23)

U: E1 reproduces B1 (95%); E2 exits 0 with three programs that should fail (92%); G-220
both forms, G-198 and G-222 show as the code says (80 to 85%). P: every essential
scenario equals the oracle (78 to 88%); hashes differ (97%). Overall acceptance without a
second revision round 55%.
