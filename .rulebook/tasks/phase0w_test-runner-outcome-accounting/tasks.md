## 1. Implementation
- [ ] 1.1 Facts for the voices written (a review file on how the runner turns a program's end into outcomes, the report and its own exit status; no proposal in it) and Cycle 7 opened with the judge
- [ ] 1.2 Proposals of the voices and one cross-critique; adversarial code review by voice B: exit-status collection, missing outcomes, report propagation, retry semantics, the feasible patch boundary and the cost of the tests
- [ ] 1.3 Protocol locked before any code: baseline, fixture programs and inputs, repetitions, expected outcome of every role, retry accounting, report fields, the runner's own exit status, stop rules; predictions of every voice recorded
- [ ] 1.4 The runner change: no pass for a missing outcome or an abnormal end; reported results kept with the abnormal end visible; the real exit status in the report (G-217, G-220, G-221); W0 pacing untouched
- [ ] 1.5 Permanent regression coverage of the repaired accounting
- [ ] 1.6 Matched runs of the unchanged and the changed runner on the same machine, fixture programs and pacing arm: raw status, parsed outcomes, report fields and the command's exit status recorded apart
- [ ] 1.7 Predictions scored; retain, revise or reject decision of the council; synthesis with dissent and limits

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
