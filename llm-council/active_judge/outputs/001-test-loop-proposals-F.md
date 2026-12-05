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
