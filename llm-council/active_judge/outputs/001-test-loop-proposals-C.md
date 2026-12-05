**RECOMMENDATION:** Reject owner’s VM/interpreter hybrid as near-term test-speed intervention, without deciding its long-term architectural value. First compare current optimized compiler against current debug compiler, then profile costly generation work and test existing library fast-path. Preserve native test coverage while measuring cheaper changes.

### Reading and limits

**RECOMMENDATION:** Interpret “hybrid” as running ordinary tests through VM/interpreter while reserving native compilation for final executables. That changes what passing tests establish; it is not merely replacing linker.

**FACT — file 01, G-001–G-007:** Supplied measurements used current debug compiler, while available release compiler was stale. Linker, generation, cache, and historical optimized-build measurements therefore do not establish current optimized performance.

**HYPOTHESIS:** Best ranking depends on loop. Optimization and generation fixes should matter most after compiler edits; startup work should matter most for result-cache hits. Library reuse could become highest-value structural change, but its actual saving remains unmeasured.

### Separate loops before comparing choices

| Loop | Evidence and interpretation |
|---|---|
| **Cold after compiler edit** | **FACT — file 01, G-005:** Compiler DLL content keys result/object caches, so changed compiler invalidates them. Reported cold baselines are 10.7 s for tiny file and 107.0 s for `std/json`. **RECOMMENDATION:** Count compiler rebuild plus subsequent tests when evaluating developer turnaround; those test timings exclude rebuild. |
| **TML-source edit, stable compiler** | **FACT — file 01, G-005 and “Still being measured”:** Single-test edit invalidation scope was not measured. **HYPOTHESIS:** Local edits can retain substantial reuse, but suite-wide invalidation could erase that advantage. |
| **Warm execution** | **FACT — file 01, G-005:** With result-cache bypass but valid incremental/object caches, tiny file takes 2.6–2.7 s and `std/json` takes 3.46 s. These runs still execute tests. |
| **Result-cache hit** | **FACT — file 01, G-004–G-005:** Tiny file takes 2.06–2.13 s and `std/json` takes 2.44 s; neither compiles nor executes tests. **RECOMMENDATION:** Never present this as execution speed. |

### Independent ranking

**RECOMMENDATION:** Use following order for near-term investment. Gains below are hypotheses or bounded opportunities against attached measurements, not newly measured results. Costs describe work involved, not delivery estimates.

