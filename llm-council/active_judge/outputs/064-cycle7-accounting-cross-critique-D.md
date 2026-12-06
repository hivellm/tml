**RECOMMENDATION —** Preserve reported file passes, but make abnormal attempt failure sticky across retries, reports, command exit and cache eligibility. Require raw status for every completed attempt, not one suite summary status. Prefer shared accounting now; if unified integration exceeds authorized boundary, defer explicitly with bounded acceptance rather than disable subsystem without approval.

## Contract decisions

**FACT —** B1 measured reported outcomes and attempt traces, not correctness of proposed sticky-versus-absorbed aggregate contracts. Its oracle labels `retry_ok` “pass”; its initial output contains only `suite_start`, not file start. Sources: B1 preparation §§2–3, no finding ID; B1 results §2, G-217/G-220/G-221.

**RECOMMENDATION —** Keep original oracle intact as historical evidence. Add separate expected file disposition, attempt evidence, suite success and command exit. Sticky aggregate failure is deliberate contract choice, not something B1 already requires or proves.

**RECOMMENDATION —** For `retry_ok`, retain recovered file pass and original abnormal attempt; deny aggregate success and successful cache entry. For `retry_exit3`, retain reported file pass and both abnormal attempts. Successful retry supplies missing file evidence; it does not undo failed execution.

**FACT —** Fixture status `3` comes from explicit fixture return value. Fixture contains no demonstrated heap corruption. Source: B1 preparation §2, no finding ID.

**RECOMMENDATION —** Reject claims equating status `3` with caught corruption. Preserve separately observed corruption evidence without adding speculative stderr matching. E’s absorption rule cannot satisfy prohibition on clearing caught corruption unless it explicitly excludes attempts carrying such evidence; even with that exclusion, it remains weaker than recommended abnormal-termination contract.

**RECOMMENDATION —** After normal exit with incomplete results, preserve reported outcomes and mark every unresolved required file missing-result failure. Do not retry these files. Reserve cancelled/not-run for work prevented by stopping or launch failure, with explicit reason. Never classify missing normal-exit output as harmless skip.

**FACT —** Existing retry trigger requires abnormal grouped termination, never-started file and run not stopping. Source: file 26 §4, G-217/G-220 context.

**RECOMMENDATION —** Keep that eligibility and retry limit unchanged. Fail-fast should latch newly recognized execution failures before scheduling recovery; this intentionally changes stopping behavior for formerly hidden failures, not recovery eligibility under `--no-fail-fast`. Preserve kill, drain, watchdog, pacing and limit mechanisms.

## Strongest objections by proposal

### A

**FACT —** A proposes suite `process_exit`, leaves file `exit_code` as entry return code, yet claims successful retry status remains visible through file outcome. Source: proposal A, contract items 1, 7, 10 and “retry_ok”; no finding ID.

**RECOMMENDATION —** Reject this evidence model. Parsed pass does not encode retry process status. Suite scalar plus file result cannot retain all attempt statuses.

**FACT —** JUnit currently derives failure elements from file fields; complete reported passes need no missing-result repair. Source: file 26 §6, G-224.

**RECOMMENDATION —** Reject A’s assertion that missing-result fixes alone repair JUnit for all-files-passed abnormal termination. Such run still emits passing file cases unless independent process failure reaches JUnit. Missing-result repair addresses G-224’s unresolved-file case, not G-217’s complete-output case.

**RECOMMENDATION —** Reject duration-based execution inference as cancellation contract. Store launch/cancellation evidence explicitly. Also reject making frequent nonzero exits warning-only without documented semantics: frequency would not establish correctness.

### C

**RECOMMENDATION —** Strongest objection: refusal of `--unified` changes subsystem availability, beyond runner-local accounting repair’s behavioral minimum. Require explicit authorization; bounded deferral remains legitimate alternative.

**RECOMMENDATION —** Trim mandatory append-only evidence to what accounting needs: expected-file association, accepted outcomes, available raw status, cancellation and failure reason. Full diagnostic duplication, comprehensive outcome enum and quiet-output behavior need not all precede bounded nonquiet accounting validation.

