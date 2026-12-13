#!/bin/bash
# Builds the utilities and demonstrates each one, including error cases.
# Run from the project folder:  ./demo.sh
# Temporary test files are created in a scratch folder and removed at the end.

set -u
cd "$(dirname "$0")"
make -s || exit 1

T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT

printf '#include <stdio.h>\nint main(void) { return 0; }\n' > "$T/main.c"
printf 'this line has foo in it\nno match here\nso does this foolish line; do you see where?\nFoo with capital F is not matched\neven this line, which has barfood in it, will be printed.\n' > "$T/bar.txt"
printf 'aaaaaaaaaabbbb' > "$T/file.txt"

run() { echo; echo "\$ $*"; "$@"; echo "[exit status: $?]"; }

echo "================ my-cat ================"
run ./my-cat "$T/main.c"
run ./my-cat "$T/main.c" "$T/file.txt"
run ./my-cat
run ./my-cat does-not-exist.txt

echo; echo "================ my-grep ================"
run ./my-grep foo "$T/bar.txt"
echo; echo "\$ cat bar.txt | ./my-grep line"
./my-grep line < "$T/bar.txt"; echo "[exit status: $?]"
run ./my-grep
run ./my-grep foo does-not-exist.txt

echo; echo "================ my-zip / my-unzip ================"
run ./my-cat "$T/file.txt"; echo
echo; echo "\$ ./my-zip file.txt > file.z"
./my-zip "$T/file.txt" > "$T/file.z"; echo "[exit status: $?]"
echo; echo "\$ od -An -tx1 file.z     # 4-byte count + 1 character per run"
od -An -tx1 "$T/file.z"
run ./my-unzip "$T/file.z"; echo
run ./my-zip
run ./my-unzip

echo; echo "\$ ./my-zip my-cat.c my-grep.c > src.z && ./my-unzip src.z | cmp - <(cat my-cat.c my-grep.c)"
./my-zip my-cat.c my-grep.c > "$T/src.z"
if ./my-unzip "$T/src.z" | cmp -s - <(cat my-cat.c my-grep.c); then
    echo "Round trip OK: decompressed output is identical to the originals"
else
    echo "Round trip FAILED"
fi
