# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Sole cross-critique. Read all attached proposals. Reply <=10000 characters; label facts with sources, hypotheses, recommendations. Give strongest objection to each proposed route, correct factual errors, preserve dissent, and recommend cheapest executable validation sequence. No runs yet. Resolve: (1) exact raw-stream oracle versus normalized logging or deterministic payload-only checks; distinguish synthetic coordinator fixtures from permanent normal TML regression; (2) genuine overlap proof: exit-detection time is not actual exit time, so assess confirmed-live observations; (3) G-217: unchanged baseline defect cannot count as correct outcome; decide whether current completion contract permits pacing-only production acceptance or requires retained candidate and explicit missing decision, without silently weakening gates; (4) same experimental binary OLD/W0 versus original baseline binary, instrumentation parity and cleanup comparison; (5) cheapest blocker probe versus full concurrent matrix first. IMPORTANT FACT from compiled state, fact 47/G-200: coordinator applies no deadline, opts.timeout unused; only limit inside test program terminates test. Several proposals request nonexistent coordinator limit action or child with no self-timeout path. Correct this explicitly. Existing generated watchdog may provide genuine timeout evidence; arbitrary exit 99 alone cannot. No watchdog redesign or limit change. Warning-free means no warnings with tracker enabled; log::warn plus normalized warnings cannot satisfy it. Do not infer literal output allocation behavior. Recommend bounded code scope and measurements B must verify, plus concrete stop conditions. Existing locked gates remain unchanged; new thresholds are recommendations pending feasibility and forecast lock. No enum/library/runtime repair, handle repair, commit, push, or compiler-tml work. All scratch in .sandbox/; compiler builds only scripts\build.bat. Avoid broad suite work unless bounded cost established.

---

# Attachment: llm-council/active_judge/docs/12-next-cycle-plan.md

# Next cycle: bounded W0 production validation

## Question

Recommendation: determine whether retained W0 runner candidate can become an isolated production patch with sound regression coverage, exact output capture and correct process outcomes when multiple programs run concurrently.

## Starting evidence

Fact: Cycle 5 matched results support W0 on measured single-program workloads; W2 fails locked silent-polling gate. Sources: `llm-council/bench/2026-12-06-cycle5-production-results.md` and `-2.md`; decision `11-runner-drain-decision.md`.

Fact: output-burst regression emits INVALID FREE warnings. Actual coordinator concurrency and exact runner-captured content remain unvalidated. Source: same result records.

Hypothesis: W0 preserves capture and process status under concurrent output without starving quiet programs. Not established by single-program measurements.

## Voices and sequence

1. Consult A, C, D, E and F independently on smallest validation and cleanup scope. Supply factual results and owner constraints, not B's new implementation proposal.
2. Hold one cross-critique, then obtain B's feasibility review against current code.
3. Lock experiment protocol and independent predictions before requesting execution. Use Jev for discrete choices, including choices depending on D's proposals.
4. Request bounded code work and matched measurements from B. Prioritize clean regression and actual coordinator concurrency over broader benchmarking.
5. Score predictions, obtain Jev's final classification, write retain, revise or reject synthesis.

## Expected product

Recommendation: sound output-burst regression; matched raw evidence for concurrent coordinator operation; isolated W0 patch without experimental arm selection or tracing if validation supports cleanup; explicit acceptance boundary and unresolved risks.

## Validation contract to lock before execution

Recommendation: compare old pacing and W0 on same machine, same fixture binaries and inputs. Preserve binary identities and raw outputs. Verify overlapping child lifetimes rather than infer concurrency from command options.

Recommendation: use deterministic, warning-free producers with independently known stdout and stderr content. Cover noisy and quiet children together, trailing output at process exit, nonzero exit status and genuine limit detection. Compare captured bytes and process outcomes against fixture oracle, not merely runner summaries. Missing outcomes, corruption warnings, lost or duplicated bytes, and incorrect statuses block acceptance.

Recommendation: record elapsed time, parent CPU, polling activity and per-child completion. Carry forward applicable locked Cycle 5 gates; explicitly preregister any additional concurrency or load thresholds and repetitions before runs. No retrospective relaxation. If bounded load testing is infeasible, state exclusion rather than claim coverage.

Recommendation: preserve old and experimental artifacts before cleanup. After removing experimental machinery, verify cleaned patch with focused tests and matched checks; do not equate x1 measurements with validation of a changed binary.

## Boundaries

Each experiment must fit within one hour. No enum edits, library repairs, warning suppression, limit changes or watchdog redesign. No commit or push. Build compiler only through `scripts\build.bat`; scratch files only in `.sandbox/`; no repository copies, worktrees, destructive git operations or access to `.env`. Keep `compiler-tml/` frozen. Preserve unrelated uncommitted work and cached test artifacts under recorded restoration procedure.

Recommendation: do not repair adjacent handle lifecycle defects unless separately authorized through evidence and bounded scope. Historical gate events, H12 and enum acceptance remain separate unresolved questions; this cycle cannot clear them by implication.

## Completion criterion

Recommendation: close when measured evidence supports retain, revise or reject for cleaned W0 patch within stated coverage, with sound regression tests, scored predictions and recorded dissent. Also close if bounded work cannot separate alternatives: record exact blocker and missing decision. Do not continue document-only refinement.

---

# Attachment: llm-council/active_judge/outputs/056-cycle6-w0-validation-proposals-A.md

Position: retained W0 should not be accepted as production patch yet. It can be validated as pacing-only change against same-machine old-rule baseline, then cleaned into isolated patch only if locked gates stay unchanged and concurrency, byte capture, outcome, and limit gates pass. G-217 remains open baseline defect and must be recorded as defect, never as correct W0 outcome.

## Reading chosen

“Retained W0” means progress-aware pacing with quiet window 0 in `testing_poll_pacer.hpp`, selected today only by `TML_EXPERIMENT_POLL_ARM`; production default remains old rule. FACT: file 23, §6 says no build exists whose default is W0 and no build exists without switch and trace. “Concurrent coordinator execution” means real runner loop in `testing_coordinator.cpp`, not only C++ `Process` fixture. FACT: file 23, §3 says C++ fixtures run eight children but do not go through runner loop.

## Smallest separating experiment

Run one same-machine A/B protocol, no execution yet.

Arm OLD: binaries of record, v0.3.96 without runner change. FACT: file 23, §6.  
Arm W0: experimental build with `TML_EXPERIMENT_POLL_ARM=W0`.  
Keep `tests.json` set aside during fixture runs and restore after. FACT: file 23, §7 says runner starts program found on disk without building when no result file is present; file 23, §7 also says mismatched result file makes runner delete listed programs.

Identical inputs: same fixture binaries, same command selection, same machine, same `.sandbox/` scratch, same environment except arm variable, same build through `scripts\build.bat`. No enum or library repair, no warning suppression, no limit changes, no watchdog redesign, no handle repair, no commits, no pushes.

Use three permanent regression fixtures and one synthetic coordinator fixture.

1. Warning-free permanent fixture: TML tests emit fixed literal non-event `print`/`println` lines plus normal result events. No `log::warn`, no string `+` in loop, no `--no-check-leaks`, no tracker disable, no output suppression. FACT: file 23, §1 says invalid-free warnings come from `TML_DEBUG_MEMORY` tracker, enabled by leak check, and burst builds one text per line; file 23, §1 says nothing calls `tml_mem_track_set_test_context`, so warning text stays `test=unknown`. HYPOTHESIS: literal output does not trigger tracker invalid frees. FACT: file 23, §2 marks literal `println` allocation and C pipe buffering as not measured. If warnings appear, stop; classify as tracker or codegen issue, not W0 failure.

