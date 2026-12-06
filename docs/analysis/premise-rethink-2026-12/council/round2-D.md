**RECOMMENDATION —** Keep existing-language tools as default; fund TML only as bounded challenger. Move stable-ID implementation later, and test delivered repair success before adding semantic features.

## 1. What changed

**RECOMMENDATION — Voice E changed sequencing.** Durable addressing remains useful target, but missing IDs alone does not justify building them. Require observed rename or stale-target failure first; “required differentiator” was too close to unconditional feature admission.

**RECOMMENDATION — Voice B changed premise wording.** Count independently verified programs, not compiler acceptance. Also record accepted-but-wrong outputs separately; fast green verdict can conceal wrong behavior.

**EXTERNAL (unverified) — Voice B’s strongest vehicle argument overstates necessity.** Unknown library effects need not make enforced profile unsound: checker can reject unknown calls or require reviewed boundary declarations. Voice B must check whether locally available Rust tools can enforce selected boundary without bypasses; feasibility here remains unproved.

**RECOMMENDATION — Voice E’s check-only experiment is wrong for vehicle decision.** Type-check success cannot substitute for executed behavioral checks. Comparing check-only TML against executed programs changes acceptance criterion, not merely latency.

**RECOMMENDATION — Voice A’s first experiment cannot run now under requested constraint.** Building contract/effect enforcement before measurement makes experiment depend on new features. Use existing behavior instead.

## 2. The vehicle

**RECOMMENDATION — Choice:** Prefer Rust tooling; retain TML only while bounded trials earn further language work.

**HYPOTHESIS — Strongest opposing case:** Voice B’s whole-stack argument matters where guarantees must compose across library and foreign-call boundaries. Owning stack can simplify enforcement, but ownership alone does not establish soundness or cheaper delivery.

**RECOMMENDATION — Next-three-month difference:** Subject to owner approval, tooling-first work targets Rust task checking, structured feedback and repair interfaces; TML receives only acceptance-blocking repairs and comparative trials. Language-first work instead repairs TML production semantics, then implements narrowly selected contract enforcement and resource boundaries through supported libraries. Shared initial correctness work does not make split merely label: later implementation budget and maintained semantic authority differ.

**RECOMMENDATION — Stop condition:** Recommend stopping active language development if validated paired trial gives TML no verified-completion advantage and no elapsed-time advantage. Preserve repository; do not equate stopping investment with disproving every future language design.

**RECOMMENDATION — Evidence changing position:** Repeated TML wins on independently selected tasks justify narrowed continuation. Wins attributable to enforced TML semantics, surviving matched Rust tooling, justify language-first choice. Wins attributable only to transport or diagnostic formatting favor exporting tools.

## 3. One premise sentence

**HYPOTHESIS —** On matched repair tasks, models using TML will achieve higher independently verified completion rates than same models using Rust, within equal time and tool-call budgets and with matched specifications, documentation access and feedback.

## 4. One admission rule

**RECOMMENDATION —** Name accepted workflow, reproducible failure and observable outcome.  
Require cheapest repair or existing-tool alternative comparison.  
Declare bounded scope, maintenance burden and pass/fail threshold before work.  
Require regression coverage through ordinary user-program compilation path.  
While acceptance set fails, admit only its blockers or bounded decision measurements.

**RECOMMENDATION —** Same rule applies to stabilization tasks; correctness defects qualify without requiring model to encounter them first.

## 5. One first experiment

**RECOMMENDATION — Scope:** Delivered-environment pilot, not syntax experiment or test of absent effects. All numbers below define proposed design and decision thresholds, not measured facts.

