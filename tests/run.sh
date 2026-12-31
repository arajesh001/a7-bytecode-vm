#!/usr/bin/env bash
# Runs each tests/**/X.a7 that has an X.expected; usage: tests/run.sh [binary]
# The mode flag comes from the folder: tests/lexer -> --tokens, tests/parser -> --ast,
# tests/compiler -> --bytecode, tests/vm -> --run
# tests/parser/errors and tests/compiler/errors must fail with exit code 65 (syntax error),
# tests/vm/errors with 70 (runtime error); everything else must exit 0
# Optional RUNNER env var wraps each run, e.g. RUNNER="valgrind -q --leak-check=full --error-exitcode=1"

BIN="${1:-build/$(uname -s | tr A-Z a-z)-debug/a7}"

if [ ! -x "$BIN" ]; then
    echo "run.sh: binary '$BIN' not found; run make first" >&2
    exit 2
fi

pass=0
fail=0

while IFS= read -r src; do
    expected="${src%.a7}.expected"
    [ -f "$expected" ] || continue

    want_status=0
    case "$src" in
        tests/lexer/*)  flag="--tokens" ;;
        tests/parser/errors/*) flag="--ast"; want_status=65 ;;
        tests/parser/*) flag="--ast" ;;
        tests/compiler/errors/*) flag="--bytecode"; want_status=65 ;;
        tests/compiler/*) flag="--bytecode" ;;
        tests/vm/errors/*) flag="--run"; want_status=70 ;;
        tests/vm/*) flag="--run" ;;
        *)
            echo "FAIL $src (no mode flag for this folder; add one in tests/run.sh)"
            fail=$((fail + 1))
            continue
            ;;
    esac

    # RUNNER is unquoted on purpose so it can hold a command plus its options
    actual="$($RUNNER "$BIN" "$flag" "$src" 2>&1)"
    status=$?

    if [ $status -ne $want_status ]; then
        echo "FAIL $src (exit code $status, expected $want_status)"
        echo "$actual" | sed 's/^/    /'
        fail=$((fail + 1))
    elif diff -u "$expected" <(printf '%s\n' "$actual") > /dev/null; then
        pass=$((pass + 1))
    else
        echo "FAIL $src"
        diff -u "$expected" <(printf '%s\n' "$actual") | sed 's/^/    /'
        fail=$((fail + 1))
    fi
done < <(find tests -name '*.a7' | sort)

echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
