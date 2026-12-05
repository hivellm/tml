# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It has been idle since 2026-07-23, at
v0.3.90, in the middle of a stabilisation effort ("ERA 0").

## This debate

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the debate recommends, with evidence.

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

Cross-critique Question A proposals attached. Answer at most 10000 characters. Label claims fact with source, hypothesis, or recommendation. Give strongest objection to each leading option: optimized current compiler, profile-driven generator fixes, existing fast-path, persistent library reuse, startup work, and VM/JIT alternatives. Identify factual errors in other proposals without treating family agreement as independent evidence. Resolve these protocol issues: fast-path end-to-end timing must include bootstrap; failed existing fast-path does not automatically falsify persistent reuse; changing suite size between arms invalidates comparison; source-edit latency remains unmeasured; CRC and tests.json share measured interval; historical full-run denominator cannot establish current linker percentage; suspected unwind crash is not reproduced. Recommend cheapest discriminating experiment within one hour, with same-input baseline, cache controls, metric, correctness gate, thresholds and your independent prediction before results. Compare fast-path on/off versus current optimized/debug build including compiler build cost. State fallback if existing flags cannot force fast-path without rebuilding. Do not authorize destructive cache deletion or unsafe metadata-only compiler identity. Preserve dissent on reject versus postpone hybrid and coverage implications. No further critique round planned; B next checks feasibility against code.

---

# Attachment: llm-council/active_judge/outputs/001-test-loop-proposals-A.md

**Position.** The owner's premise is falsified by the attached measurements: the linker is roughly 1% of a cold run (file 01, G-001), so a hybrid VM/interpreter or JIT-for-tests is the wrong intervention. The dominant cost is the compiler re-generating library IR text per test file in an unoptimised build, plus a fixed 2.3 s per invocation (file 01, G-003, G-004, G-007). I rank (1) optimised compiler build, (2) profiling/fixing IR generation, (3) library artifact reuse, (4) startup/hash fix far above every execution-path option, and I reject the hybrid proposal as a test-speed measure.

## Ranking (gain is against the cold baseline of file 01, G-003/G-005; all gains HYPOTHESIS unless a source is cited)

