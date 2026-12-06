**RECOMMENDATION:** Repair Windows `Process` drain locally. Use bounded, fair read rounds inside `drain_pipes()`, then make coordinator poll again without sleeping only after recent drain activity. This can remove reproduced pipe-backpressure code-99 endings while keeping capture and exit handling, but cannot fix genuine hangs because stored coordinator timeout is never enforced.

**FACT** (`20-how-the-runner-reads-a-test-program-2026-12-06.md`, §3, §5): Current Windows drain does one `PeekNamedPipe` plus one `ReadFile` per pipe. Coordinator calls three drains per process, then sleeps `5 ms`; measured sleeps commonly last `15.6 ms`. Stored process timeout never runs during active coordinator polling.

**FACT** (`file 20`, §6): Same noisy executable had no code-99 endings with dedicated reader threads, no-wait. Real runner showed time-limit text in `20/30` trials. This is direct evidence that prompt pipe service can remove reproduced false time-limit endings.

**HYPOTHESIS:** Full available-data draining per pipe, bounded per visit, will match no-wait reader outcome for `std_intern.exe`. It should prevent writer blockage long enough for in-EXE watchdog to misfire.

## Preferred repair: bounded fair local drain plus activity-aware polling

**RECOMMENDATION:** Change Windows `Process::drain_pipes()` semantics from “one read per pipe” to:

1. Poll stdout and stderr.
2. Read at most one fixed quantum from each ready pipe, alternating first pipe between visits or rounds.
3. Repeat round while both:
   - prior round made progress;
   - per-call byte/read budget remains.
4. Return bytes drained, or boolean activity, to caller.
5. Preserve existing buffers. Do not parse JSON during drain.
6. On no activity across whole coordinator pass, retain existing sleep.
7. On activity, immediately begin next fair coordinator pass, but enforce a bounded count of immediate passes before one sleep/yield.

**RECOMMENDATION:** Initial constants for feasibility only:
- Per-pipe read quantum: `4096` bytes.
- Per-`drain_pipes()` budget: `16384` bytes total.
- Immediate active coordinator passes: `4`, then existing sleep/yield if processes remain active.

These are proposed thresholds, not measured facts. They need tuning only if baseline experiment shows failure or CPU starvation.

**Why bounded.** **FACT** (`file 20`, §6): Pipe capacity is `4096` bytes on machine. One full-pipe read lets blocked writer resume. Repeated bounded rounds drain bursts promptly without allowing one forever-noisy pipe to own coordinator thread.

**Why fair.** **HYPOTHESIS:** Draining stdout to empty before stderr can starve stderr when stdout remains continuously writable. Per-pipe quantum and rotating order prevent one stream from monopolizing a process visit. Per-process coordinator rotation prevents one noisy process from monopolizing all programs.

**Why activity-aware.** **FACT** (`file 20`, §3): Current loop sleeps only when no process ended, even if it drained output. **HYPOTHESIS:** Skipping sleep after meaningful drain removes measured multi-millisecond service gaps that let `std_intern.exe` block repeatedly. Bounded immediate passes prevent continuous-output CPU spin.

**Idle CPU.** **RECOMMENDATION:** Keep existing sleep when no bytes drained and no process ended. Add bounded active-pass limit, then call existing sleep or `std::this_thread::yield()` followed by sleep policy. Do not busy-spin on `PeekNamedPipe`.

**Concurrent noisy processes.** **RECOMMENDATION:** Coordinator must retain round-robin process order. Each process gets bounded service before next process. Do not add an inner “drain this process until empty” loop without byte/time budget. Test with four concurrent saved noisy executables if existing scratch mechanism supports it; dossier says concurrent noisy runner behavior remains unmeasured.

## Why not dedicated pipe-reader threads now

**RECOMMENDATION:** Do not choose dedicated reader threads for first repair.

**FACT** (`file 20`, §6): Dedicated reader threads gave `0/30` code-99 endings for intern executable. They are strongest candidate for prompt capture.

**HYPOTHESIS:** They add more shutdown and lifetime risk than bounded polling:
- Two readers per `Process` need thread creation, synchronization, buffer locking, error propagation, and joins.
- `Process` has non-test callers in pipeline and query code. Thread lifecycle changes affect them too.
- Child or descendant processes can inherit write handles. A reader blocked awaiting EOF may not finish after direct child exits.
- Existing final blocking drain already waits for every write-handle holder to close. Thread joins can reproduce same wait in harder-to-debug form.

**FACT** (`file 20`, §1, §3): `Process` has pipeline, query, unified-mode, and normal coordinator callers. After process exit, current code drains each pipe to EOF with blocking reads; EOF requires every write-end holder to close.

**RECOMMENDATION:** Keep existing post-exit final drain behavior in first patch. It preserves current complete-capture semantics. Do not claim “complete capture” means prompt completion when inherited writers remain alive; current semantics can block in that case too.

**Evidence changing position:** Choose dedicated readers only if bounded fair polling still reproduces code-99 endings under unchanged executable trials, while reader-thread prototype removes them without regressions in exit status, complete output, and inherited-handle shutdown tests.

## Other local approaches