2. Quiet permanent fixture: tests emit only result events, no payload lines. Used to detect starvation or lost events under W0.

3. Limit permanent fixture: retain silent control that never ends and is ended by limit. FACT: file 23, §2 measured silent control stdout always 264 bytes with one hash and stderr always 73 bytes with different hash each run. Used for genuine limit detection.

4. Synthetic coordinator fixture, not production acceptance: select enough suites/files so runner has more than one program available, using `--run-all`, repeated `--filter` or `--suite`, and `--no-suite` where useful. FACT: file 23, §3 says default is one program per suite up to 25 files, `--no-suite` gives one program per file, repeated filters/suites can select several programs. FACT: file 23, G-216 says exact one, two, or four alive cannot be requested; maximum follows from selection up to 8. Therefore overlap is required evidence, but non-occurrence makes concurrency gate inconclusive rather than passed.

Independent byte oracle and outcome oracle must live outside coordinator classification, in `.sandbox/` analysis only. Byte oracle compares deterministic non-event stdout bytes, byte count, hash, first/last bytes, and trailing bytes after process end. Outcome oracle parses result events, timeouts, crashes, exit status, and requeues independently. FACT: file 23, §5 says exit status is examined only when at least one test lacks result event; file 23, §5 says when every test has result event status changes nothing. FACT: file 23, §5 says reads after end returned 0 bytes in 242 traced runs and `wait` returned no stdout. Do not assume post-end bytes must always be zero; gate them explicitly.

For exact output capture, separate duration-bearing event bytes from deterministic payload bytes. FACT: file 23, §2 measured stdout length and hash vary even when stderr length stays fixed; inferred variation is time, address, and duration. Therefore byte gate must require exact equality for deterministic non-event payload and trailing bytes, while outcome gate compares parsed events with durations masked. A claim that whole stdout is byte-identical across arms would be false by existing measurement.

## Concurrent proof and required cases

Add experimental trace fields only: absolute start time, absolute end time, monotonic start, monotonic end, and pass markers for start/read/wait. FACT: file 23, §4 says current trace records duration from start to end, bytes, hashes, gaps, reads, and post-end reads, but no instant of start or end on shared clock; overlap cannot be read directly. Overlap proof condition: for child pair i,j, record `start_i < end_j` and `start_j < end_i`. Without this, “concurrent coordinator” remains unproven.

Required outcome matrix:

- Noisy child: deterministic literal payload, complete result events, exit 0.
- Quiet child: no payload, complete result events, exit 0.
- Nonzero before complete events: child exits nonzero after partial or no result events. Expect crash or timeout path where no event exists. FACT: file 23, §5 maps abnormal end to timeout status 99/timeout flag or crash only when results are missing.
- Nonzero after complete result events: child reports every test passed, then exits nonzero. This is G-217 probe. FACT: file 23, G-217 says this status is ignored once every test has reported and is not reproduced in kept runs. Old arm and W0 arm may both count pass; oracle must label both “known defect G-217”, not “correct outcome”. This defect must not justify unrelated repair inside W0 scope.
- Limit child: never ends, must be ended by limit. Expect timeout classification, no false crash, no premature kill, no lost already-reported events.
- Trailing bytes probe: deterministic payload ends with known final line and no newline ambiguity; post-end stdout from `wait` must be zero or explicitly counted. FACT: file 23, §5 says stdout returned by `wait` is not appended, stderr is appended; reads after end returned zero in kept traces. Gate: any post-end stdout byte is capture risk; any post-end stderr byte must be classified as appended trailing stderr, not silently mixed into result parsing.

## Recommended metrics, repetitions, thresholds

These are recommendations, not measured facts.

Repetitions: 30 runs per arm on same machine, same binaries, same fixtures, randomized order fixed across arms, plus 5 warm-up runs discarded. Prior runs counted 270 total with one alive each and 242 traced ended programs; those are history, not target. FACT: file 23, §3 and §5.

Thresholds:

- Deterministic non-event stdout byte equality: 30/30 per fixture within each arm; OLD vs W0 equal after duration masking.
- stderr warning count for warning-free fixture: 0 invalid-free lines, 0 `log::warn` lines, tracker enabled. Any warning invalidates “warning-free” claim.
- Parsed event loss: 0 missing result events for complete fixtures in both arms.
- Misclassification: 0 unexplained differences. G-217 post-complete nonzero difference is allowed only as pre-registered known defect with identical OLD/W0 behavior.
- Nonzero before complete events: OLD and W0 classifications identical 30/30; any W0 change fails pacing-only claim.
- Genuine limit: timeout detected 30/30; false-positive timeout in quiet/noisy complete fixtures 0; post-end stdout bytes 0; post-end stderr bytes either 0 or exactly explained and identical across arms.
- Overlap: at least one proven overlapping child pair in at least 25 of 30 concurrent selection runs. Fewer means concurrency evidence insufficient, not W0 pass.
- Pacing harm: report sleeps, yields, passes, longest gap, largest read, loop time, processor time, cycles. FACT: file 23, §4 says trace already records these. No fixed threshold yet; lock forecast later. Gate now: W0 must not increase missed events, post-end bytes, timeout errors, or misclassifications.
- Existing locked gates: unchanged. W0 experiment must not alter test selection semantics, result contract, exit-status contract, enum acceptance, tracker defaults, or warning behavior.

## Code scope

Keep code change bounded to existing experimental machinery:

- `compiler/include/testing/testing_poll_pacer.hpp`: retain old rule and W0 only; remove W2 if not needed for this gate; keep counters experimental.
- `compiler/src/testing/testing_coordinator.cpp`: only trace additions for absolute/monotonic start/end and overlap analysis; no production classification changes.
- `Process::pending_output_bytes()` and `progressed` flag remain only because retained rule reads them. FACT: file 23, §6 says they are part of same change.
- No `compiler-tml/` work. No runtime C/C++ changes. No enum/library repairs. No limit changes. No watchdog redesign. No handle repair.

Permanent regression fixture is normal TML test path with tracker enabled. Synthetic coordinator fixture remains experimental evidence for pacing and overlap and must not become production acceptance by itself. FACT: file 23, §3 separates C++ eight-child fixture from runner loop; same separation must remain explicit.

## Cleanup verification

