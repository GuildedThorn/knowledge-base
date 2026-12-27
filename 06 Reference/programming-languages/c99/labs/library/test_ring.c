#include "ring.h"
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "line %d: %s\n", __LINE__, #condition); return 1; \
} } while (0)

int main(void)
{
    unsigned char storage[3];
    struct ring queue;
    unsigned char out = 99;
    CHECK(ring_init(&queue, storage, sizeof storage) == 0);
    CHECK(ring_pop(&queue, &out) == -1 && out == 99);
    CHECK(ring_push(&queue, 0) == 0);
    CHECK(ring_push(&queue, 1) == 0);
    CHECK(ring_push(&queue, 2) == 0);
    CHECK(ring_push(&queue, 3) == -1);
    CHECK(ring_pop(&queue, &out) == 0 && out == 0);
    CHECK(ring_push(&queue, 3) == 0);
    CHECK(ring_pop(&queue, &out) == 0 && out == 1);
    CHECK(ring_pop(&queue, &out) == 0 && out == 2);
    CHECK(ring_pop(&queue, &out) == 0 && out == 3);
    CHECK(ring_pop(&queue, &out) == -1 && out == 3);
    CHECK(ring_init(&queue, storage, 1) == 0);
    for (unsigned i = 0; i < 1000; ++i) {
        CHECK(ring_push(&queue, (unsigned char)i) == 0);
        CHECK(ring_push(&queue, 1) == -1);
        CHECK(ring_pop(&queue, &out) == 0 && out == (unsigned char)i);
    }
    CHECK(ring_init(&queue, storage, 0) == -1);
    CHECK(queue.capacity == 1);
    puts("ring tests passed");
    return 0;
}
