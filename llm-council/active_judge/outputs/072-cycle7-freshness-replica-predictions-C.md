**RECOMMENDATION** — Keep selected replica bounded and diagnostic only; no result clears R1 or authorizes R2. **HYPOTHESIS** — Both programs remaining normal is most likely outcome, and any observed symmetric slowdown would not establish historical cause.

### Locked forecasts

**HYPOTHESIS** — Probabilities for reply 070, section 6 outcomes are:

| Outcome | Probability |
|---|---:|
| (a) Symmetric reproduction | 0.23 |
| (b) Both normal throughout | 0.57 |
| (c) P-only sensitivity | 0.04 |
| (d) Inconclusive, including invalid or stopped execution | 0.16 |
| **Total** | **1.00** |

**HYPOTHESIS** — Modal prediction is **(b)**. Any valid classification other than (b) disproves that categorical prediction; probabilities remain forecasts, not acceptance criteria.

**HYPOTHESIS** — Conditional on at least one run showing child timing inflation, probability that `cmd.exe` timings also inflate in **every such run** is **0.72**. One run with inflated child timings but normal `cmd.exe` timings disproves this universal prediction. If no child timings inflate, this forecast remains untested rather than confirmed.

**FACT** — Saved failure-window runs showed slow `cmd.exe` launches as well as slow fixture children; later execution of unchanged P returned to normal timings. This supports predicting shared timing response but does not measure replica reproducibility. Source: `070-reply.md`, sections 3–4.

### Classification and execution blockers

**RECOMMENDATION** — Treat original assertion failures as primary classification evidence. Before execution, save exact normal bounds, metric names, corresponding saved-log locations, and comparison rules for every descriptive “outside normal range” observation. Do not derive bounds from replica results.

**FACT** — Reply 070 provides some normal timing ranges, but section 6 does not enumerate exact saved bounds for every proposed child/control comparison. Source: `070-reply.md`, sections 3 and 6.

**RECOMMENDATION** — Resolve this missing classification detail before scheduled execution. Use strict exceedance of pre-recorded upper bounds for timing inflation. A run with an assertion failure remains a failure even if controls remain normal; do not require control inflation to recognize original assertion failures.

**EXTERNAL (unverified)** — Appended bytes can be ignored by executable loading while still affecting other executable-handling behavior; loader equivalence alone does not establish behavioral equivalence. Voice B must check this toolchain’s actual appended images and verify whether fixture code reads its own file or selects behavior from executable names.

**RECOMMENDATION** — Minimal validity check: create separate sacrificial appended U and P images in `.sandbox/`, using selected tail format and names without `_c6_`, and exercise their existing test-listing mode before scheduled files are created. Compare reported test inventories with corresponding originals, inspect appended-file structure against originals, and confirm fixture routing and absence of self-file reads from code. Never launch scheduled replica images during validation. If existing listing mode is unavailable or checks fail, stop and classify execution under (d), rather than inventing another test branch.

**HYPOTHESIS** — This check can reject obvious loader, registration, or routing failures, but cannot prove complete runtime equivalence. Separate validation images can also affect shared machine state; they avoid prewarming scheduled image identities, not every shared resource.

### Interpretation limits and gate

**FACT** — Selected protocol has write cycles but no matched no-write cycles. Source: `070-reply.md`, section 6.

**RECOMMENDATION** — Describe outcome (a) as **observed symmetric response under replica conditions**, not proof that archive/image freshness caused slowdown. Replica cannot establish historical cause or exclude transient interaction involving patch.

**FACT** — Original R1 runs contained timing assertion failures, and lock requires failures to block next stage without weakening oracle. Sources: `2026-12-06-cycle7-r1-results.md`, section 4; `15-cycle7-accounting-protocol-lock.md`, Decision and R1 requirement.

**RECOMMENDATION** — Preserve those failures regardless of replica outcome. No result authorizes R2.

**RECOMMENDATION** — No additional spending dissent is entered for this already-selected bounded experiment. Evidence that would change interpretation is valid repeated symmetry, repeated P-only sensitivity, or failed loader/routing validation; none changes historical gate. Only contemporaneous evidence from original failure window could strengthen historical attribution.
