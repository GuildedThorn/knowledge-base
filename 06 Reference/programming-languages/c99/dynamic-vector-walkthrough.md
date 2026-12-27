---
summary: Walk through a complete growable C99 vector with checked arithmetic and deterministic allocation-failure tests.
status: active
tags: [reference, programming, c99, memory, project]
private: false
---

# Worked Extension — A Dynamic Vector That Survives Failure

## When to read

Read after Lesson 19, when you understand structs, allocation, library tests, and function callbacks. This completes the growable-array sketch from Lesson 11 with runnable source in `labs/library/vector.h`, `vector.c`, and `test_vector.c`.

## Understand the state before the functions

The vector owns its allocation. Its invariant is `length <= capacity`, with live initialized integers only at indices below length. Capacity describes reserved storage, not initialized values. Empty state is a NULL data pointer, zero length, and zero capacity. A resize callback gives tests a deterministic way to refuse allocation.

The callback must obey nonzero-size `realloc` semantics and return storage compatible with `free`. This is a failure-injection hook, not a completely general custom allocator API. A full allocator abstraction would also carry a matching release function and possibly user context.

## Reserve is a transaction

`vector_reserve` first handles the no-work case: already enough capacity means success without allocation. It checks the requested element count against `SIZE_MAX / sizeof element`, calls resize into a temporary, and updates the owner only after success.

On failure the old data pointer, capacity, length, and contents remain valid. That guarantee lets callers recover without reconstructing a half-mutated object. On success all old pointers into the allocation must be treated as invalidated; reacquire them through the current vector.

## Append grows only when necessary

`vector_push` checks the maximum element count before adding to length. If full, it chooses a larger capacity without overflowing the doubling operation, reserves it, writes the new value, and then increments length. Repeated geometric growth reduces the number of allocation operations compared with growing by one element each time.

This implementation can still fail for ordinary memory exhaustion long before theoretical size limits. Both conditions return failure; neither should corrupt the vector.

## Read the failure test

`controlled_resize` normally delegates to `realloc`. When its test flag is set, the next call returns NULL without modifying the existing allocation. The tests verify:

- Initial allocation failure leaves an empty vector.
- A later failed reserve preserves the old allocation and its values.
- An impossible byte count is rejected before calling the allocator.
- Repeated append preserves order through several successful reallocations.
- Destruction leaves reusable empty state and repeated empty destruction is harmless.

The test stores an old pointer only across a deliberately failed reserve, where the contract says it remains valid. It does not read a stale pointer after successful growth.

```sh
make build/vector-test
./build/vector-test
make sanitize
```

Expected: `vector tests passed` for the focused test, and success for the full sanitizer suite.

## Modify it yourself

Add `vector_pop` with an explicit empty-result policy. Check that popping does not unnecessarily shrink or reallocate storage, that it preserves order, and that an unsuccessful pop leaves the output unchanged. Then add a separate shrinking operation if your application needs one; define whether failure affects the logical contents.

Do not shallow-copy an owning vector and later destroy both copies. Implement a deep-copy function or explicitly transfer ownership and reset the old owner.

## Related

- [[06 Reference/programming-languages/c99/lessons/11-allocation|Allocation lesson]]
- [[06 Reference/programming-languages/c99/lessons/19-embedded-monitor-project|Callback prerequisite]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
