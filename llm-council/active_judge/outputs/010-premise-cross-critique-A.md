**Position.** All five voices converge on the same skeleton — defer features, fix the README, keep vocabulary, trace before rebuilding — and that convergence is mostly justified. The two real disagreements worth preserving are F's pre-commitment to a semantic spine versus C/D's evidence-conditional shared authority, and the strength of the "feedback-loop-first" premise recommendation, which rests on thinner evidence than any voice admits. E's git-restoration proposal must be rejected outright.

## Recommendation matrix

| Topic | Consensus | Strongest objection | Decide now? |
|---|---|---|---|
| Front-door claims | All: rewrite/annotate README | Counter-records are stale July documents (G-043, doc-derived); rewriting from unverified citations risks new false claims. E's point 5 (re-verify L-040/L-108/L-120/L-145 first) is the correct gate | Yes, policy only: claims need a linked run or labeled status. Wording after verification |
| Project identity | B/C/D/F: toolchain-first variant; E similar (c) | Only support is G-044 (one model family, one developer, observational — FACT, file 03) plus G-046, which is inadmissible (inferring owner intent from another project). The recommendation is a bet, not a finding | Owner preference question, not evidence question. Recommend "experimental platform, comparative claims suspended" as interim label |
| Stabilization scope | All: stabilization-led, gate on acceptance application | phase28a has zero checked items (FACT, file 04, G-068), so the gate is currently vacuous; "exclusive active direction" is multi-week work the debate cannot authorize, only recommend. C/D's stopping-rule template is the strongest version | Recommend direction; owner authorizes duration |
| LLM validation | All: measure before claiming | No experiment is approvable yet: B has thresholds (≥2× error ratio, ≥30% syntax-error reduction) but no baseline or scoring harness; F has metrics but no thresholds; D has a falsifiable threshold (<50% vocab-specific failures) but no protocol. All require external model families — owner authorization required for any external model-generation work | No. Require pre-registered prediction, same-machine/same-input baseline, metric, threshold, and owner authorization before any run |
| Pillars (IDs/effects/contracts) | All: defer, investigate separately | E's "vaporware from day one" overreaches (correction 1 below). F's conditional stack (effects after memory stability, contracts after test trust) is sound sequencing | Defer with separate recorded decisions, not a bundle |
| D1 semantic authority | F: spine first; B: commit to the path user programs take; C/D: trace, then decide | See §2 — the substantive split is F pre-committing versus C/D conditioning. B's version (one path, retire the other) presumes the trace outcome | No direction decision. Authorize the trace check only |
| D2 classes | All: defer + inventory | E's "grep usage to size blast radius" treats file counts as dependency evidence — the same error D flags in G-070/G-072. A usage count does not measure coupling | Defer; rule "behaviors for new library code" (B) is zero-cost and acceptable |
| D3 decorators/quote/@simd | All: defer, preserve uncommitted work | F makes D3 contingent on D1 without justifying the dependency; annotation semantics can be read independently | Defer; code-read of current decorator semantics is cheap and allowed |
| D4 vocabulary | All: keep provisionally | Flip thresholds are arbitrary without baselines (B's ≥2×, E's ≥10pp). E's 6-heavy/6-neutral split is the only design that even attempts within-language isolation | Keep. Recorded deferral in `.rulebook/decisions/` (B's anti-scope-creep mechanism) |

## F versus C/D on D1: substantive, not wording

F recommends "choose semantic spine first, then harden AST against it" as a direction decision now, with the trace as a downstream check. C and D recommend the trace first and make any shared-authority construction conditional on finding independently reconstructed semantic decisions, with explicit reversal criteria. These differ in commitment order and in what evidence can reverse them: under F, a clean trace would embarrass an already-made decision; under C/D, the trace *is* the decision procedure. Preserve this disagreement. HYPOTHESIS: F's ordering repeats the G-067 pattern — deciding architecture before verifying which path is live — in miniature. My recommendation: adopt C/D's conditional form; F's spine may still win, but only after the trace.

## Required factual corrections

