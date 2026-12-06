I predict both candidates can qualify, but W0 has less evidence because surrogate result does not measure compiled coordinator pass timing. I prefer W0 only if production replay shows zero code99 and all preservation gates; otherwise W2 is safer retained repair.

**FACT** — Surrogate baseline Sleep(5) produced code99 in 22/30. W0 and W2 produced zero code99 in 30/30 each. W0 still slept during every output burst; W2 never slept while stderr remained partly read. `cycle5-quiet-window-screen-results.md`, sections 8–10.

**FACT** — Prior claim that W0 necessarily reaches an empty pass before writer wake-up is contradicted for surrogate reader: only 36/2,667 productive-or-ended passes were followed by empty pass. `cycle5-quiet-window-screen-results.md`, section 9.

**FACT** — Surrogate does not establish runner behavior. Runner pass duration remains unmeasured; W0 requires drained-byte accessor because `is_done()` and cross-stream reads can retain bytes until next pass. W2 gets another pass during quiet window even without accessor, though locked protocol requires same accessor in both candidates. `cycle5-quiet-window-screen-results.md`, section 10; `cycle5-feasibility.md`, sections 2–3.

**HYPOTHESIS — Baseline reproduction, O.** Probability O has at least 10/30 code99 endings: **0.88**. Expected code99 range: **14–25 of 30**. Disproved if O has fewer than 10/30, because protocol then declares weak baseline.

**HYPOTHESIS — Baseline reproduction, A.** Probability A has at least 10/30 code99 endings: **0.82**. Expected code99 range: **12–24 of 30**. Trace may perturb timing, but prior real-run reproduction and surrogate baseline support reproduction. Disproved if A has fewer than 10/30.

**HYPOTHESIS — Joint usable baseline.** Probability both O and A meet threshold: **0.74**. This is not product-independent: same machine state and workload make their results correlated. A weak O/A baseline makes all candidate results inconclusive under locked protocol.

### W0 prediction

**HYPOTHESIS — W0 interning code99 gate.** Probability W0 has 0/60 code99: **0.78**. Probability 1–9/60: **0.17**. Probability at least 10/60: **0.05**. Expected range: **0–3 code99 of 60**, conditional on valid baseline. This reverses prior expectation of W0 failure; surrogate result screened out that production claim. It does not prove zero production failures.

**HYPOTHESIS — W0 raw exit, capture, and status preservation.** Probability all 60 runs retain raw exit 0, time-limit-free classification, and 59,820 stderr bytes: **0.97**. Probability of new mismatch against passing baseline: **0.02**. Probability missing or invalid recorded outcome: **0.01**. Exact checksum equality across real runs is not expected or required because warning addresses vary. Disproved by any candidate mismatch against passing A/O baseline or fixture failure.

**HYPOTHESIS — W0 focused target.** Probability all baseline functional cases pass and candidate target is green three times, including coordinator output-burst regression: **0.93**. Probability exactly one timing failure: **0.06**. Probability stronger fixture failure: **0.01**. Shared helper tests pacing helper; permanent TML regression is required to test actual coordinator path. `cycle5-feasibility.md`, sections 8–9.

**HYPOTHESIS — W0 silent-control gate.** Probability silent control yields raw99 and time-limit classification in 10/10: **0.99**. Expected silent polling rate: at or below A, therefore below 1.5× A. W0 does not add 2 ms yield window, so it should not increase idle polling relative to old pacing after first idle pass. Disproved by any silent-control non-time-limit result or polling rate above threshold.

**HYPOTHESIS — W0 CPU gate.** Probability median runner CPU is no more than A median plus 100 ms: **0.96**. Expected median difference: **0 to +35 ms**. W0 busy-polls only while output remains active; interning burst is short in surrogate. Windows CPU accounting granularity may obscure small differences. `cycle5-quiet-window-screen-results.md`, section 10.

**HYPOTHESIS — W0 qualification.** Probability W0 qualifies, conditional on usable O/A baseline: **0.70**. Probability of revise: **0.22**. Probability reject: **0.08**. Unconditional probability of qualification under full protocol: **0.52**, driven mainly by baseline reproduction uncertainty.

### W2 prediction

**HYPOTHESIS — W2 interning code99 gate.** Probability W2 has 0/60 code99: **0.90**. Probability 1–9/60: **0.08**. Probability at least 10/60: **0.02**. Expected range: **0–1 code99 of 60**, conditional on valid baseline. W2 had zero code99 in 30 surrogate runs and avoided sleeps during partially read stderr. `cycle5-quiet-window-screen-results.md`, sections 8–10.

**HYPOTHESIS — W2 raw exit, capture, and status preservation.** Probability all 60 runs retain raw exit 0, time-limit-free classification, and 59,820 stderr bytes: **0.98**. Probability new capture/status mismatch: **0.015**. Probability missing or invalid recorded outcome: **0.005**. Disproved by any mismatch against passing baseline or fixture failure.

**HYPOTHESIS — W2 focused target.** Probability all required fixture runs and three candidate target runs pass: **0.95**. Probability exactly one timing failure: **0.04**. Probability stronger fixture failure: **0.01**. Quiet window should remove in-burst Sleep(5) delays measured in surrogate. `cycle5-quiet-window-screen-results.md`, section 10.

**HYPOTHESIS — W2 silent-control gate.** Probability silent control yields raw99 and time-limit classification in 10/10: **0.99**. Expected silent polling rate: no more than A after initial 2 ms window expires, therefore below 1.5× A. Disproved by any silent-control non-time-limit result or rate breach.

**HYPOTHESIS — W2 CPU gate.** Probability median runner CPU is no more than A median plus 100 ms: **0.86**. Expected median difference: **+10 to +80 ms**. W2 yields repeatedly for quiet-window duration after activity, so CPU cost exceeds W0 risk. Surrogate processor-time data cannot rank arms because Windows reported coarse increments. `cycle5-quiet-window-screen-results.md`, sections 8 and 10.

**HYPOTHESIS — W2 qualification.** Probability W2 qualifies, conditional on usable O/A baseline: **0.72**. Probability revise: **0.21**. Probability reject: **0.07**. Unconditional probability of qualification: **0.53**.

**RECOMMENDATION** — Execute locked protocol unchanged. No execution-blocking ambiguity found.

**RECOMMENDATION** — Prefer W0 if W0 has 0/60 code99, all capture/status and fixture gates pass, and CPU/silent gates pass. W0 then has smaller permanent behavioral change than W2.

**RECOMMENDATION** — Prefer W2 if W0 has any code99, timing failure, CPU breach, or preservation mismatch while W2 qualifies. W2 then has direct evidence that quiet window closes observed in-burst sleep gap.

**RECOMMENDATION** — Retain neither if baseline is weak, identity/cache proof fails, fixtures incomplete, machine disturbed, or neither candidate qualifies. Do not convert surrogate W0 success into production claim.

**Evidence that changes preference:** W0 zero-code99 production replay plus lower CPU favors W0. Any W0 nonzero code99 with clean W2 favors W2. W2 CPU breach with clean W0 favors W0. Any new capture/status mismatch or silent-control failure rejects affected candidate regardless of interning speed.
