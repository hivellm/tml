**RECOMMENDATION:** Proceed with bounded, blocker-first B1 and B2 rather than stop on code evidence alone. Separate preparation from execution, preserve acceptance contract, and authorize no classification repairs or C/D work. **HYPOTHESIS:** B1 will confirm shared false passes, blocking production acceptance without establishing W0 regression.

## Independent predictions

**HYPOTHESIS:** Probabilities below are subjective preregistrations, not measured frequencies. B1 outcome probabilities are conditional on valid identities, unchanged cached children, no unexpected compilation, and successful parsed-duration control. “All arms” means O, old, and W0 across every scheduled run.

| Predicted event | Probability |
|---|---:|
| B1 route and parser controls remain valid throughout scheduled runs. | 95% |
| `g217_exit3` falsely passes in all arms. | 99% |
| `retry_exit3` falsely passes in all arms. | 98% |
| `silent_exit0` falsely passes in all arms. | 99% |
| `unresolved_exit3` reports crash with exact prescribed error in every arm and run. | 97% |
| At least one W0-only reported-outcome mismatch occurs against consistent O/old outcomes. | 3% |
| B2 passes all smoke gates across all three direct runs. | 85% |

**HYPOTHESIS:** B2 probability includes successful production of valid test binary and source/dispatcher-derived oracle, with tracker enabled. Invalid setup is not smoke success; it leaves prediction unconfirmed rather than establishing runtime failure.

**FACT:** Code evidence supports high confidence in shared false passes: whole-file completion can bypass nonzero status after all results arrive; retry completion likewise ignores status once result event exists; silent exit zero becomes pass. Sources: `2026-12-06-cycle6-feasibility.md`, §1, G-217 and G-220.

**FACT:** B2 has stronger uncertainty because tracker output and payload/event ordering remain unmeasured. Source: `2026-12-06-cycle6-feasibility.md`, §6.

## Expected B1 results

**HYPOTHESIS:** Every valid run will produce following results. Expected values derive from role definitions and coordinator branches, not prior execution. Sources: `2026-12-06-cycle6-protocol-proposal.md`, §1.2; `2026-12-06-cycle6-feasibility.md`, §1.

| Role | Expected reported outcome | Event duration | Retry expectation |
|---|---|---:|---|
| `g217_ok` | Pass. | 1000 | None. |
| `g217_exit3` | False pass despite child exit 3. | 1000 | None. |
| `retry_ok` | Pass after retry. | 1000 | Once. |
| `retry_exit3` | False pass after retry exits 3. | 1000 | Once. |
| `silent_exit0` | False pass without outcome event. | 0 | None. |
| `unresolved_exit3` | Crash with exact error described below. | No pass event. | None. |

**HYPOTHESIS:** Exact error for `unresolved_exit3` will equal `[X003] CRASH: ` followed by complete prescribed `ERR1`, `ERR2`, and `TAIL_ERR` bytes, including specified line endings and unterminated tail. JSON escaping must be decoded before comparison. Sources for expected construction: `2026-12-06-cycle6-protocol-proposal.md`, §1.2; `2026-12-06-cycle6-feasibility.md`, §§1, 10.

**HYPOTHESIS:** Traced old/W0 launches will show role-defined raw statuses: exit 0 for `g217_ok` and `silent_exit0`; exit 3 for `g217_exit3` and `unresolved_exit3`; initial exit 3 for both retry roles, followed by exit 0 for `retry_ok` and exit 3 for `retry_exit3`. Source for specified child behavior: `2026-12-06-cycle6-protocol-proposal.md`, §1.2.

**FACT:** O lacks trace and serves as classification reference only. Raw child status must not be inferred from O’s passing report. Sources: `2026-12-06-cycle6-protocol-proposal.md`, §0; `2026-12-06-cycle6-feasibility.md`, §10.

**RECOMMENDATION:** Record retry counts with evidence source explicit. Use trace where available; do not silently treat O report as equivalent raw launch evidence.

## Falsification rules

**HYPOTHESIS:** Route/parser prediction fails if any scheduled run lacks required identities or cache-route evidence, compiles unexpectedly, or reports `g217_ok` duration other than 1000. Such failure makes affected comparison inconclusive, not evidence for or against W0 outcome behavior. Expected route and duration sources: `2026-12-06-cycle6-protocol-proposal.md`, §1.3; `2026-12-06-cycle6-feasibility.md`, §1.