| Rank and choice | Expected gain against cited baseline | Cost and risk | Shipping code-generator coverage |
|---|---|---|---|
| **First: Current optimized compiler build** | **FACT — file 01, G-007:** Historical same-version comparison reported 66.6 s versus 31.5 s. **HYPOTHESIS:** Current cold tiny-file and JSON times will improve materially, but historical ratio may not transfer. Warm/cache-hit gains remain unknown. | **RECOMMENDATION:** Pay supported compiler build cost before changing architecture. **HYPOTHESIS:** Low implementation cost, but build duration and optimized-only bugs can limit immediate benefit. | **FACT — file 02, G-020:** Test/build routing shares generator. **RECOMMENDATION:** Verify current source/options match; do not benchmark stale release binary. |
| **Second: Profile, then fix generation work** | **FACT — file 01, G-003:** Tiny-file generation occupies 8.1–8.5 s of 10.7 s; JSON generation occupies 12.0–12.7 s of 15.6 s. **HYPOTHESIS:** This offers largest measured cold-time opportunity, but recoverable fraction is unknown. | **RECOMMENDATION:** Start with profiling, not generator rewrite. **HYPOTHESIS:** Measurement cost is low if installed profiler works; fixing recursive emission, lookup, reparsing, or allocation may have very different costs and correctness risks. | **RECOMMENDATION:** Keep production generation path and validate emitted programs. Coverage stays on shipping generator, though changed logic needs regression tests. |
| **Third: Existing fast-path, then persistent library artifact reuse** | **FACT — file 02, G-023:** Historical fast-path reduced IR volume but required process bootstrap. **HYPOTHESIS:** Could remove significant repeated generation from 103.8 s JSON compile stage, but no measured saving or break-even exists today. IR-line reduction is not elapsed-time reduction. | **RECOMMENDATION:** Measure existing path before adding persistent artifacts. **HYPOTHESIS:** Forcing existing path may be cheap; correct persistent reuse needs linkage, generic ownership, dependency keys, and invalidation work. | **HYPOTHESIS:** Partial preservation, not blanket equivalence. Tests still compile their own code natively, but cached libraries do not exercise fresh library generation each run. External linkage can also differ from present internal linkage. |
| **Fourth: Startup/hash overhead** | **FACT — file 01, G-004:** Reported fixed cost is about 2.3 s; combined CRC and `tests.json` loading costs 1.45 s. **HYPOTHESIS:** Useful for warm/result-cache loops, smaller relative cold gain. Entire 1.45 s cannot be credited to hashing alone. | **RECOMMENDATION:** Split hash cost from manifest loading before changing keys. **HYPOTHESIS:** Small targeted change is plausible; stale compiler identity would create false cache hits. | **RECOMMENDATION:** Preserve compiler-content invalidation. Execution-path coverage is unchanged on actual runs; result-cache hits still execute nothing. |
| **Fifth: Linker changes** | **FACT — file 01, G-001:** Measured shell already uses LLD; JSON link costs 0.42 s within 107.0 s. **HYPOTHESIS:** Pinning LLD saves nothing in that environment; other link changes recover only part of measured link time unless they affect additional stages. | **RECOMMENDATION:** Favor reproducible selection over runtime DLL restructuring. **HYPOTHESIS:** Removing whole-archive retention can omit needed symbols; DLL changes add deployment/runtime risk. | **FACT — file 02, G-020–G-022:** Generator can remain unchanged. **RECOMMENDATION:** Validate symbol retention and runtime behavior after linkage changes. |
| **Sixth: Existing JIT** | **FACT — file 02, G-024:** Engine exists but is disabled and not connected to tests. **HYPOTHESIS:** Same-IR JIT primarily competes with 0.10–0.42 s links, not 8.1–8.5 s tiny-file generation; net gain could be negative after symbol/loading work. | **FACT — file 02, G-024–G-026:** Integration, symbol handling, suspected Windows unwind failure, and process isolation remain concerns. **RECOMMENDATION:** Postpone test integration. | **HYPOTHESIS:** Same generated IR can preserve generator coverage, but JIT relocation/loading does not test shipping executable linkage. A host subprocess remains necessary until isolation behavior changes. |
| **Seventh: Mega-binary** | **FACT — file 02, G-023, G-030:** Proposed aggregation does not remove per-file library generation. **HYPOTHESIS:** Gain mainly comes from fewer links/processes; attached single-suite baseline cannot establish full-run gain. | **FACT — file 02, G-026, G-029–G-030:** Process-global state and process termination complicate shared execution; historical unified mode had correctness defects. **RECOMMENDATION:** Postpone; do not trade reliable reporting for small-stage savings. | **HYPOTHESIS:** Generator remains covered, but global-state interactions, scheduling, and failure isolation change. |
| **Eighth: VM/interpreter hybrid** | **FACT — file 02, G-027–G-028:** No general interpreter exists; library relies on native operations and external calls. **HYPOTHESIS:** Avoiding LLVM generation could remove much measured cold work, but interpreter preparation/execution costs are unknown. No defensible end-to-end speedup follows. | **HYPOTHESIS:** Highest semantic duplication burden among proposed shortcuts; native FFI and memory behavior make scope large. **RECOMMENDATION:** Reject as present speed intervention, leaving long-term language architecture to owner. | **FACT — file 02, G-020, G-028:** Interpreted execution would not exercise AST-to-LLVM generator used by ordinary builds. **RECOMMENDATION:** Any future hybrid must retain explicit native regression lane; “native only for final executables” is insufficient during compiler stabilization. |
| **Ninth: Alternate backend** | **FACT — file 02, G-020 and “Options compared,” option 8:** Cranelift requires MIR path; current library-heavy tests generally take AST path. **HYPOTHESIS:** Replacing measured 0.086–0.21 s LLVM object generation alone offers little cold benefit. Bypassing AST generation could matter, but entails different lowering coverage. | **HYPOTHESIS:** Backend enablement plus missing MIR support is migration work, not linker fix. **RECOMMENDATION:** Postpone absent separate owner-approved objective. | **FACT — file 02, G-020:** Cranelift forces different pipeline. **RECOMMENDATION:** Do not substitute its passing tests for LLVM shipping-path tests. |

### Where dossier conclusions overreach

**FACT — file 01, G-003 and “Still being measured”:** Generation interval is measured, but internal CPU profile is missing. **HYPOTHESIS:** “Writing text” may include dependency traversal, specialization, repeated parsing, symbol work, and allocation. Fast LLVM parsing does not prove string formatting dominates. **RECOMMENDATION:** Require samples before considering binary IR construction or `IRBuilder`.

