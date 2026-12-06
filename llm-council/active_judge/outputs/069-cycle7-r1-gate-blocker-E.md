**Position.** Recommend bounded diagnostic, not blocked closure. Retrospective separation is impossible — load during failed set never sampled, window gone — but kept before-binary plus induced-load arm can bound patch effect below observed failure margins, and code facts already make patch cause implausible. R1 gate stays failed until cause shown sufficient; greens after failure stay annotation, not erasure.

## Facts

- **FACT** — First set (07:46:48–07:47:31, W0): run 1 `Both256KiBUnder600Ms` 702 ms vs 600; run 3 `FiniteDescendantTailIsCaptured` 4,103 ms vs 1,800 (line 734), `EightChildrenTwoNoisySixQuiet` quiet children 757/788/959 ms vs 600 (line 785). Run 2 same set passed 55/55. (`2026-12-06-cycle7-r1-results.md` §4)
- **FACT** — Load samples 77, 77, 84, 76, 79 % taken about 07:48, *after* the set. No sample concurrent with any failed run. (§4 table)
- **FACT** — In failing set, 256 KiB stdout child ended 1,016–1,657 ms after launch vs 22 ms baseline, 25–63 ms in alternation and second set; whole runs 9.8/10.3/22.5 s vs 4.4/4.3–4.7 s. (§4)
- **FACT** — Nothing calls finalizer; wiring is R2. Drain tests execute no new logic. (§3)
- **FACT** — Only binary change: `tml_process_tests.exe` 1,968,640 → 2,216,448 bytes (`e248d91e` → `2ede8939`); before-binary kept as `.sandbox/c7_fixture_before_r1.exe`. (§5)
- **FACT** — Alternation before/after/before/after at 07:49 all green, matching times. (§4)
- **FACT** — Old rule fails same three timing tests by design; tests are pacing/load-sensitive by construction. (§4, 07:37:12 row)
- **FACT** — Lock: failure blocks next stage; report exact mismatch; do not weaken oracle. (lock, R1 recommendation)
- **EXTERNAL (unverified)** — Code-layout/link-order effects on hot code typically low single-digit percent, not 46–75× child-runtime inflation (22 ms → 1,016–1,657 ms) nor 128 % bound miss. Voice B could check with binary-identical relink or perf counters, but magnitude argument stands alone.
- **EXTERNAL (unverified)** — Windows Defender scans fresh executables on first launches (H1's second branch). Effect should decay after repeated launches; failing set stayed slow across runs 1 and 3, minutes after first launch. Poor fit. Checkable now: Defender Operational event log around 07:36–07:48 for hash `2ede8939`.

## Hypotheses

- **HYPOTHESIS (primary)** — External CPU contention caused first set. Support: post-set 77–84 % samples, within-set pass (run 2), 46–75× child inflation shared by whole runs, both binaries green minutes later.
- **HYPOTHESIS (secondary)** — AV first-launch scanning contributed. Cannot re-trigger for already-launched binary; event-log check only.
- **HYPOTHESIS (disfavored)** — Patch sensitivity via static binary differences (layout, size). Requires non-executed code to inflate *child* process runtimes 46–75× while sparing run 2. No mechanism offered.

## Can evidence separate causes without historical load?

Partly. Executed-code dimension: fully separable now — **FACT** §3 shows no drain path touches new code, so patch effect could only be static, and paired interleave bounds static effect at current load. Load-conditional dimension: not fully separable. Historical load composition (CPU vs disk vs AV, 07:46–07:47) never measured, unrecoverable. Induced load is proxy, harsher but different. Diagnostic converts "unexplained failure" into "failure with demonstrated sufficient environmental cause plus patch effect bounded below failure margins." It cannot prove the patch innocent under exact lost conditions. Say so in verdict.

## Diagnostic (D1 + D2), one hour, no build, no copies outside `.sandbox/`

**D1 — paired interleave, current load.** Both binaries already exist; verify SHA-256 first (`e248d91e`, `2ede8939`). Protocol:

1. Start timestamped load sampler at 1 s interval for whole session, logging to `.sandbox/` (use `Get-CimInstance Win32_Processor` LoadPercentage — **EXTERNAL (unverified)**: `typeperf "\Processor(_Total)\% Processor Time"` counter name is locale-dependent, CIM class is not; voice B verify on this machine).
2. Run 10 pairs, alternating order AB, BA, AB…, `TML_EXPERIMENT_POLL_ARM=w0`, flags identical to R1 §4 runs.
3. Record per run: the three timing tests' measured ms, whole-run wall time, pass/fail, mean sampled load during run window.
4. Compute paired diffs B−A per metric.

**D2 — induced-load arm.** This is manipulation, not a load threshold — nothing gates on a sampled number. Spawn one busy-spin PowerShell job per logical core, wait 15 s, run 3 pairs A/B under load, kill all spinners. Deliberately harsher than historical 77–84 %: if machine state suffices, both arms must fail with inflated child times; if patch-sensitive, only B fails.

Budget: ~26 runs at 4–22 s plus sampling overhead ≈ 20 min. No rebuild, compiler untouched, `scripts\build.bat` not needed.

## Pre-registered decision rules and prediction

**Prediction (HYPOTHESIS, before execution).** D1: 20/20 pass; paired whole-run wall-time ratio B/A median within [0.95, 1.10]; 256 KiB child ≤ 100 ms both arms. D2: both arms show ≥1 timing failure with child times ≥2× bounds, symmetric. **Falsifier:** B-only failure in ≥2 D1 pairs with sampled load within 10 points of paired A run, or D2 fully asymmetric (B fails all pairs, A green) — then patch sensitivity live, R1 stays blocked, escalate to binary-diff investigation.

**Verdict mapping.** D1 clean + D2 symmetric failure: attribute first set to environment; verdict quotes original failures verbatim (702/600; 4,103/1,800; 757, 788, 959/600), keeps `.sandbox/c7_r1_*` logs, annotates "cause shown sufficient by induced-load arm"; existing second set + alternations then count as gate evidence, not retry-until-green, because contrast arms — not repetition — did the discriminating. D1 or D2 falsifier: R1 blocked, evidence package to judge.

## Strongest limitation

Induced spinners are not the historical load. Composition unknown, 1 s sampling can alias bursts, and AV branch is only log-checkable, not reproducible. Null result bounds patch effect for tested conditions; it does not exclude a conditional effect under the lost 07:46 state. Verdict must state this residue explicitly.

## Disagreement

Voice B's fallback — "three more runs at a quiet moment, load sampled before each" (R1 results §9) — is retry-until-green with decoration. Pass at quiet load is predicted by both machine-state and layout hypotheses; zero discriminating power. Reject it. Contrast (A-arm control, induced load) is what separates causes; more quiet greens add nothing the second set did not already add.

## Blocked-closure fallback

If owner declines D2: missing evidence is (1) load concurrent with 07:46:48–07:47:31 — unrecoverable; (2) before-binary timings in that window — unrecoverable; (3) Defender log entries for `2ede8939`, 07:36–07:48 — checkable now. With (1) and (2) permanently lost, blocked closure is permanent block; only prospective contrast experiment avoids that. Choose diagnostic.

## What would change my position

Falsifiers above; any evidence a drain test executes R1 code (contradicts §3); proof §4 load samples were concurrent with failed runs; Defender log showing sustained scanning tied to `2ede8939` across the whole window (shifts weight to H1's second branch — still not patch logic, but changes remediation and D2 design).
