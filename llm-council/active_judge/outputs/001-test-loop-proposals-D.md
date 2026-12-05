**RECOMMENDATION — Postpone owner’s VM/interpreter hybrid as test-speed intervention.** First measure current optimized compiler, then profile IR generation and test existing library fast-path; retain native tests during stabilization. **HYPOTHESIS —** These choices offer better speed-to-risk tradeoff than replacing test execution, without deciding owner’s long-term architecture.

### Reading and evidence limits

**RECOMMENDATION —** Interpret “hybrid” as running ordinary tests through VM/interpreter while reserving native compilation for final executables. Reject that split as sole validation during code-generator work; postpone interpreter development rather than reject its long-term value.

**FACT —** Attachments report debug-compiler measurements, not independent confirmation: tiny cold test takes 10.7 s, including 8.1–8.5 s in IR generation; `std/json` takes 107.0 s, including 103.8 s compilation and 0.42 s linking (file 01, G-003).

**HYPOTHESIS —** These measurements contradict “linker dominates” for measured workloads, but do not establish today’s full-run stage shares. Extrapolating December links against July full-run time mixes workloads and dates; claiming JIT cannot noticeably help *any* loop goes beyond evidence.

**FACT —** Stage labeled IR generation includes library reparsing and body generation; internal CPU profile remains missing (file 01, G-003). Text output exists and LLVM parses it afterward (file 02, G-021).

**HYPOTHESIS —** “Time inside generator” does not mean “time formatting strings.” Generic expansion, repeated lookups, allocation, reparsing, or other work could dominate. Replacing text emission without profiling risks optimizing wrong operation.

### Keep four loops separate

| Loop | Evidence and implication |
|---|---|
| **Cold compiler-edit loop** | **FACT —** Compiler DLL content keys result/object caches; changed compiler invalidates them (file 01, G-005). **RECOMMENDATION —** Measure compiler rebuild plus cold native tests, not tests alone. Library artifacts must invalidate for relevant compiler changes. |
| **TML-source edit loop** | **FACT —** Recompilation after editing one assertion remains unmeasured (file 01, G-005 and its stated measurement gap). **HYPOTHESIS —** Reuse could help substantially, but dependency invalidation determines actual gain. |
| **Warm execution** | **FACT —** With result reuse disabled but incremental/object entries valid, tiny test takes 2.6–2.7 s and JSON suite 3.46 s (file 01, G-005). **RECOMMENDATION —** Verify tests execute; this is not result-cache latency. |
| **Result-cache hit** | **FACT —** Tiny test takes 2.06–2.13 s without compiling, linking, or executing; CRC and result-index loading take 1.45 s together (file 01, G-004). **RECOMMENDATION —** Optimize lookup overhead separately; cached success supplies no fresh execution coverage. |

### Independent ranking

**RECOMMENDATION —** Rank below prioritizes stabilization and compiler-edit turnaround. For unchanged-compiler interactive use, move startup/hash work ahead of generator changes. Cost and gain assessments below are **HYPOTHESES**, not measured implementation estimates.

