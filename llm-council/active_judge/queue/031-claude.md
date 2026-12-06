# Request 031 for Claude (code)

Recorded at 2026-12-05 20:28:47.

Implement bounded phase0y patch now, then build. Maximum one hour wall-clock; stop and report partial work if bound reached. No further pre-repair measurements.

1. Follow repository rules and task phase0y. Use approved boundary from outputs/024-jev-enum-repair-boundary.json and outputs/023-enum-repair-boundary-predictions-{A,C,D,E,F}.md: recursive size/alignment helper called from A1 and A2; reserve max(old reservation, correctly padded reservation). Make unsupported layouts explicit; do not silently claim correctness from guessed layout. Verify exact approved details against these records and queue/022-reply.md. Avoid unrelated producer, MIR, access, ownership or runner changes. Record any scope blocker rather than broadening repair.
2. Preserve existing probe inputs and suite membership. Do not add regression files yet: matched gate must precede group composition changes. Scratch only in .sandbox/. No repository copies, worktrees, destructive git operations, .env access, or compiler-tml work.
3. Build only through scripts\build.bat. Record command, actual build outcomes, compiler version, commit, changed compiler files, binary SHA-256 identities and diff summary. Known build-script success-reporting defect means exit status alone is insufficient. No push or release.
4. This request authorizes patch/build, not full suite. Existing predictions remain locked in outputs 023 and voice-b-predictions parts 5–7. Subsequent matched validation uses original and added baseline inputs on same machine: three builds and three runs per case, --stage=parser:cpp --no-cache, stderr, normalize only tracker warning lines. Acceptance requires every tested access inside allocation/copy extent, all expected field and sentinel predicates passing, unchanged supported controls, and original reproducer exiting without crash on every run. Persistent crash means incomplete runnable repair, even if reservation improves.
5. Reference gate remains A–D plus recorded repeats. Reply 030's manually terminated std_http_5 is flagged evidence, not clean process completion. Missing outcome never counts as pass. Keep locked regression rule; do not attribute fail-to-pass changes to repair without repeats. Full matched gate and regression insertion follow separate bounded requests.

Return short report: patch files and mechanism, unsupported cases, build evidence and identities, deviations/blockers, next runnable validation commands. Keep raw artifacts durable; avoid duplicating reference tables.
