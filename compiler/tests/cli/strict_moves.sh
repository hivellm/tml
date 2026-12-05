#!/usr/bin/env bash
# CLI gate for phase0a — strict move semantics ON by default.
#
# 1. Negative fixtures: use-after-move / double-consume must FAIL the build
#    with a real B-class "use of moved value" diagnostic (they previously
#    passed borrow check and died in codegen with internal errors, L-020).
# 2. Escape hatch: TML_STRICT_MOVES=0 suppresses the diagnostics for one
#    release (deprecated opt-out).
# 3. Single-drop probe (L-021): `let b = a` on a Drop type with NO imports —
#    the shape that used to take the MIR path and double-drop — must print
#    "drop R" exactly once (routed to the AST path by the phase0a gate in
#    query_core.cpp).
#
# The borrow checker runs during `build`/`run` (NOT `check`, which stops
# after the type checker). Fixtures live under scripts/fixtures/ so the
# suite runner never compiles the deliberately-failing files.
#
# Usage: bash compiler/tests/cli/strict_moves.sh
# Exits non-zero on any failure.
set -uo pipefail

TML="${TML:-./build/debug/bin/tml.exe}"
DIR="scripts/fixtures/moves"

if [ ! -x "$TML" ]; then
    echo "FAIL: $TML not found (build first)" >&2
    exit 1
fi

pass=0
fail=0

# A negative fixture must FAIL to build AND mention a move diagnostic.
expect_move_error() {
    local name="$1"
    local file="$DIR/$name"
    local out
    # --no-cache: `tml build` can serve a stale cached compile for a stable
    # path (phase27c cache-staleness class), masking the diagnostic on repeat
    # runs. The borrow check itself is deterministic on fresh input.
    out="$("$TML" build "$file" --no-cache 2>&1)"
    local rc=$?
    if [ $rc -eq 0 ]; then
        printf '  FAIL  %s (expected move error, compiled cleanly)\n' "$name"
        fail=$((fail + 1))
        return
    fi
    if printf '%s' "$out" | grep -qiE "use of moved value|moved value|after move"; then
        printf '  PASS  %s (rejected: move diagnostic)\n' "$name"
        pass=$((pass + 1))
    else
        printf '  FAIL  %s (non-zero exit but no move diagnostic)\n' "$name"
        printf '        %s\n' "$out" | head -3
        fail=$((fail + 1))
    fi
}

# The deprecated opt-out must suppress the move diagnostic (the fixture may
# still fail later in codegen — that is exactly the pre-flip behavior the
# default now prevents — so only assert the DIAGNOSTIC is gone).
expect_optout_suppresses() {
    local name="$1"
    local file="$DIR/$name"
    local out
    out="$(TML_STRICT_MOVES=0 "$TML" build "$file" --no-cache 2>&1)"
    if printf '%s' "$out" | grep -qiE "use of moved value"; then
        printf '  FAIL  %s (TML_STRICT_MOVES=0 still emits move error)\n' "$name"
        fail=$((fail + 1))
    else
        printf '  PASS  %s (opt-out suppresses diagnostic)\n' "$name"
        pass=$((pass + 1))
    fi
}

# The positive probe must run exit 0 and print "drop R" exactly once.
expect_single_drop() {
    local name="$1"
    local file="$DIR/$name"
    local out
    out="$("$TML" run "$file" 2>&1)"
    local rc=$?
    local drops
    drops=$(printf '%s\n' "$out" | grep -c "^drop R$")
    if [ $rc -ne 0 ]; then
        printf '  FAIL  %s (run exited %d)\n' "$name" "$rc"
        printf '        %s\n' "$out" | tail -3
        fail=$((fail + 1))
    elif [ "$drops" -eq 1 ]; then
        printf '  PASS  %s (drop R exactly once)\n' "$name"
        pass=$((pass + 1))
    else
        printf '  FAIL  %s (drop R printed %s times, want 1)\n' "$name" "$drops"
        fail=$((fail + 1))
    fi
}

expect_move_error "neg_use_after_move_list.tml"
expect_move_error "neg_double_consume.tml"
expect_move_error "neg_use_after_let_move.tml"

expect_optout_suppresses "neg_double_consume.tml"

expect_single_drop "pos_single_drop_let_move.tml"

printf '\n[strict_moves] pass=%d fail=%d\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
