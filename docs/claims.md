# Claims policy

A public claim names its scope and its evidence. This applies to `README.md`, to the pages under `docs/specs/`, and to any other page a reader or a model may take as a statement of what the project does.

## The rule

A statement about what exists, what works, how fast it is or what the language guarantees is written with:

1. **Scope**: which feature, which generator or pipeline, which platform, which workload. "All language features" is not a scope.
2. **Evidence**: a code location, a test, or a measurement document. If there is none, the statement is written as a goal or a hypothesis, or it is not written.
3. **State**: one of *implemented*, *partial* or *planned*. A reserved word with no parser rule is *planned*. A feature that is parsed and checked but not acted on is *partial*, and the page says which part is missing.

## Performance statements

A performance figure stays in a public page only with all four of:

- the date of the measurement,
- the version of the compiler (and of the program it was compared with),
- the machine (operating system and processor or core count),
- the document that holds the measurement.

A figure without the four is removed, not rounded or softened. A figure that a later measurement contradicts is removed or marked as superseded, with the later document named. A comparison with another language states the other side's version and flags.

## Comparative and priority claims

"First", "fastest", "faster than X" and "competitive with X" are written only with a measurement that meets the rules above. Otherwise the page states what the project has, not how it ranks.

## What a status line looks like

Put it at the top of the page for the feature:

```text
> Status: partial. `pre:` is parsed, type-checked and checked at run time in plain functions
> compiled by the AST generator. `post(result):` is parsed and type-checked only.
> Evidence: compiler/src/codegen/llvm/decl/func.cpp, compiler/tests/compiler/contracts/.
```

## Keeping it true

- When a change alters what a feature does, the same change edits the status line.
- The ledger of README statements and their evidence for the December 2026 pass is [`claims-ledger.md`](claims-ledger.md).
- Origin: December 2026 review, findings G-043, G-073, G-112, G-113 and G-114 (`docs/analysis/general-review-2026-12/`), and the council note `llm-council/active_judge/docs/owner-pending-claim-policy.md`.
