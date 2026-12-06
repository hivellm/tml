# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Prediction phase only; no new critique round. Reply <=10000 characters. Label facts with sources, hypotheses, recommendations. Screen disproved no production claim. Record independent probabilities and expected ranges for baseline reproduction, any code99 in each candidate, capture/status preservation, CPU and silent-polling gates, and overall qualification. Predict separately W0 and W2; explain what result changes preference.

Locked production protocol, recommendation before execution: coordinator execute_suites_parallel only. Process read-only progress accessor includes bytes drained inside is_done(); same accounting in both candidates. No changes to wait(), unified loop, final reads, lifecycle, limits, libraries, enum code or warnings. One experimental binary permits old pacing A, progress-sensitive W0, quiet-window W2=2 ms; identical trace in all three. Experimental switch not approved as permanent feature. O is original binary. Same Windows machine, same cached program bytes, same commands/concurrency. Preserve cache using feasibility section 6; every trial proves no recompile and unchanged executable hashes. Restore original binaries/cache afterward.

Matched interning blocks from feasibility section 9 extended to both candidates: O 10, A 10, W0 20, W2 20, repeated three times; alternate candidate order across blocks. O/A each require >=10/30 time-limit endings. Each candidate requires 0/60 code99, raw exit0 and 59820 stderr bytes throughout. Checksums recorded, not compared across real-program runs because warning addresses vary. Record raw status, classification, bytes/checksums, elapsed duration, coordinator CPU, passes, service gaps, end-handling time. Trace perturbation controlled by O/A reproduction; weak baseline means inconclusive.

Focused regression target uses production Process plus same pacing helper, not altered wait(); explicitly distinguish helper coverage from coordinator coverage. Feasibility section 8 fixtures: 256 KiB stdout/stderr/both; exact tails and exit codes 3/99; unchanged wait timeout checks; finite descendant tail; eight concurrent children, two noisy/six quiet. Timing threshold 600 ms applies only shared coordinator-style polling, never unchanged wait(). Baseline functional cases must pass; candidate target green three times. Add permanent output-burst TML regression through actual coordinator, with output and outcome checked; no reliance on broken library warnings. Missing outcomes never pass.

Silent one-second test under existing internal limit: A and each candidate must yield raw99 and time-limit classification 10/10. MessagePack 10 runs per instrumented arm: never treated as clean pass after heap corruption; candidate raw exit code and stderr byte counts must not fall below A under section 9's check, with exact observations retained rather than inferring correctness from numeric status ordering. CPU gate: candidate median runner CPU per interning run <= A median +100 ms; silent passes/second <=1.5 times A.

Per candidate: retain-eligible only all gates pass; revise for 1..9/60 code99, CPU-only failure, or one timing failure across three target runs; reject for >=10/60, new capture/status mismatch against passing baseline, or silent-control failure. Invalid identity, missing result, weak baseline, incomplete fixtures or disturbed machine means inconclusive, not pass. Prefer W0 if both qualify; W2 if only W2 qualifies; otherwise no retained repair yet. Final discrete judgment goes to Jev. Each code/experiment request capped at one hour; split preparation and validation, stop with artifacts if cap reached. No historical-event resolution or enum gate clearance follows.

All numerical thresholds derive from attached feasibility proposal; sample counts apply independently to both candidates. Flag only execution-blocking ambiguity in this contract, not new scope.

---

# Attachment: llm-council/bench/2026-12-06-cycle5-feasibility.md

# Cycle 5, request 048: the drain repair checked against the code (2026-12-06)

Voice B's feasibility review, written between 02:15 and 02:41. **Nothing was
implemented, built or run for it**: no compiler, no test program. One script
that only reads files was run (the checksum comparison of section 6). The
code was read on the working tree of v0.3.96; the two runner files are
unchanged since v0.3.95. The short form of this record is
`llm-council/active_judge/queue/048-reply.md`.

Labels: **FACT** (read in the code at the place given, or measured in the
record named), **INFERRED**, **HYPOTHESIS**, **RECOMMENDATION**, **NOT
VERIFIED**. `P` stands for `compiler/src/testing/testing_process.cpp`, `C`
for `compiler/src/testing/testing_coordinator.cpp`, `T` for
`compiler/src/testing/testing_test_cache.cpp`.

## 1. What Cycle 4 measured, and what it says about a polling repair

FACT (`llm-council/bench/2026-12-06-cycle4-drain-experiment.md`; the kept
`std_intern.exe`, 59,820 bytes of warnings on stderr in every complete run):

| How the program was read | Ended by code 99 | Start of the test to its pass | Bytes per read |
|---|---|---|---|
| one thread per pipe | 0 of 30 | about 4 ms (start at 12 to 19 ms, pass at 16 to 23 ms) | — |
| the runner's way, a pass every 1.5 ms | 0 of 20 | about 21 ms | at most 4,182 |
| the runner's way, a pass every 5.5 ms | 0 of 20 | about 72 ms | at most 4,180 |
| the runner's way, `Sleep(5)` = 15.5 ms | 15 of 30 | 217 to 248 ms when it passes | at most 4,165 |
| the real runner, same file | 20 of 30 | 217 to 240 ms when it passes | not recorded |

INFERRED from the first row: the writer produces about 15 KB per millisecond
when it is not held, so it refills an emptied pipe (4,096 bytes) in about
0.3 ms.

FACT: every pass of the imitation read each pipe three times in a row, as the
runner does (`C:358-367`), and still took one pipe-fill per pass. The second
and third read, microseconds after the first, found nothing.

HYPOTHESIS (the challenge to the consensus): "skip the sleep after a pass
that read something" is not enough by itself. The next pass starts
microseconds later, before the writer has been woken and has written; it
reads nothing, counts as idle, and the loop sleeps 15.6 ms. One fill per
sleep remains whenever one program is the only writer, which is the case of
the reproduced failure.

RECOMMENDATION: stay with polling, and add a quiet window. After any byte or
any ended program, pass again without sleeping until a time W has gone by in
which no pipe gave a byte; only then take the idle sleep, unchanged.

