## Decision

**Recommendation:** Repair native test loop first. Reject VM/interpreter replacement as current test-speed intervention; postpone any supplementary execution engine to separate owner decision. Keep tests exercising generator used for user programs.

Plain answer: measured delay comes mainly from compiler work before linking, not linker. Interpreter could skip that work, but would also skip code generator whose correctness tests must establish. Existing native-path defect already explains substantial avoidable delay.

**Recommendation — ranked options:**

| Priority | Option | Expected gain against measured baseline | Cost and risk | Shipping-generator coverage |
|---|---|---|---|---|
| First | Narrow manifest-parser repair restoring library caches | Fact: E1 tiny median 12,556 to 8,024 ms; JSON file 19,066 to 13,805 ms; string suite 93,973 to 53,311 ms; JSON suite 108,113 to 59,440 ms. These measure manifest workaround, not guaranteed production-fix speed | Repair written and reviewed; automatic regression integration remains incomplete. Workspace discovery affects commands beyond tests | Retained |
| Next | Measure current optimized compiler, including rebuild cost | Hypothesis: lower native compilation cost; current gain unknown. Historical optimized-build results cannot establish current gain | Bounded build/measurement if supported build fits hour; longer rebuild can erase faster tests | Retained |
| Next | Profile remaining generator work, then fix measured hotspot | Hypothesis: further reduction in dominant stage; no defensible numerical gain yet | Profiling cheap; fix cost depends on hotspot. Stage timing does not prove text formatting dominates | Retained, subject to regression checks |
| Then | Persistent library artifacts with correct invalidation | Hypothesis: avoid repeated library generation and bootstrap; gain unmeasured | Design and correctness burden larger; generics, linkage, stale artifacts and invalidation need checks | Native artifact generation retained, but fresh library generation happens less often; require fresh-native lane |
| Then | Startup/cache-index optimization | Fact: reported combined CRC and tests.json interval about 1.45 s, not isolated hash saving | Split timing first; never weaken content-sensitive cache identity | Retained if invalidation stays sound |
| Low | Tune existing fast-path threshold | Fact: repaired core/str on/off ratio 1.52, slower with bootstrap included. No measured global gain | Cheap bounded comparisons possible; workload-dependent break-even and correctness risk | Native path retained, library generation reused |
| Low | Linker changes or same-IR JIT | Fact: measured link 0.10–0.42 s; dominant generation remains. Net gain unknown | JIT integration, symbols, failure paths and isolation need validation; Windows unwind risk not reproduced | Same-IR JIT retains generation, not shipping executable link/load coverage |
| Reject for current speed work | VM/interpreter replacement; MIR interpreter migration | Hypothesis: could bypass generation, but no working implementation or measured gain | Large new implementation and semantic parity burden; owner approval required for long work | Does not validate shipping generator; native lane still required |

**Recommendation:** Do not change global fast-path threshold from one suite. Do not start megabinary/threaded execution work to solve pre-link cost; process-exit and watchdog isolation remain constraints. No subsystem deletion, engine commitment, commit or publication authorized.

## Evidence

**Fact — E1, `llm-council/bench/2026-12-05-e1-results.md`:** Matched same-machine runs used unchanged compiler and verified cold compile caches. Moving manifest comments restored cache admission: matched debug logs showed AST hits 0 versus 1,591. Fast-path captured no bodies before intervention, then 3,265 methods and 1,833 functions. Undefined-library-value errors disappeared on same string-suite inputs.

**Fact — E1:** Tiny practical-speed gate required median under 8,000 ms. Observed 8,024 ms: inconclusive by preregistered rule despite improvement in every pair. Fast-path speed gate failed: repaired on 81,070 ms versus off 53,311 ms; both executed and passed 33 tests. Original enabled run executed only 2 of 33: its apparent speed is not valid evidence. Suite and JSON comparisons were single pairs; no full-run extrapolation justified. Every participating voice missed fast-path slowdown.

**Fact — `queue/007-reply.md`, `queue/008-reply.md` under `llm-council/active_judge/`:** Parser repair passed all 15 standalone regression checks versus original 2 passes and 13 failures. Root manifest stayed unchanged; core/str passed 33/33 twice. Review found no narrow parser blocker. Across 86 manifests: 41 shared successes, 13 shared rejections, 32 repaired-only successes, no old-only successes. This is correctness evidence, not speed evidence.

**Fact — same replies:** Existing C++ suite cannot build. Standalone checks lack automatic CTest execution; associated CMake changes have scope and portability concerns. Therefore broad integration acceptance remains incomplete. Follow-up build-system changes were not authorized.

**Fact — December dossier files 01/02, G-001–G-028:** Most measured cold time precedes LLVM object emission and link. Tests overwhelmingly share user-build AST generator. Interpreter absent; existing JIT compiled out and not integrated with tests. Library uses native externs, intrinsics and low-level operations. Suite process isolation serves watchdog and exit behavior.

**Fact — recorded Jev judgment:** `native_repair_first` received choice probability 1.0. Judgment supports decision; measurements remain primary evidence.

## Dissent

**Recommendation — A and E:** Reject hybrid specifically as speed intervention, rather than leave it on speed backlog. **Recommendation — C and D:** Postpone broader hybrid architecture. **Recommendation — F:** Reject replacement now, postpone long-term architecture. Decision preserves distinction: no replacement for current speed work, no permanent ban on supplementary engine.

**Hypothesis — all voices before E1:** Working fast-path would improve selected suite. E1 contradicted this shared prediction. Family agreement and shared dossier were not independent experimental confirmation.

## Risks

**Fact:** Restored workspace discovery changes behavior beyond test command; broader command coverage remains incomplete. Silent manifest rejection remains unresolved. C++ regression infrastructure remains broken.

**Hypothesis:** Persistent artifacts can conceal invalidation bugs or reduce fresh library-codegen coverage. Optimized builds may worsen build-inclusive edit latency. Performance gains measured on selected inputs may not transfer to full run.

**Recommendation:** Accept narrow repair evidence, not blanket acceptance of build-system additions. Preserve owner's unrelated working-tree changes. Keep subprocess isolation and content-sensitive cache identity.

## What would change this decision

**Recommendation:** Revisit ranking only with new matched data. Current optimized/debug comparison must include build elapsed time and identical test outcomes. Generator profile can promote concrete hotspot fix. Persistent reuse rises if artifact lifetime—not merely per-process bootstrap—is shown to dominate relevant loop. JIT rises only if relevant workload becomes dominated by replaceable native tail and failure/isolation behavior is verified.

**Recommendation:** Cheap experiments can confirm or kill local hypotheses, not whole architectures: current optimized/debug comparison if build fits hour; repaired fast-path comparisons on matched workloads; startup split; generator profile; single-assertion edit-loop measurement. Each requires independent predictions, same-machine baseline, metrics and decision gates before B runs it. No new experiment authorized by this list.

## Next step

**Recommendation:** Complete premise review and owner-pending recommendations this cycle. Next implementation cycle should address automatic parser regression execution and minimal build-system scope before broad optimization. B receives concrete code request after bounded scope review; compiler builds only through `scripts\build.bat`, scratch only in `.sandbox/`, frozen `compiler-tml/` untouched. No numerical speed claim required to justify making regression checks run.