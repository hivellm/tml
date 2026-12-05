**RECOMMENDATION:** Postpone VM/JIT work for test speed, but reject replacing native regression tests with interpreter-only validation. First test existing fast-path when runtime controls permit, then compare current optimized and debug compilers while counting compiler build cost. **HYPOTHESIS:** Native-path changes offer better near-term value, but neither optimized-build gains nor persistent-reuse gains are established for current tree.

## Evidence limits and factual corrections

**FACT — attached proposals C and D, citing file 01, G-003/G-007:** Current measurements concern debug compiler; optimized-build comparison is historical. Original finding files are not attached here, so their contents are available only through these proposals.

**RECOMMENDATION:** Treat repeated citations across voices as shared evidence, not independent confirmation.

- **FACT — proposal A, experiment and option 5; proposal E, experiment; file 02, G-023:** Existing fast-path has documented process bootstrap. **RECOMMENDATION:** Time whole invocation, including bootstrap. A’s tiny-file prediction cannot omit bootstrap or silently assume persistent reuse. Report bootstrap separately only as diagnostic, never subtract it from acceptance metric.

- **FACT — proposal E, experiment:** E permits changing to larger suite when forcing flag is absent. **RECOMMENDATION:** Changing suite only between arms invalidates comparison. Selecting larger fixed workload and rerunning both arms preserves comparability, but does not solve inability to force fast-path off.

- **FACT — proposals A and E, loop summaries; proposals C and D, citing file 01, G-005:** A and E describe warm timings as source-edit latency, while C and D identify actual edit invalidation as unmeasured. **RECOMMENDATION:** Call existing measurements warm, unchanged-input runs. Do not claim measured source-edit performance.

- **FACT — proposals C, D and F, citing file 01, G-004:** CRC and `tests.json` loading share measured interval. **RECOMMENDATION:** Reject A’s attribution of whole interval to CRC and E’s resulting cached-latency forecast. Repeating cached invocations measures combined latency, not isolated CRC cost.

- **FACT — proposals A and E, opening positions; proposal C, dossier critique; file 01, G-001:** Current per-link observations and historical full-run duration underlie claimed full-run linker percentage. **RECOMMENDATION:** Withdraw current full-run percentage claim. Measured examples support small link stages, not established current full-run denominator.

- **FACT — proposal E, JIT ranking; proposals D and F, citing file 02, G-025:** Suspected unwind crash has not been reproduced. **RECOMMENDATION:** E’s “FACT/CODE” treatment conflates source inspection with predicted runtime failure. Record missing registration separately from crash hypothesis.

- **RECOMMENDATION:** Reject inference in A, E and potentially F that unsuccessful existing fast-path broadly demotes persistent reuse. Existing path pays per-process bootstrap; persistent artifacts may amortize generation across processes. Failure caused by bootstrap, incomplete skipping, or implementation defects does not test sound persistent reuse directly.

- **RECOMMENDATION:** Do not adopt A/E metadata-based compiler identity. Size and modification time do not establish content identity; no proposed shortcut here has demonstrated equivalent invalidation guarantees. Preserve content-sensitive identity.

- **RECOMMENDATION:** Do not treat measured run duration as removable JIT overhead. Tests still need execution. Same-IR JIT may change object emission, loading and linking costs, but net saving requires measurement.

## Strongest objection to each leading option

| Option | Strongest objection |
|---|---|
| **Current optimized compiler** | **HYPOTHESIS:** Faster tests may lose overall when optimized compiler rebuild costs more after each compiler edit. **FACT — proposal C, citing file 01, G-007:** Historical speedup does not establish current result. **RECOMMENDATION:** Measure build-plus-test turnaround, not test time alone. |
| **Profile-driven generator fixes** | **FACT — proposals C/D/F, citing file 01, G-003:** Generator interval is measured, internal CPU split is not. **HYPOTHESIS:** Hot work may require risky semantic changes rather than cheap formatting fixes. **RECOMMENDATION:** Separate cheap profiling from unknown-cost fixes; reject claims that text representation itself is established cause. |
| **Existing fast-path** | **FACT — proposals C/D/F, citing file 02, G-023:** Documented bootstrap accompanies reduced per-file IR. **HYPOTHESIS:** Bootstrap can exceed savings on chosen workload; existing controls or correctness may prevent useful comparison. **RECOMMENDATION:** Test feasibility before ranking adoption first. |
| **Persistent library reuse** | **HYPOTHESIS:** Correct artifact boundaries, generic ownership, linkage and invalidation may cost more than expected. Reusing machine code reduces repeated library-generation coverage. **RECOMMENDATION:** Require current-compiler artifacts, dependency-sensitive keys, and forced-fresh native checks. |
| **Startup work** | **FACT — proposals C/D/F, citing file 01, G-004:** Available interval combines hashing and manifest loading. **HYPOTHESIS:** Recoverable share is smaller than advertised, while incorrect identity can silently reuse stale results. **RECOMMENDATION:** Split costs before changing keys; prioritize according to measured usage mix. |
| **VM/JIT alternatives** | **FACT — proposals C/D/F, citing file 02, G-020/G-024/G-028:** Interpreter bypasses shipping generator; existing JIT needs integration. **HYPOTHESIS:** Same-IR JIT retains dominant generation work, while interpreter avoids it by changing implementation under test. **RECOMMENDATION:** Do not combine these distinct objections into universal “JIT cannot help.” |

