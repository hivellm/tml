**RECOMMENDATION —** Approve bounded E1, conditional on verified cache preservation before any fast-path run. Treat manifest repair, correctness recovery, and speed improvement as separate claims; accepting one must not imply accepting others.

**HYPOTHESIS —** Manifest repair will restore workspace-dependent caching and captured library bodies, but will not establish fast-path correctness without matched test identities and outcomes.

## Evidence and scope

**FACT —** Root manifest parsing fails on consecutive comments according to code tracing; isolated parser reproduction remains undone (file 05, G-080). Workspace membership gates both relevant in-process caches (file 05, G-081), and cached modules determine which library bodies fast-path captures (file 05, G-083).

**FACT —** Existing logs show absent AST cache hits, repeated library searches, zero captured bodies, and library-function undefined-value errors (file 05, G-081–G-083). These findings support proposed causal chain, but repaired-manifest intervention remains unmeasured.

**RECOMMENDATION —** Interpret “correctness repair” narrowly: disappearance of previously identified missing-library-symbol errors under equivalent execution coverage. Do not interpret it as proof that remaining compiler behavior or fast-path semantics are correct.

## Prospective predictions

**HYPOTHESIS —** Following numbers are independent prospective forecasts, not measurements or endorsements of earlier predictions. Timing ratios mean repaired/original total cold wall time, except fast-path ratio, which means repaired on/off. All wall times include bootstrap.

| Claim | Prediction | Explicit falsifier |
|---|---|---|
| Workspace/cache mechanism | Repaired manifest discovers expected workspace packages and produces AST cache hits where original produces none. | Confirmed successful manifest parsing and expected package discovery, but relevant caches still reject those packages or never produce hits during repeated lookups. |
| Body capture | Repaired fast-path captures more than zero library bodies. | Workspace discovery and relevant cache admission recover, but capture remains zero. |
| Identified correctness defect | Previously identified missing-library-function undefined-value errors disappear in repaired `core/str` fast-path run. | Any same identified missing-library-function error persists with restored discovery and capture. |
| Tiny cold wall | Repaired wall is below 8 s; repaired/original ratio is 0.55–0.75. | Wall reaches 8 s or ratio falls outside predicted range. Judge’s stronger contradiction threshold remains 9.5 s; intervening range remains inconclusive for proposed decision gate. |
| JSON file cold wall | Repaired/original ratio is 0.50–0.80. | Matched cold ratio falls outside range. |
| `std/json`, fast-path off | Repaired/original ratio is 0.45–0.80. | Matched cold ratio falls outside range. |
| Tiny and JSON IR generation | Repaired/original IR-generation ratio is below 0.80. | Either matched ratio reaches 0.80 or higher. |
| Repaired `core/str`, fast-path on/off | Total-wall ratio is 0.70–0.90, with identical executed test IDs and outcomes. | Ratio falls outside range, or any test identity/outcome differs. |

**HYPOTHESIS —** Fast-path timing forecast crosses proposed recommendation threshold. Thus mechanism recovery is predicted; qualification for speed recommendation is not assured.

**RECOMMENDATION —** Retain judge’s fast-path gate: on/off ratio at most 0.75, with matching executed IDs and outcomes. A faster run that skips tests, fails compilation, or changes outcomes does not qualify.

**RECOMMENDATION —** Treat timing falsifiers as failures of these bounded-run predictions, not universal performance conclusions. Unexpectedly faster ratios also falsify forecast ranges, without undermining practical benefit.

## Necessary protocol corrections

**FACT —** `--no-cache` skips result caching but does not disable compilation caching through copied compile settings; cache invalidation command targets obsolete incremental-cache filename (file 05, G-084).

**RECOMMENDATION —** Use the following preservation and measurement sequence:

