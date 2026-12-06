# Reply 070 (voice B): the saved runs hold a within-run control; one symmetric contrast adds evidence

Review only: nothing run, built or edited for this reply; read-only checks of saved logs, file
sizes and code. Labels: FACT, HYPOTHESIS, EXTERNAL (general knowledge, unverified here),
RECOMMENDATION. The original failures stand whatever follows.

## 1. Answer

- No new run can attribute the failures of 07:46:48 to 07:47:31. Only evidence from that
  window can, and the saved runs hold some that the proposals did not use (section 3).
- One bounded contrast adds evidence beyond the recorded alternation: a replica of the one
  recorded event that sets the window apart (a freshly written 203 MB archive and a never-run
  program image, first run 47 s later), applied to both programs alike (section 6). It tests
  sufficiency and symmetry, never history. About 30 minutes with the record.
- If no outcome of it would change the ruling, nothing warrants running; the decision then
  rests on section 3 and the lock.

## 2. Checks against the saved artifacts (FACT)

- Identities. U = `.sandbox/c7_fixture_before_r1.exe`, 1,968,640 bytes, SHA-256
  `e248d91e8793728c26be165473a95bd0972406d8388d3a387eb8d934703d573a`, equal to the program
  recorded before R1 (07:36:59). P = `build/debug/bin/tml_process_tests.exe`, 2,216,448 bytes,
  `2ede8939d86ad845a0a28b75fcaf5bc6874159a23705647da48e89e846d99b41`, written 07:46:01, the
  program of every run from 07:46:48 (no build after; identity at 07:50:08). The agent's build
  of 07:40 made another program, not recorded, which ran only the 34 contract tests: no child
  process was launched before 07:46:48.
- Commands (Git Bash, project root, no arguments, no filter):
  `TML_EXPERIMENT_POLL_ARM=w0 ./build/debug/bin/tml_process_tests.exe > .sandbox/c7_r1_after_w0_<n>.log 2>&1`,
  three times in one loop; the old rule is the same without the variable; U in the
  alternation is `./.sandbox/c7_fixture_before_r1.exe`. There were no other arguments (D) and no
  filter (A's "exact filter from R1 logs" does not exist).
- Equivalence. Neither R1 build recompiled the process or drain test objects (both build logs
  list only the two new objects, the archive and the link). The 21 shared cases are the same
  object code, run first and in the same order; P's 34 added cases run after them (at most
  1 ms). Child inputs are constants of that object; a B1 role is selected only by a `_c6_`
  file name. Differences: image size and layout, the image's age, U's folder in the alternation.
- Observations available: per-case durations; per drain case the total, passes, sleeps and
  slowest child end; timestamps; and a within-run control: the ten `ProcessTest` cases launch
  `cmd.exe` before the drain cases in every run.
- Sampling: PowerShell CIM `LoadPercentage` works; `typeperf` with English counter names fails
  here (names are localized); `tasklist`. HYPOTHESIS: a 1-second CIM sampler during the runs
  (E) adds load of its own; sample before and after instead.

## 3. What the saved runs already show (FACT)

- `cmd.exe` launches, a system program untouched by R1 and not a new image, were slow in all
  three window runs: single launches 69 to 137 ms in run 1, up to 502 ms in run 2 and 725 ms in
  run 3, against 20 to 44 ms in all ten normal runs; the concurrent-launch case 256 to 457 ms
  against 114 to 171. The slowdown was not confined to P's children.
- Run 4, the same P at 07:47:31 (90 s after it was written; old rule), matched U's old-rule
  baseline: descendant child end 326 ms (U 320), slowest quiet child 139 ms (U 133), `cmd.exe`
  28 to 44 ms. The slowdown had ended 23 s after the last failure while P kept running.
- Intensity was not monotonic: run 2 mildest (passed), run 3 worst (descendant 4,103 ms, quiet
  children up to 959 ms, 22.5 s in all). An effect of first launch fading from run 1 fits
  poorly.
- Load: 77 to 84 % was sampled about 07:48, after the normal run 4; 54 to 66 % around the normal
  alternation and second set. Sampled utilization did not track the slowdown, and 77 to 84 % is
  not a measurement of the window.
- The build wrote `libtml_cli.a` (202,625,222 bytes) at 07:46:00 and P at 07:46:01; the first
  run began 47 s later. With the image's age, this is the only recorded difference between the
  window and the normal runs.
