W0 can become isolated production patch only if same-machine evidence separates pacing behavior from coordinator defects. G-217 blocks production acceptance of any claim that “all outcomes are correct” when fixture includes complete result events followed by nonzero exit; retain W0 only as candidate if that defect remains unchanged.

**FACT** — Runner supports up to eight concurrent programs, but no command-line control selects an exact concurrency level. Selection must create several programs, likely via `--no-suite`; `--test-threads` affects compile workers only. File 23, G-216.

**FACT** — Prior W0 evidence has no concurrent runner execution: every counted run had one alive program. File 23, section 3.

**RECOMMENDATION** — Smallest separating experiment: use existing experimental coordinator only, with old-rule baseline and W0 arm, and run identical already-built fixture binaries and identical inputs on same Windows machine. Select at least eight one-file programs with `--no-suite`, so runner fills its normal maximum if work remains. Do not alter concurrency limit, watchdogs, handles, enum code, libraries, or runtime code.

**RECOMMENDATION** — Build fixture binaries once through `scripts\build.bat`, preserve their byte identity with hashes recorded before baseline, W0, and cleanup checks. Run binaries from disk with result file handled as prior disk-start runs require. File 23, section 7 says this path exists and prior programs were checked unchanged.

**RECOMMENDATION** — Baseline must be pre-W0 old coordinator rule, not merely experimental binary with environment variable unset. Then run retained W0 with same fixture executables, selection, command line, environment except arm choice, and input files. This distinguishes code-path change from fixture rebuild or compiler variation.

**FACT** — Existing experimental build defaults to old rule when no variable is set; no build exists whose default is W0, and arm switch plus trace remain experimental. File 23, section 6.

**RECOMMENDATION** — Do not call default-arm experimental run sufficient old-rule baseline. Use actual unchanged old-rule executable if available. If unavailable, label comparison “experimental old-arm versus W0,” not historical baseline.

**RECOMMENDATION** — Add only temporary experimental diagnostics needed for proof:
1. Per-child monotonic start and end timestamps on same coordinator clock.
2. Per-child raw stdout and stderr byte capture written under `.sandbox/`, with binary-safe encoding or exact byte files.
3. Fixture ID, binary hash, argument list, exit status, timeout flag, parsed events, and final coordinator classification.
4. Per-read sequence record: child ID, stream, byte count, and order.

