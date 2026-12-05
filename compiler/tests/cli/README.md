# CLI Integration Tests

This directory contains integration tests for the TML CLI: shell scripts
(`*.sh`) and C++ test sources (`*_test.cpp`).

## Running Tests

Each shell script is started by hand from the repository root and exits
non-zero on a failure. Nothing runs them automatically.

### Test --out-dir Parameter

Tests that the `--out-dir` parameter correctly places build artifacts in custom directories:

```bash
bash compiler/tests/cli/test_out_dir.sh
```

This test validates:
1. Building executables with custom output directory
2. Building static libraries with custom output directory
3. Building libraries with headers in custom output directory

### Test the Default Parser of `tml build` and `tml run`

```bash
bash compiler/tests/cli/default_parser.sh
```

This test validates:
1. A program with a library import builds and runs with no stage option, and with `--stage=parser:cpp`
2. A one-line program links twenty times out of twenty
3. A program with several functions builds with the default options, first build and rebuild
4. `--stage=parser:tml` is refused for library output and for `--legacy`

Both scripts write only under `.sandbox/` and remove what they wrote. Set `TML`
to use another compiler binary.

## Adding New Tests

1. Create a test TML file (e.g., `test_feature.tml`)
2. Create a test script (e.g., `test_feature.sh`)
3. Make the script executable: `chmod +x test_feature.sh`
4. Run the test: `bash test_feature.sh`

## Test Files

- `test_out_dir_fixture.tml` - Sample TML code for testing --out-dir
- `test_out_dir.sh` - Integration test for --out-dir parameter
- `default_parser.sh` - Integration test for the default parser and the `--stage` option
