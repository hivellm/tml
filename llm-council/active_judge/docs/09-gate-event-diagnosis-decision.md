# Cycle 4: bounded gate-event diagnosis

## Decision

**Recommendation:** Close diagnosis with both historical events **unresolved**: `intern/basic` runner failure and program termination in batch D. Neither event is established as repair-sensitive. Keep enum acceptance gate open; keep enum patch and regression tests uncommitted and task unvalidated.

**Recommendation:** Next code work targets runner pipe draining, not enum layout, library faults, watchdog semantics or timeout limits. This is next-cycle work; no product change authorized inside this diagnosis cycle.

## Evidence

**Fact — request 044**, `llm-council/bench/2026-12-06-cycle4-drain-experiment.md`: unchanged intern executable produced no exit 99 in 30 prompt-drain runs, versus 15 in 30 delayed-drain runs. Actual cached runner reported timeouts in 20 of 30 trials without rebuilding. Fresh linking is therefore not necessary for reproduction.

**Fact — same source:** intern held-reader arm produced 6 timeouts in 10 runs, below preregistered requirement of 8. Locked composite sufficiency threshold was not met. Strong drain association does not replace that threshold.

**Fact — same source:** msgpack held-reader arm produced 20 terminations in 20 trials with 250 ms hold, versus none in 20 with 50 ms hold. Tested artifact was not historical batch D artifact. Mechanism sufficiency on this artifact does not establish historical attribution.

**Fact — same source:** Windows checks established blocking flush behavior, pipe capacity and event coalescence. Slow passing runs lacked timeout lines despite exceeding configured function limit. Exact watchdog signal sequence remains unmeasured.

**Fact — Jev, step 91 recorded answer:** probability assigned to both-unresolved option was 0.98; drain-first option 0.83; runner-contribution claim 0.89; H12-proven claim 0.05; gate-clearance claim 0.02. These are judgments, not measured failure frequencies.

## Dissent

**Hypothesis — C and D:** merged watchdog start signals may leave later test functions unwatched. Preserve hypothesis; no trace proves it. **B correction:** this could explain slow passes without enforcement, not by itself timeout endings.

**Fact — request 044 prediction scoring:** A's exact-arm predictions used misunderstood units; do not count them as successful or failed predictions of executed arm.

**Recommendation — B:** continuous stdout/stderr draining should precede broader watchdog work. Adopt scope, not claim that either historical event is now explained. Jev retains watchdog-trace-first as alternative with probability 0.12.

## Risks

**Hypothesis:** drain repair may remove observed intern timeouts while leaving watchdog race and library memory faults intact. Passing after caught heap corruption remains invalid acceptance evidence.

**Fact — compiled state, facts 42 and 46:** memory-error diagnostics occur in these programs. Reducing diagnostic output would confound diagnosis and is outside scope.

**Recommendation:** do not infer enum correctness from runner improvement. Missing outcomes remain missing, not passes. Preserve existing whole-group repeat requirement and unresolved historical-event accounting.

## What would change this decision

**Recommendation:** require measured runner-drain intervention on retained executable and same machine, preserving output, status and limits. Record protocol and independent predictions before execution. Historical attribution requires matching artifact evidence or explicit account of remaining identity gap; success on replacement artifact alone cannot close batch D event.

**Recommendation:** trace watchdog signal order only if drain intervention leaves discriminating uncertainty or enforcement needs separate repair. No retrospective relaxation of request 044 thresholds.

## Next step

**Recommendation — concrete next code request for B, next cycle:** make bounded runner-only change in `compiler/src/testing/testing_process.cpp` and/or `compiler/src/testing/testing_coordinator.cpp` so stdout and stderr drain promptly without sleep per pipe-fill, neither stream starves, and final buffered output survives process exit. Preserve raw exit status and captured diagnostics for exit 99. Add focused regression coverage. Preserve test grouping, limits, library output and enum patch unchanged.

Before execution, lock same-machine retained-executable comparison, output/status checks, independent predictions and stopping thresholds. Use `scripts\build.bat` only; scratch files only in `.sandbox/`; no destructive git operations, repository copies, frozen `compiler-tml/` work, commits or pushes. Each experiment must fit within one hour. Next-cycle plan specifies validation scope; this document does not claim repair has run.
