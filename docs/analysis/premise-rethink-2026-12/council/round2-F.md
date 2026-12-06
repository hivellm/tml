## 1. What changed

**RECOMMENDATION:** Keep TML as narrow language challenger. Do not treat current syntax as proof.

**Changed by voice C:** **RECOMMENDATION:** First trial must use current production paths, not future effects, contracts, or IDs. C correctly notes hypothetical features cannot test present language value.

**Changed by voice D:** **RECOMMENDATION:** Count compiler failures against TML. Excluding broken-toolchain outcomes would measure ideal TML, not delivered TML. **FACT:** Base has crashes, nondeterminism, memory defects, layout defects, and split generators. (file 03, P-05)

**Changed by voice B:** **RECOMMENDATION:** Test Rust now. Installed `rustc` and `cargo` remove baseline-availability blocker.

**Voice B wrong:** **RECOMMENDATION:** Vocabulary translation before compile does not test current TML user path. It adds test-only semantics or tooling. Trial must compile source model wrote through normal path.

**Voice E wrong:** **RECOMMENDATION:** “Check-only TML” arm is invalid unless same path builds user programs. Simulated fast loop cannot prove production-language advantage.

**Voice C wrong:** **HYPOTHESIS:** Rust tooling can match pieces, but enforced whole-stack authority, contracts, identity, and semantic edits may need language ownership. Voice B must check whether Rust baseline can enforce chosen boundaries without compiler forks or bypasses.

Evidence changing position: repeatable Rust parity or win on matched hidden-test repairs after TML base becomes reliable.

## 2. The vehicle

**RECOMMENDATION:** Keep TML as its own narrow language, only while it proves better verified model repairs than Rust.

**RECOMMENDATION:** Next three months differ materially. TML path repairs production correctness, consolidates one generator, completes honest contracts, then adds stable addressing and narrow authority checks. Rust-tools path instead builds equivalent checker, contract runner, structured interface, and edit service around Rust.

**RECOMMENDATION:** Tell owner to stop language development if two matched trials show TML has no hidden-test-success advantage and no lower median validation-cycle count than Rust, while both use equal budgets.

**FACT:** No cross-language model-writing comparison exists. (file 02, G-041)  
**FACT:** TML base has serious correctness failures and split code generation. (file 03, P-05)

## 3. One premise sentence

**HYPOTHESIS:** On matched repair tasks, TML’s production toolchain yields more hidden-test-correct repairs than Rust within equal tool-call budgets through enforced semantic feedback.

## 4. One admission rule

**RECOMMENDATION:** Admit work only when it names one model task, present reproducible failure, and measured pass/fail threshold.  
**RECOMMENDATION:** It must improve production-path verdict truth, semantic precision, or validation speed.  
**RECOMMENDATION:** It must beat cheaper Rust-tooling, documentation, or defect-fix alternative.  
**RECOMMENDATION:** It ships tests proving supported, rejected, and unsupported cases.  
**RECOMMENDATION:** It cannot displace named acceptance-set repair.

**RECOMMENDATION:** Yes. Same rule applies to all 20 stabilization tasks.

## 5. One first experiment

**RECOMMENDATION:** Run six paired repair tasks: two wrong-output repairs, two cross-definition rename repairs, and two ownership/type/API repairs. Each task must already compile and run in both TML and Rust, with reference repair and hidden behavioral checks prepared before model runs.

**RECOMMENDATION:** Use two arms: current TML production compile-and-test path; Rust `cargo test` path. No translated vocabulary, simulated checker, test-only generator, future contracts, effects, or IDs.

**RECOMMENDATION:** Use same model family, fresh contexts, same task text, visible tests, API notes, tool-call budget, and wall-clock budget. Randomize language order. Run each of six tasks once per language; repeat only if machine-time limit permits.

**RECOMMENDATION:** Score hidden-test-correct repairs. Record tool calls, validation cycles, elapsed time, compiler crashes, unsupported operations, and attempts to weaken tests. Compiler failures count as failures.

**HYPOTHESIS:** TML gets at least one more hidden-test-correct repair than Rust across twelve paired outcomes.

**RECOMMENDATION:** Stop language development if TML gets no more correct repairs than Rust and has no lower median validation-cycle count. Continue, narrowed, if TML gets at least one more correct repair and no worse median cycle count; then repeat on another model family before broader work.

**FACT:** Current base has no measured TML-versus-Rust model trial. (file 02, G-041)  
**FACT:** Rust toolchain exists locally. (round-2 request)  
**FACT:** Smallest TML test first run takes about eight seconds. (file 03, P-05)

**RECOMMENDATION:** Sending small task programs through gateway is acceptable under owner’s existing authorization for repository documents, only if tasks contain no secrets and gateway logging/storage policy is recorded.

## 6. Order of work

1. **RECOMMENDATION:** Define six paired tasks, hidden tests, reference repairs, exact command paths, and result log format.  
2. **RECOMMENDATION:** Run first TML-versus-Rust trial on current production paths.  
3. **RECOMMENDATION:** Make named acceptance set deterministic; fix crashes, memory defects, and layout disagreements blocking those tasks. **FACT:** These defect classes exist. (file 03, P-05)  
4. **RECOMMENDATION:** Select one production LLVM generator by measured acceptance coverage; retire other path from normal user builds after migration. **FACT:** Generators split coverage. (file 03, P-05)  
5. **RECOMMENDATION:** Complete contracts honestly: enforce `post`, cover both supported production paths during transition, and add violated-`pre` and violated-`post` tests. **FACT:** `post` emits no code; contract coverage is incomplete. (file 02, G-040)

## 7. Two votes

**RECOMMENDATION:** Vocabulary: ALIAS. Accept Rust words and current spellings during stabilization; later remove pure synonyms only after migration measurement.

**RECOMMENDATION:** Stable IDs: NOW. Build compiler-owned durable definition identity after production-path correctness work; do not require handwritten source IDs.
