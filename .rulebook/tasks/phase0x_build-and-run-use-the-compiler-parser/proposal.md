# Proposal: phase0x_build-and-run-use-the-compiler-parser

## Why
`tml build` and `tml run` hand every program to a separate executable built from the frozen self-hosted frontend: the default parser stage has been `parser:tml` since commit `7a75479c` (2026-04-10). Measured on 2026-12-05 with v0.3.92: a seven-line program whose only import is `use std::collections::hashmap::HashMap` failed 14 of 14 times with T027 and a damaged module path, different on each run (`'::collections::::'`, `'std::::hashmap::'`). The frontend executable on disk is from 2026-05-03 and returns different bytes for the same file on two runs. With `--stage=parser:cpp` the same program builds 3 of 3; the form with braces builds; a program with no import builds. `tml test` uses the compiler's own parser, so none of the 2086 test files goes through the default path of `build` and `run`. On a machine without that executable `tml build` stops and asks the user to build the frozen frontend first. Evidence: `docs/analysis/general-review-2026-12/09-full-run-baseline-2026-12-05.md`.

## What Changes
The compiler's own parser becomes the default for `tml build` and `tml run`, the same one `tml test` uses. The frontend executable is used only when `--stage=parser:tml` is given. A CLI test builds and runs a program with a library import written without braces through the default path, so the path the user takes is checked by something.

## Impact
- Affected specs: docs/specs/09-CLI.md
- Affected code: compiler/src/cli/commands/cmd_build.hpp, compiler/src/cli/dispatcher.cpp, compiler/tests/cli/default_parser.sh
- Breaking change: NO for programs the compiler's parser accepts. The default parser of `build` and `run` changes: a program that only the frontend executable accepted would need `--stage=parser:tml` (none is known).
- User benefit: `tml build` and `tml run` work for the usual import form, on any machine, and behave like `tml test`.
