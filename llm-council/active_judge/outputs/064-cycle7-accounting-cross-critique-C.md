**RECOMMENDATION —** Preserve reported file outcomes, but make abnormal attempt failure sticky across retries, command exit, reports, and cache eligibility. Require raw status for every launched attempt, not merely one suite status. Prefer bounded repair with explicitly deferred `--unified` over silently expanding authorization to disable that subsystem.

## Contract resolution

**RECOMMENDATION —** Treat file outcome and execution success as separate claims. Valid pass line establishes reported file pass; it does not establish successful process execution. Complete pass output followed by abnormal exit must leave files reported passed while making suite unsuccessful, command unsuccessful, and successful caching impossible.

**RECOMMENDATION —** Reject E’s absorption rule for `retry_ok`. Clean retry may resolve missing file outcome, but must not clear earlier abnormal attempt failure. Retain recovered file pass and original attempt status independently.

**FACT —** `retry_ok` initially emits only `suite_start`, exits with status `3`, then emits pass on indexed retry with status `0`. Initial file-start shorthand in file 26 is inaccurate. Sources: B1 preparation, §§2–3, fixture bytes; B1 results, §2. No finding ID was assigned to this fixture detail.

**FACT —** B1 measured current recovered file outcome as passed; it did not measure whether sticky failure or absorption is correct future contract. Existing retry route applies only to never-started files after abnormal grouped termination. Sources: B1 results, §2; file 26, §4, G-217/G-220.

**RECOMMENDATION —** Preserve original oracle as historical evidence. Add separate expected file, attempt, suite, cache, and command outcomes. Do not describe new aggregate semantics as something B1 already requires.

**FACT —** Existing gate prohibits clearing caught corruption through later pass. Source: next-cycle plan, “Validation contract to lock before execution”; no finding ID assigned.

**RECOMMENDATION —** Do not infer corruption from status `3`. Describe observed abnormal termination only. E’s rule nevertheless permits clearing any otherwise qualifying failure, including an observed corruption failure before terminal output, unless additional exclusions are invented. Zero terminal lines do not establish harmless failure.

**RECOMMENDATION —** After normal exit with missing results, preserve valid reported outcomes, mark unresolved expected files explicitly missing, and fail execution accounting. Never-started files may additionally carry “not run” detail, but normal incomplete execution must not become clean success or ordinary harmless skipping. Do not retry these files.

**RECOMMENDATION —** Keep existing abnormal-only retry eligibility and existing retry bound. Apply fail-fast to newly recognized execution failures before scheduling recovery; under `--no-fail-fast`, retain existing eligible recovery launches. This changes failure recognition, not retry policy.

## Strongest objections by proposal

### A

**FACT —** A claims missing-result changes repair JUnit transitively and proposes no independent JUnit process error. Source: proposal A, contract item 10; related underlying finding: file 26, G-224.

**RECOMMENDATION —** Reject that claim for complete-output abnormal exits. If every file already reported pass, missing-result fix changes nothing in those file rows. JUnit still needs independent process-error representation; otherwise command fails while report appears entirely successful.

**RECOMMENDATION —** Reject suite-only `process_exit` as sufficient attempt history. A’s assertion that retry status remains in file outcome conflicts with keeping file `exit_code` as entry return code. Successful retry needs its own raw-status record.

**RECOMMENDATION —** Replace A’s duration/outcome heuristic for “never executed” with explicit launch/cancellation state. Zero duration is not proof of no launch. Skipping cache writes also does not guarantee removal of prior successful entry.

**RECOMMENDATION —** Do not weaken abnormal exit into warning merely because it occurs often. Frequency would justify investigating producer contract, not automatically redefining unsuccessful execution as success.

### C

**RECOMMENDATION —** C’s strongest flaw is scope: unsupported-mode refusal, quiet-report behavior, broad outcome model, parser checks, and coverage integration become one acceptance package. Core accounting needs shared finalization and consistent consumers; it does not automatically authorize subsystem withdrawal or unrelated command behavior changes.

**RECOMMENDATION —** Keep C’s requested-index and duplicate-result checks. Drop requirement for full enum redesign unless existing representation cannot encode required dispositions reliably.

**RECOMMENDATION —** C’s “not run” after normal incomplete execution must retain missing-required-result error. `<skipped>` alone would understate protocol incompleteness even if separate synthetic error prevents aggregate success.

### D

