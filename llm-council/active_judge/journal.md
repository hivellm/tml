## 2026-12-05 02:18:01: run started (model cx/gpt-6-astra)

### 2026-12-05 02:18:12: step 1: read: Read owner request and primary evidence before independent proposals.

```json
{
 "files": [
  "llm-council/active_judge/docs/01-owner-request.md",
  "docs/analysis/general-review-2026-12/README.md",
  "docs/analysis/general-review-2026-12/01-where-test-time-goes.md",
  "docs/analysis/general-review-2026-12/02-execution-paths-and-linker-free-options.md"
 ]
}
```

Result: ## llm-council/active_judge/docs/01-owner-request.md

# The owner's request that opened cycle 1 (2026-12-05)

## Decision

Not a decision. This is the request the cycle answers, translated from
Portuguese as faithfully as possible, followed by voice B's reading of it.

## The request (translation)

> I want to take advantage of the fact that technology has evolved since the
> start of the project to do a general analysis. One point bothers me deeply
> today: our test system is getting slower and slower because of the linker.
> Maybe think about a hybrid approach, with a VM or an interpreter, to optimise
> the tests, leaving the build process only for when the user actually wants to
> generate the final executable. Also take the opportunity to analyse the
> project as a whole and list attention points regarding the premise and the
> earlier models that modelled it up to here. As an evolution in the way of
> working, I want you to talk to the other open session and use the same
> structure it is using: multiple LLMs together, through 9router, with Jev, and
> Astra as the judge for long cycle control. This is the structure we will use
> from now on.

Two instructions given later the same day:

> Here in TML everything is in English; that standard is not to be changed.

The owner also asks, as a standing preference, to be told in plain language
whether something is viable, what it means and what there is to decide, not
compiler internals.

## Voice B's reading (an interpretation, open

