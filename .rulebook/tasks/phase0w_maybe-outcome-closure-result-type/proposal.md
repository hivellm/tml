# Proposal: phase0w_maybe-outcome-closure-result-type

## Why
The test folders of `Maybe` and `Outcome` in the core library do not compile: five files fail, and suite mode then runs none of the tests of either folder. Four of them are a regression of v0.3.90 (bare integer literals became I64) that no run had been pointed at: `x.map_or(0, do(v: I32) -> I32 { return v * 10 })` fails with K001 in test mode and in release mode. The fifth is older. Found on 2026-12-05 while verifying v0.3.92 and proven older than it with a compiler built on 2026-07-17.

The full run of 2026-12-05 then showed that these five files are one case of a wider defect. Ordinary code such as `sum_pair((3, 7))`, `f(Just(7))` and an `if`/`else` that returns `-1`, `0` or `1` from a function declared `-> I32` no longer compiles. The checker does not carry the expected type to a literal through those forms and records it as I64; the generator reads that record and emits 64 bits into a 32-bit slot. Before v0.3.90 the default was I32 and hid the gap. Of the first 32 files that did not compile in that run, 18 have this signature, and none is in `scripts/known-failures.txt`.

## What Changes
The checker carries the expected type to an unsuffixed literal through every form that passes a value through unchanged, resolves an expected type variable that is already bound, passes parameter types to constructor arguments of classes and generic types, and accepts the I64 minimum written with a minus sign. The methods of `Maybe` and `Outcome` that inline a closure take the type of their result from the checker's record, with no conversion added in the generator. `next()` on the iterator of a `Maybe` resolves without an extra import. Both test folders and the files listed in the task pass again and become part of the checks of every later change to literals or closures. The spec section on literal defaulting lists the forms and states its two known limits.

The name of the task keeps its first, narrower subject because other records already refer to it.

## Impact
- Affected specs: `docs/specs/04-TYPES.md` (section 2.1.1)
- Affected code: `compiler/src/types/checker/` (expression checking, closures, method types), `compiler/src/codegen/llvm/expr/method_maybe.cpp`, `method_outcome.cpp`
- Breaking change: NO. Programs that compiled before v0.3.90 and stopped compiling compile again. A literal that the checker recorded as I64 inside an I32 context becomes I32, which is what the spec already says.
- User benefit: code that passes a number inside a tuple, an enum value or a branch to something that expects I32 compiles again, and the `Maybe` and `Outcome` tests run.
