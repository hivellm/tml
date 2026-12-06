# Proposal: phase0z_test-runner-reads-output-promptly

## Why
The test runner reads the output of a test program one pipe-fill at a time with a sleep between passes, so a test that prints much waits for the runner and is ended by its own 100 ms limit although it takes a few milliseconds (December 2026 review, G-207). On 2026-12-06 the real runner reported a time limit in 20 of 30 trials on the unchanged test program of the interning library. The council closed Cycle 4 with this as the next code work (decision 09, plan 10 of the judge).

## What Changes
The runner takes all the standard output and standard error a test program has written as soon as it is there, serving both streams fairly, with exit handling and the final output unchanged. A trace, off by default, records for each ended program its raw exit status and what was captured; what the runner prints for exit code 99 is not changed in this task (request 048 of the judge: no repair of the report). Focused regression coverage for a noisy program and for an abnormal end. The change is isolated to compiler/src/testing/. The time limits, the limit thread inside the test program, the grouping of tests, the libraries and the enum repair are not changed. The work runs as Cycle 5 of the council: proposals, a protocol fixed before any run, a matched comparison of the original and the changed runner on the same unchanged test programs, then a retain, revise or reject decision.

## Impact
- Affected specs: none
- Affected code: compiler/src/testing/testing_process.cpp, compiler/src/testing/testing_coordinator.cpp, compiler/tests/testing/, compiler/CMakeLists.txt (a small test target)
- Breaking change: NO
- User benefit: A test that prints much is no longer reported as a time limit it did not reach