```
each pass:
    progressed = a program ended, or a byte was taken from any pipe in this pass
    if progressed:                     last_activity = now      (no sleep)
    else if now - last_activity < W:   yield the processor      (no sleep)
    else:                              sleep 5 ms               (as today)
```

W = 2 ms is proposed: seven times the measured refill time, and the 1.5 ms
row shows that even one fill per 1.5 ms keeps the test at a fifth of its
limit. Cost: the coordinator thread stays busy while output flows and for W
after the last byte; with silent programs nothing changes. The alternative
that does not spin (raise the timer resolution and sleep 1 ms after
progress) is Windows-only and changes every sleep of the process; it is kept
as the second choice if the processor-time limit of section 9 is not met.

The amendment can be tried before any C++ is written, with the imitation
tool of Cycle 4 and no compiler (step 0 of section 9). The imitation's pass
is slower than the C++ pass, which favours the rule without a window: if
that rule fails in the imitation it fails in the runner; if it passes there,
the runner is still not shown.

## 2. The code, place by place

| Fact | Where |
|---|---|
| One pass: for each running program `read_stdout()`, `read_stderr()`, `is_done()`; a program that ended is handled at once, in the same thread | `C:356-678` |
| The loop sleeps 5 ms when no program ended in the pass | `C:680-682` |
| Each of the three calls reads both pipes once: one `PeekNamedPipe`, one `ReadFile` of everything available | `P:194-211`, `P:228-236`, `P:359`, `P:430`, `P:439` |
| Bytes read from stdout during `read_stderr()`, and from both pipes during `is_done()`, stay inside `Process` until the next pass | `P:355-374`, `P:427-443` |
| The second loop (one program for all tests) sleeps 10 ms per pass and runs only with `--unified` | `C:893-903`, `compiler/src/cli/commands/cmd_test.cpp:201` |
| `wait(timeout)`: read both pipes once, then wait up to 50 ms for the process; on expiry `timed_out`, `kill()`, exit code -1 | `P:376-425` |
| The other callers of `Process` use `launch` and `wait()` only | `compiler/src/pipeline/tml_stage.cpp:146-151`, `:213-219`; `compiler/src/query/query_core.cpp:279-285` |
| After a program has ended the coordinator calls `wait(100 ms)` (or `wait(5 s)`), which returns at once | `C:379`, `C:912` |
| The loop compares no time with any limit; the computed limit is stored and unused | `C:247-268`; file 20 of the review, section 5 (G-200) |
| Compilation has returned before the programs are started; programs are started one at a time by the coordinator thread | `C:1389-1390`, `C:1486-1488`, `C:232-349` |
| Up to 8 programs run at once by default | `C:133-139`, `cmd_test.cpp:190` |

## 3. The smallest change

RECOMMENDATION, in three parts, all inside `compiler/src/testing/` and its
header:

1. `Process`: one read-only accessor that says whether bytes were drained
   and not yet taken (both buffers; both platforms). No change to the read
   functions, to the final reads, to the job or to `kill()`.
2. The coordinator loop: `progressed` is true when a chunk was returned, when
   that accessor is true after `is_done()`, or when a program ended; the sleep
   at `C:680-682` is replaced by the rule of section 1. The same rule in the
   loop of `--unified` (`C:893-903`), reviewed and not measured.
3. `wait(timeout)`: while bytes arrive, a wait of zero instead of 50 ms, under
   the same rule; the deadline, the kill and the final reads are untouched.
   This part serves the two other callers and lets the fixtures of section 8
   run at speed through `wait()`. If the judge wants the coordinator only, it
   is left out and the fixtures poll the coordinator's way.

The rule should be one small shared piece used at the three places, so that
the fixtures exercise the very code the coordinator runs.

No inner "read until empty" loop and no byte budget are proposed. A visit
takes what the pipe holds at that instant (at most about 4.2 KB per stream,
measured), and every running program is visited once per pass, in turn: the
service is bounded and fair as it stands. An inner loop would wait for one
writer while the others are not served.

## 4. What polling leaves as it is

FACT: these run in the coordinator's one thread, and while they run no pipe
of any program is read:

- the handling of an ended program: parsing its result lines, queueing the
  tests that never started, reading and deleting the coverage file
  (`C:378-674`, coverage at `C:646-672`);
- the start of a program (`C:232-349`, `CreateProcessA` at `P:314`);
- `kill()`, which waits up to 5 s for the process (`P:458`);
- the last reads of an ended program, which block until every holder of the
  write ends has closed them (`P:370-371`, `P:415-416`).

NOT VERIFIED: how long each lasts. The observation of section 7 measures
them; a dedicated reader per pipe is the only design that removes them, and
stays the fallback. The loop also keeps having no deadline of its own
(G-200): this cycle does not add one.

## 5. Handles, inheritance, the end of a program

FACT (`P:245-353`): both ends of both pipes are created inheritable; the read
ends are then made non-inheritable; `CreateProcessA` is called with handle
inheritance on and no explicit handle list, so the child receives every
inheritable handle the runner has at that instant; the parent closes its two
write ends right after the call (`P:318-319`), also when the call fails. The
process is created suspended, put in a job with kill-on-close, then resumed;
if the job cannot be used the program runs without one.

INFERRED: one test program does not receive another's write ends, because
programs are started one at a time and each start closes its write ends
before the next pipe is made; no compile worker is running then.

FACT: the end of a program is seen by a zero-time wait on the process handle
(`P:361`); then one more non-blocking read and a blocking read to the end of
stdout, then of stderr (`P:369-371`). `wait(timeout)` does the same after its
loop (`P:414-416`), and on expiry calls `kill()`: the job is terminated, the
process is waited for up to 5 s, the last reads are made and the four
handles are closed (`P:445-475`).

