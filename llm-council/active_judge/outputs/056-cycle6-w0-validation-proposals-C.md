**RECOMMENDATION —** Retain W0 as candidate, not accepted production patch, until concurrent coordinator runs establish exact capture and independently correct outcomes. Treat pacing-only acceptance separately from full outcome contract: reproducing G-217 unchanged establishes baseline defect, not correctness, and does not authorize repairing it.

**RECOMMENDATION —** Read “sound warning-free regression” as requiring both permanent TML regression through normal user-test coordinator path and separate controlled coordinator fixtures. Synthetic fixture alone cannot establish warning-free behavior of compiled TML programs.

## Evidence boundary

- **FACT —** Existing concurrent process fixtures exercise `Process` and shared pacing code, not coordinator loop. Existing coordinator measurements used only one live program per run. Neither establishes concurrent coordinator correctness. Source: file 23, §3.
- **FACT —** Captured output has not had independently known bytes: log timestamps, warning addresses and event durations vary. Equal lengths have not meant equal content. Source: file 23, §2.
- **FACT —** Existing trace lacks shared-clock start/end instants. Recorded lifetimes cannot directly prove overlap. Source: file 23, §4.
- **FACT —** Complete result events cause coordinator to ignore process exit status, in both suite and single-test paths. This is code evidence, not reproduced behavior. Source: file 23, G-217.
- **FACT —** Coordinator does extra reads after detecting exit; stdout returned by `wait` is not appended. Existing traced runs have not exercised nonempty post-exit reads. Source: file 23, §5.
- **FACT —** Current experimental build defaults to old rule and contains arm selection, tracing and pacing machinery. No cleaned W0-default build exists. Source: file 23, §6.
- **RECOMMENDATION —** Citations above use section numbers where attachment supplies no finding ID. Do not manufacture finding IDs.

## Smallest separating experiment

**RECOMMENDATION —** First run one old-rule/W0 paired concurrent cohort designed to distinguish capture correctness from outcome correctness. Proceed to repetitions only if fixture validity, overlap and oracle checks pass. Keep every experiment within one hour; stop and retain candidate if preparation or execution exceeds budget.

### Baseline and isolation

**RECOMMENDATION —**

1. Inventory current diff before editing. Keep enum repair, library changes and unrelated experimental changes outside proposed W0 patch. Record their presence; do not repair or claim acceptance of them.
2. Use same-machine old-rule baseline from same experimental source and build configuration as W0. Change only selected pacing arm. Build compiler only through `scripts\build.bat`.
3. Build fixture binaries once. Keep their hashes, manifests, inputs and invocation arguments fixed across paired runs. Save experimental artifacts only under `.sandbox/`.
4. Use documented on-disk-program reuse route, with result metadata set aside and restored inside project. Verify binaries before and after every arm. Reject pair if runner rebuilds or changes fixture binary.
5. Run identical commands and environments except explicit arm selection and recording destination. Keep output capture instrumentation identical across arms.

**FACT —** On-disk reuse without `tests.json` has been measured; mismatched compiler marks can otherwise delete listed binaries. Source: file 23, §7.

**RECOMMENDATION —** Old-rule comparison establishes pacing attribution, not correctness. An independent oracle remains mandatory even when both arms agree.

### Warning-free permanent TML regression

**RECOMMENDATION —** Replace concatenating/logging burst with repeated fixed literal output using existing TML `print`/`println`, without per-line text construction. Keep default memory tracker enabled. Validate actual raw stderr contains no warnings; do not assume literals are allocation-free.

**FACT —** Existing burst constructs text per line and emits through timestamped logging. Whether literal `println` allocates or frees remains unmeasured. Source: file 23, §§1–2.

**RECOMMENDATION —** Permanent regression should assert known literal payload count, byte order, final marker and ordinary pass result. Whole stdout includes generated events, so match payload independently and parse event segments separately; do not claim whole-stream byte equality from this regression.

**RECOMMENDATION —** If literal-only fixture still warns, stop that regression proposal. Do not disable tracker, suppress warnings, repair libraries or silently substitute synthetic executable as proof of warning-free TML behavior.