**RECOMMENDATION —** D’s strongest flaw is treating separate bounded tasks as enough reason to expand repair across reports, unified execution, quiet mode, and parser behavior. Each added behavior still needs explicit authorization; splitting tasks does not establish smallest patch.

**RECOMMENDATION —** Preserve D’s internally consistent JUnit counts and stale-cache treatment. Do not require duplicate full raw-output storage if existing captured diagnostics can be referenced without loss.

**RECOMMENDATION —** D’s proposed status-99 wording must identify status-based classification, not prove actual elapsed-limit cause for arbitrary child programs. Preserve raw status and avoid claiming coordinator killed child.

### E

**FACT —** E’s normal-status table requeues never-started files, while its retry paragraph claims unchanged trigger. Existing trigger is abnormal-only. Sources: proposal E, classification table and “Retries”; file 26, §4, G-220.

**RECOMMENDATION —** Remove normal-status requeue. This is retry-policy expansion, not accounting repair.

**RECOMMENDATION —** Reject absorption as contract choice, not implementation detail. It preserves failure evidence while deliberately restoring aggregate success; sticky-failure contract rejects precisely that restoration.

**FACT —** E proposes synthetic JUnit testcase while leaving `tests` at file count. Source: proposal E, “JUnit”; underlying current-report finding: file 26, G-224.

**RECOMMENDATION —** Reject inconsistent counts regardless of claimed consumer tolerance. Count every emitted testcase, including synthetic process records, and derive errors, failures, and skipped counts from emitted elements.

**FACT —** E’s experiment requires failure for each bad role and blocks bad-role cache reuse, but its absorption rule permits `retry_ok` aggregate success and successful caching. Source: proposal E, absorption rule, cache predicate, experiment; no finding ID assigned.

**RECOMMENDATION —** Resolve this internal conflict before protocol lock. Do not use experiment wording to conceal contract disagreement.

### F

**RECOMMENDATION —** F’s strongest flaw is incomplete commitment to per-attempt visibility: first status plus count cannot establish raw status for every attempt. Its sample status field also lacks explicit unavailable state.

**FACT —** F’s partial-result rule permits retry whenever never-started work remains and run continues, without limiting that bullet to abnormal termination. Existing route is abnormal-only. Sources: proposal F, “Partial results”; file 26, §4, G-220.

**RECOMMENDATION —** State abnormal-only restriction directly. Mandatory unified integration also needs feasibility evidence; it is not established as smallest change.

## Smallest sound patch boundary

**RECOMMENDATION —** Patch runner-owned attempt finalization, grouped and indexed completion sites, launch/cancellation bookkeeping, suite success predicate, cache loading/updating, command exit, and JSON/JUnit/console consumers. Keep compiler-generated protocol, runtime, scheduler mechanisms, limits, watchdog, handles, and pacing untouched.

**RECOMMENDATION —** Store ordered attempt records with requested file set, accepted terminal outcomes, raw status when available, and cancellation/accounting-failure reason. Derive sticky suite failure from records. Suite summary status may supplement records but cannot replace them. Never fabricate status zero when status is unavailable.

**FACT —** File `exit_code` currently mixes entry return value and process status; whole-file abnormal classification can leave it zero. Sources: file 26, G-221; B1 results, §4, G-221.

**RECOMMENDATION —** Keep entry return value separate, with explicit availability where needed. Raw status belongs to attempt, including successful retry attempts.

**RECOMMENDATION —** Preserve selected file slots during fail-fast. Keep accepted results; mark unresolved cancelled work not run/outcome unknown. Record coordinator cancellation separately from independently observed abnormal termination. Do not infer crashes from discarded output.

**FACT —** Current fail-fast cleanup empties never-started suites, allowing successful empty cache entries. Cache writes occur even with `--no-cache`. Sources: file 26, G-222/G-223, §§5–7.

**RECOMMENDATION —** Failed or cancelled selected suites must replace or remove earlier successful entries. Merely omitting new writes is insufficient. Reject pre-repair success entries through accounting-version invalidation unless B confirms existing artifact hashing invalidates every repaired runner component.

**RECOMMENDATION —** JUnit must retain reported file passes, emit errors for missing required outcomes, and emit skipped cases for genuine fail-fast cancellations. Add clearly named synthetic execution testcase for each independent failed attempt. Count synthetic cases in suite and root `tests`; derive all report counts from emitted elements. Do not mix process errors into source-file totals.

### Essential versus optional additions

