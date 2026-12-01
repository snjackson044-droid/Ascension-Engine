#!/bin/sh
# Local check for ASCENSION — mirrors .github/workflows/ascension.yml.
# Usage: sh scripts/ascension-check.sh
# Compiles ascension.cpp with the same flags as the workflow, then runs
# the smoke tests. Exits non-zero on the first failure.
# The program writes ascension_events.txt / ascension_memory.txt /
# ascension_profile.txt at runtime, so each check runs in its own fresh
# temp directory (the character remembers across sessions, so checks
# must not share profile state) to keep the repo clean.
set -eu

cd "$(dirname "$0")/.."

echo "Compiling ascension.cpp..."
g++ -std=c++17 -Wall -Wextra -o /tmp/ascension_check ascension.cpp
echo "Compile OK."

trap 'rm -rf /tmp/ascension_check' EXIT

# Run the binary with scripted input in a fresh temp dir and
# check the output contains the expected text.
# Usage: expect <name> <printf-input> <expected-text>
expect() {
    name=$1; input=$2; wanted=$3
    dir=$(mktemp -d /tmp/ascension_check_run.XXXXXX)
    output=$(cd "$dir" && printf '%b' "$input" | /tmp/ascension_check)
    rm -rf "$dir"
    echo "$output" | grep -q "$wanted" || {
        echo "FAIL $name: missing [$wanted]"
        echo "$output"
        exit 1
    }
    echo "Smoke test $name OK."
}

echo "Smoke test 1: start up and shut down..."
expect 1 '0\n' "ASCENSION ENGINE"
expect 1 '0\n' "Observation Engine: ONLINE"
expect 1 '0\n' "Initialization complete."
expect 1 '0\n' "ASCENSION ENGINE TERMINATED."

echo "Smoke test 2: Observation (hello world test)..."
expect 2 '2\nhello world test\n0\n' "Character count: 16"
expect 2 '2\nhello world test\n0\n' "Word count: 3"
expect 2 '2\nhello world test\n0\n' "Observation complete."

echo "Smoke test 3: Mathematics Engine (3 * 4)..."
expect 3 '7\n3\n*\n4\n0\n' "Result: 12"

echo "Smoke test 4: Character remembers name and fact..."
expect 4 '1\nmy name is Saul\nremember that my favourite colour is blue\nwhat is my name?\nwhat is my favourite colour?\nback\n0\n' "Your favourite colour is blue."

echo "Smoke test 5: Character answers from ecosystem knowledge..."
expect 5 '1\ntell me about the three-leg hub\nback\n0\n' "71 of 71"
expect 5 '1\ntell me about foxmail\nback\n0\n' "Outlook"

echo "Smoke test 6: Character answers and gives an opinion..."
expect 6 '1\nwhat is truth\nback\n0\n' "Separate what is known"
expect 6 '1\nwhat do you think about awareness\nback\n0\n' "In my view"

echo "Smoke test 7: Character is honest about live news and weather..."
expect 7 '1\nwhat are the top news stories today\nback\n0\n' "cannot fetch live news"
expect 7 '1\nwhat is the weather tomorrow\nback\n0\n' "cannot fetch live weather"

echo "Smoke test 8: Character does not guess, and menu 13/14 work..."
expect 8 '1\nblorptastic quibbles\nback\n0\n' "I will not guess"
expect 8 '13\nback\n14\n0\n' "Three-leg hub"

echo "All ASCENSION checks passed."
