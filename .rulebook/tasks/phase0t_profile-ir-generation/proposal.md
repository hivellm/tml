# Proposal: phase0t_profile-ir-generation

## Why
After the reader repair a tiny test still takes 8.0 s cold: 4.8 s up to the end of IR generation and about 2.3 s of fixed cost per call (December 2026 review, G-004, G-009, G-082). No profile exists of either. 98% of the IR produced for that file is library code, and one observation suggests that much of it is not needed by the test (file 08, G-121).

## What Changes
A profile with numbers of where the 4.8 s and the 2.3 s go, the count of library functions a test needs against those produced for it, and the fix of the largest contained cost. Larger fixes are filed as tasks.

## Impact
- Affected specs: none
- Affected code: compiler/src/codegen/llvm/core and compiler/src/testing, depending on what the profile shows
- Breaking change: NO
- User benefit: The next speed-up of the test loop is chosen from a profile instead of a guess, and the size of the stable-core idea becomes known