If gates pass, cleanup must leave no production arm switch and no trace. Remove `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, `<windows.h>` include needed only for trace, trace blocks, experimental counters, and pacer switch. FACT: file 23, §6 lists these as experimental. Make W0 default only after gates pass; otherwise delete candidate or retain without production acceptance.

Verification after cleanup:

1. Build only through `scripts\build.bat`.
2. Search source for `TML_EXPERIMENT_POLL_ARM` and `TML_EXPERIMENT_POLL_TRACE`; expected zero hits outside historical docs.
3. Run warning-free, quiet, limit, and G-217 probe fixtures; expected same gates with W0 as sole rule and no trace output.
4. Confirm no environment variable can alter pacing rule.
5. Confirm production runner has one pacing rule, one output path, and no experimental trace branch.
6. Confirm permanent regression fixture runs on same code path that builds user programs; if synthetic fixture uses special selection or trace, state that and keep it out of acceptance.

## Strongest risk

Strongest risk is concurrency evidence cannot be forced: G-216 says alive count is not settable, prior 270 counted runs had one program alive, and current trace cannot prove overlap from timestamps. Adding timestamps expands experimental machinery and can tempt scope creep into coordinator redesign. That risk is controlled by keeping timestamp fields trace-only, bounding code to listed files, and declaring concurrency gate inconclusive if overlap is not observed.

## Evidence changing position

I would support production W0 if cleaned build passes locked gates, warning-free fixture stays warning-free with tracker enabled, deterministic payload bytes match exactly, post-end bytes stay explained, OLD/W0 differ only in pacing counters, overlap is proven in real runner loop, and G-217 remains explicitly reported as open defect. I would reject production W0 if literal fixture still emits tracker warnings, if stdout capture depends on C buffering outside runner control, if overlap cannot be produced without changing limits or watchdog, or if W0 changes any classification outside pacing counters.

## Testable hypotheses for later forecast lock

H1: literal-output fixture produces zero tracker warnings while leak check stays on; falsifier is any `INVALID FREE` line.  
H2: deterministic non-event stdout payload is byte-stable across 30 same-machine runs; falsifier is any hash/length change after duration masking.  
H3: W0 changes only sleeps/yields/pass timing, not events, bytes, timeouts, crashes, or requeues; falsifier is any classification difference except pre-registered G-217 parity.  
H4: selection of at least eight programs produces proven overlap in at least 25 of 30 runs; falsifier is fewer overlaps, in which case concurrent claim stays unproven.  
H5: post-end stdout bytes remain zero and post-end stderr bytes remain absent or exactly trailing; falsifier is any unexplained post-end byte.


---

# Attachment: llm-council/active_judge/outputs/056-cycle6-w0-validation-proposals-C.md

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


---

# Attachment: llm-council/active_judge/outputs/056-cycle6-w0-validation-proposals-D.md

**RECOMMENDATION —** Retain W0 as candidate, not accepted production patch, until concurrent byte-capture and outcome gates pass independently. Keep production scope pacing-only; if G-217 reproduces, record unchanged baseline defect as contract failure, not W0 regression, and withhold acceptance rather than repair unrelated outcome logic.

**HYPOTHESIS —** W0 can preserve exact captured bytes while improving drain responsiveness, but pacing alone cannot satisfy correct-outcome contract when complete passing events precede nonzero exit.

## Reading and evidence boundary

**RECOMMENDATION —** Read “correct outcomes” as requiring both valid test results and correct child-process disposition. Complete passing events must not erase abnormal termination. Read “exact output” as byte-for-byte capture of both streams, without timestamp stripping, whitespace normalization, or duration removal.

**FACT —** Attachment provides finding IDs G-216 and G-217, but no IDs for other section findings. Citations below use file 23 plus section for those facts; assigning new finding IDs would invent dossier metadata.

**FACT —** Existing retained runs establish neither real coordinator concurrency nor predetermined full-output equality: earlier coordinator runs had one live child, and log timestamps, addresses, and event durations varied captured content (file 23, §§2–3). Existing concurrent C++ fixtures exercise `Process` and shared pacing, not coordinator loop (file 23, §3).

**FACT —** Experimental build defaults to old rule and retains arm switch, trace, and pacing counters. Production-default W0 build without that machinery does not yet exist (file 23, §6).

## Smallest separating experiment

**RECOMMENDATION —** First run outcome blocker probe, before broader performance comparison. Use identical prebuilt synthetic fixture under old rule and W0, through real coordinator. Fixture emits valid complete passing events, writes predetermined trailing bytes, then exits nonzero. Independent oracle requires captured bytes to match exactly and abnormal child termination to prevent overall success.

**FACT —** Both suite and single-test coordinator paths consult exit status only when results are missing. Complete passing events followed by nonzero exit have not been reproduced in retained evidence (file 23, G-217).

**HYPOTHESIS —** Both arms will misclassify blocker probe as success. Observed abnormal disposition and unsuccessful overall outcome in both paths would falsify this prediction.

**RECOMMENDATION —** If probe reproduces G-217, stop production-acceptance claim immediately. Report separately:

- **RECOMMENDATION —** “W0 outcome regression” means old rule correct, W0 wrong.
- **RECOMMENDATION —** “Unchanged baseline outcome defect” means both wrong.
- **RECOMMENDATION —** Neither category counts as correct outcome. Neither authorizes outcome repair this cycle.

**RECOMMENDATION —** Continue bounded capture/concurrency experiment only if judge still needs evidence for retaining candidate. That evidence can establish pacing preservation, not full contract satisfaction.

## Same-machine comparison and independent oracle

**RECOMMENDATION —** Use experimental old-rule arm as paired baseline, with same instrumentation enabled in both arms. Build only through `scripts\build.bat`. B must first verify old-rule arm matches pre-change pacing semantics and that switching arms changes no outcome, drain, or limit logic.

**FACT —** Runner can start existing suite binaries without rebuilding when result file is absent; incompatible compiler mark in result file can otherwise trigger binary deletion (file 23, §7).

**RECOMMENDATION —** Keep fixture binaries, manifests, raw captures, and saved result files under `.sandbox/`. Use same selected binaries and inputs for both arms; check binary digests before and after each pair. Preserve result-file state using documented absent-result-file route, restoring it afterward. Do not rebuild fixtures between arms.

**RECOMMENDATION —** Oracle manifest must specify stream bytes, event sequence, child exit status, intended limit behavior, and expected coordinator disposition before execution. Compare raw captured streams byte-for-byte against independently constructed expected files. Hashes and byte counts serve diagnostics, not equality verdicts.

**RECOMMENDATION —** Temporary instrumentation should export coordinator’s final captured buffers verbatim. It must not reread pipes, alter read sizes, add waits, or replace parser. Independent checker must not derive expected bytes from first successful runner capture or copy coordinator’s classification logic.

**RECOMMENDATION —** Validate synthetic protocol once using minimal clean fixture accepted by existing parser. Otherwise malformed synthetic events could mimic missing-result defects.

## Warning-free permanent regression

**FACT —** Current burst fixture concatenates text and calls `log::warn`; tracker reports invalid frees, while logging prefixes timestamps. Literal `println` allocation behavior remains unmeasured. Runtime stderr print functions have no declared TML access in this tree (file 23, §§1–2).

**RECOMMENDATION —** Replace concatenation in proposed permanent regression with repeated fixed literal `println` calls, fixed count, and fixed final marker. Keep tracker enabled. Avoid numeric conversion, logging, dynamic concatenation, library changes, and new runtime functions.

**HYPOTHESIS —** Literal-only fixture will emit no tracker warnings. Any warning, invalid-free count, or required tracker suppression falsifies warning-free fixture proposal.

**RECOMMENDATION —** Establish warning freedom before using fixture as regression. If literals still warn, stop fixture acceptance; do not suppress warning or repair memory tracker, enum handling, or library.

**RECOMMENDATION —** Permanent TML fixture should cover real compiler-generated dispatcher and normal `tml test` path. Its deterministic payload can be checked exactly, but complete generated stream cannot honestly be called predetermined while event durations vary.

**RECOMMENDATION —** Keep exact full-stream and adversarial outcome cases as synthetic coordinator fixtures, distinct from permanent TML regression. Prefer extending existing C++ fixture executable rather than adding runtime code, subject to B confirming build integration. This deliberately bypasses TML code generation and generated dispatcher, but must use production coordinator, `Process`, parser, and classification path. Permanent TML fixture covers bypassed integration; synthetic fixture supplies controlled bytes and exit timing unavailable from dossier’s TML interfaces.

## Concurrent fixture matrix

**RECOMMENDATION —** Select separate programs through normal runner selection, without coverage or concurrency-option changes. Proposed batch contains:

- **RECOMMENDATION —** Noisy child writes fixed alternating stdout/stderr blocks, followed by valid complete events and distinct trailing bytes.
- **RECOMMENDATION —** Quiet child stays alive without output, then emits valid events and exits successfully.
- **RECOMMENDATION —** Child emits start event, writes known bytes, then exits nonzero before result completion.
- **RECOMMENDATION —** Child emits all passing results, writes trailing bytes on both streams, then exits nonzero.
- **RECOMMENDATION —** Silent child remains alive until actual existing runner limit terminates it.

**RECOMMENDATION —** Test trailing suffix both with and without newline. Keep stdout suffix separate from complete protocol-event line so malformed event framing cannot explain failure. Include stream payload larger than single ordinary read, with size chosen from B’s source inspection, not assumed pipe capacity.

**FACT —** Coordinator appends stderr returned by `wait` but not stdout returned there. Previous traced post-end reads returned no bytes, so retained measurements do not exercise nonempty post-end capture (file 23, §5).

**RECOMMENDATION —** Record which drain stage receives trailing bytes. Suffix captured before exit detection proves end-to-end delivery for that run, not correctness of unexercised `wait` stdout handling. If controlled fixture exposes dropped bytes, classify separately; no handle or drain repair this cycle.

**RECOMMENDATION —** Prove overlap with temporary shared-clock records: successful launch, last observation still running, and first observation ended, keyed by child identity. Require another child’s launch to fall before earlier child’s later confirmed-live observation. Launch-to-detection intervals alone can exaggerate overlap.

**FACT —** Existing trace lacks shared-clock start/end instants; current execution maximum follows program selection and machine cap, not `--test-threads` (file 23, §4; G-216).

**RECOMMENDATION —** Require demonstrated noisy/quiet lifetime overlap. Report maximum demonstrated live count, not nominal selected count.

**RECOMMENDATION —** Genuine limit fixture must not self-exit with timeout-like status. Require existing limit branch to fire, timeout evidence to be retained, child to terminate, and coordinator to report timeout. If existing limit makes experiment exceed hour, B must reject feasibility or split experiments; do not shorten limits.

## Measurements and proposed thresholds

**RECOMMENDATION —** Preserve every existing locked gate unchanged. Numerical locked gates are absent from supplied dossier, so B must retrieve and restate them before forecast lock. New checks supplement rather than replace them.

**RECOMMENDATION —** Proposed repetitions, contingent on B’s hour-budget check:

- **RECOMMENDATION —** Run blocker probe for three old/W0 pairs in each outcome path: suite and single-test.
- **RECOMMENDATION —** Run concurrency batch for ten pairs, alternating arm order.
- **RECOMMENDATION —** Run genuine-limit mixed batch for three pairs if existing limit permits; otherwise propose separate bounded experiment before locking predictions.
- **RECOMMENDATION —** Run cleaned production build for three warning-free concurrency repetitions, plus retained locked gates that fit separately bounded experiments.

**RECOMMENDATION —** Hard acceptance thresholds: zero byte mismatches, zero warning emissions, zero incorrect expected outcomes, zero unexpected retries, and demonstrated overlap in every designated concurrent run. These are proposed gates, not measurements. G-217 failures remain visible under outcome threshold.

**RECOMMENDATION —** Record per child raw stream lengths, equality result, exit status, timeout cause, events, classification, retries, observed-live bounds, visit gaps, largest read, and final-drain contribution. Record per run wall time, coordinator-thread processor time, passes, sleeps, yields, and maximum pass duration. Retain individual runs; medians alone hide starvation and missing suffixes.

**HYPOTHESIS —** In proposed paired runs, W0 will produce zero additional byte mismatches or classification differences relative to old rule. Any such difference falsifies preservation prediction, even when both arms fail independent correctness oracle elsewhere.

**HYPOTHESIS —** Under demonstrated noisy/quiet overlap, W0 will satisfy unchanged locked responsiveness and processor-cost gates. Any locked-gate violation falsifies suitability prediction; additional performance thresholds should wait for B’s feasibility report.

## Production scope and cleanup

**RECOMMENDATION —** If all gates pass, production diff should contain only progress detection needed by W0, no pause after productive pass, unchanged idle pacing, and focused permanent regressions. Retain `pending_output_bytes()` only if B demonstrates its necessity for progress accounting. Do not retain generalized old/W2 selection framework.

**RECOMMENDATION —** Remove experimental environment switches, trace writers, counters used only by trace, comparison arms, and instrumentation-only includes. Preserve evidence files under `.sandbox/`, not active production machinery.

**RECOMMENDATION —** Verify cleanup by reviewing touched-file diff, searching source and build inputs for experimental variable names and trace hooks, rebuilding through required script, and rerunning clean-build gates. Set former experimental variables during one clean-build check: they must produce neither arm changes nor trace output. Source review remains necessary; negative runtime observation alone cannot prove removal.

**RECOMMENDATION —** Do not fold existing enum work into pacing patch or claim enum acceptance. B must identify unrelated working-tree changes and dependency risks without modifying frozen `compiler-tml/`. No commits or pushes.

## Strongest risk and position-changing evidence

**HYPOTHESIS —** Strongest risk is mistaking observational equivalence for correctness: identical truncated streams or identical false passes can make paired comparison look clean. G-217 makes outcome risk concrete; nondeterministic historical streams leave capture risk unresolved.

**RECOMMENDATION —** Change position to production acceptance only after independent byte and outcome oracles pass, overlap is demonstrated, warning-free TML regression passes with tracker enabled, locked gates hold, and cleaned production build reproduces results. If G-217 reproduces unchanged, retain candidate without production acceptance.

**RECOMMENDATION —** If W0 alone loses bytes, creates wrong outcomes, or violates locked cost gates, reject retained pacing candidate. If both arms expose adjacent defect, preserve separating evidence and stop at scope boundary. Historical gate events and enum acceptance remain open.


---

# Attachment: llm-council/active_judge/outputs/056-cycle6-w0-validation-proposals-E.md

**Position.** Yes, W0 can become isolated production patch, but only after one separating scenario never yet run: real coordinator loop with several children alive, since every kept run had exactly one child alive (file 23, §3 MEASURED: 270 of 270 runs). G-217 stays open defect, measured identically on both arms, never counted as correct outcome and never repaired in this cycle. Production patch afterwards is small: delete switch and trace, keep pacing piece reduced to W0.

**Facts that bind design.**
- W0 lives only in experimental build; env var `TML_EXPERIMENT_POLL_ARM` selects rule; unset means old rule (file 23, §6 CODE). Same binary gives both arms — cleanest same-machine baseline.
- Concurrency cap 8, not settable; `--test-threads` sets compile workers only (file 23, G-216). Overlap must come from selection: `--no-suite` gives one program per test file, `--filter`/`--suite` repeatable (file 23, §3 CODE).
- Trace records per-program duration and start order, no shared-clock instants (file 23, §4 CODE). Overlap provable only by bounds or independent timestamps.
- Post-end reads returned 0 bytes in all 242 traced runs; whether late bytes can arrive there is unobserved (file 23, §5 MEASURED). This is the untested seam W0 timing could open.
- Exit status ignored once every test has result event (file 23, G-217 CODE, not reproduced).
- INVALID FREE lines come from tracker under `TML_DEBUG_MEMORY`, on by default in `tml test`; count matches built-text count 500:500 (file 23, §1, G-212). Which free misses tracker: NOT MEASURED.
- `println` goes to same pipe as events; runner skips non-event lines (file 23, §2 CODE). `eprintln` not callable from TML. `log::warn` writes stderr with time-of-day prefix (log.c:151-221).
- Runner starts on-disk program without building when result file set aside (file 23, §7 MEASURED) — enables identical fixture binaries across arms.

**Smallest separating experiment (S3, concurrent mixed).** Procedure, stated plainly because order matters:

1. B writes fixtures under `.sandbox/` only: (a) noisy-stderr: loop of `log::warn("fixed literal")`, no `+`, no built text; (b) chatty-stdout: `println` of literal lines plus its result events; (c) silent-hang: never ends, ended by limit; (d) trailing-tail: writes known literal byte tail to stdout, then exits immediately; (e) mid-exit: reports k of n tests, then abnormal end. If `tml test` cannot select files under `.sandbox/`, B reports that as feasibility blocker; fallback is explicit file arguments if supported — no repo test files added at experiment stage.
2. Build fixture programs once via `scripts\build.bat` path; set result file aside per file 23 §7 practice; verify fixture binaries byte-identical before and after every run, as in request 054.
3. Arm OLD: experimental build, `TML_EXPERIMENT_POLL_ARM` unset. Arm W0: same binary, var set to W0. Identical fixture binaries, identical command, same machine, interleaved order (OLD,W0,OLD,W0…) to cancel drift.
4. One command selects 8 programs: 3×(a), 2×(b), 1×(c), 1×(d), 1×(e). Eight exceeds nothing: cap is 8 (G-216).
5. Repeat 30 times per arm (recommendation, not measurement). Expected wall: fixtures of a few seconds each, so well under one hour including build.

**Proof of overlapping lifetimes.** Two independent legs. Leg 1, trace bounds: starts are sequential within one pass; measured start pass median 9.2–9.5 ms, max 22.6 ms (file 23, §3). If each child lives ≥3 s, 8 starts fit inside ~200 ms, so lifetimes must overlap; trace start order plus per-program duration bounds this (file 23, §4). Leg 2, independent oracle: each fixture emits `log::warn` marker at start and end; time-of-day prefixes in captured stderr give wall-clock interval per child, parsed by oracle outside coordinator. Overlap accepted when ≥2 children share interval for ≥90% of run window in 30/30 runs (recommendation). If TML lacks any way to bound child duration ≥3 s (sleep or spin), B reports it; then leg 1 alone with duration bounds still separates.

**Independent byte and outcome oracle.** Script in `.sandbox/`, not the coordinator, not the trace. For stdout: expected literal content plus event lines is known; oracle asserts captured stdout contains expected tail bytes of fixture (d) in 30/30 runs, both arms — this is the trailing-bytes gate. For stderr: normalize only the two known-variable fields — time-of-day prefix per log.c format and address per warning format (mem_track.c:207-241) — then compare residue byte-exact; line counts fixed constants. Outcomes: oracle asserts per-fixture class (passed, timeout with status 99 for (c), crash for (e)) from coordinator output, cross-checked against fixture intent. Genuine limit detection gate: (c) yields timeout classification 30/30, never pass, never crash.

**Warning-free fixture, tracker on.** Fixture (a) uses literal-message `log::warn`; HYPOTHESIS: zero INVALID FREE lines, because observed warnings track built-text frees 1:1 (G-212, G-206). Tracker stays on, nothing suppressed, no flag changed. If B measures >0 INVALID FREE from literal `log::warn`, that is adjacent tracker defect: per known choices, do not repair; revise scope — noise moves to stderr via more literal `log::warn` accepting the lines as normalized noise, and defect is filed. Fixture is explicitly synthetic coordinator fixture; permanent regression promoted later (below) is the TML-through-real-runner set, and the uncommitted C++ `tml_process_tests` stays synthetic-only since it bypasses runner loop (file 23, §3 CODE) — kept only where it tests `Process` drain code the real loop uses.

**G-217, explicit.** Add variant (f): synthetic child printing complete pass events for all tests, then exiting status 3. Prediction: both arms classify pass — the defect, unchanged. Oracle asserts this expected-defective outcome and labels it KNOWN-DEFECT G-217, so any future change flips assertion loudly instead of silently. G-217 does not block W0 acceptance because W0 is pacing-only and status handling is identical code on both arms (file 23, §5 CODE); it also justifies no repair here — out of scope, stays open alongside historical gate events and enum acceptance. No TML-level reproduction attempted; none exists in kept runs (G-217, not measured).

**Metrics, repetitions, thresholds (all recommendations, none measured).** Per run: captured stdout/stderr bytes and hashes both arms; per-fixture class; requeues; longest gap between visits; largest single read; post-end read bytes; loop wall time, processor time, cycles (trace summary line, file 23, §4). Gates: byte-exact oracle match 30/30 per arm; trailing tail present 30/30; classes correct 30/30 except (f) expected-defective; overlap proven 30/30; post-end read bytes recorded but not gated (any nonzero value with correct totals is acceptable and itself new evidence about the file 23 §5 seam). Existing locked gates from prior decisions remain unchanged and must also pass; this cycle adds, never relaxes.

**Production patch scope, after gates.** In coordinator: delete trace blocks, env-var reads, and the `<windows.h>` include the trace needs (file 23, §6 CODE). In `testing_poll_pacer.hpp`: reduce to W0 unconditionally; delete old-rule and W2 branches and arm selection; keep `Process::pending_output_bytes()` and `progressed`, which the rule itself reads (file 23, §6 CODE). No production arm switch, no trace left. Promote fixtures (a)–(d) from `.sandbox/` to permanent TML regression through real runner; document (f) as G-217 probe, not regression. Cleanup verification, stated plainly: grep tree for `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, and the trace's windows include — expect zero hits; build only via `scripts\build.bat`; run full existing suite plus promoted fixtures; diff coordinator against of-record source showing only pacing reduction. Rollback path is the archived of-record binaries already kept as practice (file 23, §6), not a runtime switch.

