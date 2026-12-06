**RECOMMENDATION — Keep R1 blocked and R2 unauthorized; authorize only fixed, matched diagnostic of failed drain cases.** Diagnostic may detect present patch sensitivity, but cannot explain historical failures conclusively without contemporaneous baseline measurements. Later green runs must remain diagnostic evidence, not replacement gate results.

### Evidence and limits

Attachments provide section locators rather than finding IDs; citations below use those locators.

- **FACT —** Lock requires contract cases and drain tests green in three runs; failure blocks next stage. It provides no quiet-machine exception. Source: `15-cycle7-accounting-protocol-lock.md`, Decision, R1 paragraph.
- **FACT —** Contract tests passed all ten runs containing them. Initial post-build drain set failed in two runs; later alternations and consecutive runs passed. Source: `2026-12-06-cycle7-r1-results.md`, §§1, 4.
- **FACT —** Original failures were:
  - `ProcessDrainTiming.Both256KiBUnder600Ms`: 702 ms against 600 ms.
  - `ProcessDrainFunctional.FiniteDescendantTailIsCaptured`: 4,103 ms against 1,800 ms.
  - `ProcessDrainFunctional.EightChildrenTwoNoisySixQuiet`: quiet-child completion observations of 757, 788 and 959 ms against 600 ms.  
  Source: results, §4.
- **FACT —** CPU samples were collected after initial failing set, not concurrently with individual failures. Reported child runtimes also increased substantially during that set. Source: results, §4.
- **FACT —** Preserved pre-R1 executable and candidate have recorded identities; later alternation passed both arms. Source: results, §§4–5.
- **FACT —** Finalizer remains unwired to coordinator. Source: results, §3; `compiler/src/testing/testing_outcome.cpp`, module comment.
- **HYPOTHESIS —** Machine-state effects contributed to failures. Existing evidence supports this explanation but does not establish exclusive cause.
- **HYPOTHESIS —** Candidate might be more sensitive to scheduling, executable layout, or first-launch conditions despite no drain-test call into finalizer. Unwired code alone does not exclude executable-level sensitivity.
- **RECOMMENDATION —** Do not adopt results §8’s H1 as established cause, or §9’s suggestion of additional quiet runs as gate repair.

### Cheapest bounded diagnostic

**RECOMMENDATION —** Request one fixed matched experiment, without edits, rebuilds, induced load, or waiting for chosen CPU utilization. Its question is narrow: **Does either executable show repeatable failure on original failed cases under machine conditions available now?**

Diagnostic deliberately filters existing native drain tests. It does **not** exercise `tml test`, installed compiler, or user-program build path. This scope is justified only for investigating observed native-test timing failures; it supplies no coordinator-integration or user-program acceptance evidence.

**RECOMMENDATION — Execute this fixed protocol:**

1. **Verify identities before execution.** Use baseline `.sandbox/c7_fixture_before_r1.exe`, recorded SHA-256 prefix `e248d91e`, and candidate `build/debug/bin/tml_process_tests.exe`, prefix `2ede8939`. Check full hashes against preserved identity records, not prefixes alone. Stop on mismatch. Sources for expected identities: results, §5.

2. **Use identical inputs.** Run from project root, with `TML_EXPERIMENT_POLL_ARM=w0`, identical remaining environment and identical flags:
   ```text
   --gtest_filter=ProcessDrainTiming.Both256KiBUnder600Ms:ProcessDrainFunctional.FiniteDescendantTailIsCaptured:ProcessDrainFunctional.EightChildrenTwoNoisySixQuiet
   ```
   Confirm both executables enumerate exactly those cases before timed execution. Stop if test names, fixture inputs, or assertion thresholds differ. Preserve existing fixture bytes.

3. **Run fixed order.** Define `U` as preserved baseline and `P` as candidate. Execute:
   ```text
   U P P U P U U P
   ```
   This proposed design gives four launches per arm and balances arm position within adjacent pairs. Run serially, without discretionary pauses, warmups, omitted results, or extra retries. Do not stop background work or introduce synthetic load.

4. **Record every launch.** Save command, executable hash, environment, start/end timestamps, process exit, complete output, per-case duration, each existing child-completion measurement, and each failed assertion. Store artifacts only under `.sandbox/`. Record system CPU utilization and process CPU time across launches if existing tooling supports this without source changes. Keep measurement method identical for both arms; record unavailable metrics as missing.

5. **Apply unchanged thresholds.** Use existing assertions: 600 ms for `Both256KiBUnder600Ms`, 1,800 ms for descendant completion, and 600 ms for quiet-child completion. These values come from results §4. Preserve all other assertions unchanged. Use no CPU-utilization acceptance threshold and no newly invented duration-ratio cutoff.

6. **End after fixed schedule.** Retain every result, including measurement errors. If experiment reaches one-hour request limit, stop and classify it incomplete. Do not rebuild, modify runtime code, or extend into R2.

### Prediction and interpretation

**HYPOTHESIS — Pre-execution prediction:** Both arms will have **zero assertion failures across their four scheduled launches**. Any assertion failure in either arm disproves this prediction. This is forecast, not acceptance criterion.

**RECOMMENDATION — Interpret outcomes narrowly:**

| Observed result | Permitted conclusion |
|---|---|
| Both arms pass throughout | Current conditions did not reproduce failures; historical cause remains unresolved. |
| Both arms fail | Failure is not exclusive to candidate in this experiment; common environmental or fixture causes remain plausible. |
| Candidate fails while baseline passes | Candidate sensitivity deserves further investigation; this sequence alone does not prove patch causation. |
| Baseline fails while candidate passes | Failure is not exclusive to candidate; candidate immunity is not established. |
| Failures cluster in adjacent launches across arms | Temporal machine-state explanation gains support, without proving it. |

**RECOMMENDATION —** Report raw assertion outcomes and timing values, not merely arm averages. Make no statistical-significance claim from this bounded sequence.

### Strongest limitation

**HYPOTHESIS —** Historical machine state may no longer exist, and original first-launch conditions may be unrecoverable with preserved executables. Repeated launches cannot recreate those conditions by themselves.

**RECOMMENDATION —** Explicitly answer causal question **no**: this evidence cannot conclusively separate patch sensitivity from machine-state effects without reproducing relevant conditions or obtaining stronger contemporaneous observations. Interleaving reduces simple order confounding; it does not eliminate transient load, executable-specific scanning, or interactions between patch and machine state. Aggregate CPU measurements cannot establish why individual children missed deadlines.

**RECOMMENDATION —** Do not add arbitrary synthetic load. Without evidence identifying relevant historical resource pressure, induced load could test different mechanism and produce misleading confidence.

### Verdict and evidence that would change it

**RECOMMENDATION —** Preserve verdict as: **R1 contract tests passed; initial required drain set failed; R1 gate remains blocked; R2 remains unauthorized.** Keep original failures attached even if diagnostic is entirely green.

**RECOMMENDATION —** Candidate-only failures recurring under matched observations would change position toward patch sensitivity. Failures shared by baseline and candidate, accompanied by matching child-runtime inflation, would strengthen common machine-state explanation. Neither result alone authorizes next stage.

**RECOMMENDATION —** If judge requires diagnostic that *resolves historical attribution*, choose blocked closure instead; no proposed inexpensive rerun can guarantee that separation. Exact missing evidence is baseline behavior during original failing conditions, concurrent per-child scheduling/resource observations, and evidence distinguishing shared environmental slowdown from candidate-specific sensitivity.

**RECOMMENDATION —** Unblocking requires separate explicit gate disposition consistent with lock, supported by evidence—not retrospective replacement of failed set with later green runs.
