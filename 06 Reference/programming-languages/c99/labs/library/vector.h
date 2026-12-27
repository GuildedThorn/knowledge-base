#ifndef COURSE_VECTOR_H
#define COURSE_VECTOR_H

#include <stddef.h>

struct vector {
    int *data;
    size_t length;
    size_t capacity;
    void *(*resize)(void *allocation, size_t bytes);
};

/* vector must be fresh or already destroyed, not an owner of live storage.
 * NULL resize selects realloc. A supplied callback must have realloc's
 * nonzero-size semantics and produce allocations releasable by free.
 */
void vector_init(struct vector *vector, void *(*resize)(void *, size_t));
/* Live initialized vector required. Failure leaves state/data unchanged. */
int vector_reserve(struct vector *vector, size_t capacity);
int vector_push(struct vector *vector, int value);
/* Frees owned storage; leaves the same resize policy with empty state. */
void vector_destroy(struct vector *vector);

#endif