**Strongest risk.** The unobserved post-end seam under concurrency: W0 changes visit timing, and no kept run ever delivered bytes through post-end reads (file 23, §5), so if W0 can cause a final result event to arrive late and be dropped, a passing test flips to crash exactly when several children are alive — the case never measured (file 23, §3 NOT MEASURED). S3(d) targets precisely this. Secondary risk: W0 busy-spins processor time when any child progresses; hence metric H4.

**Evidence that flips me.** Any single lost trailing byte or misclassification on W0 with correct OLD in 30 runs → retain candidate without production acceptance. INVALID FREE from literal `log::warn` → warning-free TML fixture impossible without unrelated repair → bounded-scope revision. B finds `.sandbox/` fixtures unselectable and no explicit-file path → experiment needs revised placement before any run.

**Hypotheses for forecast lock.** H1: W0 loses 0 trailing bytes, 30/30; wrong if ≥1 loss. H2: fixture (f) classified pass on both arms (G-217 unchanged); wrong if crash. H3: literal `log::warn` yields 0 INVALID FREE; wrong if >0. H4: W0 loop processor time ≤1.5× OLD under S3 mix; wrong if above. H5: overlap ≥2 children for ≥90% of window in 30/30; wrong otherwise. H6: silent-hang classified timeout, status 99, 30/30 both arms; wrong if any pass or crash.

