# 27 — Found while planning the runner repair

**Question this file answers:** while checking whether the repair planned in
Cycle 7 of the council can be built (`llm-council/bench/2026-12-06-cycle7-feasibility.md`),
what else did the reading of the test runner show? Facts only.

**Short answer.** Two counting faults outside the cases of file 26. When a
test program cannot be started, the runner counts again the files of that
program that had already failed to compile (G-225). The `--unified` mode, off
by default, can end with exit 0 after its program crashed, could not start, or
failed to link (G-226). Neither was reproduced.

**How this was done.** Read on 2026-12-06 in the working tree of v0.3.96 (the
uncommitted runner change of Cycle 5 included); line numbers are the working
tree's, as in file 26. Unqualified line numbers are
`compiler/src/testing/testing_coordinator.cpp`.

---

## G-225 — A program that cannot be started has its uncompiled files counted twice

- CODE. Files that failed to compile are marked failed and counted once when
  the run is prepared (`failed++`, 176-187). If the program of their suite then
  cannot be started, every file of the suite is marked failed with "[X004]
  Failed to launch subprocess" and the whole file count is added to `failed`
  (446-454), those files included.
- INFERRED. "Failed" in the summary, the JSON report and the JUnit report is
  then higher than the number of failed files, and those files lose their
  compile error text. The exit status is 1 either way.
- NOT MEASURED.

## G-226 — `--unified` can end with exit 0 after a crash, a launch failure or a link failure

- CODE. The unified path (1021-1234) reads the program's exit status and drops
  it (1133); when the program cannot be started nothing is read (1107-1137); it
  counts pass and fail lines only (1184-1209), so a file with no such line is in
  no counter (1214-1223). `tml test` exits 1 only for failed, crashed or compile
  errors (`compiler/src/cli/commands/cmd_test.cpp` 257). A compile failure that
  reports no per-file error returns zero tests and no error count (1050-1057);
  `docs/patches/v0.3.67-0.3.76.md` 164 records the link-failure case and calls
  the mode "disqualified as the default".
- INFERRED. A run with `--unified` whose program crashes after some files, or
  never starts, ends with exit 0. The mode is off by default and no script,
  skill or gate passes it.
- NOT MEASURED.

## Also seen

- CODE. The process layer does not check the return of `GetExitCodeProcess`
  (`compiler/src/testing/testing_process.cpp` 369-371, 412-414, 466-468); a
  failed call would read the status as 0. Not known to happen.
