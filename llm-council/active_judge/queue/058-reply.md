# Reply 058 (voice B): feasibility of the Cycle 6 validation; blocker first

Written 2026-12-06 at 05:50; request recorded 05:14:22. Read-only: nothing edited in code, built or run. Read: plan 12, decision 11, file 23, outputs 056 and 057 (A, C, D, E, F), and the code cited. Source excerpts: `llm-council/bench/2026-12-06-cycle6-feasibility.md` (§N below). Runnable protocol: `llm-council/bench/2026-12-06-cycle6-protocol-proposal.md`. Predictions: part 22 (207 to 225) of `llm-council/bench/2026-12-05-voice-b-predictions.md`, recorded 05:44, before any execution. New findings G-218 to G-220: `docs/analysis/general-review-2026-12/24-found-while-planning-the-concurrent-check-2026-12-06.md`.

## 1. Cheapest executable path: the G-217 blocker through the real runner

- FACT (§1). Whole-file run: the status is read only if `abnormal_end && resolved < tests` (coordinator 631-633). One-test run: only inside `if (!got_event)` (759-785). Exit 0 with no event at all passes every test, duration 0 (676-681, 780-784): **G-220**. So a passing control proves its events were parsed only if the report shows the event's own duration; a design that checks pass/fail alone cannot tell a lost stream from a pass.
- FACT (§2). A child receives only `--run-all` or `--test-index=N` (353-357) and the same `PATH` (384-412). A selection pattern is a substring of the file path (85-103); with `--no-suite` a program is named `key_<test name>` (discovery 230); with `tests.json` parked, `build/debug/cache/tests/<name>.exe` is started unbuilt ("exe found on disk", 1363-1372; 270 runs in Cycle 5). A child can therefore know its role only from its own file name.
- FACT (§3). The fixture program imports only KERNEL32 and ntdll (measured). Unchanged, a copy started with `--run-all` would run its own gtest cases and, ending with 0, count as a pass (INFERRED, via G-220). RECOMMENDATION: about 60 lines in `testing_process_drain_test.cpp` `main`, before `InitGoogleTest`: a role chosen by the file name (`..._c6_<role>.exe`), fixed bytes via `WriteFile`, a fixed status; unknown role or mode: a marker on standard error and exit 97. No runtime, library, compiler or cache replacement: new copies under new names in the cache folder, one placeholder `.test.tml` per role in the existing folder `compiler/tests/runner_output_burst/`, both removed after the stage; any build of a placeholder overwrites its copy and stops the run.
- Grammar (FACT §4): the dispatcher's own formats, CR LF as in the pipe; the `--test-index` path writes `test_start` and `test_pass` only (dispatcher 358-441).
- Roles (protocol §1.2), each with correct outcome / code-predicted outcome: `g217_ok` complete events, exit 0: pass / pass with duration 1000. `g217_exit3` same bytes, exit 3: not a pass / pass (G-217). `retry_ok`: whole-file run writes `suite_start`, exit 3; re-run writes start and pass, exit 0: pass / re-queued once (658-662), pass. `retry_exit3` the same with exit 3 on the re-run: not a pass / pass (G-217, one-test path). `silent_exit0`: not a pass / pass, duration 0 (G-220). `unresolved_exit3`: crash / crash with "[X003] CRASH: " + the exact standard error (634-656). Both classification paths are covered.
- Capture (B1): the JSON report gives passed, duration and the crash text exactly; the `x1` trace gives raw status, class, re-queue, byte counts and FNV. FNV against the oracle is a diagnostic; the byte verdict waits for the export of stage C.
- Commands, identities, restoration: protocol §1.3 and §1.4. Arms O x3, then old/W0 x3 interleaved on `x1`; nine runs, six programs each; no compiler build, one fixtures build of about 35 s.

## 2. Old arm against the original pacing

FACT (§5). HEAD 680-681: `if (!any_done && !running.empty()) sleep_for(5ms)`. `x1` 888-890 with pacer 68-77, 92-93, 111-113: unset or `old` gives `any_ended ? None : Sleep`, the same 5 ms; `note_launch` does nothing for it. Differences: one `pending_output_bytes()` call per running program per pass (870-874), counters, and the trace (present in both arms). RECOMMENDATION: same-binary old/W0 is the causal pair; O stays a three-run compatibility reference for classification only.

## 3. Literal `println`, without assuming allocation freedom