**Checks for B before lock.** Whether `println` of literal allocates or frees (file 23, §2 NOT MEASURED) — affects fixture (b) noise floor. Whether TML can bound child lifetime ≥3 s. Whether runner selects `.sandbox/` fixtures. None of these change design shape; each has stated fallback.


---

# Attachment: llm-council/active_judge/outputs/056-cycle6-w0-validation-proposals-F.md

W0 can become isolated production patch only if same-machine evidence separates pacing behavior from coordinator defects. G-217 blocks production acceptance of any claim that “all outcomes are correct” when fixture includes complete result events followed by nonzero exit; retain W0 only as candidate if that defect remains unchanged.

**FACT** — Runner supports up to eight concurrent programs, but no command-line control selects an exact concurrency level. Selection must create several programs, likely via `--no-suite`; `--test-threads` affects compile workers only. File 23, G-216.

**FACT** — Prior W0 evidence has no concurrent runner execution: every counted run had one alive program. File 23, section 3.

**RECOMMENDATION** — Smallest separating experiment: use existing experimental coordinator only, with old-rule baseline and W0 arm, and run identical already-built fixture binaries and identical inputs on same Windows machine. Select at least eight one-file programs with `--no-suite`, so runner fills its normal maximum if work remains. Do not alter concurrency limit, watchdogs, handles, enum code, libraries, or runtime code.

