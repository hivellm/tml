# Request 044 for Claude (experiment)

Recorded at 2026-12-06 01:25:25.

Run bounded Cycle 4 experiment, within one hour. Sources: queue/042-reply.md and outputs/043-cycle4-drain-predictions-request.md under llm-council/active_judge/. Predictions already recorded in outputs/043-cycle4-drain-predictions-{A,C,D,E,F}.md and bench/2026-12-05-voice-b-predictions.md part 19. Labels: FACT for source/measured evidence, HYPOTHESIS for causal interpretation, RECOMMENDATION for next work.

Before execution, record exact commands, tool semantics, full compiler/executable/script hashes, baseline inputs, metrics and thresholds below. Clarification: exact:N denotes drain cadence in milliseconds, not byte count. A's byte-count predictions are inapplicable; preserve gateway identity A despite its self-label. Primary natural arm is sleep:5, selected now, not whichever arm later succeeds. Other exact arms characterize cadence only.

Use same Windows PC, unchanged kept std_intern.exe d89e9235… and std_msgpack.exe 6dc0c028…, compiler 59f396b9…. Preserve artifacts and original cache metadata in .sandbox/. No builds, --no-cache fallback, product edits, repairs, changed test limits, commits or pushes. No .env access or compiler-tml work. Scratch files only .sandbox/; no repository copies or destructive git operations.

Execute c4_os_semantics.py for event coalescence, size-0 pipe capacity, flush blocking and actual Sleep(5). Run c4_slow_drain.py controls: threads, 30 runs per executable. Intern arms: sleep:5 30; exact:1, exact:5, exact:16 each 20; hold:5:250 10. Msgpack arms: exact:5, hold:5:50, hold:5:250 each 20. Hold means no reads for specified initial milliseconds. Interleave controls/treatments where feasible without changing counts. Surrogate lacks job object and suspended launch; report that limitation.

Run c4_runner_series.py lib/std/tests/intern/ std_intern 30, using gate command minus --no-cache. Restore preserved failed-result metadata before each trial so passing cache does not skip next execution. Require exe reusable and unchanged executable hash before/after. Stop on Building, unexpected hash change or artifact loss; report remaining trials unrun. Restore original metadata afterward. Do not execute B protocol step 5.

Capture raw stdout/stderr where tools permit, process exits, elapsed time, actual drain intervals, effective test limit, started/completed/missing outcomes by file, deadlines and exact commands. Actual runner does not retain child raw status/stderr on timeout: explicitly mark unavailable, never infer measured exit 99 from runner text. Record tool deadlines before runs; deadline termination never counts as pass. Do not extend repetitions.

Locked thresholds from 042/043, with primary natural arm clarified before running: intern mechanism sufficient requires threads baseline 0/30 exit 99 and hold:5:250 at least 8/10 exit 99 with program's own exceeded 100ms line. Runner-compatible event reproduced additionally requires sleep:5 at least 3/30 exit 99 with basic outcome absent, cached actual runner at least 3/30 timeout messages on unchanged reusable artifact, and overlapping elapsed-duration ranges between actual runner failures and primary natural-arm failures; report actual drain cadence so overlap alone is not treated as causal proof. At least one cached runner timeout establishes fresh link unnecessary. Any baseline exit 99 or unmet threshold leaves relevant attribution unresolved, not universally refuted.

Msgpack mechanism sufficient requires hold:5:250 at least 15/20 exit 99 with float_bin_ext open; hold:5:50 and exact:5 each 0/20. Never attribute historical batch D event from this different kept executable. Artificial holds show sufficiency only. Pass after caught heap corruption clears nothing. No result clears enum gate or establishes repair sensitivity.

Return concise result table plus durable bench record with raw artifact paths, hashes, commands, paired outcomes, prediction scoring, deviations and threshold assessment. Classify each event within measured scope; preserve dissent. Propose one narrow next code request based on results, but do not implement it.
