# reverse

A small Unix utility written in C that prints the lines of a file in reverse order.

## Building

```
make          # builds ./reverse  (gcc -Wall -Wextra -Werror -std=c99)
make test     # builds and runs the automated test suite
make clean    # removes the binary
```

## Usage

```
./reverse                       # read stdin,     write stdout
./reverse input.txt             # read input.txt, write stdout
./reverse input.txt output.txt  # read input.txt, write output.txt
```

Example:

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

1. **Argument handling** – `main()` checks the argument count, then opens the input file (or uses `stdin`) and the output file (or uses `stdout`).
2. **Reading** – `read_lines()` reads one line at a time with `getline()`. `getline()` allocates and grows its own buffer, so a line can be any length.
3. **Storing** – each line is placed in a new node that is pushed onto the **front** of a singly linked list. The buffer `getline()` returned is handed straight to the node, so no line is copied. A linked list grows one node at a time, so the file can be any length (memory is the only limit).
4. **Writing** – because the newest line is always at the head, walking the list from head to tail gives the lines in reverse order. `write_lines()` uses `fwrite()` with the stored length, so lines containing `\0` bytes are printed correctly.
5. **Cleanup** – `free_lines()` frees every node and line. Valgrind reports *"All heap blocks were freed – no leaks are possible"*.

## Assumptions and errors

All error messages go to **stderr** using `fprintf(stderr, ...)`. Every error exits with code **1**.

| Case | Behaviour |
|---|---|
| Input and output are the same file | Prints `Input and output file must differ` and exits with 1. The check compares the **device and inode numbers** from `stat()`, so `a.txt` vs `./a.txt`, or a hard link to the same file, is also caught. The check runs **before** the output file is opened. Opening a file with `"w"` empties it, so checking afterwards would already have destroyed the input. |
| Very long lines | Handled by `getline()`, which grows its buffer as needed. Tested with a 1,000,000-character line. |
| Very long files | Handled by the linked list. Tested with a 1,000,000-line file. |
| Input or output file cannot be opened | Prints `error: cannot open file '<name>'` and exits with 1. |
| `malloc()` fails | Prints `malloc failed` and exits with 1. This also covers `getline()` failing to allocate memory (it sets `errno` to `ENOMEM`). Tested by limiting memory with `ulimit -v`. |
| Too many arguments | Prints `usage: reverse <input> <output>` and exits with 1. |

Additional assumptions:

* **Final line without a newline** – if the last line of the input has no trailing `\n`, one is added when it is printed. Otherwise it would run into the next line of output.
* **Empty input** – produces empty output and exits with 0.
* **Line contents are preserved byte for byte** – nothing is trimmed, including trailing spaces.
* **Read/write errors** – a read error, or a failed `fclose()`/`fflush()` on the output (for example, a full disk), prints an error and exits with 1. That way lost output is not reported as success.

## Testing

`test.sh` (run with `make test`) contains 16 automated checks covering all three ways to run the program and every error case. Each check verifies the exit code, and also verifies that error messages go to stderr rather than stdout.