FACT, new (G-210, file 21 of the review): on a normal end nothing closes the
four handles. The destructor calls `kill()` only for a program that has not
ended (`P:85-89`), and `kill()` is the only place that closes. The job
therefore stays open until the runner exits, and kill-on-close does nothing
for a program that ended by itself: a process it left behind lives on, holds
the write ends, and the last read waits for it. The polling change does not
touch this; a reader-per-pipe design would have to.

A descendant that writes for a finite time is feasible as a fixture: the
child starts a grandchild that inherits its standard handles and exits at
once with a known code; the grandchild writes a short tail (under one
pipe-fill per stream) after 300 ms and exits. Expected before and after the
change: the child's exit code, both tails captured, the call returns after
about 300 ms. A grandchild that writes more than a pipe-fill to stderr while
the runner is reading stdout to its end would stall both; that exists today,
is not put in the fixture and is not repaired here.

Research on cancelling a reader that waits inside a read is not needed:
polling is feasible.

## 6. The test cache and the replay on unchanged programs

FACT: `tests.json` holds `version`, `compiler_hash` and `suites`; a suite
entry holds `all_passed`, `exe_path`, `flags_hash`, `source_hashes`,
`source_paths`, counts and times. There is no hash of the program file: reuse
rests on the file being present and on those values (`T:336-445`,
`T:493-554`).

FACT: the compiler hash is the checksum of the text
`version:<V>+compiler:<checksum of plugins/tml_compiler.dll>:<its size>`
(`T:643-743`). `scripts\build.bat` does not change the version unless asked
to, so `<V>` stays `0.3.96`.

FACT: the runner loads the file on every run; if its hash is not empty and
differs from the hash of the library in place, the program file of **every**
entry is deleted (`C:1053-1058`, `T:560-585`). If there is no file, or its
hash is empty, nothing is deleted, and a suite with no entry whose program is
on disk is run as it is, with the line "exe found on disk (skip recompile)"
(`C:1046-1061`, `C:1142-1151`). A suite whose entry says `all_passed` is not
run at all (`C:1100-1123`).

FACT, measured: the offline tool `.sandbox/c5_compiler_hash.py` gives
`a0ede97400000031` for the library of record (71,857,664 bytes), the value
saved in `tests.json`; 9 s. It reads the compiler's own checksum table,
because that table is not the standard CRC-32C table (G-209, file 21).

RECOMMENDATION, the method:

1. Before the first build: move `build/debug/cache/tests.json` to `.sandbox/`
   as one file; copy the binaries of record and the selected programs to
   `.sandbox/` as single files (the interning and MessagePack programs are
   there since Cycle 4). Record the SHA-256 of each and of every file in
   `build/debug/cache/tests/`.
2. Rule for the whole experiment: no runner is started while a `tests.json`
   is in place. The series tool removes the one the previous trial wrote,
   and refuses to start if the offline hash of the library in place differs
   from the hash of a file it finds. The state that deletes the cache (an old
   file beside a new library) can then not occur.
3. Each trial: the command of Cycle 4,
   `tml test --filter=<folder> --no-fail-fast --no-color`.
4. Proof for each trial that the kept program ran and nothing was built: the
   SHA-256 of the program file before and after equals the kept copy; the log
   has "exe found on disk" for the suite and "0 need recompilation", and has
   neither "Compiler/runtime changed" nor a compile line; per block, the
   number and the hashes of the files in the cache folder are unchanged.
5. Arms alternate in blocks by copying the libraries of each build over
   `build/debug/bin/plugins/` (single-file copies, file times kept). The
   binaries whose hash changes with a build are found by comparing all four
   after it; `tml_compiler.dll` is expected to, `tml.exe` is not.
6. End state: the binaries of record and the original `tests.json` back in
   place, proved by hash; the libraries of builds 1 and 2 kept in
   `.sandbox/`. The source tree then holds the change and the build tree the
   binaries of record; the next build relinks.

Second choice, if the line of point 4 does not appear: put back the original
file with only its `compiler_hash` replaced by the offline value and only the
selected suites kept, so that a wrong value could delete nothing but programs
that are kept.

Limit: a second runnable compiler cannot be kept beside the first (it needs
a `plugins/` folder and no new folder may be made), so the arms cannot run at
the same instant; they alternate.

## 7. The observation, the same in both arms

RECOMMENDATION: a trace switched on by one environment variable, the same
code in builds 1 and 2, one line per ended program, written where the end is
handled and before it is classified (`C:378`):

suite and arguments; raw exit code; `timed_out`; bytes and checksum of stdout
and of stderr as captured; the classification the coordinator then chose;
number of passes; longest time between two visits to this program; largest
single read; time spent handling this program's end; longest single pass of
the loop while it ran.

The report printed by `tml test` is not changed. For exit code 99 it still
prints the time-limit text without the exit status and without what the
program wrote (file 19, G-207); the trace line holds both, so what was
captured can be told from what was reported.

Risk: the trace adds two clock reads per visit and one buffered line per
ended program, in the coordinator thread. Check: arm O (the binaries of
record, no trace) against arm A (trace, old pacing), same program,
alternating blocks. A counts as a baseline only if O and A each show the
ending in at least 10 of 30 runs.

## 8. The permanent regression target

FACT: the ten existing cases of `Process`
(`compiler/tests/testing/testing_process_test.cpp`) are part of `tml_tests`,
which has not built since March (G-100, G-101). Three small targets on one
pattern do build (`compiler/CMakeLists.txt:2134-2149`): one test file,
linked with `tml_cli`.

RECOMMENDATION: a fourth small target, `tml_process_tests`: the existing file
plus one new file with its own `main`, so that the test program can start
itself in child modes. Built with
`scripts\build.bat --tests --target tml_process_tests`. Child modes: write a
generated pattern of N bytes to either or both streams in pieces of about 100
bytes with no buffering, then exit with a given code; the same, then an
unterminated tail just before the exit; sleep silently; start a grandchild
that writes a tail later. The pieces must be small: a child that hands over
everything in one write is not held by the pipe and would show nothing.

Cases, all through the production `Process`:

- a. 256 KiB on stdout, on stderr, on both: every byte compared with the
  pattern.
