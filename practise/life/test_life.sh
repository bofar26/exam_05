
#!/bin/bash

# Exam Rank 05 - LIFE strict test suite
# Usage: bash test_life.sh

set -u

PROGRAM="./life"
PASSED=0
FAILED=0

if [ ! -x "$PROGRAM" ]; then
    echo "ERROR: ./life not found"
    exit 1
fi

TMPDIR_TEST=$(mktemp -d) || exit 1
trap 'rm -rf "$TMPDIR_TEST"' EXIT

check()
{
    local name="$1"
    local width="$2"
    local height="$3"
    local iterations="$4"
    local input="$5"
    local status

    shift 5

    # Each remaining argument is one complete expected row.
    # printf preserves spaces and final newlines.
    printf '%s\n' "$@" > "$TMPDIR_TEST/expected"

    printf '%s' "$input" |
        "$PROGRAM" "$width" "$height" "$iterations" \
        > "$TMPDIR_TEST/actual"

    status=$?

    if [ "$status" -eq 0 ] &&
       cmp -s "$TMPDIR_TEST/expected" "$TMPDIR_TEST/actual"
    then
        printf '[PASS] %s\n' "$name"
        PASSED=$((PASSED + 1))
    else
        printf '[FAIL] %s\n' "$name"
        printf 'Exit code: %s\n' "$status"

        echo "Expected:"
        cat -e "$TMPDIR_TEST/expected"

        echo "Actual:"
        cat -e "$TMPDIR_TEST/actual"

        FAILED=$((FAILED + 1))
    fi
}

echo "===== EMPTY BOARD ====="

check "empty 3x3" 3 3 0 "" \
    "   " \
    "   " \
    "   "

check "empty 5x2" 5 2 0 "" \
    "     " \
    "     "

echo "===== BASIC DRAWING ====="

check "draw origin" 3 3 0 "x" \
    "O  " \
    "   " \
    "   "

check "move right then draw" 3 3 0 "dx" \
    " O " \
    "   " \
    "   "

check "move down then draw" 3 3 0 "sx" \
    "   " \
    "O  " \
    "   "

check "horizontal line" 5 3 0 "xdddd" \
    "OOOOO" \
    "     " \
    "     "

check "vertical line" 3 5 0 "xssss" \
    "O  " \
    "O  " \
    "O  " \
    "O  " \
    "O  "

echo "===== PEN TOGGLE ====="

check "pen off and on again" 5 3 0 "xddxddx" \
    "OOO O" \
    "     " \
    "     "

check "two drawing segments" 5 3 0 "xdxddx" \
    "OO O " \
    "     " \
    "     "

check "turn pen off immediately" 5 2 0 "xxddd" \
    "O    " \
    "     "

echo "===== BOUNDARIES ====="

check "outside left" 3 3 0 "aaax" \
    "   " \
    "   " \
    "   "

check "outside top" 3 3 0 "wwwx" \
    "   " \
    "   " \
    "   "

check "outside right" 3 3 0 "dddddx" \
    "   " \
    "   " \
    "   "

check "return inside board" 3 3 0 "aaadddx" \
    "O  " \
    "   " \
    "   "

echo "===== GAME OF LIFE ====="

check "single cell dies" 3 3 1 "x" \
    "   " \
    "   " \
    "   "

check "two cells die" 3 3 1 "xd" \
    "   " \
    "   " \
    "   "

# Stable 2x2 block
check "block generation 1" 4 4 1 "xdsaw" \
    "OO  " \
    "OO  " \
    "    " \
    "    "

check "block generation 5" 4 4 5 "xdsaw" \
    "OO  " \
    "OO  " \
    "    " \
    "    "

# Horizontal blinker centered at row 2
# Input draws (1,2), (2,2), (3,2)

check "blinker generation 0" 5 5 0 "ssdxdd" \
    "     " \
    "     " \
    " OOO " \
    "     " \
    "     "

check "blinker generation 1" 5 5 1 "ssdxdd" \
    "     " \
    "  O  " \
    "  O  " \
    "  O  " \
    "     "

check "blinker generation 2" 5 5 2 "ssdxdd" \
    "     " \
    "     " \
    " OOO " \
    "     " \
    "     "

check "blinker generation 3" 5 5 3 "ssdxdd" \
    "     " \
    "  O  " \
    "  O  " \
    "  O  " \
    "     "

echo "===== OFFICIAL SUBJECT EXAMPLES ====="

check "official 3x3 iteration 0" 3 3 0 "dxss" \
    " O " \
    " O " \
    " O "

check "official 3x3 iteration 1" 3 3 1 "dxss" \
    "   " \
    "OOO" \
    "   "

check "official 3x3 iteration 2" 3 3 2 "dxss" \
    " O " \
    " O " \
    " O "

echo
echo "===== FINAL RESULT ====="
echo "Passed: $PASSED"
echo "Failed: $FAILED"

if [ "$FAILED" -eq 0 ]; then
    echo "ALL TESTS PASSED!"
    exit 0
else
    echo "SOME TESTS FAILED!"
    exit 1
fi
