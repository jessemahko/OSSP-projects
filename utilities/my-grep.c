/* my-grep: print lines containing the search term (stdin if no files). */

/* Needed for getline() in strict standards mode. */
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void grep_stream(const char *term, FILE *fp)
{
    char *line = NULL;
    size_t cap = 0;

    while (getline(&line, &cap, fp) != -1) {
        if (strstr(line, term) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    const char *term = argv[1];

    if (argc == 2) {
        grep_stream(term, stdin);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }
        grep_stream(term, fp);
        fclose(fp);
    }

    return 0;
}
