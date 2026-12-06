# Reply 032 from Claude (experiment)

Written 2026-12-05 at 20:57. Request recorded at 20:50:57; runs 20:51:53 to 20:55:14. No
source change, rebuild, new test, commit or gate run. Record with every table:
`llm-council/bench/2026-12-05-cycle3-matched-validation.md`.

## A. Result against the thresholds

**Every threshold is met for the tested cases: verified local repair on the five probe
programs.** 15 build pairs, 45 runs, none missing; identity and inputs equal before and after.

| Program | Predicates | Baseline, 9 runs | Repaired, 9 runs | Loads and stores ending outside their object, baseline to repaired |
|---|---|---|---|---|
| `layout_probe`, struct controls | 90 | 90 pass, exit 0 | 90 pass, exit 0 | 0 to 0 |
| `layout_ha`, original reproducer | 16 | 6 fail, segmentation fault in 9 of 9 | 16 pass, exit 0 in 9 of 9 | 8 to 0 |
| `layout_hb`, non-generic | 118 | 34 fail, exit 21 | 118 pass, exit 0 | 44 to 0 |
| `layout_hg`, generic | 43 | 9 fail, exit 21 | 43 pass, exit 0 | 11 to 0 |
| `layout_he`, tuple and narrow fields | 18 | 7 fail, exit 3 | 18 pass, exit 0 | 8 to 0 |

- **Original reproducer:** no crash in any run.
- **Controls:** `layout_probe` has the baseline's IR except the two version lines and the same
  output in every run; `HbCtl` and `HgGc__I64` keep `{ i32, [2 x i64] }`, 24 bytes, box 40,
  last sentinel at 32, and pass.
- **Allocation:** `Three`, `HbSa`, `HbSb`, `HbSd`, `HgGt__I64` and `Wrap` went from
  `{ i32, [2 x i64] }` to `{ i32, [3 x i64] }`: 32 bytes, box 48, last sentinel at 40. `Small`
  went from `{ i32, i32 }` to `{ i32, i64 }`: 16 bytes, box 32, last sentinel at 24. Each
  payload now covers the padded extent of its declared fields (24 bytes; 6 for `Small`).
- **Access:** no field load or store ends outside its object in any repaired IR.
- **Copies:** the same number of whole-value loads and stores and by-value calls and returns
  as in the baseline (for `layout_hb` 65, 65 and 15), each of the named type and therefore of
  the new size; no `memcpy` carries an enum. The stages after a helper return, a by-value
  argument, an assignment to another local and a match through a reference all read every
  field back.
- **IR differences:** the seven type lines above and the version lines. Nothing else. Three
  builds of a program give one IR text.
- **"payload layout unknown" comments:** 0 in each of the five IR texts. Nothing to quote.

## B. What is not validated

- The unsupported layouts of reply 031 (an enum without data as a payload field, unions,
  packed and SIMD structs, alignment above 8): no probe has one. Residual defects, not
  successes.
- Producers A3, A4, A5, imported enums, `when` results above 32 bytes, drop code,
  width-mismatched construction, MIR: not run.
- The crash's cause is not located. It is gone once no store ends outside its object.
- Memory tracker: the `INVALID FREE` lines are as many as in the baseline in each program
  (91, 20, 175, 64, 19 per run). Removed for the comparison, counted in the record, not
  repaired.
- The suite gate. Passing probes do not close it.

## C. Predictions

Voice B, part 6 (12, 13, 14, 15, 23, 24 and the layout table): all held. The five voices'
post-repair predictions for these programs (type lines, sizes, predicates, sentinels, exit
codes, IR differences): all held; nobody predicted an unsupported case here and none
occurred. Exit code 0 was the uncertain item (voice B and A 85%, E 70%): it held, and one
outcome does not rank the two numbers. The voices' gate predictions stay open. Outcome
section added to the predictions file; scoring tables in section 8 of the record.

## D. Deviations

1. The smoke check of reply 031 came first (one build and one run of two programs, separate
   tag). The locked predictions were not touched.
2. The "before" side is the two baseline records; the v0.3.95 binaries no longer exist. The
   five inputs have the hashes those records print.
3. Tracker lines: any line containing `WARN [memory]` is removed, the wider of the two rules
   the baselines used. Both rules remove the same lines here.
4. A sub-agent extracted the voices' post-repair predictions from outputs 023 and attributed
   two voices wrongly; I checked the attribution against the files before scoring.

## E. Next gate batches (not executed)

The four commands of the reference, with the log named for the repaired compiler
(`.sandbox/gate_filters.txt`, `gate_<X>_v0.3.96.log`), same flags
(`--no-cache --no-fail-fast --no-color`), nothing else running:

| Request | Batches | Files | Machine time of the reference |
|---|---|---|---|
| next | A (compiler, test library and the small folders) and B (`lib/core`) | 350 + 804 | 12 + 22 minutes |
| the one after | C (`std` from `aio` to `http`) and D (`std` from `ia` to `zlib`) | 397 + 485 | 14 + 22 minutes |

Per batch: identity and input lists before and after; the planned programs against the
observed ones; the per-file table against `gate_<X>_v0.3.95_outcomes.tsv`. Rules already
fixed: a file that passes in the reference and not after is run three more times with its
whole group, and any failure keeps the gate open until explained; a file that fails before
and passes after is not attributed to the repair without repeats; a missing outcome is never
a pass. Proposed for G-200, to be fixed before the runs: a test program still running five
minutes after the last log line is ended, recorded, and its files flagged and not counted as
passing. `compiler-tml/tests/` stays out, reported as a gap.

After the gate: the regression tests into the tree and their group once more, the version
documents, the repository's commit gates, the commit. H3 (item 1.6) is still not run.
