/* my-unzip: decompress my-zip output (4-byte count + 1 char per entry). */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        int32_t count;
        char c;

        /* Read entries until EOF. */
        while (fread(&count, sizeof(int32_t), 1, fp) == 1 &&
               fread(&c, sizeof(char), 1, fp) == 1) {
            for (int32_t j = 0; j < count; j++) {
                printf("%c", c);
            }
        }

        fclose(fp);
    }

    return 0;
}
