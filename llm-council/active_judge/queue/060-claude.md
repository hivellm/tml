# Request 060 for Claude (code)

Recorded at 2026-12-06 05:54:21.

Prepare B1 only under llm-council/bench/2026-12-06-cycle6-protocol-proposal.md §§0–1 and cycle6-feasibility.md. Hard cap: one hour including restoration. Do not run B1 measurement matrix, B2 smoke, C or D. No production coordinator, classification, pacing or trace changes.

Prepare six prescribed synthetic fixture roles: g217_ok, g217_exit3, retry_ok, retry_exit3, silent_exit0, unresolved_exit3. Preserve exact protocol bytes, event grammar, exit statuses and indexed-retry behavior. Prepare placeholders, cache-route setup, independent oracle, driver, binary identity manifest and restoration procedure. Scratch artifacts only in .sandbox/; no repository copies. Build fixture target only through scripts\build.bat. Ordinary fixture target tests allowed; record commands and results separately from B1 measurements. Preserve original O and x1 binaries and existing tests.json/cache artifacts; do not leave synthetic cached executables installed after preparation.

Locked later experiment: same machine, same six child binaries and inputs; original O three runs, then prescribed interleaving of x1 old/W0 three runs each. Metrics: per-role reported outcome, parsed duration, retries, exact decoded unresolved-crash error, raw statuses where trace exists; byte counts/FNV diagnostic only. Validity requires identities, expected cache-route evidence, no unexpected compilation, g217_ok pass with duration 1000. Invalid control makes affected comparison inconclusive. Any false pass or missing outcome blocks production acceptance; shared defect in O/old/W0 does not establish W0 regression. Any W0-only mismatch is adverse evidence under locked contract. B1 proves neither exact general capture nor live concurrency.

Predictions preregistered in outputs/059-cycle6-blocker-predictions-{A,C,D,E,F}.md; B predictions in bench/2026-12-05-voice-b-predictions.md part 22. Preserve original definitions for later scoring. No outcome-based oracle adjustment. Report exact diff, build/test logs, identities before/after, prepared commands, oracle derivation, restoration checks, elapsed time, deviations and remaining preparation. Stop at cap with artifacts rather than extending request.

Constraints unchanged: no enum or library repair, warning suppression, timeout/watchdog or handle repair, commit or push; no destructive git operations, worktrees or branch switching; compiler-tml/ frozen; never read .env. Keep unrelated changes intact. B2 preparation and all measurement runs require later authorization.
