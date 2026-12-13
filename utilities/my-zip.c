/* my-zip: run-length encode files as 4-byte count + 1 char entries. */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static void write_run(int32_t count, char c)
{
    fwrite(&count, sizeof(int32_t), 1, stdout);
    fwrite(&c, sizeof(char), 1, stdout);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    /* Kept across files so runs spanning file boundaries are merged. */
    int32_t count = 0;
    int prev = EOF;

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        int c;
        while ((c = fgetc(fp)) != EOF) {
            if (count > 0 && c == prev) {
                count++;
            } else {
                if (count > 0) {
                    write_run(count, (char)prev);
                }
                prev = c;
                count = 1;
            }
        }

        fclose(fp);
    }

    /* Flush the last run. */
    if (count > 0) {
        write_run(count, (char)prev);
    }

    return 0;
}
