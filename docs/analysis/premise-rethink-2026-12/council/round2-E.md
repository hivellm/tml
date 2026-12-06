## 1. What changed

Changed my position:

- **Voice C and D, right:** admission rule must cover stabilization queue too. My round-1 rule exempted stabilization; P-07 lists new allocator and SIMD hash map under that label. Label no shield. Same rule both queues now.
- **Voice D, right:** contract written by same model can encode same wrong requirement; passing proves little. Sharpens my "finish contracts": verdict must distinguish enforced / checked-on-execution / unchecked; unchecked `post` never reported satisfied.
- **Voice A, right on method:** contract text in prompt is extra information, not only enforcement. Any contracts-on/off arm needs same text as comments in control arm. Adopted in §5 lineage.

Wrong:

- **Voice F:** `lib/std` breadth classed OUTSIDE with "retain only dependencies needed for premise demonstrations." Deleting working modules while acceptance set already red (file 03, P-05) adds churn and kills tests guarding base. Freeze growth yes; delete no. NEUTRAL.
- **Voices C and D:** default-to-Rust rests on unverified parity. No Rust mechanism enforces declared effects through std; voice F states it correctly — needs compiler fork or pervasive annotations. EXTERNAL (unverified): voice B should check whether any stable crates.io mechanism gives compile-time effect rejection across std calls. Until checked, "existing tools deliver most benefits" stays HYPOTHESIS, weak ground for default vehicle.
- **Voice A:** retire second generator now, survivor chosen by test-file pass rate. Base red (P-05); permanent survivor pick before green acceptance set premature. Freeze one path now, choose survivor after repair data.

## 2. The vehicle

Strongest other-side paragraph: A — restricted Rust subset plus checker gives training data, mature analyzers, fast diagnostics, zero compiler to maintain.

(i) Choice: keep TML as language of its own, narrowed to checkable core, because enforced effects through owned std are the one guarantee Rust route cannot deliver without forking rustc.

(ii) Difference in next three months: mostly same work. Both paths need task corpus, gateway harness, hidden tests, contract semantics, measurement, base repair. Divergence starts only when effect checker begins: TML path builds it in compiler; Rust path cannot build it at all, only lint. So split ~70% label, 30% work, and the 30% is the part that decides premise.

(iii) Stop condition: paired trial, ≥3 model families, Rust arm equal or better on verified completion, and no named guarantee TML enforces that equipped Rust cannot match — then tell owner stop language, port server and verdict tooling onto Rust.

## 3. One premise sentence

"For same tasks and models, TML with fast machine-checkable verdicts — contracts, effects, structured errors — yields more verified-correct programs in no more iterations than comparably equipped Rust; syntax contributes nothing measurable." 31 words. §5 trial falsifies either half.

## 4. One admission rule

Feature admitted only if all hold:
1. Names reproducible model failure on named task.
2. Names number that moves, on named program set, with threshold.
3. No cheaper fix, doc change, or existing feature removes same failure.
4. Ships on production path, tests included, status line true on merge day.
5. Enters only while acceptance set green, or itself makes it greener.

Stabilization queue: yes, same rule (C, D right). Allocator and SIMD hash map fail rule 1 today.

## 5. One first experiment

Runs now. No feature built. rustc 1.97.1 present (round-2 request, checked by voice B). Everything inside project folder.

- Tasks: 8 small, expressible in both languages, placed on non-red base areas: 3 implement-from-spec, 3 repair-broken-program, 2 fix-contract-violation using existing `pre:` runtime check (file 03, P-01).
- Arms: TML as-is, Rust-to-TML table in prompt; Rust with equivalent spec and rustdoc excerpt, cargo build. Same hidden tests, written independently of arms.
- Families: 3 via gateway, fresh context per run, language order randomized.
- Budget: equal per run, ~5 tool calls / 5 min; bounded concurrency; total ≤1 hour machine time.
- Score: verified completion (compile plus hidden tests), iterations-to-green, wall time. Compiler crash or miscompile counted against environment, never excluded.

Prediction: Rust ahead — iterations-to-green ratio ≥1.3, completion gap ≥15 points. Stop the language: Rust ≥ TML completion in every family and TML losses dominated by base-defect classes (crash, miscompile, layout; P-05), meaning gap not attributable to loop or vocabulary. Continue, narrowed: TML within 10 completion points of Rust on non-red tasks — verdicts-and-loop thesis survives; build effect checker next.

Gateway: acceptable. Council already sends repository documents by owner order; 8 small task programs are smaller exposure than that. Voice D's off-machine objection answered by same order.

## 6. Order of work

1. Fix memory defects and nondeterminism in core — freed-memory read (file 03, P-05, G-180), layout divergence — until named acceptance subset of test files passes 3 consecutive runs.
2. Route tests and user programs through one generator; freeze other, no delete; pick survivor after step 1 data.
3. Make contracts honest: `post(result):` emits check or reports "unchecked"; add violated-`pre` and `post` tests (gaps in file 02, G-040).
4. Cut smallest-test latency (~8 s, mostly library regen, file 03, P-05): cache regen, measure before and after.
5. Run §5 experiment; execute vocabulary decision by its data.

## 7. Two votes

Vocabulary: RESTORE Rust words for pure synonyms; keep `[T]`, `do(x)` (file 02, G-042).
Stable IDs: LATER — build only when name-based patching measured failing.
