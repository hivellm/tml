**RECOMMENDATION:** Measure existing fast-path on/off before paying optimized compiler build cost, provided existing controls permit valid comparison. Postpone hybrid development; reject replacing native regression coverage with interpreter-only tests, not every future supplementary interpreter.

### Evidence boundary

**FACT — supplied proposals A–F, references to files 01 and 02:** Original measurement files are not attached here. Citations below identify reported findings, not independently verified measurements. Agreement among proposals supplies no additional measurement.

**RECOMMENDATION:** Read “cheapest experiment” as cheapest valid discrimination among available native-path interventions, not mandate to complete every proposed measurement within budget.

### Strongest objection to each leading option

| Option | Strongest objection |
|---|---|
| **Optimized current compiler** | **HYPOTHESIS:** Faster tests can lose compiler-edit turnaround through longer compiler builds. **FACT — proposal C, file 01, G-007:** Historical optimized/debug result does not measure current optimized compiler. **RECOMMENDATION:** Measure before adopting; include build cost rather than promising historical speedup. |
| **Profile-driven generator fixes** | **FACT — proposals C/D, file 01, G-003 and stated measurement gap:** Generator interval lacks internal CPU profile. **HYPOTHESIS:** Hot work could be necessary specialization or dependency processing rather than cheap formatting fix. Profiling produces diagnosis, not guaranteed improvement; generator fixes also carry direct correctness risk. |
| **Existing fast-path** | **FACT — proposals D/F, file 02, G-023:** Reported bootstrap is about 34 seconds; IR shrinkage is documented, current end-to-end gain is not. **HYPOTHESIS:** Bootstrap can outweigh avoided per-file work, particularly for small inputs. Forcing controls and present correctness remain feasibility questions. |
| **Persistent library reuse** | **HYPOTHESIS:** Correct dependency invalidation, linkage, and specialization ownership can cost more than avoided generation. Compiler edits can invalidate persistent artifacts, so reuse across invocations is not automatically reuse across compiler versions. **RECOMMENDATION:** Require fresh native checks and content-sensitive identity before accepting acceleration. |
| **Startup work** | **FACT — proposals C/D/F, file 01, G-004:** CRC and `tests.json` loading share measured interval. **HYPOTHESIS:** Actual removable hash cost could be substantially smaller; startup gains cannot explain away dominant cold generator time. **RECOMMENDATION:** Separate measurements before choosing fix. |
| **VM/JIT alternatives** | **FACT — proposals C/D, file 02, G-020, G-024–G-028:** Interpreter would bypass shipping generator; existing JIT lacks test integration and has unresolved symbol/loading concerns. **HYPOTHESIS:** Same-IR JIT leaves upstream generation intact, while interpreter avoids it through different implementation with different coverage. Neither currently offers demonstrated end-to-end benefit sufficient to justify integration. |

### Corrections and protocol resolutions

- **FACT — proposals C/D, file 01, G-001:** Full-run linker-share argument mixes current per-link measurements with historical full-run denominator. **RECOMMENDATION:** Withdraw A/E’s “measured roughly 1%” characterization. Small linker share is supported for measured examples, not established for current full run.

- **FACT — proposals C/D, file 01, G-005 and measurement gap:** Source-edit latency remains unmeasured. **RECOMMENDATION:** Correct A/E’s identification of warm unchanged-input runs with TML-edit loop. F’s presentation also needs explicit distinction. Warm execution, result-cache hit, and edited-source recompilation answer different questions.

- **FACT — proposals C/D/F, file 01, G-004:** Combined CRC/index interval is 1.45 seconds. **RECOMMENDATION:** Withdraw A’s attribution of entire interval to CRC and E’s projected hash-only saving. Repeating cached invocations measures combined latency; it does not isolate CRC.

- **RECOMMENDATION:** Do not adopt A/E’s size-plus-mtime compiler identity shortcut. Preserve content-sensitive invalidation; metadata-only identity is insufficient justification for cached correctness.

- **FACT — proposal A, experiment; file 02, G-023 as reported:** A predicts tiny-file end-to-end time below 5 seconds despite reported bootstrap around 34 seconds. **RECOMMENDATION:** Treat that prediction as unsupported unless current bootstrap is demonstrated absent or substantially changed. Always start wall clock before bootstrap and stop after test completion.

- **RECOMMENDATION:** Reject inference “existing fast-path fails, therefore persistent reuse fails.” Existing path may regenerate artifacts each process, overbuild unused libraries, or have path-specific overhead. **HYPOTHESIS:** Persistent reuse can still help stable-compiler invocations even when process-local bootstrap loses. Compiler-edit benefit requires separate measurement.

- **FACT — proposal E, experiment:** E suggests switching to larger suite if forcing flag is absent. **RECOMMENDATION:** Suite size must stay identical between arms. Rerunning larger baseline repairs input mismatch only if both enabled and disabled states remain independently controllable. Automatic threshold alone cannot supply on/off comparison on identical inputs.

- **FACT — proposal E, JIT row; proposal D, file 02, G-025:** E labels predicted assertion crash as factual; D identifies it as unreproduced source-based prediction. **RECOMMENDATION:** Keep suspected unwind crash as hypothesis. Require failing-assertion behavior, not passing tests alone, before declaring JIT viable.

- **RECOMMENDATION:** Reject A’s “profiling risk: none” when bundled with fixes; observation and modification need separate risk assessments. Reject E’s “near zero” forcing cost until B checks controls. Reject F’s unconditional “adopt optimized first” before build-inclusive measurement.

