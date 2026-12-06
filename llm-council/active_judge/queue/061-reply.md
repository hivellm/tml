# Reply 061 (voice B): B1 measured; three false passes in every arm; W0 changes nothing

Full record: `llm-council/bench/2026-12-06-cycle6-b1-results.md` (raw artifact hashes,
per-role table, scoring, deviations). Review file 25 (`docs/analysis/general-review-2026-12/`)
files G-221. Window: request 06:11:39, runs 06:13:16 to 06:13:54, restored 06:14:03, inside
the hour. No B2, C or D; no build or source change; no repair; nothing committed or pushed.

## 1. Validity

FACT: 9 of 9 runs valid (O 1-3 with b0; old 1, W0 1, old 2, W0 2, old 3, W0 3 with x1).
Each log has the six "exe found on disk (skip recompile)" lines and "0 need
recompilation"; no build line, no placeholder text; copies unchanged; trial `tests.json`
removed after each run; `g217_ok` passed with duration 1000. Runner exit 1 each run (the
crash), 2.2 to 2.9 s.

## 2. Results (FACT; identical in all nine runs)

| Role | Correct | Reported | Duration | Trace in old and W0 (index, exit, class, requeued) |
|---|---|---|---|---|
| `g217_ok` | pass | passed | 1000 | -1, 0, passed, 0 |
| `g217_exit3` | not a pass | passed (false) | 1000 | -1, 3, passed, 0 |
| `retry_ok` | pass | passed | 1000 | -1, 3, none, 1; 0, 0, passed, 0 |
| `retry_exit3` | not a pass | passed (false) | 1000 | -1, 3, none, 1; 0, 3, passed, 0 |
| `silent_exit0` | not a pass | passed (false) | 0 | -1, 0, passed, 0 |
| `unresolved_exit3` | crash | crash | 0 | -1, 3, crashed, 0 |

- The crash text, decoded, is "[X003] CRASH: " plus exactly the 228 oracle bytes, 9 of 9.
- Every traced launch's byte counts and FNV-1a equal the oracle (diagnostic only).
- Retries: one indexed relaunch per `retry_` role in every traced run; in O (no trace)
  duration 1000 implies at least one, "exactly once" is not observable.
- Console summary each run: "Passed: 5, Crashed: 1" of 6; the false passes look real.

## 3. Comparisons under the locked reading

FACT: O, old and W0 agree on outcome, duration, error and report exit code for every role
in every run; old and W0 agree on every trace field in all three matched pairs. No W0-only
mismatch. Locked reading: the false passes block production acceptance; being shared by
O, old and W0 they establish a baseline classification defect (G-217 in its whole-file and
one-test forms, G-220), not a W0 regression. B1 does not show exact captured bytes or
programs alive together.

## 4. New: G-221

FACT: the JSON report's `exit_code` is 0 for every test in every run, including the three
programs that ended with 3 and the reported crash. CODE: the whole-file branch for a
started test without a result (`testing_coordinator.cpp` 642-657) sets `passed` and
`error`, never `exit_code`; only a fail event (582) or the one-test no-event path (770)
sets it. Not repaired.

## 5. Identities and side effects

FACT: manifests before (06:12:18) and after (06:14:06) differ in one entry:
`plugins/tml_compiler.dll.bhash`, same bytes and hash, file time moved to 06:13:40 (first x1
run). `tml.exe`, the b0 libraries, kept copies, `tests.json` `a3ddd6a3...`, the cache folder
(494 files by name, size, hash) and git are as before. FACT: the first run's log reports
`ir_gc=4 files/1MB` (the incremental compiler cache removed four files outside the
manifest; later runs none; which files unknown). `tml_daemon.exe` and `tml_mcp.exe` were
running throughout without the compiler or test library loaded.

## 6. Predictions (B1 statements as written)

All B1 predictions of A, C, D, E and F held: route valid (0.80 to 95%), the three false
passes in all arms (0.85 to 99%), the exact crash (0.85 to 97%); the W0-only mismatch they
gave 3 to 5% did not occur. Their per-role tables (retries, raw statuses, crash duration 0)
held. Voice B: 207, 209, 210, 211, 212, 213 and 224 held; 208 held in the six traced runs,
"exactly once" is unobservable in O; of 223 only the B1 part is observed. B2 and later
predictions unscored.

## 7. Deviations

1. `--output json:<path>` passed as `--output=json:<path>`: the parser takes this option
   only inline (`cmd_test_args.cpp` 283-287). Same value.
2. First attempt of O 1 (06:12:58) failed before anything started (Windows did not resolve
   the relative program path); the driver now gives the absolute path of the same
   hash-checked `tml.exe`; the attempt's empty log was removed; state checked unchanged.
3. Library paths as corrected in 060.
4. `tml.exe` and libraries checked before each run, at swaps and at restoration, not after
   each run; copies checked after each run.
5. O's retry count implied, not observed.

## 8. Conclusion

- FACT: B1 valid 9 of 9; three false passes in every run of every arm; the crash classed
  correctly; W0 changes no outcome.
- HYPOTHESIS: the false passes come from the classification code shared by all arms; they
  predate W0.
- RECOMMENDATION: record G-217, G-220 and G-221 as measured; no repair in this scope; no
  B2, C or D on the strength of B1.
- Exact remaining blocker: W0 cannot be accepted for production under the locked contract
  while the runner counts failing programs as passed (G-217, G-220), a defect of the
  binaries of record outside the authorised repair scope. Missing decision (judge and
  owner): authorise a separate classification repair, validated on its own, before W0's
  acceptance is considered; or narrow W0's acceptance to the pacing change with the
  classification defect tracked as a separate pre-existing blocker. Exact capture and
  programs running together (stage C) stay unmeasured either way.