**FACT — file 02, G-023:** Current tests embed library definitions with internal linkage. **HYPOTHESIS:** Reuse preserves substantial native coverage only when artifacts come from current compiler with sound dependency keys. It reduces frequency of testing library emission and may change linkage semantics. **RECOMMENDATION:** Keep forced-fresh native checks and compare reuse-on/reuse-off results.

**FACT — file 01, G-001:** Full-run linker-share argument combines current per-link measurements with historical full-run duration. **RECOMMENDATION:** Accept “linking is small in measured examples,” not independently confirmed current full-run percentage.

**HYPOTHESIS:** “JIT cannot help” is too absolute. It could help link-heavy workloads or future workloads after generation becomes cheap; a JIT that also changes reuse would need separate attribution. Current evidence argues against prioritizing same-IR JIT, not against every possible JIT design.

**HYPOTHESIS:** Historical optimized-build improvement can shrink if current hotspots, build flags, cache behavior, or generated workload differ. **RECOMMENDATION:** Treat optimization as cheapest hypothesis to test, not promised halving.

### Cheapest discriminating experiment

**RECOMMENDATION:** Run bounded same-source debug-versus-optimized comparison before adding execution engine. Proposed total budget is **60 minutes including build**; this is a decision limit, not measured build duration.

1. **RECOMMENDATION:** Voice B should verify supported `scripts\build.bat` optimized-build invocation, current debug binary provenance, cache controls, and existing build-duration records. Use only existing project locations; create no temporary directories, worktrees, repository copies, or off-machine artifacts. Do not touch `compiler-tml/`. Reserve **10 minutes** for setup/debug baseline, at most **35 minutes** for build, and **15 minutes** for optimized measurements. If build cannot fit remaining budget, report that constraint and stop before starting it.

2. **RECOMMENDATION:** Use `compiler/tests/compiler/int_literal_inference.test.tml` and `--suite=std/json` on same machine, source revision, inputs, thread settings, shell, and linker. Record uncommitted changes, binary identities, build options, selected generator, linker path, and actual build elapsed time. Do not compare current debug against stale release.

3. **RECOMMENDATION:** Establish genuinely cold selected inputs with supported cache controls. Confirm incremental/object misses in logs: `--no-cache` alone does not establish coldness. If supported controls cannot isolate selected entries without disturbing unrelated state, report this and do not label run cold. Disable result-cache reuse for warm-execution measurements, then separately measure default result-cache hit.

4. **RECOMMENDATION:** Record wall time, front-end/generation intervals where available, LLVM time, link time, execution time, cache outcomes, discovered/executed test counts, failures, and exit status. Use identical logging for both builds. File 01, G-003 reports extra timing instrumentation overhead, so compare like instrumentation with like.

5. **RECOMMENDATION:** Require matching discovery, executed counts, and pass/fail outcomes. Treat zero-test success, unexpected cache hits, crashes, or changed generator routing as invalid performance comparisons. If time remains, make one reversible assertion edit in existing project test file, run with result cache bypassed, record which objects rebuild, and restore exact original bytes.

**HYPOTHESIS — preregistered prediction:** Current optimized compiler will reduce genuinely cold wall time by **at least 25% on both selected workloads**, with unchanged outcomes. Improvement below that threshold on either workload disproves prediction. This threshold is proposed, not derived from historical speedup.

**RECOMMENDATION — decision threshold:** Retain optimized build as first action only if it meets that threshold and build-plus-test turnaround does not worsen owner’s actual compiler-edit loop. A faster test binary does not automatically justify costly repeated full builds.

**RECOMMENDATION:** If build cannot fit budget, cheapest fallback is debug-only cold/warm/result-hit comparison plus one assertion edit. It discriminates cache/startup work from recompilation without claiming to answer optimized-build question.

### Evidence that changes ranking

**RECOMMENDATION:** Move library reuse above profiling fixes if controlled fast-path comparison reduces total cold time by **at least 25%**, including bootstrap, with matching outcomes and verified invalidation. This is proposed acceptance threshold.

**RECOMMENDATION:** Move startup work above generation work if owner’s observed usage is predominantly warm execution or result-cache hits. Move linker/JIT upward only if same-input traces show those stages now dominate relevant loop.

**RECOMMENDATION:** Reconsider interpreter hybrid for speed only with owner-approved scope, demonstrated representative native-feature coverage, measured end-to-end advantage, and retained native regression lane. Until then, optimize path already building user programs rather than make ordinary tests stop exercising it.
