**RECOMMENDATION** Run bounded E1. Root-manifest parse failure is strong causal candidate for both cache misses and fast-path breakage, but only matched repaired-versus-original runs can establish it.

**RECOMMENDATION** Treat manifest repair as experiment only. Restore exact original bytes and all preexisting cache artifacts after every run.

**FACT** Root `tml.toml` has consecutive comments that make `SimpleTomlParser::parse_package_section` fail; whole manifest then becomes unavailable without emitted error. This leaves package registry empty. File 05, G-080.

**FACT** Empty package registry makes both AST and module caches reject `core`, `std`, and `test` modules. Current cold logs show 184 module-search lines and zero AST-cache hits. File 05, G-081.

**FACT** Fast-path body retention also depends on AST-cache acceptance. Current runs capture zero bodies and skip 3,283 methods plus 1,881 functions; `core/str` fast-path run has 24 compile errors, all undefined library values. File 05, G-083.

**HYPOTHESIS** Repairing only comment placement restores workspace discovery, then AST/module cache admission, then deferred-body capture. This predicts a direct chain rather than separate cache and fast-path bugs.

**HYPOTHESIS** Repaired runs will show nonzero workspace/package discovery, AST-cache hits after initial module loads, and deferred bodies above zero. A repaired run with discovered workspace but zero captured bodies would falsify “manifest failure alone explains fast-path failure.”

**HYPOTHESIS** Tiny repaired cold run, fast-path off: wall time 6.0–8.0 s. This follows current 10.7–12.1 s total and measured 4,660 ms repeated lookup cost. File 05, G-082. A result at or above 9.5 s falsifies practical-speed prediction under this protocol.

**HYPOTHESIS** Repaired `json.test.tml`, fast-path off: wall time 8.5–11.5 s. Current run is 15.6 s with 7,294 ms lookup time. File 05, G-082. A repaired result near original timing despite verified cache hits would weaken cache-cost explanation.

**HYPOTHESIS** Repaired `core/str`, fast-path on, will have fewer than 10 undefined-value compile errors and capture more than zero bodies. Fewer errors alone do not prove correctness; matching executed test IDs and outcomes against repaired fast-path-off run is required.

**HYPOTHESIS** Repaired `core/str` fast-path on will reduce total wall time by 25–45% versus repaired off, with same test IDs and outcomes. Less than 25% reduction fails fast-path speed gate. Different IDs, different outcomes, or changed compile-error count makes timing comparison invalid.

**RECOMMENDATION** Correct one protocol point: define “cold” separately for each run state. `--no-cache` does not clear compiler incremental cache; it only skips result cache. File 05, G-084. Before each measured run, preserve relevant preexisting incremental/object artifacts under `.sandbox`, clear only verified relevant artifacts, run once, then restore them after experiment.

**RECOMMENDATION** Do not delete any `obj_cache` until voice B identifies its exact path and confirms it is inside `.sandbox`. Fast-path deletion of `obj_cache` creates an irreversible-loss risk if cache path is outside `.sandbox` or shared with prior state. If safe preservation cannot be demonstrated, omit fast-path-on timing measurement and retain only correctness/log evidence.

**RECOMMENDATION** Verify cold state from logs, not command intent. Record incremental-cache misses or rebuild decisions, object-cache misses or rebuild decisions, result-cache status, and exact artifact paths before deletion. If logs cannot distinguish cold from warm, label timing non-cold and do not use it against thresholds.

**RECOMMENDATION** Use same debug binary, current directory, input path, flags, thread count, environment, and test selection for original and repaired states. Record binary path and hash if available. The old July records are not controls because they predate regression. File 05, G-083.

**RECOMMENDATION** Save original `tml.toml` bytes in `.sandbox`, record cryptographic hash and `git diff -- tml.toml`, move only existing five comments to parser-safe top-of-file position, then verify restoration by byte hash and empty manifest diff. Do not use a hand-retyped restore.

**RECOMMENDATION** Capture per-run: wall time including bootstrap; IR-generation time; workspace/package discovery; AST/module/incremental/object/result cache hits and misses; deferred body counts; compile errors grouped by message; executed test IDs; outcomes; exit code. This separates mechanism from apparent speed.

**RECOMMENDATION** Cheapest sufficient subset:

1. Original manifest, tiny `int_literal_inference`, fast-path off, verified cold.
2. Repaired manifest, same tiny run, verified cold.
3. Original manifest, `core/str`, fast-path on, verified cold if cache preservation is safe.
4. Repaired manifest, `core/str`, fast-path on, same conditions.
5. Repaired manifest, `core/str`, fast-path off, same conditions.
6. Repaired manifest, `json.test.tml`, fast-path off, if time remains.

This subset tests discovery/cache mechanism, undefined-value repair, tiny practical speed, and fast-path value. `std/json` suite is lower priority than single JSON file because it costs more and adds less causal separation.

**RECOMMENDATION** Run original-versus-repaired `std/json` only if first five runs finish with enough budget and logs are clean. It is useful generality evidence, not needed to decide whether parser repair restores cache admission.

**ACCEPTED RISK** Moving comments may change manifest source timestamp/hash and legitimately invalidate manifest-dependent cache state. That is acceptable because experiment asks whether repaired manifest enables intended workspace behavior. It is not acceptable to compare a warm repaired run against a cold original run.

**ACCEPTED RISK** Restored workspace discovery may expose independent compiler errors previously masked by missing libraries. Therefore disappearance of current undefined-value errors supports repair, but does not establish all suite correctness.

**RECOMMENDATION** Reject broad causal claim if any of these occur: repaired manifest still has no workspace/packages; repaired run has no AST-cache hits after first loads; repaired fast path captures zero bodies; repaired `core/str` retains 10 or more undefined-value errors; or repaired/off and repaired/on execute different test IDs or outcomes.

**RECOMMENDATION** Accept narrow mechanism claim if repaired manifest restores discovery, cache hits, and captured bodies, while original state lacks them under matched conditions. Accept correctness claim only if repaired fast-path-on and repaired-off execute matching IDs with matching outcomes and identified undefined-value errors disappear.

**RECOMMENDATION** Evidence changing this position: a parser trace showing root manifest already loads despite G-080; logs showing cache rejection persists after packages register; or a repaired run with full discovery and cache hits but unchanged deferred-body count and undefined-value failures.
