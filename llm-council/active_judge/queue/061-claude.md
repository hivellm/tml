# Request 061 for Claude (experiment)

Recorded at 2026-12-06 06:11:39.

Execute B1 only, using locked protocol in llm-council/bench/2026-12-06-cycle6-protocol-proposal.md and prepared driver/oracle in llm-council/bench/2026-12-06-cycle6-b1-preparation.md (reply 060). Authorization token: auth=061. Cap: one hour wall-clock, including restoration. No new build or source change required.

Baseline and order: same Windows machine, same six fixture roles and oracle, recorded b0 libraries for O three runs; then recorded x1 libraries, old 1, w0 1, old 2, w0 2, old 3, w0 3. Use prepared commands and identity guards. Corrected library paths documented in 060 apply; do not silently change any other protocol detail.

Measure each role's reported outcome, duration, retry count, crash text and available trace stream lengths/hashes against frozen oracle. Preserve raw reports, traces, commands, exit statuses and identities. Distinguish correct semantic outcomes from code-predicted outcomes. Valid route requires g217_ok passed with duration 1000 and all prepared route guards satisfied. Stop on S1 or other locked safety/validity stop; report incomplete evidence, not pass.

Locked interpretation: any false pass blocks production acceptance. False passes shared by O, old and W0 establish baseline classification defect, not W0 regression. Any W0-only mismatch fails equivalence and requires explanation before further work. Missing result never passes. Trace lengths/hashes alone cannot prove exact captured bytes; B1 cannot establish programs alive concurrently. Do not extend conclusions beyond measured predicates.

Predictions already frozen in outputs/059-cycle6-blocker-predictions-{A,C,D,E,F}.md and part 22 of llm-council/bench/2026-12-05-voice-b-predictions.md. Score B1 statements as originally written; leave B2 and later predictions unscored. Separate preparation checks of reply 060 from B1 measurements.

Restore b0 libraries, tests.json and cache state through prepared guarded restore, even on stop. Record before/after manifests and all deviations. No B2, C, D, cleanup of experimental production code, classification repair, enum/library edits, warning suppression, timeout/watchdog or handle repair. No commit or push; no destructive git operations, repository copies, worktrees or temporary directories. Scratch only .sandbox/; compiler-tml/ frozen; never read .env. Return results with fact/hypothesis/recommendation labels and exact remaining blocker.