- **RECOMMENDATION:** Replace E’s prediction/falsifier mismatch. A predicted interval and wider failure interval leave ambiguous outcomes; preregister one acceptance boundary.

### Cheapest discriminating experiment

**RECOMMENDATION:** Give B following feasibility-gated protocol. Proposed budget is **60 minutes**, including inspection, builds, measurements, and restoration; this is decision limit, not measured duration.

1. **RECOMMENDATION:** Verify current compiler provenance, supported fast-path controls, cache controls, and build invocation before changing anything. Use only owner’s project folder and `scripts\build.bat`; leave `compiler-tml/` frozen. Do not install tools, copy repository, create worktrees or temporary directories, or send artifacts off-machine.

2. **RECOMMENDATION:** Fix input set before measurements. Prefer exact `std/json` suite used in reported baseline, provided both fast-path states can be forced on that input. Record source bytes or content identities, discovered test IDs, compiler content identity, options, concurrency, environment, linker, and logging configuration. Verify path activation from logs or code-supported instrumentation rather than infer it from elapsed time.

3. **RECOMMENDATION:** Establish equivalent cold selected inputs through supported cache bypass or persistent, isolated benchmark cache namespaces inside project folder. Do not delete caches. Verify incremental/object misses and disable result-cache reuse. If controls cannot establish equivalent states without destructive changes, stop cold comparison and report limitation. `--no-cache` alone is not proof: **FACT — proposals C/D, file 01, G-005:** Reported warm executions retained object reuse.

4. **RECOMMENDATION:** Compare debug fast-path off/on with identical inputs and cache state. Repeat in reversed order if budget permits. Primary metric is complete process wall time, including startup, artifact bootstrap, generation, linking, and execution. Record bootstrap separately for explanation, not subtraction. Record generator time, cache outcomes, executed IDs, failures, crashes, timeouts, and exit status. Report individual results, not fastest run.

5. **RECOMMENDATION:** Apply correctness gate before speed judgment. Require matching discovered and executed test IDs, matching expected outcomes, no unexpected cache hits, and no new verifier failures, crashes, or timeouts. If time permits, run same reversible failing assertion through both arms, require expected nonzero status and test identity, then restore exact original bytes. Do not mix edited input into unchanged-input timing pairs.

6. **RECOMMENDATION:** Build current optimized compiler only if supported build duration fits remaining budget while leaving measurement time. Run same input, controls, and fast-path states. Record actual build wall time separately. Do not compare stale release against current debug. If only optimized fast-path-off fits, compare it against debug fast-path-off; do not mix optimization and reuse effects.

**RECOMMENDATION — fallback:** If existing flags cannot force fast-path without rebuilding, defer fast-path comparison. Do not change suite size or threshold constant to manufacture build-free comparison. Proceed with current optimized/debug comparison if supported build fits. Otherwise capture available profile of current same-input baseline and report missing counterfactual; no architecture change follows from inability to measure.

### Decision thresholds and independent predictions

**HYPOTHESIS — preregistered prediction:** On fixed `std/json` input, existing fast-path will reduce cold end-to-end wall time by **less than 25%**, including bootstrap. Valid reduction of **25% or more** disproves prediction. This deliberately dissents from E’s large-gain expectation.

**HYPOTHESIS — preregistered prediction:** Current optimized compiler, with fast-path disabled in both arms, will reduce cold end-to-end wall time by **at least 20%** against current debug compiler. Smaller reduction disproves prediction. Both thresholds are proposed predictions, not measurements.

**RECOMMENDATION:** Promote fast-path for that workload only after correctness passes and repeated same-input wall time improves by **at least 25%**. Lesser gains remain observations, not proof that persistent reuse lacks value. Promote optimized compiler for test execution after correctness passes and **at least 20%** gain; compiler-edit adoption additionally requires favorable build-inclusive turnaround.

**RECOMMENDATION:** Compare complete alternatives explicitly:

- Debug with fast-path off: debug build cost plus measured test wall time.
- Debug with fast-path on: same debug build cost plus bootstrap-inclusive test wall time.
- Optimized with either state: optimized build cost plus corresponding test wall time.

**RECOMMENDATION:** Report experiment setup cost separately from recurring developer cost. Do not charge optimized build to optimized arm while silently treating debug rebuild as free. If comparable debug build cost is unavailable, report compiler-edit comparison incomplete. Amortize build cost only over stated owner workload, not invented invocation frequency.

### Dissent, coverage, and evidence that changes position

**RECOMMENDATION:** Prefer D’s postpone framing over A/E/F’s categorical rejection. Reject interpreter-only replacement validation during native-generator stabilization. Postpone supplementary hybrid work pending owner-approved scope and demonstrated benefit; current evidence does not falsify every hybrid architecture.

**HYPOTHESIS:** Cached native libraries preserve execution of generated code but reduce frequency of exercising library generation. Same-IR JIT preserves more generation coverage than interpreter, yet changes linkage/loading coverage. Neither deserves blanket “same coverage” label.

**RECOMMENDATION:** B must check whether existing fast-path is test-only. If so, label divergence explicitly and accept experiment only as diagnostic, supplementary acceleration—not replacement for ordinary user-build-path regression checks. Persistent reuse should retain forced-fresh native coverage and validated dependency invalidation.

**RECOMMENDATION:** Change ranking if bootstrap-inclusive fast-path clears threshold, optimized build loses build-inclusive turnaround, profile reveals cheap dominant generator hotspot, or measured source-edit invalidation makes persistent reuse especially valuable. Raise JIT priority only after current relevant-loop measurements show meaningful recoverable downstream cost and failure/isolation checks pass. Do not treat family agreement as evidence for any change.
