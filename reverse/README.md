# reverse

Prints the lines of a file in reverse order. Written in C.

## Building

```
make        # build ./reverse
make test   # build and run the tests
make clean  # remove the binary
```

## Usage

```
./reverse                       # stdin -> stdout
./reverse input.txt             # input.txt -> stdout
./reverse input.txt output.txt  # input.txt -> output.txt
```

```
$ cat input.txt
hello
this
is
a file
$ ./reverse input.txt
a file
is
this
hello
```

## How it works

Lines are read one at a time with `getline()`, so they can be any length. Each line is pushed onto the front of a linked list, so the file can be any length too. Walking the list from the start gives the lines in reverse. Everything is freed at the end (Valgrind shows no leaks).

## Errors

All errors go to stderr and exit with code 1.

- Too many arguments: `usage: reverse <input> <output>`
- File can't be opened: `error: cannot open file '<name>'`
- Input and output are the same file: `Input and output file must differ`. This is checked with `stat()` before the output is opened, so `a.txt` vs `./a.txt` and hard links are caught too.
- Out of memory: `malloc failed`
- Read or write errors are also reported, so lost output isn't treated as success.

## Other notes

- If the last line has no newline, one is added.
- Empty input gives empty output.
- Lines are kept exactly as they are, including trailing spaces and `\0` bytes.

## Testing

`make test` runs `test.sh`, which has 16 checks covering all three ways to run the program and every error case.
