I support bounded blocker-first B1 then B2. B1 likely proves existing outcome-classification defects in O, old, and W0; this blocks production acceptance without blaming W0. B2 should proceed only as separate preparation then smoke request.

**FACT** — B1 tests real coordinator route using cached child executables, with O run three times and old/W0 interleaved three times each. Missing outcomes block acceptance. Same defect in O, old, and W0 does not show W0 regression. `2026-12-06-cycle6-protocol-proposal.md` §1.3; feasibility §11.

**RECOMMENDATION** — Request 1: B1 preparation only. Stop if identity, cache route, parser control, or unexpected compilation fails. Request 2: B1 nine executions only, within one hour. Request 3: B2 edit/build/setup only. Request 4: B2 three direct smoke runs only. This keeps preparation distinct from execution and preserves stop artifacts.

## Independent predictions

Probabilities cover stated complete group of runs, not one child invocation.

| Event | Prediction | Falsified by |
|---|---:|---|
| B1 valid route and parser controls | 0.94 | Any unexpected compile, bad binary identity, missing cache-hit line, `g217_ok` not pass, or `g217_ok` duration not 1000 |
| `g217_exit3` falsely passes in all arms | 0.98 | Any arm reports non-pass, crash, or status-derived error for role |
| `retry_exit3` falsely passes in all arms | 0.95 | Any arm reports non-pass after retry, fails to retry, or reports wrong final role outcome |
| `silent_exit0` falsely passes in all arms | 0.99 | Any arm reports missing outcome, crash, failure, or anything other than pass duration 0 |
| `unresolved_exit3` correctly classified with exact error | 0.97 | Any arm reports pass, wrong error prefix/content, or no captured `ERR1-2` plus tail |
| Any W0-only outcome mismatch | 0.03 | One outcome mismatch occurs in W0 while corresponding old runs remain valid |
| B2 all smoke gates pass | 0.78 | Any direct run has nonzero exit, stderr bytes, malformed sequence, wrong payload byte, or wrong event ordering |

**HYPOTHESIS** — B1 route/parser-control probability is below certainty because cache naming, placeholder discovery, and copied-child filename role selection must all agree. Code supports route design, but no execution has checked these exact identities. Voice B must check driver logs, hashes, cache-hit lines, and report names.

**HYPOTHESIS** — `g217_exit3` false-passes in every arm. Whole-file classification ignores status once all test results resolve. This behavior applies before pacing choice. Falsifier: any report gives non-pass or records exit 3 as outcome failure.

**FACT** — Whole-file path checks abnormal status only when unresolved tests remain; once all tests resolve, reported status is not read. Feasibility §1, G-217.

**HYPOTHESIS** — `retry_exit3` false-passes in every arm. First whole-file invocation leaves test unresolved and triggers indexed retry; indexed invocation emits pass event then exits 3. One-test path does not inspect exit status after `got_event`. Falsifier: trace lacks one requeue, report is non-pass, or final indexed pass is rejected.

**FACT** — Unstarted tests are requeued with `--test-index=N`; one-test path reads status only when no result event was received. Feasibility §1.

**HYPOTHESIS** — `silent_exit0` false-passes in every arm. No-event exit-0 whole-file branch marks all tests passed, with duration 0. Falsifier: any arm reports non-pass or duration differs from 0.

**FACT** — Exit 0 with no events marks all tests passed; no-event pass keeps duration 0. Feasibility §1, G-220.

**HYPOTHESIS** — `unresolved_exit3` classifies correctly in every arm with exact synthetic stderr. It leaves started test unresolved and exits nonzero, matching crash branch. Falsifier: report error differs from `[X003] CRASH: ` plus exact oracle stderr, or role passes.

**FACT** — Started unresolved test after nonzero exit becomes `[X003] CRASH: ` plus captured stderr, or fallback exit-code text if stderr empty. Feasibility §1.

**HYPOTHESIS** — W0-only mismatch is unlikely in B1. Old and W0 differ only in pause behavior after progress/end; fixture outputs are small and deterministic. B1 does not establish exact captured bytes or confirmed-live concurrency. Falsifier: valid old results match expected outcomes while any matched W0 result differs.

**FACT** — Old uses 5 ms sleep after pass when no child ended; W0 removes pause after progress or end and otherwise uses same 5 ms sleep. Old also performs extra `pending_output_bytes()` calls and tracing. Feasibility §5.

**HYPOTHESIS** — B2 smoke passes more likely than fails after rewrite to literal `println` only. Literal strings avoid documented heap-producing paths, but tracker output and exact stream order remain unmeasured. Falsifier: any smoke run violates exit 0, zero stderr, or exact source/dispatcher-derived stdout sequence.

**FACT** — Literal `println` writes through C library buffering; source review says literal loop allocates and frees nothing. Tracker behavior and payload/event pipe ordering remain unmeasured; B2 smoke exists to measure both. Feasibility §6.

## Expected B1 per-role outcomes

**HYPOTHESIS** — In O, old, and W0, each of three runs should report:

- `g217_ok`: pass, duration 1000.
- `g217_exit3`: false pass, duration 1000; raw exit 3 visible in old/W0 trace only.
- `retry_ok`: pass after one retry; indexed retry pass duration 1000.
- `retry_exit3`: false pass after one retry; indexed retry raw exit 3 in old/W0 trace.
- `silent_exit0`: false pass, duration 0.
- `unresolved_exit3`: crash, exact `[X003] CRASH: ` plus oracle stderr.

**FACT** — These are protocol’s code-derived expected outcomes. `2026-12-06-cycle6-protocol-proposal.md` §1.2.

## Fatal protocol defects

**RECOMMENDATION** — No fatal B1/B2 protocol defect found under locked reading. Do not add exact-byte, pipe-drain, or concurrency conclusion to B1.

**FACT** — B1 trace has counts and FNV diagnostics, not exported buffers; exact byte verdict needs later raw export. Feasibility §8; protocol §1.3.

**RECOMMENDATION** — Treat any B1 false pass as acceptance blocker, even if equal across O, old, and W0. Record defect as pre-existing if O also shows it. Do not repair classification or weaken acceptance contract in this cycle.

**FACT** — Locked contract says missing outcomes and incorrect statuses block acceptance; same defect in reference does not establish W0 regression. Feasibility §11; request locked reading.

Evidence changing position: valid B1 results showing non-pass classification for `g217_exit3`, `retry_exit3`, or `silent_exit0` would overturn core predictions and require source/protocol identity investigation before any acceptance conclusion. Three clean B2 direct runs would raise confidence in literal burst fixture, not prove coordinator concurrent capture.
