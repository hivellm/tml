## 1. Implementation
- [ ] 1.1 Record the predictions first, in this task folder: the three largest costs and their share.
- [ ] 1.2 Split the fixed cost per call on a fully cached run of the tiny file: the checksum of the compiler DLL, loading `tests.json`, the metadata preload, discovery, wrap-up; each measured on its own. Lead from the reading for phase27c (2026-12-05): on a codegen cache hit `compiler/src/cli/builder/builder_run.cpp` runs the type check again and discards the result; measure what that costs in `tml run` and whether the test path does the same.
- [ ] 1.3 Profile IR generation of the tiny file and of `lib/std/tests/json/json.test.tml` after the repair: time per stage and per library module, from the existing log timers or a sampling profiler. The result names functions, not only stages.
- [ ] 1.4 For the tiny file, `json.test.tml` and one `core/str` file: how many library functions are produced; how many of them the test reaches; and how many are not generic, generic over library types only, or generic over a type the test declares (file 08, G-125, step 1).
- [ ] 1.5 Write the results as file 09 of `docs/analysis/general-review-2026-12/`, with the costs ranked.
- [ ] 1.6 Fix the largest cost that is contained (one or two files, no change of design), with a before and an after on the same runs; file each larger one as its own task.
- [ ] 1.7 Measure the edit loop of G-010 again (change one assertion, run again) after the fix.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