**RECOMMENDATION:** Preserve dissent explicitly. Reject interpreter-only tests as replacement validation, but postpone rather than categorically reject supplementary hybrid development. Owner can authorize separate architectural objective later.

**HYPOTHESIS:** Library reuse preserves generation coverage at artifact creation, not at every later invocation. Same-IR JIT can retain generator coverage but changes executable linkage/loading coverage. Interpreter feedback needs mandatory native regression lane.

**RECOMMENDATION:** If existing fast-path is test-only, label that divergence. Its measurement can diagnose repeated generation; adoption as primary validation requires equivalent supported user-build behavior or explicit supplementary status.

## Cheapest discriminating experiment

**RECOMMENDATION:** Use staged experiment, not mandatory rebuild before cheap feasibility check. Budget is **60 minutes**, including inspection, builds and measurements; this is proposed limit, not measured duration.

1. **Check feasibility without changing source.** Voice B should inspect supported fast-path controls, cache-bypass controls, generator routing, current binary provenance, and supported optimized/debug invocations through `scripts\build.bat`. Record relevant uncommitted changes and compiler/DLL content identities. Do not touch `compiler-tml/`.

2. **Choose fixed inputs before timing.** Use `std/json` if existing controls can force both fast-path states. Otherwise choose fixed qualifying workload only if both states remain controllable. Use identical input manifest, compiler options, concurrency, logging, shell and linker in every paired arm. Keep tiny-file workload as separate optimized/debug comparison, not substitute fast-path arm.

3. **Establish safe cache control.** Use supported bypasses for result, incremental, object and bootstrap caches. Alternatively, use supported fresh cache namespaces under project folder, retained afterward, if code permits. Verify intended misses and actual execution in logs. Do not delete caches. If controls cannot establish equivalent cache states, report feasibility failure rather than label runs cold. Persistent bootstrap hits must not masquerade as fresh-start performance.

4. **Run current debug fast-path off/on first.** Alternate order across repeated pairs if budget permits. Measure wall time from process launch through test completion, including bootstrap. Record stage times, cache outcomes, selected generator, discovered/executed test IDs, outcomes and exit status. IR size is diagnostic, not acceptance metric.

5. **Build current optimized compiler only if remaining budget supports build and paired measurements.** Use `scripts\build.bat` exclusively. Verify source matches debug baseline and output provenance is identifiable. Repeat same-input off/on measurements where feasible. If build would overwrite required baseline artifacts without supported configuration separation, stop rather than invent repository copies or compare mismatched binaries.

6. **Record compiler build cost separately.** Compare supported current debug and optimized incremental build times for same controlled compiler-source change only if safely feasible within budget. Keep identical test workload and cache-state policy afterward. If debug build cost or matched edit cannot be measured, mark compiler-edit turnaround unresolved. Do not compare clean optimized build against unrelated incremental debug build.

7. **Apply correctness gate.** Require identical discovered and executed test IDs, matching expected outcomes, no new crashes, verifier errors or timeouts, and logs confirming intended path/cache states. Verify known failing assertion still yields nonzero status and expected reporting, outside timed passing runs. Restore any edited file to exact original bytes.

**RECOMMENDATION:** Primary performance metric is end-to-end suite wall time. Compiler-edit metric is compiler rebuild time plus end-to-end test time. For repeated stable-compiler use, report build cost separately and calculate measured break-even invocation count only if optimized tests are faster.

**RECOMMENDATION:** If runtime flags cannot force both fast-path states without rebuilding, defer forced-path experiment. Do not edit threshold and consume extra build merely to preserve preferred experiment. Proceed with current-source optimized/debug comparison if feasible; otherwise collect current-path CPU profile with already available tooling. Report fast-path question unanswered.

### Preregistered predictions and thresholds

**HYPOTHESIS — independent prediction:** On fixed `std/json` inputs, fresh-process fast-path will **not** achieve **25%** end-to-end reduction once bootstrap is included. Reduction of **25% or more**, with correctness gate satisfied, disproves prediction. This tests existing path, not persistent reuse.

**HYPOTHESIS — independent prediction:** Current optimized compiler will reduce cold tiny-file and `std/json` wall time by **at least 20% each** relative to matching debug build. Either workload below **20%** disproves prediction. This predicts tests only, not build-plus-test improvement.

**RECOMMENDATION:** Promote existing fast-path if it delivers **at least 25%** end-to-end reduction with correctness gate satisfied. Below threshold, inspect bootstrap and remaining generation before drawing architectural conclusion.

**RECOMMENDATION:** Prefer optimized compiler for compiler-edit workflow only when measured build-plus-test turnaround improves. Without comparable build costs, recommend it conditionally for stable-compiler runs, not as established compiler-edit win.

**RECOMMENDATION:** Leave source-edit latency explicitly unmeasured unless budget permits separate reversible edit test with stable compiler and verified invalidation. Warm unchanged-input results cannot fill gap.

## Evidence that changes position

**RECOMMENDATION:** Move persistent reuse ahead of generator fixes if measurements identify repeated reusable library work as dominant, even when existing fast-path loses through bootstrap. Move targeted fixes first if CPU samples identify cheap shared-path hotspot.

**RECOMMENDATION:** Move startup work first if measured owner workflow mostly incurs startup rather than fresh generation. Reconsider JIT priority if same-input current traces show substantial removable object/link/load cost.

**RECOMMENDATION:** Reconsider supplementary hybrid work only with owner-approved scope, representative native-feature support, measured end-to-end benefit, and retained native regression coverage. Existing attachments do not establish those conditions.
