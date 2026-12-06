## Position

Recommend bounded diagnostic, not blocked closure. Failure already well-localized to machine state, but attribution rests on one load sample and an after-the-fact alternation; cheap matched-pair experiment under controlled load separates patch sensitivity from machine state in under one hour. Gate stays blocked until diagnostic runs; original failures stay in verdict permanently, whatever outcome.

## Facts relied on

- FACT (R1 results §1, §4): first set 3 runs, W0: 54/55 exit 1, 55/55, 53/55 exit 1. All failures time bounds in drain fixture. CPU 77–84% busy with other work when sampled right after set.
- FACT (R1 results §4): two minutes later, before-binary and after-binary alternated (before, after, before, after): 21/21, 55/55, 21/21, 55/55, matching times. Second set 3/3 green at load 54/54/66%.
- FACT (R1 results §4): slowness sat in children themselves: 256 KiB stdout child ended 1,016–1,657 ms after launch vs 22 ms baseline; whole runs 9.8–22.5 s vs 4.4 s baseline.
- FACT (R1 results §3, §8): no drain test calls new code; nothing calls finalizer yet (wiring is R2). Only tracked change: 2 CMake lines; binary grew 1,968,640 → 2,216,448 bytes.
- FACT (lock, Evidence): runner DLL in cache hash; real `tests.json` untouched here and unchanged.
- FACT (lock, Decision): later green runs alone do not erase failures; failure blocks next stage; report exact mismatch, do not weaken oracle.

## Hypotheses (separate)

- H1 (voice B's): failures from external machine work, possibly plus first-launch scanning of freshly built binary. Supported: children slow inside their own runtime; dead code cannot slow them; both binaries recovered together two minutes later.
- H2 (mine): Windows Defender or indexer scanning newly built 2.2 MB exe. Not separated from load in current data. Diagnostic below weakly probes this via cold arm, but cannot fully separate it; stated as limitation.
- H3 (must be excluded): patch sensitivity — some property of post-R1 binary (layout, size) degrades process spawn or drain timing. Mechanistically implausible since code path untouched, but only matched measurement excludes it.

## Diagnostic: matched-pair alternation under controlled load

Design. Two arms: quiet and induced-load. Each arm: 6 pairs, order ABBAAB… alternating `c7_fixture_before_r1.exe` and current `tml_process_tests.exe`, W0 arm, `--gtest_filter=ProcessDrain*` (exact filter from R1 logs). Induced load: spawn busy Python worker processes (Python already used for identity scripts; no new C/C++) targeting roughly 75–85% CPU, matching observed historical range 77–84% — not arbitrary, anchored to measured failure condition. Sample CPU before each run by same method used at 07:48/07:49. All logs under `.sandbox/c7_r1_diag_` prefix. No `tests.json` swap needed (runner not involved). Estimated time: drain suite 4.4 s quiet, up to ~22 s loaded; 24 runs plus sampling and build of nothing ≈ 10–15 minutes. Well inside hour.

Baseline/inputs: same machine, same two binaries (kept before-copy hash `e248d91e`, after hash `2ede8939`), W0, same filter. Metrics per run: (a) the three historically failing assertions' measured values (Both256KiB duration; child end-to-launch latencies at lines 734/785), (b) whole-run wall time, (c) stdout-child end latency, (d) pre-run CPU sample.

Thresholds and prediction, before execution: compute per-pair ratio after/before of median wall time and of worst child latency. Prediction: quiet arm ratio within [0.95, 1.05]; load arm ratio within [0.90, 1.10]; both binaries degrade together under load, with absolute values in the failure range observed at 07:46–07:47 (child latency >600 ms at least once in load arm). Prediction proved wrong if ≥2 of 6 load pairs show after/before wall ratio >1.10 while quiet arm stays ≤1.05 — that is patch sensitivity and blocks closure. Secondary prediction: at least one load-arm run fails a timing bound on *both* binaries; if load arm never reproduces failure on either binary, induced load does not match historical interferer and diagnostic is inconclusive, not exculpatory.

## Does this separate patch sensitivity from machine state without reproducing historical load?

Yes for the discrimination that matters. Patch effect is binary-specific and persistent; machine-state effect is arm-specific and hits both binaries. Paired alternation under controlled load separates these two cleanly without recreating the unknown historical interferer: if after-binary matches before-binary under load, patch sensitivity is excluded at test resolution. What it cannot do: prove the 07:46 failures were caused by that specific historical load. Strongest limitation: synthetic CPU load may not match the historical interferer's type (AV scan, disk I/O, priority inversion); a "both binaries equal" result excludes the patch but attribution of original failure to external load remains inference, not demonstration. Mitigation: cold arm optional — run each binary once immediately after `touch`-equivalent (rebuild already changed hash; skip; note as unprobed).

## Verdict handling

Original first-set failures preserved verbatim in record; no green rerun erases them (lock, Decision). If diagnostic confirms prediction: R1 ruled as "contract 34/34 ×10 green; drain first set failed under measured external load 77–84%, matched-pair evidence excludes patch sensitivity, original failures retained"; judge may then authorize R2. If diagnostic shows after/before >1.10 in load arm: blocked closure — exact missing evidence is which R1 artifact (binary growth of 247,808 bytes, new object file) perturbs spawn/drain path, plus disassembly-level diff of `tml_process_tests.exe` sections; do not proceed to R2.

## Recommendation

Run diagnostic as next one-hour request before R2. Cheapest discriminating experiment available: no build, no new code, reuses kept before-binary. No cheaper option separates H1 from H3: static argument "dead code cannot affect timing" ignores binary-identity effects (AV scan, layout), which only measurement excludes. If judge declines diagnostic, then blocked closure is correct ruling, because gate failure stands unexplained by measurement and lock forbids retry-until-green.