**RECOMMENDATION** — Build fixture binaries once through `scripts\build.bat`, preserve their byte identity with hashes recorded before baseline, W0, and cleanup checks. Run binaries from disk with result file handled as prior disk-start runs require. File 23, section 7 says this path exists and prior programs were checked unchanged.

**RECOMMENDATION** — Baseline must be pre-W0 old coordinator rule, not merely experimental binary with environment variable unset. Then run retained W0 with same fixture executables, selection, command line, environment except arm choice, and input files. This distinguishes code-path change from fixture rebuild or compiler variation.

**FACT** — Existing experimental build defaults to old rule when no variable is set; no build exists whose default is W0, and arm switch plus trace remain experimental. File 23, section 6.

**RECOMMENDATION** — Do not call default-arm experimental run sufficient old-rule baseline. Use actual unchanged old-rule executable if available. If unavailable, label comparison “experimental old-arm versus W0,” not historical baseline.

**RECOMMENDATION** — Add only temporary experimental diagnostics needed for proof:
1. Per-child monotonic start and end timestamps on same coordinator clock.
2. Per-child raw stdout and stderr byte capture written under `.sandbox/`, with binary-safe encoding or exact byte files.
3. Fixture ID, binary hash, argument list, exit status, timeout flag, parsed events, and final coordinator classification.
4. Per-read sequence record: child ID, stream, byte count, and order.

Remove all diagnostics before production patch. Do not leave `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, trace files, arm-selection code, or diagnostic output in production code.

**FACT** — Current trace records lifetime but lacks shared start/end instants, so it cannot directly prove overlapping lifetimes. File 23, section 4.

**RECOMMENDATION** — Define overlap as two child intervals satisfying `start_A < end_B` and `start_B < end_A` on this shared clock. Require at least one such pair in every accepted repetition. A mere “eight selected” result proves nothing.

**RECOMMENDATION** — Fixture set must contain these roles, all compiled with ordinary `tml test` leak checking enabled:
- Quiet valid-pass child. No user output beyond dispatcher events.
- Noisy valid-pass child. Emits literal stdout markers before, between, and after test-result activity where language semantics permit.
- Mixed noisy/quiet children concurrently.
- Silent no-result child that remains alive until existing coordinator limit classifies it as timed out.
- Child with trailing stdout bytes after complete result event.
- Child with complete result event followed by nonzero exit.
- Child with nonzero exit before any complete result event.

**FACT** — `println` writes stdout into same pipe as test events, and runner ignores non-event lines when parsing. File 23, section 2.

**FACT** — TML has no declared callable stderr API; runtime `eprint` and `eprintln` are not named by TML library or compiler sources. File 23, section 2.

**RECOMMENDATION** — Use stdout literal markers for deterministic fixture payload. Do not use `log::warn` for payload oracle: its time and address content varies. Do not use current burst construction for warning-free regression.

**FACT** — Burst warnings come from tracker invalid frees, and output varies in content across measured runs because warning lines contain time and addresses. File 23, section 1 and section 2.

**RECOMMENDATION** — Warning-free fixture means a TML fixture run under default leak checking, with tracker enabled, whose captured stderr has zero `INVALID FREE` lines and no other warnings. Do not pass `--no-check-leaks`, disable tracker, suppress warnings, or reinterpret warning output as acceptable. Voice B must first verify literal-only fixture emits zero tracker warnings under default test build; this is not established by dossier.

**HYPOTHESIS** — Literal `println` markers may avoid burst-style invalid frees. File 23 explicitly says allocation/free behavior of literal `println` is not measured. This hypothesis fails if one default-leak-check fixture run emits any tracker warning.

**RECOMMENDATION** — Use two independent oracles:
- Byte oracle: compare `.sandbox/` raw captured streams against fixture-specific expected byte protocol, including marker order, marker multiplicity, trailing marker presence, and no unexpected stderr. It must inspect raw bytes, not coordinator hash alone.
- Outcome oracle: independently parse expected result-event protocol and compare expected test states, process exit, timeout, retries, and coordinator final classification.

Coordinator trace hash/count is supporting evidence only, not independent byte oracle, because same coordinator under test produces it.

**FACT** — Current trace has only byte counts and FNV-1a hashes, and post-end stdout is not appended by `wait`; stderr is appended. File 23, sections 4 and 5.

**RECOMMENDATION** — Explicitly test trailing-byte handling with a marker whose expected location is after completed result event. Verify marker appears in raw stdout capture, then verify whether parser ignores it as intended. If marker is absent, report capture defect; do not infer pacing result.

**FACT** — Existing traces saw zero post-end reads on both streams in all counted ended programs. This does not prove post-end-byte handling. File 23, section 5.

**RECOMMENDATION** — Define genuine limit detection narrowly: silent child emits no result event, remains alive until coordinator existing limit action, has timeout flag or documented limit classification, and differs from nonzero-before-event child. Do not alter limit values. A naturally exiting child is not limit evidence.

**FACT** — Exit status determines crash/timeout only when one or more expected result events are absent. File 23, G-217.

**RECOMMENDATION** — Treat complete-event-plus-nonzero-exit as a locked known-bad baseline observation. Expected current outcome is coordinator pass despite nonzero exit, if fixture can be made. Record it as G-217 reproduction, not correct outcome, and do not repair it in W0 scope.

**RECOMMENDATION** — For nonzero-before-event fixture, expected outcome is crash for nonzero status other than limit status, or timeout for existing timeout status/flag. Voice B must establish exact fixture mechanism and expected status from existing language/test facilities before execution. If no existing TML mechanism can produce these cases, omit no requirement silently; mark fixture infeasible and retain W0 without production acceptance.

**FACT** — G-217 has not been reproduced, and no kept run combines complete passed events with nonzero exit. File 23, G-217.

**RECOMMENDATION** — Permanent regression should contain only warning-free TML fixture source and runner-level assertions that exercise real `tml test` coordinator path. A C++ `tml_process_tests` addition may be a synthetic coordinator fixture for byte-exact child behavior, but cannot substitute: it does not run through runner loop. File 23, section 3.

**RECOMMENDATION** — Proposed repetitions: 20 old-rule and 20 W0 runs, within one-hour cap. Accept W0 pacing claim only if every W0 run has: proven overlap, exact byte-oracle success, outcome-oracle success except explicit G-217 known-bad case, quiet/noisy mix success, trailing-byte success, and genuine-limit success. Require old-rule baseline to pass same non-G-217 oracle checks. Any mismatch is failure, not flake.

**HYPOTHESIS** — W0 will preserve bytes and classifications under concurrent noisy/quiet load because W0 changes pacing after observed progress, not parsing or classification. This is unmeasured. It is disproved by one W0-only oracle mismatch with identical fixture binary/input and a passing old-rule counterpart.

**HYPOTHESIS** — W0 may expose starvation or capture-order defects when several children start in one pass, because starts occur before reads and concurrent runner behavior is unmeasured. File 23, section 3. This is strongest risk. One failed overlap run, missing marker, wrong outcome, or limit misclassification disproves readiness.

**RECOMMENDATION** — Cleanup verification: rebuild through `scripts\build.bat` after removing experimental files and instrumentation; inspect source for `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, trace writers, and temporary timestamp/raw-dump code; run locked existing gates plus permanent regression on normal production path. Confirm no `.sandbox/` artifact is read by production code. Do not commit or push in this cycle.