| Rank and choice | Expected gain against measured baseline | Cost, risk, and shipping-generator coverage |
|---|---|---|
| **First: current optimized compiler build** | **HYPOTHESIS —** Best first candidate for broad cold-run improvement against 10.7 s tiny / 107.0 s JSON baselines. Historical same-version comparison reports 66.6 s versus 31.5 s; transfer today remains untested (**FACT:** file 01, G-007). | **HYPOTHESIS —** Lowest implementation cost, but build cost matters each compiler edit. Optimized build can expose latent bugs. **FACT —** Test/build share generator routing (file 02, G-020). **RECOMMENDATION —** Keep same compiler revision, generator options, and test optimization settings. |
| **Second: profile and fix IR generation** | **HYPOTHESIS —** Largest measured target is tiny test’s 8.1–8.5 s generator interval, not necessarily removable time (**FACT:** file 01, G-003). No defensible speedup estimate exists before CPU profile. | **HYPOTHESIS —** Profiling costs little relative to architectural rewrite; fixes range from local to invasive. Generator changes risk correctness directly. **RECOMMENDATION —** Apply fixes to shared production path; tests then exercise shipping generator. |
| **Third: library artifact reuse and existing fast-path** | **HYPOTHESIS —** Potentially large cold-suite and TML-edit gain, but unknown share of generator time is reusable. Existing fast-path historically reduced per-file IR from about 22,500 lines to 3,000–8,000 while paying about 34 s bootstrap (**FACT:** file 02, G-023). IR shrinkage is not measured wall-time gain. | **HYPOTHESIS —** Testing existing path costs less than designing persistent artifacts. Persistent reuse has medium-to-high linkage, generic-specialization, and invalidation risk. **RECOMMENDATION —** Require equivalent user-build support and fresh native coverage; reuse alone does not prove coverage equivalence. |
| **Fourth: startup/hash overhead** | **HYPOTHESIS —** Strongest warm/cache-hit target: fixed overhead reportedly about 2.3 s, with 1.45 s spent in combined CRC/index work (**FACT:** file 01, G-004). That whole interval cannot be credited to hash removal. | **HYPOTHESIS —** Local optimization cost is low-to-medium; stale-cache acceptance is serious correctness risk. **RECOMMENDATION —** Preserve content-sensitive invalidation. Executed tests retain native generator path; result hits execute nothing. |
| **Fifth: linker changes** | **HYPOTHESIS —** Gain remains below measured entire link interval: 0.10–0.42 s per measured link; tiny baseline already uses LLD (**FACT:** file 01, G-001). Pinning same linker predicts no gain in that shell. | **HYPOTHESIS —** Pinning is cheap; removing whole-archive behavior or changing runtime to DLL costs more and changes symbol/loading behavior. **FACT —** Existing flags and lookup behavior support these distinctions (file 02, G-022). **RECOMMENDATION —** Preserve native generator; verify changed runtime packaging also represents supported user programs. |
| **Sixth: JIT** | **HYPOTHESIS —** Same-IR JIT mainly targets tiny test’s 0.10–0.12 s link, not its 8.1–8.5 s generator work (**FACT:** file 01, G-003). Warm-loop gain could matter after startup fixes, but current net gain could be negative. | **FACT —** Engine exists but is disabled, lacks test integration, and has symbol/archive gaps (file 02, G-024). **HYPOTHESIS —** Integration cost and Windows failure-path risk exceed linker tuning. Same-generator JIT exercises code generation, not shipping static-link/load path. Keep subprocess isolation. |
| **Seventh: mega-binary** | **HYPOTHESIS —** Targets repeated links/processes, not measured per-file generator work. JSON already links once in 0.42 s; combining it further cannot recover its 103.8 s compilation (**FACT:** file 01, G-003). | **FACT —** Planned threaded execution requires panic-state changes; timeout paths terminate process (file 02, G-026, G-030). **HYPOTHESIS —** High isolation/concurrency risk for narrow target. Native generator stays covered; execution topology differs from existing tests and ordinary programs. |
| **Eighth: VM/interpreter** | **HYPOTHESIS —** Could bypass tiny test’s generator interval, but replacement evaluation, FFI, and execution costs are unknown. No evidence supports projected end-to-end gain. | **FACT —** No runtime interpreter exists; libraries use externs, intrinsics, and low-level operations; most tests bypass MIR (file 02, G-020, G-027, G-028). **HYPOTHESIS —** Highest semantic duplication burden among test-only choices. It does not exercise shipping native generator. |
| **Ninth: alternate backend** | **HYPOTHESIS —** Replacing LLVM object emission alone targets tiny test’s 0.086 s or JSON file’s 0.10 s, not generator interval (**FACT:** file 01, G-003). Switching to MIR could change upstream work, but gain is unmeasured. | **FACT —** Cranelift forces MIR, while library/generic cases normally route to AST generator (file 02, G-020). **HYPOTHESIS —** High compatibility burden with no established speed payoff. Test-only backend would not validate shipping LLVM path. |

### Coverage and architectural qualifications

**HYPOTHESIS —** Library reuse preserves generator coverage only conditionally. Building library artifacts through current native generator covers their generation at artifact creation; later tests exercise existing machine code, not regeneration. External rather than internal linkage can expose different bugs, and cached artifacts can conceal invalidation errors.

**RECOMMENDATION —** Require artifact keys to include relevant compiler, source dependencies, target, and options. Retain uncached native checks for generic instantiation, linkage, and representative library bodies. If fast-path exists only in tests, label it explicitly as different code path; accept it only as supplementary acceleration until equivalent user-build behavior is validated.

