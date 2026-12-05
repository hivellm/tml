# Proposal: phase0p_test-cli-refuses-unknown-options

## Why
`tml test` silently drops any option it does not know and runs with the rest. `tml test --help` therefore starts the full run and wipes the object cache (December 2026 review, G-086). Two cache switches report success and do less than they say (G-084).

## What Changes
An unknown option is an error that names the option; `--help` and `-h` print the usage and run nothing. The two cache switches do what they say, or say what they do.

## Impact
- Affected specs: docs (the command-line reference page for `tml test`, if one lists the options)
- Affected code: compiler/src/cli/commands/cmd_test.cpp, compiler/src/testing/testing_coordinator.cpp, compiler/src/cli/commands/cmd_cache.cpp, compiler/CMakeLists.txt (tests section)
- Breaking change: YES for scripts that pass options `tml test` never understood: they fail with a message instead of being ignored
- User benefit: A mistyped option can no longer start the full run or run with settings the caller did not ask for