- b. Bulk, then the tail, exit codes 3 and 99: tail and code exact.
- c. The existing `TimeoutKillsProcess`, and a silent sleeper under
  `wait(T)`: `timed_out`, exit code -1, return between T and T + 1 s.
- d. The finite descendant writer of section 5.
- e. Eight programs polled in one thread the coordinator's way, two noisy and
  six quiet: all complete, the quiet ones not delayed.
- f. Drain timing: case a finishes in under 600 ms. Today it needs 64 fills,
  about 1 s the coordinator's way and about 3.2 s through `wait()`. These
  are the only cases that tell the old code from the new.

It covers `Process` and the pacing rule. It does not cover
`execute_suites_parallel`: that is covered by the replay with the real
runner, and can be covered permanently by one TML test in the tree that
writes about 60 KB inside one test function (INFERRED from the interning
test: it would fail about half the time today). Nothing runs this target
automatically until task `phase0q`.

## 9. Protocol proposed for locking

Builds: **0** the binaries of record; **1** build 0 plus the trace and the new
target, old pacing; **2** build 1 plus the change. Arms O, A, B. One machine,
one session, nothing else running, the same command, the runner's own
concurrency, the same program files (section 6).

- **Step 0, no compiler, about 10 minutes.** The imitation on the kept
  interning program, 30 runs each: `Sleep(5)` (control), one thread per pipe
  (control), the rule with W = 0, the rule with W = 2 ms. If W = 0 shows an
  ending or a median above 60 ms, the window is confirmed as needed. If
  W = 2 shows an ending, the design goes back to the council before any C++.
- **Step 1, at most 60 minutes.** Build 1. One run of the target: cases a to
  e pass, cases f fail (the baseline of the fixtures). A control test built
  once: one function that sleeps 1 s and writes nothing, which must be ended
  by the limit inside the program. Sanity: O 10 runs, A 10 runs.
- **Step 2, at most 60 minutes.** Build 2. The target three times. The
  interning replay in blocks O 10, A 10, B 20, three times over (O 30, A 30,
  B 60). The MessagePack program and the silent control, 10 runs each in A
  and in B. Restore, and prove the end state.

Recorded per trial: raw exit code, `timed_out`, classification, bytes and
checksum per stream, the duration the runner saves, longest gap, handling
time, passes, processor time of the runner process.

| Verdict | Condition |
|---|---|
| Retain | O and A each at least 10 of 30 endings by code 99; B 0 of 60, with exit code 0 and 59,820 stderr bytes in all 60; target green three times on build 2 and cases a to e green on build 1; the silent control ended with raw code 99 and the time-limit text in 10 of 10, in A and in B; MessagePack never counted as a pass, its raw exit code and stderr bytes in B not below A; processor time of the runner per interning trial in B at most A's median plus 100 ms, and passes per second in the silent control in B at most 1.5 times A's |
| Revise | B 1 to 9 of 60; or only the processor limits fail; or a timing case fails once in three runs |
| Reject | B 10 or more of 60; or a byte or exit-code mismatch on build 2 in a case that build 1 passes; or a silent control not ended or not classified in B |
| Inconclusive | O or A below 10 of 30; a trial without the proof of section 6; a missing outcome; the machine not quiet |

Why these numbers. With a true rate of one half, 10 or more of 30 occurs 98
times in 100, so a failed baseline is itself a finding. 0 of 60 puts the
rate below 5% with 95% confidence; it is not zero. The byte count of the
interning output was 59,820 in every complete run of Cycle 4; its checksum
is recorded and not required, since its stability across runs was never
shown. Exact capture is proved on the fixtures, where the expected bytes are
known.

What no verdict says: that the limit thread inside a test program is
correct; why either historical gate event happened; anything about the enum
gate. A remaining code 99 is not read as the limit thread's doing without the
trace line that shows the gap.

## 10. Cost

| Piece | Time | Basis |
|---|---|---|
| Build after a change of two runner files | 3 to 6 minutes | NOT MEASURED; the build of 2026-12-05, 130 files after a header change, logged 60 s of compiling |
| 30 trials of the real runner | 88 s | measured in Cycle 4 |
| 120 imitation runs (step 0) | under 1 minute | 220 took 42 s in Cycle 4 |
| One run of the new target | under 30 s on build 1, a few seconds on build 2 | INFERRED from the fill counts |
| Offline compiler hash | 9 s | measured |
| Step 1 with its implementation | about 45 minutes | estimate |
| Step 2 with its implementation | about 40 minutes | estimate |
| Optional step 3: the whole gate on the 200 unchanged programs, one run per arm | 12 to 22 minutes per run | the reference runs of 2026-12-05 |

What may be left out without weakening the product: step 3 (descriptive
only); any measurement of the `--unified` loop; the checksums of real
programs' output; arm O beyond 10 runs once A reproduces.

Limits of this machine and of the rules: the UNIX half of `Process` is
neither built nor run here, so the change there is reviewed only; one build
tree, so the arms alternate.

## 11. Not verified

- How fast the writer is woken after a read, which decides whether a rule
  without a window works. Step 0 answers it.
- How long the handling of an ended program and the start of a program
  last. The trace answers it.
- Whether `tml_test.dll` changes with the runner files, and the build time.
- Whether the ten existing cases of `Process` pass today.
- Whether `tml test` runs a scratch test file from `.sandbox/` for the silent
  control; if not, the control is built from a file placed in the tree for
  the length of the experiment and removed.
- `Sleep(1)`: only `Sleep(5)` was measured (15.6 ms); by the documentation
  both round up to the timer tick.
- The UNIX path.


---

# Attachment: llm-council/bench/2026-12-06-cycle5-quiet-window-screen-results.md

# Cycle 5: the quiet window screened on the surrogate reader (request 050) — results

Voice B, 2026-12-06. Sections 8 to 14 of the record of request 050. Sections 1 to 7 (the
identity, the commands, the reader, what is recorded, the locked reading, the predictions on
record, the runs and the identity after) are in
`llm-council/bench/2026-12-06-cycle5-quiet-window-screen.md`, whose sections 1 to 6 were
written and hashed before the first run. Everything below was written after the runs. The
record is in two files so that each stays under the 24,000 characters the judge reads.