1. **Optimised compiler build.** Gain: factor 1.86-2.11 on cold compile time, measured July on one version (file 01, G-007, DOC); since 70-95% of cold time is compiler-internal (G-003), nearly all of that factor applies. Cost: one release build via `scripts\build.bat`; must then invalidate the stale-v0.3.67 release cache. Risk: low; codegen differences between debug/release could expose latent bugs, which is arguably desirable. Tests exercise shipping codegen: yes.
2. **Profiling/fixing IR generation.** Gain: unknown until a CPU profile exists; G-003 shows 8.1-8.5 s of 10.7 s in IR generation for a tiny file but the split between re-parsing, library bodies and text printing is unmeasured (FACT: file 01 "still being measured"). Cost: one profiler run. Risk: none. This is the prerequisite that ranks everything else; it could reveal a single hotspot (e.g. string formatting or the re-parse of 378 `.tml.meta`-adjacent sources) that makes option 3 unnecessary. Coverage: yes, unchanged.
3. **Library artifact reuse (file 02, option 2).** Gain: the largest structural one if the profile confirms library bodies dominate; the existing fast-path already cuts per-file IR from ~22,500 to 3,000-8,000 lines (file 02, G-023, DOC). Cost: external linkage for library code plus a persistent artefact; medium. Risk: generic instantiations still land per test file (G-023), so coverage of the shipping generator is *mostly* preserved but monomorphisation paths may shift; the claim that reuse preserves codegen coverage is a genuine uncertainty, not settled. Coverage: yes, with that caveat.
4. **Startup/hash overhead fix.** Gain: ~1.45 s of the 2.3 s fixed cost is a CRC over the 71 MB `tml_compiler.dll` per invocation (FACT: file 01, G-004); keying on mtime+size with a fallback hash removes nearly all of it. Cost: hours. Risk: a stale-cache false hit; mitigated by keeping the hash when mtime changed. Coverage: unchanged. This lifts result-cache hits (2.06-2.13 s floor) and every warm run.
5. **Existing fast-path.** Gain: large for full-suite runs (FACT: it exists and cuts IR lines, G-023) but the ~34 s per-process bootstrap makes it useless for the single-file edit loop. Cost: low to widen its trigger below 32 files only if the bootstrap is amortised across a process; otherwise irrelevant. Risk: low. Coverage: yes.
6. **Linker changes (file 02, option 1).** Gain: ~1% of cold time (FACT: G-001); pinning `lld-link` is worth doing for reproducibility (FACT: lookup prefers whatever `link.exe` sits near `cl.exe`, file 02, G-022) but not for speed. Cost: trivial. Risk: trivial. Coverage: yes.
7. **JIT (file 02, option 3).** Gain: removes link (0.10-0.42 s) and spawn (~0.014-0.16 s) per suite, i.e. tenths of a second (FACT: G-001/G-002; the April 37 s→2 s projection is measured false, file 01, G-008). Cost: `TML_USE_JIT` is OFF in both caches (FACT: G-024), symbol lookup is truncated, archives are unhandled, and Windows unwind registration for JIT-loaded code is unwritten with a predicted host crash on the first failing assertion (HYPOTHESIS: G-025, not reproduced). Risk: highest per unit gain of all options. Coverage: yes.
8. **Mega-binary (phase0l, file 02, G-030).** Gain: collapses ~176 links to one — again the 1% fraction. Cost: 1.5-2.5 weeks (DOC) plus TLS conversion of ~15 statics. Risk: loses the crash isolation the March decisions were made to keep (FACT: G-029). Coverage: yes.
9. **VM/interpreter (file 02, options 5/6).** Gain: removes IR generation entirely, but only by adding a third implementation of the language; the MIR gap is sized at ~8,000 lines (G-020, DOC) and 1,027 `@extern` plus 185 intrinsics demand a native FFI interpreter (FACT: G-027). Cost: months. Risk: tests stop exercising the shipping code generator — fatal during ERA 0, where the generator is the thing under stabilisation (FACT: G-005's two-loop reading). Reject for test speed.
10. **Alternate backend (Cranelift, option 8).** Accepts MIR only, inherits the interpreter's MIR gap, and still links (FACT: G-020 gate). Gain: none on the dominant term. Reject.

## The hybrid proposal

**RECOMMENDATION: reject as a test-speed intervention** (not merely postpone). Its JIT half buys tenths of a second against the measured baseline; its interpreter half removes the dominant cost only by no longer testing the code generator, which is the active work. This says nothing about the owner-reserved long-term architecture question (the "one semantic spine" D1, file 02); if an interpreter ever becomes the reference semantics, that is an architecture decision, not a test-speed one, and should not be smuggled in through test latency.

## Loop distinctions

- **Cold compiler-edit loop** (current situation): DLL rebuild resets every cache (FACT: G-005); cost = 10.7-59.2 s/file. Only options 1, 2, 3, 5 touch it.
- **TML-source edit loop**: warm runs are already 2.6-3.5 s (FACT: G-005), dominated by the 2.3 s fixed overhead; option 4 is the lever.
- **Warm execution**: link+spawn+run ≈ 0.2-0.8 s/suite; options 6-8 work here and only here.
- **Result-cache hits**: 2.06-2.13 s, almost entirely the DLL CRC (G-004).

## Cheapest discriminating experiment (fits one hour, runs on owner's machine inside the project folder)

Steps, in order:
1. Same-machine, same-input baseline: rerun the three G-003 files cold with the current debug build and the exact G-003 logging command; confirm 10.7/15.6/59.2 s reproduce within noise. Cache control: `--no-cache` with incremental and object caches deleted before each leg.
2. Force the stdlib fast-path on for the tiny file (override the 32-file threshold via the existing flag if present, else a temporary constant), same cache controls. Metric: wall, IR-generation time, lines of IR emitted. Correctness: identical test pass/fail counts and identical object-cache miss behaviour.
3. Rebuild the compiler release via `scripts\build.bat` only if steps 1-2 leave time; otherwise defer. If built, rerun the same three files cold.

Thresholds and predictions (all labelled PREDICTION): (a) fast-path on the tiny file cuts wall from ~10.7 s to under 5 s if library bodies dominate; if it stays above 8 s, the cost is re-parsing/startup instead and library reuse drops in my ranking while profile-driven IR fixes rise. (b) Release build delivers ≥1.5x on the same files; below 1.2x proves the July factor does not transfer today (the G-007 uncertainty). Correctness check for both legs: same pass counts, no `[X002]` timeout on `readable_stream`.

Evidence that changes my ranking: a CPU profile showing text printing/parse-back (G-021) dominates would move "fix IR emission mechanism" to rank 2 ahead of reuse; a profile showing library-body codegen dominates confirms reuse at rank 2; a release factor under 1.2x demotes option 1.

## Uncertainties I flag

Library reuse preserves codegen coverage only partially (generics, G-023); text emission explains CPU time is unproven without a profile (INFERRED in file 01); "JIT cannot help" is true for cold runs but JIT could shave the 0.2-0.8 s warm tail — still not worth the G-025 risk; the historical optimised-build factor is a DOC figure 55 commits stale (G-007, medium confidence).


---

# Attachment: llm-council/active_judge/outputs/001-test-loop-proposals-C.md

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


---

# Attachment: llm-council/active_judge/outputs/001-test-loop-proposals-D.md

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


---

# Attachment: llm-council/active_judge/outputs/001-test-loop-proposals-E.md

**Position.** Reject the owner's hybrid VM/interpreter as a test-speed intervention: the linker is measured at roughly 1% of a cold run (file 01, G-001), and an interpreter would move tests off the shipping code generator (file 02, G-020 options table). The measured cost sits in per-file IR text generation (70-95% of cold time, file 01, G-003), an unoptimized compiler binary (G-007), and 2.3 s fixed overhead per invocation (G-004). The cheapest large lever is already in the tree: the stdlib fast-path, plus a release build of the compiler.

**Loops distinguished (FACT, file 01, G-005).** Compiler-edit loop: every rebuild invalidates all caches, every run is cold; this is the project's current pain (~62 min full run, July DOC). TML-edit loop with stable compiler: incremental, warm runs 2.6-3.5 s. Result-cache hits: ~2.1-2.7 s, nearly all fixed overhead. Any intervention must state which loop it helps.

**Ranking** (baseline: cold `std/json` 23 files, 107.0 s wall / 103.8 s compile; tiny file 10.7 s; full run ~62 min — file 01, G-003; gains are HYPOTHESIS unless cited):

1. **Existing stdlib fast-path (lower/force threshold).** Gain: July DOC says per-file IR drops 22,500→3,000-8,000 lines after a ~34 s bootstrap (file 02, G-023); HYPOTHESIS: 107 s suite → 55-75 s. Cost: near zero, code exists. Risk: low; July numbers unverified today. Shipping codegen exercised: yes. Helps both loops.
2. **Optimized compiler build.** Gain: factor 1.86-2.11 measured in July at v0.3.67 (FACT as DOC, file 01, G-007); transfer to v0.3.90 is HYPOTHESIS. Caveat the dossier underplays: in the compiler-edit loop the compiler under test is the thing being edited, so this trades test time against release build time per edit. Cost: one `scripts\build.bat` release build, time unmeasured. Risk: low. Shipping codegen: yes, same source.
3. **Startup/hash fix.** Gain: ~1.45 s of the 2.3 s floor (FACT, G-004); cached run 2.06 s → ~0.6 s. Cost: small (key cache on size+mtime, hash lazily). Risk: stale-cache correctness; mitigable. Shipping codegen: n/a. Helps every invocation, dominates the warm/cached loops.
4. **Profile then fix IR generation.** The claim that text *emission* causes the CPU time is unprofiled; file 01 lists the CPU profile as "not done" (FACT). Time could be monomorphisation or AST walking, not printing. Cost: one profiler run, hours. Gain: unknown until profiled; HYPOTHESIS: ≥30% of IR-gen time is string building, given 8.1 s to emit text LLVM compiles in 0.086 s (G-003). Shipping codegen: yes.
5. **Full library-artifact reuse (external linkage, persistent lib object).** Gain: attacks the same 70-95% as #1 but structurally; HYPOTHESIS: cold per-file IR 8-12 s → 2-5 s. Cost: medium-high — file 02 gives no line estimate for external linkage; that omission makes the option table's "mostly" look cheaper than it is. Risk: generic instantiations still land per file (FACT, file 02, G-023); coverage caveat below. Shipping codegen: yes, but lib codegen runs once per compiler build, not per file — a deliberate, statable coverage reduction.
6. **Linker hygiene (pin `lld-link`, drop `/WHOLEARCHIVE`, runtime DLL).** Gain: ≤18-75 s of a 62 min run (INFERRED in G-001). Cost: small. Risk: small; note MSVC `link.exe` preference makes link time shell-dependent (FACT, file 02, G-022). Do as hygiene, not as the speed fix. Shipping codegen: yes.
7. **Mega-binary (phase0l).** Gain: 176 links → 1, i.e. the same ≤75 s; does not touch per-file codegen (FACT as reading, file 02, G-030). Cost: 1.5-2.5 weeks (DOC). Risk: loses crash/timeout isolation, reversing March decisions (G-029). Postpone. Shipping codegen: yes.
8. **JIT for tests.** Gain bounded by link+spawn+run ≈ 0.2-0.8 s per suite (FACT, G-002); the April "37 s → 2 s" projection targeted time that was never in linking (FACT, G-008). Engine exists but is off, has a truncated-address lookup, no archive loading, and no Windows unwind registration — first failing assertion likely crashes the host (FACT/CODE, G-024, G-025). Reject as test-speed work.
9. **VM/interpreter.** No MIR coverage (~8,000-line gap, DOC, G-020), 1,027 externs and 185 intrinsics needing native FFI (FACT, G-027), no interpreter exists (G-028), and tests would validate a path real builds do not use (G-020 table). Reject.
10. **Cranelift backend.** Inherits the MIR gap, still links (FACT, G-020, options table). Reject.

**Owner's proposal: reject** as a test-speed intervention; **adapt** the already-written JIT later for `tml run --jit` developer convenience only after G-025 is solved; **postpone** any interpreter to the owner-reserved "semantic spine" decision (D1, cited in file 02). This rejects the speed rationale, not the owner's long-term architecture authority.

**Discriminating experiment (≤1 h, no build, same machine, same inputs).** It tests rank 1 vs rank 4, the two live hypotheses about where IR-gen time goes.

Baseline: debug compiler v0.3.90 on this machine, `--suite=std/json` (23 files), command per file 01 method, `--no-cache --profile --log-format=json`.
1. Clear incremental and object cache entries for the suite; verify cold via log timestamps. Run once, fast-path off (default under 32 files). Record wall, per-stage times. Expected ≈107 s (replication check; abort and report if >130 s).
2. Clear caches again. Force the fast-path on (flag if present; otherwise select a ≥32-file suite and rerun step 1 on it for symmetry). Record wall, bootstrap time, per-file IR times.
3. Run each configuration warm once.
4. Cached tiny-file invocation ×10, median, to isolate the CRC share of the 2.3 s floor.
Correctness: pass/fail counts and test names must match the baseline run exactly; any diff invalidates the comparison.
Metrics: suite wall, compile stage total, bootstrap, per-file IR time, cached-invocation median.
Proposed thresholds (labels: RECOMMENDATION): fast-path cuts suite wall ≥40% (≤65 s) → rank 1 confirmed, adopt threshold lowering; <15% (>91 s) → demote reuse generally, promote rank 4 profiling to first.
Prediction before results (HYPOTHESIS): 55-75 s with fast-path on; cached median 2.0-2.2 s. Falsifiers: outside 45-90 s, or median below 1.0 s.
Time: ~107 s + ~75 s + warm runs + build-free; well under one hour.

**Uncertainties the judge asked for.** (a) Library reuse and coverage: reuse reduces lib-codegen exercise from per-file to once-per-build; whether past codegen bugs were per-instantiation is unaudited — B should sample recent codegen bug fixes and check whether a once-compiled lib would have caught them. (b) Text emission explains CPU time: stage timing shows the stage, not the cause; no CPU profile exists (file 01, "still being measured"); treat as HYPOTHESIS. (c) JIT cannot help: conclusion is robust because run time is 0.014 s and link 0.10-0.42 s bound the maximum saving (G-001, G-002), but JIT-specific overheads were never measured; the bound argument survives regardless. (d) Historical optimized-build speedup: factor 1.86-2.11 is from v0.3.67, 55+ commits stale (FACT, G-007); HYPOTHESIS: today's factor is 1.6-2.2; a fresh release build measurement is the falsifier.

**What changes my ranking.** Profile showing a single fixable IR-gen hotspot → rank 4 to first. Fast-path experiment <15% → rank 5 down, rank 4 up. Fresh release factor <1.3 → rank 2 down. Evidence that per-file lib codegen catches real per-instantiation bugs → rank 5 blocked pending audit.


---

# Attachment: llm-council/active_judge/outputs/001-test-loop-proposals-F.md

Current slow test path is compiler IR generation, not linking. **RECOMMENDATION:** Reject hybrid VM/interpreter as near-term test-speed intervention; adopt optimized current compiler build, measure IR-generator hotspots, then pursue reusable library artifacts if measurements confirm repeated library emission dominates.

**FACT** — Cold baseline on owner machine: tiny file costs 10.7 s, with 8.1–8.5 s in IR generation; `std/json` costs 107.0 s for 23 files, with 103.8 s compile time. Link costs 0.10–0.42 s per suite. File 01, G-001, G-003.

## Separate loops

- **Cold compiler-edit loop:** Compiler DLL changes invalidate object/result caches. Tests exercise current shipping AST code generator, but pay cold IR generation. File 01, G-005; file 02, G-020.
- **TML-source edit loop:** Stable compiler can reuse caches. Measured warm runs: 2.6–2.7 s tiny file, 3.46 s `std/json`; cached runs: 2.06–2.13 s tiny file, 2.44 s `std/json`. File 01, G-005.
- **Warm execution:** LLVM, link, process start, and test execution are small versus cold generation. File 01, G-001 to G-003.
- **Result-cache hit:** No compile, link, or run; fixed startup remains about 2.3 s. File 01, G-004.

## Ranked interventions

### 1. Current optimized compiler build

**RECOMMENDATION:** Adopt first, after rebuilding current source through `scripts\build.bat`.

**Expected gain:** **HYPOTHESIS:** Largest immediate cold-loop gain. Historical same-version release/debug comparison was 1.86–2.11× on a 49-file set, but current release is stale by 55 commits, so no current gain is established. File 01, G-007.

**Cost:** One supported compiler build and regression measurement.

**Risk:** Medium. Historical speedup may not transfer to v0.3.90 or current `phase0f` changes.

**Shipping code generator:** Yes. Same compiler and AST path. File 02, G-020.

**Evidence changing rank:** Current optimized build gives no material cold-run improvement over debug, or introduces correctness differences.

### 2. Profile and fix IR generation

**RECOMMENDATION:** Adopt investigation now; prioritize fixes only after CPU profile identifies dominant functions.

**Expected gain:** **HYPOTHESIS:** Potentially largest structural gain, because IR generation is 70–95% of cold time and repeats library-body emission per test file. File 01, G-003.

**Cost:** Low for profiling; unknown for fixes.

**Risk:** Medium. “Text emission explains CPU time” is not proven. IR generation timing includes re-parsing libraries, semantic work, string construction, and library emission. File 01 explicitly leaves internal split and CPU profiling unmeasured.

**Shipping code generator:** Yes.

**Evidence changing rank:** Profile shows unavoidable semantic work or a subsystem with high-risk rewrite cost, rather than repeated emission/string work.

### 3. Reusable library artifact

**RECOMMENDATION:** Adopt as next structural target, conditional on profile and fast-path experiment.

**Expected gain:** **HYPOTHESIS:** High cold-loop gain if reusable artifact prevents repeated library-body IR generation. Each test object presently carries internal-linkage standard-library definitions; each file repeats library work. File 02, G-023; file 01, G-003.

**Cost:** High. Need persistent artifact, external linkage model, invalidation rules, generic-instantiation handling, and correctness coverage.

**Risk:** High. “Reuse preserves codegen coverage” is uncertain. Tests may stop regenerating library bodies, so regressions in library code generation may evade ordinary test runs. Generic specializations may still require per-test generation. File 02, G-023.

**Shipping code generator:** Partly. Test-local and specialization code still uses shipping generator; reused library code must be separately rebuilt and tested through same generator.

**Required guard:** Rebuild artifact from current compiler; run artifact-invalidating compiler/library changes through a periodic full cold-codegen lane.

**Evidence changing rank:** Forced fast path or prototype artifact does not reduce cold compile time materially, or its invalidation/coverage model proves unsound.

### 4. Existing stdlib fast-path

**RECOMMENDATION:** Measure before changing architecture; adapt if it works and correctness is sound.

**Expected gain:** Document says runs of at least 32 files pay about 34 s bootstrap and reduce per-file IR from about 22,500 lines to 3,000–8,000. This is not a wall-time measurement on current compiler. File 02, G-023.

**Cost:** Low measurement cost; unknown repair cost.

**Risk:** Medium. It may only help large runs, may not be active in affected suites, and reduced IR lines may not translate to proportional elapsed time.

**Shipping code generator:** Yes for generated remaining/test code; uncertain for skipped library emission.

**Evidence changing rank:** Same-input forced on/off result shows meaningful cold wall-time reduction after bootstrap, without failures or changed test discovery.

### 5. Startup CRC and metadata overhead

**RECOMMENDATION:** Adopt targeted fix after cold-path work, or sooner if daily work is mostly cache hits.

**Expected gain:** About 1.45 s of about 2.3 s fixed invocation cost comes from CRC of 71 MB compiler DLL and loading `tests.json`. Fully cached tiny run is 2.06–2.13 s. File 01, G-004.

**Cost:** Low to medium. Need correct cache identity scheme; stale-cache bugs are unacceptable.

**Risk:** Medium. DLL-content cache key exists to keep cache warm across identical rebuild output. File 01, G-004.

**Shipping code generator:** Yes. No codegen-path change.

**Evidence changing rank:** Measurements show developers mostly run cold compiler-edit tests, where 1.45 s is small beside 8–56 s generation.

### 6. Linker changes

**RECOMMENDATION:** Postpone except pin `lld-link.exe` for reproducible measurement.

**Expected gain:** At most measured link share: 0.10–0.42 s per suite; full-run inferred linker total is 18–75 s against documented roughly 62-minute cold full run. File 01, G-001.

**Cost:** Low for pinning; medium for runtime DLL or `/WHOLEARCHIVE` changes.

**Risk:** Low for pinning, higher for runtime linkage changes.

**Shipping code generator:** Yes.

**Challenge:** Linker choice is shell-dependent in code, though measured shell used `lld-link.exe`. File 02, G-022; file 01, G-001. This does not make linker main bottleneck on measured machine.

### 7. JIT

**RECOMMENDATION:** Postpone.

**Expected gain:** Replaces link/run fraction, not IR generation. LLVM emission is 0.086–0.21 s per measured file; link is 0.10–0.42 s per suite; execution is milliseconds. File 01, G-001, G-002.

**Cost:** Medium to high. Enable JIT build, integrate test runner, fix symbols/archive loading, retain subprocess-per-suite isolation, and solve Windows unwind behavior. File 02, G-024 to G-026.

**Risk:** High. Failed assertion may unwind through JIT code lacking registered Windows unwind metadata and crash host. This is inferred, not reproduced. File 02, G-025.

**Shipping code generator:** Yes. Same IR generator feeds JIT.

**Uncertainty:** “JIT cannot help” is too strong. It can help link/run latency, and perhaps object handling. It cannot plausibly address measured dominant repeated IR generation unless paired with artifact reuse. This must be confirmed by an end-to-end JIT test suite measurement.

### 8. Mega-binary

**RECOMMENDATION:** Postpone.

**Expected gain:** Removes many links/processes, but leaves per-file repeated codegen. File 02, G-030; file 01, G-003.

**Cost:** Document estimates 1.5–2.5 weeks. File 02, G-029.

**Risk:** High. Isolation loss: one bad test can crash whole run. Existing test design uses Job Object subprocess isolation and process termination on timeout. File 02, G-026, G-030.

**Shipping code generator:** Yes.

### 9. VM/interpreter hybrid

**RECOMMENDATION:** Reject as test-speed intervention. Do not decide long-term language architecture.

**Expected gain:** **HYPOTHESIS:** Could avoid native IR generation only by running a different execution implementation. No measured gain exists.

**Cost:** Very high. No VM/interpreter exists; MIR lacks library-relevant lowering; existing library uses 1,027 extern declarations, 185 intrinsics, and extensive low-level operations. File 02, G-020, G-027, G-028.

**Risk:** Very high. Tests would no longer exercise shipping AST code generator for most tests. At least 99.5% of test files take AST path. File 02, G-020.

**Plain-language choice:** Native tests catch native compiler bugs. VM tests can be faster only by not using native compiler path. That creates two engines needing separate trust and coverage plans.

### 10. Alternate backend

**RECOMMENDATION:** Reject for current test-speed work.

**Expected gain:** No measured gain. Cranelift accepts MIR, while ordinary tests use AST generator; it still links and does not remove repeated library codegen. File 02, G-020, option table.

**Cost/risk:** High. Requires closing MIR capability gap and creates divergent shipping path.

**Shipping code generator:** No for current dominant tests.

## Hybrid decision

**RECOMMENDATION:** Reject owner’s hybrid VM/interpreter proposal for near-term test speed. Adapt one narrow idea only: preserve native subprocess isolation even if any future execution engine exists. File 02, G-026.

**FACT:** Existing tests, `run`, and `build` share codegen gate; common tests exercise AST generator. File 02, G-020.

**HYPOTHESIS:** A hybrid may have long-term value only if owner chooses one semantic reference model and accepts dedicated differential testing. That is owner-reserved architecture, not performance repair.

## Cheapest discriminating experiment

**RECOMMENDATION:** Run same current debug compiler, same cold test input, with existing stdlib fast-path forcibly disabled then forcibly enabled. Choose a suite with at least 32 files, because documented fast-path threshold is 32; do not build new compiler unless forcing requires it. File 02, G-023.

1. Clear only relevant incremental/object/result entries between runs; retain same source tree, machine, shell, compiler DLL, and `--no-cache`.
2. Record wall time, compile/IR-generation time, LLVM time, link time, run time, IR-line count if available, exit status, discovered test count, passed/failed test IDs.
3. Run disabled and enabled twice, alternate order to reduce load/order bias.
4. Verify generated executables run same tests and produce same pass/fail results.
5. Keep logs under existing ignored `.sandbox` convention. File 01, measurement method.

**PREDICTION:** Enabled fast-path will reduce cold compile time for qualifying suite by at least 20% after its bootstrap, while link time remains near unchanged. A result below 20%, a correctness mismatch, or bootstrap making total suite time worse proves this prediction wrong.

**FACT:** Bootstrap is documented as about 34 s; only IR-line reduction, not current wall-time saving, is documented. File 02, G-023.

**Evidence changing overall ranking:** Current optimized build delivers historical-scale improvement; CPU profile identifies cheap IR hot spots; or forced fast-path materially cuts cold wall time with identical results. Any of these strengthens native-path optimization and weakens JIT/VM case. Conversely, if artifact reuse cannot preserve invalidation and codegen coverage, prioritize optimized compiler plus targeted IR fixes and startup overhead instead.
