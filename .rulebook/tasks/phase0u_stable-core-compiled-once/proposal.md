# Proposal: phase0u_stable-core-compiled-once

## Why
Most of a cold test run is the compiler producing, again for every test file, library code that did not change (December 2026 review, G-003, G-009, G-023). On 2026-12-05 the owner asked for a core (`core`, `std`, the other standard libraries, the C and C++ code behind FFI) that is compiled once and not at every run. The analysis is file 08 of the review (G-120 to G-125).

## What Changes
A native core compiled once per compiler identity and library content, kept on disk, that test files link against instead of producing library code again. Candidate work, filed at the owner's request for after the repairs: it starts only with the owner's go-ahead and after the measurements it depends on.

## Impact
- Affected specs: docs/analysis/general-review-2026-12/08-stable-core-compiled-once.md
- Affected code: compiler/src/codegen/llvm/core, compiler/src/testing, the cache identity code
- Breaking change: NO
- User benefit: Editing a test or a program no longer pays for library code that did not change
