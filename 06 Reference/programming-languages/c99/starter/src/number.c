#include "number.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>

int number_parse(const char *text, int *out)
{
    const char *p = text;
    char *end;
    long value;

    if (*p == '+' || *p == '-') {
        ++p;
    }
    if (*p == '\0') {
        return -1;
    }
    for (; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return -1;
        }
    }
    errno = 0;
    value = strtol(text, &end, 10);
    if (errno == ERANGE || *end != '\0' || value < INT_MIN || value > INT_MAX) {
        return -1;
    }
    *out = (int)value;
    return 0;
}
