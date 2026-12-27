---
summary: Understand allocated lifetime, malloc/free, ownership, checked sizes, realloc, and a dynamic-vector project.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 11 — Memory You Allocate and Own

## Before starting

You understand pointers, lengths, and object lifetime. Fixed local arrays are useful when capacity is known and bounded. Dynamic allocation obtains storage whose lifetime you control explicitly.

`malloc` from `<stdlib.h>` returns a pointer to allocated storage or `NULL` on failure. That storage is uninitialized. `free` releases an allocation once you are done. Losing the last owning pointer without freeing leaks storage; using it after `free` is invalid.

## Trace the allocation example

Read `labs/beginner/allocation.c`. It checks whether `count * sizeof *values` would exceed `SIZE_MAX` before multiplying. Overflow in a byte-size calculation could otherwise allocate less storage than expected.

`sizeof *values` obtains the element size without dereferencing `values` at runtime here. The result tracks the pointed-to type if you later change it. C automatically converts a `void *` allocation result to an object pointer; a cast is unnecessary.

After a successful allocation, the loop initializes every element before reading it. The final `free(values)` releases the allocation. Do not free an interior pointer or a local array. `free(NULL)` is permitted; freeing the same non-NULL allocation twice is not.

Run `make build/allocation` and `./build/allocation`. Expected: `first=0 last=30`.

## Growing storage without losing it

```c
int *replacement = realloc(values, new_count * sizeof *values);
if (replacement == NULL) {
    /* values still owns the old allocation; handle failure. */
} else {
    values = replacement;
}
```

This is a pattern fragment, not a complete program: first require `new_count > 0` and check the multiplication as above. Successful `realloc` may move the object. Old pointers into the previous allocation are then invalid even if they look usable. Assigning directly to the sole owning `values` would lose the old allocation on failure.

## Build a vector in small steps

A vector has a pointer, length, and capacity. Begin with `data = NULL`, `length = 0`, and `capacity = 0`. To append, reserve more space if length equals capacity, then write to `data[length]` and increment length. Do not change length/capacity until growth succeeds. Destroy by freeing the allocation and resetting the fields.

Before doubling capacity, check its own arithmetic as well as the byte multiplication. A growth policy must handle reaching its maximum instead of wrapping. Write failure tests using an injectable allocation callback rather than hoping the machine runs out of memory.

## Exercises

**11A.** Explain the bug in `values = realloc(values, bytes); if (values == NULL) return 1;` when `values` owned an existing allocation.

**11B.** Write a destructor for `struct vector { int *data; size_t length; size_t capacity; };` that leaves the object reusable in its empty state. State its ownership precondition.

## Ready to continue when

You can identify who frees each allocation and what remains valid after failure. Solutions: [[06 Reference/programming-languages/c99/solutions|11A–11B]].

Previous: [[06 Reference/programming-languages/c99/lessons/10-input-and-errors|10]]. Next: [[06 Reference/programming-languages/c99/lessons/12-files|12]].
