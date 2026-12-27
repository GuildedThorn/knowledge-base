#include "vector.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "line %d: %s\n", __LINE__, #condition); return 1; \
} } while (0)

static int fail_next;
static unsigned calls;

static void *controlled_resize(void *allocation, size_t bytes)
{
    ++calls;
    if (fail_next) {
        fail_next = 0;
        return NULL;
    }
    return realloc(allocation, bytes);
}

int main(void)
{
    struct vector values;
    vector_init(&values, controlled_resize);
    fail_next = 1;
    CHECK(vector_push(&values, 7) == -1);
    CHECK(values.data == NULL && values.length == 0 && values.capacity == 0);
    CHECK(vector_push(&values, 7) == 0);
    CHECK(vector_push(&values, 8) == 0);
    int *old_data = values.data;
    size_t old_capacity = values.capacity;
    fail_next = 1;
    CHECK(vector_reserve(&values, old_capacity + 10) == -1);
    CHECK(values.data == old_data && values.capacity == old_capacity);
    CHECK(values.length == 2 && values.data[0] == 7 && values.data[1] == 8);
    unsigned before = calls;
    CHECK(vector_reserve(&values, SIZE_MAX) == -1);
    CHECK(calls == before); /* reject impossible byte counts before allocator */
    for (int i = 0; i < 1000; ++i) {
        CHECK(vector_push(&values, i) == 0);
    }
    for (size_t i = 0; i < 1000; ++i) {
        CHECK(values.data[i + 2] == (int)i);
    }
    vector_destroy(&values);
    CHECK(values.data == NULL && values.length == 0 && values.capacity == 0);
    CHECK(vector_push(&values, 99) == 0);
    vector_destroy(&values);
    vector_destroy(&values);
    puts("vector tests passed");
    return 0;
}
