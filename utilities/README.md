# Unix Utilities

Simple C versions of `cat`, `grep`, `zip` and `unzip`, made for the OSTEP
"initial-utilities" project.

## Building

```sh
make
```

Or compile one by hand, e.g. `gcc -o my-cat my-cat.c -Wall -Werror`.

## Programs

**my-cat** prints files.

```sh
./my-cat file1 [file2 ...]
```

**my-grep** prints lines that contain the search term (case sensitive).
With no files it reads from stdin.

```sh
./my-grep searchterm [file ...]
```

**my-zip** compresses files with run-length encoding. Each run is written
as a 4-byte count followed by the character. Multiple files are treated as
one stream.

```sh
./my-zip file1 [file2 ...] > output.z
```

**my-unzip** turns `my-zip` output back into the original text.

```sh
./my-unzip output.z
```

If a file can't be opened, the program prints `<name>: cannot open file`
and exits with 1. Except for `my-cat`, running with no arguments prints a
usage line and exits with 1.

## Testing

`./demo.sh` builds everything and runs each utility, including error cases
and a zip/unzip round trip checked with `cmp`.
