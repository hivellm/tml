**RECOMMENDATION —** Run bounded E1 as causal and correctness experiment, not as permission to keep manifest edit or enable fast-path. Require verified cold state and safe cache restoration before timing; prioritize matched original/repaired comparisons over broad coverage.

**HYPOTHESIS —** Moving comments will restore workspace discovery, cache eligibility and captured library bodies, removing identified fast-path undefined-value errors. Practical speed improvement remains separate prediction, not consequence already proved by parser trace.

## Evidence and scope

**FACT —** Manifest failure and cache exclusion are read-in-code findings; repaired manifest has not yet been tested. Existing logs show absent AST cache hits and zero captured bodies, consistent with proposed mechanism but not intervention proof (file 05, G-080, G-081, G-083).

**FACT —** `--no-cache` skips result cache but does not establish cold compilation, and documented invalidate command targets different incremental-cache filename from compiler writer (file 05, G-084).

**FACT —** Recorded fast-path failure includes library undefined-value errors, but attachment does not establish that every failure has same cause (file 05, G-083).

**RECOMMENDATION —** Interpret “fresh original” as new execution against exact original manifest bytes, with verified cold compilation state. Old measurements supply context only; they are not controls. Treat predictions below as this response’s prospective predictions, not adoption or validation of earlier predictions.

## Predictions recorded before E1

**HYPOTHESIS — Mechanism.** Repaired manifest will discover workspace packages containing `core`, `std` and `test`; actual library AST cache hits will become nonzero. Repaired fast-path start will capture more than 3,000 methods. That threshold is my prediction; its scale comes from previously skipped method count, not repaired measurement (file 05, G-083).

**HYPOTHESIS — Mechanism falsifiers.** Successful discovery with zero eligible-library cache hits during exercised lookups would refute predicted discovery-to-cache behavior. Successful discovery and cache hits with zero captured bodies would refute predicted sufficiency for fast-path capture. Capture above zero but no more than 3,000 methods would support mechanism while falsifying my capture-count prediction.

**HYPOTHESIS — Correctness.** Repaired `core/str` fast-path run will have zero instances of identified undefined-library-value errors. Any surviving instance falsifies that prediction. Other compile errors or test failures remain possible; their disappearance is not predicted.

**RECOMMENDATION —** Claim correctness repair only for errors demonstrated absent on same executed test IDs. Require repaired fast-path on/off to match executed IDs and per-ID outcomes before recommending fast-path. A shorter passing subset does not qualify.

**HYPOTHESIS — Timing.** These are prospective ranges and decision thresholds, not measurements:

| Matched cold comparison | Prediction | Falsifier |
|---|---|---|
| Tiny, repaired, fast-path off | Wall time below 8 s, including bootstrap | Wall time at least 8 s falsifies my prediction; at least 9.5 s also meets proposed contradiction gate |
| Tiny, repaired/original | Wall-time ratio 0.55–0.75 | Ratio outside range |
| `json.test.tml`, repaired/original, fast-path off | Wall-time ratio 0.50–0.75 | Ratio outside range |
| `std/json`, repaired/original, fast-path off | Wall-time ratio 0.45–0.75 | Ratio outside range |
| Repaired `core/str`, fast-path on/off | Wall-time ratio 0.65–0.75, with identical IDs/outcomes | Ratio outside range, or any ID/outcome mismatch |

**HYPOTHESIS —** Tiny and JSON repaired IR-generation time will each be lower than matched original IR-generation time. Equal or higher time falsifies that prediction; wall-time improvement alone would not rescue it.

**RECOMMENDATION —** Keep prediction evaluation separate from judge’s gates. Tiny wall time from 8 s up to, but not including, 9.5 s falsifies my stricter prediction while remaining inconclusive under proposed practical-speed gates. Fast-path qualifies only at ratio no greater than 0.75 with matching IDs/outcomes.

## Necessary protocol corrections

**RECOMMENDATION — Cache safety is a prerequisite.** Before running fast-path, voice B must identify every cache location read, written or deleted by selected commands, including bootstrap, incremental, object and result caches. Read code paths rather than infer scope from directory names.

