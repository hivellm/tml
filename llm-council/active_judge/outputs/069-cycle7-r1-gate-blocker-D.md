**RECOMMENDATION — Keep R1 blocked; do not authorize R2. Choose blocked closure: available evidence cannot identify historical cause, and another quiet-run batch cannot satisfy failed gate retroactively.**

### Evidence and disagreement

**FACT —** Initial patched batch failed drain timing checks in two of three runs. Later alternation and later consecutive runs passed. Source: `2026-12-06-cycle7-r1-results.md`, §§1, 4, 7. Attachments supply section references, not finding IDs; citations below use those sections.

**FACT —** Recorded failures were:
- `ProcessDrainTiming.Both256KiBUnder600Ms`: 702 ms against 600 ms.
- `ProcessDrainFunctional.FiniteDescendantTailIsCaptured`: 4,103 ms against 1,800 ms.
- `ProcessDrainFunctional.EightChildrenTwoNoisySixQuiet`: quiet-child completion observations of 757, 788 and 959 ms against 600 ms.

Source: `2026-12-06-cycle7-r1-results.md`, §4.

**FACT —** Lock requires contract cases and drain tests green in three runs, explicitly makes failure block next stage, and forbids weakening oracle. Source: `15-cycle7-accounting-protocol-lock.md`, “Evidence,” R1 requirement.

**RECOMMENDATION —** Reject results §9’s suggestion to treat H1 as established cause or proceed toward R2. Preserve original failures in verdict alongside later passes. Contract success and timing-gate failure remain separate findings.

### What evidence does not establish

**FACT —** Processor samples were taken after initial batch, not alongside its individual failing intervals. Baseline/candidate alternation happened later. Source: `2026-12-06-cycle7-r1-results.md`, §4.

**HYPOTHESIS —** Shared machine contention caused failures independently of candidate changes.

**HYPOTHESIS —** Candidate executable had state-dependent sensitivity, including possible first-launch scanning. Shared contention and candidate sensitivity could coexist.

**FACT —** Results explicitly leave load versus first-launch scanning unseparated. Candidate executable changed; coordinator does not yet call finalizer. Sources: `2026-12-06-cycle7-r1-results.md`, §§3, 5, 8.

**HYPOTHESIS —** Lack of finalizer calls reduces plausibility of direct accounting execution causing drain delays, but does not exclude executable-level sensitivity.

### Exact missing evidence

**RECOMMENDATION —** Record these unresolved requirements rather than manufacture causal closure:

- Contemporaneous pre-edit baseline measurements during failing machine state, using same fixture inputs, W0 setting, launch route and flags.
- Interval-aligned evidence locating delay in child execution, process scheduling, launch/scanning, or parent observation.
- Evidence distinguishing shared slowdown from candidate-specific sensitivity under matched conditions.
- Explicit judge decision on subsequent gate disposition. Diagnostic passes cannot silently replace original failed batch.

**FACT —** Available same-machine baseline is `.sandbox/c7_fixture_before_r1.exe`, recorded SHA-256 prefix `e248d91e`; candidate is `build/debug/bin/tml_process_tests.exe`, prefix `2ede8939`. W0 setting is `TML_EXPERIMENT_POLL_ARM=w0`; drain fixture bytes remained unchanged. Source: `2026-12-06-cycle7-r1-results.md`, §§4–5.

**RECOMMENDATION —** Any separately requested comparison must verify full identities and recover exact original invocation and child-role inputs from saved artifacts before execution. Supplied report does not expose every invocation argument. Retain existing assertions, thresholds above, raw process statuses, per-test durations, child completion observations and whole-run duration. Do not add CPU-load acceptance threshold.

### Why no new timing experiment now

**HYPOTHESIS —** Fixed alternating runs could detect *present-condition* candidate sensitivity if asymmetric failures recur. Shared failures could show baseline also fails under present conditions. Neither outcome would uniquely explain original failures without historical-state evidence; all-green outcomes would discriminate neither explanation.

**RECOMMENDATION —** Do not spend another hour collecting passes without causal discriminator. Strongest limitation is absent historical control, not insufficient later repetition. Synthetic load would test sensitivity to that chosen load, not establish equivalence to historical load.

**HYPOTHESIS — Prediction before any further execution:** Another batch could have zero timing violations while historical cause remains unresolved. That prediction’s observational component is wrong if any violation occurs; zero violations still would not clear original gate. No new batch is recommended.

**RECOMMENDATION —** Change position if retained artifacts contain contemporaneous baseline/control evidence omitted from report, or a separately authorized bounded experiment supplies reproducible candidate-specific or shared-state failure evidence. Such evidence could justify targeted repair or further diagnosis—not erase original failures.

**RECOMMENDATION — Final verdict:** R1 contract assertions passed; initial required drain batch failed; historical cause unresolved; R1 blocked; R2 unauthorized.
