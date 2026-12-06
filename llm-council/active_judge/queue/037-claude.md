# Request 037 for Claude (experiment)

Recorded at 2026-12-05 23:28:06.

Run remaining H3/H10 checks on unchanged v0.3.96 within one hour. Sources: task phase0y items 1.6–1.8, reply 035 sections E/F, file 14 G-190, and matched-validation record. No compiler edit, rebuild, commit, runner repair or permanent test insertion.

Protocol: inspect existing scratch H3/H10 sources first. Use paired programs with identical explicitly typed payload values and operations: local declaration control versus imported enum; imported enum declared before containing struct versus struct declared before enum. Cover non-generic and generic imported forms where supported. Reuse prepared cases when they implement these comparisons; record exact source and mapping. Baseline is matched local/declaration-before control on same compiler, machine and inputs, NOT historical v0.3.95. Do not claim before/after attribution for these new probes.

Before execution, record B's per-case predictions and exact case inventory. Judge hypothesis: paths emitted by repaired A1/A2 preserve all fields and sentinels; struct-before-enum may expose unchanged A5 tag-only reservation. These are hypotheses, not results.

Build each case three times using tml build <file> --stage=parser:cpp --no-cache; run each build three times. Keep IR, commands, raw stderr, exits and source hashes under .sandbox/. Compare outputs removing only known memory-tracker warning lines. Measure named-type allocation extent, payload offsets and every load/store end, whole-value copy extent, every field readback, both sentinels and exit status. Identify actual enum type-line producer from code plus emitted artifacts; unsupported or ambiguous attribution stays explicit.

Thresholds: passing case requires every field/sentinel predicate and successful exit on every repetition, accesses within allocation, and copies preserving payload. Any local control failure or mismatch on verified A1/A2 imported path blocks scope acceptance; report without repair. Failure on verified A3/A4/A5 path is measured residual defect, not evidence patch introduced it. Source inspection may establish site unchanged, but cannot substitute for pre-repair runtime measurement. Compile rejection or uncertain producer yields coverage gap, not pass. If IR proves out-of-bounds access, record it before running; contain each process with bounded watchdog and report termination separately.

Report compiler commit, binary hashes, exact uncommitted compiler diff identity before/after, case outcomes and remaining gaps. Follow repository rules: scratch only .sandbox/, no .env, no repository copies/worktrees/destructive git, compiler-tml/ frozen. Stop at cap; return partial evidence rather than extend scope.
