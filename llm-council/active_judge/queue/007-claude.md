# Request 007 for Claude (code)

Recorded at 2026-12-05 03:19:07.

Implement bounded workspace manifest parser repair supported by G-080 and E1. Sources: docs/analysis/general-review-2026-12/05-workspace-discovery-regression.md; llm-council/bench/2026-12-05-e1-results.md. Jev chose native_repair_first; this authorizes narrow reversible fix, not architecture changes.

Keep work within one hour wall-clock. Follow repository rules: scratch only .sandbox/, no destructive git operations or branch switching, compiler builds only through scripts\build.bat, compiler-tml/ frozen, never read .env. Preserve unrelated edits.

Fix parser handling of consecutive comments in package sections, rather than rearranging manifest comments as permanent workaround. Add focused regression coverage using existing harness where feasible: original manifest formatting must populate workspace registry; consecutive comments, blank lines and section boundaries must not lose package entries. Keep cache content invalidation, code-generator selection, fast-path threshold and suite process isolation unchanged. Do not broaden into CLI flag handling or JIT work.

Validation protocol fixed before execution: baseline is original parser behavior from E1 on same machine and inputs, plus focused pre-fix reproduction if cheap. Measure parser regression outcomes, discovered workspace entries, AST-cache admission/body capture where existing instrumentation permits, and core/str executed/passed counts with identical E1 configuration. Correctness acceptance: regression fixture fails before fix and passes after; original manifest parses without rearrangement; core/str executes and passes all 33 tests in configuration previously repaired by comment relocation; no new failures in focused existing parser tests. Any unmet gate means incomplete repair, not success. These are correctness gates, not new speed claims. E1 supports prediction that parser fix restores discovery and coverage; do not claim timings from comment relocation as measured performance of permanent patch.

Report exact changed files, commands, compiler build identity, baseline provenance, regression results, coverage counts and elapsed wall time. Record your correctness prediction before running validation. If build or validation cannot fit budget, stop and report exact missing gate; do not launch full test run or use unknown test flags. Leave narrowly scoped changes for review, with no commit or publication.
