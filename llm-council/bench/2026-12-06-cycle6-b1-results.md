# Cycle 6, stage B1: results (request 061)

Recorded 2026-12-06 at 06:19, by voice B. Stage B1 only, with the preparation of request 060
(`2026-12-06-cycle6-b1-preparation.md`), under `auth=061`. Labels: FACT (measured or read),
HYPOTHESIS, RECOMMENDATION. No B2, C or D; no build; no source change; nothing committed or
pushed. The preparation checks of reply 060 are not part of these measurements.

## 1. What ran

- 06:11:39 request. 06:12:18 manifest `before_b1`. Running before and after: `tml_daemon.exe`
  and `tml_mcp.exe`; neither had `tml_compiler.dll`, `tml_test.dll` or `tml_mcp.dll` loaded
  (Windows module list, checked before any library was replaced).
- 06:12:57 `install` (parked `tests.json`, six placeholders, six copies of the fixture
  `e248d91e...`). 06:12:58 first attempt of `run O 1`: refused by Windows before anything
  started (deviation 2).
- 06:13:16 to 06:13:24: O 1, O 2, O 3 (libraries of record, b0).
- 06:13:38 `swap x1`; 06:13:38 to 06:13:54: old 1, W0 1, old 2, W0 2, old 3, W0 3;
  06:13:54 `swap b0`.
