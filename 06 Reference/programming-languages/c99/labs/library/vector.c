#include "vector.h"
#include <stdint.h>
#include <stdlib.h>

void vector_init(struct vector *vector, void *(*resize)(void *, size_t))
{
    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;
    vector->resize = resize == NULL ? realloc : resize;
}

int vector_reserve(struct vector *vector, size_t capacity)
{
    if (capacity <= vector->capacity) {
        return 0;
    }
    if (capacity > SIZE_MAX / sizeof *vector->data) {
        return -1;
    }
    int *replacement = vector->resize(vector->data, capacity * sizeof *vector->data);
    if (replacement == NULL) {
        return -1;
    }
    vector->data = replacement;
    vector->capacity = capacity;
    return 0;
}

int vector_push(struct vector *vector, int value)
{
    const size_t maximum = SIZE_MAX / sizeof *vector->data;
    if (vector->length == maximum) {
        return -1;
    }
    if (vector->length == vector->capacity) {
        size_t next = vector->capacity == 0 ? 1 : vector->capacity;
        next = next <= maximum / 2 ? next * 2 : maximum;
        if (vector_reserve(vector, next) != 0) {
            return -1;
        }
    }
    vector->data[vector->length++] = value;
    return 0;
}

void vector_destroy(struct vector *vector)
{
    free(vector->data);
    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;
}
