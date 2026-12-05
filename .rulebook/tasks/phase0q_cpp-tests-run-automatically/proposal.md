# Proposal: phase0q_cpp-tests-run-automatically

## Why
Nothing runs the compiler's C++ tests. The pre-push hook skips them when the test program is missing and reports success (December 2026 review, G-102); the test program itself has not built since March 2026 (G-100, G-101). The 25 manifest-reader tests added in v0.3.91 pass and are run by hand only.

## What Changes
The pre-push hook builds and runs the standalone C++ test targets that exist, and a check that is skipped is reported as skipped, never as passed. The state of the large test program is measured and written down; repairing it is not part of this task. Hosted runs on GitHub stay a decision of the owner (`llm-council/active_judge/docs/owner-pending-automated-gate.md`).

## Impact
- Affected specs: none
- Affected code: scripts/setup-hooks.sh, scripts/setup-hooks.bat, the installed hooks, compiler/CMakeLists.txt (tests section)
- Breaking change: NO
- User benefit: A regression in the manifest reader is caught before it is pushed, and a skipped check can no longer look like a passed one
