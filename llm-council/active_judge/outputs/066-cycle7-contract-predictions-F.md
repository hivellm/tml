I support bounded runner repair, with `--unified` explicit exclusion. Protocol has one blocking oracle error: E7a hard-codes killed/not-run split for eight execution slots, though protocol permits fewer slots.

**FACT** `execute_suites_parallel` is shared by normal runs, coverage, and per-file link fallback. `--unified` is separate, off by default, unused by gates, and has known accounting defects. [feasibility §5, G-226]

**RECOMMENDATION** Scope Cycle 7 to normal coordinator path, reporters, cache predicate, command exit, finalizer, and tests. Defer `--unified` with tracked exclusion: “not valid for gates or default use until integrated.” Do not refuse option. Do not integrate it now.

**RECOMMENDATION** Keep MCP structured fields as separate follow-up R7. MCP structured mode currently has no exit status and would otherwise expose process-only failure only through parsed failure text. Rebuilding MCP restarts server. [feasibility §6]

**RECOMMENDATION** Exclude `--quiet` fix from this repair. It disables all reporting, and no attached evidence makes it part of outcome-accounting seam. [feasibility §9]

**FACT** Runner-library rebuild changes `tml_compiler.dll`, which participates in cache `compiler_hash`; first patched run invalidates old executable cache entries. [feasibility §2]

**RECOMMENDATION** Keep status-1 exception exactly as proposed: status `1` is non-abnormal only when attempt accepted at least one fail line and every required file has an outcome. This prevents ordinary complete test failure from becoming both file failure and process failure. It must not excuse status `1` with missing required outcomes.

**FACT** Existing retry trigger is whole-file only, any nonzero status, at most one retry; one-file path does not requeue. [feasibility §3 item 5]

**RECOMMENDATION** Keep retry trigger unchanged, including status `1`. This means ordinary failing whole-file program may still receive existing isolation retry. Keep fail-fast triggers unchanged: missing result now counts as failed, so existing `failed > 0` stop catches it; process-only abnormal attempt with passed files does not newly stop run. [feasibility §8]

## Protocol correction required before execution

**RECOMMENDATION** Replace E7a oracle’s fixed “seven killed, one never launched” with this validity rule:

> Let `C = min(8, hardware_threads)` as recorded by driver before run. If failing program is launched and fail-fast stop occurs after its failure, expect exactly `C - 1` slow programs with killed attempts and exactly `8 - (C - 1)` slow programs marked not run. Every slow suite has `test_count = 1`, no successful cache entry, and no passing disposition in E7a.

If launch trace proves a different actual concurrency cap, use trace-derived launched slots: each launched slow program must have killed attempt; each unlaunched slow program must be not run; total is eight.

**FACT** Protocol allows at most `min(8, hardware threads)` concurrent programs, but E7a oracle states seven killed and one never launched only for eight threads. [protocol §3 E7, §4 E7a]

**HYPOTHESIS** Without correction, E7a can reject correct P on machines with fewer than eight usable slots. This is protocol-invalidity, not repair failure.

**RECOMMENDATION** Do not loosen any acceptance gate. This correction changes only E7a oracle from machine-specific split to trace-validated split. It preserves required assertions: all eight selected slow files remain accounted, non-passing, and non-cacheable.

## Forecast, not desired contract

Probabilities mean complete agreement with stated scenario oracle across required observations for one arm after protocol correction. Desired P contract remains 100% agreement.

