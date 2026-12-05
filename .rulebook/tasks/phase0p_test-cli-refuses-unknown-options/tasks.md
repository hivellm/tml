## 1. Implementation
- [ ] 1.1 Check every caller in the repository for options `tml test` does not accept (`scripts/`, `.claude/skills/`, the MCP server, the git hooks); list them here and fix the callers first, so that the next item breaks nothing.
- [ ] 1.2 `parse_args` in `compiler/src/cli/commands/cmd_test.cpp`: an argument that starts with `-` and matches no known option stops the command with a non-zero exit code, the option's name and a pointer to `--help`. Positional patterns keep working.
- [ ] 1.3 `tml test --help` and `-h` print every option the parser accepts, one line each, and exit 0 without discovering or running tests. The text comes from the same table the parser uses, so the two cannot drift.
- [ ] 1.4 Check the other subcommands that parse options the same way (`build`, `run`, `check`, `doc`, `cache`): list which ones ignore unknown options; fix them here if the fix is the same shape, otherwise add an item per command.
- [ ] 1.5 `tml test --no-cache`: the flag reaches the compile step, or the help text states that only the result cache is skipped (G-084). Choose by reading what callers expect; record the choice here.
- [ ] 1.6 `tml cache invalidate <file>` edits the file the compiler reads (`incr.<hash>.bin`), or fails with a message when it finds none (G-084).
- [ ] 1.7 A standalone C++ test target on the pattern of `tml_manifest_tests` for the argument parser: unknown option, `--help`, every valid option parsed; registered with CTest.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
