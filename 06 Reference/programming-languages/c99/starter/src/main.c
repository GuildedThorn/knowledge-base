#include "number.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    int value;
    if (argc != 2) {
        fprintf(stderr, "usage: %s INTEGER\n", argv[0]);
        return 1;
    }
    if (number_parse(argv[1], &value) != 0) {
        fputs("invalid integer\n", stderr);
        return 1;
    }
    if (printf("%d\n", value) < 0 || fflush(stdout) == EOF) {
        return 1;
    }
    return 0;
}