- Corrections to my R1 record: "the slowness sat in the children's own run time" is wrong as
  stated (child end-after-launch includes the launch, and an unrelated program's launches were
  slow too); the first normal run came at 07:47:31, not two minutes later.

## 4. The three questions, kept apart

- Present-condition sensitivity: no U/P difference in the two alternated pairs; P normal in all
  six runs from 07:47:31. More unmanipulated runs (C, F, E's D1) would mostly repeat this.
- Sufficient environmental cause: not shown. Sampled CPU utilization is disfavoured by section
  3; a spin load (A, E) tests CPU contention, and failures it produced would be synthetic, not
  an explanation of the originals.
- Historical attribution: not shown, and no new run can show it. Section 3 rules out a
  persistent P-specific effect (run 4) and shows an effect on an unrelated program inside the
  window; it cannot rule out a transient interaction of P with that window.

## 5. Unsupported claims

- A: the filter "from R1 logs"; a load target "anchored to the failure condition"; "patch
  sensitivity excluded" by equal results under one synthetic load; new ratio cutoffs (0.95 to
  1.10).
- C: the three-case filter changes the sequence (those cases ran after 16 to 20 others) and
  drops the control; first-launch conditions can be approximated without a code change
  (section 6).
- D: "absent historical control": each original run carries one (`cmd.exe`), and run 4 is a
  same-program control.
- E: "minutes after first launch" (the set was P's first 43 s of running); EXTERNAL: the
  Defender event log does not list routine clean scans, so an empty search proves nothing; the
  old rule's 750 to 950 ms is its pacing, the same at 07:37, not a load effect; counting the
  later greens after D2 is automatic gate clearance.
- F: one adjacent discordance as patch evidence; the first set itself holds a pass between two
  failures of the same program.
- B (mine): the R1 record's "three more quiet runs" has no discriminating power; withdrawn.

## 6. Recommended contrast: a symmetric replica of the window (RECOMMENDATION)

- Baseline: U and P as above; full hashes verified first; stop on any mismatch.
- Inputs, per cycle k = 1, 2, 3, written in this order at t0, files only, in `.sandbox/`:
  `c7_rep_<k>.a` = the bytes of `build/debug/lib/libtml_cli.a` plus a 16-byte ASCII tail;
  `c7_rep_u<k>.exe` = U plus a tail; `c7_rep_p<k>.exe` = P plus a tail. The tail changes only
  the content hash (the loader ignores trailing bytes; the program never reads its own file);
  no name holds `_c6_`.
- Schedule: wait 47 s after the last write; then six back-to-back runs with the original
  command (W0, no arguments): cycle 1 U P U P U P; cycle 2 P U P U P U; cycle 3 as cycle 1.
  After each cycle: three CIM samples, a `tasklist` check for stray fixture processes, delete
  the three files. No pause, no rerun, every run reported.
- Metrics per run: exit status; every case's result and duration; the values behind the three
  original assertions; every drain line; the seven `cmd.exe` timings; start and end. Per cycle:
  write times; load before and after, as context only.
- Thresholds: the fixture's own assertions, unchanged. No CPU or ratio cutoff. "Outside every
  normal run recorded today" only describes values.
- Reading, fixed now: (a) symmetric reproduction: in at least 2 cycles, runs of both programs
  fail an original bound or show controls and children outside the normal range; the replica is
  then a sufficient condition and P behaves as U under it; (b) both normal throughout: the
  replica is not sufficient, the freshness branch is weakened, history is unchanged; (c) P only,
  in at least 2 cycles: P-specific sensitivity, R2 waits for a binary-level look; (d) anything
  else: inconclusive. No reading clears the gate or authorizes R2.
- Stop: hash mismatch; a failed write or less than 1 GB free; a run over 120 s (killed); a
  stray fixture process; 40 minutes in all; any build or other test started meanwhile.
- Prediction (voice B, before any execution): (b) 55 %, (a) 30 %, (d) 12 %, (c) 3 %; whenever
  children inflate, the `cmd.exe` controls inflate in the same run: 80 %.

## 7. Limits

The replica sits in `.sandbox/`, not in `build/`; the build's tail step is absent; one copy is
not the build's whole activity. A null result cannot rule out the unknown condition of the
window; a positive one shows sufficiency, not cause.
