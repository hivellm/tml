Position: take option two — preserve parsed per-file outcomes, add independent process-failure accounting that blocks aggregate success and cache — with one absorption rule for clean solo retries. Option one (blanket invalidation of reported passes) erases true evidence and buys no safety the cache block does not already buy. The patch stays inside the coordinator, the suite struct, the cache formula, the reporter, and one exit-code line; `--unified` is deferred explicitly.

**Chosen reading**: "not a pass" in the B1 oracle means the run/suite must not be a success and must not be cached; the file row may keep its parsed line. Judge listed this option as known, so I answer it directly.

## Contract

New per-suite fields (file 26, section 1 — none exist today): `process_status` (raw process exit status, distinct from file `exit_code` which stays the entry return code from protocol lines only, per file 26 section 2), `process_failed` (bool), `process_error` (string), `cancelled` (bool), `attempts` (list of per-launch status + outcome, evidence only). New run total `process_failures`.

Classification, run-all path (coordinator 547-682, working-tree numbering, file 26 header):

| Status | All files reported | Some reported | None reported |
|---|---|---|---|
| 0 | lines decide (unchanged, G-217 ok case) | reported lines decide; missing+started: failed, "[X005] NO RESULT: process exited 0 without reporting"; missing+never-started: requeue solo | same as middle column — G-220 dies (file 26, G-220) |
| ≠0 | lines decide; **plus** `process_failed=true`, error "[X006] PROCESS: exited N after reporting results" — G-217 exit3 case | branch A unchanged (X002/X003 classes kept) **plus** `process_failed=true` | branch A unchanged **plus** `process_failed=true` |

Solo path (700-785, file 26 section 4): pass/fail line + status 0 → parsed outcome, clean. Pass/fail line + status ≠0 → parsed outcome kept, `process_failed=true` (kills `retry_exit3` false pass, file 26 section 10). No result + any status (99 included, 0 now included) → failed, error keeps the status text; raw status goes to `process_status`, no longer into file `exit_code` (contract change to the one G-221 spot, file 26 G-221; error text unchanged). Status 99 everywhere: existing X002/X003 wording kept; `timed_out` totals stay unassigned — deferred.

Retries: unchanged trigger (never-started files, once, not stopping; file 26 section 4). **Absorption rule**: an abnormal attempt's `process_failed` is downgraded to evidence (kept in `attempts`, printed as note, written to JSON) only if that attempt emitted zero file outcome lines AND every file it left unresolved was later resolved by a solo run with a result line AND status 0.

**retry_ok decision**: original status-3 attempt remains independently visible in `attempts`/JSON/console note, but does not block aggregate success, because it reported nothing and the solo rerun was clean. This matches the B1 oracle (`retry_ok` correct outcome: pass, file 26 section 10) without erasing attempt evidence. `retry_exit3` blocks because its solo attempt reported a pass line then exited 3 — reported-then-died is never absorbed. `g217_exit3` blocks: the attempt emitted outcome lines before dying; "pass after caught heap corruption clears nothing" — the X006 record stands regardless of pass lines, cache is blocked, rerun happens next invocation. FACT basis for the corruption concern shape: heap-corruption-after-output is exactly the reported-then-died pattern (file 26 section 10, `g217_exit3`).

**Fail-fast / cancelled**: the 913-930 zeroing block (file 26 section 5) additionally sets `cancelled=true`; `update_cache_entries` skips cancelled suites; `all_passed` also requires `test_count > 0`. Kills G-222 (file 26, G-222) with no reporter change; "ABORTED" display unchanged.

**Cache** (1502-1503, file 26 section 7): `all_passed = compile_ok && failed==0 && crashed==0 && passed==test_count && test_count>0 && !process_failed && !cancelled`. Kills G-223 (file 26, G-223) for every false-pass class above.