Position changes if Voice B shows existing TML facilities cannot create trailing output or controlled nonzero exits after/before events, or cannot capture raw bytes independently without prohibited production changes. Then W0 may remain retained candidate with concurrent noisy/quiet and limit evidence only; it cannot receive production acceptance for full contract.


---

# Attachment: docs/analysis/general-review-2026-12/23-what-a-test-can-write-and-how-programs-run-together-2026-12-06.md

# 23 — What a test can write, and how the runner runs several programs at once

**Question this file answers:** the council's next cycle checks the retained
way of reading a test program's output (rule W0: no pause after a pass that
read something) with a clean test and with several programs alive at once
(decision 11 and plan 12 of the judge). What is known, from the code and from
the runs already kept, about the warnings of the burst test, about what a test
program can write with content known in advance, about how the runner runs
several programs at once, about what it does with an exit status and with a
program's last bytes, and about what in the work tree is experimental?

**Short answer.** The warnings come from the memory tracker that `tml test`
builds into every test program by default; the burst test triggers one per
line by building a text for each line. No program run through the runner so
far has a standard error whose content is known in advance: every log line
starts with the time of day and every warning carries an address, so only the
length repeats. The runner starts up to 8 programs at once and nothing on the
command line changes that number; in the comparison of request 054 one
program was alive at a time, in all 270 runs. The trace of the experimental
build records how long each program lived, not when it started or ended. The
exit status of a program is looked at only when one of its tests has no
result. The reads the runner makes after a program ended returned nothing in
any of the 242 traced runs.

**How this was done.** Read on 2026-12-06 between 04:50 and 05:02 by voice B
in the work tree: v0.3.96 with the enum repair and the experimental runner
change, both uncommitted. Two read-only helpers located code. Nothing was
built or run for this file; the counts come from the traces and logs kept
from request 054 (04:16 to 04:29), counted again at 05:00. Facts only: no
proposal, and no reading of how the next change should be made. Labels:
**CODE** (read in source by the author of this file), **HELPER** (reported by
a read-only helper with file and line, not read again by the author),
**MEASURED** (counted, with its date), **INFERRED**, **NOT MEASURED**.

---

## 1. Where the "INVALID FREE" lines come from

- CODE (`compiler/runtime/memory/mem_track.c:207-241`). `tml_mem_track_free`
  looks the freed pointer up in the tracker's table. When it is not there it
  counts an invalid free and writes one warning through the runtime's log:
  `INVALID FREE: <address> (not tracked — double free or foreign alloc)
  test=<name>`.
- CODE (search over the C and C++ files under `compiler/`). The name after
  `test=` is set only by `tml_mem_track_set_test_context`
  (`mem_track.c:509`). Nothing calls it, so the text is always
  `test=unknown`.
- CODE (`compiler/runtime/memory/mem.c:66, 174, 192, 211, 436`;
  `compiler/src/cli/builder/builder_helpers_runtime.cpp:94`;
  `compiler/src/cli/commands/cmd_test_args.cpp:152-157`). The tracker is in a
  program only when the runtime is compiled with `TML_DEBUG_MEMORY`. The
  builder passes that flag when the leak check is on (HELPER:
  `builder_helpers_runtime.cpp:92-95`), and `tml test` has the leak check on
  by default (HELPER: `cmd_test.hpp:175`). `--no-check-leaks` turns it off.
  INFERRED: a program built without the tracker prints none of these lines
  and frees the same pointers.
- CODE (`compiler/tests/runner_output_burst/output_burst.test.tml:51-57`).
  The burst test builds each line as
  `"burst line " + number.to_string() + tail` and passes it to `log::warn`,
  500 times.
- HELPER (`compiler/src/codegen/llvm/expr/binary_ops.cpp:777-798`,
  `compiler/src/codegen/llvm/core/runtime.cpp:566-617`,
  `compiler/runtime/memory/str_free.c:135-179`). `+` on two texts becomes a
  call that appends in place, reallocates or allocates. The right operand is
  freed at once; the temporaries of a statement are freed at its end.
- NOT MEASURED. Which of those frees meets a pointer the tracker does not
  hold. The interning program (G-206) and this test (G-212) show the same
  count: 500 warnings for 500 built texts.

## 2. What a test program can write, and what of it is known in advance

- CODE (`compiler/runtime/core/essential.c:359-381`). `print` and `println`
  write with `printf` to standard output; nothing is flushed there. They
  write nothing while the flag `tml_suppress_output` is set.
- CODE (`essential.c:110-126`; `compiler/src/cli/builder/object_compiler.cpp:905`;
  search over `compiler/`). The flag is set only through
  `tml_set_output_suppressed`. A test program exports that function; no C or
  C++ source of the compiler or of the runtime calls it. INFERRED: in a test
  program started by the runner the flag stays 0, and a test's `println`
  goes into the same pipe as the result events.
- CODE (`compiler/src/testing/testing_coordinator.cpp:550-562, 703-715`).
  The runner splits the standard output it captured into lines and skips
  every line that does not parse as an event.
- CODE (`essential.c:391-409`; search over `lib/` and `compiler/`). The
  runtime has `eprint` and `eprintln`: `fprintf` to standard error, never
  suppressed. No TML library file and no compiler source names them: TML code
  has no declared way to call them today.
- CODE (`compiler/runtime/diagnostics/log.c:151-221, 224-262`). `log::warn`
  ends in `fprintf(stderr, "%s %s [%s] %s", time, level, module, message)`
  and a second `fprintf` for the line end. Every line starts with the time of
  day.
- MEASURED (traces of request 054, counted again 2026-12-06 05:00). What the
  runner captured differs from run to run even where its length does not:
  - interning program, rule W0, 60 runs: standard error always 59,820 bytes,
    60 different content hashes; standard output 345 or 347 bytes, 20
    different hashes;
  - burst test, rule W0, 10 runs: standard error always 119,000 bytes, 10
    hashes; standard output 390 or 392 bytes, 7 hashes;
  - the silent control (a test that never ends and is ended by its limit), 31
    runs over the three rules: standard output always 264 bytes with one
    single hash; standard error always 73 bytes, a different hash in every
    run.
