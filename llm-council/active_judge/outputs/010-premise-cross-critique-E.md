**Position.** Converge with C/D: owner decides identity and claim policy first; only cheap code reads now; every generation experiment stays unapproved. F's spine-first and C/D's shared-authority differ substantively, not in wording: F builds authority layer before trace evidence, C/D harden user-path AST and add shared authority only where traced defect demands. Side with C/D.

**Factual corrections (binding).**
1. G-040 lexer-keyword absence proves no keyword syntax for stable IDs/effects/contracts. Proves nothing about metadata, compiler-generated IDs, attributes, or assertion facilities. E's "vaporware from day one" overclaims; C/D stated correctly.
2. Zero release tags proves no recorded known-good markers. Every commit stays bisectable; E's "no bisectable known-good baseline exists" wrong as stated.
3. TML-vs-Rust comparison cannot isolate vocabulary. Confounds: pretraining volume, library maturity, diagnostic quality. A's ≥2× threshold, E's ≥10pp trigger, D's <half prediction, F's primary metrics all inherit flaw. Whole-workflow claim only, never vocabulary claim.
4. Historical figures (37s latency G-044; 4–15× struct, 183K→8K G-043) are stale documents, not current measurements. A states this, then recommends full benchmark re-run — see 5.
5. Full suite (14,768 tests) and benchmark runs not assumable cheap. A's checks 1/2/4 and E's "under an hour" pilot are unverified cost claims. B measures cost of one benchmark case first.

**E's D-8 rejected.** Branch switch, WIP commit on branch, `git checkout -- .` on vendored trees = branch switching plus destructive git operations, explicitly not authorized. Preserve checkout exactly. Deleted-file risk (possible `.dll`/`.obj` build inputs, E admits) stays unresolved this round.

**G-046 inadmissible.** Owner intent from another project. A leans on G-046 for identity Option B; C/D/E correct to discard. Premise goes to owner directly.

**Per-voice critique.**
- A: staleness audit strong, D4 threshold concrete. Objections: suite/benchmark re-runs called cheap without cost check; uses G-046; "then retired" for second codegen path is retirement — owner-only; G-041 experiment is external model generation, unapproved.
- C: best FACT/HYPOTHESIS discipline; right-sized checks. Objection: proposes prose process rules while citing G-071 (prose adherence low); self-undermining unless gates executable — and executable gates are new work needing owner authorization.
- D: convergent with C, checks well-scoped. Objection: pilot metric (vocabulary failures < half of failures) needs subjective classification, no protocol; confounded per correction 3.
- E: sharpest on G-046 and stale citations; "return to first README = build new features" correct reframing. Objections: corrections 1–2; D-8 above; D-3: 12 tasks cannot resolve 10pp difference (HYPOTHESIS: sample too small); external generation unauthorized.
- F: ledger bounded, grammar-vs-cosmetic split correct. Objection: D1 spine-first commits to new layer before own trace check runs — repeats G-061 pattern (mechanism beside active path). Section 8 gates are unscoped tooling work.

**Strongest objection per area.**
- Identity/claims: rewrite leans on July citations from corpus G-074 proves error-prone; spot-verify L-040/L-108/L-120/L-145 in code first (E point 5 correct). Ledger unbounded unless capped at front-door claims.
- Stabilization: phase28a gate cost unmeasured; gate could stall months without signal. Owner scopes task before adopting gate.
- LLM validation: no proposed design isolates vocabulary. Valid design = within-TML alias toggle (same task, two vocabularies); nobody proposed it. Until then vocabulary claims unfalsifiable.
- Pillars: defer correct, but defer without inventory leaves correction 1 open; check 4 below closes it cheaply.
- D1: disagreement preserved above. Objection to C/D: no stated switch threshold if traces keep showing reconstruction; D partially covers via reversal evidence.
- D2: A's "behaviors only for new code" is prose rule, no enforcement; G-071 predicts low adherence. Inventory first.
- D3: semantics unknown (uncommitted work, G-075); any verdict now is guess; inspection-only correct.
- D4: triggers (A ≥2×, E ≥10pp) unmeasurable per correction 3; keep-renames default right on cost alone (152,895-line library, 1,673 markdown files, file 04 profile).

**Ranked smallest code reads for B** (no builds, no suite runs, checkout untouched):
1. Build-graph grep: is `compiler/src/mir/hir_mir_builder.cpp` compiled; which codegen path test binary exercises. Prevents G-067 repeat. Minutes.
2. `class` usage inventory across library + tests (D2 blast radius). Minutes.
3. Classify 36 known-failures entries + 18 K001 by reading: string-identity/layout cause or not (gates D1). Hours.
4. Grep active C++ compiler for symbol identity, effect-like restrictions, assertion/contract facilities (closes correction 1). Hours.
5. Trace one bool-field struct: type check → layout → allocation → access → destruction on user path (gates D1). Hours.
6. Trace decorator/quote/@simd parse → consumption, no modification (gates D3). Hours.
7. Spot-verify four README counter-citations in code (gates claim rewrite). Minutes to hours.

Deferred, not code reads: benchmark re-run, full suite vs known-failures diff, latency re-measure — each needs one-case cost measurement first.

**Experiment status.** All generation pilots unapproved: no owner authorization for external generation; local model/tokenizer availability unverified (C/D/F correct that B checks this first); no same-machine baseline; no vocabulary-isolating design. Standing prediction (HYPOTHESIS): TML first-attempt error rate ≥ Rust's on neutral tasks; wrong if preregistered local pilot shows ≥2 families with ≥30% fewer TML syntax errors.

**Recommendation matrix** — nine separate owner decisions, none bundled:

| # | Decision | Recommend | Gate |
|---|---|---|---|
| 1 | Identity | toolchain-first working assumption; research thesis relabeled unproven, not dropped | owner only |
| 2 | Claim policy | ledger capped at front-door claims; in-repo edits, no publication | check 7 |
| 3 | Stabilization | gate idea only after owner scopes phase28a cost | owner scoping |
| 4 | LLM pilot | defer; B verifies local prerequisites only | owner authorizes generation |
| 5 | Pillars | defer language features; metadata-level stable IDs first candidate | check 4 |
| 6 | D1 | C/D line: harden user-path AST; shared authority only where trace shows reconstruction; no third layer, no retirement | checks 1, 3, 5 |
| 7 | D2 | no expansion, no removal; inventory, then owner decides | check 2 |
| 8 | D3 | inspect only; preserve uncommitted work in place | check 6 |
| 9 | D4 | keep renames; flip only on valid vocabulary-isolating design | new design |

**Dissent.** Against F: spine-first sequencing. Against A: benchmark-first ordering and retirement language. Against E: D-8 wholesale. Against all voices: current record cannot support identity choice on evidence — owner decides under uncertainty, and honest README should say exactly that.