Remove all diagnostics before production patch. Do not leave `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, trace files, arm-selection code, or diagnostic output in production code.

**FACT** — Current trace records lifetime but lacks shared start/end instants, so it cannot directly prove overlapping lifetimes. File 23, section 4.

**RECOMMENDATION** — Define overlap as two child intervals satisfying `start_A < end_B` and `start_B < end_A` on this shared clock. Require at least one such pair in every accepted repetition. A mere “eight selected” result proves nothing.

**RECOMMENDATION** — Fixture set must contain these roles, all compiled with ordinary `tml test` leak checking enabled:
- Quiet valid-pass child. No user output beyond dispatcher events.
- Noisy valid-pass child. Emits literal stdout markers before, between, and after test-result activity where language semantics permit.
- Mixed noisy/quiet children concurrently.
- Silent no-result child that remains alive until existing coordinator limit classifies it as timed out.
- Child with trailing stdout bytes after complete result event.
- Child with complete result event followed by nonzero exit.
- Child with nonzero exit before any complete result event.

**FACT** — `println` writes stdout into same pipe as test events, and runner ignores non-event lines when parsing. File 23, section 2.

**FACT** — TML has no declared callable stderr API; runtime `eprint` and `eprintln` are not named by TML library or compiler sources. File 23, section 2.

**RECOMMENDATION** — Use stdout literal markers for deterministic fixture payload. Do not use `log::warn` for payload oracle: its time and address content varies. Do not use current burst construction for warning-free regression.

**FACT** — Burst warnings come from tracker invalid frees, and output varies in content across measured runs because warning lines contain time and addresses. File 23, section 1 and section 2.

**RECOMMENDATION** — Warning-free fixture means a TML fixture run under default leak checking, with tracker enabled, whose captured stderr has zero `INVALID FREE` lines and no other warnings. Do not pass `--no-check-leaks`, disable tracker, suppress warnings, or reinterpret warning output as acceptable. Voice B must first verify literal-only fixture emits zero tracker warnings under default test build; this is not established by dossier.

**HYPOTHESIS** — Literal `println` markers may avoid burst-style invalid frees. File 23 explicitly says allocation/free behavior of literal `println` is not measured. This hypothesis fails if one default-leak-check fixture run emits any tracker warning.

**RECOMMENDATION** — Use two independent oracles:
- Byte oracle: compare `.sandbox/` raw captured streams against fixture-specific expected byte protocol, including marker order, marker multiplicity, trailing marker presence, and no unexpected stderr. It must inspect raw bytes, not coordinator hash alone.
- Outcome oracle: independently parse expected result-event protocol and compare expected test states, process exit, timeout, retries, and coordinator final classification.

Coordinator trace hash/count is supporting evidence only, not independent byte oracle, because same coordinator under test produces it.

**FACT** — Current trace has only byte counts and FNV-1a hashes, and post-end stdout is not appended by `wait`; stderr is appended. File 23, sections 4 and 5.

**RECOMMENDATION** — Explicitly test trailing-byte handling with a marker whose expected location is after completed result event. Verify marker appears in raw stdout capture, then verify whether parser ignores it as intended. If marker is absent, report capture defect; do not infer pacing result.

**FACT** — Existing traces saw zero post-end reads on both streams in all counted ended programs. This does not prove post-end-byte handling. File 23, section 5.

**RECOMMENDATION** — Define genuine limit detection narrowly: silent child emits no result event, remains alive until coordinator existing limit action, has timeout flag or documented limit classification, and differs from nonzero-before-event child. Do not alter limit values. A naturally exiting child is not limit evidence.

**FACT** — Exit status determines crash/timeout only when one or more expected result events are absent. File 23, G-217.

**RECOMMENDATION** — Treat complete-event-plus-nonzero-exit as a locked known-bad baseline observation. Expected current outcome is coordinator pass despite nonzero exit, if fixture can be made. Record it as G-217 reproduction, not correct outcome, and do not repair it in W0 scope.

**RECOMMENDATION** — For nonzero-before-event fixture, expected outcome is crash for nonzero status other than limit status, or timeout for existing timeout status/flag. Voice B must establish exact fixture mechanism and expected status from existing language/test facilities before execution. If no existing TML mechanism can produce these cases, omit no requirement silently; mark fixture infeasible and retain W0 without production acceptance.

**FACT** — G-217 has not been reproduced, and no kept run combines complete passed events with nonzero exit. File 23, G-217.

**RECOMMENDATION** — Permanent regression should contain only warning-free TML fixture source and runner-level assertions that exercise real `tml test` coordinator path. A C++ `tml_process_tests` addition may be a synthetic coordinator fixture for byte-exact child behavior, but cannot substitute: it does not run through runner loop. File 23, section 3.

**RECOMMENDATION** — Proposed repetitions: 20 old-rule and 20 W0 runs, within one-hour cap. Accept W0 pacing claim only if every W0 run has: proven overlap, exact byte-oracle success, outcome-oracle success except explicit G-217 known-bad case, quiet/noisy mix success, trailing-byte success, and genuine-limit success. Require old-rule baseline to pass same non-G-217 oracle checks. Any mismatch is failure, not flake.

**HYPOTHESIS** — W0 will preserve bytes and classifications under concurrent noisy/quiet load because W0 changes pacing after observed progress, not parsing or classification. This is unmeasured. It is disproved by one W0-only oracle mismatch with identical fixture binary/input and a passing old-rule counterpart.

**HYPOTHESIS** — W0 may expose starvation or capture-order defects when several children start in one pass, because starts occur before reads and concurrent runner behavior is unmeasured. File 23, section 3. This is strongest risk. One failed overlap run, missing marker, wrong outcome, or limit misclassification disproves readiness.

**RECOMMENDATION** — Cleanup verification: rebuild through `scripts\build.bat` after removing experimental files and instrumentation; inspect source for `TML_EXPERIMENT_POLL_ARM`, `TML_EXPERIMENT_POLL_TRACE`, trace writers, and temporary timestamp/raw-dump code; run locked existing gates plus permanent regression on normal production path. Confirm no `.sandbox/` artifact is read by production code. Do not commit or push in this cycle.

Position changes if Voice B shows existing TML facilities cannot create trailing output or controlled nonzero exits after/before events, or cannot capture raw bytes independently without prohibited production changes. Then W0 may remain retained candidate with concurrent noisy/quiet and limit evidence only; it cannot receive production acceptance for full contract.
