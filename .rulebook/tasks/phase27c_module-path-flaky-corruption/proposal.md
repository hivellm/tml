# Proposal: phase27c_module-path-flaky-corruption

## Why
Some compilations fail the type check because the path of an imported module arrives with empty segments (`Module '::::shared::' not found`), and the same input passes on the next attempt. It is memory corruption inside the compiler. It makes test files fail at random (3 of 183 in the sweep of July 2026). Since v0.3.91, where the compiler reads `tml.toml` again, it also makes the pre-push determinism gate fail on a compile after a rebuild: 1 in 10 compiles of a probe on 2026-12-05.

## What Changes
The owner of the corrupted bytes and the code that writes through a stale reference are named by instrumentation (the reading of 2026-12-05 did not settle it), and the lifetime is corrected at that site. No reordering of the read and no defensive copy.

## Impact
- Affected specs: none
- Affected code: named by the instrumentation; by likelihood, an earlier stale free or write on the main thread, then the plugin preload thread (`compiler/src/plugin/loader.cpp`), then the parser
- Breaking change: NO
- User benefit: compiles, test runs and the pre-push gate stop failing at random