**RECOMMENDATION:** Reject one unbounded `while (PeekNamedPipe(...)) ReadFile(...)` loop. It likely fixes pipe filling but can never return under continuous writer output, starving stderr, other processes, completion processing, coverage handling, and new launches.

**RECOMMENDATION:** Reject reducing sleep alone. **FACT** (`file 20`, §6): Exact `1 ms` imitation had no code-99 endings, but Windows `Sleep(5)` measured much longer than request. Sleep-only remains scheduler-dependent and still drains only limited data per pass.

**RECOMMENDATION:** Reject changing pipe size as primary repair. **EXTERNAL (unverified):** `CreatePipe` requested size can be advisory and system-dependent on Windows. Voice B must check actual Windows behavior and whether larger buffers alter reproducibility. Bigger pipe delays blockage; it does not provide fairness or prompt draining.

**RECOMMENDATION:** Do not add coordinator timeout, watchdog, groups, enum changes, or execution engine work. **FACT** (`file 20`, §5): Coordinator deadline defect is separate; this repair cannot detect or terminate genuine hangs.

## Shutdown, final output, exit status

**RECOMMENDATION:** Preserve order:
1. During running state: bounded nonblocking drain only.
2. Detect process signaled.
3. Record exit code.
4. Final drain to EOF using existing semantics.
5. Return accumulated stdout/stderr unchanged.

**FACT** (`file 20`, §3): Existing code already records exit code, then final-drains to EOF. Coordinator parses stdout only after program exit.

**HYPOTHESIS:** This scope preserves JSON capture and exit status because it changes only cadence and read chunking, not buffers, parsing, process creation, job ownership, or result classification.

**RECOMMENDATION:** Add explicit instrumentation only in temporary local feasibility patch or existing debug logging path if one exists; do not leave warning suppression or noisy permanent logs. Needed raw metrics: process ID or test executable, bytes read per stdout/stderr visit, active-pass count, sleep count/duration, exit code, elapsed wall time, and final captured byte counts.

## Cheapest discriminating validation

**RECOMMENDATION:** First establish unchanged-executable baseline before build. Use saved `std_intern.exe`, saved `std_msgpack.exe`, and saved cache/result files already permitted in `.sandbox/`; restore same files before each trial. Run real runner against cached failure path, without compilation.

**FACT** (`file 20`, §7): DLL CRC cache invalidation deletes cached test programs after runner rebuild. Saved single-file copies and `tests.json` exist in scratch; restoring saved files permits unchanged-executable trials. Real cached intern trials ran about three seconds each.

**RECOMMENDATION:** Baseline protocol, then patched protocol:
1. Run `std_intern.exe` through real runner for `30` trials, unchanged executable each time.
2. Record code-99/time-limit-text count, pass/fail result, wall time, final stderr bytes if observable.
3. Run `std_msgpack.exe` for `20` trials. Record exit code/result and whether crash stderr remains captured.
4. Run four concurrent intern instances for `20` trials, if existing runner invocation and scratch files permit without copying repository files.
5. Build once with `scripts\build.bat`; no alternate tree, no copied repository, no compiler-tml changes.
6. Repeat same restored-executable trials after rebuild.
7. Run one existing small buildable C++ target, if it can exercise `Process`; do not depend on broken `tml_tests`.

**FACT** (`file 20`, §8): Existing Process unit tests are in broken large `tml_tests`; none cover large output. Three small C++ targets build through `scripts\build.bat --tests --target <name>`.

**RECOMMENDATION:** Add focused regression coverage in one small buildable C++ target, not `tml_tests`. Test program should emit more than measured pipe capacity to both stdout and stderr, exit with nonzero chosen code, and verify:
- complete byte counts or exact sentinel first/last lines;
- exit code unchanged;
- `is_done()` plus final drain returns both streams;
- no deadlock under concurrent processes.

Use existing test target/file structure only; no new directories. This tests `Process` directly, same path used by coordinator. It does not prove coordinator scheduling; retained-executable real-runner trial does that.

## Decision thresholds and prediction

**RECOMMENDATION:** Prediction after bounded fair drain plus active polling: `0/30` intern trials show code-99/time-limit text, with complete final stderr matching unchanged executable reference capture; `0/20` msgpack trials lose crash stderr or change exit outcome; `0/20` four-way trials show code-99. These are decision thresholds, not facts.

**RECOMMENDATION:** Treat any code-99 intern result as failure of chosen constants or design. Treat any missing sentinel/output-byte mismatch, changed exit status, blocked shutdown, or sustained idle busy-loop as correctness failure.

**RECOMMENDATION:** If only concurrent trials fail, increase fairness across processes before increasing drain budget. If single-process trials fail despite activity polling, prototype dedicated readers as bounded comparison. If final drain blocks because inherited write handles remain open, classify separately from backpressure; do not weaken complete-capture behavior without owner decision.

**Evidence changing position:** Measured patched real-runner results showing zero false code-99 endings, preserved msgpack crash capture, and fair four-way behavior support bounded polling. Any reproducible failure against unchanged executables moves choice toward dedicated readers or exposes a cause outside drain cadence.
