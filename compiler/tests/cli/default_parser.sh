#!/usr/bin/env bash
# CLI test for phase0x_build-and-run-use-the-compiler-parser.
#
# `tml build` and `tml run` use the compiler's own parser unless
# `--stage=parser:tml` is given. Checks, with no stage option:
#
#   build and run of a program whose only import is
#       use std::collections::hashmap::HashMap
#                                            -> exit 0 and the program's output line
#   the same file with --stage=parser:cpp    -> the same (passes before and after)
#   build of `func main() {}` twenty times with --no-cache
#                                            -> twenty successful links
#   a three-function program built twice with the default options
#                                            -> first build and cached rebuild
#                                               succeed, and the program runs
#   --stage=parser:tml with --lib-type=lib or --legacy
#                                            -> error naming the option, no output;
#                                               --stage=parser:cpp is accepted
#
# Usage:  bash compiler/tests/cli/default_parser.sh
# Exits non-zero on any failure. Set TML to use another binary.
#
# Files written, all directly in .sandbox/, all removed on exit: dp0x_*.tml,
# dp0x_*.log, dp0x_bin* (the builds' outputs) and the files the builds add under
# .sandbox/cache/ (the directory is listed first and only new files are removed,
# never the directory). No directory is created.

set -uo pipefail

ROOT="$(pwd -W 2>/dev/null || pwd)"
TML="${TML:-./build/debug/bin/tml.exe}"
case "$TML" in
    /* | [A-Za-z]:*) ;;
    *) TML="$ROOT/${TML#./}" ;;
esac
SANDBOX=".sandbox"
IMPORT_SRC="$SANDBOX/dp0x_import.tml"
EMPTY_SRC="$SANDBOX/dp0x_empty.tml"
FORMAT_SRC="$SANDBOX/dp0x_format.tml"
OUT_BASE="$SANDBOX/dp0x_bin"
REPEATS=20

if [ ! -x "$TML" ]; then
    echo "FAIL: $TML not found" >&2
    exit 1
fi
if [ ! -d "$SANDBOX" ]; then
    echo "FAIL: $SANDBOX does not exist" >&2
    exit 1
fi

CACHE_BEFORE="$SANDBOX/dp0x_cache_before.lst"
CACHE_AFTER="$SANDBOX/dp0x_cache_after.lst"
find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_BEFORE"

cleanup() {
    rm -f "$IMPORT_SRC" "$EMPTY_SRC" "$FORMAT_SRC" "$SANDBOX"/dp0x_bin*
    find "$SANDBOX/cache" -type f 2>/dev/null | sort > "$CACHE_AFTER"
    comm -13 "$CACHE_BEFORE" "$CACHE_AFTER" | while IFS= read -r added; do rm -f "$added"; done
    rm -f "$SANDBOX"/dp0x_*.log "$SANDBOX"/dp0x_*.lst
}
trap cleanup EXIT

cat > "$IMPORT_SRC" <<'EOF'
use std::collections::hashmap::HashMap

func main() -> I32 {
    var m: HashMap[I64, I64] = HashMap::new(8)
    m.set(1 as I64, 42 as I64)
    println("dp0x import ok")
    return 0
}
EOF
printf 'func main() {}\n' > "$EMPTY_SRC"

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

# --- the import form without braces, default parser ---------------------------
run "$SANDBOX/dp0x_run_default.log" "$TML" run "$IMPORT_SRC" --no-cache
check "run (default parser) exits 0" bash -c "[ $RC -eq 0 ]"
check "run (default parser) prints the program's line" \
    grep -q "dp0x import ok" "$SANDBOX/dp0x_run_default.log"

run "$SANDBOX/dp0x_build_default.log" "$TML" build "$IMPORT_SRC" -o "$OUT_BASE" --no-cache
check "build (default parser) exits 0" bash -c "[ $RC -eq 0 ]"
if [ -f "$OUT_BASE.exe" ]; then produced="$OUT_BASE.exe"; else produced="$OUT_BASE"; fi
run "$SANDBOX/dp0x_exec_default.log" "$produced"
check "built program (default parser) exits 0 and prints its line" \
    bash -c "[ $RC -eq 0 ] && grep -q 'dp0x import ok' '$SANDBOX/dp0x_exec_default.log'"
rm -f "$SANDBOX"/dp0x_bin*

# --- the same file with the compiler's parser named explicitly ----------------
run "$SANDBOX/dp0x_run_cpp.log" "$TML" run "$IMPORT_SRC" --stage=parser:cpp --no-cache
check "run --stage=parser:cpp exits 0" bash -c "[ $RC -eq 0 ]"
check "run --stage=parser:cpp prints the program's line" \
    grep -q "dp0x import ok" "$SANDBOX/dp0x_run_cpp.log"

# --- the entry point is never lost ---------------------------------------------
ok=0
for i in $(seq 1 "$REPEATS"); do
    rm -f "$SANDBOX"/dp0x_bin*
    "$TML" build "$EMPTY_SRC" -o "$OUT_BASE" --no-cache > "$SANDBOX/dp0x_empty_$i.log" 2>&1
    rc=$?
    if [ "$rc" -eq 0 ] && { [ -f "$OUT_BASE.exe" ] || [ -f "$OUT_BASE" ]; }; then
        ok=$((ok + 1))
    fi
done
printf '  INFO  func main() {} linked %d of %d times\n' "$ok" "$REPEATS"
check "func main() {} links $REPEATS of $REPEATS times with --no-cache" bash -c "[ $ok -eq $REPEATS ]"

# --- a program with several functions, default (cached) path -------------------
# Without --no-cache a module with two or more functions is split into
# code-generation units; every unit must define the metadata that the string
# helper of its preamble uses (G-182 of the December 2026 review). Built twice:
# first build and the rebuild from the cache.
cat > "$FORMAT_SRC" <<'EOF'
pub func add(a: I32, b: I32) -> I32 {
    return a + b
}

pub func multiply(x: I32, y: I32) -> I32 {
    return x * y
}

func main() -> I32 {
    let result: I32 = add(10, 20)
    println("10 + 20 = {result}")

    let product: I32 = multiply(5, 6)
    println("5 * 6 = {product}")
    return 0
}
EOF
for attempt in first cached; do
    rm -f "$SANDBOX"/dp0x_bin*
    run "$SANDBOX/dp0x_format_$attempt.log" "$TML" build "$FORMAT_SRC" -o "$OUT_BASE"
    check "format program, default build ($attempt) exits 0" bash -c "[ $RC -eq 0 ]"
    if [ -f "$OUT_BASE.exe" ]; then produced="$OUT_BASE.exe"; else produced="$OUT_BASE"; fi
    run "$SANDBOX/dp0x_format_exec_$attempt.log" "$produced"
    check "format program ($attempt) runs and prints its line" \
        bash -c "[ $RC -eq 0 ] && grep -q '10 + 20 = 30' '$SANDBOX/dp0x_format_exec_$attempt.log'"
done

# --- a stage option is never dropped by the pipeline that library builds take -----
# Library output, --emit-header and --legacy use the pipeline that has only the
# compiler's own parser: a request for the TML implementation is an error there,
# naming the option; naming the default (cpp) is accepted.
rm -f "$SANDBOX"/dp0x_bin*
run "$SANDBOX/dp0x_lib_tml.log" "$TML" build "$FORMAT_SRC" --lib-type=lib --stage=parser:tml -o "$OUT_BASE"
check "library build with --stage=parser:tml exits non-zero" bash -c "[ $RC -ne 0 ]"
check "library build with --stage=parser:tml names the option" \
    grep -q -- "--stage=parser:tml" "$SANDBOX/dp0x_lib_tml.log"
check "library build with --stage=parser:tml writes no output" \
    bash -c "! ls '$SANDBOX'/dp0x_bin* > /dev/null 2>&1"

run "$SANDBOX/dp0x_legacy_tml.log" "$TML" build "$FORMAT_SRC" --legacy --stage=parser:tml -o "$OUT_BASE"
check "--legacy build with --stage=parser:tml exits non-zero" bash -c "[ $RC -ne 0 ]"
check "--legacy build with --stage=parser:tml names the option" \
    grep -q -- "--stage=parser:tml" "$SANDBOX/dp0x_legacy_tml.log"

run "$SANDBOX/dp0x_lib_cpp.log" "$TML" build "$FORMAT_SRC" --lib-type=lib --stage=parser:cpp -o "$OUT_BASE"
check "library build with --stage=parser:cpp exits 0" bash -c "[ $RC -eq 0 ]"
rm -f "$SANDBOX"/dp0x_bin*

printf '\ndefault_parser: %d passed, %d failed\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
