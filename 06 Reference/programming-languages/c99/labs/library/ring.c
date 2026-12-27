#include "ring.h"

int ring_init(struct ring *ring, unsigned char *storage, size_t capacity)
{
    if (ring == NULL || storage == NULL || capacity == 0) {
        return -1;
    }
    ring->data = storage;
    ring->capacity = capacity;
    ring->head = 0;
    ring->length = 0;
    return 0;
}

int ring_push(struct ring *ring, unsigned char value)
{
    size_t tail;
    if (ring->length == ring->capacity) {
        return -1;
    }
    /* Equivalent to (head + length) % capacity, without sum overflow. */
    size_t remaining = ring->capacity - ring->head;
    tail = ring->length >= remaining ? ring->length - remaining : ring->head + ring->length;
    ring->data[tail] = value;
    ++ring->length;
    return 0;
}

int ring_pop(struct ring *ring, unsigned char *out)
{
    if (ring->length == 0 || out == NULL) {
        return -1;
    }
    *out = ring->data[ring->head];
    ++ring->head;
    if (ring->head == ring->capacity) {
        ring->head = 0;
    }
    --ring->length;
    return 0;
}