### Synthetic coordinator cohort

**RECOMMENDATION —** Prefer standalone TML fixtures with fixture-local declarations of already-existing runtime output functions, if voice B confirms declaration syntax, ABI and availability without production changes. No new C/C++ runtime code.

**FACT —** Runtime has `eprint` and `eprintln`, but current TML libraries and compiler sources declare no route to them. Source: file 23, §2.

**RECOMMENDATION —** B must first establish feasible deterministic stderr, flushing and explicit process termination using existing facilities. If unavailable within bounded scope, report fixture limitation and retain candidate; do not improvise runtime repairs.

**RECOMMENDATION —** Synthetic fixtures must run through real coordinator spawn, polling, drain, event parsing, retry and reporting paths. Direct `Process` fixture is supplementary only. Substituting controlled binaries changes child implementation, not coordinator path; justification is precise control of byte streams, event order and exit status unavailable from existing generated tests.

**RECOMMENDATION —** Cohort should contain these roles:

| Role | Controlled behavior | Independent expectation |
|---|---|---|
| Noisy success | Fixed stdout/stderr blocks, valid complete events, final byte suffixes without newline, normal exit | Exact bytes; pass |
| Quiet success | Remains alive while noisy child writes, then complete events and normal exit | Exact bytes; pass |
| Incomplete-result failure | Emits started event, omits completion, writes suffixes, exits nonzero | Exact bytes; crash/failure, not pass |
| Complete-result failure | Emits every result as passed, writes suffixes, exits nonzero | Exact bytes; abnormal termination must remain visible |
| Genuine limit | Emits started event, stays quiet, never emits completion, remains alive until existing limit ends it | Timeout, not fabricated completion or crash |

**RECOMMENDATION —** Use final unterminated suffixes on both streams, including after final result event where applicable. Keep concurrent noisy output active through quiet-child completion. Include enough output to exercise repeated reads; B should derive volume from observed read behavior, not assume external pipe capacity.

**RECOMMENDATION —** Exercise suite and single-test classification paths with same child binaries where invocation protocol permits. Keep retry expectations explicit, including expected launch identities and absence of duplicate result attribution.

## Exact capture and independent outcome oracle

**RECOMMENDATION —** Temporary recording should save coordinator’s final raw stdout/stderr buffers for each launch under `.sandbox/`, not merely their hashes. Associate each launch with fixture identity, invocation and retry lineage.

**RECOMMENDATION —** Generate expected byte streams independently from fixture specification before execution. Compare binary files byte-for-byte, including lengths, line endings, suffixes and embedded bytes supported by verified output interface. Hashes establish binary identity and aid diagnosis; they are not byte oracle.

**RECOMMENDATION —** Synthetic event bytes must have fixed, parser-valid fields. B should inspect actual parser before defining them. Expected statuses must come from fixture contract, never coordinator’s reported class or agreement with old rule.

**RECOMMENDATION —** Record separately:

- Actual child exit status and termination reason.
- Complete/incomplete event set.
- Coordinator’s per-test and overall outcomes.
- Expected outcomes from independent manifest.
- Retry counts and identities.

### G-217 decision

**HYPOTHESIS —** Complete-result/nonzero-exit fixture will reproduce G-217 under both arms.

**RECOMMENDATION —** Count that result as known-contract failure under both arms, not passing equivalence. W0 may still pass narrow “no pacing-induced difference” gate, but full “correct outcomes” acceptance remains blocked.

**RECOMMENDATION —** Do not modify exit classification during this cycle. If judge accepts narrower pacing-only production contract, state G-217 exclusion explicitly. Without that explicit scope decision, retain candidate without production acceptance.

## Proving concurrency and genuine timeout

**RECOMMENDATION —** Add temporary shared-monotonic-clock records of successful starts, confirmed-live observations and exits. Measure conservative live interval from successful start to later confirmed-live observation, rather than using end-detection time as proof child was still alive.

**RECOMMENDATION —** Require intersection of noisy and quiet conservative live intervals, plus noisy-byte progress inside overlap. A lifetime ending at coordinator’s delayed exit observation alone is insufficient proof.