1. Before editing, save the original manifest bytes inside `.sandbox`, including any owner changes, and record their hash. Record the compiler binary hash, complete commands, thread counts, input identities, and initial working-tree state. Do not restore the manifest from Git: that could discard preexisting edits.
2. Identify every incremental, object, and result-cache location touched by these commands, including the exact path recursively deleted by fast-path. Place protected backups only inside `.sandbox`, outside every deletion target. Verify that the backup paths cannot resolve into a deletion target. If this cannot be established safely within the budget, omit fast-path runs.
3. Preserve preexisting cache artifacts before isolating run caches. Start each measured run from equivalent verified cold state. Retain discovery, incremental-cache, object-cache, and result-cache logs. Absence of a cache-hit message alone is insufficient evidence of coldness; confirm which cache paths were checked and whether artifacts were reused.
4. Move only the existing comments. Verify successful workspace discovery from the resulting run. Use the same debug binary and identical paired flags and thread counts. Capture complete wall time, IR-generation time, body counts, compile diagnostics, discovered test IDs, executed test IDs, and outcomes.
5. On normal completion or interruption, restore the exact original manifest bytes and all preexisting cache artifacts. Verify restoration before reporting completion. Remove or quarantine experiment-generated artifacts only from locations positively identified as belonging to E1.

**RECOMMENDATION —** If cache paths or deletion boundaries remain uncertain, preservation takes priority over completing matrix. Do not authorize deletion based solely on directory name.

**RECOMMENDATION —** Compare IDs at discovery and execution separately. Compile failures can prevent execution, so original-versus-repaired execution sets need not match for a genuine repair. Every difference must be explained by restored compilation or another documented cause. Repaired fast-path on/off comparison must match execution sets and outcomes.

**RECOMMENDATION —** Compare diagnostic symbol identities, not only counts. Disappearance of old errors alongside new compile failures supports narrower symbol-availability repair, not overall correctness recovery.

## Cheapest sufficient subset

**RECOMMENDATION —** Prioritize matched original/repaired tiny runs with fast-path off, then matched `core/str` runs with fast-path off/on in both manifest states if preservation is verified. Tiny pair tests cache mechanism and practical latency; `core/str` matrix separates manifest effects from fast-path effects and supplies correctness control.

**RECOMMENDATION —** Next run matched JSON-file pair, then matched `std/json` pair with fast-path off. Drop broader suite timing before dropping restoration checks, cold verification, or test-ID comparison.

**RECOMMENDATION —** If fast-path cannot be run safely, complete tiny and JSON-file pairs and report E1 as cache/per-file evidence only. Do not claim body-capture recovery or fast-path correctness from off-path runs.

**RECOMMENDATION —** If time remains, repeat decisive borderline timing pairs in reverse manifest order. Do not use historical measurements as controls or combine old original-state timings with fresh repaired timings.

## Accepted risk and position changes

**HYPOTHESIS —** Single matched pairs can retain order-dependent machine-state effects despite compiler-cache isolation. This uncertainty matters most near timing thresholds.

**RECOMMENDATION —** Accept limited repetition for this bounded diagnostic experiment, but not unexplained coverage changes or uncertain cache restoration. Keep debug logging identical across paired runs; conclusions apply to that instrumented debug configuration.

**FACT —** Shared-stdlib fast-path changes compilation behavior by capturing library bodies for batch tests (file 05, G-083).

**RECOMMENDATION —** Treat fast-path as specialized test compilation, not demonstrated parity with user-program compilation. Voice B must inspect routing before claiming equivalence. Including fast-path in E1 is justified because E1 directly investigates its failures, not because its speed establishes user-program build speed.

**RECOMMENDATION —** Change mechanism position if comment movement fails to restore discovery, or discovery recovers without predicted cache/capture changes. Withdraw correctness-repair claim if identified missing-symbol failures persist. Reject practical tiny-speed claim under judge’s contradiction threshold, and withhold fast-path speed recommendation unless repaired on/off comparison clears both timing and outcome gates.

**RECOMMENDATION —** Even complete E1 success supports bounded causal diagnosis and owner review of manifest/parser repair. It does not establish full-suite correctness, release-build performance, or justification for broader compiler redesign.
