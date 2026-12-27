#ifndef COURSE_RING_H
#define COURSE_RING_H

#include <stddef.h>

/* Caller owns both the struct and storage. No allocation or synchronization.
 * Do not modify fields outside ring.c after initialization.
 */
struct ring {
    unsigned char *data;
    size_t capacity;
    size_t head;
    size_t length;
};

/* capacity > 0; storage points to at least capacity bytes.
 * Return -1 on invalid arguments, leaving *ring unchanged.
 */
int ring_init(struct ring *ring, unsigned char *storage, size_t capacity);
/* Following successful init: return -1 on full/empty, 0 on success.
 * pop requires non-NULL out. Rejected operations preserve state/output.
 */
int ring_push(struct ring *ring, unsigned char value);
int ring_pop(struct ring *ring, unsigned char *out);

#endif
