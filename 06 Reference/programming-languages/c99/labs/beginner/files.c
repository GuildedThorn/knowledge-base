#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fputs("usage: files PATH\n", stderr);
        return 1;
    }
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }
    int byte;
    unsigned long count = 0;
    while ((byte = fgetc(file)) != EOF) {
        /* Limit this demonstration to small files (count must fit). */
        ++count;
    }
    int failed = ferror(file);
    if (fclose(file) == EOF) {
        failed = 1;
    }
    if (failed) {
        fputs("file operation failed\n", stderr);
        return 1;
    }
    printf("bytes=%lu\n", count);
    return 0;
}
