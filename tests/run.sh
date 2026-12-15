#!/bin/sh
# Runs tests/myCprog.c end to end, then checks that every tests/bad_*.c is rejected.
set -e
cd "$(dirname "$0")/.."

./P232 tests/myCprog.c
gcc -Wall -Wextra -Werror expanded.c -o expanded
if [ -f tests/myCprog.expected ]; then
    ./expanded | diff tests/myCprog.expected -
    echo "ok: output matches tests/myCprog.expected"
else
    ./expanded
    echo "skip: no tests/myCprog.expected yet"
fi

fail=0
for f in tests/bad_*.c; do
    if ./P232 "$f" 2>/dev/null; then
        echo "FAIL: $f was accepted"
        fail=1
    else
        echo "ok: $f rejected"
    fi
done
exit $fail
