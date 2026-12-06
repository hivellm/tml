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
