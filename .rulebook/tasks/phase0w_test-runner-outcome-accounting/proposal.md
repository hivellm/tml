# Proposal: phase0w_test-runner-outcome-accounting

## Why
Measured on 2026-12-06 (council Cycle 6, stage B1, nine valid runs of the real runner): `tml test` counts a test program as passed when it reports every result and then ends with a non-zero status (G-217, whole-file and one-test forms) and when it reports nothing and ends with 0 (G-220); the JSON report gives exit code 0 even for a crash (G-221). The same happens with the binaries of record, so it predates the pacing change of phase0z, and under the council's locked rule (a false pass blocks acceptance) phase0z cannot be accepted until the runner's outcome accounting is right. Decision: llm-council/active_judge/docs/13-w0-validation-blocked-decision.md; plan: 14-next-cycle-plan.md.

## What Changes
Council Cycle 7: the smallest isolated change to the test runner's outcome accounting (compiler/src/testing/testing_coordinator.cpp and what it needs) so that a program that ends abnormally or reports no outcome is never counted as passed, results already reported are kept without hiding the abnormal end, and the report carries the program's real exit status. The W0 pacing change, the enum patch, libraries, warnings, time limits, the watchdog and handle lifetime are not touched. Validated against the unchanged runner on the same machine with the six fixture roles of Cycle 6 (stage B1) and any case needed to separate candidate fixes; uncommitted until the council accepts it.

## Impact
- Affected specs: none
- Affected code: none
- Breaking change: NO
- User benefit: none