## 8. Results

Triples are minimum / median / maximum. Times are in milliseconds.

**Table 1, by arm.**

| | S, `Sleep(5)` | T, threads | W = 0 | W = 2 ms |
|---|---|---|---|---|
| Runs | 30 | 30 | 30 | 30 |
| Raw exit code 0 | 8 | 30 | 30 | 30 |
| Raw exit code 99 | **22** | 0 | **0** | **0** |
| Other code, ended by a deadline, no result | 0 | 0 | 0 | 0 |
| Complete (section 5) | 8 of the 8 with code 0 | 30 | 30 | 30 |
| Primary duration, all runs | 128.1 / 137.8 / 243.4 | 17.0 / 19.5 / 22.1 | 32.6 / **40.3** / 70.4 | 23.6 / **28.1** / 42.3 |
| Primary duration, code 0 | 216.8 / 236.7 / 243.4 | the same | the same | the same |
| Primary duration, code 99 | 128.1 / 134.9 / 145.1 | | | |
| Start event received at | 14.3 / 19.5 / 27.1 | 11.9 / 13.1 / 15.6 | 13.4 / 24.0 / 38.7 | 18.6 / 22.7 / 29.7 |
| Outcome event received at | 216.8 / 232.9 / 242.8 | 15.7 / 17.7 / 20.2 | 32.6 / 40.3 / 70.3 | 22.1 / 26.2 / 32.9 |
| Start to outcome, as received | 202.3 / 215.9 / 220.4 | 3.7 / 4.3 / 6.1 | 14.6 / 15.6 / 45.7 | 2.5 / 3.3 / 4.1 |
| stderr bytes, code 0 | 59,820 in all | 59,820 in all | 59,820 in all | 59,820 in all |
| `INVALID FREE` lines, code 0 | 500 in all | 500 in all | 500 in all | 500 in all |
| stderr bytes, code 99 | 29,585 / 31,071 / 36,128 | | | |
| `INVALID FREE` lines, code 99 | 248 / 260 / 303 | | | |
| The program's limit line | `100` in the 22, at byte 28,925 / 30,270 / 35,009; in no run with code 0 | none | none | none |
| Files started without outcome | `basic` in the 22 | none | none | none |
| End-of-suite counts, code 0 | 1 passed, 0 failed | the same | the same | the same |
| stdout bytes | 349 (code 0), 191 (code 99) | 345 | 345 in 8, 347 in 22 | 345 in 4, 347 in 26 |
| Passes | 15 / 16 / 16 (code 0); 9 / 9 / 10 (code 99) | | 71 / 87.5 / 131 | 257 / 302 / 333 |
| Sleeps | 14 / 15 / 15; 8 / 8 / 9 | | 2 / 2 / 4 | 1 / 1 / 2 |
| Sleeps while stderr was partly read | 13 / 14 / 14; 7 / 7 / 8 | | 1 / 1 / 3, **never 0** | **0 in all** |
| `SwitchToThread` calls (returned non-zero) | | | | 177 / 207 / 230 (0 / 1 / 3) |
| Empty pass right after a pass with bytes | 0 / 0 / 0; 0 / 0 / 1 | | 1 / 1 / 3 | 2 / 2 / 5 |
| Largest single read of stderr | 4,163 / 4,165 / 4,165 | | 4,163 / 4,163 / 4,165 | 4,163 in all |
| Largest single read of stdout | 191 | | 191 | 191 |
| Time between passes, 90th percentile | 15.983 / 16.042 / 16.247 | | 0.030 / 0.045 / 0.148 | 0.027 / 0.033 / 0.039 |
| Time between passes, 99th percentile | 16.019 / 16.331 / 18.951 | | 11.504 / 13.742 / 20.072 | 0.058 / 0.114 / 0.184 |
| Time between passes, maximum | 16.019 / 16.331 / 18.951 | | 12.090 / 15.865 / 20.496 | 9.185 / 13.075 / 20.175 |
| Passes more than 1 ms apart | 14 / 15 / 15 | | 2 / 2 / 4 | 1 / 1 / 2 |
| Reader's processor time, values seen | 0 in 19, 15.6 in 10, 62.5 in 1 | 0 in 19, 15.6 in 7, 31.2 in 4 | 0 in 21, 15.6 in 8, 31.2 in 1 | 0 in 16, 15.6 in 11, 31.2 in 3 |
| Reader's processor time, mean | 7.3 | 7.8 | 5.2 | 8.8 |
| Distinct SHA-256 among runs with code 0: stdout, stderr | 8, 8 | 4, 30 | 16, 30 | 12, 30 |

The time-between-passes rows for S are those of its runs with code 0; for code 99 the
maximum was 15.866 / 16.221 / 19.830. The stderr of two complete runs never had the same
checksum (98 distinct among 98): the warnings carry addresses. Equal counts are therefore the
only capture check this program allows.

**Table 2, by round, in the order run.** Each cell: raw exit code / primary duration / start
to outcome as received.

