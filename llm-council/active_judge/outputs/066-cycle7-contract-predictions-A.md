**Position.** The protocol is executable as written except for one oracle defect in E7a: the "7 killed, 1 never launched" split is scheduling-dependent and must be parameterized before execution, with an exact replacement given below. I accept B's status-1 exception, the unchanged retry and fail-fast triggers, bounded deferral of `--unified`, MCP fields as follow-up, and quiet-report exclusion. Everything else in the contract is sound and the smallest viable boundary is B's section 4, not wider.

**1. Blocking error: E7a oracle.**

FACT (protocol, section 4): E7a P oracle fixes "7 and 1 with 8 threads". The concurrency cap is min(8, hardware threads) (feasibility, section 3, E7). The split of eight slow suites into killed versus never-launched depends on launch queue order and thread count: if the failing program is queued behind the slow ones, one slow suite finishes at 3 s, the failing program then starts and fails, and the split becomes 7 killed, 0 never-launched; with fewer than 9 hardware threads the numbers shift again. B1's 9-of-9 determinism (FACT, protocol section 1) was measured on the six-role set, not on this nine-program burst.

Exact oracle correction, to be written into `.sandbox/c7_oracle_outcomes.json` before any run: E7a P oracle becomes "eight slow suites, each disposition not-run, each with either one attempt with end `killed` and status null or no attempt; total not-run equals 8; every entry `all_passed` false; `test_count` 1 per suite; exit 1". Validity addition: the trace must account for every slow suite as launched-and-killed or never launched, and `killed + never_launched = 8`. Discrimination clause: if zero killed attempts appear in 3 of 3 valid runs, the killed-path is unexercised and the scenario goes to one revision round per the acceptance rule, exactly as a non-discriminating defect scenario would. This is an oracle and validity change only; no code, no threshold relaxation.

**2. Assessment of B's status-1 exception and unchanged triggers.**

RECOMMENDATION: adopt the exception as specified (status 1 plus at least one accepted fail line plus every required file having an outcome is not abnormal). Without it every ordinary failing run reports twice (FACT, feasibility section 3, citing `testing_dispatcher_gen.cpp` 647-652, 457-466). Residual risk, HYPOTHESIS: a program that prints a fail line, completes all outcomes, then crashes with status exactly 1 is indistinguishable from the dispatcher's normal failing end; the collision is unmeasurable from outside and acceptable, since only the dispatcher generates these programs.

The unchanged retry trigger (whole-file only, any non-zero status, never-started files, at most once) is correct for this repair: it is crash-isolation semantics, and stickiness moves the consequence to the success predicates without touching it. Fail-fast unchanged is correct: missing results flow through `failed`, so the existing stop at line 793 covers them with no new code (FACT, feasibility section 8). The "stop at first abnormal program" latch stays out of this repair; changing it alters when crash-isolation retry runs under default flags and is a separate decision.

**3. Predictions, U and P, E1–E9.**

Desired contract equals B's oracle table. Forecast of what will actually be measured, with agreement probabilities (my estimates, tagged HYPOTHESIS):

