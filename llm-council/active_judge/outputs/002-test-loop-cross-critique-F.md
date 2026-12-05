**Position.** Native-path work wins near-term. Reject VM/interpreter as test-speed replacement; postpone long-term architecture decision. First measure current fast-path and current optimized compiler with same inputs, same cache state, full end-to-end timing.

**FACT — file 01, G-003; file 02, G-020:** Measured cold cost sits mostly before link. Native tests exercise shipping AST-to-LLVM path. VM/interpreter tests would not establish same code-generator behavior.

**RECOMMENDATION:** Reject hybrid as near-term speed intervention, but postpone—not permanently reject—owner’s long-term semantic-spine question. Native regression lane remains mandatory even if future VM becomes fast feedback lane.

## Corrections and objections

### Optimized current compiler

**FACT — file 01, G-007:** Historical debug/release result belongs to older state. It does not establish current v0.3.90 gain.

**RECOMMENDATION:** Measure current optimized compiler first if supported build fits budget. Include compiler build time in compiler-edit turnaround, not only post-build test time.

**Strongest objection:** Optimized test binary can be faster while total edit cycle becomes slower once `scripts\build.bat` time is included. One release build also does not prove repeated compiler-edit cost unless same build procedure applies after each edit.

**HYPOTHESIS:** Current optimized build reduces cold native test wall time by at least 25% on both selected workloads. Result below 25% on either workload falsifies prediction. Even if test-time prediction holds, optimized-build-first fails for compiler edits if `optimized build elapsed + cold test elapsed` exceeds corresponding current-debug turnaround.

### Profile-driven generator fixes

**FACT — file 01, G-003:** Generator interval is large. Internal CPU split remains unmeasured.

**RECOMMENDATION:** Profile before changing IR emission, parsing, specialization, or library strategy.

**Strongest objection:** “IR generation” is stage attribution, not proof that text formatting dominates. It can include repeated parsing, lookup, generic expansion, allocation, dependency traversal, and library-body generation. IR-line reduction alone cannot prove elapsed-time reduction.

**FACTUAL ERROR — proposal E:** Claim that at least 30% of generator time is string building lacks attachment support. File 01 explicitly leaves CPU profile undone.

### Existing fast-path

**FACT — file 02, G-023:** Existing fast-path reduces historical IR volume and has bootstrap cost. Current wall-time effect is unmeasured.

**RECOMMENDATION:** Test existing fast-path before designing persistent artifacts.

**Strongest objection:** Bootstrap must be included in enabled-arm end-to-end wall time. A fast-path result excluding bootstrap is not valid for choosing threshold or edit-loop policy.

**FACTUAL ERROR — proposal A:** “Fast-path … useless for single-file edit loop” is too absolute. Historical bootstrap makes it unattractive unless reused or amortized, but no current same-input end-to-end single-file measurement establishes “useless.”

**FACTUAL ERROR — proposal E:** Switching from `std/json` to a qualifying larger suite if forced mode lacks control invalidates comparison. Both arms need same suite, same discovered tests, same compiler, same cache policy. Suite-size change changes bootstrap amortization and workload.

### Persistent library reuse

**FACT — file 02, G-023:** Current fast-path has library-related reuse behavior and generic instantiations still occur per test file.

**RECOMMENDATION:** Do not infer persistent artifact reuse failed from a failed existing fast-path experiment.

**Strongest objection:** Existing fast-path may pay one-process bootstrap, use different invalidation, linkage, artifact lifetime, or loading behavior. Persistent reuse could retain artifact across invocations and avoid that bootstrap. Failed fast-path only weakens one implementation strategy.

**HYPOTHESIS:** Persistent reuse reduces fresh library-codegen coverage. Test-local code and some generics still use native generator, but library bodies no longer regenerate per test. Coverage effect needs explicit fresh-native lane, invalidation tests, generic tests, and linkage tests.

**RECOMMENDATION:** Preserve dissent: reject hybrid as current speed work; postpone persistent-library decision until measurements distinguish bootstrap cost from reusable-generation cost. Do not call reuse coverage-equivalent to current path.

### Startup work

**FACT — file 01, G-004:** CRC work and `tests.json` loading share reported 1.45 s interval.

**RECOMMENDATION:** Split CRC, manifest load, and remaining startup cost before assigning gain to hash change.

**Strongest objection:** Metadata-only compiler identity risks stale cache hits after compiler-content changes. Do not replace content-sensitive identity with mtime/size alone.

**RECOMMENDATION:** No destructive cache deletion. Retain content verification or use safe layered identity with content hash fallback. Voice B must inspect current key semantics before proposing any cache-key change.

**FACTUAL ERROR — proposals A and E:** They credit nearly all combined 1.45 s interval to CRC/hash. Attachment reports combined CRC and manifest/index work, not isolated hash cost.

