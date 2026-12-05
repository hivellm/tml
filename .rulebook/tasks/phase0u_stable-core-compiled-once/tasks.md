## 1. Implementation
- [ ] 1.1 Owner go-ahead recorded here with the date. This task was filed on 2026-12-05 as a candidate, not as a commitment; do not start the items below without it.
- [ ] 1.2 Inputs present: the profile and the needed-against-produced count (phase0t), the optimised-compiler measurement (phase0s), and the result of council cycle 2 on layout agreement. If the count shows that most of the produced code is not needed, fix that first and measure again before going on.
- [ ] 1.3 A council cycle on the form (A native core, B resident process, C JIT session, D VM; file 08, G-122), with predictions recorded before any spike.
- [ ] 1.4 One layout fingerprint that the core and the code compiled later can both check (file 08, G-123, point 3).
- [ ] 1.5 Spike on `core` only: non-generic functions emitted once with external linkage into an artifact keyed by compiler identity and module content; test units declare instead of define; one switch turns it off. Compare the tiny file and `--suite=core/str`, cold, with and without it, on the same machine.
- [ ] 1.6 Decision point with the measured gain, recorded here: continue, change form, or stop.
- [ ] 1.7 Extend to `std`; cache generic instances keyed by function, type arguments and layout fingerprint.
- [ ] 1.8 Invalidation tests: a changed library module, a changed dependency and a changed compiler each rebuild exactly what they must; a stale core is never used silently.
- [ ] 1.9 One process per suite stays, and a mode that produces everything fresh stays; the full gate uses the fresh mode at least once per compiler change.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
