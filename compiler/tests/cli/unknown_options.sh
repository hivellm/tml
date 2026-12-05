#!/usr/bin/env bash
# CLI test for phase0p_test-cli-refuses-unknown-options.
#
# Validates that the subcommands refuse an option they do not know instead of
# dropping it, that `tml test --help` runs nothing, and that `tml build -o` and
# the manifest form of `tml build` take their options.
#
#   tml test --bogus        -> exit 1, message names the option
#   tml test --help         -> exit 0, usage printed, no test run
#   tml test --suite X      -> the value after --suite is the suite, not a pattern
#   tml build f --bogus     -> exit 1
#   tml check f --bogus     -> exit 1
#   tml fmt --bogus         -> exit 1
#   tml cache --bogus       -> exit 1
#   tml build f -o <path>   -> the output exists at <path>
#   tml build (manifest)    -> --release --out-dir= builds; --bogus and -o are refused
#
#   tml check --help        -> exit 0, usage printed
#
# Usage:  bash compiler/tests/cli/unknown_options.sh
# Exits non-zero on any failure.
#
# Files written, all under .sandbox/ and all removed on exit:
#   - p0p_unknown_options.tml, p0p_out_probe*, p0p_manifest_bin*  (probe source and builds)
#   - p0p_*.log  (EVERY file of that name pattern is deleted, including ones that
#     other probes left there: do not name your own logs p0p_*)
#   - the files the builds add under .sandbox/cache/ (main.obj, p0p_unknown_options.obj,
#     incr/...): the test lists that directory first and removes only the files that
#     are new afterwards, never the directory and never a file that was already there.
# The builds run in the tracked fixture compiler/tests/cli/fixtures/build_manifest/
# and write nothing inside it.

set -uo pipefail

