## Decision

RECOMMENDATION — Lock bounded normal-coordinator repair and matched protocol before execution. Adopt `llm-council/bench/2026-12-06-cycle7-feasibility.md` sections 3, 4 and R1–R6, and `llm-council/bench/2026-12-06-cycle7-protocol-proposal.md`, subject to corrections below. Each stage requires separate request, bounded by one hour. No execution authorized by this document alone.

Contract: preserve accepted file outcomes; retain every launched attempt separately. Abnormal attempts block suite, cache and command success even after clean retry. Status 1 is ordinary failure only when at least one accepted fail exists and every required file has an outcome. Missing required outcome after normal exit fails. Required indices exclude prefailed files; single-file attempts accept only requested index. Derive counters from dispositions; duplicate outcomes cannot inflate counts. Keep retry bounds and triggers, fail-fast triggers, W0 pacing and process layer unchanged.

Intentional fail-fast cancellation is distinct from abnormal termination: killed attempt has end `killed`, unknown status null, not an invented process failure. Preserve already accepted outcomes; unresolved selected slots are not run. Never-launched work has no fabricated attempt. Neither cancellation nor absent outcomes can produce cache or command success.

Scope excludes `--unified` integration, MCP structured fields and quiet-report changes. Track unified integration before use by any gate or promotion to default. R7/R8 and optional O1–O5 remain unauthorized.

Protocol corrections, binding over proposal:
- E7 uses observed launch membership, not assumed hardware concurrency. Require failing role to finish before slow roles complete; exercise both killed and never-launched branches. Do not require fixed killed/queued split. If scheduling violates prerequisites, classify scenario invalid, not patch failure or success.
- Compare raw status only where observed. Killed attempts retain null; absence of trace exit cannot justify zero.
- File totals, attempt/process-failure totals and JUnit synthetic cases are separate quantities. JUnit totals must equal emitted elements, not file count alone.
- E3 requires semantic equality except additive fields; durations, hashes and incidental timing are excluded.
- B1 preservation means fixture bytes and direct statuses stay identical; repaired classification must change false passes as prescribed.
- E1–E7 run three repetitions per arm. E8 runs once per listed scenario per arm. E9 checks cache-key inequality with code evidence; it is not dynamic legacy-cache migration coverage.
- Scratch artifacts belong only in `.sandbox/`; permanent test sources belong in normal source paths. Adapt proposed reporter scratch paths accordingly.

## Evidence

FACT — B1 measured shared false passes under unchanged pacing and W0: `llm-council/bench/2026-12-06-cycle6-b1-results.md`. Code findings and contract feasibility: Cycle 7 feasibility sections 2–10; findings G-225/G-226 in file 27.

FACT — Runner DLL participates in cache hash; mismatch deletes cached executables, including with `--no-cache` (feasibility section 2). Real `tests.json` must be parked before library swaps and restored byte-identical.

FACT — Independent forecasts recorded before execution in `outputs/066-cycle7-contract-predictions-{A,C,D,E,F}.md`; B forecasts in part 23 of `llm-council/bench/2026-12-05-voice-b-predictions.md`. Forecasts remain hypotheses, not acceptance criteria. Score original forecasts against results without rewriting them.

FACT — Jev step 134 supports bounded scope and cancellation distinction. No claim of measured repair correctness yet.

RECOMMENDATION — Baseline U: x1 under W0. Candidate P: x2 under W0. Same machine, executable, fixture inputs and flags; identities, routes, restoration and stop rules follow proposal. Record process status, parsed file outcomes, report fields, cache fields and command exit separately.

RECOMMENDATION — R1 measures pure-finalizer contract assertions and existing drain-test outcomes. Compare drain tests with pre-edit target on same machine and inputs; new finalizer tests use locked contract oracle, since no old finalizer exists. Require contract cases and drain tests green in three runs, as feasibility R1 specifies. Failure blocks next stage; report exact mismatch, do not weaken oracle.

RECOMMENDATION — Final matched acceptance follows proposal section 7 with corrections above: required oracle agreement in every specified repetition, valid unchanged reproduction of B1, permanent tests green, B1 bytes unchanged. Any patched false success, fabricated zero status, omitted selected file, invalid success cache entry, non-derived tally or inconsistent JUnit count rejects candidate pending design review. Harness-only discrepancy permits proposal's single revision round with matched reruns; no silent oracle edits.

## Dissent

FACT — E treats killed attempts as abnormal; C/D distinguish intentional cancellation. Selected contract preserves cancellation evidence and blocks incomplete success without assigning abnormal failure to intentional kill. Earlier E retry-absorption position not adopted; sticky abnormal attempts remain.

FACT — Scope alternatives preserved in proposals, critique and prediction outputs. B's feasibility summary records A/E preference for unified refusal and F preference for integration, versus bounded deferral allowed by C/D. These are not erased by scope choice.

## Risks

HYPOTHESIS — Fixture success may not generalize to real test programs, concurrent noisy producers or external report consumers. Unified false-success paths and MCP structured-status gap remain outside repair. Process status API failure is not repaired here.

RECOMMENDATION — No historical gate clears from these fixtures. Enum acceptance, W0 validation and caught heap-corruption concerns remain open. No commit, push, version bump, subsystem retirement or gate relaxation.

## What would change this decision

RECOMMENDATION — Stop for incompatible code facts, protected-scope changes, invalid fixture routing, identity/restoration failures or unmet timing budget. Return exact blocker and smallest next request. Do not expand scope implicitly.

## Next step

RECOMMENDATION — Request R1 only: pure finalizer, permanent unit tests and necessary CMake wiring; baseline drain run before edits, permitted build, then three test repetitions. Preserve unrelated work. Build only through `scripts\build.bat`; no temporary directories, worktrees, repository copies or destructive git operations. Do not read `.env`; `compiler-tml/` stays frozen.