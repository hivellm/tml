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

Prediction phase only; no second critique round. Answer independently, at most 10000 characters. Label facts, hypotheses, recommendations. B's new source/artifact facts from queue/042-reply.md: 30 kept direct intern runs each emit 59,317 stderr bytes, 504 lines, including 500 INVALID FREE warnings. Warnings occur inside timed test function. Crash handler writes and FlushFileBuffers(stderr) before watchdog cancellation. Watchdog itself prints and flushes before TerminateProcess(99), possibly blocking on writer lock. Runner discards raw stderr/status for timeout classification. Failed cached intern executable can be rerun unchanged through actual runner by restoring saved result metadata between trials; cache pass otherwise skips execution. Kept msgpack executable differs from historical batch D artifact. Auto-reset event coalescence is permitted by code, but timeout after final flushed file outcome cannot explain missing outcome in this one-file intern program. External Windows semantics remain hypotheses until tested locally.
Fixed proposed experiment, same Windows PC and identical kept executable per paired comparison, no builds or product edits, within one hour. Hash compiler, executables and scratch scripts; preserve artifacts and result metadata under .sandbox/. OS probe tests event coalescence, default pipe capacity, flush blocking and actual Sleep(5). Fast-drain baseline: one reader thread per pipe, 30 runs per executable. Intern treatments: sleep:5 30 runs; exact:1, exact:5, exact:16 each 20; hold:5:250 (no read for 250 ms) 10. Msgpack treatments: exact:5, hold:5:50, hold:5:250 each 20. Actual cached intern runner 30 runs, restoring saved metadata between runs; require exe reusable and unchanged executable hash; stop on Building or unexpected artifact change. No --no-cache fallback. Surrogate lacks job object and suspended launch; distinguish it explicitly. Record raw stdout/stderr, exits, times, actual drain intervals, effective limits, started/completed file accounting and tool deadlines. Interleave paired controls/treatments where feasible; fixed counts, no extensions.
Thresholds from B protocol: intern mechanism sufficient if fast-drain baseline has 0/30 exit 99 and hold:5:250 has at least 8/10 exit 99 with program's own exceeded 100ms line. Runner-compatible event reproduced only if additionally natural drain arm has at least 3 exit 99 with basic outcome absent, cached actual runner has at least 3/30 timeout messages on unchanged reusable artifact, and durations overlap matching-period arm. Actual-runner messages still not retained raw exit status. At least one cached runner failure establishes fresh link unnecessary. Msgpack mechanism sufficient if hold:5:250 has at least 15/20 exit 99 with float_bin_ext open, while hold:5:50 and exact:5 each have 0/20; never historical attribution. Any baseline exit 99, absent induced failure, or unmet thresholds leaves relevant attribution unresolved, not refuted universally. Missing outcome/tool deadline never pass; post-corruption passes clear nothing. No measurement clears enum gate or measures repair sensitivity.
Record predictions for each arm and threshold before results: expected direction and counts/ranges or probability, including OS checks, baseline failures, induced failures, cached runner recurrence. State what each result can and cannot establish. Flag only fatal feasibility or validity defects requiring protocol correction; no scope expansion. B's predictions and other voices' predictions intentionally withheld.