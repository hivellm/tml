Position: retained W0 should not be accepted as production patch yet. It can be validated as pacing-only change against same-machine old-rule baseline, then cleaned into isolated patch only if locked gates stay unchanged and concurrency, byte capture, outcome, and limit gates pass. G-217 remains open baseline defect and must be recorded as defect, never as correct W0 outcome.

## Reading chosen

“Retained W0” means progress-aware pacing with quiet window 0 in `testing_poll_pacer.hpp`, selected today only by `TML_EXPERIMENT_POLL_ARM`; production default remains old rule. FACT: file 23, §6 says no build exists whose default is W0 and no build exists without switch and trace. “Concurrent coordinator execution” means real runner loop in `testing_coordinator.cpp`, not only C++ `Process` fixture. FACT: file 23, §3 says C++ fixtures run eight children but do not go through runner loop.

## Smallest separating experiment

Run one same-machine A/B protocol, no execution yet.

Arm OLD: binaries of record, v0.3.96 without runner change. FACT: file 23, §6.  
Arm W0: experimental build with `TML_EXPERIMENT_POLL_ARM=W0`.  
Keep `tests.json` set aside during fixture runs and restore after. FACT: file 23, §7 says runner starts program found on disk without building when no result file is present; file 23, §7 also says mismatched result file makes runner delete listed programs.

Identical inputs: same fixture binaries, same command selection, same machine, same `.sandbox/` scratch, same environment except arm variable, same build through `scripts\build.bat`. No enum or library repair, no warning suppression, no limit changes, no watchdog redesign, no handle repair, no commits, no pushes.

Use three permanent regression fixtures and one synthetic coordinator fixture.

1. Warning-free permanent fixture: TML tests emit fixed literal non-event `print`/`println` lines plus normal result events. No `log::warn`, no string `+` in loop, no `--no-check-leaks`, no tracker disable, no output suppression. FACT: file 23, §1 says invalid-free warnings come from `TML_DEBUG_MEMORY` tracker, enabled by leak check, and burst builds one text per line; file 23, §1 says nothing calls `tml_mem_track_set_test_context`, so warning text stays `test=unknown`. HYPOTHESIS: literal output does not trigger tracker invalid frees. FACT: file 23, §2 marks literal `println` allocation and C pipe buffering as not measured. If warnings appear, stop; classify as tracker or codegen issue, not W0 failure.

2. Quiet permanent fixture: tests emit only result events, no payload lines. Used to detect starvation or lost events under W0.

3. Limit permanent fixture: retain silent control that never ends and is ended by limit. FACT: file 23, §2 measured silent control stdout always 264 bytes with one hash and stderr always 73 bytes with different hash each run. Used for genuine limit detection.

4. Synthetic coordinator fixture, not production acceptance: select enough suites/files so runner has more than one program available, using `--run-all`, repeated `--filter` or `--suite`, and `--no-suite` where useful. FACT: file 23, §3 says default is one program per suite up to 25 files, `--no-suite` gives one program per file, repeated filters/suites can select several programs. FACT: file 23, G-216 says exact one, two, or four alive cannot be requested; maximum follows from selection up to 8. Therefore overlap is required evidence, but non-occurrence makes concurrency gate inconclusive rather than passed.

Independent byte oracle and outcome oracle must live outside coordinator classification, in `.sandbox/` analysis only. Byte oracle compares deterministic non-event stdout bytes, byte count, hash, first/last bytes, and trailing bytes after process end. Outcome oracle parses result events, timeouts, crashes, exit status, and requeues independently. FACT: file 23, §5 says exit status is examined only when at least one test lacks result event; file 23, §5 says when every test has result event status changes nothing. FACT: file 23, §5 says reads after end returned 0 bytes in 242 traced runs and `wait` returned no stdout. Do not assume post-end bytes must always be zero; gate them explicitly.

For exact output capture, separate duration-bearing event bytes from deterministic payload bytes. FACT: file 23, §2 measured stdout length and hash vary even when stderr length stays fixed; inferred variation is time, address, and duration. Therefore byte gate must require exact equality for deterministic non-event payload and trailing bytes, while outcome gate compares parsed events with durations masked. A claim that whole stdout is byte-identical across arms would be false by existing measurement.

## Concurrent proof and required cases

Add experimental trace fields only: absolute start time, absolute end time, monotonic start, monotonic end, and pass markers for start/read/wait. FACT: file 23, §4 says current trace records duration from start to end, bytes, hashes, gaps, reads, and post-end reads, but no instant of start or end on shared clock; overlap cannot be read directly. Overlap proof condition: for child pair i,j, record `start_i < end_j` and `start_j < end_i`. Without this, “concurrent coordinator” remains unproven.

Required outcome matrix:

- Noisy child: deterministic literal payload, complete result events, exit 0.
- Quiet child: no payload, complete result events, exit 0.
- Nonzero before complete events: child exits nonzero after partial or no result events. Expect crash or timeout path where no event exists. FACT: file 23, §5 maps abnormal end to timeout status 99/timeout flag or crash only when results are missing.
- Nonzero after complete result events: child reports every test passed, then exits nonzero. This is G-217 probe. FACT: file 23, G-217 says this status is ignored once every test has reported and is not reproduced in kept runs. Old arm and W0 arm may both count pass; oracle must label both “known defect G-217”, not “correct outcome”. This defect must not justify unrelated repair inside W0 scope.
- Limit child: never ends, must be ended by limit. Expect timeout classification, no false crash, no premature kill, no lost already-reported events.
- Trailing bytes probe: deterministic payload ends with known final line and no newline ambiguity; post-end stdout from `wait` must be zero or explicitly counted. FACT: file 23, §5 says stdout returned by `wait` is not appended, stderr is appended; reads after end returned zero in kept traces. Gate: any post-end stdout byte is capture risk; any post-end stderr byte must be classified as appended trailing stderr, not silently mixed into result parsing.

