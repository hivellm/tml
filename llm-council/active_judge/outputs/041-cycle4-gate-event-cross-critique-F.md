**RECOMMENDATION:** Keep both events unresolved. Historical exit 99 is inferred, not measured; known msgpack corruption is separate from unexplained termination.

**RECOMMENDATION:** Cheapest protocol: inspect feasibility first; then run retained-binary direct versus runner-faithful surrogate with raw capture; use actual cached runner only if B proves same executable hash and can preserve raw child status/output. Do not rebuild or instrument first.

## Corrections

**FACT — file 18, §§3.1, 3.3, 5:** Historical runner text maps to exit code 99 only through runner synthesis. Raw child exit status and child stderr were not retained. Claims that both historical events were “true watchdog fires” overstate record.

**FACT — file 18, §3.1:** Runtime has identified `TerminateProcess(..., 99)` watchdog path. This makes watchdog termination plausible if historical child status was 99. It does not measure status for either historical run.

**FACT — file 18, §§1.1, 2, 5:** `std_intern.exe` retained from repeat 3 is described as file ended in that repeat’s first run, then directly tested. This is retained historical-event binary for intern.

**FACT — file 18, §§2, 6:** Retained `std_msgpack.exe` came from added run, not repaired-D batch where timeout text appeared. It is not byte-identical historical-event artifact.

**FACT — file 18, §§1.2, 2, 4:** Msgpack corruption recurs in isolated runs and direct runs. Watchdog-like termination does not recur in those listed runs. This disproves neither corruption involvement nor watchdog race; it shows corruption alone was insufficient in observed samples.

**FACT — file 18, §§5–6:** Reference binary was not retained. Repair changes codegen, while runner/runtime sources were same. Repair sensitivity remains unmeasured. Any claim excluding repair sensitivity is unsupported.

## E event-protocol claim

**RECOMMENDATION:** Reject E claim that quoted event code excludes watchdog race or proves genuine current-test wall-clock duration above 100 ms.

**FACT — file 18, §3.1:** Watchdog consumes `g_wd_start_event`, then waits up to `g_wd_timeout_ms` for `g_wd_done_event`. `tml_run_with_timeout` writes shared globals and signals events without shown synchronization or invocation identity.

**HYPOTHESIS:** A `WAIT_TIMEOUT` proves only this watchdog thread did not observe a matching done signal during its timed wait. It does not, from shown code alone, prove elapsed time from current invocation’s arm to current invocation’s completion exceeded 100 ms.

**HYPOTHESIS:** Auto-reset behavior may make many ordinary ordering cases safe: a done signal already set before wait can satisfy wait immediately. That does not establish all cross-invocation, cancellation, shared-global visibility, or event-association cases impossible. Trace needed.

**FACT — file 18, §3.1:** `tml_watchdog_cancel` may signal done on panic or caught crash. Msgpack executes caught heap-corruption paths. This makes cancellation/event ordering relevant, not excluded.

**RECOMMENDATION:** Distinguish:
- Process lifetime: launch/resume through exit observation.
- Armed interval: arm signal through matching done/cancel or watchdog timeout.
- Test-function execution: entry through return/crash handling.

Runner’s saved duration is process-lifetime-like coordinator timing, not armed interval or function duration. **FACT — file 18, §3.3.**

## Experiment family critiques

### Preserved-binary direct versus runner surrogate

**RECOMMENDATION:** This is best first experiment. Same child bytes removes generated-binary difference.

**FACT — file 18, §2.1:** Direct and runner starts differ in parent, suspended creation, job object, pipe handling, `PATH`, concurrent programs, executable freshness, and compiler presence. No prior experiment isolated one difference.

**RECOMMENDATION:** Strongest objection: surrogate is not actual runner. It omits live compiler/linker load and may miss exact runner state, cache behavior, coordinator ordering, and fresh-build timing. Negative surrogate result means “not reproduced under surrogate,” not refutation of actual runner mechanism.

**RECOMMENDATION:** State this path runs tests through a diagnostic launcher, not ordinary user-program build path. Justification: unchanged retained child bytes and controlled launch comparison.

**FACT — file 18, §§2, 6:** For intern, retained binary is relevant to historical failed repeat. For msgpack, it only reproduces general program behavior, not historical repaired-D executable identity.

### Cached actual runner

**RECOMMENDATION:** Use only after B verifies cache semantics and hashes before/after each launch.

**FACT — file 18, §6:** `--no-cache` rebuilds programs. Attachment does not establish that omission of `--no-cache` reuses exact executable bytes or even exact launch artifact.

**RECOMMENDATION:** Strongest objection: cached runner preserves more production behavior, but may silently select, rebuild, replace, or retry artifacts. Without hash proof, it does not fill E’s claimed “reused exe under runner” cell.