1. Record the exact debug-binary hash, original manifest bytes and hash, existing working-tree state, and cache-location inventory. Store preservation artifacts only inside project `.sandbox`.
2. Preserve all preexisting affected cache artifacts before any cold reset or fast-path invocation. Place backups outside every deletion target. Do not copy the repository.
3. If preserving a cache requires moving it across volumes, if cache scope remains unknown, or if `.sandbox` preservation cannot be verified, omit fast-path runs. Do not risk existing artifacts to complete the matrix.
4. Start each timed run with equivalent empty active cache state. Save cache/debug logs proving incremental misses and object compilation rather than reuse. `--no-cache` alone is insufficient.
5. Use guaranteed cleanup on success, failure or interruption. Restore exact manifest bytes and original cache artifacts, then verify contents against the preservation inventory. Keep experiment-generated cache artifacts separate from restored originals.

**RECOMMENDATION —** Include manifest-dependent bootstrap and shared-library generation inside each command’s wall-time interval. Exclude preservation, manifest editing and log analysis from compiler wall time, but count them against experiment budget.

**HYPOTHESIS —** Manifest edits may independently change persistent cache keys. Uncontrolled warm caches could therefore mimic some speed difference without proving in-process-cache mechanism.

**RECOMMENDATION —** Use same working directory, environment, binary, inputs, flags, thread counts and logging level within each pair. Fast-path toggle must be only intended flag difference in on/off pair. Ensure fast-path is explicitly controlled; do not rely on automatic activation threshold.

**FACT —** Fast-path changes compilation behavior by retaining library bodies for shared compilation; its body capture depends on AST-cache eligibility (file 05, G-083).

**RECOMMENDATION —** Mark fast-path on/off as different test-compilation paths. This comparison is justified because that path is experiment’s target, but success does not establish correctness or speed of ordinary user-program builds. Manifest-only pairs must retain same compilation path within each pair.

## Cheapest sufficient subset

**RECOMMENDATION —** Use this order, stopping rather than sacrificing restoration or correctness evidence:

1. **Run matched tiny original/repaired, fast-path off.** Record discovery, cache hits, lookup activity, compile errors, executed test IDs/outcomes, IR-generation time and total wall time. This tests mechanism and practical tiny-speed gate.
2. **Run matched `json.test.tml` original/repaired, fast-path off.** This supplies independent workload check without suite expansion.
3. **If preservation is proven safe, run `core/str` in both manifest states, fast-path off/on.** Record captured bodies and complete per-ID results. This tests targeted correctness repair and repaired on/off speed gate.
4. **Run matched `std/json`, fast-path off, only if budget remains.** Do not trade complete `core/str` correctness comparison for this suite.
5. **If time remains, repeat tiny pair in reverse order.** Use fresh cold state again to expose order sensitivity.

**RECOMMENDATION —** Cheapest sufficient subset for parser/cache mechanism is tiny pair with discovery and actual cache-use evidence. Cheapest sufficient subset for requested fast-path recommendation adds complete `core/str` matrix. Tiny and JSON alone cannot authorize fast-path.

**RECOMMENDATION —** Save machine-readable per-ID outcomes where available, plus raw logs. Report discovery packages, cache-hit counts, captured method/function counts, compile-error identities, executed IDs, skipped or unexecuted IDs, outcomes, IR-generation time and wall time. If IR-generation timing cannot be isolated from existing instrumentation, report it unavailable rather than substituting total compile time.

## Accepted risk and position changes

**RECOMMENDATION —** Accept limited repeat count and single-machine scope within budget. Treat near-threshold single-run timing as provisional. Do not accept unknown cache deletion scope, incomplete restoration or mismatched tests as equivalent limitations.

**HYPOTHESIS —** Discovery restoration plus nonzero captured bodies would support proposed mechanism, but would not by itself prove correctness or explain entire wall-time reduction.

**RECOMMENDATION —** Change position as follows:

- If repaired manifest still fails discovery, stop attributing measured behavior to proposed comment relocation.
- If discovery returns but cache hits or bodies remain absent, investigate next broken dependency rather than broaden timing matrix.
- If identified undefined-value errors persist, reject claim that manifest repair suffices for targeted correctness.
- If repaired tiny remains at least 9.5 s, reject practical tiny-speed prediction despite any mechanism confirmation.
- If repaired fast-path misses required speed threshold or changes IDs/outcomes, withhold fast-path recommendation.
- If mechanism, correctness and timing gates pass, recommend owner consider separate permanent parser fix with explicit parse-error reporting and regression coverage. Temporary comment relocation remains experimental workaround, not complete repair.
