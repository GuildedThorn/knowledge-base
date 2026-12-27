#include "ring.h"
#include <stdio.h>

int main(void)
{
    unsigned char storage[3];
    struct ring queue;
    unsigned char byte;
    if (ring_init(&queue, storage, sizeof storage) != 0) {
        return 1;
    }
    if (ring_push(&queue, 'A') != 0 || ring_push(&queue, 'B') != 0) {
        return 1;
    }
    while (ring_pop(&queue, &byte) == 0) {
        putchar(byte);
    }
    putchar('\n');
    return ferror(stdout) || fflush(stdout) == EOF ? 1 : 0;
}