- E1: U reproduces B1 (5 passed, `unresolved_exit3` crashed, exit 1). P: four passed, `silent_exit0` missing-counted-failed, `unresolved_exit3` crashed with B1's error, PF 5 (1+1+2+1), exit 1. Agreement 0.90.
- E2: U five passed, exit 0 (the false-pass defect). P: Passed 4, Failed 1 (`silent_exit0` missing), PF 4, exit 1. Agreement 0.90.
- E3: both arms pass, P differs only by new fields; PF 0, exit 0. Agreement 0.95.
- E4 (sticky): U passes, exit 0. P: file passes, PF 1, suite not succeeded, command exit 1. Agreement 0.90. This is the load-bearing sticky test and the finalizer logic is simple here.
- E5: U as oracled (two false passes, one failed with `exit_code` 1, one crashed with report `exit_code` 3). P: `started_silent0` and `retry_silent0` missing; `fail_exit1` failed with its status-1 attempt not abnormal (the exception's positive case); `retry_unresolved3` crashed, file `exit_code` 0, two status-3 attempts; PF 3; exit 1. Agreement 0.85.
- E6: U exit 0 with file b skipped, entry not `all_passed` (G-198). P: file b missing, Failed 1, exit 1. Agreement 0.85; the suite-mode role via `TML_C7_ROLE` environment inheritance is a new harness mechanism and the most likely harness-class fault.
- E7a: with the literal oracle, agreement 0.55; with my corrected oracle, 0.90. Cache entries false, `test_count` 1 each.
- E7b: U serves all eight from false cache entries, exit 0; P runs all eight ("exe reusable"), passes, entries true, exit 0. Agreement 0.90.
- E8: U shows the predicted JUnit defects (crash mislabeled, G-224 passing case for file b, missing cases for the eight). P: every count equals its elements, one `[process]` error case per abnormal attempt (five in E1), not-run as `<skipped/>`. Agreement 0.75; JUnit element-count bookkeeping is the second most likely mismatch.
- E9: the two stored `compiler_hash` values differ. Agreement 0.99 (FACT basis: feasibility section 2, the hash covers full DLL content).

Overall probability that P matches every oracle 3 of 3 with zero revision rounds: about 0.30 with the literal E7a oracle, about 0.45 with my correction. Most likely concrete mismatch: the E7a killed/never-launched split. Second: E6 environment-role delivery (harness class, revisable). Third: JUnit U-arm details in E8. These probabilities are wrong if the trace in the first E7a block shows launch order fixed with the failing program first in 3 of 3 runs; then the literal 7/1 stands.

**4. R1 and drain tests under unchanged pacing.**

Finalizer unit tests pass 3 of 3: probability 0.85. The pure finalizer has no scheduling or I/O surface; the risk is concentrated in membership checking and worse-outcome conflict ordering. Existing drain tests stay green: probability 0.95, since R1 adds files and touches no coordinator, pacer, or process code (FACT, feasibility section 11, R1 file list). What proves me wrong: a membership or conflict-ordering failure in the first test run, which would land in R2 wiring rather than R1 logic.

**5. Scope resolution.**

- `--unified`: bounded deferral with explicit exclusion. Basis: it is a separate path, off by default, used by no script, skill, or gate, and already documented as disqualified as default (FACT, feasibility section 5; file 27, G-226); integration needs real compiled test programs the fixture cannot stand in for, which breaks the one-hour seam. The acceptance must name the exclusion and carry the tracked trigger: integrate before any gate uses `--unified` or it becomes default. The `passed == total_tests` clause already gives exit 1 for its crash case; the link-failure-with-zero-tests hole remains documented.
- MCP structured fields: separate follow-up (R7). Interim state is acceptable, not silent: structured mode gains the new FAIL line in `failures` and `diagnostics` (FACT, feasibility section 6), so a process-failure-only run is visible even before `exit_code` and `process_failures` fields exist. The rebuild restarts the MCP server; keep it out of this diff.
- Quiet-report fix: exclusion. `--quiet` disables all reports (FACT, feasibility section 9, `cmd_test.cpp` 208); the command exit status still carries the failure. Orthogonal to outcome accounting.

Smallest viable boundary: B's section 4 sites exactly, plus my E7a oracle change. Not wider: no process layer, no pacing, no watchdog, no `GetExitCodeProcess` check, no G-200, no timeout texts, no conflict-message hardening. No gate relaxes: the determinism gate reads exit status and gets stricter; the shell tests' checked lines are preserved, and they remain unrun under the folder rule, which is a constraint, not a relaxation. Optional scenarios O1–O5 are not authorized; I concur, including O2, the only one that compiles. Each of R1–R6 must fit one hour; R5 (full build plus reinstall and hash verification) is the watch item, HYPOTHESIS, and should be split at the build boundary if it overruns.

**6. Dissent preserved and authority.**

I preserve my dissent against E's absorption rule (rejected correctly), against refusal of `--unified` (deferral, not refusal), and against folding the fail-fast latch change into this repair. I claim no authority to freeze any subsystem; the deferral items above are tracked recommendations and the owner decides. Evidence that would change my position on deferral: any gate, script, or skill found to pass `--unified`, at which point G-226 becomes an exit-status hole on an active path and integration displaces R7.