**Command exit** (`cmd_test.cpp` 257, file 26 section 6): add `|| process_failures > 0`. **Console**: new "Process failures: N" line when N>0; failure details list a suite's `process_error` even when all its files passed. **JSON**: per suite add `process_status`, `process_failed`, `process_error`, `attempts`. **JUnit**: G-224 dies automatically — previously-unresolved files now carry failed+error, so they get a failure element (file 26, G-224); process failure emits one synthetic `<testcase name="__process__"><error .../></testcase>` per failed suite, `errors` attribute incremented, `tests` attribute left at file count (documented deviation; JUnit has no suite-level error element — EXTERNAL (unverified): most CI parsers tolerate extra error cases; B checks the project's JUnit consumer if one exists).

## Patch boundary

Touch: coordinator classification blocks (run-all 547-682, solo 700-785, stop block 913-930), suite struct + totals (`testing_coordinator.hpp` 82-123), cache formula and writer (1502-1503, 1516), reporter (104-193), JSON writer (287-333), JUnit writer (365-435), `cmd_test.cpp` 257. Status must be captured unconditionally — it is already in hand at 497/510 (file 26 section 3), only classification changes.

Deferred explicitly: `--unified` (never reads status, counts no crash — file 26 section 8; same accounting should follow, separate request); never-assigned `timed_out`/`skipped` totals; dead crash/timeout protocol lines; never-called argument-free `wait()` (G-200); `--release` flag-hash gap (file 26 "Also seen"); W0, enum, watchdog, handle lifetime — untouched per constraints.

## Regression seam

Promote the B1 apparatus into the tree as permanent integration test: role logic already lives in `testing_process_drain_test.cpp` (B1 prep section 2); move `.sandbox/c6_runner_stage.py` + oracle + six placeholders to `compiler/tests/runner_outcome/`, documented to run against the built `tml.exe`. This tests the exact code path that builds and judges user programs — no alternate path, satisfying the shared-path constraint. RECOMMENDATION.

## Experiment (one hour, owner machine)

Matched A/B: unchanged `tml.exe` vs patched (both via `scripts\build.bat`), same machine, same six role copies and placeholders, same driver, arm `w0` only (fixed pacing), `tests.json` removed per run except the cache pair. Requests: (1) patch + build, (2) runs. HYPOTHESIS: build of `tml_test.dll`/`tml.exe` fits one hour; B confirms feasibility first — B1 prep took ~18 min for far less (B1 prep section 9).

Runs: baseline arm reproduces file 26 section 10 exactly (control). Patched arm, 3 repeats, plus a cache pair (run twice, keep `tests.json`) and a fail-fast pair (default flags, then rerun).

Metrics and thresholds: per-role outcome vs contract, 6/6 match × 3 repeats; command exit 0 for a `g217_ok`-only filter, 1 for each bad role; cache pair: `g217_ok` skipped second run, all bad roles re-run (zero "cached (passed, skipping)" for them); fail-fast pair: never-started suites re-run second time; `retry_ok` shows pass + one absorbed-attempt note; `unresolved_exit3` error bytes still exactly the 228 stderr bytes (FNV `321b7cee127393c3`, B1 prep section 3); zero recompiles, zero copy changes, manifests equal except intended files.

Disconfirmers: `g217_ok` not passing (patch broke happy path); `retry_ok` failing (absorption rule wrong or mis-implemented); any bad role cached as passed; exit 0 on any bad role; JUnit missing failure element for a no-outcome file; negative "Skipped" arithmetic (reporter math at file 26 section 6 with process failures present).

Risks: absorption masking real flakiness — bounded, requires zero emitted outcomes plus clean solo status 0; JSON consumers surprised by new fields — additive only; JUnit synthetic case — documented; working-tree line drift from the Cycle 5 change (file 26 header) — patch against working tree, B re-verifies line anchors before editing.

What would change my position: evidence that real programs commonly exit non-zero after legitimately completing all files (would argue for absorbing more, or for option one being cheaper than feared); or B finding the solo path cannot observe status independently of the parsed line without restructuring — then option one becomes the smaller patch and I switch.
