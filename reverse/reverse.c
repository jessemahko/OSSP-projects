/* reverse.c - print lines of a file (or stdin) in reverse order. */

#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

/* One line; len is stored since lines may contain '\0'. */
typedef struct node {
    char *line;
    size_t len;
    struct node *next;
} node_t;

static void malloc_failed(void)
{
    fprintf(stderr, "malloc failed\n");
    exit(1);
}

static void cannot_open(const char *name)
{
    fprintf(stderr, "error: cannot open file '%s'\n", name);
    exit(1);
}

/* Same file? Compare device and inode, since names can differ. */
static int same_file(const char *in, const char *out)
{
    struct stat s_in, s_out;

    if (strcmp(in, out) == 0)
        return 1;
    if (stat(in, &s_in) != 0 || stat(out, &s_out) != 0)
        return 0;
    return s_in.st_dev == s_out.st_dev && s_in.st_ino == s_out.st_ino;
}

/* Read all lines into a list, last line first. */
static node_t *read_lines(FILE *in)
{
    node_t *head = NULL;
    char *buf = NULL;
    size_t cap = 0;
    ssize_t n;

    errno = 0;
    while ((n = getline(&buf, &cap, in)) != -1) {
        node_t *nd = malloc(sizeof(*nd));
        if (nd == NULL)
            malloc_failed();

        /* Take ownership of getline's buffer to avoid copying. */
        nd->line = buf;
        nd->len = (size_t)n;
        nd->next = head;
        head = nd;

        buf = NULL;
        cap = 0;
        errno = 0;
    }

    /* getline() returns -1 on both EOF and error. */
    if (errno == ENOMEM)
        malloc_failed();
    if (ferror(in)) {
        fprintf(stderr, "error: failed to read input\n");
        exit(1);
    }

    free(buf);
    return head;
}

/* Print lines, adding a newline if one is missing. */
static void write_lines(const node_t *head, FILE *out)
{
    for (const node_t *p = head; p != NULL; p = p->next) {
        fwrite(p->line, 1, p->len, out);
        if (p->len == 0 || p->line[p->len - 1] != '\n')
            fputc('\n', out);
    }
}

static void free_lines(node_t *head)
{
    while (head != NULL) {
        node_t *next = head->next;
        free(head->line);
        free(head);
        head = next;
    }
}

int main(int argc, char *argv[])
{
    FILE *in = stdin;
    FILE *out = stdout;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc >= 2) {
        in = fopen(argv[1], "r");
        if (in == NULL)
            cannot_open(argv[1]);
    }

    /* Check before fopen("w"), which would truncate the input. */
    if (argc == 3) {
        if (same_file(argv[1], argv[2])) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
        out = fopen(argv[2], "w");
        if (out == NULL)
            cannot_open(argv[2]);
    }

    node_t *lines = read_lines(in);
    write_lines(lines, out);
    free_lines(lines);

    if (in != stdin)
        fclose(in);

    /* Catch write errors on flush. */
    if (out != stdout) {
        if (fclose(out) != 0) {
            fprintf(stderr, "error: failed to write output\n");
            exit(1);
        }
    } else if (fflush(stdout) != 0) {
        fprintf(stderr, "error: failed to write output\n");
        exit(1);
    }

    return 0;
}
