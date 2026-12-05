## Position

E1 will confirm the mechanism (bodies captured > 0, discovery restored) and the correctness repair (core/str compile errors collapse). It will not confirm B's aggressive wall-time numbers: my prediction lands in the judge's inconclusive band for the tiny file, roughly 8–9.5 s, because G-082's 4,660 ms lookup cost will shrink but not vanish.

## Predictions (recorded before results)

**Mechanism.** **HYPOTHESIS:** Repaired manifest, fast-path start logs "Deferred bodies captured" with > 3,000 methods and > 1,500 funcs, matching G-083's skipped counts of 3,283/1,891 within ±10%. Falsifier: bodies still 0, or captured under 500 methods, on the repaired state. That refutes the G-080 → G-083 causal chain and sends investigation back to `PackageRegistry::load_impl` / `should_cache` (FACT: file 05, G-080, G-081, G-083).

**Discovery/cache evidence.** **RECOMMENDATION:** Treat "AST cache hit" log lines (FACT: file 05, G-081 measured their absence) as the primary discovery-restored signal, plus bodies > 0 as secondary. Falsifier: zero AST-cache-hit lines in repaired run.

**Correctness.** **HYPOTHESIS:** `--suite=core/str` fast-path on, repaired: 33 tests executed, 31–33 passed, at most 2 compile errors, zero "use of undefined value" errors for library functions. Falsifier: 10 or more undefined-value errors, or test IDs/outcomes differing from the documented 33-of-33 July record (FACT: file 05, G-083). **PROTOCOL POINT:** Judge's gate says "disappearance of identified undefined-value errors supports correctness repair, but full test-ID/outcome comparison required" — agree; matching IDs and outcomes is mandatory, not optional, because pass count alone can mask swapped failures.

**Timing, tiny int_literal_inference, fast-path off, cold, repaired.** **HYPOTHESIS:** 8.0–9.3 s wall including bootstrap. Reasoning: G-082 measured 4,660 ms of lookups in a 10.7–12.1 s run (FACT: file 05, G-082); with cache working, only the first lookup per needed module parses, so residual re-parse cost of the actually-used module subset remains, and nothing else in the per-file cost changes. Falsifier of my range: under 7.5 s (B right, I too conservative) or 9.5 s or more (judge's stated contradiction threshold; then the cache-saving model is wrong). Under judge's rule, my prediction means the practical-speed claim comes out "inconclusive," not confirmed.

**json.test.tml, off, repaired.** **HYPOTHESIS:** 10.5–12.5 s, not B's 8.0–10.5 s, same reasoning. Falsifier: under 9 s or over 14 s.

**std/json suite, off, repaired.** **HYPOTHESIS:** 80–100 s against today's 107.0 s (FACT: file 05, G-083/E1 table). Shared in-process cache across 23+ files helps less than B assumes if per-file codegen dominates. Falsifier: under 70 s.

**core/str on vs off, both repaired, matching test IDs/outcomes.** **HYPOTHESIS:** on is 18–28% faster in total wall; this does *not* clear the judge's 25% gate cleanly — expect borderline. Falsifier of my range: under 10% or over 40%. **RECOMMENDATION:** If on vs off differs by under 25% with matching outcomes, do not issue a fast-path speed recommendation; issue a correctness-only verdict (fast-path restored to working, no measured speed advantage yet).

## Protocol corrections (flagged as necessary)

1. **Cold verification.** `--no-cache` alone is invalid: it only skips the result cache (FACT: file 05, G-084). Cold must be proven by: confirming absence/deletion of `obj_cache` and `incr/incr.<hash>.bin` artifacts before the run, and log lines showing object/IR regeneration after. Also note `tml cache invalidate` is broken per G-084 — do not use it in the protocol.
2. **Cache preservation.** Fast-path deletes `obj_cache`. Before any fast-path run, copy existing `obj_cache` and `incr/` artifacts into `.sandbox/e1_cache_backup/`; restore after E1 completes and verify. This stays inside `.sandbox`, copies no repository source, and loses no preexisting cache — satisfies the authorization boundary.
3. **Manifest integrity.** Copy root `tml.toml` byte-exact into `.sandbox` before editing; after the experiment restore from that copy and verify hash equality. A partial restore would silently change all future compiler behavior (the regression itself was silent, FACT: file 05, G-080/G-084 — the same silence pattern must not recur in the experiment).
4. **Order and threading.** Run original state first, repaired second, same flags and thread counts, same debug binary. One warmup-free cold run each. Do not treat the July figures or file-01 timings as matched controls (FACT: file 05, G-080 says July numbers predate the change — agreed with the judge's warning).
5. **EXTERNAL (unverified):** TOML comments are legal anywhere per the spec, so moving the five lines to the file top cannot break any conformant reader; only this project's `SimpleTomlParser` has the consecutive-comment limitation. Voice B should confirm no other tool parses `tml.toml` (e.g., scripts) before relying on this.

## Cheapest sufficient subset

Four runs, about 25–35 minutes total given measured baselines (FACT: file 05, G-082/G-083: tiny ~11 s, core/str on ~53 s):

1. Tiny `int_literal_inference`, fast-path off, **original** manifest, cold.
2. Same, **repaired** manifest, cold.
3. `--suite=core/str`, fast-path on (default at 33 files), **original**, cold.
4. Same, **repaired**, cold.

Runs 3–4 yield mechanism (bodies captured, AST-cache-hit lines), correctness (compile errors, IDs, outcomes), and one timing pair. Runs 1–2 yield the tiny-file speed gate. json.test.tml, std/json, and the repaired off-vs-on fast-path comparison are optional additions only if the first four complete under ~40 minutes; the on-vs-off comparison is the first to cut because it needs two extra ~50 s runs plus cache-reset handling, and its verdict does not block the mechanism/correctness conclusions.

## Accepted risks

- Single-sample cold timings: ±1 s noise uncontrolled; timing conclusions near threshold boundaries stay inconclusive. Accept.
- Editing a tracked root file: mitigate via `.sandbox` byte backup and post-restore hash check; residual risk is a crash mid-run leaving the repaired manifest in place — detect by git diff after run.
- Fast-path cache deletion: mitigate via backup/restore above; if restore fails, preexisting caches are rebuilt on next runs at one-time cost. Accept.

## Evidence that would change my position

- Bodies still 0 with restored manifest → G-080 is not the (sole) cause; look at `should_cache` predicates directly.
- Tiny repaired at 9.5 s or more → cache-saving model wrong; the 4,660 ms is not re-parse-bound or cache acceptance is still failing elsewhere.
- Undefined-value errors persist at 10+ in repaired core/str → fast-path body capture depends on something beyond AST-cache acceptance (FACT: file 05, G-083 `generate_support.cpp:771-817` — re-read needed).
- core/str on vs off within ±10% → fast-path has no speed case in this configuration; recommend keep-for-correctness only, or revisit the 32-file threshold.
