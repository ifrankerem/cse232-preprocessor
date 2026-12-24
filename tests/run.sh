#!/bin/sh
# Runs every tests/X.c that has a tests/X.expected and compares the output,
# then checks that every tests/bad_*.c is rejected.
set -e
cd "$(dirname "$0")/.."

fail=0
for e in tests/*.expected; do
    f="${e%.expected}.c"
    ./P232 "$f"
    gcc -Wall -Wextra -Werror expanded.c -o expanded
    if ./expanded | diff "$e" -; then
        echo "ok: $f output matches"
    else
        echo "FAIL: $f output differs"
        fail=1
    fi
done

for f in tests/bad_*.c; do
    if ./P232 "$f" 2>/dev/null; then
        echo "FAIL: $f was accepted"
        fail=1
    else
        echo "ok: $f rejected"
    fi
done
exit $fail
