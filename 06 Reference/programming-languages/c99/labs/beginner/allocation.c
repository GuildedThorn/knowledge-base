#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 4;
    int *values;
    if (count > SIZE_MAX / sizeof *values) {
        return 1;
    }
    values = malloc(count * sizeof *values);
    if (values == NULL) {
        fputs("allocation failed\n", stderr);
        return 1;
    }
    for (size_t i = 0; i < count; ++i) {
        values[i] = (int)i * 10; /* i is 0..3, so this cast is in range */
    }
    printf("first=%d last=%d\n", values[0], values[count - 1]);
    free(values);
    return 0;
}
