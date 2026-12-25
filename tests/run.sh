#!/bin/bash
# Run from the project folder: ./tests/run.sh

./P232 tests/myCprog.c
gcc expanded.c -o expanded
./expanded

for file in tests/bad_*.c
do
    if ./P232 $file
    then
        echo "FAIL: $file was accepted"
    else
        echo "ok: $file rejected"
    fi
done