**RECOMMENDATION —** C’s normal-exit “not run” representation needs aggregate incomplete-execution error in JUnit. Otherwise unresolved required work appears only skipped. Prefer missing-result error for that case.

### D

**RECOMMENDATION —** Strongest objection: proposed separately authorized tasks do not establish total feasible patch boundary. B must identify smallest coherent patch before work starts; partial reports/cache integration cannot count as accepted repair.

**RECOMMENDATION —** Retain D’s cancellation and cache principles. Do not require diagnostic-byte duplication or broad counter architecture rewrite if existing result slots plus shared finalization suffice.

**FACT —** Runtime uses status `99` for limit termination, but raw status alone does not establish actual elapsed limit or who terminated process. Source: file 26 §§2–4, G-201/G-221.

**RECOMMENDATION —** Report “process exited with status 99” plus timeout convention. Avoid unconditional causal claim “runtime limit termination” unless provenance confirms it.

### E

**FACT —** E’s normal-status partial/absent row requeues never-started files, contradicting its “unchanged trigger” claim. Existing retry comes only from abnormal branch. Sources: proposal E, classification table and “Retries”; file 26 §§3–4, G-220.

**RECOMMENDATION —** Remove normal-exit retries. Reject absorption: absence of file outcomes proves neither benign failure nor absence of corruption. Keeping status as informational note preserves bytes but clears failure’s operational effect.

**RECOMMENDATION —** Reject documented JUnit count mismatch. Synthetic cases must contribute to `tests`; their `<error>` elements must contribute to `errors`. Consumer tolerance is irrelevant to internally consistent accounting.

**FACT —** E’s fixture substitution bypasses compilation of placeholder user programs; driver rejects compilation. Source: B1 preparation §6, no finding ID.

**RECOMMENDATION —** Correct “exact code path that builds and judges user programs.” Parent uses production runner discovery/execution/accounting; child substitutes controlled protocol producer and bypasses code generation. Useful accounting test, not compiler-path validation.

### F

**RECOMMENDATION —** Strongest objection: F permits first abnormal status plus count, then requires every attempt’s raw status. These are incompatible evidence contracts. Require attempt list in retained report, not merely internally.

**RECOMMENDATION —** Tighten partial-results rule: “never started, run continues” is insufficient retry condition; abnormal grouped termination also required. Make JUnit counts explicit and invalidate stale success entries, not merely avoid new successful writes.

**RECOMMENDATION —** F’s unconditional unified inclusion assumes feasibility not measured. Prefer integration, but allow authorized bounded deferral.

## Smallest sound patch boundary

**RECOMMENDATION —** Patch runner result model, grouped/retry completion sites, shared success predicate, cancellation finalization, cache read/write validity, command exit and console/JSON/JUnit consumers. Include launch failure and compile-failure inputs without inventing subprocess statuses. No new runtime code, producer protocol or compiler changes.

**RECOMMENDATION —** Each launched attempt retains file association and raw status when available. Failed launch has no process status; cancelled/reaped attempt retains status if available, otherwise explicit unavailable reason. Unknown must not become normal exit. Suite summary status is optional convenience, never replacement.

**RECOMMENDATION —** Suite success requires successful compilation, complete required file passes, no abnormal/accounting failure and no required cancellation. Cache hit needs valid revised provenance; it must not impersonate new execution.

**FACT —** Fail-fast currently empties unstarted suites; cache writes occur even under `--no-cache`. Existing compiler hash invalidates cache, but dossier does not establish runner-only artifact coverage. Source: file 26 §§5–7, G-222/G-223.

**RECOMMENDATION —** Preserve selected file lists. Invalidate or overwrite stale successful entries for selected failed/cancelled suites, including suites never launched. Skipping cache update alone can leave prior success usable. Reject pre-repair entries through accounting-version change unless B proves existing invalidation sufficient.

**RECOMMENDATION —** JUnit keeps file passes and adds clearly named synthetic attempt-error cases for independent process failures. Missing-result files emit errors; cancelled files emit skipped. Derive suite/root `tests`, `failures`, `errors` and `skipped` from emitted cases. Console source-file totals exclude synthetic cases and show execution failures separately. Ordinary reported test failure may explain abnormal status; retain status without falsely calling it corruption.

