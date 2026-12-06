# 16 — Found while repeating the files that stopped passing after the enum repair

**Question this file answers:** after the enum repair of file 11 the suite was
run again and five files that passed before did not pass. Their folders were
repeated. What do those five files show that is not about the enum defect?

**Short answer.** Three things, none repaired, all older than the repair.
The time limit that ends a normal test is one tenth of a second, and the
runner reports it as ten seconds; tests that take about that long pass or
fail by chance, and more often under load. A test file that runs after a
crash in the same test program can be reported as passing although it fails
on its own. And every test of the MessagePack library frees the same buffer
twice.

**How this was done.** Request 036 of the council judge
(`llm-council/active_judge/queue/`), 2026-12-05, on v0.3.96 before its commit
(sources of `55f1bd2c` plus the enum repair). The runs, the direct runs of the
built test programs and the generated code read are recorded in
`llm-council/bench/2026-12-05-cycle3-candidate-repeats.md`. Labels:
**MEASURED** (run or counted on this date), **CODE** (read in source by the
author of this file), **INFERRED**, **HYPOTHESIS** (nobody ran it).

---

## G-201 — A normal test has 100 ms; the runner says 10,000 ms

**Evidence.**

- CODE. The entry of a test file sets the limit before each test function:
  10,000 ms for a test marked `@slow_test`, 100 ms for any other
  (`compiler/src/codegen/llvm/core/generate_entry.cpp:609-611`).
- CODE. A thread in the test program waits that long for the test to finish.
  If it does not, the program prints
  `TIMEOUT: test exceeded <limit>ms limit — killed` with the limit applied and
  ends itself with exit code 99
  (`compiler/runtime/core/essential.c:1259-1281`).
- CODE. On exit code 99 the runner gives the file that had started the text
  `[X002] TIMEOUT: test exceeded <N>ms limit — killed`, where N is its own
  option `--per-test-timeout`, 10000 by default
  (`compiler/src/testing/testing_coordinator.cpp:480-506`,
  `compiler/src/cli/commands/cmd_test_args.cpp:108`). The program's own
  message is not shown.
- MEASURED. The test program of `lib/std/tests/crypto/`, started as the
  runner starts it: ended with exit code 99 in 3 of 6 runs alone and in 52 of
  60 runs with four copies at once. Each time the program itself printed
  `exceeded 100ms limit`. The file running was `kdf` 27 times, `dh` 13, `key`
  12, and `dh_set_pubkey`, `sign` and `rsa` once each. In the complete runs
  `dh`, `kdf`, `rsa`, `sign` and `key` take 37 to 919 ms per file; they
  generate keys.
- MEASURED. In the gate runs of the day the ten-second text was the outcome
  of `crypto/rsa`, `crypto/key`, `intern/basic` and `alloc/heap_set_fmt`,
  each in a program that ran for 0.13 to 2.1 seconds in all, by the runner's
  own saved durations.
- MEASURED. `lib/std/tests/intern/basic.test.tml` takes 3 to 5 ms and its
  program was never ended in 710 direct runs. Under the runner it was ended in
  two of five runs.

**What it means.** A result reported as a ten-second time-out is a test
function that took more than a tenth of a second once. That limit is short
enough for the load of the machine to decide the result, so the same file
passes and fails on the same compiler. Anyone reading the message looks for a
hang that does not exist.

**Not known.** Why `intern/basic` is ended under the runner (HYPOTHESIS: a
stall the first time a newly linked program runs; one of 40 first runs of a
new copy of the program took 129 ms instead of about 27). Whether the 100 ms
were chosen on purpose.

## G-202 — A test file that runs after a crash in the same program can pass although it fails alone

**Evidence.**

- CODE. A crash inside a test is caught inside the test program, which
  reports the failure and goes on with the next file
  (`compiler/runtime/core/essential.c:1383-1449`). The files of a group run
  in one process unless the process ends early; then the files not yet
  started are run one at a time (`testing_coordinator.cpp:474-511`).
- MEASURED. The program of `lib/std/tests/msgpack/`, whole, 5 of 5 runs:
  the first file fails with heap corruption (0xC0000374), the other two
  then pass in the same process, with about 40 warnings of an invalid free.
  Each of the three files alone, 15 of 15 runs: heap corruption.
- INFERRED. In the gate run of the repaired compiler the process was ended
  during the first file, the runner ran the other two alone, and they failed.
  In the reference run it was not ended, and they "passed".

**What it means.** A pass of a file that ran after a caught memory error in
the same process says nothing about that file. The suite counts such files as
passing. How many there are is not known: every program with one crashing
file and other files after it is a candidate.

## G-203 — Every MessagePack test frees one buffer twice

**Evidence.**

- CODE. `Buffer` holds one pointer and frees it when dropped
  (`lib/std/src/collections/buffer.tml:89-91`, `:407-422`, `:1048-1052`).
  `MsgPackWriter::to_buffer(this)` returns the writer's buffer by value
  (`lib/std/src/msgpack/writer.tml:27-29`). The tests keep the writer and the
  returned buffer, so two values own one pointer.
- MEASURED. In the generated code of the first test of `writer.test.tml` the
  two drops are two calls on the same pointer, and neither the test nor the
  code it calls on that path names an enum type.
- MEASURED. With the allocator's quarantine on (`TML_ALLOC_QUARANTINE=4096`)
  every one of 12 runs stops with
  `double free of <address> detected by TML_ALLOC_QUARANTINE`.
- MEASURED. `float_bin_ext`, the first file of the group, ends with heap
  corruption on v0.3.95 as well, in the reference run and in both full runs.

**What it means.** The three files of this folder do not test what they seem
to: one fails and two pass for the reason of G-202. Either `to_buffer` must
hand the buffer over, or the compiler must refuse the second use; which one
is right is a language decision this file does not make.

**Not known.** Whether the same shape (a method that returns a field that
owns memory, by value) exists elsewhere in the libraries. `crypto_error`
ends with heap corruption in every run too and was not looked at.
