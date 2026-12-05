#!/usr/bin/env bash
# Integration test for the --out-dir option of `tml build`.
#
# Builds compiler/tests/cli/test_out_dir_fixture.tml three ways and checks that
# the artifacts land in the requested directory:
#   1. an executable
#   2. a static library (--lib-type=lib)
#   3. a static library with a C header (--lib-type=lib --emit-header)
#
# Usage:  bash compiler/tests/cli/test_out_dir.sh      (from the repository root)
# Exits non-zero on any failure. Set TML to use another binary.
#
# Files written: one folder, .sandbox/tod_out, that --out-dir needs; it and the
# files the builds add under .sandbox/cache/ (only the new ones; the directory
# stays) are removed on exit. Nothing is written outside the project.

set -uo pipefail

ROOT="$(pwd -W 2>/dev/null || pwd)"
TML="${TML:-./build/debug/bin/tml.exe}"
case "$TML" in
    /* | [A-Za-z]:*) ;;
    *) TML="$ROOT/${TML#./}" ;;
esac
SANDBOX=".sandbox"
TEST_FILE="compiler/tests/cli/test_out_dir_fixture.tml"
OUT_DIR="$SANDBOX/tod_out"
NAME="test_out_dir_fixture"   # the output name is the source file name without extension

if [ ! -x "$TML" ]; then
    echo "FAIL: $TML not found" >&2
    exit 1
fi
if [ ! -d "$SANDBOX" ] || [ ! -f "$TEST_FILE" ]; then
    echo "FAIL: $SANDBOX or $TEST_FILE not found (run from the repository root)" >&2
    exit 1
fi

CACHE_BEFORE="$SANDBOX/tod_cache_before.lst"
CACHE_AFTER="$SANDBOX/tod_cache_after.lst"
find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_BEFORE"

cleanup() {
    rm -rf "$OUT_DIR"
    find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_AFTER"
    comm -13 "$CACHE_BEFORE" "$CACHE_AFTER" | while IFS= read -r added; do rm -f "$added"; done
    rm -f "$SANDBOX"/tod_*.log "$SANDBOX"/tod_*.lst
}
trap cleanup EXIT
rm -rf "$OUT_DIR"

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
has_any() { local f; for f in "$@"; do [ -f "$f" ] && return 0; done; return 1; }

# 1. executable
rm -rf "$OUT_DIR"
"$TML" build "$TEST_FILE" --out-dir="$OUT_DIR" > "$SANDBOX/tod_exe.log" 2>&1
rc=$?
check "executable build exits 0" bash -c "[ $rc -eq 0 ]"
check "executable is in the custom directory" has_any "$OUT_DIR/$NAME.exe" "$OUT_DIR/$NAME"

# 2. static library
rm -rf "$OUT_DIR"
"$TML" build "$TEST_FILE" --lib-type=lib --out-dir="$OUT_DIR" > "$SANDBOX/tod_lib.log" 2>&1
rc=$?
check "static library build exits 0" bash -c "[ $rc -eq 0 ]"
check "static library is in the custom directory" has_any "$OUT_DIR/$NAME.lib" "$OUT_DIR/lib$NAME.a"

# 3. static library with header
rm -rf "$OUT_DIR"
"$TML" build "$TEST_FILE" --lib-type=lib --emit-header --out-dir="$OUT_DIR" > "$SANDBOX/tod_hdr.log" 2>&1
rc=$?
check "library with header build exits 0" bash -c "[ $rc -eq 0 ]"
check "header is in the custom directory" has_any "$OUT_DIR/$NAME.h"
check "library is next to the header" has_any "$OUT_DIR/$NAME.lib" "$OUT_DIR/lib$NAME.a"

printf '\ntest_out_dir: %d passed, %d failed\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
