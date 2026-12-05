State legend: "code written, waits for the build" means the change is in the working tree and has NOT been compiled or run. Nothing below is ticked until it has been built and run.

## 1. Implementation
- [ ] 1.1 Find every caller that loads a manifest and treats a parse failure as "no manifest" (workspace discovery, build, test, update, install); list them in this file before changing code.
  State: list written below (code written, waits for the build).

  Callers found (file, what it did on a parse failure before, command that reaches it). Paths are under `compiler/src/`. The loader is now `Manifest::read` / `read_from_current_dir` (error with path, line, column, reason); the old `Manifest::load` and `load_from_current_dir` are removed.

  | # | File | Before | Command | Now |
  |---|---|---|---|---|
  | 1 | `package/package_registry.cpp` `load_impl`, root manifest | silent: empty registry (G-080) | nearly every command that compiles (check, build, run, test, ...) | error recorded; `tml_main` prints it and exits 1 |
  | 2 | `package/package_registry.cpp`, member manifest | warning without the reason, member skipped | same as 1 | error recorded as in 1 |
  | 3 | `cli/dispatcher.cpp`, `tml build` with no path | treated as missing: usage text, exit 1 | `tml build`, `--bin`, `--lib` | prints the error, exit 1 |
  | 4 | `cli/dispatcher.cpp`, `tml build <file>` | silent: defaults used | `tml build <file>` | prints the error, exit 1 |
  | 5 | `cli/builder/build.cpp` `run_build` | silent: no manifest | every build through `run_build` | prints the error, exit 1 |
  | 6 | `cli/builder/build.cpp`, rlib version and name | silent: version "0.1.0" | `tml build --lib-type=rlib` | prints the error, exit 1 |
  | 7 | `cli/commands/cmd_pkg.cpp` `run_update` | "Could not parse tml.toml", exit 1, no reason | `tml update` | full error, exit 1 |
  | 8 | `cli/commands/cmd_pkg.cpp` `run_deps` | same | `tml deps` | full error, exit 1 |
  | 9 | `cli/commands/cmd_pkg.cpp` `run_add`, `run_remove` | did not parse; edited the text blindly | `tml add`, `tml remove` / `rm` | parse first; refuse and print the error |
  | 10 | `cli/commands/cmd_install.cpp` `install_tml_deps` | "Could not parse tml.toml", exit 1 | `tml install` | full error, exit 1 |
  | 11 | `cli/commands/cmd_install.cpp`, scan of `lib/*/package.toml` | skipped (reason only with `--verbose`) | `tml install` | every broken file reported, scan continues, exit 1 at the end |
  | 12 | `cli/commands/cmd_coverage.cpp` | "Failed to parse <path>", exit 1 | `tml cv` | full error, exit 1 |
  | 13 | `cli/builder/dependency_resolver.cpp` `build_dependency` | `nullopt`, no message | path and git dependency builds (install, deps, build) | prints the error; both callers (`resolve_path_dependency`, `resolve_git_dependency`) set the resolver error and stop, and `resolve` returns with `success == false`, which `cmd_install` and `cmd_pkg` check |
  | 14 | `cli/builder/dependency_resolver.cpp` `resolve_path_dependency` | "Failed to parse tml.toml in: <dir>" | same | the full error |
  | 15 | `cli/builder/dependency_resolver.cpp` `resolve`, transitive dependencies | silent: the dependency's dependencies were dropped | same | the resolution stops with the error |
  | 16 | `cli/builder/native_lib_resolver.cpp` `resolve_package` | silent empty result | no caller found in `compiler/src` | prints the error; left as it is (no caller) |

  Not callers, unchanged: `pipeline/tml_stage.cpp` (text search for `[workspace]`), `cli/linter/config.cpp` (its own line reader for `[lint]`: a broken manifest still passes `tml lint` silently, noted for a later task), `package_registry.cpp` `find_workspace_root` (text search; only an unopenable file is now an error).

  The early check in `tml_main` is skipped by `lex`, `parse`, `explain`, `demangle`, `init`, `mcp`, `daemon`, `__daemon_server`, `add`, `remove`, `rm`, `update`, `deps`, `install`, `cv`, `coverage`: each either never reads a manifest or reports the error itself. The MCP server starts a `tml` process per request (`mcp/mcp_tools.cpp`), so its output carries the error. The daemon calls `tml_main` per request (`cli/commands/cmd_daemon.cpp`), so the check runs per request and the registry reads again while an error is recorded.