1. **RECOMMENDATION:** Prepare four matched repair tasks: boundary-condition repair, error-result propagation, state-update invariant repair, and cross-definition rename repair. Use small deterministic programs with no external dependencies. Select constructs already exercised by existing TML examples. Prepare independent hidden checks and correct reference solutions before model runs.
2. **RECOMMENDATION:** Use two gateway model families only if transmission permission is resolved below. Each family attempts every task in both languages, producing eight matched pairs. Use fresh contexts, alternate language order, and provide equivalent specifications, visible checks and concise API references.
3. **RECOMMENDATION:** Give each run at most two model responses, two compile-and-execute feedback rounds, and ninety seconds including model latency. Feedback contains complete compiler results and visible execution results. Hidden checks run only after final submission. Do not expose hidden failures during repair.
4. **RECOMMENDATION:** Validate reference solutions through ordinary user-program build and execution paths. Use those same paths for generated programs; no test-only generator, interpreter or check-only scoring. Execute compiled programs against expected outputs. Rust needs no added dependency; TML needs no new language feature.
5. **RECOMMENDATION:** Keep sources, logs, build products and caches inside project folder. Configure subprocess scratch paths there; do not use OS temporary directories, worktrees or repository copies. Build compiler only through `scripts\build.bat`. Cap total experiment at one hour, with fifteen minutes reserved for fixture validation and remaining time for runs and scoring.
6. **RECOMMENDATION:** If reference validation or environment setup exhausts preparation budget, report infeasible pilot. Do not replace failed tasks after observing model outcomes. If external service interruption prevents matched completion, report incomplete trial rather than vehicle verdict.

**RECOMMENDATION — Score:** Primary score counts final programs passing all independent hidden checks without weakened specifications or changed tests. Record accepted-but-wrong programs, compiler failures, model failures and timeouts separately; count each unsuccessful run against its arm. Secondary score compares elapsed completion time on pairs both arms solve.

**HYPOTHESIS — Prediction:** TML achieves at least one additional verified success across eight matched pairs. Net advantage of zero or less proves prediction wrong for pilot.

**RECOMMENDATION — “Stop language”:** With validated fixtures and complete trial, TML achieves no more successes than Rust and has no lower median completion time on jointly solved pairs. If no pair is jointly solved, latency supplies no rescue. Recommend stopping active language investment; owner may authorize independent replication before committing longer-term direction.

**RECOMMENDATION — “Continue, narrowed”:** TML achieves at least one additional verified success. Admit replication and acceptance-blocking repairs only, not feature restart. Equal success with lower TML latency is inconclusive about language need; inspect whether tooling alone explains gain.

**RECOMMENDATION — Gateway transmission:** Not acceptable under current literal “nothing leaves machine” constraint. Prior authorization to send repository documents does not clearly authorize sending task programs. Obtain explicit owner permission covering task source, prompts, diagnostics, and outputs before using a remote gateway. Send no secrets or unrelated repository content. Without that exception or confirmed local inference, run only fixture validation; report model experiment blocked.

## 6. Order of work

**FACT —** Reported base includes nondeterministic results, memory defects and conflicting layout behavior (Attachment 3, P-05, as cited in attached round-1 voices B, C and D). Original facts file is not reproduced here; exact reproduction commands need voice B’s confirmation.

**RECOMMENDATION —** Treat following as ordered bounded work packets, not promised completed fixes within one hour each. Keep `compiler-tml/` frozen; add no runtime C++ unless narrower TML or compiler fix cannot address defect.

1. **RECOMMENDATION:** Record current revision, compiler binary provenance, build flags and generator selected by ordinary user-program commands. Create small acceptance manifest linking reported failures to existing reproducers. If rebuilding, use only `scripts\build.bat`.
2. **RECOMMENDATION:** Reproduce reported freed-memory read in HTTP route table; capture failing input and add ordinary-path regression. Fix ownership or lifetime before touching HTTP throughput. If repair exceeds bounded packet, stop with reproducer and scope.
3. **RECOMMENDATION:** Repeat named nondeterministic compiler case under fixed inputs and flags. Preserve divergent outputs and reduce cause before using affected path as benchmark oracle.
4. **RECOMMENDATION:** Turn reported layout disagreement into minimal production-path round-trip check, then fix shared layout rule responsible. Include expected values, not merely successful compilation. Do not choose generator survivor solely from aggregate coverage.
5. **RECOMMENDATION:** Validate paired repair fixtures and run experiment above once selected acceptance cases pass and gateway permission is settled. Record actual compile, link and execution times; do not infer bottleneck from total latency alone.

## 7. Two votes

**RECOMMENDATION — Vocabulary: FREEZE-AND-TEST.**

**RECOMMENDATION — Stable IDs: LATER.**
