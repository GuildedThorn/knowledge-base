#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char line[64];
    char *end;
    long value;
    if (fgets(line, sizeof line, stdin) == NULL) {
        fputs("input required\n", stderr);
        return 1;
    }
    /* This lesson requires a newline-terminated line. */
    char *newline = strchr(line, '\n');
    if (newline == NULL) {
        fputs("line too long or missing newline\n", stderr);
        return 1;
    }
    *newline = '\0';
    errno = 0;
    value = strtol(line, &end, 10);
    if (end == line || *end != '\0' || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX) {
        fputs("invalid integer\n", stderr);
        return 1;
    }
    printf("you entered %d\n", (int)value);
    return 0;
}