## Recommended metrics, repetitions, thresholds

These are recommendations, not measured facts.

Repetitions: 30 runs per arm on same machine, same binaries, same fixtures, randomized order fixed across arms, plus 5 warm-up runs discarded. Prior runs counted 270 total with one alive each and 242 traced ended programs; those are history, not target. FACT: file 23, §3 and §5.

Thresholds:

- Deterministic non-event stdout byte equality: 30/30 per fixture within each arm; OLD vs W0 equal after duration masking.
- stderr warning count for warning-free fixture: 0 invalid-free lines, 0 `log::warn` lines, tracker enabled. Any warning invalidates “warning-free” claim.
- Parsed event loss: 0 missing result events for complete fixtures in both arms.
- Misclassification: 0 unexplained differences. G-217 post-complete nonzero difference is allowed only as pre-registered known defect with identical OLD/W0 behavior.
- Nonzero before complete events: OLD and W0 classifications identical 30/30; any W0 change fails pacing-only claim.
- Genuine limit: timeout detected 30/30; false-positive timeout in quiet/noisy complete fixtures 0; post-end stdout bytes 0; post-end stderr bytes either 0 or exactly explained and identical across arms.
- Overlap: at least one proven overlapping child pair in at least 25 of 30 concurrent selection runs. Fewer means concurrency evidence insufficient, not W0 pass.
- Pacing harm: report sleeps, yields, passes, longest gap, largest read, loop time, processor time, cycles. FACT: file 23, §4 says trace already records these. No fixed threshold yet; lock forecast later. Gate now: W0 must not increase missed events, post-end bytes, timeout errors, or misclassifications.
- Existing locked gates: unchanged. W0 experiment must not alter test selection semantics, result contract, exit-status contract, enum acceptance, tracker defaults, or warning behavior.

## Code scope

Keep code change bounded to existing experimental machinery:

- `compiler/include/testing/testing_poll_pacer.hpp`: retain old rule and W0 only; remove W2 if not needed for this gate; keep counters experimental.
- `compiler/src/testing/testing_coordinator.cpp`: only trace additions for absolute/monotonic start/end and overlap analysis; no production classification changes.
- `Process::pending_output_bytes()` and `progressed` flag remain only because retained rule reads them. FACT: file 23, §6 says they are part of same change.
- No `compiler-tml/` work. No runtime C/C++ changes. No enum/library repairs. No limit changes. No watchdog redesign. No handle repair.

Permanent regression fixture is normal TML test path with tracker enabled. Synthetic coordinator fixture remains experimental evidence for pacing and overlap and must not become production acceptance by itself. FACT: file 23, §3 separates C++ eight-child fixture from runner loop; same separation must remain explicit.

## Cleanup verification

If gates pass, cleanup must leave no production arm switch and no trace. Remove `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, `<windows.h>` include needed only for trace, trace blocks, experimental counters, and pacer switch. FACT: file 23, §6 lists these as experimental. Make W0 default only after gates pass; otherwise delete candidate or retain without production acceptance.

Verification after cleanup:

1. Build only through `scripts\build.bat`.
2. Search source for `TML_EXPERIMENT_POLL_ARM` and `TML_EXPERIMENT_POLL_TRACE`; expected zero hits outside historical docs.
3. Run warning-free, quiet, limit, and G-217 probe fixtures; expected same gates with W0 as sole rule and no trace output.
4. Confirm no environment variable can alter pacing rule.
5. Confirm production runner has one pacing rule, one output path, and no experimental trace branch.
6. Confirm permanent regression fixture runs on same code path that builds user programs; if synthetic fixture uses special selection or trace, state that and keep it out of acceptance.

## Strongest risk

Strongest risk is concurrency evidence cannot be forced: G-216 says alive count is not settable, prior 270 counted runs had one program alive, and current trace cannot prove overlap from timestamps. Adding timestamps expands experimental machinery and can tempt scope creep into coordinator redesign. That risk is controlled by keeping timestamp fields trace-only, bounding code to listed files, and declaring concurrency gate inconclusive if overlap is not observed.

## Evidence changing position

I would support production W0 if cleaned build passes locked gates, warning-free fixture stays warning-free with tracker enabled, deterministic payload bytes match exactly, post-end bytes stay explained, OLD/W0 differ only in pacing counters, overlap is proven in real runner loop, and G-217 remains explicitly reported as open defect. I would reject production W0 if literal fixture still emits tracker warnings, if stdout capture depends on C buffering outside runner control, if overlap cannot be produced without changing limits or watchdog, or if W0 changes any classification outside pacing counters.

## Testable hypotheses for later forecast lock

H1: literal-output fixture produces zero tracker warnings while leak check stays on; falsifier is any `INVALID FREE` line.  
H2: deterministic non-event stdout payload is byte-stable across 30 same-machine runs; falsifier is any hash/length change after duration masking.  
H3: W0 changes only sleeps/yields/pass timing, not events, bytes, timeouts, crashes, or requeues; falsifier is any classification difference except pre-registered G-217 parity.  
H4: selection of at least eight programs produces proven overlap in at least 25 of 30 runs; falsifier is fewer overlaps, in which case concurrent claim stays unproven.  
H5: post-end stdout bytes remain zero and post-end stderr bytes remain absent or exactly trailing; falsifier is any unexplained post-end byte.