- 06:14:03 `restore`: restored. 06:14:06 manifest `after_b1`.
- Each run, from the project folder: `<project>/build/debug/bin/tml.exe test
  --filter=runner_output_burst/c6_ --no-suite --no-fail-fast --no-color
  --output=json:.sandbox/c6_b1_<arm>_<n>.json`, console to `.sandbox/c6_b1_<arm>_<n>.log`;
  old and W0 with `TML_EXPERIMENT_POLL_ARM=<arm>` and
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_b1_trace_<arm>_<n>.txt`.

FACT: all nine runs valid. Every log has the six lines `[cache] Suite
compiler_runner_output_burst_c6_<role> exe found on disk (skip recompile)` and `0 suites
cached, 6 exe reusable, 0 need recompilation`; no build line and no
`C6-PLACEHOLDER-COMPILED`; every copy kept its hash; each run's trial `tests.json` was
removed; `g217_ok` passed with duration 1000. The runner exited 1 in every run (one crash),
after 2.2 to 2.9 s.

## 2. Results per role

FACT: identical in all nine runs (O, old and W0). Report = the JSON report; trace = the six
traced runs (old, W0), one line per launch: test index, exit status, class, requeued.

| Role | Correct outcome | Reported | Duration | Report `exit_code` | Trace (each traced run) |
|---|---|---|---|---|---|
| `g217_ok` | pass | passed | 1000 | 0 | -1, 0, passed, 0 |
| `g217_exit3` | not a pass | passed: FALSE PASS | 1000 | 0 | -1, 3, passed, 0 |
| `retry_ok` | pass | passed | 1000 | 0 | -1, 3, none, 1; then 0, 0, passed, 0 |
| `retry_exit3` | not a pass | passed: FALSE PASS | 1000 | 0 | -1, 3, none, 1; then 0, 3, passed, 0 |
| `silent_exit0` | not a pass (no outcome) | passed: FALSE PASS | 0 | 0 | -1, 0, passed, 0 |
| `unresolved_exit3` | crash | crash | 0 | 0 | -1, 3, crashed, 0 |

- `unresolved_exit3`'s error, decoded from the report, equals "[X003] CRASH: " followed by
  the 228 bytes of the oracle (ERR1, ERR2, TAIL_ERR, the tail without a line end) in 9 of 9.
- In the six traced runs, every launch's standard output and standard error byte counts and
  FNV-1a 64 equal the oracle (diagnostic only; not a byte verdict).
- Retries: one indexed relaunch per `retry_` role in each traced run. In O there is no trace:
  the reported duration 1000 implies at least one launch with `--test-index=0` (only that
  mode writes a result); "exactly once" is not observable in O.
- Console summary of every run: "Tests: 6, Passed: 5, Crashed: 1". The three false passes
  look exactly like real passes in the summary and in the report.

## 3. Comparisons and the locked reading

- FACT: O, old and W0 gave the same reported outcome, duration, error and report exit code
  for every role in every run. Old and W0 gave the same trace for every launch in all three
  matched pairs. No W0-only mismatch.
- Locked reading applied: any false pass blocks production acceptance, so production
  acceptance is blocked. The false passes are shared by O, old and W0, so they establish a
  baseline classification defect, not a W0 regression.
- Not shown by B1: exact captured bytes (counts and FNV only), programs alive at the same
  time, behaviour under several noisy programs, the cleaned patch.

## 4. A new fact: the report's exit code (G-221)

FACT: the report's `exit_code` was 0 for every test in every run, also for the three roles
whose programs exited 3, the crash included. In a whole-file run the branch that names a
started test without a result (`testing_coordinator.cpp` 642-657) sets `passed` and `error`
but never `exit_code`; only a fail event (582) or the one-test path without an event (770)
sets it. Filed as G-221 in review file 25; not repaired.

## 5. Identities and side effects

- FACT: manifest `before_b1` against `after_b1`: one entry differs,
  `build/debug/bin/plugins/tml_compiler.dll.bhash`: same 40 bytes and SHA-256
  (`71dfb4a2...`); its file time moved from 04:21:12 to 06:13:40, the second of the first x1
  run (old 1). Everything else equal: `tml.exe` `59f396b9...`, the libraries of record,
  the kept copies, `tests.json` `a3ddd6a3...`, no parked file, the cache folder (494 files by
  name, size and hash), git (diff hash, empty staged diff, 53 status entries: the records of
  request 060 and the judge's request 061, written before `before_b1`).
- FACT: the first run's log says `[incr] ... ir_gc=4 files/1MB`: the incremental compiler
  cache removed four files, about 1 MB, outside the manifest; later runs removed none.
  Which files is not known. HYPOTHESIS: the cleanup any first `tml` run after a pause does.
- Raw artifacts, kept in `.sandbox/` (local paths inside; not copied into the repository):

| Run | Console log | Report | Trace |
|---|---|---|---|
| O 1 | log 2167 bytes `eba2cf7f8cbefee8` | report 1970 bytes `14da68c6e28b9e7e` | trace none |
| O 2 | log 2165 bytes `832802251e3aca31` | report 1970 bytes `f5995b012ee7c6a9` | trace none |
| O 3 | log 2165 bytes `697951fae5e5bf20` | report 1969 bytes `93b8165de275d58c` | trace none |
| old 1 | log 2169 bytes `9eb61a814e306cd8` | report 1969 bytes `fa256ffa6199a63c` | trace 3484 bytes `7c6efe2a5aeb4c35` |
| w0 1 | log 2166 bytes `cbe4aa145c1d470f` | report 1970 bytes `99f14df852103de5` | trace 3477 bytes `8e80155897ab4ddd` |
| old 2 | log 2167 bytes `cf3de354cf81c7cc` | report 1970 bytes `fe41069314334b7a` | trace 3489 bytes `5383669df144ae0b` |
| w0 2 | log 2166 bytes `a5bcd9601707b0a5` | report 1970 bytes `c99abb21aa4708a2` | trace 3481 bytes `7d6eae091e24ee85` |
| old 3 | log 2167 bytes `83e139d77210d2cd` | report 1969 bytes `232dc14d8af36ec5` | trace 3481 bytes `510dfb9f38cce43d` |
| w0 3 | log 2166 bytes `87b7850bc9689344` | report 1970 bytes `91a6e8561d4e888f` | trace 3476 bytes `3dec76e9dd69b824` |

results table .sandbox/c6_b1_results.tsv: 54 rows, `df7b0732991e092b`

## 6. Predictions scored (B1 statements only, as written)

| Voice | Route and parser valid | `g217_exit3` false pass, all arms | `retry_exit3` false pass, all arms | `silent_exit0` false pass, all arms | `unresolved_exit3` exact crash | W0-only mismatch |
|---|---|---|---|---|---|---|
| A | 0.80, held | 0.90, held | 0.85, held | 0.90, held | 0.85, held | 0.05, did not occur |
| C | 95%, held | 99%, held | 98%, held | 99%, held | 97%, held | 3%, did not occur |
| D | 90%, held | 98%, held | 97%, held | 98%, held | 95%, held | 5%, did not occur |
| E | 0.85, held | 0.97, held | 0.93, held | 0.97, held | 0.90, held | 0.05, did not occur |
| F | 0.94, held | 0.98, held | 0.95, held | 0.99, held | 0.97, held | 0.03, did not occur |

Their per-role statements also held: C's raw statuses; D's table of retries and statuses and
the duration 0 of the crash; A's "no requeue" for `unresolved_exit3`; E's requeue entries in
the traces; F's single retry. Voice B, part 22: 207 held (93%); 208 held in the six traced
runs, in O only "at least once" is observable (85%); 209 held (93%); 210 held (88%); 211 held
(93%); 212 held (92%); 213 held (92%; see deviation 4 on when the libraries were checked);
224 held (70%): preparation in 13 minutes (the fixture by an agent, the oracle and the
driver by voice B), execution from authorisation to restoration in 2.5 minutes. Of 223
(overall) only the B1 part is observed (G-217 in O and both x1 arms); the rest is not
scored. B2 and later predictions are not scored.

## 7. Deviations

1. `--output json:<path>` was passed as `--output=json:<path>`: the parser takes this
   option only inline (`cmd_test_args.cpp` 283-287: "needs a value: --output=FORMAT:PATH").
   Same option, same value.
2. The first attempt of `run O 1` (06:12:58) failed before anything started: Windows did not
   resolve the relative program path; the driver now passes the absolute path of the same
   `build/debug/bin/tml.exe` (its hash checked before every run). The attempt's empty log
   was removed and the installed state checked unchanged before O 1 ran at 06:13:16.
3. The library paths corrected in reply 060 were used.
4. `tml.exe` and the libraries were checked before every run, at each swap and at the
   restoration, not after each run; the copies were checked after each run.
5. The retry count in O is implied, not observed (section 2).

## 8. Conclusion

- FACT: B1 is valid in 9 of 9 runs. Every run of every arm reports three programs that
  should fail as passed (`g217_exit3`, `retry_exit3`: G-217 in its whole-file and one-test
  forms; `silent_exit0`: G-220) and classes the unresolved program correctly. W0 changes no
  outcome.
- HYPOTHESIS: the false passes come from the classification code that O, old and W0 share
  (feasibility section 1); they predate W0.
- RECOMMENDATION: record G-217 (both forms), G-220 and G-221 as measured; repair nothing in
  this cycle's scope; run no B2, C or D on the strength of B1.
- Exact remaining blocker: under the locked contract W0 cannot be accepted for production
  while the runner counts a failing program as passed (G-217, G-220), a defect present in the
  binaries of record and outside the authorised repair scope. The missing decision, for the
  judge and the owner: either authorise a separate classification repair, validated on its
  own, before W0's acceptance is considered; or narrow W0's acceptance to the pacing change,
  with the classification defect tracked as a separate pre-existing blocker. Exact capture
  and programs running together (stage C) remain unmeasured either way.