**FACT —** Compile-worker option does not control child concurrency; child count depends on selected programs and coordinator maximum. Source: file 23, G-216.

**RECOMMENDATION —** Select separate programs using supported selection or `--no-suite`; verify actual overlap rather than claiming concurrency from command-line setting.

**RECOMMENDATION —** Genuine-limit fixture must have no self-exit or self-timeout path. Record coordinator’s limit-enforcement action and corresponding child termination, alongside start time and unchanged configured limit. Require missing completion event and timeout outcome. Status value alone is insufficient proof of genuine limit detection.

**RECOMMENDATION —** If timeout provenance cannot be established with read-only instrumentation, mark limit gate unproven. Do not redesign watchdog or change limit.

## Repetitions, metrics and gates

**RECOMMENDATION —** After initial separating pair passes fixture-validity checks, propose six paired cohort repetitions, alternating old-rule/W0 order evenly. Include both suite and single-test paths within bounded schedule. These are proposed counts, not measurements. Do not shorten configured limits to fit schedule; reduce repetitions or retain incomplete evidence.

**RECOMMENDATION —** Hard correctness thresholds:

- Zero missing, extra, reordered or altered bytes against independent stream oracle.
- Zero tracker warnings in permanent TML regression.
- Zero unexplained outcome or retry mismatches.
- At least two provably overlapping child lifetimes, specifically noisy and quiet children, in every concurrency trial.
- Genuine-limit provenance established in each limit trial.
- Any G-217 reproduction reported as outcome-contract failure, even if unchanged.

**RECOMMENDATION —** Record wall time, coordinator-thread CPU time, passes, sleeps/yields, maximum service gap per child, largest read, post-exit bytes and launch counts. Separate capture/oracle I/O overhead from interpretation of CPU results; keep instrumentation identical across arms.

**RECOMMENDATION —** Preserve existing locked performance and correctness gates exactly. Their values are absent from supplied dossier, so B must retrieve them before execution; do not invent replacements. Historical gate events and enum acceptance remain open.

## Production scope and cleanup

**RECOMMENDATION —** If applicable gates pass, production code should contain only progress tracking needed by W0 and pacing decision: no pause following pass that made defined output progress. B must verify definition against `pending_output_bytes()` semantics before reducing machinery.

**RECOMMENDATION —** Exclude alternative arms, environment selection, trace counters, raw-capture writer and measurement-only includes. Keep permanent warning-free TML regression; retain synthetic protocol fixtures as test-only assets only if they can exercise unchanged production coordinator without production switches.

**RECOMMENDATION —** Verify cleanup with diff review and searches for experimental environment names, trace strings, alternative pacing paths and measurement-only dependencies. Build through `scripts\build.bat`, then rerun warning-free regression and bounded concurrent oracle smoke test against cleaned W0 build. Verify expected production pacing site directly in source. Restore set-aside metadata and identify every remaining `.sandbox/` artifact. No commits or pushes.

## Risk, forecast candidates and changing evidence

**HYPOTHESIS —** Strongest risk is false acceptance through correlated oracles: both arms may capture identical bytes and report identical—but incorrect—outcomes. G-217 makes this concrete.

**HYPOTHESIS —** Candidate for later forecast lock: every validated synthetic launch will have zero byte mismatches under both arms. Any differing byte falsifies it.

**HYPOTHESIS —** Candidate for later forecast lock: complete-result/nonzero-exit fixture will produce at least one incorrectly successful coordinator outcome under each arm. Correctly exposed abnormal termination in either arm falsifies that arm’s prediction.

**HYPOTHESIS —** Candidate for later forecast lock: literal-only permanent TML fixture will emit zero tracker warnings. Any tracker warning falsifies it.

**RECOMMENDATION —** Accept isolated pacing patch only after independent byte checks, concurrent lifetime proof, warning-free TML regression, unchanged locked gates and cleaned-build confirmation pass, with explicit outcome-contract scope. Any W0-only mismatch rejects candidate; equal baseline defects preserve attribution but block broader correctness claim. Evidence that G-217 is not reachable under verified fixture protocol would narrow concern, but must explain source branch behavior rather than silently discard adversarial case.