**HYPOTHESIS:** Each universal false-pass prediction is falsified by any valid scheduled run where corresponding role does not report pass. Missing report falsifies predicted report pattern but remains acceptance blocker, not successful rejection of false success.

**HYPOTHESIS:** Exact-crash prediction is falsified by any valid `unresolved_exit3` result with wrong classification, missing result, or any difference in decoded error string.

**HYPOTHESIS:** Expected absence of W0-only mismatch is falsified by any valid W0 outcome differing from consistent O/old results for same role. Duration, retry, and raw-status differences must also be reported separately; they must not disappear inside aggregate pass counts.

**HYPOTHESIS:** B2 all-gates prediction is falsified by any valid direct run with nonzero exit, any stderr byte, or stdout differing from independently derived sequence outside permitted duration fields. Expected sequence and smoke requirements come from `2026-12-06-cycle6-protocol-proposal.md`, §2.

## Preparation and execution

**RECOMMENDATION:** Use separate bounded requests:

1. Prepare B1 fixtures, oracle, driver, identity manifest, and restoration procedure. Build only through `scripts\build.bat`. Run fixture target’s ordinary tests, but do not start B1 measurement matrix. Stop with artifacts if preparation reaches request limit.
2. Execute B1 only: original O three times, then matched x1 old/W0 three times each in prescribed interleaving. Keep six child binaries and inputs identical. Restore recorded artifacts and report controls, per-role outcomes, durations, retries, traced statuses, and diagnostic byte counts/FNV.
3. Prepare B2 source, independently derived byte oracle, and direct-run capture driver in separate request. Keep tracker enabled and preserve specified source constraints.
4. Execute B2 setup and three direct smoke runs in separate request. Any stderr stops design immediately; do not suppress output, change tracker, or repair libraries.

**RECOMMENDATION:** Keep each request within one hour, including restoration. Preparation completion is not execution approval for C/D. B1-confirmed blockers do not authorize repair.

**FACT:** B1 deliberately substitutes synthetic cached child executables while exercising actual coordinator. It therefore differs from normal TML compilation path. Sources: `2026-12-06-cycle6-protocol-proposal.md`, §§1.1–1.3; `2026-12-06-cycle6-feasibility.md`, §§2–3.

**RECOMMENDATION:** Accept that difference for B1 because experiment isolates coordinator classification using controlled child behavior. Do not claim compiler, dispatcher generation, or ordinary TML execution validation from synthetic roles.

**FACT:** B2 smoke runs compiled TML child directly rather than through coordinator. Source: `2026-12-06-cycle6-protocol-proposal.md`, §2.

**RECOMMENDATION:** Treat B2 as producer qualification only. It can establish exact direct-process stdout and clean stderr, not coordinator capture correctness or permanent regression completeness.

## Decision boundary

**RECOMMENDATION:** No fatal protocol defect warrants stopping before bounded execution under judge’s locked reading. Do not reopen completed proposal or cross-critique.

**FACT:** Acceptance contract rejects missing outcomes and incorrect statuses; existing gates also forbid treating changed-binary validation as supplied by x1 measurements. Sources: `12-next-cycle-plan.md`, “Validation contract to lock before execution”; `2026-12-06-cycle6-feasibility.md`, §11.

**RECOMMENDATION:** Any false pass or missing outcome blocks production acceptance. Matching defect across O, old, and W0 establishes shared blocker, not W0-caused regression. Preserve current repair scope: record blocker and required future authorization; do not fix it inside B1/B2.

**RECOMMENDATION:** Claim neither exact captured-byte equality nor confirmed-live concurrency from B1. Byte counts and FNV remain diagnostics. B2 exact-byte result applies only to direct runs.

**HYPOTHESIS:** Valid B1 results showing all bad-status roles rejected, silent outcome rejected, and no missing results would overturn predicted shared classification blocker. Valid W0-only mismatch would change position from “shared blocker, causation unproven” to “candidate-specific adverse evidence.” Clean B2 smoke would remove producer-warning concern for this fixture only; any stderr would end this producer design without repair.