### 2026-12-05 02:18:37: step 2: consult: Independent proposals needed before critique and experiment selection.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "test-loop-proposals",
 "instruction": "Question A only. Owner request: tests seem slower because of linker; consider hybrid VM/interpreter for tests, native build only for final executables. Owner wants plain-language viability and choices. Attached dossiers are evidence, not independent confirmation; challenge their inferences. Do not consider B's separate reading of owner request. Independently rank current optimized compiler build, profiling/fixing IR generation, library artifact reuse and existing fast-path, startup/hash overhead, linker changes, JIT, mega-binary, VM/interpreter, and alternate backend. For each give expected gain against cited measured baseline, cost, risk, and whether tests exercise shipping code generator. Label claims fact with source, hypothesis, or recommendation. Do not invent measured numbers; proposed decision thresholds and predictions must be explicitly labeled. Distinguish cold compiler-edit loop, TML-source edit loop, warm execution, and result-cache hits. Explicitly adopt, adapt, postpone, or reject owner's hybrid proposal as test-speed intervention, without deciding long-term owner-reserved architecture. Propose cheapest discriminating experiment fitting one hour including build cost. Specify same-machine/same-input baseline, cache controls, metrics, correctness checks, thresholds, your prediction before results, and evidence that changes your ranking. Identify uncertainties in claims that library reuse preserves codegen coverage, text emission explains CPU time, JIT cannot help, and historical optimized-build speedup transfers today. No execution. Answer at most 10000 characters.",
 "attachments": [
  "docs/analysis/general-review-2026-12/01-where-test-time-goes.md",
  "docs/analysis/general-review-2026-12/02-execution-paths-and-linker-free-options.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/001-test-loop-proposals-A.md

**Position.** The owner's premise is falsified by the attached measurements: the linker is roughly 1% of a cold run (file 01, G-001), so a hybrid VM/interpreter or JIT-for-tests is the wrong intervention. The dominant cost is the compiler re-generating library IR text per test file in an unoptimised build, plus a fixed 2.3 s per invocation (file 01, G-003, G-004, G-007). I rank (1) optimised compiler build, (2) profiling/fixing IR generation, (3) library artifact reuse, (4) startup/hash fix far above every execution-path option, and I reject the hybrid proposal as a test-speed measure.

## Ranking (gain is against the cold baseline of file 01, G-003/G-005; all gains HYPOTHESIS unless a source is cited)

1. **Optimised compiler build.** Gain: factor 1.86-2.11 on cold compile time, measured July on one version (file 01, G-007, DOC); since 70-95% of cold time is compiler-internal (G-003), nearly all of that factor applies. Cost: one release build via `scripts\build.bat`; must then invalidate the stale-v0.3.67 release cache. Risk: low; codegen differences between debug/release could expose latent bugs, which is arguably desirable. Tests exercise shipping codegen: yes.
2. **Profiling/fixing IR generation.** Gain: unknown until a CPU profile exists; G-003 shows 8.1-8.5 s of 10.7 s in IR generation for a tiny file but the split between re-parsing, library bodies and text printing is unmeasu

### 2026-12-05 02:21:02: step 3: consult: Single cross-critique must resolve protocol flaws before B feasibility review.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "test-loop-cross-critique",
 "instruction": "Cross-critique Question A proposals attached. Answer at most 10000 characters. Label claims fact with source, hypothesis, or recommendation. Give strongest objection to each leading option: optimized current compiler, profile-driven generator fixes, existing fast-path, persistent library reuse, startup work, and VM/JIT alternatives. Identify factual errors in other proposals without treating family agreement as independent evidence. Resolve these protocol issues: fast-path end-to-end timing must include bootstrap; failed existing fast-path does not automatically falsify persistent reuse; changing suite size between arms invalidates comparison; source-edit latency remains unmeasured; CRC and tests.json share measured interval; historical full-run denominator cannot establish current linker percentage; suspected unwind crash is not reproduced. Recommend cheapest discriminating experiment within one hour, with same-input baseline, cache controls, metric, correctness gate, thresholds and your independent prediction before results. Compare fast-path on/off versus current optimized/debug build including compiler build cost. State fallback if existing flags cannot force fast-path without rebuilding. Do not authorize destructive cache deletion or unsafe metadata-only compiler identity. Preserve dissent on reject versus postpone hybrid and coverage implications. No further critique round planned; B next checks feasibility against code.",
 "attachments": [
  "llm-council/active_judge/outputs/001-test-loop-proposals-A.md",
  "llm-council/active_judge/outputs/001-test-loop-proposals-C.md",
  "llm-council/active_judge/outputs/001-test-loop-proposals-D.md",
  "llm-council/active_judge/outputs/001-test-loop-proposals-E.md",
  "llm-council/active_judge/outputs/001-test-loop-proposals-F.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/002-test-loop-cross-critique-A.md

**Position.** The five proposals converge on the same ordering for correlated reasons: they share the same attachments and similar priors, so their agreement is one shared judgment, not five independent confirmations; the judge should not count heads. I side with A and E on rejecting the hybrid as a test-speed intervention rather than postponing it, and I find C and D the most rigorous on protocol. A contains the most internal inconsistencies despite the clearest writing.

## Strongest objection to each leading option

**Optimized current compiler.** The 1.86–2.11x factor is a stale DOC measurement at v0.3.67 (FACT: file 01, G-007), and in the compiler-edit loop the optimized binary is itself the artifact being rebuilt each edit, so build duration — unmeasured anywhere — may exceed the test-time savings. **HYPOTHESIS:** if a release build takes longer than the per-edit test savings it enables, rank 1 becomes net negative for the loop it is meant to fix. The experiment must record build time as a primary outcome, not a footnote.

**Profile-driven generator fixes.** No CPU profile exists (FACT: file 01 lists it unmeasured), so every gain number attached to this option is ungrounded; the "text emission dominates" story is a narrative, and the profile could instead show monomorphisation or re-parse of library sources, whose fixes carry mid-stabilisation correctness risk. Strongest o

### 2026-12-05 02:23:36: step 4: ask_claude: Cross-critique complete; B must check controls, provenance, cost and coverage before experiment authorization.

```json
{
 "type": "voice_b",
 "request": "Adversarial feasibility review for Cycle 1 Question A. Review docs/analysis/general-review-2026-12/01-where-test-time-goes.md and 02-execution-paths-and-linker-free-options.md, plus llm-council/active_judge/outputs/002-test-loop-cross-critique-{A,C,D,E,F}.md. Label claims fact with code/source, hypothesis, or recommendation. No benchmark execution or source changes requested yet.\n\n1. Verify existing runtime controls for stdlib fast-path force-on/off on identical inputs, especially recorded std/json suite. Verify bootstrap lifetime, cache layers, and supported non-destructive means to establish equivalent cold runs. Scratch only in .sandbox/; no cache deletion or repository copies. If controls unavailable, say exactly what prevents comparison. Do not substitute different input sets between arms.\n2. Verify current debug provenance and whether current-source optimized build can coexist through supported scripts\\build.bat configuration. Estimate build and measurement feasibility within one hour total; distinguish estimates from recorded timings. Identify whether matched incremental compiler-edit build costs can be measured, rather than comparing clean release build against incremental debug build.\n3. Verify generator routing and fast-path coverage differences against user builds: library linkage, generic ownership, artifact invalidation, and tests that could expose differences. Check reported at-least-99.5% AST routing basis. Identify safe deliberate-failure check and exact source restoration procedure.\n4. Identify available profiling and timing instrumentation; whether CRC and tests.json loading can be split without build. External hash timing alone must not be claimed equivalent to internal implementation. Correct critique overclaims: historical bootstrap does not establish current universal single-file failure; JIT does not eliminate test execution; cancelled clean release build does not establish per-edit cost.\n5. Recommend cheapest valid fixed-workload experiment and fallback, with exact supported commands, baseline, metrics, proposed decision thresholds, correctness gates and wall-clock budget. Prioritize fast-path comparison if runtime controls exist; otherwise current optimized/debug comparison if build fits; otherwise current-generator profile plus source-edit measurement. Preserve subprocess isolation and content-sensitive cache identity.\n6. Record your independent predictions before any new results, referencing existing llm-council/bench/2026-12-05-voice-b-predictions.md where applicable. If measurements mentioned in compiled state are already underway or complete, identify their preregistration and provenance; separate those results from predictions for still-unrun comparisons.\n\nRepository constraints bind: never read .env; compiler builds only scripts\\build.bat; compiler-tml/ frozen; no destructive git operations, worktrees, temporary directories or repository copies. Return concise review with source 
```

Result: paused: waiting for llm-council/active_judge/queue/003-reply.md

### 2026-12-05 02:50:51: reply received for request 003

## 2026-12-05 02:50:51: run started (model cx/gpt-6-astra)

### 2026-12-05 02:51:20: step 5: consult: New parser-regression evidence changes experiment; independent predictions required before repaired runs.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "e1-independent-predictions",
 "instruction": "Prediction phase only, not second cross-critique. New B code/log evidence identifies manifest parser regression; see attachment. Assess proposed bounded E1 independently, without other voices' answers. E1 moves existing consecutive root tml.toml comments to parser-safe position, same debug binary, then restores exact original text. Compare fresh original versus repaired manifest on same machine, inputs, flags and thread counts: tiny int_literal_inference, json.test.tml, std/json with fast-path off; core/str with fast-path off/on in both manifest states if safely feasible. Measure wall time including bootstrap, IR-generation time, discovery/cache hits, captured bodies, compile errors, executed test IDs and outcomes. Verify cold via incremental/object logs, not --no-cache alone. Fast-path deletes obj_cache; authorization requires safe preservation/restoration of cache artifacts only in .sandbox, no repository copy or loss of preexisting caches. Budget at most one hour; prioritize causal and correctness comparison over broad matrix. Proposed interpretation gates: discovery restored plus bodies >0 supports parser/cache mechanism; disappearance of identified undefined-value errors supports correctness repair, but full test-ID/outcome comparison required; tiny repaired cold wall <8 s supports practical speed claim, >=9.5 s contradicts B's prediction, intervening range inconclusive; repaired core/str on must reduce total wall at least 25% versus repaired off with matching test IDs/outcomes to qualify fast-path speed recommendation. Thresholds are proposed decision rules, not measurements. Record your own predictions for mechanism, correctness, timing ratios/ranges, and explicit falsifiers before results. Flag any necessary protocol correction, cheapest sufficient subset and accepted risk. Distinguish facts, hypotheses, recommendations. Do not treat old timing baselines as matched controls or prior post-run predictions as prospective. Answer <=10000 characters.",
 "attachments": [
  "docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/004-e1-independent-predictions-A.md

## Position

E1 will confirm the mechanism (bodies captured > 0, discovery restored) and the correctness repair (core/str compile errors collapse). It will not confirm B's aggressive wall-time numbers: my prediction lands in the judge's inconclusive band for the tiny file, roughly 8–9.5 s, because G-082's 4,660 ms lookup cost will shrink but not vanish.

## Predictions (recorded before results)

**Mechanism.** **HYPOTHESIS:** Repaired manifest, fast-path start logs "Deferred bodies captured" with > 3,000 methods and > 1,500 funcs, matching G-083's skipped counts of 3,283/1,891 within ±10%. Falsifier: bodies still 0, or captured under 500 methods, on the repaired state. That refutes the G-080 → G-083 causal chain and sends investigation back to `PackageRegistry::load_impl` / `should_cache` (FACT: file 05, G-080, G-081, G-083).

**Discovery/cache evidence.** **RECOMMENDATION:** Treat "AST cache hit" log lines (FACT: file 05, G-081 measured their absence) as the primary discovery-restored signal, plus bodies > 0 as secondary. Falsifier: zero AST-cache-hit lines in repaired run.

**Correctness.** **HYPOTHESIS:** `--suite=core/str` fast-path on, repaired: 33 tests executed, 31–33 passed, at most 2 compile errors, zero "use of undefined value" errors for library functions. Falsifier: 10 or more undefined-value errors, or test IDs/outcomes differing from the documented 33-of-33 July

### 2026-12-05 02:53:12: step 6: ask_claude: Independent predictions recorded; matched reversible intervention can now test manifest/cache causal chain.

```json
{
 "type": "experiment",
 "request": "Run E1 within 1 hour wall-clock, including preservation and restoration. Recommendation: test manifest workaround only; no permanent edits or compiler rebuild. Sources: docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md, files 01/02, and llm-council/active_judge/outputs/004-e1-independent-predictions-{A,C,D,E,F}.md. Your prior predictions and these independent forecasts are preregistered; do not revise them after results.\n\nProtocol:\n1. Record initial working-tree state, exact manifest bytes/hash, debug binary path/hash, commands, inputs, thread counts and logging settings. Preserve original manifest under .sandbox. Never read .env. No repository copies, worktrees, destructive Git, or compiler-tml work.\n2. Read code to identify every cache path read, written or deleted by selected commands, including fast-path recursive deletion targets. Preserve all affected preexisting artifacts under .sandbox outside deletion targets; verify inventory/hashes. Use safe reversible isolation where possible. Do not run fast-path if preservation or deletion boundaries remain uncertain. Do not delete preexisting unpreserved artifacts. --no-cache alone does not establish coldness; obsolete cache-invalidate command is not sufficient.\n3. For each timed run establish equivalent empty active compiler/result caches, verify artifact state and regeneration from logs. Keep binary, environment, inputs, flags, thread count and logging identical within manifest pairs. Include all bootstrap and shared-library generation in command wall time. Move only existing comments into parser-safe placement for repaired condition. Confirm parse/discovery rather than assuming repair.\n4. First run matched original/repaired tiny int_literal_inference with fast-path off. Prefer three cold pairs, alternating order after first original/repaired pair, if budget permits; report every observation and medians. If discovery does not recover, stop broader matrix and report falsification.\n5. If safe, run core/str original fast-path on, repaired on, and repaired off. Add original off if budget permits. Explicitly control fast-path using verified existing controls. Compare discovered IDs separately from executed IDs: original compile failures may prevent execution; explain each difference. Repaired on/off must execute identical IDs with identical per-ID outcomes for speed qualification.\n6. Next priorities: matched original/repaired json.test.tml off; then matched std/json off. Never use unmatched historical timings as controls. Drop optional runs before compromising restoration or hour limit.\n7. In guaranteed cleanup, restore exact original manifest and all preexisting caches; quarantine only known experiment-generated artifacts under .sandbox. Verify original hashes/inventory and initial working-tree differences. Preexisting owner edits must remain intact; clean Git state is not required. Report any restoration failure explicitly.\n\nRecord 
```

Result: paused: waiting for llm-council/active_judge/queue/005-reply.md

### 2026-12-05 03:17:34: reply received for request 005

## 2026-12-05 03:17:34: run started (model cx/gpt-6-astra)

### 2026-12-05 03:17:53: step 7: read: Recover ranked options, dissent and owner's wording before evidence-based discrete judgment.

```json
{
 "files": [
  "llm-council/active_judge/docs/01-owner-request.md",
  "llm-council/active_judge/outputs/002-test-loop-cross-critique-A.md",
  "llm-council/active_judge/outputs/002-test-loop-cross-critique-D.md",
  "llm-council/active_judge/outputs/002-test-loop-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/docs/01-owner-request.md

# The owner's request that opened cycle 1 (2026-12-05)

## Decision

Not a decision. This is the request the cycle answers, translated from
Portuguese as faithfully as possible, followed by voice B's reading of it.

## The request (translation)

> I want to take advantage of the fact that technology has evolved since the
> start of the project to do a general analysis. One point bothers me deeply
> today: our test system is getting slower and slower because of the linker.
> Maybe think about a hybrid approach, with a VM or an interpreter, to optimise
> the tests, leaving the build process only for when the user actually wants to
> generate the final executable. Also take the opportunity to analyse the
> project as a whole and list attention points regarding the premise and the
> earlier models that modelled it up to here. As an evolution in the way of
> working, I want you to talk to the other open session and use the same
> structure it is using: multiple LLMs together, through 9router, with Jev, and
> Astra as the judge for long cycle control. This is the structure we will use
> from now on.

Two instructions given later the same day:

> Here in TML everything is in English; that standard is not to be changed.

The owner also asks, as a standing preference, to be told in plain language
whether something is viable, what it means and what there is to decide, not
compiler internals.

## Voice B's reading (an interpretation, open

### 2026-12-05 03:18:08: step 8: read: Primary E1 evidence and regression code facts needed before choosing permanent repair.

```json
{
 "files": [
  "llm-council/bench/2026-12-05-e1-results.md",
  "docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md",
  "docs/analysis/general-review-2026-12/03-premise-then-and-now.md",
  "docs/analysis/general-review-2026-12/04-how-earlier-models-built-it.md"
 ]
}
```

Result: ## llm-council/bench/2026-12-05-e1-results.md

# E1 results: moving the comment block in the root manifest

Voice B, 2026-12-05. Protocol: request 005 (`llm-council/active_judge/queue/005-claude.md`).
Predictions were written before the runs and are not revised here:
`llm-council/bench/2026-12-05-voice-b-predictions.md` (voice B) and
`llm-council/active_judge/outputs/004-e1-independent-predictions-{A,C,D,E,F}.md`.

Raw logs stay under `.sandbox/` (`e1_*.out`, `e1_runs.log`, `e1_state_before.log`,
`e1_restore.log`); this file is the durable record.

## 1. State, inputs and method

| Item | Value |
|---|---|
| Working tree at start | HEAD `95994ff3`, branch `fix/era0-stabilization`; 23 modified tracked files, 2 modified submodule entries (`src/gcc`, `src/llvm-project`), 3 untracked paths |
| Original manifest | root `tml.toml`, 534 bytes, 19 CRLF lines, SHA-256 `7d5409e81a3441bd396f970ed0901f85ccbdd195fc3ac9088611faf3483b161d` |
| Repaired manifest | the same 19 lines and 534 bytes; the five comment lines (8 to 12) moved to directly after line 1; nothing added or removed; SHA-256 `791540a89c5f2c0cfa320ca54ffd775e500a2710121bc56651e38079691de445` |
| Compiler | `build/debug/bin/tml.exe` SHA-256 `99dc7a1a…43ec`; `plugins/tml_compiler.dll` SHA-256 `c18d4dad…fe19` (71,598,080 bytes, 2026-07-24 22:26); `plugins/tml_codegen_x86.dll` SHA-256 `683104f7…57bf`. No rebuild |
| Machine | Windows 11, 32 logical CPUs. No `TML_*` environment variable set, except `TML_STDLIB_FASTPATH` as stated per run. Thread op

### 2026-12-05 03:18:40: step 9: jev: E1 separates immediate repair from engine replacement; discrete choice needs independent judgment.

```json
{
 "label": "test-loop-after-e1",
 "state": {
  "evidence": {
   "file": "llm-council/bench/2026-12-05-e1-results.md"
  },
  "mechanism": {
   "file": "docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md"
  },
  "choice_context": "Recommendation: prioritize native-path manifest/parser repair and regression checks, then measure current optimized compiler and persistent library reuse. Do not start VM/interpreter replacement for test speed. Preserve native tests, process isolation and content-based cache invalidation. E1 establishes local repair benefit, not full-suite gain. Existing fast-path loses at 33 files; no evidence establishes larger-run default. A/E reject hybrid as present intervention; D prefers postponing supplementary hybrid; F rejects replacement while postponing architecture. D receives no special weight. No subsystem retirement or weeks-long project authorized. Optimized compiler gains remain unmeasured at current revision."
 },
 "questions": {
  "direction": {
   "type": "choice",
   "instructions": "Choose best immediate direction from measured bottleneck, correctness, effort and preservation of production-codegen coverage. Treat future engine capabilities as hypotheses.",
   "criteria": {
    "native_repair_first": "Repair manifest discovery/parser with regression coverage; keep native test execution; measure remaining costs before architectural work.",
    "hybrid_first": "Recommend starting VM/interpreter hybrid as primary test-speed intervention before native repair and follow-up measurement.",
    "jit_first": "Prioritize enabling ORC for tests before native repair and follow-up measurement.",
    "defer_all": "Make no repair request because E1 evidence is insufficient."
   }
  },
  "repair_causality": {
   "type": "noul",
   "instructions": "Assess claim: E1 supports manifest-discovery failure as cause of lost library-cache admission and observed undefined-library-value failures, sufficient to justify bounded repair plus regression tests; it does not prove all test failures fixed."
  },
  "fastpath_scope": {
   "type": "noul",
   "instructions": "Assess claim: repaired fast-path is slower for measured 33-file suite, but available evidence does not justify extrapolating its break-even point or changing default for every suite size."
  },
  "hybrid_bottleneck": {
   "type": "noul",
   "instructions": "Assess claim: replacing native test execution with VM/interpreter is not presently justified as primary speed intervention, given dominant IR-generation costs, absent interpreter, semantic duplication and lost production-codegen coverage; supplementary future use remains open."
  }
 }
}
```

Result: {
 "answers": {
  "direction": {
   "type": "choice",
   "choice": "native_repair_first",
   "confidence": 1.0,
   "probabilities": {
    "native_repair_first": 1.0,
    "hybrid_first": 0.0,
    "jit_first": 0.0,
    "defer_all": 0.0
   }
  },
  "repair_causality": {
   "type": "noul",
   "noul": 0.92
  },
  "fastpath_scope": {
   "type": "noul",
   "noul": 0.94
  },
  "hybrid_bottleneck": {
   "type": "noul",
   "noul": 0.91
  }
 },
 "usage": {
  "input_tokens": 10341,
  "output_tokens": 117
 }
}

### 2026-12-05 03:19:07: step 10: ask_claude: E1 and Jev support native repair first; code fix converts measured diagnosis into progress.

```json
{
 "type": "code",
 "request": "Implement bounded workspace manifest parser repair supported by G-080 and E1. Sources: docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md; llm-council/bench/2026-12-05-e1-results.md. Jev chose native_repair_first; this authorizes narrow reversible fix, not architecture changes.\n\nKeep work within one hour wall-clock. Follow repository rules: scratch only .sandbox/, no destructive git operations or branch switching, compiler builds only through scripts\\build.bat, compiler-tml/ frozen, never read .env. Preserve unrelated edits.\n\nFix parser handling of consecutive comments in package sections, rather than rearranging manifest comments as permanent workaround. Add focused regression coverage using existing harness where feasible: original manifest formatting must populate workspace registry; consecutive comments, blank lines and section boundaries must not lose package entries. Keep cache content invalidation, code-generator selection, fast-path threshold and suite process isolation unchanged. Do not broaden into CLI flag handling or JIT work.\n\nValidation protocol fixed before execution: baseline is original parser behavior from E1 on same machine and inputs, plus focused pre-fix reproduction if cheap. Measure parser regression outcomes, discovered workspace entries, AST-cache admission/body capture where existing instrumentation permits, and core/str executed/passed counts with identical E1 configuration. Correctness acceptance: regression fixture fails before fix and passes after; original manifest parses without rearrangement; core/str executes and passes all 33 tests in configuration previously repaired by comment relocation; no new failures in focused existing parser tests. Any unmet gate means incomplete repair, not success. These are correctness gates, not new speed claims. E1 supports prediction that parser fix restores discovery and coverage; do not claim timings from comment relocation as measured performance of permanent patch.\n\nReport exact changed files, commands, compiler build identity, baseline provenance, regression results, coverage counts and elapsed wall time. Record your correctness prediction before running validation. If build or validation cannot fit budget, stop and report exact missing gate; do not launch full test run or use unknown test flags. Leave narrowly scoped changes for review, with no commit or publication."
}
```

Result: paused: waiting for llm-council/active_judge/queue/007-reply.md

### 2026-12-05 03:50:11: reply received for request 007

## 2026-12-05 03:50:11: run started (model cx/gpt-6-astra)

### 2026-12-05 03:50:25: step 11: read: Repair has unmet acceptance gate and extra build changes; inspect evidence alongside premise dossiers before closure.

```json
{
 "files": [
  "docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md",
  "docs/analysis/general-review-2026-12/06-cpp-unit-tests-do-not-build.md",
  "docs/analysis/general-review-2026-12/03-premise-then-and-now.md",
  "docs/analysis/general-review-2026-12/04-how-earlier-models-built-it.md"
 ]
}
```

Result: ## docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md

# 05 — A silent regression behind the per-file cost

**Question this file answers:** why does every test file spend seconds
re-reading the standard library, and why do test runs of 32 files or more fail
today?

**Short answer.** Since 2026-07-20 the compiler cannot read the project's own
`tml.toml`, and it does not say so. Two things follow. It no longer keeps
library code in memory between uses, so it re-reads all of it dozens of times
per test file. And the batch mode for large runs, switched on two days earlier,
lost every library function.

**Status.** Confirmed by experiment on 2026-12-05 (E1, end of this file). With
the five comment lines moved to the top of `tml.toml` and nothing else changed,
the same compiler keeps library code in memory again, the batch mode gets every
library function back, and test files compile 28 to 45% faster. One expectation
failed: the batch mode, once it works, is slower than not using it on a 33-file
suite (G-085). The manifest was put back after the experiment. The same day
the manifest reader itself was repaired in the working tree, uncommitted (see
"The repair" near the end of this file): with `tml.toml` untouched, the checks
give the same counts as E1.

Labels as in file 01: **MEASURED** (today's logs in `.sandbox/perf_*` and
`.sandbox/e1_*`), **READ-IN-CODE**, **DOC**, **INFERRED**.

---

## G-080 — The root manifest fails to parse, without a message

**Evide

### 2026-12-05 03:50:48: step 12: ask_claude: Repair evidence supports narrow fix, but extra build changes and unmet existing-test gate need focused review before closure.

```json
{
 "type": "review",
 "request": "Review uncommitted manifest repair from queue/007-reply.md and general-review files 05/06. Scope: SimpleTomlParser::skip_comment, all caller assumptions, new manifest_parser_test.cpp, and CMake additions. No broad C++ suite repair. Check EOF/CRLF/inline comments, quoted #, section boundaries, arrays, malformed input behavior, and whether repeated skipping can consume meaningful input. Inspect whether standalone test target compiles production parser rather than copied implementation, whether new tests remain connected to normal test discovery, and whether C++ standard/oldnames workarounds are correctly platform- and toolchain-scoped. Report exact diff facts, blockers, narrow corrections recommended, and which acceptance gates remain unrun. Distinguish parser correctness evidence from build-system acceptance; do not present standalone success as existing-suite success. Review only; no new benchmark or code changes authorized. Keep within one hour. Follow repository constraints: no .env, temporary directories, worktrees, repository copies, destructive git operations, or compiler-tml work; scratch only .sandbox/; compiler builds only scripts\\build.bat. Return bounded recommendation on retaining narrow repair pending owner review, with explicit residual risks and no commit or publication."
}
```

Result: paused: waiting for llm-council/active_judge/queue/008-reply.md

### 2026-12-05 04:11:04: reply received for request 008

## 2026-12-05 04:11:04: run started (model cx/gpt-6-astra)

### 2026-12-05 04:11:19: step 13: read: Parser review clears narrow repair; primary timings and option rankings needed for A synthesis without overstating acceptance.

```json
{
 "files": [
  "llm-council/bench/2026-12-05-e1-results.md",
  "llm-council/active_judge/outputs/002-test-loop-cross-critique-A.md",
  "llm-council/active_judge/outputs/002-test-loop-cross-critique-F.md",
  "llm-council/active_judge/docs/01-owner-request.md"
 ]
}
```

Result: ## llm-council/bench/2026-12-05-e1-results.md

# E1 results: moving the comment block in the root manifest

Voice B, 2026-12-05. Protocol: request 005 (`llm-council/active_judge/queue/005-claude.md`).
Predictions were written before the runs and are not revised here:
`llm-council/bench/2026-12-05-voice-b-predictions.md` (voice B) and
`llm-council/active_judge/outputs/004-e1-independent-predictions-{A,C,D,E,F}.md`.

Raw logs stay under `.sandbox/` (`e1_*.out`, `e1_runs.log`, `e1_state_before.log`,
`e1_restore.log`); this file is the durable record.

## 1. State, inputs and method

| Item | Value |
|---|---|
| Working tree at start | HEAD `95994ff3`, branch `fix/era0-stabilization`; 23 modified tracked files, 2 modified submodule entries (`src/gcc`, `src/llvm-project`), 3 untracked paths |
| Original manifest | root `tml.toml`, 534 bytes, 19 CRLF lines, SHA-256 `7d5409e81a3441bd396f970ed0901f85ccbdd195fc3ac9088611faf3483b161d` |
| Repaired manifest | the same 19 lines and 534 bytes; the five comment lines (8 to 12) moved to directly after line 1; nothing added or removed; SHA-256 `791540a89c5f2c0cfa320ca54ffd775e500a2710121bc56651e38079691de445` |
| Compiler | `build/debug/bin/tml.exe` SHA-256 `99dc7a1a…43ec`; `plugins/tml_compiler.dll` SHA-256 `c18d4dad…fe19` (71,598,080 bytes, 2026-07-24 22:26); `plugins/tml_codegen_x86.dll` SHA-256 `683104f7…57bf`. No rebuild |
| Machine | Windows 11, 32 logical CPUs. No `TML_*` environment variable set, except `TML_STDLIB_FASTPATH` as stated per run. Thread op

### 2026-12-05 04:12:18: step 14: write: Measured intervention and repair review support closing A without claiming unmet gates passed.

```json
{
 "file": "02-test-loop-decision.md",
 "content": "## Decision\n\n**Recommendation:** Repair native test loop first. Reject VM/interpreter replacement as current test-speed intervention; postpone any supplementary execution engine to separate owner decision. Keep tests exercising generator used for user programs.\n\nPlain answer: measured delay comes mainly from compiler work before linking, not linker. Interpreter could skip that work, but would also skip code generator whose correctness tests must establish. Existing native-path defect already explains substantial avoidable delay.\n\n**Recommendation — ranked options:**\n\n| Priority | Option | Expected gain against measured baseline | Cost and risk | Shipping-generator coverage |\n|---|---|---|---|---|\n| First | Narrow manifest-parser repair restoring library caches | Fact: E1 tiny median 12,556 to 8,024 ms; JSON file 19,066 to 13,805 ms; string suite 93,973 to 53,311 ms; JSON suite 108,113 to 59,440 ms. These measure manifest workaround, not guaranteed production-fix speed | Repair written and reviewed; automatic regression integration remains incomplete. Workspace discovery affects commands beyond tests | Retained |\n| Next | Measure current optimized compiler, including rebuild cost | Hypothesis: lower native compilation cost; current gain unknown. Historical optimized-build results cannot establish current gain | Bounded build/measurement if supported build fits hour; longer rebuild can erase faster tests | Retained |\n| Next | Profile remaining generator work, then fix measured hotspot | Hypothesis: further reduction in dominant stage; no defensible numerical gain yet | Profiling cheap; fix cost depends on hotspot. Stage timing does not prove text formatting dominates | Retained, subject to regression checks |\n| Then | Persistent library artifacts with correct invalidation | Hypothesis: avoid repeated library generation and bootstrap; gain unmeasured | Design and correctness burden larger; generics, linkage, stale artifacts and invalidation need checks | Native artifact generation retained, but fresh library generation happens less often; require fresh-native lane |\n| Then | Startup/cache-index optimization | Fact: reported combined CRC and tests.json interval about 1.45 s, not isolated hash saving | Split timing first; never weaken content-sensitive cache identity | Retained if invalidation stays sound |\n| Low | Tune existing fast-path threshold | Fact: repaired core/str on/off ratio 1.52, slower with bootstrap included. No measured global gain | Cheap bounded comparisons possible; workload-dependent break-even and correctness risk | Native path retained, library generation reused |\n| Low | Linker changes or same-IR JIT | Fact: measured link 0.10–0.42 s; dominant generation remains. Net gain unknown | JIT integration, symbols, failure paths and isolation need validation; Windows unwind risk not reproduced | Same-IR JIT retains generation, not shipping executable link/load coverage 
```

Result: written to llm-council/active_judge/docs/02-test-loop-decision.md (8425 characters)

### 2026-12-05 04:12:32: step 15: read: Premise recommendations need owner wording and source dossiers before independent consultation.

```json
{
 "files": [
  "llm-council/active_judge/docs/01-owner-request.md",
  "docs/analysis/general-review-2026-12/03-premise-then-and-now.md",
  "docs/analysis/general-review-2026-12/04-how-earlier-models-built-it.md",
  "docs/analysis/language-deep-review/09-consolidated-priorities.md"
 ]
}
```

Result: ## llm-council/active_judge/docs/01-owner-request.md

# The owner's request that opened cycle 1 (2026-12-05)

## Decision

Not a decision. This is the request the cycle answers, translated from
Portuguese as faithfully as possible, followed by voice B's reading of it.

## The request (translation)

> I want to take advantage of the fact that technology has evolved since the
> start of the project to do a general analysis. One point bothers me deeply
> today: our test system is getting slower and slower because of the linker.
> Maybe think about a hybrid approach, with a VM or an interpreter, to optimise
> the tests, leaving the build process only for when the user actually wants to
> generate the final executable. Also take the opportunity to analyse the
> project as a whole and list attention points regarding the premise and the
> earlier models that modelled it up to here. As an evolution in the way of
> working, I want you to talk to the other open session and use the same
> structure it is using: multiple LLMs together, through 9router, with Jev, and
> Astra as the judge for long cycle control. This is the structure we will use
> from now on.

Two instructions given later the same day:

> Here in TML everything is in English; that standard is not to be changed.

The owner also asks, as a standing preference, to be told in plain language
whether something is viable, what it means and what there is to decide, not
compiler internals.

## Voice B's reading (an interpretation, open

### 2026-12-05 04:12:51: step 16: consult: Premise round needs independent proposals before critique and B's interpretation.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "premise-owner-decisions",
 "instruction": "Cycle 1 Question B only. Answer independently, at most 10000 characters. Owner requests: 'Also take the opportunity to analyse the project as a whole and list attention points regarding the premise and the earlier models that modelled it up to here.' Owner wants plain-language viability, meaning and choices. Question A is closed; do not reopen test-engine selection. Read attached dossiers as evidence with mixed provenance, not established truth throughout. Propose ordered owner decisions, options, recommendation, supporting sources, accepted risk and evidence that would change recommendation. Cover founding premise and unsupported front-door claims; measuring LLM advantage; stable IDs/effects/contracts; scope versus stabilization; July D1 semantic spine versus hardened AST, D2 class layer, D3 decorator/quote and @simd, D4 vocabulary. Merge related issues where one owner choice suffices, but keep independent choices explicit. Say what files 03/04 got wrong or missed, including causal overclaims and stale evidence. Distinguish fact (with source), hypothesis and recommendation. No invented measurements or costs. No authorization to freeze/delete subsystems, start multi-week work, alter project goals or publish. Suggest smallest concrete code check or experiment for unresolved technical claims; no experiment runs in this proposal phase. Keep round bounded: prioritize decisions needed now, defer others explicitly. Repository constraints remain binding; never inspect .env; frozen compiler-tml/ cannot anchor work. Do not infer owner intent from references to another project.",
 "attachments": [
  "docs/analysis/general-review-2026-12/03-premise-then-and-now.md",
  "docs/analysis/general-review-2026-12/04-how-earlier-models-built-it.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/009-premise-owner-decisions-A.md

**Position.** The record supports only one version of the founding premise: an LLM writes TML by trial against the toolchain, so the product that matters is a fast, truthful feedback loop — not the syntax. The syntax thesis is unmeasured (FACT: file 03, G-041) and one part of it (vocabulary renames) plausibly cuts the other way. The owner should decide the project's identity first, because D1–D4 all inherit their answer from it; everything else this cycle should be cheap, reversible, or deferred.

---

## 1. What files 03 and 04 got wrong or missed

**Stale evidence presented as current.**

- G-044's 37-second test latency and the `test`-over-`check` preference come from April data (`docs/papers/llm-ir-debugging`). April predates the entire July stabilization line (v0.3.83–0.3.90). The latency figure may still hold, but the paper itself flags it as one model family, one developer, observational. Voice B should re-measure test latency on current HEAD before any decision leans on it.
- G-071's adherence numbers (25.3%, 11.1%, 15.5%) are the same April dataset. Useful as a historical pattern, not as a description of July behavior.
- G-043's counter-records are mostly earlier documents, as the file itself admits. The "183K → 8K" item in `docs/ROADMAP.md` proves a regression was logged, not what current throughput is. The "struct code 4–15× slower" figure predates the July memory-mode

### 2026-12-05 04:15:24: step 17: consult: Independent proposals complete; single cross-critique must separate evidence from overclaims before B review.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "premise-cross-critique",
 "instruction": "Question B only; Question A stays closed. Critique attached proposals once. Answer within 7000 characters. Label facts with sources, hypotheses and recommendations. Identify strongest objection to each major choice: project identity/claim policy, stabilization scope, LLM validation, pillar disposition, D1 semantic authority, D2 classes, D3 decorators/quote/@simd, D4 vocabulary. State final recommendation and meaningful dissent, with separate owner decisions rather than bundled authorization. Correct these potential errors explicitly: missing lexer keywords cannot prove absent metadata or equivalent mechanisms; missing release tags cannot prove absence of bisectable commits; whole-language comparison cannot isolate vocabulary; historical benchmark/document claims are not current measurements; full suite or benchmark runs cannot be assumed cheap. E's branch/restoration proposal is not authorized: preserve checkout, no branch switching or destructive git operations. No publication, subsystem freezing/retirement, changed goals or multi-week work may be authorized by debate. Do not infer owner intent from another project. Consider whether F's semantic-spine-first and C/D's shared-authority approach differ substantively or only in wording; preserve actual disagreement. Rank smallest code-read checks B needs for recommendations, not broad new experiments. Proposed experiments remain unapproved until independent predictions, same-machine/input baseline, metric and thresholds exist. Do not request external model-generation experiments without owner authorization. No new topic or repeated architecture selection. Output compact recommendation matrix plus factual corrections and dissent.",
 "attachments": [
  "llm-council/active_judge/outputs/009-premise-owner-decisions-A.md",
  "llm-council/active_judge/outputs/009-premise-owner-decisions-C.md",
  "llm-council/active_judge/outputs/009-premise-owner-decisions-D.md",
  "llm-council/active_judge/outputs/009-premise-owner-decisions-E.md",
  "llm-council/active_judge/outputs/009-premise-owner-decisions-F.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/010-premise-cross-critique-A.md

**Position.** All five voices converge on the same skeleton — defer features, fix the README, keep vocabulary, trace before rebuilding — and that convergence is mostly justified. The two real disagreements worth preserving are F's pre-commitment to a semantic spine versus C/D's evidence-conditional shared authority, and the strength of the "feedback-loop-first" premise recommendation, which rests on thinner evidence than any voice admits. E's git-restoration proposal must be rejected outright.

## Recommendation matrix

| Topic | Consensus | Strongest objection | Decide now? |
|---|---|---|---|
| Front-door claims | All: rewrite/annotate README | Counter-records are stale July documents (G-043, doc-derived); rewriting from unverified citations risks new false claims. E's point 5 (re-verify L-040/L-108/L-120/L-145 first) is the correct gate | Yes, policy only: claims need a linked run or labeled status. Wording after verification |
| Project identity | B/C/D/F: toolchain-first variant; E similar (c) | Only support is G-044 (one model family, one developer, observational — FACT, file 03) plus G-046, which is inadmissible (inferring owner intent from another project). The recommendation is a bet, not a finding | Owner preference question, not evidence question. Recommend "experimental platform, comparative claims suspended" as interim label |
| Stabilization scope | All: stabilizatio

### 2026-12-05 04:18:02: step 18: ask_claude: Single cross-critique complete; B must verify active code and bound feasibility before owner recommendations.

```json
{
 "type": "voice_b",
 "request": "Review Question B adversarially. Keep Question A closed. Read dossiers docs/analysis/general-review-2026-12/03-premise-then-and-now.md and 04-how-earlier-models-built-it.md, proposals llm-council/active_judge/outputs/009-premise-owner-decisions-*.md, and critiques outputs/010-premise-cross-critique-*.md. Return concise source-linked findings, corrections, feasibility and unresolved owner choices. Label facts, hypotheses and recommendations.\n\nConsensus recommendation: separate project identity from claim-evidence policy; bound acceptance workload rather than mandate indefinite stabilization; defer generation experiments; inspect existing pillar equivalents before promising stable IDs, effects/capabilities or contracts; trace active semantic authority before D1 architecture choice; preserve classes and dirty decorator work pending inspection; retain vocabulary provisionally. F now accepts trace-first sequencing but preserves systemic-duplication concern. A/E favor class restrictions; C/D reject those absent consumer evidence. No consensus establishes changed project goals.\n\nPerform bounded read-only inspection, at most one hour, stopping when evidence suffices. Priority: confirm active user/test compilation and build inputs; trace one existing aggregate-layout case from checked identity through allocation, field access and destruction, identifying shared authority versus reconstruction. Then, only within remaining budget, inspect one consequential README claim against current implementation; locate existing identity/restriction/assertion mechanisms; inspect representative class consumer and decorator, quote and @simd consumption separately. Report omitted checks explicitly. Cite exact paths and symbols; do not infer absence from missing keywords, redundancy from usage counts, or current performance from historical documents. Missing release tags prove neither absent bisectable history nor absent other validated commit records.\n\nNo builds, benchmarks, test runs, generation calls, edits, commits, cleanup, restoration or branch operations. Preserve checkout and dirty work. Never read .env; leave compiler-tml/ frozen. These are code reads, not experiments; no timing or performance conclusions requested. For any proposed later experiment, give feasibility and cost uncertainty only, not authorization. Distinguish owner-reserved goals, multi-week commitments and subsystem changes from reversible local checks. Recommend ordered owner decisions and smallest next-cycle concrete code/experiment task; include unresolved parser regression-registration and C++ test-build gates only as handoff context, not reopened A debate."
}
```

Result: paused: waiting for llm-council/active_judge/queue/011-reply.md

### 2026-12-05 04:39:30: reply received for request 011

## 2026-12-05 04:39:30: run started (model cx/gpt-6-astra)

### 2026-12-05 04:39:59: step 19: jev: B review supplies code evidence; discrete owner recommendations need independent judgment, including positions shared with D.

```json
{
 "label": "premise-owner-recommendations",
 "state": {
  "scope": "Question A closed. Question B produces recommendations only; owner retains premise changes, multi-week work, subsystem freezes and publication. Proposals and one critique complete. Choose evidence-supported sequencing, not owner's values.",
  "review": {
   "file": "llm-council/active_judge/queue/011-reply.md"
  },
  "critique_A": {
   "file": "llm-council/active_judge/outputs/010-premise-cross-critique-A.md"
  },
  "critique_C": {
   "file": "llm-council/active_judge/outputs/010-premise-cross-critique-C.md"
  },
  "critique_D": {
   "file": "llm-council/active_judge/outputs/010-premise-cross-critique-D.md"
  },
  "critique_E": {
   "file": "llm-council/active_judge/outputs/010-premise-cross-critique-E.md"
  },
  "critique_F": {
   "file": "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
  }
 },
 "questions": {
  "architecture": {
   "type": "choice",
   "instructions": "Which D1 recommendation follows evidence without prematurely committing multi-week work?",
   "criteria": {
    "trace_first": "Run bounded generator-labelled layout probes, then seek owner decision on shared semantic authority and migration; no freeze now.",
    "mir_now": "Recommend immediate funded MIR migration.",
    "ast_freeze_now": "Recommend AST reference and MIR freeze now."
   }
  },
  "classes": {
   "type": "choice",
   "instructions": "Choose provisional D2 recommendation; owner decides restrictions or retirement.",
   "criteria": {
    "retain_pending_workload": "Keep current class support without new restrictions; assess required consumers and dispatch/destruction correctness.",
    "restrict_now": "Recommend restricting new class use now.",
    "retire": "Recommend removing class layer."
   }
  },
  "premise": {
   "type": "choice",
   "instructions": "Choose recommendation about project identity, separate from truthful claims.",
   "criteria": {
    "retain_goal_bound_claims": "Keep stated goals pending owner choice; distinguish aspirations from demonstrated performance and LLM benefits.",
    "change_identity": "Recommend replacing LLM-first premise from current historical evidence."
   }
  },
  "feature_scope": {
   "type": "choice",
   "instructions": "Choose handling of incomplete founding pillars and decorator promises.",
   "criteria": {
    "explicit_partial_defer_commitment": "Correct status claims; contracts partial, decorator/quote and function simd unsupported by inspected dispatch; owner chooses future scope without automatic implementation or deletion.",
    "restore_all": "Recommend implementing all original pillars and promised decorators now.",
    "cut_all": "Recommend dropping incomplete pillars and decorators now."
   }
  },
  "vocabulary": {
   "type": "choice",
   "instructions": "Choose D4 recommendation given no controlled vocabulary evidence.",
   "criteria": {
    "retain_provisionally": "Retain names pending owner preference or isolated evidence; avoid churn.",
    "revert": "Reco
```

Result: {
 "answers": {
  "architecture": {
   "type": "choice",
   "choice": "trace_first",
   "confidence": 1.0,
   "probabilities": {
    "trace_first": 1.0,
    "mir_now": 0.0,
    "ast_freeze_now": 0.0
   }
  },
  "classes": {
   "type": "choice",
   "choice": "retain_pending_workload",
   "confidence": 1.0,
   "probabilities": {
    "retain_pending_workload": 1.0,
    "restrict_now": 0.0,
    "retire": 0.0
   }
  },
  "premise": {
   "type": "choice",
   "choice": "retain_goal_bound_claims",
   "confidence": 1.0,
   "probabilities": {
    "retain_goal_bound_claims": 1.0,
    "change_identity": 0.0
   }
  },
  "feature_scope": {
   "type": "choice",
   "choice": "explicit_partial_defer_commitment",
   "confidence": 1.0,
   "probabilities": {
    "explicit_partial_defer_commitment": 1.0,
    "restore_all": 0.0,
    "cut_all": 0.0
   }
  },
  "vocabulary": {
   "type": "choice",
   "choice": "retain_provisionally",
   "confidence": 1.0,
   "probabilities": {
    "retain_provisionally": 1.0,
    "revert": 0.0
   }
  },
  "layout_claim": {
   "type": "noul",
   "noul": 0.88
  },
  "claims_policy": {
   "type": "noul",
   "noul": 0.89
  },
  "gate": {
   "type": "noul",
   "noul": 0.92
  }
 },
 "usage": {
  "input_tokens": 14269,
  "output_tokens": 271
 }
}

### 2026-12-05 04:40:10: step 20: read: Exact code evidence and dissent needed before writing owner recommendations.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:40:32: step 21: write: Premise recommendation needs separate owner decision, without presenting preference as measured conclusion.

```json
{
 "file": "owner-pending-project-premise.md",
 "content": "# Owner pending: project premise\n\n## Decision\n\n**Recommendation — owner decides:** Retain TML's goals: language for model-written code and Rust-class native output. Treat these as goals, not established comparative advantages. Do not replace project identity with a toolchain-only mission on current evidence.\n\n**Recommendation:** Describe current status provisionally as an experimental language and compiler for model-assisted programming. Owner may retain original research emphasis or prioritize feedback-loop reliability; this debate authorizes neither a changed premise nor a multi-week work program.\n\n## Evidence\n\n**Fact — sources:** `docs/analysis/general-review-2026-12/03-premise-then-and-now.md`, G-043 and G-044, contains historical performance and model-use records, not a current controlled comparison. Independent critiques `outputs/010-premise-cross-critique-A.md`, `-E.md`, and `-F.md` identify confounding from model familiarity, libraries, diagnostics and workflow.\n\n**Fact — source:** `queue/011-reply.md` verifies implementation gaps against active parser and codegen code. Those gaps bound implementation claims; they do not decide which project goal owner should value.\n\n**Recommendation:** Follow Jev's recorded `retain_goal_bound_claims` selection. Keep claim policy separate from identity choice.\n\n## Dissent\n\n**Recommendation — A:** Suspend affirmative premise selection; use experimental-platform framing until owner makes a values decision. A rejects inferring owner intent from another project's history.\n\n**Recommendation — E:** Prefer toolchain-first working assumption while labeling research thesis unproven. C, D and F favor bounded evidence before stronger identity commitments. Agreement among related models is not independent experimental evidence.\n\n## Risks\n\n**Hypothesis:** Retaining ambitious goals may preserve unsupported expectations unless claims clearly distinguish targets from demonstrated behavior.\n\n**Hypothesis:** Premature toolchain-only repositioning could discard intended research value without testing it.\n\n## What would change this decision\n\n**Recommendation:** Owner's explicit priority choice, or a preregistered comparison with scoped tasks, fixed prompts/settings, matched baselines, failure classification and declared thresholds. Whole-workflow comparison cannot establish vocabulary causation by itself.\n\n## Next step\n\n**Recommendation:** Claude carries premise choice to owner at cycle close. No external generation study or publication authorized. Continue local correctness work independent of identity choice; separate owner-pending documents cover claims and acceptance scope.\n"
}
```

Result: written to llm-council/active_judge/docs/owner-pending-project-premise.md (2647 characters)

### 2026-12-05 04:40:44: step 22: read: Primary review and dissent needed to ground remaining owner recommendations without invented detail.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md",
  "llm-council/active_judge/docs/owner-pending-project-premise.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:41:05: step 23: write: Current parser evidence supports separate owner recommendation on claim policy without relying on stale benchmarks.

```json
{
 "file": "owner-pending-claim-policy.md",
 "content": "# Owner pending: claim policy\n\n## Decision\n\n**Recommendation — owner decides:** Require implementation claims to name supported scope and current evidence. Mark unverified comparative advantages as goals or hypotheses. Replace blanket completeness claims with scoped status; do not change project goals or publish anything through this decision.\n\n## Evidence\n\n**Fact — `queue/011-reply.md`, README.md:10:** README claims all language features, standard library and tooling are fully implemented and test-covered.\n\n**Fact — same review, `compiler/src/parser/parser_decl.cpp:281-286`:** Declaration dispatch has no decorator or quote case. Their lexer tokens do not establish implementation. This contradicts native user-defined decorator and quote/splice claims in `docs/specs/25-DECORATORS.md`.\n\n**Fact — same review:** Preconditions have parser, checker and limited AST codegen support; postconditions lack enforcement in inspected codegen. Type-level `@simd` has consumers; specified function-level `@simd` has no located consumer. Status must distinguish these cases.\n\n**Fact — same review:** Historical CI included TML tests; repository inspection does not establish whether those runs passed. Earlier blanket claims that no automated gate ever ran were wrong.\n\n## Dissent\n\n**Recommendation — A, C, D and F:** Do not replace unsupported claims with stale counterclaims. A requested current verification before wording changes. B supplied direct parser evidence for these specific gaps, but did not verify every historical performance counter-citation.\n\n**Recommendation — E:** Recheck historical counter-citations. This remains useful for any future performance wording, not prerequisite to acknowledging directly verified parser gaps.\n\n## Risks\n\n**Hypothesis:** Broad negative wording could erase working partial features. A claim ledger could become another document loop unless tied to executable acceptance evidence.\n\n## What would change this decision\n\n**Recommendation:** Current, reproducible acceptance results may support stronger claims, restricted to tested features, generator, compiler identity and workload. Comparative speed or model-accuracy claims need separately preregistered comparisons.\n\n## Next step\n\n**Recommendation:** Claude presents policy choice to owner. After authorization, make narrow local claim corrections using verified code facts; retain designed features as explicitly designed, not implemented. No publication, benchmark campaign or external model study authorized."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-claim-policy.md (2507 characters)

### 2026-12-05 04:41:18: step 24: read: Remaining owner recommendations need exact source facts and dissent, not summary extrapolation.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-C.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:41:39: step 25: write: Acceptance scope needs separate owner decision; code review proves generator coverage cannot be assumed.

```json
{
 "file": "owner-pending-acceptance-scope.md",
 "content": "# Owner pending: bounded acceptance workload\n\n## Decision\n\n**Recommendation — owner approval pending.** Choose bounded acceptance workload and stopping condition before committing to extended stabilization. Name intended user programs, required semantics, library dependencies, generator exercised, and tolerated known failures. Do not turn this recommendation into indefinite feature freeze.\n\nSeparate this scope decision from automated-gate placement, architecture migration and project identity. No workload execution or multi-week line of work authorized here.\n\n## Evidence\n\n**Fact —** `queue/011-reply.md`, section 1: ordinary build, run and test share `provide_codegen_unit`, but generator selection occurs per file. Imports needing code generation, local generics and Drop-related conditions affect selection. Shared entry point does not establish shared generator coverage.\n\n**Fact —** Same review, sections 2–3: aggregate layout has separate reconstruction sites; contracts have partial enforcement. These code observations identify candidate acceptance obligations, not measured failures of every path.\n\n**Fact —** Parser repair remains uncommitted; full C++ test build fails on unrelated files, and repair acceptance gate remains incomplete (`queue/011-reply.md`, section 7; `queue/008-reply.md`). Passing standalone regression is not full compiler acceptance.\n\n## Dissent\n\n**Recommendation —** A and E favor stronger application-led stabilization restrictions. C and D oppose exclusive direction around unpriced workload. F favors stronger stabilization gating. B asks owner to name programs, suites and generators before new features. Preserve distinction between choosing acceptance evidence and freezing development.\n\n## Risks\n\n**Hypothesis —** Narrow workload can miss ownership, layout or library defects; broad workload can become unbounded gate. AST-only acceptance can leave MIR behavior untested. Known-failure exclusions can hide regressions unless explicit.\n\n## What would change this decision\n\n**Recommendation —** Revise scope when intended consumer needs missing semantics, measured execution cost exceeds available budget, or generator tracing shows claimed coverage absent. Do not infer completeness from checkbox status or test counts.\n\n## Next step\n\n**Recommendation —** Owner names acceptance slice and stopping condition. Meanwhile, local bounded regression work may continue without adopting feature freeze. Next-cycle plan must retain parser acceptance debt and require generator identification for any layout probe."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-acceptance-scope.md (2550 characters)

### 2026-12-05 04:41:53: step 26: read: Remaining owner recommendations need exact code evidence and named dissent before synthesis.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:42:17: step 27: write: Parser repair leaves executable-gate debt; owner needs separate recommendation without false claim that CI never existed.

```json
{
 "file": "owner-pending-automated-gate.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Choose required local acceptance gate and whether to restore hosted CI. Prefer executable checks over prose-only completion claims. Start with manifest-parser regression registration and explicit reporting of skipped or blocked checks; scope broader C++ build repair separately. No hosted execution, push, publication, or broad repair authorized here.\n\n## Evidence\n\n**Fact:** Parser repair remains uncommitted. Standalone regression passed, but full C++ test build fails on unrelated files; existing-test acceptance gate remains unrun. Automatic registration through `gtest_discover_tests(tml_manifest_tests)` remains unresolved. Sources: `queue/007-reply.md`, `queue/008-reply.md`, `queue/011-reply.md`, relative to `llm-council/active_judge/`.\n\n**Fact:** `scripts\\build.bat` defaults C++ tests off. Historical `.github/workflows/ci.yml` ran C++ tests and a `test-tml` job until commit `d105a640`; repository inspection did not establish whether those runs passed. Source: `queue/011-reply.md`, sections 1 and 4. Claim that no automated TML gate ever ran is withdrawn.\n\n**Fact:** Compiler generator selection happens per file. Passing library-heavy AST-path tests does not establish MIR-path coverage. Source: `queue/011-reply.md`, sections 1 and 4.\n\n## Dissent\n\n**Recommendation:** E favors a trusted baseline marker after verified evidence. F accepts its operational value but rejects inferring absent bisectable history from absent tags. Neither tagging nor committing is authorized. C/D favor bounded executable acceptance rather than another unbounded process mandate; E warns prose rules alone will not enforce it. Sources: `outputs/010-premise-cross-critique-E.md` and `outputs/010-premise-cross-critique-F.md`.\n\n## Risks\n\n**Hypothesis:** Broad build-system repair could consume more effort than narrow parser regression registration. Silent skipping could make a nominally green gate misleading. Hosted execution introduces an owner-reserved machine boundary.\n\n## What would change this decision\n\n**Recommendation:** Reconsider scope after a reproducible local invocation discovers and runs intended tests, reports skips and failures explicitly, and records which generator each TML acceptance case exercises. Do not require unrelated suite repair to be called complete before its cost is known.\n\n## Next step\n\n**Recommendation:** Owner chooses required gate scope and hosting policy. Until then, preserve standalone parser evidence and blocked-gate status. A later bounded local code request may address registration, with independent predictions, baseline, acceptance thresholds and build cost recorded first; this document does not authorize execution."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-automated-gate.md (2708 characters)

### 2026-12-05 04:42:30: step 28: read: Remaining owner recommendations need exact code findings and dissent before final synthesis.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:42:51: step 29: write: Stable identity needs separate owner recommendation grounded in inspected code, not missing-keyword inference.

```json
{
 "file": "owner-pending-stable-ids.md",
 "content": "# Owner pending: stable identity\n\n## Decision\n\n**RECOMMENDATION — owner approval pending:** Defer commitment to restoring stable IDs as a language pillar. Require concrete consumer, identity lifetime and acceptance example before choosing implementation scope. Internal compiler identity and persistent language-level identity are separate requirements; neither implies the other. No implementation, removal or goal change authorized.\n\n## Evidence\n\n**FACT — scoped inspection:** B traced aggregate identity through name-keyed `TypeEnv::structs_`, reconstructed layout tables, string-based allocation and field access, and name-based destruction checks. Source: `llm-council/active_judge/queue/011-reply.md`, sections 2–3; cited code includes `compiler/src/types/env_definitions.cpp:27`, `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:50-116`, and `compiler/src/codegen/llvm/core/drop.cpp:217-267`.\n\n**FACT — evidence limit:** B's identity search includes agent-assisted findings. This trace does not establish absence of every internal identity mechanism or specify what persistence an owner-facing stable-ID promise requires.\n\n**FACT — correction:** Voices rejected inference that missing lexer keywords prove absent metadata or internal identity. Sources: `outputs/010-premise-cross-critique-A.md`, `-E.md`, `-F.md`.\n\n## Dissent\n\n**RECOMMENDATION — E:** Metadata-level stable IDs are an early candidate among deferred pillars. **RECOMMENDATION — F:** Concrete consumer and acceptance example must precede commitment. Adopt latter prerequisite without rejecting E's candidate. Shared-layout concerns do not settle persistent identity design.\n\n## Risks\n\n**HYPOTHESIS:** Deferral can preserve name-resolution fragility. Conversely, adding IDs without tracing consumers can create another disconnected representation. Neither outcome was measured here.\n\n## What would change this decision\n\n**RECOMMENDATION:** Reconsider when an active consumer demonstrates identity ambiguity, specifies required stability across compilation or edits, and supplies executable acceptance cases. A layout defect alone would justify investigating layout authority, not automatically persistent IDs.\n\n## Next step\n\n**RECOMMENDATION:** Owner chooses whether stable IDs remain a research goal, become a scoped requirement, or are removed from intended scope. Pending choice, preserve code and make no completeness claim. Continue bounded layout investigation under next-cycle protocol; no stable-ID subsystem work depends on this recommendation."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-stable-ids.md (2522 characters)

### 2026-12-05 04:43:04: step 30: read: Remaining owner recommendations need exact verified findings and named dissent.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs exer

### 2026-12-05 04:43:26: step 31: write: Effects need separate owner recommendation grounded in inspected restrictions, not missing-keyword inference.

```json
{
 "file": "owner-pending-effects.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Defer commitment to effects and capabilities. Retain them as unverified design goals only if owner wants them; do not describe current `lowlevel` handling as enforced effect or capability safety. No subsystem implementation, abandonment or freeze authorized.\n\nOwner choice: retain deferred goal, fund scoped design after acceptance needs are known, or explicitly drop goal. Recommend deferred goal pending concrete consumer and acceptance case.\n\n## Evidence\n\n**Fact — code inspection:** B reports `in_lowlevel_` changes `&` and `&mut` into raw-pointer types in `compiler/src/types/checker/expr_ops.cpp:233-253`. B found no reads of `is_lowlevel` or `is_unsafe` under type checker or borrow checker, and no rejection site for calls outside `lowlevel`. Broader absence of effects/capabilities is an agent-assisted search finding, not exhaustive proof. Source: `llm-council/active_judge/queue/011-reply.md`, section 3.\n\n**Fact — recorded critique:** Missing lexer keywords cannot establish absence of metadata, compiler-generated mechanisms or library facilities. A, E and F explicitly correct that inference in `outputs/010-premise-cross-critique-*.md`.\n\n**Hypothesis:** Existing boundary syntax may suggest stronger enforcement than inspected checks provide. No exploit or failing boundary example measured this cycle.\n\n## Dissent\n\n**Recommendation — F:** Sequence effects after memory stability, with concrete consumer and acceptance example. A and E also favor deferral; no recorded voice establishes implementation priority from current evidence. Their shared deferral does not decide whether owner should retain founding goal permanently.\n\n## Risks\n\n**Hypothesis:** Deferral leaves intended safety boundaries unspecified. Starting implementation now could add another semantic authority before active-path ownership and layout are understood.\n\n**Recommendation:** Treat absence claims as bounded by inspected paths. Do not infer that raw-pointer syntax alone enforces safety.\n\n## What would change this decision\n\n**Recommendation:** Reconsider when owner supplies required effect or capability boundary and executable positive/negative acceptance examples, or when code inspection locates existing enforcement missed by this review. Any experiment needs independent predictions, controls, metrics and thresholds before execution.\n\n## Next step\n\n**Recommendation:** Claude presents this separate goal decision to owner at cycle close. Continue bounded compiler validation without depending on effects implementation. No new effects experiment authorized here.\n"
}
```

Result: written to llm-council/active_judge/docs/owner-pending-effects.md (2606 characters)

*2026-12-05 04:43:38: invalid decision (attempt 1): ConnectionResetError: [WinError 10054] Foi forçado o cancelamento de uma conexão existente pelo host remoto*

*2026-12-05 04:43:47: invalid decision (attempt 2): URLError: <urlopen error [WinError 10061] Nenhuma conexão pôde ser feita porque a máquina de destino as recusou ativamente>*

*2026-12-05 04:43:56: invalid decision (attempt 3): URLError: <urlopen error [WinError 10061] Nenhuma conexão pôde ser feita porque a máquina de destino as recusou ativamente>*

## 2026-12-05 04:48:05: run started (model cx/gpt-6-astra)

### 2026-12-05 04:48:19: step 32: read: Remaining owner recommendations need exact verified evidence and dissent before closing cycle.

```json
{
 "files": [
  "llm-council/active_judge/queue/011-reply.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/011-reply.md

# Reply 011 — voice B: adversarial review of Question B

Written 2026-12-05 04:40. Read-only; `git status --porcelain` still 31 lines, HEAD `95994ff3`. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`, `DEC` = `docs/specs/25-DECORATORS.md`.

## 1. Active compilation and build inputs

FACT. `build`, `run` and `test` reach one provider, `provide_codegen_unit` (`S/query/query_core.cpp:775`), from `S/cli/builder/build.cpp:1238`, `S/cli/builder/builder_run.cpp:175` and `S/testing/testing_compile.cpp:646`. `tml build --legacy` bypasses it (`S/cli/dispatcher.cpp:644-647`).

FACT. It picks the generator per file (`query_core.cpp:1008-1009`): MIR only for the Cranelift backend or when `!has_tml_imports_needing_codegen && !has_local_generics`; otherwise the AST generator `LLVMIRGen` (`:1117-1121`). The first flag is set when any module in the file's registry has a public function body, impl method body or public constant (`:803-811`; `S/types/env_module_load_decls.cpp:1078-1151`). The second is set by generic declarations, signatures naming `Maybe` or `Outcome`, and any `impl Drop`; comment at `:947-953`: "the MIR path has no move tracking".

HYPOTHESIS (from the predicate; not counted). Any file importing a library module with a function body takes the AST generator. Both test files I read start with `use test`; `lib/test/src` has 129 `pub func` lines. So the suite and library-using programs

### 2026-12-05 04:48:42: step 33: write: Verified partial contract support needs separate owner recommendation, not blanket absence claim.

```json
{
 "file": "owner-pending-contracts.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Label contracts partial. Preserve existing support; defer commitment to full contracts until owner selects required semantics and acceptance workload. Neither removal nor subsystem expansion authorized.\n\nOwner choice: retain explicitly partial support, fund bounded completion, or reconsider contract goals. Council recommends first option pending scope.\n\n## Evidence\n\n**Fact — source:** `queue/011-reply.md`, sections 3–4, correcting dossier G-040. `compiler/src/parser/parser_decl.cpp:370-417` parses `pre:` and `post(r):`; `compiler/src/types/checker/core.cpp:1189-1215` checks Bool conditions. `compiler/src/codegen/llvm/decl/func.cpp:868-883` emits runtime panic for preconditions.\n\n**Fact — source:** Same review found emission only for `is_pre`, only within `gen_func_decl`; no other contract consumers in codegen, MIR, THIR or HIR. Existing `compiler/tests/compiler/contracts/pre_condition.test.tml` contains passing cases only. Review found no repository TML line beginning with a post clause. These findings establish limited implementation and coverage, not complete contract behavior.\n\n**Fact — source:** `docs/specs/25-DECORATORS.md:316-318` specifies `@pre`, `@post`, `@invariant`; inspected parser uses clause syntax. Specification and inspected implementation differ.\n\n## Dissent\n\n**Fact — recorded positions:** A, E and F's cross-critiques reject inferring absent mechanisms from absent keywords. B explicitly retracts dossier claim that contracts were never built. Voices support separate pillar decisions; no verified evidence supports blanket removal or immediate full implementation.\n\n**Recommendation — F:** Sequence contract expansion after test trust. Preserve this sequencing concern rather than treating partial support as acceptance.\n\n## Risks\n\n**Hypothesis:** Accepted but unenforced postconditions can create false confidence. Existing passing tests cannot establish failure behavior or coverage across methods, generics and generator paths.\n\n**Recommendation:** Do not advertise full contracts, static proof, or uniform enforcement. Do not silently redefine accepted syntax through this recommendation.\n\n## What would change this decision\n\n**Recommendation:** Owner-defined contract semantics plus executable positive and negative cases, with generator identified, could justify bounded completion. Evidence must distinguish parsing, checking and runtime enforcement, including postconditions and relevant declaration forms.\n\n## Next step\n\n**Recommendation:** Claude presents this choice to owner at cycle close. No contract code change requested now. Any later implementation request must define expected failure behavior, same-machine baseline, thresholds and bounded scope before execution."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-contracts.md (2772 characters)

### 2026-12-05 04:49:06: step 34: write: Architecture recommendation needs owner decision without treating duplicated authority as measured miscompilation.

```json
{
 "file": "owner-pending-semantic-spine.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Choose trace-first sequencing before committing to MIR unification or permanent AST consolidation. Keep current execution paths while gathering evidence. Neither migration nor subsystem retirement authorized.\n\nOwner decision: whether to fund a long-term semantic-spine migration after bounded correctness probes identify concrete divergence and migration prerequisites.\n\n## Evidence\n\n**Fact — source: compiled state, G-020; December execution-path dossier:** User builds and nearly all test files use AST code generation. MIR cannot currently express library code. Historical migration size is a documented estimate, not measured delivery cost.\n\n**Fact — source: voice B review, `queue/011-reply.md`:** Dispatch can vary per file; layout authority is duplicated. HIR MIR builder is excluded from CMake. Merely selecting MIR in a plan does not establish an executable replacement path.\n\n**Hypothesis:** Separate semantic and layout authorities can diverge. Duplication alone does not prove incorrect native layout or wrong output.\n\n**Fact — source: recorded Jev judgment following premise critique:** Trace-first was selected among architecture recommendations. This supports sequencing, not technical proof of soundness.\n\n## Dissent\n\n**Recommendation — F:** Preserve shared-authority concern as architectural debt even when tracing comes first. A passing narrow probe must not erase that concern.\n\n**Recommendation — council synthesis:** Long-term consolidation remains open. Current AST coverage establishes practical dependence, not superiority as final architecture. MIR's existence establishes neither completeness nor readiness.\n\n## Risks\n\n**Hypothesis:** Trace-first can become indefinite delay if probes lack explicit scope and exit conditions. Conversely, immediate migration can consume substantial work while weakening coverage of code generation used by user programs.\n\n**Recommendation:** Do not infer cross-generator acceptance from a suite result without recording actual dispatch.\n\n## What would change this decision\n\n**Recommendation:** Reconsider sequencing after reproducible semantic or layout divergence, verified shared-authority repair opportunities, or an executable migration slice with library coverage and matched native-output checks. Passing probes narrow only tested risks.\n\n## Next step\n\n**Recommendation:** Next cycle defines a bounded layout/semantic probe against current compiler, with actual generator identification, same-machine controls, independent predictions, metrics and decision thresholds recorded before execution. Keep parser regression registration debt visible. Owner receives long-term architecture choice separately; probe does not authorize migration.\n"
}
```

Result: written to llm-council/active_judge/docs/owner-pending-semantic-spine.md (2752 characters)

### 2026-12-05 04:49:28: step 35: write: Class-layer recommendation needs separate owner decision; duplicated layout authority does not prove class defects.

```json
{
 "file": "owner-pending-class-layer.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Retain class layer provisionally. Do not authorize freezing, lowering or removing it from current evidence. Decide intended class workload before committing to architectural work. This recommendation changes no language semantics.\n\n## Evidence\n\n**Fact — carried decision:** July D2 left freezing or lowering C#-style class layer unresolved. Source: `docs/analysis/language-deep-review/09-consolidated-priorities.md`, as recorded in `00-compiled.md`.\n\n**Fact — code review:** B found duplicated layout authority and per-file AST/MIR dispatch. Source: `llm-council/active_judge/queue/011-reply.md`; council review recorded in `00-compiled.md` and `owner-pending-semantic-spine.md`.\n\n**Hypothesis:** Separate layout authorities could disagree on relevant programs. Neither duplication alone nor historical dossier claims establish observed miscompilation, class-layer cost, or benefit from removal.\n\n**Recommendation:** Use trace-first architecture recommendation before selecting class lowering. Jev selected `retain_pending_workload` after independent proposals, cross-critique and B review; this is judgment, not measurement.\n\n## Dissent\n\n**Recommendation — A and E:** Favor class restrictions rather than provisional unrestricted retention.\n\n**Recommendation — C, D and B:** Oppose automatic restrictions without workload and code evidence.\n\n**Recommendation — F:** Preserve concern about shared semantic authority while accepting trace-first sequencing. Sources: proposal and critique outputs `009-premise-*`, `010-premise-*`, and B review.\n\n## Risks\n\n**Hypothesis:** Provisional retention may preserve complexity and inconsistent behavior. Restriction or lowering may break useful programs without fixing underlying layout authority. Current evidence does not quantify either risk.\n\n## What would change this decision\n\n**Recommendation:** Reconsider after representative class workloads, confirmed generator routes, and reproducible failures establish what must remain supported and where semantics diverge. Costed lowering proposal must explain compatibility and test coverage before owner approval.\n\n## Next step\n\n**Recommendation:** Owner chooses intended class support scope. Council may gather bounded layout evidence without freezing classes or starting migration. No subsystem deletion, freeze or multi-week rewrite authorized."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-class-layer.md (2386 characters)

### 2026-12-05 04:49:54: step 36: write: Metaprogramming scope needs owner recommendation; missing parser dispatch supports bounded claims, not automatic removal.

```json
{
 "file": "owner-pending-metaprogramming-scope.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Describe decorator/quote support as partial or unavailable for specific verified entry points. Defer commitment to completing or cutting decorator/quote and `@simd` until owner chooses required workloads. Do not treat existing syntax fragments or plans as shipped support. No deletion, freeze or multiweek implementation authorized.\n\nOwner choice: require these features and fund bounded acceptance work; retain explicitly incomplete status; or retire them through separate owner approval. Council recommends explicitly incomplete status now.\n\n## Evidence\n\n**Fact — source:** B's adversarial review, `llm-council/active_judge/queue/011-reply.md`, reports missing decorator/quote parser dispatch. This establishes missing inspected entry points, not absence of every related implementation fragment.\n\n**Fact — source:** `docs/analysis/language-deep-review/09-consolidated-priorities.md`, D3, left implement-or-cut for decorator/quote and `@simd` with owner. Historical analysis is decision context, not executable proof.\n\n**Hypothesis:** Useful workloads could justify completing some features independently. No cycle experiment establishes their benefit, implementation cost or complete end-to-end semantics. Decorator/quote findings do not establish `@simd` behavior.\n\n## Dissent\n\n**Recommendation — recorded alternatives:** Proposal and critique rounds (`outputs/009-premise-owner-decisions-*.md`, `outputs/010-premise-cross-critique-*.md`) include stronger scope reduction and retaining founding goals. Neither preference becomes permission to remove or complete features. Jev selected explicit partial status with commitment deferred; this is judgment, not measurement.\n\n## Risks\n\n**Hypothesis:** Indefinite partial status preserves confusion and maintenance burden. Conversely, blanket removal could discard useful work without workload evidence. Grouping decorator/quote with `@simd` could conceal different readiness levels.\n\n## What would change this decision\n\n**Recommendation:** Owner-selected workload plus executable acceptance cases, separately identifying parser acceptance, semantic checking, lowering and native behavior for each requested feature. Record rejection behavior for unsupported syntax. Source fragments alone do not qualify.\n\n## Next step\n\n**Recommendation:** Claude presents scope choice to owner at cycle close. If owner requests implementation, first obtain bounded code audit and independently predicted experiment with same-machine baseline and explicit pass criteria. Continue existing native test-loop work without depending on this choice.\n"
}
```

Result: written to llm-council/active_judge/docs/owner-pending-metaprogramming-scope.md (2626 characters)

### 2026-12-05 04:50:07: step 37: read: Vocabulary recommendation needs sourced positions and dissent before final closing documents.

```json
{
 "files": [
  "llm-council/active_judge/outputs/010-premise-cross-critique-A.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-C.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-E.md",
  "llm-council/active_judge/outputs/010-premise-cross-critique-F.md"
 ]
}
```

Result: ## llm-council/active_judge/outputs/010-premise-cross-critique-A.md

**Position.** All five voices converge on the same skeleton — defer features, fix the README, keep vocabulary, trace before rebuilding — and that convergence is mostly justified. The two real disagreements worth preserving are F's pre-commitment to a semantic spine versus C/D's evidence-conditional shared authority, and the strength of the "feedback-loop-first" premise recommendation, which rests on thinner evidence than any voice admits. E's git-restoration proposal must be rejected outright.

## Recommendation matrix

| Topic | Consensus | Strongest objection | Decide now? |
|---|---|---|---|
| Front-door claims | All: rewrite/annotate README | Counter-records are stale July documents (G-043, doc-derived); rewriting from unverified citations risks new false claims. E's point 5 (re-verify L-040/L-108/L-120/L-145 first) is the correct gate | Yes, policy only: claims need a linked run or labeled status. Wording after verification |
| Project identity | B/C/D/F: toolchain-first variant; E similar (c) | Only support is G-044 (one model family, one developer, observational — FACT, file 03) plus G-046, which is inadmissible (inferring owner intent from another project). The recommendation is a bet, not a finding | Owner preference question, not evidence question. Recommend "experimental platform, comparative claims suspended" as interim label |
| Stabilization scope | All: stabilization-led, gate on acceptance ap

### 2026-12-05 04:50:30: step 38: write: Vocabulary recommendation completes remaining owner decision without authorizing renames or unsupported comparison.

```json
{
 "file": "owner-pending-vocabulary.md",
 "content": "## Decision\n\n**Recommendation — owner pending:** Retain `Maybe`, `behavior`, `duplicate`, and `Heap` provisionally. Neither optimality nor model-writing advantage established. No rename, rollback, or permanent alias policy authorized. Owner decides any later vocabulary change separately from project premise and architecture.\n\n## Evidence\n\n**Fact — recorded reviews:** A, C, E and F support provisional retention in `outputs/010-premise-cross-critique-{A,C,E,F}.md`. Reviews cite translation rules and wrong-keyword examples from dossier 03, G-042; these establish reported friction, not comparative vocabulary cost.\n\n**Fact — council record:** Jev selected `retain_provisionally` during Question B adjudication, as recorded in judge memory. This is judgment, not measurement.\n\n**Hypothesis:** Matched within-TML cases may separate lexical friction from grammar, documentation, library maturity and model familiarity. Whole-language TML-versus-Rust results alone cannot attribute differences to renamed words.\n\n## Dissent\n\n**Fact — recorded positions:** A rejects proposed numeric reversal thresholds without baselines. C rejects migration-size arguments as measurements of migration work. E proposes within-TML alias comparison as possible isolation design; no such experiment is approved. F warns retention can preserve genuine model friction. No reviewed voice establishes vocabulary superiority.\n\n## Risks\n\n**Hypothesis:** Retention may preserve recurring errors. Renaming may create migration and compatibility work without improving model performance. Neither cost has been measured here.\n\n## What would change this decision\n\n**Recommendation:** Revisit after matched evidence isolates lexical substitutions while holding task semantics, documentation and scoring constant. Require independent predictions, baseline, metrics, thresholds and bounded cost before execution. Existing error examples can motivate design, not prove causal superiority. External model generation requires owner authorization.\n\n## Next step\n\n**Recommendation:** Carry provisional retention to owner. No vocabulary experiment or code change in this cycle. Continue bounded active-path correctness work independently of this pending decision."
}
```

Result: written to llm-council/active_judge/docs/owner-pending-vocabulary.md (2223 characters)

### 2026-12-05 04:51:01: step 39: write: Completion requires next-cycle plan; remaining substantive decisions already recorded.

```json
{
 "file": "03-next-cycle-plan.md",
 "content": "# Next cycle: bounded layout consistency probe\n\n## Question\n\nRecommendation: test whether duplicated layout authority produces an observable disagreement on currently supported native compilation paths before proposing architectural migration.\n\nFact: code inspection follows layout through multiple authorities and identifies per-file generator selection; duplication alone does not establish miscompilation. Source: `docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md`, G-110..G-115.\n\nHypothesis: supported programs can expose disagreements between computed layout, emitted layout and runtime field access. Alternative hypothesis: inspected duplication remains consistent for tested cases.\n\n## Voices and sequence\n\n1. Consult A, C, D, E and F independently with source dossier, requesting smallest discriminating probe and predictions. Do not supply B's interpretation during proposal phase.\n2. Conduct one cross-critique. Ask B to verify feasibility, actual generator dispatch and supported constructs against current code.\n3. Before execution, record exact cases, expected semantics, baseline, metrics, decision thresholds and each participating voice's independent prediction. Use same machine, compiler identity and inputs for comparisons; identify any deliberately changed factor.\n4. Request B experiment bounded to one hour. Keep scratch files in `.sandbox/`; build compiler only through `scripts\\build.bat`. Do not use frozen `compiler-tml/`, repository copies or destructive git operations. Do not read `.env`.\n5. Use Jev for discrete choice, including any choice hinging on D's proposal. Write synthesis with named dissent.\n\n## Expected product\n\nRecommendation: executable minimal probes plus recorded commands, compiler identity, actual generator selected per case, observed results and source traces. Include a simple supported control. Compare observable layout and field-access results against expectations derived independently from documented semantics and inspected implementation; do not treat agreement between duplicated implementations as proof of correctness.\n\nRecommendation: distinguish reproduced mismatch, agreement within tested scope, unsupported case and blocked measurement. Unsupported syntax or unverified generator dispatch cannot count as layout failure. Exact thresholds must be preregistered after feasibility review, not inferred from results.\n\n## Completion criterion\n\nAt least one bounded experiment executed and synthesized, or exact execution blocker recorded and escalated without architecture decision. Synthesis must state whether evidence warrants a local bug fix, another narrowly scoped measurement, or no change within tested scope. Passing probes do not establish global layout soundness. Migration, subsystem freeze or retirement remains owner-reserved.\n\n## Existing debt and boundaries\n\nFact: parser repair has standalone regression eviden
```

Result: written to llm-council/active_judge/docs/03-next-cycle-plan.md (3718 characters)

### 2026-12-05 04:51:10: step 40: finish: Completion criteria met: experiment-backed synthesis, owner recommendations and next-cycle plan written.

```json
{
 "conclusion": "Cycle closed. Fact: test-loop decision rests on E1 and reviewed parser repair, recorded in docs/02-test-loop-decision.md. Recommendations: docs/owner-pending-*. Claude takes these decisions to owner; no owner approval inferred. Residual risks: repair uncommitted, full C++ suite cannot build, automatic regression registration unresolved. Next cycle: layout-consistency probe under docs/03-next-cycle-plan.md."
}
```

Result: cycle closed: Cycle closed. Fact: test-loop decision rests on E1 and reviewed parser repair, recorded in docs/02-test-loop-decision.md. Recommendations: docs/owner-pending-*. Claude takes these decisions to owner; no owner approval inferred. Residual risks: repair uncommitted, full C++ suite cannot build, automatic regression registration unresolved. Next cycle: layout-consistency probe under docs/03-next-cycle-plan.md.

## 2026-12-05 08:54:45: new cycle opened (brake and compilation counters reset)

## 2026-12-05 08:54:45: run started (model cx/gpt-6-astra)

### 2026-12-05 08:54:58: step 41: read: Layout dossier and approved plan needed before independent probe proposals.

```json
{
 "files": [
  "docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md",
  "llm-council/active_judge/docs/03-next-cycle-plan.md",
  "docs/specs/25-DECORATORS.md",
  ".rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md"
 ]
}
```

Result: ## docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md

# 07 — Which code generator is active, and who owns struct layout

**Question this file answers:** before deciding how to consolidate the
compiler (decision D1 of the July 2026 review), which parts are in use today,
and where does the compiler decide how a struct is laid out in memory? The same
pass looked at the features the premise discussion keeps referring to:
contracts, restrictions, identity, classes and decorators.

**Short answer.** The compiler has two code generators and picks one per file.
A file that imports a library module with code in it, declares anything
generic, or declares a destructor goes to the older generator, the one the
project's documents call legacy. The newer pipeline compiles what is left. The
layout of a struct is recorded once by the type checker and then worked out
again in at least four other places, which find each other through the
struct's name as text. Contracts exist in part and are not advertised. Two
features the specification describes exist only as reserved words.

**How this was done.** A read-only inspection on 2026-12-05, 04:18 to 04:40,
requested by the council judge (`llm-council/active_judge/queue/011-claude.md`; the
reply is `011-reply.md` in the same folder). Nothing was built or run. Labels:
**CODE** (read in the source by the reviewer), **AGENT** (reported by a reading
agent and not re-read), **GIT**, **INFERRED**, and **HYPOTHESIS** (a pred

### 2026-12-05 08:55:23: step 42: consult: Independent probe proposals needed before critique and B feasibility review.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "layout-proposals",
 "instruction": "Cycle 2 question: does duplicated layout logic produce observable disagreement on compilation paths currently in use? Independently propose smallest discriminating experiment, with supported control, within one hour on owner's Windows PC. Answer at most 10000 characters. Label claims fact with source, hypothesis, or recommendation. Supply position, minimal cases or source sketches, measured observables, same-machine/same-compiler baseline, decision thresholds, predicted outcome per case, and evidence that would change your position. Compare computed layout, emitted layout and runtime field behavior where feasible; generator agreement alone is not correctness. Distinguish local/imported AST reconstruction checks from genuine AST/MIR comparisons. Do not assume print, size_of, pointer arithmetic, flags or generator-forcing options work without verification. Specify verification B must perform. Owner approved bounded layout experiment, not architecture migration. Updated owner-cycle constraints supersede historical dossier: v0.3.92 routes declared/imported packed and narrowed repr types to AST; historical H1 is no longer valid as written, and imported packed support was repaired. Use tml test <file> or tml build --stage=parser:cpp; default build/run parser path is broken. Explicitly type integer literals across calls, tuples, constructors, fields and closures. Repeat each case three times before interpretation. Actual generator must be verified per case. Shared build tree has pending repairs; record commit and whether uncommitted compiler changes were built. Compilation failure unrelated to layout is not layout mismatch. No architecture decision, broad suite or repair campaign. Scratch only .sandbox/; no repository copies/worktrees/destructive git, compiler builds only scripts\\build.bat, compiler-tml frozen, never read .env. Other voices' proposals and B's later analysis withheld until critique.",
 "attachments": [
  "docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/013-layout-proposals-A.md

Position: run a four-file `.sandbox/` probe, not an architecture study. The discriminating target is imported `@packed` reached through the imported-struct emission site, plus a `Bool` field case, because those sit on documented reconstruction points. If imported packed and `Bool` agree with control on IR, GEP offsets, and runtime reads across three repeats, treat duplicated layout logic as latent but not observable on current paths.

**Reading chosen:** “currently in use” means `tml test <file>` AST paths and `tml build --stage=parser:cpp` for IR capture, because request says default build/run parser path is broken. **FACT** file 07 G-110: build/run/test route through `provide_codegen_unit`; files with imported code-generating modules, generics, or Drop go to AST `LLVMIRGen`; at least 99.5% of test files contain `use test`. **FACT** file 07 G-111: layout has checker origin plus reconstructions in local decl emission, imported emission, byte-size calculator, alloca, field index, Drop; imported emission has no packed/simd branch in the reviewed tree. Updated owner constraints supersede old H1: declared/imported packed and narrowed repr now route to AST, and imported packed support was repaired. So do not test old H1 as written.

**RECOMMENDATION — experiment.** Create only `.sandbox/layout_probe/` cases. Use no repo copy. Record `git rev-parse HEAD`, `git status --porcelain`, and wh

### 2026-12-05 08:57:37: step 43: consult: Single cross-critique needed to narrow probes and reject false mismatch signals before B checks feasibility.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "layout-cross-critique",
 "instruction": "Cross-critique Cycle 2 proposals. Answer under 10000 characters. Label facts with sources, hypotheses, recommendations. Give strongest objection to each proposed scope: packed-only local/imported/control; ordinary AST/MIR plus packed; added Bool/repr/SIMD. Choose smallest discriminating matrix within one hour, identify optional cases and stop rules. Review attached specification/task claims as B-authored unverified current-code claims, not experiment results. Correct false positives: LLVM renamed types, IR textual differences, nondeterminism, or runtime assertion failures alone need causal layout evidence; IR resemblance alone cannot establish generator. Distinguish size calculator reachability, language-visible size, LLVM allocation size, and runtime field behavior. Address by-value helper mutation and unsupported sketch syntax. State baseline, metrics, thresholds, and predictions for recommended cases before results; identify evidence that changes your view. Do not broaden into architecture or repairs. Constraints remain compiled state: supported explicit C++ parser build or tests, explicitly typed literals, three repeats, verified generator and compiler provenance, same machine/compiler, supported control, .sandbox/ scratch, scripts\\build.bat builds, no .env or compiler-tml. B feasibility follows this sole critique round; no experiment yet.",
 "attachments": [
  "llm-council/active_judge/outputs/013-layout-proposals-A.md",
  "llm-council/active_judge/outputs/013-layout-proposals-C.md",
  "llm-council/active_judge/outputs/013-layout-proposals-D.md",
  "llm-council/active_judge/outputs/013-layout-proposals-E.md",
  "llm-council/active_judge/outputs/013-layout-proposals-F.md",
  "docs/specs/25-DECORATORS.md",
  ".rulebook/tasks/phase0v_enum-and-struct-layout-leftovers/tasks.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/014-layout-cross-critique-A.md

**Position.** Smallest discriminating matrix: control + local packed + imported packed + Bool field, all through `tml test`, caller-side mutation only, IR capture opportunistic. Drop SIMD, drop repr, drop AST/MIR cross-generator pair from required set. E's scope too big, F's size_of dependency too fragile, C/D verification gates eat the hour.

## Strongest objection per scope

**Packed-only local/imported/control (A, F).** Two flaws. First, by-value helper mutation: A Case 2 `write_a(p:IP, v:I8)` takes `p` by value, mutates the copy, caller's `x` unchanged. The post-write `assert_eq(read_b(x), ...)` passes trivially even if layout is broken. **RECOMMENDATION:** mutation must happen in caller on the binding being asserted, or helper must take `ref` after B verifies ref params on aggregates compile. Same flaw in C/D "pass to helper, mutate each field" unless mutation is caller-side. Second, `tml test` forces AST via `use test` (FACT file 07 G-110), so these cases can never test routing — only AST reconstruction. Fine, but proposals must stop claiming they test the routing claim.

**Ordinary AST/MIR plus packed (C, D, E C3a/C3b).** Zero discriminating power for the actual question. MIR emits plain structs, AST emits plain structs for ordinary types; both are correct, so agreement proves nothing about duplicated layout logic — it only proves both generators handle the easy case. M

### 2026-12-05 09:00:06: step 44: ask_claude: B must verify current code, probe feasibility and size-authority reachability before experiment scope locks.

```json
{
 "type": "voice_b",
 "request": "Cycle 2 adversarial review only; do not run probes or repair code yet. Read docs/00-compiled.md via council state, docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md (G-110/G-111), docs/specs/25-DECORATORS.md section 8.2, layout-leftovers task, and council outputs/013-layout-proposals-{A,C,D,E,F}.md plus outputs/014-layout-cross-critique-{A,C,D,E,F}.md under llm-council/active_judge/. Return current-source facts with paths/symbols, corrections, smallest executable protocol and cost estimate. Keep response within 10000 characters.\n\nRecommendation under review: required ordinary mixed-width integer control, same local @packed shape, same imported @packed shape. Same driver checks construction, every field, isolated caller-side mutation and unchanged neighbors; supported helper construction/return where feasible. A/E favor adding Bool; C/D/F defer. Ordinary AST/MIR pair optional. Repr/SIMD outside core. Assess these discrete scopes without expanding question.\n\nVerify from current code and existing examples: accepted syntax with explicitly typed literals; supported tml test or tml build --stage=parser:cpp commands; exact IR-retention/cache controls; result channel; actual generator selection and cheapest branch-entry evidence per case; which imported reconstruction site gets reached. Do not equate historical routing counts, import presence or IR resemblance with observed generator. Identify if diagnostic instrumentation would require rebuild and whether it fits shared-tree schedule.\n\nTrace language-visible size_of producer separately from suspected handwritten size calculator. Name relevant callers, quantities and potential reachable consumers for chosen shape. Check whether suspected calculator can be exercised cheaply without unrelated machinery. Verify available LLVM toolchain method for allocation size, ABI alignment and field offsets using exact emitted data layout; do not assume external tools exist. If only IR type text can be captured, state limits. Correct unsupported external claims and spec/task claims against source. Existing documented gaps remain prior claims, not newly discovered defects.\n\nPropose exact baseline and metrics: same machine/compiler, ordinary supported control, local/imported packed matched inputs; compile/link/run status, runtime predicates, branch evidence, emitted allocation/access types and alignments, independent physical layout where available, language size and internal calculator outputs only when observable. Proposed interpretation threshold from critiques: same causal discrepancy across all three repeats establishes reproduced mismatch; complete measured agreement supports only tested scope; unrelated failure or missing authority observation remains blocked/unmeasured. Separate repeated execution from repeated lowering and explain cache handling. No raw type-name, textual, nondeterminism or unexplained assertion-failure threshold.\n\nGive y
```

Result: paused: waiting for llm-council/active_judge/queue/015-reply.md

### 2026-12-05 09:32:54: reply received for request 015

## 2026-12-05 09:32:54: run started (model cx/gpt-6-astra)

### 2026-12-05 09:33:30: step 45: consult: B found reachable enum sizing conflict; changed scope needs independent predictions before experiment.

```json
{
 "voices": [
  "A",
  "C",
  "D",
  "E",
  "F"
 ],
 "label": "layout-final-scope-predictions",
 "instruction": "Read B feasibility review attached. This is final scope/prediction phase after completed cross-critique, not another critique round. Answer independently, at most 10000 characters. Label facts with sources, hypotheses, recommendations. Choose between core ordinary/local-packed/imported-packed probes only, or core plus B's local enum Ha probe V(I32,I64,I32). Explain whether Ha better tests duplicated layout authority within same one-hour cap. State whether Bool or ordinary MIR twin earns budget instead; no broadening beyond bounded question. Record predictions for each core case and Ha before any run: compilation feasibility, requested physical layout, runtime field/sentinel behavior, and what outcome changes your position. B predicts plain size12 offsets0/4/8; packed size6 offsets0/1/5; Ha payload reservation16 versus padded access24, all unmeasured. Do not assume overflow causes failed immediate readback: propose containment/sentinel evidence plus actual allocation/access IR needed to identify mismatch. Address baseline/control, metrics and categorical acceptance thresholds. Correct earlier calculator claims: B finds size_of never invokes handwritten calculator; struct probes alone cannot reach it. No LLVM layout tools available. Use supported build --stage=parser:cpp --no-cache with IR and executable commands, typed literals, same binary/machine/inputs, three repetitions. B says .sandbox test discovery skips probes. Source_filename is source-backed generator proxy, not direct branch trace; state coverage limit without demanding compiler rebuild in changing shared tree. B allows no compiler edits/build, preflight15min and total hard60min. Imported emission site may remain unobserved. Distinguish reproducible physical mismatch, tested agreement, unrelated failure, instability, and not measurable. Known documented gaps must remain labeled known. No architecture recommendations.",
 "attachments": [
  "llm-council/active_judge/queue/015-reply.md"
 ]
}
```

Result: ## Voice A (kimi/kimi-k3), saved in llm-council/active_judge/outputs/016-layout-final-scope-predictions-A.md

**Position.** Run core three probes **plus** Ha. Ha is the only case that exercises duplicated layout authority; the three struct probes cannot reach the handwritten sizing at all. Bool earns no budget; MIR twin is optional control, second priority.

**Why Ha over struct-only.**

FACT (reply 015 §3): `size_of` emits `getelementptr T, ptr null, i32 1` plus `ptrtoint` — LLVM's own layout of that unit's type line. `compute_llvm_type_byte_size` is reachable only via two enum-payload rebuild sites (`llvm_types.cpp:864-909`, `llvm_struct_decl.cpp:186-222`), never from struct allocation, access, or `size_of`. Consequence: struct probes alone test packed-flag propagation across module boundary, nothing else. Duplicated-authority question goes untested without enum.

Ha fits one-hour cap. One enum in existing driver, no extra file, no extra command. Marginal minutes against B's 45-minute estimate, hard stop 60.

FACT (reply 015 §3 table): three divergent sizing rules coexist — `gen_enum_decl` plain sum, registry rebuild padded sum, MIR plain sum with struct counting 8 — while access (`call_enum.cpp:734-751`, `when.cpp:889-959`) uses LLVM padded `{T1,T2,...}` layout through `getelementptr`. Ha `V(I32, I64, I32)`: reservation 16 bytes (4+8+4), access layout `{ i32, i64, i32 }` = 24 bytes, third field at offset 16. Reservation 16, access writes at offset 16: overflow past reserve

### 2026-12-05 09:35:32: step 46: jev: Revised scope includes D proposal; discrete choice needs calibrated judgment before protocol locks.

```json
{
 "label": "layout-experiment-scope",
 "state": {
  "question": "Recommendation: choose bounded Cycle 2 experiment scope, not architecture. No experiment results exist.",
  "facts": "B source review, queue/015-reply.md as reported in independent outputs016: struct size_of uses LLVM GEP, not handwritten calculator. Local enum reservation uses field-size sum while construction/access uses padded aggregate GEPs. Local Ha therefore tests separate layout rules, but does not establish registry calculator coverage. Packed declarations/imports route file to AST. Shared compiler tree; no rebuild authorized. Budget from B: hard60 minutes, preflight15 minutes. Core includes ordinary same-driver control.",
  "positions": "All A/C/D/E/F independently choose core plus Ha. C/D/F exclude Bool and MIR twin. A allows optional MIR twin; E permits fallback twin. Bool spelling difference alone does not establish physical layout difference. Ha runtime predictions differ: A/B favor failed readback; C/D/E warn symmetric out-of-bounds reads can pass. These are hypotheses, not results.",
  "proposed_interpretation": "Separate repeated allocation/access IR contradiction from runtime corruption. Require actual byte intervals, not aggregate padded size alone. Unchanged sentinels are not exculpatory without established containment. Hash differences prompt relevant-IR inspection, not automatic layout-instability finding. Fixed compiler identity, typed literals, parser:cpp, no-cache, repeated builds/executions. No default build/run command."
 },
 "questions": {
  "scope": {
   "type": "choice",
   "instructions": "Choose most informative feasible scope within unchanged cap. Account for unanimous preference without treating agreement as empirical evidence.",
   "criteria": {
    "core_only": "Complete ordinary/local-packed/imported-packed probes; maximize depth and avoid enum feasibility risk.",
    "core_plus_ha": "Complete core plus separate local Ha enum probe; no Bool or MIR fallback; unmet Ha evidence classified not measurable.",
    "core_plus_ha_with_twin_fallback": "Core plus Ha, permitting ordinary MIR twin only if Ha cannot run and time remains."
   }
  },
  "ha_discriminates": {
   "type": "noul",
   "instructions": "Assess claim: local Ha allocation/access evidence can discriminate duplicated enum layout disagreement even when immediate runtime readback passes; it cannot by itself establish registry calculator coverage."
  },
  "bounded_feasibility": {
   "type": "noul",
   "instructions": "Assess claim: core plus separate Ha is worth attempting within B's existing hard cap, with no compiler changes and explicit not-measurable outcomes."
  }
 }
}
```

Result: {
 "answers": {
  "scope": {
   "type": "choice",
   "choice": "core_plus_ha",
   "confidence": 0.89,
   "probabilities": {
    "core_only": 0.03,
    "core_plus_ha": 0.93,
    "core_plus_ha_with_twin_fallback": 0.04
   }
  },
  "ha_discriminates": {
   "type": "noul",
   "noul": 0.87
  },
  "bounded_feasibility": {
   "type": "noul",
   "noul": 0.73
  }
 },
 "usage": {
  "input_tokens": 794,
  "output_tokens": 94
 }
}

### 2026-12-05 09:35:46: step 47: read: Exact feasibility and probe definitions needed before locking executable protocol.

```json
{
 "files": [
  "llm-council/active_judge/queue/015-reply.md",
  "llm-council/active_judge/outputs/016-layout-final-scope-predictions-C.md",
  "llm-council/active_judge/outputs/016-layout-final-scope-predictions-request.md"
 ]
}
```

Result: ## llm-council/active_judge/queue/015-reply.md

# Reply 015 - voice B: feasibility review of the layout probe

Written 2026-12-05 09:32. Read-only: nothing built or run. HEAD `83cb96c5` plus uncommitted compiler edits (55 paths), still changing under the phase0w repair agent. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`.

## 1. Corrections

To the proposals:
- A: `0x7f:I8` is not TML; committed typed literals are suffixes (`42i8`, `100000i32`, `255u8`: `compiler/tests/compiler/types/number_suffixes.test.tml`, agent).
- A: `use .sandbox.layout_probe.pmod` cannot resolve. `use name` loads `name.tml` or `name/mod.tml` beside the built file, then from the current directory (`S/types/env_module_loading.cpp:982-1023`). No committed test imports a sibling file (every `use` under `compiler/tests`, `lib/*/tests`, `examples` names a library): the imported case rests on an untested form.
- E: `use m2;` and `return 0;` match no committed test (agent).
- E, F: "`size_of == 10` contradicts the calculator" and "local packed `size_of` is 8" share a wrong premise: `size_of` never calls the calculator (section 3).
- C, D: no LLVM layout tool exists here (section 4).
- E: a Bool field is `i8` where the struct is declared (`promote_bool_for_struct`, `L/decl/llvm_struct_decl.cpp:13-77`) and `i1` where rebuilt from the registry (`L/core/llvm_types.cpp:449`). One byte either way: a text difference, excluded by the thresholds.

To the record:
- File

### 2026-12-05 09:36:39: step 48: write: Lock baseline, predictions, metrics and thresholds before B runs probes.

```json
{
 "file": "04-layout-experiment-preregistration.md",
 "content": "## Decision\n\nRECOMMENDATION: Run ordinary/local-packed/imported-packed core plus separate local Ha enum probe, V(I32, I64, I32). No Bool probe or MIR twin. No compiler edits or builds. No architecture decision.\n\nRECOMMENDATION: Adopt bounded protocol below before execution. Sources: queue/015-reply.md; outputs/016-layout-final-scope-predictions-{A,C,D,E,F}.md. Jev step46 selected core_plus_ha with probability 0.93 and confidence 0.89; judgment is not measurement.\n\n## Evidence\n\nFACT — B review015: struct size_of uses LLVM GEP, not compute_llvm_type_byte_size. Core cannot test that calculator. Local Ha tests reservation versus access rules; registry calculator coverage remains unproved. Imported packed routing uses AST. Source_filename is source-backed generator proxy, not direct routing trace. Imported emission writer remains unobserved.\n\nHYPOTHESES — independent predictions retained in outputs016 and B review015: Plain size12, offsets0/4/8; PackedLocal and PackedMod size6, offsets0/1/5. C predicts core field/sentinel checks pass. Ha reserves16 payload bytes while access aggregate requires24, offsets0/8/16. These are predictions, not results. B predicts failed third-field readback with probability70%; C predicts immediate readback can pass despite discrepancy. Score structural and runtime predictions separately.\n\nRECOMMENDATION — execution protocol, bounds from B review015:\n\n1. Wait for shared tree to be free. Record HEAD, compiler diff hash, untracked compiler files, executable and plugin hashes, sizes and timestamps, and whether uncommitted compiler changes were built in. Record identity again after execution. Do not infer binary provenance solely from current working tree.\n2. Spend at most15 minutes on syntax/intrinsic/import/Ha preflight, with at most two rewrites per construct. Hard stop60 minutes total. No compiler repair. Scratch files only in .sandbox/. Never read .env; never invoke frozen compiler-tml frontend.\n3. Use .sandbox/layout_mod.tml and .sandbox/layout_probe.tml for core. Plain is same-driver, same-generator supported control. Fields a:I8, b:I32, c:I8; initial values17i8,305419896i32,51i8, per B015. Type every integer literal passed through calls, aggregates or closures. Check construction, helper return, caller mutation, helper mutation, all fields and both I64 sentinels. Initialize sentinels before tested writes. Record actual changed values. If sibling import cannot resolve within preflight, mark imported case unmeasured and retain local core without that import.\n4. Use .sandbox/layout_ha.tml separately so Ha failure cannot suppress core. Inspect actual generator proxy rather than assuming AST. Retain enum and enclosing types, allocation, payload address, field access, stores and copies. Establish accessed byte intervals against reserved payload under emitted target datalayout. Do not rescue containment using new raw-memory machinery. If contai
```

Result: written to llm-council/active_judge/docs/04-layout-experiment-preregistration.md (6752 characters)

### 2026-12-05 09:37:01: step 49: ask_claude: Protocol and independent predictions locked; bounded execution now supplies missing evidence.

```json
{
 "type": "experiment",
 "request": "Run Cycle 2 layout experiment exactly as preregistered in llm-council/active_judge/docs/04-layout-experiment-preregistration.md. Read that document before execution; its cases, baseline, metrics, thresholds and stop rules bind this request. Sources: your feasibility reply015, outputs/016-layout-final-scope-predictions-{A,C,D,E,F}.md, and docs/analysis/general-review-2026-12/07-active-generator-and-layout-authority.md. No new scope or compiler repair.\n\nUse Plain supported control, local packed, imported packed, and separate local enum Ha V(I32,I64,I32). Compare same inputs on same machine with fixed compiler identity. Predictions, not measured facts: Plain size12 and offsets0/4/8; packed size6 and offsets0/1/5; Ha storage payload16 versus access aggregate24. Preserve distinction between verified IR layout mismatch, observed runtime corruption, agreement within tested scope, and not measurable. Passing readback cannot disprove an IR mismatch; unchanged sentinel counts only with verified containment. Follow full preregistered thresholds rather than infer correctness from process exit alone.\n\nWait for shared build tree to be free. Record commit, dirty compiler changes built into executable or uncertainty, executable/plugin identities before and after, exact commands, source files, generated IR, outputs and exit status. No compiler edits or builds. Use tml build --stage=parser:cpp --no-cache with/without --emit-ir as locked: three build pairs, each resulting executable run three times. Verify generator per case using actual code-path evidence; label source_filename proxy as proxy, not direct observation. Record inaccessible authority paths, including imported writer and handwritten size calculator, without claiming coverage.\n\nBudget: at most one hour wall-clock execution, preflight at most15 minutes, at most two syntax rewrites per construct, per preregistration. If control or identity gate fails, apply preregistered stop and report exact blocker; do not repair unrelated defects. Scratch only .sandbox/. No temporary directories, worktrees, repository copies, destructive git operations, .env access, or compiler-tml use. Save runnable probes and durable results with commands and evidence references. Return outcome per case, deviations, prediction scoring, and exact limits of conclusions."
}
```

Result: paused: waiting for llm-council/active_judge/queue/018-reply.md

### 2026-12-05 10:16:22: reply received for request 018

## 2026-12-05 10:16:22: run started (model cx/gpt-6-astra)

### 2026-12-05 10:16:46: step 50: jev: Measured mismatch needs final evidence-scoped classification before synthesis.

```json
{
 "label": "layout-result-classification",
 "state": {
  "protocol": {
   "file": "llm-council/active_judge/docs/04-layout-experiment-preregistration.md"
  },
  "results": {
   "file": "docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md"
  },
  "probes": {
   "file": "docs/analysis/general-review-2026-12/12-layout-experiment-probes-2026-12-05.md"
  },
  "scope": "Cycle asks whether duplicated layout logic produces observable disagreement on paths in use. No architecture decision. B reports AST enum declaration/access storage mismatch plus runtime corruption; core structs agree. Crash cause unlocated. Cross-unit reconstruction and handwritten calculator not exercised. Compiler contains uncommitted repairs; build identity retained."
 },
 "questions": {
  "classification": {
   "type": "choice",
   "instructions": "Select reading supported by preregistered evidence, restricted to tested binary and AST path. Do not infer cross-generator or cross-unit disagreement.",
   "criteria": {
    "reproduced_mismatch": "Local enum declaration/access mismatch reproduced; recommend bounded local repair and regression validation.",
    "tested_agreement": "Evidence supports agreement within tested scope, without reproduced layout mismatch.",
    "not_measurable": "Confounds prevent classifying observed behavior as layout mismatch."
   }
  },
  "physical_mismatch": {
   "type": "noul",
   "instructions": "Evidence establishes enum payload storage smaller than field-access layout, independently of crash attribution."
  },
  "runtime_corruption": {
   "type": "noul",
   "instructions": "Retained IR and repeated outputs support observable corruption from tested enum mismatch, not merely harmless alternative representation."
  },
  "scope_limit": {
   "type": "noul",
   "instructions": "Results do not establish cross-unit reconstruction disagreement, MIR defects, or cause of unrelated suite crashes."
  }
 }
}
```

Result: {
 "answers": {
  "classification": {
   "type": "choice",
   "choice": "reproduced_mismatch",
   "confidence": 1.0,
   "probabilities": {
    "reproduced_mismatch": 1.0,
    "tested_agreement": 0.0,
    "not_measurable": 0.0
   }
  },
  "physical_mismatch": {
   "type": "noul",
   "noul": 0.94
  },
  "runtime_corruption": {
   "type": "noul",
   "noul": 0.94
  },
  "scope_limit": {
   "type": "noul",
   "noul": 0.96
  }
 },
 "usage": {
  "input_tokens": 21631,
  "output_tokens": 114
 }
}

### 2026-12-05 10:17:00: step 51: read: Durable results and locked protocol needed for exact evidence-scoped synthesis.

```json
{
 "files": [
  "docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md",
  "docs/analysis/general-review-2026-12/12-layout-experiment-probes-2026-12-05.md",
  "llm-council/active_judge/docs/04-layout-experiment-preregistration.md"
 ]
}
```

Result: ## docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md

# 11 — Layout experiment: structs agree, one enum shape does not

**Question this file answers:** file 07 (G-111) found that the layout of a
type is worked out in several places that agree only through the type's name.
Does that produce a wrong program today, on a path the compiler supports?

**Short answer.** For structs, no, within what was run: an ordinary struct, a
local `@packed` struct and an imported `@packed` struct all have the declared
size and field offsets, and every read and write lands where it should. For
enums, yes: a variant with the fields `(I32, I64, I32)` is given 16 bytes of
payload and is then written and read as if it had 24. The third field is
stored outside the value. In the test program it never reads back, a
neighbouring value is overwritten, and the program ends with a segmentation
fault in every run.

**How this was done.** An experiment requested by the council judge
(`llm-council/active_judge/queue/018-claude.md`), run under a protocol fixed
before execution
(`llm-council/active_judge/docs/04-layout-experiment-preregistration.md`).
The reply is `018-reply.md` in the queue folder. Run on 2026-12-05 from
09:56:06 to 10:04:15 on Windows x64. No compiler source was edited and nothing
was built except the probe programs. Labels: **MEASURED** (run on that date),
**IR** (read in the IR the compiler emitted for the probes), **CODE** (read in
compiler source), **INFERRED**, **HYP

### 2026-12-05 10:17:44: step 52: write: Measured allocation/access contradiction supports scoped bug decision and local repair recommendation.

```json
{
 "file": "05-layout-experiment-decision.md",
 "content": "## Decision\n\n**FACT — reproduced mismatch:** duplicated enum reservation and access rules produce observable wrong behavior on tested AST compilation path. Cycle 2 question answered; bounded experiment complete.\n\n**RECOMMENDATION:** fix local enum payload reservation/access inconsistency and retain reproducer as regression. Do not start semantic-spine redesign, retire generators, or infer general ABI correctness. `owner-pending-semantic-spine.md` remains owner decision.\n\n## Evidence\n\n**FACT — sources:** preregistration `04-layout-experiment-preregistration.md`; B execution reply `queue/018-reply.md`; durable reports `docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md` and `12-layout-experiment-probes-2026-12-05.md`. Report 12 preserves runnable sources, commands, hashes and outputs.\n\n**FACT — G-151:** `Three.V(I32, I64, I32)` emits `%struct.Three = type { i32, [2 x i64] }`: total storage 24 bytes, payload 16 bytes. Construction and matching use `{ i32, i64, i32 }`, whose third field occupies payload bytes [16,20). Its actual store/read therefore covers value bytes [24,28), outside allocation. Whole-value copies carry only 24 bytes. Contradiction repeats in retained lowerings; this is not merely different aggregate-size estimates.\n\n**FACT — G-152:** all 12 output-bearing enum runs fail third-field checks and show leading sentinel corruption. All 15 enum runs exit 139. Crash location and causal chain remain unlocated; observed wrong values and sentinel corruption do not depend on explaining crash. Unchanged trailing sentinel does not establish containment: overflow occurs in temporary before copy into enclosing struct.\n\n**FACT — G-150:** supported ordinary and packed controls pass 90 predicates and exit 0 in 12 of 12 runs. Ordinary struct size 12, offsets 0/4/8; local and imported packed structs size 6, offsets 0/1/5. Agreement covers tested construction, field changes, helper return and sentinel checks within one emitted unit, not separately compiled units.\n\n**FACT — G-154:** both drivers show AST-only emitted section markers. This is artifact evidence, not direct routing trace. Proposed `source_filename` proxy failed because this build path supplies no filename.\n\n**FACT — report 12:** same Windows machine and fixed binaries; `tml build --stage=parser:cpp --no-cache`, with separate IR builds. Compiler reports `tml 0.3.92 (modular)`, HEAD `83cb96c54253b87c7d9eef748266b5e8627d32c8`, dirty compiler repair tree. Recorded binary identities unchanged. Inclusion of every working-tree edit was not independently verified. No compiler edit or compiler rebuild during experiment.\n\n**FACT — recorded Jev judgment, not measurement:** final classification assigns reproduced mismatch probability 1.0; physical mismatch and runtime corruption claims 0.94 each; scope limitation 0.96.\n\n## Dissent\n\n**FACT — preregistration and predictions016:** A retained optional M
```

Result: written to llm-council/active_judge/docs/05-layout-experiment-decision.md (5244 characters)

### 2026-12-05 10:18:16: step 53: write: Completion met; required next-cycle plan must precede finish.

```json
{
 "file": "06-next-cycle-plan.md",
 "content": "# Next cycle: bounded enum layout repair\n\n## Question\n\nCan local enum allocation, payload field access and value-copy extent agree after bounded repair, without breaking supported controls?\n\n## Starting evidence\n\n**Fact:** Cycle 2 reproduced allocation/access disagreement and runtime corruption on tested AST path. Sources: `05-layout-experiment-decision.md`, experiment reply `018`, recorded findings G-150 through G-152.\n\n**Fact:** Crashing instruction remains unlocated. Current evidence does not attribute broader suite crashes to this defect or demonstrate disagreement between generators.\n\n**Recommendation:** Repair reproduced local defect before expanding architecture scope. `owner-pending-semantic-spine.md` remains owner recommendation, not authorization for redesign.\n\n## Voices and sequence\n\n1. Consult A, C, D, E and F independently on smallest repair boundary and regression protocol. Supply Cycle 2 evidence and relevant code facts; withhold B's proposed repair interpretation during proposals.\n2. Hold one cross-critique. Ask B to verify actual allocation, access and copy sites, current compiler identity, shared-tree availability and bounded repair feasibility.\n3. Record predictions before execution. Use Jev for disputed discrete choices, including any choice depending on D's proposal.\n4. Request bounded code change and matched validation from B. If safe repair exceeds available scope, request smallest separating experiment instead; do not launch architecture work.\n\n## Expected product\n\n**Recommendation:** Local patch plus runnable regression retaining original failing enum case and supported controls. Record exact commands, source changes, compiler identities, generated layout/access/copy evidence, raw outcomes and limitations. No commit or publication required.\n\n## Validation contract to lock before execution\n\n**Recommendation:** Compare pre-repair and repaired compiler on same machine and same probe inputs. Preserve original failing artifacts; use only `.sandbox/` for scratch. Revalidate baseline if compiler identity changed.\n\n**Recommendation:** Measure allocated extent, accessed byte ranges, copy extent, field readback, sentinel integrity and process exit. Repeat each runtime case three times, following Cycle 2 constraint.\n\n**Recommendation:** Accept repair only when accesses fit allocated representation, copies preserve required payload, all tested field and sentinel predicates pass on every repetition, processes exit successfully, and supported controls retain expected behavior. Any mismatch or control regression rejects repair. Missing baseline, blocked build or uncertain path attribution yields incomplete validation, not success.\n\n**Hypothesis:** Aligning allocation and copy extent with actual field layout removes reproduced field loss and sentinel corruption. Crash removal remains separately measured; crashes may have another cause.\n\n## Constraints\n\n
```

Result: written to llm-council/active_judge/docs/06-next-cycle-plan.md (3748 characters)

### 2026-12-05 10:18:27: step 54: finish: Bounded experiment completed, evidence-scoped synthesis saved, next-cycle plan written.

```json
{
 "conclusion": "Fact: tested AST path reproduces enum allocation/access mismatch and runtime corruption; supported controls pass. Source: llm-council/active_judge/docs/05-layout-experiment-decision.md, G-150 through G-152. Hypothesis only: connection to broader suite crashes or disagreement between generators. Recommendation: bounded local repair with regression checks, not architecture change. Next-cycle question and completion criterion recorded in llm-council/active_judge/docs/06-next-cycle-plan.md. Cycle 2 closed."
}
```

Result: cycle closed: Fact: tested AST path reproduces enum allocation/access mismatch and runtime corruption; supported controls pass. Source: llm-council/active_judge/docs/05-layout-experiment-decision.md, G-150 through G-152. Hypothesis only: connection to broader suite crashes or disagreement between generators. Recommendation: bounded local repair with regression checks, not architecture change. Next-cycle question and completion criterion recorded in llm-council/active_judge/docs/06-next-cycle-plan.md. Cycle 2 closed.