**FACT — file 18, §3.3:** Ordinary runner replaces child output with synthesized result text for code 99. Cached actual-runner repetition without raw preservation can reproduce ambiguous text but not diagnose cause.

### Artificial delayed pipe draining

**RECOMMENDATION:** Delay-drain experiment is second-tier sufficiency probe, after raw-byte measurement and runner-surrogate pair.

**FACT — file 18, §§2, 3.3:** Msgpack emits warnings on stderr; runner uses default-size anonymous pipes and one polling drain loop. Pipe capacity and actual emitted byte total were not measured.

**RECOMMENDATION:** Strongest objection: parent delay can prove only artificial back-pressure suffices under artificial setup. It cannot attribute historical batch-D termination to pipe blockage. Zero result also fails to refute historical pipe involvement, because child output volume, drain cadence, concurrent activity, and fault path may differ.

**RECOMMENDATION:** Count retained direct-run stderr bytes first. Do not assume pipe capacity from external Windows lore. If bytes cannot plausibly fill observed pipe configuration, pipe-full theory weakens. If delayed draining produces exit 99, classify “artificial pipe stall sufficient,” not “historical pipe stall explained.”

**FACT — file 18, §4:** Intern has no print call. Pipe-full mechanism is weak for intern, though runtime or other output remains unmeasured.

### Watchdog and raw-output instrumentation

**RECOMMENDATION:** Raw runner accounting comes before watchdog instrumentation. Check existing `--verbose` and `--log` behavior first. **FACT — file 18, §6:** Flags exist; output behavior was not examined.

**RECOMMENDATION:** Strongest objection: watchdog stderr prints can themselves alter pipe pressure and scheduling, especially while testing pipe theory. Instrumented non-reproduction cannot clear original event.

**RECOMMENDATION:** If instrumentation becomes necessary, record arm, watchdog start-wait return, sampled timeout, done-wait begin/result, test entry/return, cancellation, caught-exception entry/exit, termination branch, process status, and active file/test identity. Do not claim sequence IDs prove correctness unless trace associates each event with invocation without changing synchronization.

**RECOMMENDATION:** New runtime C/C++ code remains last resort. Build only with `scripts\build.bat`; diagnostic binary results stay separate from gate evidence. Store harness and artifacts only under `.sandbox/`. Record sanitized needed configuration only: executable hashes, working directory, command, runner-derived `PATH` delta, launch flags, and thread setting. No `.env`, full environment dump, repository copies, or destructive Git operations.

## Cheapest bounded protocol

**RECOMMENDATION:** B feasibility review should select this order:

1. Inspect existing scratch tools, `--verbose`, `--log`, cache behavior, and whether runner launch code can accept explicit retained executable. No execution yet.
2. Create one `.sandbox/` harness. Preserve raw stdout/stderr, unsigned exit status, launch/resume timestamps, pipe-read timestamps and byte counts, process-exit observation, argv, executable SHA-256, sanitized environment delta, and parsed JSON events.
3. Pair direct arm against runner-faithful surrogate arm using same retained intern binary, same `--run-all`, working directory, `PATH`, and output retention. Alternate order. Stop on first raw informative termination or budget exhaustion.
4. Run same pair for retained msgpack, labeling it “different retained artifact from historical D.”
5. Only if runner-like difference appears, alter one factor: independent pipe draining while preserving runner-like suspended launch/job behavior.
6. Only if actual cached runner is hash-proven to use same child bytes and raw output can be retained, run it as separate production-path confirmation.

**RECOMMENDATION:** Do not add fresh-copy experiments first. Copying a retained executable tests renamed-copy timing, not freshly linked executable behavior or historical `--no-cache` build path.

## Classification rules

**RECOMMENDATION:** “Explained” needs all:
- Measured raw child exit status.
- Captured watchdog termination branch, or equivalent reliable termination-call evidence.
- Active invocation identity.
- Evidence linking one specific mechanism to missing completion across armed interval.
- Reproduction under condition matching claimed mechanism, with appropriate comparison condition absent.

**RECOMMENDATION:** Pipe explanation needs observed blocked output/write or matching pipe service gap plus child stall, not only delayed draining.

**RECOMMENDATION:** Protocol-defect explanation needs trace showing timeout assigned to wrong/completed invocation or mismatched start/done association.

**RECOMMENDATION:** Corruption-interaction explanation needs fault handling or cancellation inside implicated armed interval. Earlier corruption alone is correlation.

**RECOMMENDATION:** “Unresolved” remains correct after non-reproduction. Zero events in bounded probes means “not reproduced,” not “refuted,” “pass,” or “repair-insensitive.”

**RECOMMENDATION:** Evidence changing position: raw direct-arm code 99 shifts priority toward shared runtime/program behavior; raw runner-only code 99 supports launch-context sufficiency; trace proving wrong invocation changes priority to watchdog protocol; matched reference/repaired artifacts under identical launch conditions could establish repair sensitivity.