- [ ] 1.2 Workspace discovery: a `tml.toml` that exists and fails to parse is an error printed with path, line, column and reason, and the command exits non-zero. A missing manifest keeps today's behaviour.
  State: code written, waits for the build.
- [ ] 1.3 The same rule for every other caller found in the first item.
  State: code written, waits for the build.
- [ ] 1.4 Reader: a line with an empty key (`= value`) is rejected (G-087).
  State: code written, waits for the build.
- [ ] 1.5 Reader: `[lib]` and `[[bin]]` consume or reject the value of an unknown key instead of leaving the cursor on it.
  State: code written, waits for the build. Consumed. Unknown values, including multi-line arrays and inline tables, are skipped as a whole.
- [ ] 1.6 Reader: `parse_number` never calls `std::stoi` on an empty or non-numeric string; a malformed number is a parse error, not an exception.
  State: code written, waits for the build.
- [ ] 1.7 Reader: comments and newlines inside an inline table in `[dependencies]` are skipped.
  State: code written, waits for the build. The same for the inline table of `[native-deps]`.
- [ ] 1.8 Unit tests in `compiler/tests/cli/manifest_parser_test.cpp` for the four reader items and for `[native-deps]`, which has none; one test that an unreadable manifest produces the error of the second item.
  State: tests written, wait for the build (none has been run). The "unreadable manifest" test uses `Manifest::from_text`, which needs no file.
- [ ] 1.9 Run the 86-manifest comparison of the review again, old reader against new: no manifest that parsed before may be rejected, except those the reader items reject on purpose; list them here.
  State: harness `.sandbox/ml_diff_matrix.py` written (not run). Baseline: `.sandbox/r008_matrix_new.json`. Intentional new rejections expected, from the fixtures labelled `NEW REJECTION`: an empty key; a basic string with a raw newline; an inline table that never closes, has a key without `=` or lacks a comma; a junk line outside a known section; a boolean that is not `true`/`false`. The seven tracked `tml.toml` files and the five `package.toml` files were read by hand and contain none of these; the run must confirm it.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
  State: explain text for E005 written (`cli/explain/general_errors.cpp`); the manifest page under `docs/specs` not yet located or updated.
- [ ] 2.2 Write tests covering the new behavior
  State: written, wait for the build (see 1.8).
- [ ] 2.3 Run tests and confirm they pass
  State: not run.

## Decisions recorded
1. `tml add` and `tml remove` refuse a manifest the reader cannot parse. Editing a file the tool cannot read risks damaging it further. The user repairs the file first; the message names the line.
2. The reader is a subset of TOML. Valid TOML it still does not accept: multi-line strings (`"""..."""`, `'''...'''`); dotted keys and quoted keys inside the known sections (they are accepted only in sections the reader does not know and at the top level); quoted or dotted section headers (`[profile."x"]`); dates and times with a space (the value is skipped to the end of the line only in known sections); inline tables as array elements in known keys; arrays of tables other than `[[bin]]` are skipped without being read; integers with signs, underscores, or other bases, and floats (only unsigned decimal integers for `opt-level`); `\uXXXX` and `\UXXXXXXXX` escapes in basic strings (an unknown escape keeps the character after the backslash); the same key twice is not an error.
3. A basic or literal string ends at a raw newline. A string that spans lines parsed before (the closing quote was found on a later line); it is now an error, because a missing closing quote paired with the next quote in the file and produced a misleading error far from the cause.
4. Stricter than before, on purpose (invalid TOML): an inline table needs a comma between entries and must close; a key inside an inline table needs `=`; a dependency value must be a string or an inline table; a boolean must be `true` or `false`; a line outside a known section must be `key = value`.