### Essential versus optional

**RECOMMENDATION —** Essential parser validation: accepted terminal index belongs to expected attempt set; retry result matches requested file; repeated/conflicting results cannot inflate counts or overwrite failure into success. Broader grammar hardening, start/end sequencing and protocol redesign are optional.

**RECOMMENDATION —** Explicit semantic dispositions are essential; new C++ enum is optional. Existing fields may encode states if finalization and serialization remain unambiguous.

**RECOMMENDATION —** Quiet-report change is optional for explicitly nonquiet acceptance. If patch claims requested report availability under `--quiet`, writing those reports becomes required and needs regression coverage.

**RECOMMENDATION —** Timeout diagnostic correction is separable from accounting. Avoid introducing new false timeout claims; defer existing misleading wording only with explicit limitation. Limits and watchdog stay untouched.

### Unified resolution

**FACT —** Unified ignores process status; attachment does not establish need for producer protocol change to capture status. Source: file 26 §8, G-217 context.

**RECOMMENDATION —** Prefer integrating existing unified completion sites with shared finalizer after B checks available expected-file mapping and process result. Reject A’s asserted protocol-change necessity as unmeasured.

**RECOMMENDATION —** If infeasible within authorized task, defer with explicit claim: repaired ordinary/grouped/retry paths only; unified remains known false-success path, not covered by acceptance. Refusal before execution is third option, requiring approval because it removes available execution mode. Runner-local location does not make availability change merely accounting.

## Remaining evidence and regression seam

**FACT —** Cache persistence, fail-fast defect and JUnit defect were read/inferred, not reproduced in B1. Unified, coverage and runner status-99 cases remain unmeasured. B1 traced stream counts/hashes, not exact captured bytes; crash-containing batch always exited unsuccessfully. Sources: file 26 G-222/G-223/G-224 and “What is not known”; B1 results §§1–3, G-217/G-220/G-221.

**HYPOTHESIS —** Shared finalizer can fit runner-local boundary without changing scheduling machinery. Build/link cost, baseline artifact compatibility and reporter dependencies remain unknown.

**RECOMMENDATION —** Permanent seam: production finalizer plus success predicate called by runnable tests; small serializer/cache tests consume same outputs. Cover complete abnormal output, missing normal output, retry history, wrong index, duplicate result, cancellation, stale cache invalidation and JUnit totals. Use existing buildable target only after B confirms linkage through `scripts\build.bat`; do not repair unrelated test infrastructure.

## Cheapest matched protocol for B feasibility review

**RECOMMENDATION —** B first checks artifact ownership, authorized runner-library replacement, baseline preservation, driver identity guards, trace availability, report options and bounded test cost. No locked repetitions or predictions yet.

**RECOMMENDATION —** Then propose matched unchanged/patched runs with identical fixture binaries, placeholders, environment and fixed pacing. Keep scratch inside `.sandbox/`, builds through `scripts\build.bat`, one serial build tree. Preserve existing state with identity-checked restoration.

**RECOMMENDATION —** Use existing role batch for file outcomes and retry evidence; isolate `g217_exit3` to distinguish false aggregate success without crash masking. Collect actual command exit separately from JSON entry codes and every raw attempt status. Compare JSON and parsed JUnit cases/counts; use matched separate report launches if required.

**RECOMMENDATION —** Add retained-cache follow-up to distinguish unsuccessful rerun from cached success. Separately seed prior successful entry, force execution, induce failure/cancellation, then check cache-enabled follow-up; clean-cache pair alone cannot expose stale-success survival. Use deterministic cancellation seam before costly scheduler-dependent fixture work.

**RECOMMENDATION —** Preserve original fixture oracle; add contract expectations separately. Synthetic children intentionally bypass compiler-generated user programs while retaining production parent accounting. Do not claim exact capture from lengths/hashes or concurrency from batch execution.

**RECOMMENDATION —** Change position if B demonstrates documented successful nonzero termination semantics, unavoidable report-consumer incompatibility, or inability to integrate shared accounting within authorized boundary. These justify explicit contract revision or bounded deferral—not erasing abnormal evidence, expanding retries silently or claiming W0 gates closed.