- INFERRED. What varies is the time of day in each log line, the address in
  each warning and the duration in each result event. The only content that
  repeated is the standard output of a program that wrote no result event.
- NOT MEASURED, and not settled by reading: whether `println` of a literal
  text allocates or frees anything; how the C library buffers standard output
  into a pipe. HELPER: the result events themselves are written with `printf`
  by the generated dispatcher (`compiler/src/testing/testing_dispatcher_gen.cpp`).

## 3. How the runner runs several programs at once

- CODE (`testing_coordinator.cpp:341-461`). One loop in one thread. Each pass
  first starts programs, one after another, while fewer than the maximum are
  running and work is waiting; then it visits each running program once (read
  standard output, read standard error, check for the end); then it applies
  the pacing rule.
- CODE (`testing_coordinator.cpp:146-151`, `cmd_test.cpp:187-190`,
  `cmd_test_args.cpp:102-104`). The maximum is the smaller of 8 and the
  number of logical processors (32 on this machine, so 8), or 2 with
  `--coverage`. No option changes it: `--test-threads=N` sets the number of
  compile workers only (finding G-216 below).
- CODE (`compiler/include/testing/testing_coordinator.hpp:60`,
  `testing_coordinator.cpp:200-214`, `cmd_test.cpp:186`,
  `cmd_test_args.cpp:82-93`). By default there is one program per suite,
  with up to 25 test files in a suite, started with `--run-all`. `--no-suite`
  gives one program per test file. `--filter` and `--suite` can be given
  several times, so one command can select several programs.
- CODE (`testing_coordinator.cpp:625-675`). When a program ends abnormally
  with tests it never reached, each of those tests is queued again as a
  program of its own (`--test-index=N`): more starts during the run.
- MEASURED (request 054). In each of the 270 counted runs one program was
  alive in the runner. The pass that started it was the longest pass in every
  arm: median 9.2 to 9.5 ms, at most 22.6 ms. During a start the loop reads
  nothing.
- NOT MEASURED. A pass that starts several programs; how long a program
  already started stays unread while others are started; any run of the real
  runner with two or more programs alive.
- CODE (`compiler/tests/testing/testing_process_drain_test.cpp`,
  uncommitted). The C++ fixtures (target `tml_process_tests`, 21 tests) do
  run eight children at once, with content known in advance, through the
  helper `Process` and the shared pacing piece. They do not go through the
  runner's loop.

## 4. What the trace of the experimental build records

- CODE (`testing_coordinator.cpp:825-866, 894-904`). One line per ended
  program: rule, suite, test index, exit code, timeout flag, bytes and
  FNV-1a hash of the captured standard output and standard error, the class
  the runner gave, the tests passed, failed, crashed and timed out in that
  program, the tests queued again, the passes, the longest gap between two
  visits, the largest single read, the bytes of the reads made after the
  end, and the time from start to end. One summary line per call: passes,
  sleeps, yields, loop time, processor time and cycles of the loop thread.
- CODE (same lines). It records no instant of start and no instant of end on
  a shared clock. Whether two programs were alive at the same time cannot be
  read from it directly; the order of the starts and each program's time
  from start to end only bound it.
- The trace exists only in the experimental build.

## 5. Exit status and last bytes

- CODE (`testing_coordinator.cpp:631-682`). With `--run-all` the exit status
  is looked at only when at least one test of the program has no result
  event. Then a test that started and has no result becomes a time-limit
  ending (status 99, or the timeout flag of `wait`) or a crash (any other
  non-zero status). When every test has a result event the status changes
  nothing (finding G-217 below).
- CODE (`testing_coordinator.cpp:758-785`). With one test per program the
  same holds: the status counts only when no event came.
- CODE (`testing_coordinator.cpp:497-513`). When the loop sees that a program
  ended it reads each pipe once more and calls `wait`. What `wait` returns
  for standard error is appended to what was captured; what it returns for
  standard output is not.
- MEASURED (the kept traces: 241 ended programs of request 054 and one of
  request 053, counted 05:00). Those
  reads after the end returned 0 bytes in every run, on both pipes, and
  `wait` returned no standard output in any. INFERRED: everything had been
  taken before the end was seen (the check for the end drains both pipes
  itself, file 20). Bytes that arrive through the reads after the end have
  not been observed.

## 6. What in the work tree is experimental

- CODE (`compiler/include/testing/testing_poll_pacer.hpp`, 145 lines, new).
  The pacing piece holds the old rule, the progress-aware rule with a quiet
  window (0 is W0; 2,000 microseconds is W2), the choice of the rule from
  `TML_EXPERIMENT_POLL_ARM`, and three counters the trace prints.
- CODE (`testing_coordinator.cpp:232-240, 250, 256-339, 473-481, 493-495,
  519-537, 825-866, 879-884, 894-904`). The trace, switched on by
  `TML_EXPERIMENT_POLL_TRACE`, and the `<windows.h>` include it needs.
- CODE. Part of the same change and read by the retained rule itself:
  `Process::pending_output_bytes()` and the `progressed` flag of the loop.
- With no variable set the experimental build runs the old rule. A build
  whose default is W0 does not exist, and neither does one without the
  switch and the trace.
- The binaries in place are those of record (v0.3.96 without the runner
  change). The experimental build is kept as two library files.

## 7. Starting a program that is already on disk

- MEASURED (request 054). With no result file (`tests.json`) in place the
  runner starts a program it finds on disk under the suite's name without
  building it. Every counted run of 054 was made so, and the program file was
  checked unchanged after each run.
- CODE (file 20, section 6). A result file whose compiler mark differs from
  the library in place makes the runner delete every program the file lists.
  The file is therefore set aside for such runs and put back after.

---

## G-216 — The number of test programs alive at once cannot be set, and a comment says it can

**Evidence.**

- CODE. `testing_coordinator.cpp:146-151` takes the maximum from
  `exec_concurrent` and, when that is 0, uses the smaller of 8 and the number
  of logical processors. Its comment reads "Users can override with
  --test-threads=N".
- CODE. `cmd_test.cpp:187` gives `--test-threads` to the compile workers;
  `cmd_test.cpp:190` sets `exec_concurrent` to 2 with `--coverage` and to 0
  otherwise. The help text of `--test-threads` says "Parallel compile
  workers".

**What it means.** A run with exactly one, two or four programs alive cannot
be asked for. The number follows from how many programs the selection gives,
up to 8. The comment misleads a reader of the loop.

**Not measured.** Nothing was run for this finding.

## G-217 — A test program's exit status is ignored once every test has reported

**Evidence.**

- CODE. `testing_coordinator.cpp:631-682`: the branch that turns an abnormal
  end into a time-limit ending or a crash is taken only when the number of
  tests with a result is smaller than the number of tests. The only other
  branch handles a program that wrote no event at all.
- CODE. `testing_coordinator.cpp:758-785`: with one test per program, the
  exit status is read only inside `if (!got_event)`.

**What it means.** INFERRED: a program that reports every test as passed and
then ends with a non-zero status, for example by failing while it shuts down,
is counted as passed. Its status reaches no report.

**Not measured.** Not reproduced: no kept run has a non-zero status together
with every test reported as passed (the MessagePack program ends with status
1 and reports one failed test, so its status adds nothing). Whether any
existing test program ends so.