| Scenario | U forecast | P forecast | Forecast outcome |
|---|---:|---:|---|
| E1 | **HYPOTHESIS** 90% | **HYPOTHESIS** 70% | U reproduces five passed, one crash, exit 1. P records four passes, one missing result, one crash, five PF, exit 1. |
| E2 | **HYPOTHESIS** 85% | **HYPOTHESIS** 75% | U exits 0 despite nonzero runner statuses. P has four passes, one missing result, four PF, exit 1. |
| E3 | **HYPOTHESIS** 95% | **HYPOTHESIS** 95% | Both pass cleanly, exit 0; P has zero PF. |
| E4 | **HYPOTHESIS** 85% | **HYPOTHESIS** 80% | U falsely succeeds after clean retry. P preserves passed file but records sticky PF and exits 1. |
| E5 | **HYPOTHESIS** 80% | **HYPOTHESIS** 65% | U gives false passes for silent one-file cases. P gives two missing, ordinary status-1 file failure without PF, one crash, three PF, exit 1. |
| E6 | **HYPOTHESIS** 80% | **HYPOTHESIS** 75% | U leaves second file skipped and exits 0. P marks second file missing, fails, exits 1, and saves no success entry. |
| E7 | **HYPOTHESIS** 75% | **HYPOTHESIS** 60% | U saves empty-success cache entries then skips slow programs. P records killed/not-run files, rejects cache success, then E7b reruns and passes them. |
| E8 | **HYPOTHESIS** 70% | **HYPOTHESIS** 55% | U has known JUnit semantic/count defects. P element counts match XML, no absent/non-passing file appears passed, PF gets `[process]` error cases. |
| E9 | **HYPOTHESIS** 95% | **HYPOTHESIS** 95% | E7a cache hashes differ between arms because runner DLL bytes are hashed. |

**FACT** U E1 classification matched historical behavior in nine of nine prior runs, but proposed E1 must still reproduce it in three of three runs. [protocol §1, §7]

**HYPOTHESIS** Probability P matches every required E1–E9 oracle is 45%. Main risk is report and integration wiring, not pure disposition rules. The most likely concrete mismatch is E7a slot split unless corrected above; after correction, most likely mismatch is JUnit root/suite counts not matching emitted `[process]`, `<failure>`, `<error>`, and `<skipped/>` elements.

**FACT** JUnit writer currently has no in-project reader, and proposed repair changes JUnit counting to derive counts from emitted elements. [feasibility §4, §6]

**HYPOTHESIS** If P produces a status `null` attempt as status `0`, a selected slow file disappears from JSON/JUnit, a suite with PF/missing/not-run saves `all_passed`, or E3 differs beyond additive fields, repair should be rejected as protocol says. [protocol §7]

## Specific status predictions

**HYPOTHESIS** Ordinary complete `fail_exit1` run has file disposition failed, process status `1`, abnormal `false`, PF `0`, command exit `1`. This follows desired exception, not current U behavior.

**HYPOTHESIS** `retry_ok` has passed file after retry, but whole-file status remains nonzero and abnormal; suite remains unsuccessful, cache remains unsuccessful, command exits `1`. Sticky failure must survive clean retry.

**HYPOTHESIS** Normal status `0` with incomplete required outcomes produces missing-result file failure, no new retry, unsuccessful suite/cache, and command exit `1`.

**HYPOTHESIS** Cancellation produces killed attempts with `status: null`; never-launched selected files become not run; neither can create `all_passed`. E7b must execute them rather than use a passed cache entry.

**HYPOTHESIS** P JSON carries attempt records and dispositions; P JUnit represents not-run as `<skipped/>`, file failures as `<failure>`, crashes as `<error>`, and each abnormal attempt as separate `[process]` `<error type="ProcessFailure">`. Command success requires no compile error, no failed, no crashed, no PF, and `passed == total_tests`. [feasibility §4]

## R1 and existing drain tests

**HYPOTHESIS** R1 finalizer unit tests pass three of three with probability 80%, if finalizer owns required-set membership, duplicate-worst disposition, status-1 exception, retry list, and tally predicates.

**HYPOTHESIS** Existing drain tests pass three of three under unchanged W0 pacing with probability 85%. R1 does not change process layer, pacer, watchdog, or dispatcher parsing path. [feasibility §§1, 4]

**FACT** W0 pacing previously changed no B1 role classification across nine runs. [protocol §1]

Evidence changing this position: execution showing `--unified` is used by any gate or user workflow; MCP structured consumers requiring machine-readable process status now; an R1 failure showing finalizer cannot represent existing retry/fail-fast semantics without changing them; or E7 trace proving protocol’s corrected accounting rule cannot distinguish killed from never launched.
