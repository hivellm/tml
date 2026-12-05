## 1. Implementation
- [ ] 1.1 Regression test first, failing today: `compiler/tests/cli/default_parser.sh` writes one source file under `.sandbox/` whose import is `use std::collections::hashmap::HashMap`, runs `tml build` and `tml run` on it with no stage option, and expects exit 0 and the program's output line. It also runs the same file with `--stage=parser:cpp` (must pass before and after). A second check builds a one-line program (`func main() {}`) twenty times with `--no-cache` and no stage option and expects twenty successful links; before the change 8 of 40 such builds lose the entry point (see the proposal).
- [ ] 1.2 The default of `stage_overrides` is empty in `BuildOptions` and `RunOptions` (`compiler/src/cli/commands/cmd_build.hpp`) and where `compiler/src/cli/dispatcher.cpp` builds its own default; the comments next to them say what the default is. `--stage=parser:tml` still selects the frontend executable, and its 'binary not found' message stays.
- [ ] 1.3 List every other place that sets or reads a parser stage (the MCP tools, `scripts/`, the daemon, `tml check`, `tml doc`, `tml lint`, the test runner) and write here which parser each one uses after the change. Fix any that still defaults to the frontend.
- [ ] 1.4 `docs/specs/09-CLI.md` and any other document that says the TML frontend is the default parser: state the default and the option as they are.
- [ ] 1.5 Gate: the new shell test passes; `compiler/tests/cli/unknown_options.sh`, `test_out_dir.sh` and `pipe_output.sh` pass; one existing program with library imports builds and runs through the default path.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
