#!/bin/sh
# Builds the calculator, types into it and checks what it prints.
cd "$(dirname "$0")" || exit 1
program=$(mktemp)
trap 'rm -f "$program"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror calculator.cpp -o "$program" || exit 1
failed=0

check() { # what to type, what must appear
    shown=$(printf "$1" | timeout 5 "$program")
    if [ $? -eq 0 ] && printf '%s\n' "$shown" | grep -qF -- "$2"; then
        echo "ok    $2"
    else
        echo "FAIL  $2"; failed=1
    fi
}

check '1\n1\n2.5\n4\n0\n' 'Result: 6.5'
check '1\n2\n2\n5\n0\n' 'Result: -3'
check '1\n3\n6\n7\n0\n' 'Result: 42'
check '1\n4\n1\n8\n0\n' 'Result: 0.125'
check '1\n4\n1\n0\n0\n' 'cannot divide by zero'
check '2\n1\n30\n0\n' 'Result: 0.5'
check '2\n2\n90\n0\n' 'Result: 0'
check '3\n2\n10\n0\n' 'Result: 1024'
check '3\n-1\n0.5\n0\n' 'has no answer'
check '2\n3\n45\n0\n' 'Result: 1'
check '2\n3\n90\n0\n' 'has no value'
check '2\n3\n180\n0\n' 'Result: 0'
check '5\n2.25\n0\n' 'Result: 1.5'
check '5\n-4\n0\n' 'no real square root'
check '4\n1\n0\n' 'Result: 0'
check '4\n-5\n0\n' 'needs a number above zero'
check 'abc\n9\n0\n' 'Choose a number from 0 to 5'
check '1\n1\n2\n' 'Goodbye'
exit $failed