FACT (§6): `println` is `printf("%s\n")` (essential.c 374-381), suppressed only through `tml_set_output_suppressed`, named outside the runtime only as an export flag for dynamic libraries (object_compiler 905). Literals are not heap producers; nothing registers them for freeing. HYPOTHESIS: zero tracker lines. RECOMMENDATION (protocol §2): one test, 100 rounds of ten distinct 98-character literals (1,000 lines, 100,000 bytes); built once; three direct runs, both pipes read by threads; pass only with exit 0, 0 bytes of standard error, and standard output equal to an oracle written from the source except the two `duration_us` numbers. Any byte of standard error stops the design; nothing is suppressed or repaired.

## 4. Watchdog route and existing evidence of a genuine end

FACT (§7): the only writer of the limit text is essential.c 1274, then the program ends itself with 99; `opts.timeout` (358-379) is used only by argument-less `wait()` (process 133-134), and the coordinator calls `wait(100 ms)` after the end (510): no deadline (G-200). 99 also comes from an invalid index: classification evidence only. Existing evidence with no edit: (a) the child's standard error is exactly the watchdog line (73 bytes in 31 of 31 silent-control runs); (b) its start event without a result; (c) status 99; (d) runner lifetime of at least 100 ms. Also FACT: in a one-test run an end with 99 is reported as a crash, not a time-limit ending (768-779).

## 5. Concurrency: export, confirmed-live, overlap

- FACT (§8): buffers are final at 519-531 (after the last reads and the stderr of `wait`); the trace already flushes a line per program inside the loop (865). RECOMMENDATION: copy both buffers there, write them after the loop (one file per run); identical in both arms.
- FACT (§9): `is_done()` false means not ended at the `WaitForSingleObject` inside the call (367). A process alive at q was alive throughout [creation, q]. Conservative interval: [stamp after `Process::launch` returns, stamp before the last `is_done()` that returned false]; the true call only bounds the end from above. Pairwise overlap: max(starts) <= min(ends). Delivery brackets inside the overlap show draining, not write time. Use `steady_clock` (the coordinator's clock is `high_resolution_clock`, line 59).
- HYPOTHESIS: noisy/quiet overlap and draining are provable within scope: trace-only additions (about 100 lines), one compiler build, no change to reads, waits, pacer or classification (protocol §3).
- FACT (G-219): nothing is read until every program of a pass has started (344-461, reading at 472), about 9 ms each; order follows suite names, so the TML burst child goes last.

## 6. Cleaned build: observation route and gap

FACT (§10): after cleanup only the report remains: per test passed, duration, error text; the crash text carries the whole standard error; the 99 text of a whole-file run is fixed. `--verbose` touches only compile settings (1033, 1549). **Raw-capture gap, flagged**: on `x3` nothing shows non-event standard output, the standard error of passing, failing or 99 programs, the status of programs whose tests all reported, passes, sleeps or thread time. "raw exit0 and 59820 stderr bytes", "stderr byte counts not below A", "silent passes/second" and the CPU gate (no A in `x3`) cannot be re-measured as worded; "raw99" is readable from the text. No replacement proposed; recording the gap or authorising a permanent observation is the judge's or owner's decision.

## 7. Locked gates (quoted with sources in §11)

052 lines 64, 66, 68, 70; decision 11 line 49; plan 12 lines 31, 33, 35, 45; the compiled state's decided rules. Kept as they are; no relaxed replacement proposed.

## 8. Costs (each experiment within one hour)

B1: agent preparation 30 to 60 min; fixtures build 35 s; execution about 15 min. B2: agent 10 min; one setup build and three direct runs about 5 min. C: agent 40 to 60 min; compiler build 40 s; 20 batch runs and 10 single runs per arm, about 20 to 30 min. D: agent about 30 min; builds about 75 s; checks about 25 min.

## 9. Recommendation: blocker first, not the full matrix

RECOMMENDATION: one request for B1 plus the B2 smoke. If B1 shows G-217 in O and both arms (prediction 207, 93%), the current contract blocks production acceptance, and this cycle may neither repair G-217 nor narrow the contract: record the exact blocker and the missing decision (plan 12, line 45). Stage C then buys retention evidence only (the first concurrent coverage of the candidate); run it if the judge wants that, not to reach acceptance. Stage D only after a decision that makes acceptance possible. The full matrix at once would spend about two hours on a question B1 decides in fifteen minutes.

Dissent kept: E's view that G-217 need not block a pacing-only patch is a contract change, not available here. A and F's start-to-detection overlap is unsound (§5). The genuine-limit child must be a TML test with its own watchdog: no coordinator limit exists.
