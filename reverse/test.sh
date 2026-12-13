#!/bin/sh
# test.sh - automated tests for reverse. Run with: make test
# Each test checks the output, the error message and the exit code.

PASS=0
FAIL=0
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT

check() { # name, expected, actual
    if [ "$2" = "$3" ]; then
        PASS=$((PASS + 1)); echo "PASS  $1"
    else
        FAIL=$((FAIL + 1)); echo "FAIL  $1"
        echo "  expected: $2"; echo "  actual:   $3"
    fi
}

printf 'hello\nthis\nis\na file\n' > "$T/in.txt"
EXPECTED=$(printf 'a file\nis\nthis\nhello')

# 1. stdin -> stdout
check "stdin to stdout" "$EXPECTED" "$(./reverse < "$T/in.txt")"

# 2. file -> stdout
check "file to stdout" "$EXPECTED" "$(./reverse "$T/in.txt")"

# 3. file -> file
./reverse "$T/in.txt" "$T/out.txt"
check "file to file" "$EXPECTED" "$(cat "$T/out.txt")"

# 4. same file (same name) must fail and must not destroy the input
ERR=$(./reverse "$T/in.txt" "$T/in.txt" 2>&1 >/dev/null); RC=$?
check "same file: message" "Input and output file must differ" "$ERR"
check "same file: exit code" "1" "$RC"
check "same file: input untouched" "hello" "$(head -n 1 "$T/in.txt")"

# 5. same file under a different path, and via a hard link
ERR=$(cd "$T" && "$OLDPWD/reverse" in.txt ./in.txt 2>&1); RC=$?
check "same file, other path" "Input and output file must differ|1" "$ERR|$RC"
ln "$T/in.txt" "$T/link.txt"
ERR=$(./reverse "$T/in.txt" "$T/link.txt" 2>&1); RC=$?
check "same file, hard link" "Input and output file must differ|1" "$ERR|$RC"

# 6. missing input file
ERR=$(./reverse "$T/nope.txt" 2>&1); RC=$?
check "bad input file" "error: cannot open file '$T/nope.txt'|1" "$ERR|$RC"

# 7. output file that cannot be opened
ERR=$(./reverse "$T/in.txt" "$T/no/such/dir.txt" 2>&1); RC=$?
check "bad output file" "error: cannot open file '$T/no/such/dir.txt'|1" "$ERR|$RC"

# 8. too many arguments
ERR=$(./reverse a b c 2>&1); RC=$?
check "too many args" "usage: reverse <input> <output>|1" "$ERR|$RC"

# 9. errors go to stderr, not stdout
OUT=$(./reverse a b c 2>/dev/null)
check "errors on stderr" "" "$OUT"

# 10. empty input
check "empty input" "" "$(printf '' | ./reverse)"

# 11. last line without trailing newline
check "no final newline" "$(printf 'c\nb\na')" "$(printf 'a\nb\nc' | ./reverse)"

# 12. a very long line (1 MB)
head -c 1000000 /dev/zero | tr '\0' 'x' > "$T/long.txt"; echo >> "$T/long.txt"
echo short >> "$T/long.txt"
./reverse "$T/long.txt" "$T/long_out.txt"
check "1 MB line" "short|1000000" \
    "$(head -n 1 "$T/long_out.txt")|$(sed -n 2p "$T/long_out.txt" | tr -d '\n' | wc -c | tr -d ' ')"

# 13. a very long file (1,000,000 lines)
seq 1 1000000 > "$T/many.txt"
check "1,000,000 lines" "1000000|1" \
    "$(./reverse "$T/many.txt" | head -n 1)|$(./reverse "$T/many.txt" | tail -n 1)"

echo
echo "$PASS passed, $FAIL failed"
[ "$FAIL" -eq 0 ]
