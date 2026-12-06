# 21 — Found while reviewing the planned change to the runner

**Question this file answers:** before the way the runner reads a test
program's output is changed (Cycle 5 of the council), the code around it was
read once more against the proposals of the council's voices. What did that
reading turn up that is not the delay itself?

**Short answer.** Three things, none repaired. The checksum the compiler
calls CRC-32C is not CRC-32C: half of its table differs from the standard
one. The runner never closes what it holds of a test program that ended by
itself, so the group that would end that program's own child processes stays
open until the whole run is over. And the routine other parts of the compiler
use to wait for a helper program reads that program's output at most once
every 50 ms.

**How this was done.** Request 048 of the council judge
(`llm-council/active_judge/queue/`), on the working tree of v0.3.96. No
compiler and no test program was built or run; one script that only reads
files compared the checksum tables. The review itself is in
`llm-council/bench/2026-12-06-cycle5-feasibility.md`. Labels: **MEASURED**
(computed or counted on this date), **CODE** (read in source by the author of
this file), **INFERRED**, **NOT MEASURED**.

---

## G-209 — The compiler's "CRC32C" table is not the CRC-32C table

**Evidence.**

- MEASURED. The 256 entries of `CRC32C_TABLE`
  (`compiler/include/common/crc32c.hpp:34-66`) were compared with the table
  generated from the CRC-32C polynomial. Entries 0 to 128 are equal; the 127
  entries from 129 to 255 all differ (index 129 is `70BDBF7B` in the header
  and `709DB87B` in the standard table).
- MEASURED. With the standard table, none of the values the runner saved in
  its result file could be reproduced. With the header's table and the
  header's byte-by-byte loop, a script reproduces the saved flags value
  (`f95ba00a0000001b`, the text `coverage=0,max_per_suite=25`) and the saved
  compiler value (`a0ede97400000031`, from the 71,857,664 bytes of
  `tml_compiler.dll` and the version text).
- CODE. The function is used for the keys of the test cache
  (`compiler/src/testing/testing_test_cache.cpp`), of the incremental
  compilation (`compiler/src/query/query_fingerprint.cpp`, `query_incr.cpp`,
  `query_context.cpp`), in the saved module format
  (`compiler/src/types/module_binary.cpp`), and for names used by the launcher
  and the daemon. The file has three commits, the first of 2026-02-02.

**What it means.** INFERRED: inside one build of the compiler the function is
consistent, so the caches work. It is not CRC-32C: no standard tool and no
processor instruction for CRC-32C gives the same value, and a faster
replacement that is a real CRC-32C would change every key at once. The
guarantees a CRC gives about detecting changed bytes are not known to hold
for a table that no polynomial generates.

**Not measured.** Whether the 127 entries follow a pattern (a copy error of
one column, for example) and how the table came to be. Whether two different
inputs collide more often than with a real CRC.

## G-210 — The runner keeps the handles of every test program that ended by itself

**Evidence.**

- CODE. For each program it starts on Windows the runner holds four handles:
  the process, a job that contains it, and the read ends of two pipes
  (`compiler/src/testing/testing_process.cpp:50-55`). They are closed in one
  place only, `kill()` (`:470-474`). The destructor calls `kill()` only for a
  program that has not ended (`:85-89`); seeing the end of a program
  (`:355-374`) and waiting for it (`:376-425`) close nothing.
- CODE. The job is created so that closing it ends every process in it
  (`JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE`, in `launch`, `:245-353`).

**What it means.** INFERRED: four handles stay open for each finished test
program until the runner itself exits; a full run starts a few hundred
programs. And the protection the job was made for does not act when a test
program ends normally: a process it started and left behind lives on until
the runner exits. Such a process holds the write ends of the pipes it
inherited, and the runner's last read of a finished program waits for the
pipes to be closed, in the one thread that serves every other test program.

**Not measured.** The handle count of a runner during a full run. Whether any
test in the tree leaves a process behind. The UNIX half of the file was not
read for this.

## G-211 — `Process::wait` reads a helper program's output at most once every 50 ms

**Evidence.**

- CODE. `wait(timeout)` loops: read what the two pipes hold, then wait up to
  50 ms for the process to end
  (`compiler/src/testing/testing_process.cpp:385-411`).
- MEASURED (file 19). A pipe created this way holds 4,096 bytes and a writer
  waits once it is full.
- CODE. Two parts of the compiler depend on that loop for a whole result: the
  stage runner, which reads the stage's result from its standard output
  (`compiler/src/pipeline/tml_stage.cpp:146-151`, `:213-228`, limit 300 s),
  and the path that lets the parser written in TML do the parsing
  (`compiler/src/query/query_core.cpp:274-285`, limit 30 s, only with
  `--stage=parser:tml`). The test runner calls it only after a program has
  ended.

**What it means.** INFERRED: a helper that writes in small pieces is read at
about 80 KB a second on each stream. Under the 30 s limit a result above
about 2.4 MB written that way cannot arrive in time. The default path of the
compiler does not use these two callers.

**Not measured.** The rate itself. How the parser written in TML writes its
result; a program that hands over its whole result in one write may not be
slowed.
