**Position.** E1 is the right experiment: cheap, reversible, no rebuild, and it attacks the one unexecuted link in the chain — G-080 was read in code but never run in isolation (file 05, G-080 "Not done"). I expect it to confirm mechanism and correctness, with wall-time gains real but smaller than voice B's midpoints, because first-parse costs remain even when caches work. Two protocol corrections are required before the numbers mean anything: same-session pre-edit controls, and repetition for the wall gates.

**Facts relied on.** Parser fails on ≥2 consecutive comment lines in `[package]`, error stored never printed (file 05, G-080). Both in-process caches gate on workspace membership (G-081). Tiny file: 54 lookups, 4,660 ms of 10.7–12.1 s; json.test.tml: 7,294 ms of 15.6 s (G-082). Fast-path today: 0 bodies captured, 3,283 methods skipped, core/str 2/33 pass with 24 "use of undefined value" errors, 53.1/52.4 s (G-083). `--no-cache` only skips result cache; `tml cache invalidate` edits wrong file (G-084). July record: core/str 33/33, std/json 23/23 with fast-path on (G-083, DOC).

**Predictions, recorded before results.**

- **P1 (mechanism).** After edit, manifest parses, caches accept core/std modules, "AST cache hit" lines appear, fast-path log shows captured bodies in range 2,800–3,283 methods. HYPOTHESIS, confidence high for >0, medium for near-full count (some modules may be legitimately non-cacheable). Falsifiers: captured = 0 with parse success → second gate exists beyond G-080; captured < 500 → mechanism incomplete.
- **P2 (correctness).** `--suite=core/str`, fast-path on, repaired: 0 "use of undefined value" errors (from 24); ≥31/33 pass. I allow ≤2 non-undefined failures because tree moved past the 07-18 record (FACT, G-083 DOC). Falsifier: ≥10 undefined-value errors → repair insufficient.
- **P3 (tiny, off, repaired cold).** Median of 3 runs: 6.5–8.3 s. Reasoning: 4,660 ms re-parse removed (FACT, G-082) is an upper bound; the 86 ms/lookup bundles search plus parse, and first parses remain. Judge gate <8 s: I predict narrow pass. Falsifier of my residual-cost model: <6.0 s. Falsifier of B: ≥9.5 s (agree with judge).
- **P4 (json.test.tml, off, repaired).** 9.5–12.5 s. Falsifier: ≥13.5 s → savings do not scale with lookup share; <8.0 s → B's model right, mine wrong.
- **P5 (std/json suite, off, repaired).** 65–90 s, lower confidence; suite shares one process so amortization could beat range. Falsifier: ≥100 s → per-file savings do not accumulate.
- **P6 (core/str on vs off, both repaired).** Ratio on/off total wall 0.70–0.85. Judge gate ≥25% improvement: I lean pass, roughly 55% odds. HYPOTHESIS behind it: once in-process caches work, off-mode improves too, compressing the gap the fast-path was built to close — the fast-path's recorded value dates from the 07-18 broken-cache config (FACT, G-083). Falsifier: ratio ≥0.90 → fast-path adds nothing at 33 files; ≤0.60 → compression hypothesis wrong.

Per judge rule: today's 10.7–12.1 / 15.6 / 107.0 / 53 s figures are directional reference only, not matched controls.

**Protocol corrections.**

1. **RECOMMENDATION — same-session pre-edit controls.** Add fresh pre-edit runs: tiny off ×3, core/str on ×1. Cost ≈ 90 s. Without them the 8/9.5 s gate compares repaired runs against hours-old numbers; EXTERNAL (unverified): Windows wall noise (Defender scanning freshly written obj/IR files, thermal) can exceed the gate margin — voice B can check MsMpEng CPU during runs.
2. **RECOMMENDATION — cold verification.** `--no-cache` and `cache invalidate` are broken (FACT, G-084). Establish cold by deleting obj_cache/incr artifacts directly, logging exactly what was deleted, and grepping: pre-edit runs must show 0 "AST cache hit" and "Deferred bodies captured: 0".
3. **RECOMMENDATION — cache preservation.** Before first fast-path-on run, copy obj_cache into .sandbox; after all on-runs, restore, verify by file count plus hash list. Fast-path deletes obj_cache (judge brief); without this, on-runs destroy warm state later runs and owner work rely on.
4. **RECOMMENDATION — edit/restore.** Copy original `tml.toml` to .sandbox, edit, restore at end, verify byte-identical via hash and clean `git status`. No rebuild.
5. **RECOMMENDATION — abort-early ordering.** Edit → one tiny compile → grep discovery/cache evidence → if discovery not restored, stop, restore, report refutation. Cheapest falsification first; saves the 53 s and 107 s runs when mechanism already dead.
6. **RECOMMENDATION — gate wording.** "Bodies >0" too weak. Require ≥500 captured for "mechanism supported"; 1–499 ambiguous. Require identical executed-test-ID sets across manifest states before comparing outcomes.
7. **RECOMMENDATION — power caveat.** core/str at 33 files sits just over the 32-file threshold (FACT, G-083 DOC); weakest case for the fast-path gate. If ratio lands 0.85–0.95, defer fast-path verdict to a larger suite; do not recommend removal on core/str alone.

**Cheapest sufficient subset if budget tightens.** Pre-edit tiny off ×1 and core/str on ×1; edit; tiny off ×3; core/str on ×1 with body-capture log and per-test IDs; core/str off ×1. Drop json.test.tml and std/json suite — they re-confirm mechanism, add no decision. Compute ≈ 5 min; total well under one hour.

**Accepted risks.** In-place edit of tracked file (mitigated by correction 4); wall noise on 3-rep medians (noted in gate reading); core/str-only fast-path verdict (correction 7).

**What changes my position.** Parse succeeds but caches still refuse modules → G-081 gate list incomplete, hunt second membership check. Cache hits appear but tiny wall ≥9.5 s → G-082 attribution wrong, cost sits elsewhere (IR emission, codegen), redirect to file 01. On/off ratio ≥0.90 with matched IDs → fast-path worthless once caches work; recommend owner consider removal over repair.
