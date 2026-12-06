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