ROOT="$(pwd -W 2>/dev/null || pwd)"
TML="${TML:-./build/debug/bin/tml.exe}"
case "$TML" in
    /* | [A-Za-z]:*) ;;
    *) TML="$ROOT/${TML#./}" ;;
esac
SANDBOX=".sandbox"
SOURCE="$SANDBOX/p0p_unknown_options.tml"
OUT_BASE="$SANDBOX/p0p_out_probe"
FIXTURE="compiler/tests/cli/fixtures/build_manifest"
MANIFEST_OUT="$ROOT/$SANDBOX/p0p_manifest_bin"

if [ ! -x "$TML" ]; then
    echo "FAIL: $TML not found" >&2
    exit 1
fi
if [ ! -d "$SANDBOX" ]; then
    echo "FAIL: $SANDBOX does not exist" >&2
    exit 1
fi
if [ ! -f "$FIXTURE/tml.toml" ]; then
    echo "FAIL: $FIXTURE/tml.toml not found" >&2
    exit 1
fi

CACHE_BEFORE="$SANDBOX/p0p_cache_before.lst"
CACHE_AFTER="$SANDBOX/p0p_cache_after.lst"
find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_BEFORE"

cleanup() {
    # Everything a probe build writes next to its output (.exe, .pdb, .ilk, .lib, ...).
    rm -f "$SOURCE" "$SANDBOX"/p0p_out_probe* "$SANDBOX"/p0p_manifest_bin*
    # The files the builds added under .sandbox/cache/ (only those that were not there before).
    find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_AFTER"
    comm -13 "$CACHE_BEFORE" "$CACHE_AFTER" | while IFS= read -r added; do rm -f "$added"; done
    rm -f "$SANDBOX"/p0p_*.log "$SANDBOX"/p0p_*.lst
}
trap cleanup EXIT

printf 'func main() {\n}\n' > "$SOURCE"

pass=0
fail=0
check() {
    local name="$1"; shift
    if "$@"; then
        printf '  PASS  %s\n' "$name"; pass=$((pass + 1))
    else
        printf '  FAIL  %s\n' "$name"; fail=$((fail + 1))
    fi
}

# Runs a command, stores stdout+stderr in $1 and the exit code in $RC.
run() {
    local log="$1"; shift
    "$@" > "$log" 2>&1
    RC=$?
}

# --- tml test ---------------------------------------------------------------
run "$SANDBOX/p0p_test_bogus.log" "$TML" test --bogus
check "test --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "test --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_test_bogus.log"
check "test --bogus points to --help" grep -q -- "--help" "$SANDBOX/p0p_test_bogus.log"
check "test --bogus runs no test" bash -c "! grep -q 'suites' '$SANDBOX/p0p_test_bogus.log'"

run "$SANDBOX/p0p_test_help.log" "$TML" test --help
check "test --help exits 0" bash -c "[ $RC -eq 0 ]"
check "test --help prints the usage" grep -q "Usage: tml test" "$SANDBOX/p0p_test_help.log"
check "test --help lists --no-cache" grep -q -- "--no-cache" "$SANDBOX/p0p_test_help.log"
check "test --help lists the global options" grep -q "Global options" "$SANDBOX/p0p_test_help.log"
check "test --help runs no test" bash -c "! grep -qi 'passed' '$SANDBOX/p0p_test_help.log'"

run "$SANDBOX/p0p_test_h.log" "$TML" test -h
check "test -h exits 0" bash -c "[ $RC -eq 0 ]"

# --suite with the value as the next argument (agents write it this way) and a
# global option: the suite listing must show the files of compiler/borrow.
run "$SANDBOX/p0p_test_list.log" "$TML" test --suite compiler/borrow --list-suites --no-color --non-interactive
check "test --suite <name> --list-suites exits 0" bash -c "[ $RC -eq 0 ]"
check "test --suite <name> lists compiler/borrow" grep -q "compiler/borrow/" "$SANDBOX/p0p_test_list.log"

# --- other subcommands ------------------------------------------------------
run "$SANDBOX/p0p_build_bogus.log" "$TML" build "$SOURCE" --bogus
check "build <file> --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "build <file> --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_build_bogus.log"

run "$SANDBOX/p0p_check_bogus.log" "$TML" check "$SOURCE" --bogus
check "check <file> --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "check <file> --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_check_bogus.log"

run "$SANDBOX/p0p_check_help.log" "$TML" check --help
check "check --help exits 0" bash -c "[ $RC -eq 0 ]"
check "check --help prints the usage" grep -q "Usage: tml check" "$SANDBOX/p0p_check_help.log"

run "$SANDBOX/p0p_check_json.log" "$TML" check "$SOURCE" --error-format=json
check "check <file> --error-format=json is accepted" bash -c "[ $RC -eq 0 ]"

run "$SANDBOX/p0p_fmt_bogus.log" "$TML" fmt --bogus
check "fmt --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "fmt --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_fmt_bogus.log"

run "$SANDBOX/p0p_cache_bogus.log" "$TML" cache info --bogus
check "cache info --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "cache info --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_cache_bogus.log"

# --- build -o ---------------------------------------------------------------
run "$SANDBOX/p0p_build_o.log" "$TML" build "$SOURCE" -o "$OUT_BASE"
check "build -o exits 0" bash -c "[ $RC -eq 0 ]"
check "build -o writes the output at the given path" \
    bash -c "[ -f '$OUT_BASE' ] || [ -f '$OUT_BASE.exe' ]"

run "$SANDBOX/p0p_build_o_missing.log" "$TML" build "$SOURCE" -o
check "build -o without a value exits non-zero" bash -c "[ $RC -ne 0 ]"

run "$SANDBOX/p0p_build_o_dir.log" "$TML" build "$SOURCE" -o "$SANDBOX/"
check "build -o with a trailing separator exits non-zero" bash -c "[ $RC -ne 0 ]"

# --- build, manifest form (tracked fixture, built from inside it) -----------
run "$SANDBOX/p0p_manifest_help.log" "$TML" build --help
check "build --help exits 0" bash -c "[ $RC -eq 0 ]"
check "build --help prints the usage" grep -q "Usage: tml build" "$SANDBOX/p0p_manifest_help.log"

# Debug and release are separate runs so a failure tells which one broke. Each
# produced executable is run and must exit 0.
for mode in debug release; do
    flag=""
    [ "$mode" = "release" ] && flag="--release"
    rm -f "$MANIFEST_OUT" "$MANIFEST_OUT.exe"
    run "$SANDBOX/p0p_manifest_$mode.log" bash -c "cd '$FIXTURE' && '$TML' build $flag --out-dir='$ROOT/$SANDBOX'"
    check "manifest build ($mode) --out-dir= exits 0" bash -c "[ $RC -eq 0 ]"
    check "manifest build ($mode) writes the [[bin]] output in --out-dir" \
        bash -c "[ -f '$MANIFEST_OUT' ] || [ -f '$MANIFEST_OUT.exe' ]"
    if [ -f "$MANIFEST_OUT.exe" ]; then produced="$MANIFEST_OUT.exe"; else produced="$MANIFEST_OUT"; fi
    check "manifest build ($mode) output runs and exits 0" "$produced"
done

run "$SANDBOX/p0p_manifest_bogus.log" bash -c "cd '$FIXTURE' && '$TML' build --bogus"
check "manifest build --bogus exits non-zero" bash -c "[ $RC -ne 0 ]"
check "manifest build --bogus names the option" grep -q -- "--bogus" "$SANDBOX/p0p_manifest_bogus.log"

run "$SANDBOX/p0p_manifest_o.log" bash -c "cd '$FIXTURE' && '$TML' build -o x"
check "manifest build -o exits non-zero" bash -c "[ $RC -ne 0 ]"
check "manifest build -o says the name comes from tml.toml" \
    grep -q "tml.toml" "$SANDBOX/p0p_manifest_o.log"

printf '\nunknown_options: %d passed, %d failed\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
