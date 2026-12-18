#!/usr/bin/env bash
# Runs each tests/**/X.a7 that has an X.expected; usage: tests/run.sh [binary]
# The mode flag comes from the folder: tests/lexer -> --tokens, tests/parser -> --ast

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

    case "$src" in
        tests/lexer/*)  flag="--tokens" ;;
        tests/parser/*) flag="--ast" ;;
        *)
            echo "FAIL $src (no mode flag for this folder; add one in tests/run.sh)"
            fail=$((fail + 1))
            continue
            ;;
    esac

    actual="$("$BIN" "$flag" "$src" 2>&1)"
    status=$?

    if [ $status -ne 0 ]; then
        echo "FAIL $src (exit code $status)"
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