1. **Lexer keywords.** E's claim that missing pillar keywords prove the pillars "never existed in code" is unsound. Absent keywords do not prove absent metadata, library-level mechanisms, or internal identity systems. C and D state this correctly. Voice B's compiler search (check 2 below) settles it.
2. **Release tags.** E's "zero release tags means no bisectable known-good baseline" does not follow. Missing tags do not prove absence of bisectable commits; the full git history is bisectable, and known-good states may be recorded in CI logs or release notes. A tag adds convenience, not existence.
3. **Whole-language comparison.** B's and F's TML-versus-Rust task comparison cannot isolate vocabulary or syntax from training-data familiarity, library maturity, and toolchain quality. C and D state this; B and E underweight it. E's vocabulary-heavy/neutral task split is a partial mitigation, not isolation. Any pilot result licenses claims only about whole workflows.
4. **Historical claims.** G-044's 37-second latency and adherence rates are April, single-family, observational data; G-043's performance counter-records are pre-July documents. None are current measurements. B flags this correctly but then proposes re-runs as "one-command checks."
5. **Suite and benchmark cost.** Full suite runs and benchmark re-runs cannot be assumed cheap on this machine. With a stale 37-second figure for `tml test` alone and no measured duration for the benchmark suite at HEAD, B's checks 1, 2, and 4 need a cost confirmation before scheduling; they are not "minutes each" by evidence.
6. **E's D-8.** Committing WIP to a branch and running `git checkout -- .` inside vendored trees is not authorized. No branch switching, no destructive or state-changing git operations; the checkout must be preserved as-is. E's own caveat (a deleted artifact could be load-bearing) concedes the risk. Restoration is an owner decision.

## Ranked smallest code-read checks for voice B

Ordered by decision-yield per minute; none are experiments; all are reads or greps inside the project folder:

1. Check `scripts\build.bat` inputs and build graph: is `compiler/src/mir/hir_mir_builder.cpp` compiled, and which codegen path does the test binary exercise. Gates any D1 discussion; prevents a G-067 repeat.
2. Search the active C++ compiler for existing declaration identity, effect-like restrictions, and assertion/contract mechanisms. Resolves correction 1 and pillar disposition factually.
3. Verify the four July citations (L-040, L-108, L-120, L-145) behind the README counter-claims against current code. Gates the README rewrite; without it the rewrite trades old falsehoods for new ones.
4. Trace one struct with a Boolean field through type checking, layout, allocation, field access, destruction, recording where size/identity are computed once or reconstructed. The D1 decision procedure (C/D form).
5. Read and classify the 36 `scripts/known-failures.txt` entries by suspected defect class (string-based identity/layout versus other). Cheap because it is reading, not running; tests E's D-7 hypothesis before any spine investment.
6. Locate class consumers in library and tests as a qualitative inventory (what semantics are used), not a count.
7. Read current decorator/quote/@simd parser and lowering code to state what each actually does today. Preserves the uncommitted work by understanding it, not touching it.

Deferred as unproven-cheap: benchmark re-run, full suite run, latency re-measurement. Each needs a one-line cost probe first.

## Final recommendation and dissent

Separate owner decisions, not a bundle: (a) approve claim-hygiene policy now; (b) choose premise identity — recommend interim "experimental platform" wording rather than any voice's affirmative thesis; (c) record deferrals for pillars, D2, D3, D4 individually; (d) authorize checks 1–7 only; (e) reject E's git operations; (f) hold all experiments unapproved until pre-registration and explicit owner authorization for any external model use.

Dissent: every voice recommends some form of "feedback-loop-first" or "toolchain-first" identity, but the evidentiary base is one observational April dataset (G-044) and an inadmissible cross-project inference (G-046). The honest recommendation is premise *suspension*, not premise *selection*: fix the front door, run checks 1–7, and let the owner choose identity as a values decision rather than dressing it as a measured one. I also dissent from B's and E's numeric flip thresholds for D4 as presented: thresholds without baselines are decoration, and publishing them now risks anchoring a future experiment that has not been designed.
