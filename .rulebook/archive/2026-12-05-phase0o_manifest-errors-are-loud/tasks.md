Results (2026-12-05, v0.3.93). Built and run on the working tree, which also held the uncommitted changes of `phase0p` and `phase0w`:
- `tml_manifest_tests.exe`: 70 of 70.
- Manifest comparison (item 1.9): see that item.
- Each command against a broken manifest, 22 cases: every case as specified. A broken workspace-root manifest stops `check`, `build`, `run`, `test` and `fmt` with `error: <path>:<line>:<column>: <reason>` and exit 1, while `tml build --help` still prints. A broken package manifest in the current folder is reported by `build` (both forms), `update`, `deps`, `install`, `cv`, `add` and `remove`; `add` and `remove` leave the bytes of the file unchanged. A broken workspace member is an error. A broken path dependency is an error for `deps --tree` and `install`; plain `deps` only lists the entries.
- Not exercised: a standalone package outside any workspace (it needs a folder outside the repository); the scan of `lib/*/package.toml` by `tml install` from the repository root.
- Known gap, by reading the code: a damaged header such as `[workspace` is not recognised as a workspace root, because the root is found by searching the text for `[workspace]`; that file is then reported only by the commands that read the manifest of the current folder.

## 1. Implementation
- [x] 1.1 Find every caller that loads a manifest and treats a parse failure as "no manifest" (workspace discovery, build, test, update, install); list them in this file before changing code.
  State: list written below; built and run (results at the top).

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
- [x] 1.2 Workspace discovery: a `tml.toml` that exists and fails to parse is an error printed with path, line, column and reason, and the command exits non-zero. A missing manifest keeps today's behaviour.
  State: built and run (results at the top).
- [x] 1.3 The same rule for every other caller found in the first item.
  State: built and run (results at the top).
- [x] 1.4 Reader: a line with an empty key (`= value`) is rejected (G-087).
  State: built and run (results at the top).
- [x] 1.5 Reader: `[lib]` and `[[bin]]` consume or reject the value of an unknown key instead of leaving the cursor on it.
  State: built and run (results at the top). Consumed. Unknown values, including multi-line arrays and inline tables, are skipped as a whole.
- [x] 1.6 Reader: `parse_number` never calls `std::stoi` on an empty or non-numeric string; a malformed number is a parse error, not an exception.
  State: built and run (results at the top).
- [x] 1.7 Reader: comments and newlines inside an inline table in `[dependencies]` are skipped.
  State: built and run (results at the top). The same for the inline table of `[native-deps]`.
- [x] 1.8 Unit tests in `compiler/tests/cli/manifest_parser_test.cpp` for the four reader items and for `[native-deps]`, which has none; one test that an unreadable manifest produces the error of the second item.
  State: built and run, `tml_manifest_tests.exe` 70 of 70. The "unreadable manifest" test uses `Manifest::from_text`, which needs no file.
- [x] 1.9 Run the 86-manifest comparison of the review again, old reader against new: no manifest that parsed before may be rejected, except those the reader items reject on purpose; list them here.
  State: run. 126 fixtures: the 86 of the review and 40 new. Of the 86: 68 parse with identical output, 13 were rejected before and still are, 5 are rejected now on purpose, and nothing else differs. Each of the five has a line with an empty key (item 1.4). The other intended rejections (a basic string with a raw newline; an inline table that never closes, has a key without `=` or lacks a comma; a junk line outside a known section; a boolean that is not `true`/`false`) are among the 40 new fixtures, which behave as their notes say. The root `tml.toml` and its members were read without an error by every command run from the repository root in this verification. The five `lib/*/package.toml` files were read by hand only.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [x] 2.1 Update or create documentation covering the implementation
  State: done. Files: `docs/specs/19-MANIFEST.md` (new sections 9.1 "What the Reader Accepts" and 9.2 "Manifest Errors", a note in 6.1, the `read` signature in 10.2), `docs/specs/34-PACKAGE-MANIFEST.md` (loading semantics of the registry), `docs/specs/09-CLI.md` (notes under `tml build`, `tml add` / `tml remove`, `tml update`), and the E005 text in `cli/explain/general_errors.cpp`. Patch note: `docs/patches/v0.3.93.md`.
- [x] 2.2 Write tests covering the new behavior
  State: done (see 1.8).
- [x] 2.3 Run tests and confirm they pass
  State: run (results at the top).

## Decisions recorded
1. `tml add` and `tml remove` refuse a manifest the reader cannot parse. Editing a file the tool cannot read risks damaging it further. The user repairs the file first; the message names the line.
2. The reader is a subset of TOML. Valid TOML it still does not accept: multi-line strings (`"""..."""`, `'''...'''`); dotted keys and quoted keys inside the known sections (they are accepted only in sections the reader does not know and at the top level); quoted section names (`[profile."x"]`; dotted names such as `[profile.release]` are accepted); inline tables or arrays of non-strings as the value of a key the reader uses; integers with signs, underscores, or other bases, and floats (only unsigned decimal integers for `opt-level`); `\uXXXX` and `\UXXXXXXXX` escapes in basic strings (an unknown escape keeps the character after the backslash). Lenient, not errors: the same key twice (the last one wins); a `[native-deps]` entry whose value is not an inline table.
   Corrected after the first write-up (checked against `build_config.cpp`):
   - A date or time with a space (`1979-05-27 07:32:00`) is accepted as the value of a key the reader does not use, in any section and at the top level, because a bare value there is skipped to the end of the line. It is refused only inside an inline table, where a bare value ends at whitespace.
   - Only `[[bin]]` is read as an array of tables. `[[lib]]` and any other name with a reader (`[[package]]`, `[[build]]`, ...) are read as the plain section, because the array flag is ignored for them. An array of tables with no reader (`[[x]]`) has its lines consumed as unknown `key = value` lines.
3. A basic or literal string ends at a raw newline. A string that spans lines parsed before (the closing quote was found on a later line); it is now an error, because a missing closing quote paired with the next quote in the file and produced a misleading error far from the cause.
4. Stricter than before, on purpose (invalid TOML): an inline table needs a comma between entries and must close; a key inside an inline table needs `=`; a dependency value must be a string or an inline table; a boolean must be `true` or `false`; a line outside a known section must be `key = value`.
