## 1. Implementation
- [ ] 1.1 Find every caller that loads a manifest and treats a parse failure as "no manifest" (workspace discovery, build, test, update, install); list them in this file before changing code.
- [ ] 1.2 Workspace discovery: a `tml.toml` that exists and fails to parse is an error printed with path, line, column and reason, and the command exits non-zero. A missing manifest keeps today's behaviour.
- [ ] 1.3 The same rule for every other caller found in the first item.
- [ ] 1.4 Reader: a line with an empty key (`= value`) is rejected (G-087).
- [ ] 1.5 Reader: `[lib]` and `[[bin]]` consume or reject the value of an unknown key instead of leaving the cursor on it.
- [ ] 1.6 Reader: `parse_number` never calls `std::stoi` on an empty or non-numeric string; a malformed number is a parse error, not an exception.
- [ ] 1.7 Reader: comments and newlines inside an inline table in `[dependencies]` are skipped.
- [ ] 1.8 Unit tests in `compiler/tests/cli/manifest_parser_test.cpp` for the four reader items and for `[native-deps]`, which has none; one test that an unreadable manifest produces the error of the second item.
- [ ] 1.9 Run the 86-manifest comparison of the review again, old reader against new: no manifest that parsed before may be rejected, except those the reader items reject on purpose; list them here.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
