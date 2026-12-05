# Proposal: phase0s_measure-optimized-compiler

## Why
Tests are compiled by the unoptimised build of the compiler. The optimised build is 55 commits stale; a July document reports it about twice as fast (December 2026 review, G-007, not re-measured). Nobody knows whether building it pays for itself in the daily loop.

## What Changes
One matched measurement: the same cold test runs with the debug and the optimised compiler built from the same commit, build time included, and a recommendation on which build should run the tests. No default is changed here.

## Impact
- Affected specs: none
- Affected code: none (measurement only)
- Breaking change: NO
- User benefit: The choice of which compiler build runs the tests rests on a measurement of today's code instead of a July figure