### VM/JIT alternatives

**FACT — file 02, G-024–G-025:** JIT is disabled, lacks integration and symbol/archive support. Windows unwind failure is suspected source-based risk, not reproduced crash.

**RECOMMENDATION:** Postpone JIT integration. Do not state failing assertion “will” crash host. Require failing assertion, panic, timeout, symbol-resolution, and subprocess-isolation tests before viability claim.

**Strongest JIT objection:** Same-IR JIT leaves dominant measured generation intact. It also does not validate shipping executable link/load behavior.

**FACT — file 02, G-020, G-027, G-028:** No general interpreter exists; MIR path lacks needed coverage; libraries depend on externs and intrinsics.

**Strongest VM objection:** Fast VM tests would gain speed by skipping shipping generator. That is reduced validation during generator stabilization.

**RECOMMENDATION:** Do not say JIT “cannot help.” It can reduce link/run tail or matter after generation work changes. Present evidence supports low priority, not impossibility.

### Linker denominator

**FACT — file 01, G-001:** Measured link stages are small in supplied examples.

**RECOMMENDATION:** Do not claim current full-run linker percentage from historical full-run duration plus separate per-link measurements. Call linker small in measured workloads only.

**FACTUAL ERROR — proposals A and E:** “Roughly 1% of cold run” overstates evidence if denominator combines historical full-run time with other measurements. Current full-run composition is not established.

## Cheapest discriminating experiment

**RECOMMENDATION:** First choice: same-input current-debug fast-path off/on comparison. No build required if supported control already exists. This directly tests whether historical IR-volume reduction yields current elapsed-time reduction.

1. Voice B verifies existing fast-path force/disable controls, threshold behavior, selected compiler identity, logging, supported cache controls, and qualifying suite. Do not modify `compiler-tml/`. Do not delete caches.
2. Select one suite already large enough for documented fast-path threshold. Use exact same suite in both arms. Do not substitute larger suite for one arm.
3. Run off/on/off, or on/off/on, with same shell, source revision, threads, linker, compiler DLL, environment, and supported cache-bypass policy.
4. Cache control: use supported result/incremental/object-cache controls. Verify logs show intended cache status. If controls cannot establish comparable cold runs without deletion, report comparison as “cache-state-controlled,” not “cold.”
5. Record total wall time from process start through test completion, bootstrap time, generation/compile time, LLVM time, link time, execution time, IR lines if available, cache outcomes, discovered/executed counts, pass/fail IDs, exit status.
6. Correctness gate: identical discovery, executed tests, pass/fail outcomes, nonzero failure status for existing failing-case check if cheap, no verifier error, crash, timeout, or changed routing.

**HYPOTHESIS — prediction:** Fast-path enabled reduces same-suite end-to-end wall time by at least 20%, including bootstrap. Less than 20%, higher total wall time, or correctness mismatch falsifies prediction. This does not falsify persistent library reuse.

**RECOMMENDATION:** If existing flags cannot force fast-path without rebuilding, do not patch temporary threshold merely to obtain this result. Rebuild changes compiler identity and adds build cost. Fall back to current debug-versus-optimized native comparison, or profile current debug generator if optimized build cannot fit hour.

## Required optimized/debug comparison

**RECOMMENDATION:** Compare fast-path off/on separately from debug/optimized unless time permits full four-cell matrix. Do not attribute optimized-build gain to fast-path or reverse.

**RECOMMENDATION:** For debug versus optimized:

1. Voice B confirms both binaries derive from same current revision and records build options and elapsed `scripts\build.bat` time.
2. Use same selected inputs and same fast-path state in both arms; prefer fast-path off for initial compiler-build comparison.
3. Record test wall time and build time separately.
4. Report two totals: post-build test latency; compiler-edit turnaround = compiler build elapsed plus test wall elapsed.
5. Apply same correctness gate and cache verification.

**HYPOTHESIS — prediction:** Optimized compiler reduces post-build cold native wall time by at least 25% on each selected workload. Below 25% on either falsifies prediction. Build-inclusive turnaround remains separate; faster tests do not prove faster compiler-edit loop.

**RECOMMENDATION:** If one-hour budget cannot support current optimized build plus valid paired measurements, do not compare stale release binary. Run fast-path experiment or profiler instead, then report optimized-build question unresolved.

## Evidence changing position

**RECOMMENDATION:** Raise persistent reuse if same-input fast-path measurement shows large generation reduction but bootstrap erases total benefit; that pattern supports cross-invocation artifact value. Raise profile-driven fixes if profile shows a cheap dominant hotspot unrelated to reusable library bodies. Raise startup work if owner usage is mainly result hits or warm execution. Raise JIT only if same-input traces show link/run dominates relevant loop and failure-path isolation works.
