## Decision

RECOMMENDATION — Close Cycle 7 blocked, not validated. Keep isolated R1 finalizer and permanent tests uncommitted as incomplete work. No production approval; no rejection of finalizer correctness established. R2–R8 and O1–O5 remain unauthorized.

RECOMMENDATION — Preserve docs/15 stop rule. Initial drain-test failures block coordinator wiring. Later green runs do not replace failed observations. No further freshness replica or quiet-machine retry authorized.

RECOMMENDATION — Exact missing decision: whether new, discriminating evidence can resolve original drain-test failures enough to authorize R2 under unchanged acceptance rules. Current evidence cannot make that decision. No authority granted to waive failures, change timing assertions or proceed with unresolved gate.

## Evidence

FACT — R1 added pure finalizer, permanent unit tests and build wiring, without production caller. Source and measured results: `llm-council/bench/2026-12-06-cycle7-r1-results.md`, queue/068-reply.md; `compiler/include/testing/testing_outcome.hpp`, `compiler/src/testing/testing_outcome.cpp`, `compiler/tests/testing/testing_outcome_test.cpp`.

FACT — Initial R1 drain-test failures violate progression condition in docs/15. Later passing runs exist but do not satisfy retrospective clearance. Queue/070-reply.md shows cmd.exe controls also slowed during original window; sampled CPU load did not establish cause. Attribution to machine load remains unproven.

FACT — Locked replica returned category (d): 18 scheduled runs exited 0, no original assertion failed, joint inflation flag never held, and three P runs exceeded saved comparison maxima. Source: `llm-council/bench/2026-12-06-cycle7-freshness-replica-results.md`, queue/073-reply.md. This is neither category (b) nor evidence that original failures were repaired or explained.

FACT — Replica predictions and scores remain in outputs/072 and replica results; all participating voices selected category (b) as modal forecast, incorrectly. Original contract predictions in outputs/066 remain attached to their actual measured or unmeasured subjects; unrun production scenarios are not scored as passes.

FACT — Final Jev judgment at step 148 selected close_blocked with probability 0.98 and confidence 0.97; advance_r2 and reject_r1 each received 0.0. These are judgments, not measurements of code correctness.

FACT — Production matched accounting validation was not reached. B1 false-success findings therefore remain unrepaired in production by R1. Process status, parsed outcomes, report fields and command exit have not been validated together on patched coordinator.

## Dissent

FACT — E and F questioned further diagnostic spending; D earlier favored blocked closure. Those positions remain recorded in outputs/069 and outputs/072 despite authorization of bounded replica.

FACT — Scope dissent preserved: A/E preferred unified refusal; F preferred integration; C/D allowed bounded deferral. Selected scope does not repair `--unified` or MCP structured-status gaps.

FACT — E treated intentional kills as abnormal and earlier proposed retry absorption. Selected contract instead distinguishes intentional cancellation, preserves accepted file outcomes and retains abnormal attempts as sticky blockers of suite, cache and command success. C/D supported cancellation distinction. Full disagreements remain in outputs/063, outputs/064, outputs/066 and docs/15.

## Risks

HYPOTHESIS — Machine state, image freshness, shared warming or transient interaction could contribute to timing failures. Replica does not establish historical cause or exclude patch sensitivity.

FACT — Finalizer tests alone cannot prove coordinator, retry, cache, JSON, JUnit or command-exit behavior. Existing false-success paths remain operational risks.

RECOMMENDATION — Accept only risk of retaining incomplete uncommitted work. Do not claim runner repair, W0 validation or enum acceptance. No gate relaxation, commit, push, version bump or protected-scope change.

## What would change this decision

RECOMMENDATION — New source evidence or pre-registered discriminating measurement must address original blocker, not merely produce another passing run. Require independent positions, B feasibility review, predictions and thresholds before execution, and Jev for discrete authorization. Each request stays within one hour. Reopening requires new evidence or concrete new experiment proposal; reinterpreting replica alone is insufficient.

## Next step

RECOMMENDATION — Write conditional next-cycle plan, then finish. B carries exact impasse forward: accounting repair stopped before production wiring because locked drain-test progression condition remains unresolved. Preserve all artifacts and unrelated patches. W0 validation and enum gate remain open. Follow repository constraints: scratch only `.sandbox/`, builds only `scripts\build.bat`, no destructive git operations, no `.env` access, `compiler-tml/` frozen.