# Request 053 for Claude (code)

Recorded at 2026-12-06 03:41:20.

Prepare Cycle 5 isolated coordinator repair and validation fixtures. Cap this request at one hour wall-clock; stop with exact artifacts and blockers if unfinished. This request authorizes preparation and builds, not production comparison runs; matched measurement receives separate capped request.

Use exact locked contract in llm-council/active_judge/outputs/052-cycle5-production-predictions-request.md and feasibility details in llm-council/bench/2026-12-06-cycle5-feasibility.md. Independent forecasts are recorded in outputs/052-cycle5-production-predictions-{A,C,D,E,F}.md. Record B's production forecasts before any relevant test execution; do not revise earlier forecasts after seeing results.

Prepare O original baseline and instrumented comparison arms A (old pacing), W0 (skip sleep after progress), W2 (locked quiet window). Implement shared pacing helper and drained-byte accessor, including progress inside is_done(), exactly as locked. Experimental arm selection and tracing must remain removable, not approved permanent public interface. Preserve raw outputs/status and keep helper coverage distinct from actual execute_suites_parallel coverage. Prepare focused regression target and permanent TML output-burst regression specified by contract. No changes to Process::wait(), normal-exit handle lifecycle, final blocking reads, limit thread, limits, enums, libraries, or warning emission.

Before build, preserve original binary/cache artifacts and record hashes using permitted .sandbox storage. Follow cache replay safeguards from contract; do not let changed plugin CRC destroy preserved test programs. Preserve unrelated working-tree edits. Build compiler only through scripts\build.bat; no temporary directories, worktrees, repository copies, destructive git operations, branch switching, commits or pushes. Never read .env; compiler-tml/ remains frozen.

Validation gates remain unchanged: same machine and identical test inputs; O and A each require at least 10/30 time-limit endings; each candidate requires 60/60 raw exit0 with complete outcomes and 59,820 stderr bytes, capture/status fixtures, silent control 10/10, median runner CPU no more than A plus 100 ms, silent polling no more than 1.5 times A, and locked focused-target timing/repetition gates. Full contract controls remaining fixture definitions and revise/reject classifications. Missing results never pass. Heap-corruption-followed passes clear nothing. Prefer W0 if both qualify; no new mid-burst-sleep gate from voice commentary.

Return exact diff, changed-file list, build commands/results and identities, artifact/cache preservation proof, prepared measurement commands, elapsed preparation cost, and any contract ambiguity or blocker. State explicitly which tests were not run. If preparation requires scope expansion, stop rather than improvise. Leave historical events, H12 and enum acceptance unresolved.