**HYPOTHESIS —** “JIT cannot help” is too strong. Same-IR JIT cannot eliminate upstream generation merely by removing static linking, but persistent reuse or changed execution scheduling could change other costs. Credit those gains to measured mechanisms, not JIT label.

**FACT —** Windows unwind failure is source-based prediction, not reproduced failure; JIT build viability remains unknown (file 02, G-024, G-025). **RECOMMENDATION —** Do not describe engine as operational for current library tests. Successful assertions alone cannot establish viability; failing assertions and timeouts must also behave correctly.

**HYPOTHESIS —** Historical optimized-build improvement may fail to transfer because current hotspots, compiler version, workload, and build settings differ. Even faster tests can lose overall if optimized compiler rebuild costs outweigh savings.

### Cheapest discriminating experiment

**RECOMMENDATION —** Run bounded paired native measurements before changing execution engine. Use only owner’s machine and existing project folder; store logs under `.sandbox/`. Do not use temporary directories, worktrees, repository copies, self-hosted compiler, or new runtime code.

1. **RECOMMENDATION — Establish provenance and time budget.** Voice B should inspect current source changes, executable/DLL identities, build options, cache controls, and supported release invocation. Use only `scripts\build.bat` for builds. Proposed total budget is **60 minutes**, including inspection and build; reserve **20 minutes** for measurements. If required builds cannot fit remaining budget, skip comparison rather than compare mismatched revisions. Profile current compiler instead.

2. **RECOMMENDATION — Fix baseline.** Use same tiny test and `std/json` suite from file 01, G-003, with same concurrency, environment, logging, and linker. Compare current debug and optimized compilers only if both demonstrably represent same source revision. Record build duration separately. Do not use stale release executable.

3. **RECOMMENDATION — Control cache states.** Voice B should identify exact entries before invalidation and remove only generated cache entries for selected workloads. `--no-cache` alone is insufficient to establish cold state: attachment reports warm object reuse with that flag (file 01, G-005). For each compiler, run cold, then warm with result caching disabled, then populate and measure result-cache hit. Verify logs show intended misses/hits and actual execution counts.

4. **RECOMMENDATION — Measure source edit.** With stable compiler and warm dependencies, make reversible assertion edit in tiny test and rerun without result reuse. Restore exact original contents afterward. Record which inputs recompile. Use changed passing assertion for timing; separately use deliberately failing assertion to verify failure status and reporting.

5. **RECOMMENDATION — Collect discriminating metrics.** Record wall time, startup/hash/index time, front-end and generator intervals where available, LLVM time, link time, execution time, generated IR size, cache status, test counts, failures, and compiler-build time. Use identical logging for paired timing. Capture CPU profile of cold tiny compile with available profiler; if profiling requires tool installation or build instrumentation that exceeds budget, report gap instead.

6. **RECOMMENDATION — Check fast-path only if cheap.** If existing controls allow forcing it without source modification or another build, compare enabled/disabled runs on identical JSON inputs. Include bootstrap in end-to-end timing. Otherwise defer this branch; do not substitute historical IR line counts for timing.

**HYPOTHESIS — Preregistered predictions and falsifiers:** Current optimized compiler will reduce cold native wall time by **at least 25%** on both selected workloads. Either workload below that threshold falsifies prediction. Linking will remain **below 10%** of cold wall time; either workload at or above threshold falsifies that prediction. These are proposed thresholds, not measured facts.

**RECOMMENDATION — Correctness gate:** Accept speed result only with identical discovered/executed test sets, matching normal results, nonzero failure status for deliberately failing assertion, and no new verifier errors, crashes, or timeouts. Report repeated measurements individually where budget permits; do not hide reversals behind best-run timing.

### Evidence that changes ranking

**RECOMMENDATION —** Keep optimized build first only if measured edit-loop savings justify its rebuild cost. Move library reuse above generator fixes if fast-path reduces cold end-to-end time by **at least 25%**, including bootstrap, with correctness gate satisfied; threshold is proposed.

**RECOMMENDATION —** Move startup work first if owner’s actual workload is mostly warm executions or result hits. Raise linker/JIT priority if same-input profiling puts linking at **10% or more** of relevant loop; threshold is proposed, not attachment finding.

**RECOMMENDATION —** Reconsider hybrid intervention if owner accepts supplementary non-native feedback, representative interpreter coverage exists, and native regression checks remain mandatory before shipping. Current attachments establish none of those conditions. A faster test that bypasses broken shipping generator is faster feedback about different implementation, not replacement validation.
