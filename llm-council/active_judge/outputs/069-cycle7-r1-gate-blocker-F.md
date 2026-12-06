R1 gate stays blocked. Initial W0 drain set failed two of three repetitions; later green runs do not erase those failures. Cheapest diagnostic can bound cause, not clear gate or authorize R2.

**FACT** — Lock requires R1 contract cases and drain tests green in three runs; failure blocks next stage and must report exact mismatch without weakening oracle. `15-cycle7-accounting-protocol-lock.md`, Decision/Evidence, R1.

**FACT** — R1 contract tests passed in all ten included runs. First W0 drain set failed two of three runs: `Both256KiBUnder600Ms` at 702 ms; descendant tail at 4,103 ms against 1,800 ms; three quiet-child observations at 757, 788, and 959 ms against 600 ms. `2026-12-06-cycle7-r1-results.md`, §§1, 4.

**FACT** — Later W0 runs passed, including three consecutive 55/55 runs. Those runs came after recorded failures. `2026-12-06-cycle7-r1-results.md`, §§1, 4, 7.

**FACT** — New finalizer has no coordinator caller yet. It cannot execute during drain test behavior through production coordinator wiring. `2026-12-06-cycle7-r1-results.md`, §3; `compiler/src/testing/testing_outcome.cpp`, header comment.

**FACT** — Test executable changed from `e248d91e` before R1 to `2ede8939` after R1. Saved pre-R1 executable exists at `.sandbox/c7_fixture_before_r1.exe`. `2026-12-06-cycle7-r1-results.md`, §5.

**HYPOTHESIS** — Failures came from external machine state, fresh-executable scanning, or another time-varying condition. New finalizer logic itself lacks an execution path into drain behavior, but changed executable layout or launch treatment could still matter.

**RECOMMENDATION** — Keep verdict: **R1 blocked; R2 remains unauthorized.** Preserve first-set failures verbatim in R1 record. Missing evidence: bounded matched evidence distinguishing saved pre-R1 executable from rebuilt post-R1 executable under near-identical conditions. This diagnostic does not satisfy original three-green gate and cannot turn R1 green.

**RECOMMENDATION** — Run one bounded diagnostic only. No rebuild, source edit, cache edit, retry-until-green, load threshold, or R2 work.

1. Use fixed inputs:
   ```bat
   set TML_EXPERIMENT_POLL_ARM=w0
   set TML_EXPERIMENT_POLL_ARM
   .sandbox\c7_fixture_before_r1.exe --gtest_filter=ProcessDrain*
   build\debug\bin\tml_process_tests.exe --gtest_filter=ProcessDrain*
   ```
   Run from project root. Save each stdout, stderr, exit status, start/end time, and process identity under `.sandbox/`.

2. Run three balanced `before, after, after, before` cycles. This gives six runs per executable and avoids one fixed executable order. Do not rerun any individual failed case.

3. Before each launch, record same CPU-busy sample method used in R1. Record CPU only as context. No CPU percentage decides validity or success.

4. For every run, record:
   - gtest pass/fail and exit status;
   - each named timing assertion result;
   - whole-run elapsed time;
   - child end-after-launch durations for `Both256KiBUnder600Ms`, `FiniteDescendantTailIsCaptured`, and `EightChildrenTwoNoisySixQuiet`;
   - executable SHA-256 and command line.

**RECOMMENDATION** — Fixed diagnostic thresholds:
- Timing failures use existing oracle only: 600 ms for `Both256KiBUnder600Ms` and quiet children; 1,800 ms for descendant tail. No new load or duration threshold.
- Patch-sensitive evidence requires at least one adjacent within-cycle discordance where post-R1 fails a named original bound and its immediately adjacent pre-R1 run passes that same bound.
- Machine-state evidence requires at least one adjacent within-cycle concordant failure where both executables fail same named bound, or failure switches executable with cycle order rather than remaining post-R1-only.
- All other outcomes are **inconclusive**. Inconclusive is not green and does not authorize R2.

**PREDICTION** — Zero original R1 failures will be cleared by this diagnostic. Result proves prediction wrong only if judge changes lock to allow later or diagnostic runs to erase recorded first-set failures.

**HYPOTHESIS** — Diagnostic will likely be inconclusive on unique cause. Sequential runs cannot hold Windows scheduler load, antivirus activity, file-system scanning, or other work constant.

**RECOMMENDATION** — Do not claim this separates patch sensitivity from machine-state effects conclusively. It can reject strong claims: repeated post-R1-only failures across balanced order support executable sensitivity; failures shared by both executables support state sensitivity. It cannot reproduce historical load, nor prove either cause from later green runs.

**Strongest limitation** — Saved pre-R1 and post-R1 executables run at different moments. External state can change between adjacent launches. Without controlled historical workload reproduction, no one-hour same-machine experiment can fully identify causality. Reproducing arbitrary load would violate request’s no arbitrary load threshold and still would not recreate original state.

**Evidence changing position** — A traced call from drain tests into `finalize_attempt`, a pre-R1/post-R1 binary difference beyond R1 test linkage, invalid saved-binary identity, or balanced diagnostic showing repeated post-R1-only bound failures would require design review before R2. Repeated green runs alone would not change blocked status.
