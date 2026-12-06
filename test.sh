#!/bin/bash
# Practice runner. Usage (from cpp/): ../test.sh test.out solution.cc
# Runs every test/*.txt file, then reports which stages you've passed.
# Works with the bash 3.2 and BSD tools that ship with macOS.

BIN="$PWD/$1"
SRC="$PWD/$2"
OUT="$(mktemp)"
LIMIT="${LIMIT:-120}"      # seconds allowed per test file
STAGE2_CASE="t4_large"
STAGE2_MS=1000

cd "$(dirname "$0")" || exit 1
trap 'rm -f "$OUT"' EXIT

if [ ! -x "$BIN" ]; then
    echo "No test binary at $BIN. Run 'make test' from cpp/."
    exit 1
fi
if [ ! -f "$SRC" ]; then
    echo "No solution file at $SRC."
    exit 1
fi

EXPECTED=0
FAILED_FILES=""
for TEST in test/*.txt; do
    N=$(grep -v '^[[:space:]]*#' "$TEST" | grep -c '[^[:space:]]')
    EXPECTED=$((EXPECTED + N))
    # perl's alarm gives a time limit without GNU timeout, which macOS doesn't have.
    # The 2>/dev/null only hides bash's own "Segmentation fault" line; the program's
    # output, including sanitizer reports, still goes to your terminal through fd 3.
    { perl -e 'alarm shift; exec @ARGV or die "exec: $!\n"' "$LIMIT" "$BIN" "$OUT" "$TEST" 2>&3; } 3>&2 2>/dev/null
    STATUS=$?
    if [ $STATUS -ne 0 ]; then
        if [ $STATUS -eq 142 ]; then
            echo; echo "TIMEOUT: $TEST took longer than $LIMIT s."
        elif [ $STATUS -gt 128 ]; then
            echo; echo "CRASH: $TEST stopped with signal $((STATUS - 128))."
        fi
        FAILED_FILES="$FAILED_FILES $TEST"
    fi
done

PASSED=$(grep -c . "$OUT")
echo
echo "Passed $PASSED of $EXPECTED cases."

if [ -n "$FAILED_FILES" ] || [ "$PASSED" -ne "$EXPECTED" ]; then
    echo "Stage 1 (correct):   not yet"
    exit 1
fi
echo "Stage 1 (correct):   PASSED"

S2=$(awk -v c="$STAGE2_CASE" '$1 == c { print $2 }' "$OUT")
if [ -z "$S2" ]; then
    echo "Stage 2 (efficient): no $STAGE2_CASE result"
    exit 1
fi
if awk -v t="$S2" -v lim="$STAGE2_MS" 'BEGIN { exit !(t < lim) }'; then
    echo "Stage 2 (efficient): PASSED ($STAGE2_CASE $S2 ms, under $STAGE2_MS ms)"
else
    echo "Stage 2 (efficient): not yet ($STAGE2_CASE $S2 ms, needs under $STAGE2_MS ms)"
    exit 1
fi

TOTAL=$(awk '{ s += $2 } END { printf "%.3f", s }' "$OUT")
echo "Stage 3 (fast):      score $TOTAL ms (sum of best times; lower is better)"
