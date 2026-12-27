---
summary: Build and understand a complete fixed-capacity ring library, its invariants, static/shared consumers, and tests.
status: active
tags: [reference, programming, c99, lesson, libraries]
private: false
---

# Lesson 15 — Worked Project: A Reusable Byte Ring

## Before starting

Complete Lessons 00–14. Open `labs/library/`. This is a complete implementation with a public header, source, demo consumer, and behavioral tests. Read the contract before the code.

## Why a ring exists

A queue preserves arrival order: first in, first out. A ring reuses fixed storage by wrapping an index to the beginning. It suits bounded embedded queues and avoids shifting all bytes on every removal.

Our representation has `data`, `capacity`, `head`, and `length`. `head` indexes the next byte to remove. The invariants after successful initialization are:

- Capacity is positive, and storage remains live for the ring's use.
- `head < capacity` and `length <= capacity`.
- Logical bytes appear at successive wrapped positions starting at `head`.
- The ring neither allocates nor owns the caller's storage.

The public struct permits caller-owned storage without a heap. The tradeoff is exposed representation; users promise not to modify fields directly. An opaque allocated API, described in [[06 Reference/programming-languages/c99/builds-and-libraries|library design]], is a different useful design.

## Follow a wraparound

With capacity 3, push A, B, C. Head is 0 and length is 3, so another push must fail. Pop A: head becomes 1 and length 2. Push D: its tail wraps to position 0. Subsequent pops return B, C, D, not physical array order A, B, C.

Read `ring_push`. The intuitive tail formula is `(head + length) % capacity`; the implementation uses subtraction to avoid a potentially overflowing sum. With `remaining = capacity - head`, a length reaching that remaining span wraps; otherwise `head + length` stays below capacity. Read `ring_pop`: it changes state only after confirming a byte exists and output is non-NULL.

The source uses `condition ? first : second`, C's conditional operator: evaluate the condition, then evaluate only the selected expression. Here it selects the wrapped or unwrapped tail calculation. It expresses the same choice as a small `if`/`else` assigning `tail`. Rewrite it that way once if the compact form is harder to trace.

## Build static and shared consumers

From `labs/`:

```sh
make build/ring-demo build/ring-shared build/ring-test
./build/ring-demo
./build/ring-shared
./build/ring-test
```

The two consumers print `AB`; the test prints `ring tests passed`. The static consumer incorporates needed archive code at link time. The shared consumer loads `libring.so` at runtime; its `$ORIGIN` search path keeps this local demonstration beside its library.

The lab shared object deliberately omits production SONAME/version management. Study the versioned shared-library commands in the library reference after this build works. This teaches the distinction without making library installation a prerequisite.

## Read tests by behavior

`test_ring.c` checks empty pop, full rejection, wraparound order, capacity one, repeated reuse, and invalid initialization preserving old state. Do not replace these with tests that merely inspect private fields at every step; observable queue behavior is the important contract.

`CHECK(expression)` is a local preprocessor macro that runs a condition and returns failure from the test if it is false. `#condition` in its definition converts the written condition to diagnostic text; `__LINE__` supplies a source line number. The surrounding `do { ... } while (0)` makes the macro behave like one statement. Unlike `assert`, this check remains active when `NDEBUG` is defined. You can first read each call as “require this behavior”; macro-writing itself is covered in the deeper language pass.

There is no concurrency guarantee. Two threads or an interrupt and a task can race on these fields. A lock or carefully specified single-producer/single-consumer design is additional work; adding `volatile` does not solve it.

## Exercises

**15A.** Predict the head and length after push A, push B, pop, push C, pop, pop for capacity 2. Trace physical and logical order separately.

**15B.** Add `ring_count(const struct ring *)`. Explain why a read-only query alone does not make concurrent access safe.

## Ready to continue when

You can rebuild a separate consumer and explain storage ownership, full/empty behavior, and wraparound. Solutions: [[06 Reference/programming-languages/c99/solutions|15A–15B]].

Previous: [[06 Reference/programming-languages/c99/lessons/14-tests-and-debugging|14]]. Next: [[06 Reference/programming-languages/c99/lessons/16-linux-shell-project|16]].