| Round | Order run | S | T | W0 | W2 |
|---:|---|---|---|---|---|
| 1 | S T W0 W2 | 99 / 137.6 / - | 0 / 19.6 / 5.2 | 0 / 56.2 / 31.0 | 0 / 33.7 / 3.5 |
| 2 | T W0 W2 S | 99 / 128.6 / - | 0 / 17.0 / 3.7 | 0 / 32.7 / 15.5 | 0 / 29.1 / 3.4 |
| 3 | W0 W2 S T | 99 / 142.8 / - | 0 / 18.4 / 4.0 | 0 / 34.2 / 14.6 | 0 / 34.0 / 3.4 |
| 4 | W2 S T W0 | 99 / 130.3 / - | 0 / 19.2 / 4.8 | 0 / 39.8 / 15.6 | 0 / 25.6 / 2.5 |
| 5 | S T W0 W2 | 99 / 137.6 / - | 0 / 18.8 / 4.1 | 0 / 40.5 / 15.4 | 0 / 30.5 / 2.7 |
| 6 | T W0 W2 S | 99 / 142.6 / - | 0 / 18.3 / 4.3 | 0 / 40.3 / 15.1 | 0 / 28.6 / 3.0 |
| 7 | W0 W2 S T | 99 / 128.4 / - | 0 / 19.9 / 4.2 | 0 / 41.3 / 15.0 | 0 / 28.5 / 2.9 |
| 8 | W2 S T W0 | 99 / 140.4 / - | 0 / 22.1 / 4.6 | 0 / 46.2 / 31.0 | 0 / 24.7 / 2.8 |
| 9 | S T W0 W2 | 99 / 132.0 / - | 0 / 20.7 / 5.0 | 0 / 44.9 / 31.5 | 0 / 26.9 / 3.5 |
| 10 | T W0 W2 S | 99 / 138.0 / - | 0 / 20.2 / 4.7 | 0 / 34.9 / 15.2 | 0 / 28.2 / 3.5 |
| 11 | W0 W2 S T | 99 / 129.1 / - | 0 / 20.7 / 4.2 | 0 / 40.4 / 15.9 | 0 / 28.3 / 2.8 |
| 12 | W2 S T W0 | 99 / 134.2 / - | 0 / 18.6 / 4.3 | 0 / 43.0 / 15.1 | 0 / 23.6 / 3.4 |
| 13 | S T W0 W2 | 0 / 242.8 / 220.4 | 0 / 22.0 / 4.7 | 0 / 35.5 / 15.6 | 0 / 25.8 / 3.0 |
| 14 | T W0 W2 S | 99 / 132.4 / - | 0 / 19.7 / 6.1 | 0 / 32.6 / 15.6 | 0 / 28.0 / 3.2 |
| 15 | W0 W2 S T | 99 / 139.1 / - | 0 / 18.4 / 3.9 | 0 / 69.1 / 30.4 | 0 / 27.2 / 3.1 |
| 16 | W2 S T W0 | 0 / 220.0 / 202.3 | 0 / 19.3 / 4.5 | 0 / 45.0 / 16.0 | 0 / 33.8 / 3.4 |
| 17 | S T W0 W2 | 99 / 132.4 / - | 0 / 19.6 / 4.5 | 0 / 40.5 / 16.0 | 0 / 26.3 / 3.2 |
| 18 | T W0 W2 S | 99 / 131.1 / - | 0 / 19.7 / 4.4 | 0 / 34.0 / 14.8 | 0 / 25.8 / 3.3 |
| 19 | W0 W2 S T | 99 / 143.9 / - | 0 / 21.4 / 4.0 | 0 / 39.5 / 15.7 | 0 / 27.2 / 3.5 |
| 20 | W2 S T W0 | 0 / 243.4 / 204.1 | 0 / 20.3 / 4.2 | 0 / 42.3 / 14.9 | 0 / 26.7 / 3.0 |
| 21 | S T W0 W2 | 99 / 131.7 / - | 0 / 19.3 / 5.3 | 0 / 41.7 / 15.5 | 0 / 24.0 / 3.5 |
| 22 | T W0 W2 S | 0 / 216.8 / 202.3 | 0 / 20.7 / 4.6 | 0 / 38.8 / 15.4 | 0 / 24.3 / 3.7 |
| 23 | W0 W2 S T | 0 / 230.6 / 215.8 | 0 / 17.9 / 4.3 | 0 / 70.4 / 45.7 | 0 / 42.3 / 2.7 |
| 24 | W2 S T W0 | 0 / 238.0 / 217.1 | 0 / 17.7 / 4.1 | 0 / 32.9 / 14.9 | 0 / 34.8 / 3.2 |
| 25 | S T W0 W2 | 99 / 137.5 / - | 0 / 19.1 / 3.9 | 0 / 43.7 / 16.0 | 0 / 25.3 / 3.2 |
| 26 | T W0 W2 S | 99 / 128.1 / - | 0 / 20.5 / 5.4 | 0 / 34.0 / 15.6 | 0 / 28.4 / 3.9 |
| 27 | W0 W2 S T | 99 / 145.1 / - | 0 / 18.3 / 4.0 | 0 / 36.2 / 15.0 | 0 / 30.0 / 3.6 |
| 28 | W2 S T W0 | 0 / 241.9 / 216.1 | 0 / 18.2 / 3.9 | 0 / 36.9 / 15.4 | 0 / 32.3 / 3.9 |
| 29 | S T W0 W2 | 99 / 135.7 / - | 0 / 19.8 / 5.2 | 0 / 37.2 / 15.1 | 0 / 30.3 / 3.4 |
| 30 | T W0 W2 S | 0 / 235.4 / 217.0 | 0 / 19.0 / 3.7 | 0 / 42.2 / 16.2 | 0 / 27.7 / 4.1 |

## 9. The locked reading

- **The screen is valid.** The baseline shows code 99 in 22 of 30 runs. The control shows
  code 0 and complete capture and outcomes in 30 of 30.
- **W = 0: the need for the quiet window is not demonstrated on this surrogate workload.**
  No code 99 in 30 runs; median primary duration 40.3 ms, under the 60 ms of the threshold.
  All 30 runs are complete.
- **W = 2: clean.** Code 0 and complete capture and outcomes in 30 of 30.
- None of this is a statement about the runner, and a clean W = 2 authorises no change of
  the product.