**RECOMMENDATION —** Essential parser validation comprises expected-set membership, exact indexed-retry target, and protection against duplicate/conflicting terminal results creating extra counts or false success. Broader schema validation, malformed-log redesign, and new protocol emitters remain deferred.

**RECOMMENDATION —** Quiet-report changes are optional command-semantics work. If deferred, explicitly limit report acceptance to commands that request reports without `--quiet`; do not claim quiet-mode artifact coverage.

**RECOMMENDATION —** Timeout diagnostic cleanup is optional except where new fields would repeat unsupported causal claims. Preserve raw status and existing limits. Explicit outcome enums are optional; unambiguous final dispositions are essential.

## Unified execution decision

**FACT —** `--unified` independently ignores process status and has no crash accounting. Source: file 26, §8, related G-217; no separate finding ID assigned.

**RECOMMENDATION —** Prefer shared accounting integration if B establishes bounded feasibility without producer changes. Otherwise explicitly defer unified implementation and bound acceptance to repaired execution paths. Leave known unified defect and production limitations open.

**RECOMMENDATION —** Do not claim globally repaired `tml test` while unified remains unchanged. Conversely, refusing unified execution changes subsystem availability beyond runner-local accounting behavior. That requires explicit authorization; it is not neutral bookkeeping.

**HYPOTHESIS —** A’s claim that unified repair necessarily requires producer end-state protocol changes is unproven. B must inspect whether expected file sets, existing terminal events, and available termination status suffice. F’s assumption that integration is straightforward is equally unmeasured.

## Remaining evidence gaps

**FACT —** B1 measured grouped and indexed abnormal complete-output false passes, silent normal-exit false pass, recovered retry output, and crash diagnostics. It did not measure fail-fast cache poisoning, persistent false-success cache skipping, JUnit behavior, coverage, or unified execution. Sources: B1 results, §§2–4, G-217/G-220/G-221; file 26, G-222/G-223/G-224 and “What is not known.”

**FACT —** B1 compared captured stream counts and hashes, not exact captured bytes generally; crash error text was compared exactly. Every combined run already exited unsuccessfully because crash role was present. Source: B1 results, §§1–3, G-221.

**HYPOTHESIS —** Runner artifact compatibility, build cost, cache invalidation coverage, shared-finalizer reachability, and fixture-driver adaptation remain unmeasured. B feasibility review must settle these before code authorization and locked protocol.

## Permanent seam and cheapest matched protocol

**RECOMMENDATION —** Add deterministic production finalizer and success/cache predicate tests to buildable target verified by B. Cover complete/partial/absent results, normal/abnormal status, retry history, wrong retry index, duplicate results, cancellation, stale cache replacement, and report count reconciliation. Do not repair unrelated non-building test infrastructure.

**RECOMMENDATION —** Retain small real-runner regression using existing synthetic children. Parent uses production runner path; substituted children bypass generated TML programs. This establishes runner accounting, not compiler or runtime correctness.

**RECOMMENDATION —** Ask B to assess this minimal matched design before locking repetitions or predictions:

- Compare unchanged and patched runner with identical fixture identities, inputs, options, and fixed pacing.
- Use full fixture selection for file outcomes and ordered attempt evidence.
- Use isolated complete-pass/abnormal-exit role to distinguish false aggregate success without existing crash masking it.
- Capture actual command exit, file outcomes, suite success, every raw attempt status, JSON fields, JUnit elements/counts, and resulting cache entries separately.
- Use cache-enabled follow-up to observe reruns, plus seeded earlier-success state to test replacement rather than merely fresh-cache refusal.
- Cover fail-fast cancellation through deterministic seam and matched real-runner case if B confirms bounded feasibility.
- Preserve baseline evidence even where old JSON lacks attempt fields; use existing trace where available. Do not pretend missing baseline fields were measured.
- Keep scratch inside `.sandbox/`, preserve/restored identities, build only through `scripts\build.bat`, and keep every authorized task within owner’s time bound.

**RECOMMENDATION —** No final predictions yet. B must first verify artifact swapping, cache control, report invocation, and feasible permanent seam. Preserve E’s absorption dissent explicitly, but do not combine it with sticky-failure acceptance criteria.

**RECOMMENDATION —** Evidence changing this position would include documented intentional recovery semantics authorizing earlier abnormal attempts to cease blocking success, proof that proposed shared accounting cannot preserve report/cache consistency within authorized boundary, or an existing runner representation that achieves same invariants with fewer changes. Frequent abnormal exits alone would not justify silently weakening contract.
