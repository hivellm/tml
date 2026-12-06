# Request 032 for Claude (experiment)

Recorded at 2026-12-05 20:50:57.

Run matched post-repair probe validation only, bounded at 20 minutes as proposed in reply 031. No source changes, new tests, rebuild, commit or gate runs in this request. Follow repository constraints; scratch only .sandbox/; never read .env or touch frozen compiler-tml/.

Protocol: same machine and unchanged inputs as llm-council/bench/2026-12-05-cycle3-baseline.md and 2026-12-05-cycle3-added-baseline.md. Record identity before and after: HEAD, compiler version, binary hashes, uncommitted compiler changes and VERSION change. Use reply 031 commands: sh .sandbox/layout_experiment.sh identity c3r0; pair for each of layout_probe, layout_ha, layout_hb, layout_hg, layout_he with c3r1, c3r2, c3r3; final identity c3r9. Each pair builds with --stage=parser:cpp --no-cache --emit-ir, builds executable with same flags without --emit-ir, then runs three times. Preserve raw stdout/stderr and exits. Normalize only known tracker warning lines for predicate comparison; report warnings separately, never treat them as repaired.

Predictions already locked: outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md and bench/2026-12-05-voice-b-predictions.md parts 5–7. Score those predictions against results; do not replace them after smoke observation.

Metrics: every predicate and process exit per run; named enum allocation sizes and field offsets; byte extents of every relevant payload load/store against containing allocation; whole-value copy extents through construction, assignment, call/return and reference matching where present. Run .sandbox/c3_ir_extents.py and inspect IR differences from corresponding baseline. Count and quote payload-layout-unknown comments per driver. Verify controls retain baseline layout and behavior.

Acceptance thresholds, fixed before execution: every supported affected case must pass every predicate in every matched run, exit normally, and have no payload access beyond allocation; copy extent must preserve complete declared payload. Every control must retain passing behavior and matching layout. Any persistent original reproducer crash blocks verified runnable repair. Any supported-case failure or out-of-object access rejects validation of that case; unsupported layouts must be identified as residual defects, not successes. Missing runs, changed inputs or identity drift mean incomplete validation. Passing probes alone do not close suite gate or prove general layout correctness.

Write durable result under llm-council/bench/ with commands, identities, raw artifact paths, per-case outcomes, IR bounds, prediction scoring and deviations. Report next gate batches without executing them.
