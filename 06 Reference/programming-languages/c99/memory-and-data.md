---
summary: Learn pointers, object lifetime, allocation, strings, ownership, and reusable C data structures.
status: active
tags: [reference, programming, c99, memory]
private: false
---

# Pointers, Memory, Strings, and Data Structures

## Start with objects and addresses

```c
int value = 7;
int *p = &value;
*p = 9; /* value is now 9 */
```

`&` obtains an address; unary `*` accesses the pointed-to object. A pointer must designate a live, suitably aligned object before dereferencing. A null pointer can represent absence but cannot be dereferenced. Draw the object and arrow before writing more complex pointer expressions.

An array contains elements; a pointer holds an address. Arrays usually convert to pointers in expressions, but `sizeof array` measures the whole array where it is an actual array. A function parameter written `int a[]` is adjusted to a pointer; pass its length separately. Pointer arithmetic and subtraction have array-object limits; a one-past pointer can be formed but not dereferenced.

## Lifetime and ownership

| Storage | Lifetime | Frequent bug |
|---|---|---|
| Automatic local | Until its block ends, subject to language rules | Returning a pointer to a local object |
| Static duration | Entire execution | Hidden mutable global state |
| Allocated | Until freed or replaced by successful `realloc` | Leak, double free, use after free |

For each API, write who owns memory, who may modify it, how long borrowed pointers stay valid, and which function releases it. A shallow struct copy duplicates pointer values, not allocations.

## Checked allocation pattern

```c
#include <stdint.h>
#include <stdlib.h>

/* Returns a new zeroed array, or NULL for zero, overflow, or failure. */
int *new_values(size_t count)
{
    int *values;
    if (count == 0 || count > SIZE_MAX / sizeof *values) {
        return NULL;
    }
    values = calloc(count, sizeof *values);
    return values;
}
```

The caller must check the result and eventually `free` it once. Do not cast `malloc` in C. For growth, check the multiplication first and assign `realloc` to a temporary pointer: failure leaves the original allocation intact. Avoid zero-size `realloc`; define zero-size behavior yourself. Successful growth can invalidate every pointer into the old allocation.

## Strings and bytes

A C string has a terminating zero byte. `char name[16]` holds at most 15 nonzero bytes as a string. Binary buffers need an explicit length and may contain zero bytes.

- `strlen` needs an already valid string; it cannot discover whether a buffer is terminated.
- With a nonzero output capacity, check `snprintf` for a negative return and for a return value at least as large as the capacity.
- `strncpy` can leave output unterminated and pads short input; it is not a general safe string copy.
- Use `memmove` when ranges overlap; overlapping `memcpy` is undefined.
- Cast to `unsigned char` before passing a possibly negative plain `char` to `<ctype.h>` functions.

## Data structure lab sequence

1. Fixed-capacity vector: `data`, `length`, `capacity`; reject overflow.
2. Dynamic vector: checked growth, failure leaves old state valid.
3. Ring buffer: push/pop, wraparound, explicit full/empty policy.
4. Linked list: ownership and removal, including head and last node.
5. Hash table: hashing, collision handling, resizing, and key ownership.
6. Arena allocator: alignment, capacity limits, bulk reset, pointer invalidation.

Keep the first ring buffer single-threaded. Adding an ISR or another thread changes its synchronization requirements. Avoid struct overlays on raw network or device bytes: padding, alignment, endianness, and aliasing can invalidate the approach. Decode fields explicitly.

## Completion gate

Implement vector growth with injected allocation failure. Verify that old contents survive failed growth and that cleanup is correct on every path. Explain out-of-bounds access, dangling pointers, alignment, and strict aliasing before attempting memory-mapped drivers.

## Sources

- [C99 draft N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf), sections 6.2.4, 6.5, 7.20.3, and 7.21.
- [[06 Reference/programming-languages/c99/files-and-parsing|Next: files and parsing]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