Voice B's hypothesis, that an immediate new pass is not enough because the pipe is found
empty, **is not supported here.** As it was worded in section 1 of the feasibility record
("the next pass starts microseconds later, before the writer has been woken and has
written; it reads nothing") it is contradicted for this reader: of the 2,667 passes of arm
W0 that took bytes or saw the end, 36 were followed by a pass that found nothing (1.4%).

## 10. What the counters add (descriptive; outside the locked reading)

- **W = 0 slept inside the burst in every run**: once in 26 runs, twice in 3, three times in
  1. The start-to-outcome time is one, two or three ticks of the system clock (15.6 ms):
  14.6 to 16.2 ms in 25 runs, 30.4 to 31.5 ms in 4, 45.7 ms in 1. In one of the four the
  first sleep came after the start event and before the first byte of stderr. The limit
  inside the program is 100 ms.
- **W = 2 never slept while stderr was partly read.** Its start-to-outcome time, 2.5 / 3.3 /
  4.1 ms, is that of the threaded control (3.7 / 4.3 / 6.1). Its one sleep (two in one run)
  came before the first byte: the window counted from the launch ends before the program has
  started to write. Of 6,140 `SwitchToThread` calls in the 30 runs, 30 returned non-zero.
  INFERRED: the yields of a run are mostly that first window (about 205 calls per run, about
  10 microseconds each, 2 ms).
- **Where in the burst the sleeps of W = 0 fell is not recorded**: the tool keeps counts, not
  a time for each pass.
- **The reader was the slower side.** A pass of this tool that took bytes took about 700 of
  them (59,820 bytes over 68 to 129 such passes), and in each run 90 in 100 passes followed
  the one before within 0.03 to 0.15 ms. INFERRED: when it is not held the program writes a
  line of about 120 bytes every 9 microseconds or less (500 lines within the 4.3 ms of the
  control). A reader whose pass is longer than that finds something new on almost every
  pass.
- **A held writer was back within one pass.** When the start event was first seen, the same
  pass had read stderr too: exactly one pipe-fill (4,163 or 4,165 bytes) in 18 of the 90
  runs of the three polling arms, one fill and one to twelve more lines (up to 5,591 bytes)
  in 71, nothing in 1. The sentence of the feasibility record, section 1, that the second
  and third read of a pass "found nothing" was given there as a fact. It was an inference
  from the largest single read and the number of passes of Cycle 4, whose tool did not
  record the bytes of each pass, and it is too strong: it holds for 18 of these 90 passes.
- **NOT MEASURED: how long one pass of the runner's loop takes.** It is compiled code making
  the same system calls, and is expected to be several times shorter than this tool's
  (HYPOTHESIS). A pass shorter than the time between two lines of the program would find
  nothing far more often than 1.4%, and with W = 0 each such pass costs one sleep. Whether
  W = 0 holds in the runner is therefore not shown by this screen. This limit was written
  before the runs: in the tool's header, in section 1 of the feasibility record and in
  prediction 181.
- **In the runner W = 0 also needs something W = 2 does not.** FACT (feasibility record,
  section 2): bytes drained during `is_done()`, and stdout bytes drained during
  `read_stderr()`, stay inside `Process` until the next pass. This tool counts every byte in
  the pass that took it. INFERRED: the runner at W = 0 would need the read-only accessor of
  section 3 of that record to see them; with a window the next pass, a few microseconds
  later, returns them and no accessor is needed.
- **The baseline's rate is not steady.** 22 of 30 here, 15 of 30 in Cycle 4, same file, same
  tool lines. Here the eight passes fell in rounds 13, 16, 20, 22, 23, 24, 28 and 30; the
  first twelve rounds all ended with code 99. With a steady rate that happens in under 1
  case in 100 (0.7%; the split was chosen after seeing the data). The other arms do not
  drift: medians of rounds 1 to 15 against 16 to 30 are 19.6 and 19.3 (T), 40.4 and 39.5
  (W0), 28.2 and 27.7 (W2). What moves the baseline was not looked for.
- **No run with code 0 shows the limit line**, although in the eight slow passes of S the
  outcome was received over 200 ms after the start, against a limit of 100 ms: the
  observation of Cycle 4 again (the limit is not always enforced; H12 unmeasured).
- **Processor time cannot rank the arms.** Windows reports it in steps of 15.6 ms and a run
  lasts 17 to 243 ms; 16 to 21 runs of every arm show 0.

## 11. Predictions, scored as written

The other voices' files were opened at 03:23, after the runs. Endpoints differ and are named
in each row: "primary" is the judge's duration; "at the outcome" is the time the outcome
event was received, counted from the launch; "start to outcome" is the interval between the
two events.

| Voice | Arm | Predicted | Measured | |
|---|---|---|---|---|
| A | S | any code 99: 0.97; median when passing 210 to 260; complete on code 0 | 22 of 30; 236.7 primary; 8 of 8 | held |
| A | T | any code 99: 0.03; elapsed 14 to 28; complete | none; 17.0 to 22.1; 30 of 30 | held |
| A | W0 | any code 99: 0.85, "expect 8 to 20 of 30"; median when passing 150 to 250; the threshold trips | 0 of 30; 40.3; neither condition met | **missed**, all three |
| A | W2 | any code 99: 0.03; elapsed 18 to 40; complete | none; 23.6 to 42.3, 29 of 30 inside; 30 of 30 | held, one run 2.3 ms above the range |
| A | W2 | reader's processor time above S's median by 5 to 40 ms | medians 0.0 and 0.0; means 8.8 and 7.3 | not scorable |
| C | S | 0.99; "most successful runs" in 220 to 330; complete | 22 of 30; 7 of 8 in range at one decimal (216.8 below, one at 220.0); 8 of 8 | held |
| C | T | 0.02; 15 to 50; complete | none; all 30 in range; 30 of 30 | held |
| C | W0 | 0.85; 40 to 280; median above 60 | 0 of 30; 16 of 30 in range, 14 below it; 40.3 | **missed** |
| C | W2 | 0.05; 15 to 60; no code 99; median under 60; complete | none; all 30 in range; 28.1; 30 of 30 | held |
| C | all | reader's processor time: T lowest or near it, W0 under W2, W2 highest | means 7.3 (S), 7.8 (T), 5.2 (W0), 8.8 (W2); medians all 0.0 | not scorable |
| D | S | 0.99; start to outcome 200 to 270 (median of passing runs) | 22 of 30; 215.9 | held |
| D | T | 0.02; start to outcome 3 to 15 | none; 4.3 | held |
| D | W0 | 0.80; start to outcome 100 to 260; at least one locked criterion met | 0 of 30; 15.6; neither, also on voice D's own reading of the 60 ms as start to outcome | **missed** |
| D | W2 | 0.05; start to outcome 4 to 30; no limit ending, complete throughout | none; 3.3; 30 of 30 complete | held, the median 0.7 ms under the range |
| D | all | reader's processor time: W2 above W0 and above T | as above | not scorable |
| E | S | any: 0.98, rate per run about 0.5; median when passing 210 to 250; complete; gaps about 15.6 | 22 of 30 (0.73); 236.7 primary; 8 of 8; 16.0 | held; the rate is above (22 or more of 30 has probability 0.8% at 0.5) |
| E | T | 0 of 30; elapsed 15 to 25; 30 complete | 0; 17.0 to 22.1; 30 of 30 | held |
| E | W0 | "fails": rate per run 0.4 to 0.55, any 0.95 or more; median when passing 200 to 260 | 0 of 30; 40.3 | **missed**; its own falsifier is met |
| E | W2 | 0 of 30; median elapsed 5 to 25; 30 complete | 0; 28.1 primary, 26.2 at the outcome; 30 of 30 | held, the median 1.2 to 3.1 ms above the range |
| F | S | 0.98; 10 to 20 runs with code 99; passing runs 210 to 260; complete | 22; 216.8 to 243.4; 8 of 8 | held, the count 2 above the range |
| F | T | 0.01; 15 to 35; complete | none; 17.0 to 22.1; 30 of 30 | held |
| F | W0 | 0.75; 180 to 260, or 20 to 60 "if yielding reliably schedules writer promptly"; wrong if no code 99 and median at most 60 | 0 of 30; 28 of 30 in 20 to 60, two at 69.1 and 70.4; 40.3 | **missed** by its own falsifier; the second range held |
| F | W2 | 0.03; 20 to 60; complete | none; all 30 in range; 30 of 30 | held |
| B | W0 | 181: at least one code 99, 50% | 0 of 30 | **did not occur** |
| B | W0 | 181: median of the passing runs above 60 ms, 55% | 40.3 (all 30 passed: the same number as the judge's measure) | **did not occur** |
| B | W2 | 182: no code 99 and median under 40 ms, 85% | 0 of 30; 28.1 | occurred |

All six voices put the chance of a code 99 at W = 0 at one half or more (B 0.50, F 0.75, D
0.80, A 0.85, C 0.85, E 0.95 or more). None occurred. The five other voices were right on
the baseline and on the control, for which voice B had recorded nothing, and all six on
W = 2.

What the voices wrote for this outcome, before it: A, E and F, that the window is then not
needed; C, that it is evidence against needing W = 2 on this surrogate and no proof for
production, and that it would drop the window "with complete capture and comparable service
gaps"; D, that it would prefer W = 0 if a later comparison in production confirms it. The
service gaps of the two arms are not comparable inside the burst (section 10, first two
points).

## 12. Deviations and notes

1. The pause of 02:52 to 03:13 for the owner's question. No run of this request fell in it.
2. The table script was corrected once before the runs (section 6).
3. `tml.exe --version` once at 03:18:46, for the identity record.
4. The reset of `last_activity` on an observed end of the process has nothing to act on with
   one program per run (section 3).
5. Voices C and D asked for a timestamp of every productive read, empty visit, yield and
   sleep. The tool keeps counts per run and the distribution of the time between passes, not
   a time for each pass. Stated as a limit; nothing was added after the predictions were
   read.
6. No timer resolution was changed. `Sleep(5)` lasted 16.0 ms (90th percentile of the
   baseline), the system's tick.
7. Nothing else departs from request 050.

## 13. Cost

The request was recorded at 02:45:32. The tools were written and checked by 02:52 and
self-tested at 03:13 (2 s). The pre-run record took 03:19 to 03:21; the 120 runs took 17 s;
the tables under 1 s; the identity checks 0.4 s each. The scoring and this record were
finished at 03:37. Wall clock from the request to the last run: 35 minutes, of which 21
went to the owner's question; 16 minutes more for the scoring and the records.

## 14. The next feasible code scope (RECOMMENDATION of voice B; the judge decides)

1. **The coordinator's loop only**: the passes of `execute_suites_parallel` and the sleep
   that ends each of them (`testing_coordinator.cpp`, 356 to 376 and 680 to 682).
   `Process::wait`, `kill()`, the final reads, the limits, the warnings and the limit thread
   stay as they are.
2. **One rule with one named constant W.** With W = 0 the same code is the plain rule. The
   locked reading gives no ground to prefer 2 ms on this workload. Two things separate the
   values for the runner and are not settled here: the unmeasured speed of the runner's
   pass, and the accessor that only W = 0 needs (section 10).
3. **Settle W in the runner, in one build.** The pacing is read once from one environment
   variable, used for the experiment: the old sleep, W = 0, W = 2. The arms then alternate
   run by run on the same binary, with no library swapped between them, and the binaries of
   record stay the outside check. This costs one build where two fixed values cost two.
   After the decision the variable is removed or kept as a documented setting: for the
   council to say. It is a switch in the product's code, and is named here for that reason.
4. **The trace line** of section 7 of the feasibility record, same switch: it measures what
   this screen cannot (the runner's pass, the time between two visits to a program, the
   handling of an ended program).
5. **The permanent test goes through the production loop**: one TML test in the tree that
   writes about 60 KB inside one test function, run by `tml test`. Five voices asked that
   the regression exercise the coordinator itself. The small C++ target for `Process` is
   separate work. With `wait()` unchanged its timing cases can only poll through a helper
   shared with the coordinator, which tests the helper and not the loop (voices C, D and E
   say so).
6. **The loop of `--unified`** is left as it is and said so, or given the same rule,
   reviewed and not measured: for the judge.

Predictions 183 to 195 of part 20 stand as recorded. Voice B does not adjust 187 or 188
after this result; new ones are recorded when the protocol of the build is locked.
