# Proposal: phase0w_maybe-outcome-closure-result-type

## Why
The test folders of `Maybe` and `Outcome` in the core library do not compile: five files fail, and suite mode then runs none of the tests of either folder. Four of them are a regression of v0.3.90 (bare integer literals became I64) that no run had been pointed at: `x.map_or(0, do(v: I32) -> I32 { return v * 10 })` fails with K001 in test mode and in release mode. The fifth is older. Found on 2026-12-05 while verifying v0.3.92 and proven older than it with a compiler built on 2026-07-17.

## What Changes
The methods of `Maybe` and `Outcome` that inline a closure take the type of their result from the type the checker resolved, not from the default argument or from the value they happened to generate; the same pattern is fixed wherever else the AST generator inlines a closure; `next()` on the iterator of a `Maybe` resolves without an extra import; both test folders pass again and are part of the checks of every later change to literals or closures.

## Impact
- Affected specs: none
- Affected code: none
- Breaking change: NO
- User benefit: none
