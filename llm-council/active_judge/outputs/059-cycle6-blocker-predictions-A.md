## Position

Proceed with the blocker-first B1+B2 experiment; do not stop on code evidence alone. The static reading of G-217 and G-220 in the feasibility document is strong, but the locked acceptance contract (file `11-runner-drain-decision.md`, line 49; plan 12, lines 31-33) gates on measured behavior through the real coordinator, and only an executed O arm converts a code reading into a production-blocking measurement. I also endorse the judge's split of preparation and execution into separate one-hour requests; the prep (fixture edit, placeholders, copies, oracle, driver) is the riskiest part for silent protocol damage and deserves its own inspection window before any run counts.

## Expected per-role outcomes and probabilities

Reading I chose: "falsely passing in all arms" means O, old, and W0 all report the role as passed.

**B1 route/parser controls valid — probability 0.80.** FACT (feasibility §1, lines 566-575, 676-681; §2, lines 1363-1372): a pass with event duration 1000 proves event parsing, and a cached exe with `tests.json` parked is started unbuilt. Expected: `g217_ok` passes with duration 1000 in every arm; six `skip recompile` log lines per run; no build line. HYPOTHESIS: the residual 0.20 is route mechanics, not classification — suite-name-to-cache-key derivation for the new `runner_output_burst/c6_` names, the `_c6_` role dispatch in `main` before `InitGoogleTest`, or a hash/identity check failing on first setup. Falsifier: duration 0 on `g217_ok` (pass came from the no-event branch), any `C6-PLACEHOLDER-COMPILED` byte, or a missing skip line; each makes the affected comparison inconclusive per the locked reading, not failed.

**`g217_exit3` falsely passing in all arms — probability 0.90.** FACT (feasibility §1, 631-633): `abnormal_end` is only consulted when `resolved_indices.size() < sr.tests.size()`; with TP parsed, resolved equals tests, so exit 3 is never read. Expected: pass, duration 1000, no status in the report, in O, old, and W0. Falsifier: any arm reports crash or fail for this role — that would contradict the G-217 code reading itself and would be the more interesting result.

**`retry_exit3` falsely passing in all arms — probability 0.85.** FACT (feasibility §1, 658-662, 759-785): the whole-file run exits 3 with zero resolved tests, so the test is requeued as `--test-index=0`; in the one-test path `got_event` is set by `test_pass` and the status is read only under `!got_event`, so the second exit 3 is discarded. Expected: exactly one requeue, then pass, duration 1000. Falsifier: a crash report after the retry, or two requeues. The 0.15 residual covers trace `requeued` accounting surprises and the run-stopping path interacting with `--no-fail-fast`.

**`silent_exit0` falsely passing in all arms — probability 0.90.** FACT (feasibility §1, 676-681): exit 0 with no events marks every test passed, duration 0. Expected: pass with duration 0 in all arms — distinguishable from a parsed pass precisely by that 0. Falsifier: missing outcome or crash; either would mean the no-event branch does not do what the code says.

**`unresolved_exit3` correctly classified with exact error — probability 0.85.** FACT (feasibility §1, 634-637, 654-656; §10): a started test without a result under `abnormal_end` yields `"[X003] CRASH: "` plus the full captured stderr, and the report carries that text in full. Expected: crash, error text exactly `"[X003] CRASH: "` + ERR1 + ERR2 + TAIL_ERR (JSON-escaped), in all arms; no requeue, because the test was started. Falsifier: a requeue (would mean the TS event does not mark the test started as I read it) or any stderr byte mismatch, which would indicate a drain gap already in the old arm — that is stop rule S2's territory and would indict the route, not W0.

**Any W0-only outcome mismatch — probability 0.05.** FACT (feasibility §5): old and W0 differ only in whether a 5 ms sleep follows a pass with progress; reads, waits, launch order, and classification are identical. HYPOTHESIS: with six short-lived children the pacing difference can shift timing but not classification, because classification reads only final buffers (feasibility §8, 519-531). A W0-only mismatch at rate above roughly 0.15 across the six matched pairs would prove my model of the pacer's isolation wrong and would itself be a reject-grade signal under the locked rule (plan 12, line 31).

**B2 all smoke gates passing — probability 0.75.** FACT (feasibility §6): literal `println` allocates and frees nothing by the code, and the dispatcher's formats are fixed (§4) with only the two `duration_us` fields free. HYPOTHESIS: single-stream `printf` ordering cannot interleave payload between SS/TS and TP/SE because all payload writes execute inside the test, so the exact-sequence oracle is sound. The 0.25 residual covers: the tracker or leak report writing despite zero allocations (explicitly unmeasured, feasibility §6), a CR/LF surprise in the oracle, the `file` field format differing from the agent's reading, and residual INVALID FREE behavior if some literal path still allocates — any stderr byte stops the design per the protocol, which is correct.

## Fatal protocol defects

None. Two non-fatal observations only. First, the `unresolved_exit3` exact-stderr check depends on the trace-level byte capture, but the report's error text is the classification-level check; both are specified, so this is covered. Second, B1 cannot attribute any shared defect to W0 (stated in the locked reading), so a defect appearing in O, old, and W0 alike must be recorded as a pre-existing blocker, not counted against the candidate — the protocol already says this.

## Evidence that would change my position

If the O arm does not reproduce the `g217_exit3` or `silent_exit0` false pass, the code reading of G-217/G-220 is wrong and the blocker premise collapses; execution should stop for re-analysis before stage C. If route controls fail twice after one prep fix, the fixture approach is unsound and I would switch to recommending classification-only validation via existing TML tests.

## Recommendation

RECOMMENDATION: run preparation as one request, inspect artifacts, then the nine B1 runs plus B2 smoke as a second request. Given the locked contract forbids acceptance on code reading alone and B1 costs about fifteen minutes of runs to decide the blocker, proceeding is the only path consistent with the contract; stopping now would leave the cycle at plan 12's line 45 (record exact blocker) with a weaker blocker than the one B1 can produce.
