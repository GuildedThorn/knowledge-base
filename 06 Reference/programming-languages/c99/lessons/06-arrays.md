---
summary: Learn contiguous arrays, zero-based indexing, lengths, sizeof, and fixed-input statistics.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 06 — Arrays and Lengths

## Before starting

You understand loops and functions. An array groups a fixed number of objects of the same type in contiguous storage. `int readings[3]` contains three `int` elements. Its valid indices are 0, 1, and 2.

## Picture the data

```text
index       0       1       2
value      10      20      30
           [ int ][ int ][ int ]
```

`readings[1]` accesses the second element, not the first. `readings[3]` is outside this array even if the program appears to run. C does not insert automatic bounds checking for normal array access.

Read `labs/beginner/arrays.c`. `int readings[] = { 10, 20, 30 };` asks the compiler to infer three elements from the initializer. `sizeof readings` measures all bytes of the array; `sizeof readings[0]` measures one element. Dividing gives the number of elements.

`size_t` is an unsigned integer type used for sizes. The example includes `<stddef.h>` to declare it and prints it with `%zu`. Do not use `%d` merely because a size happens to be small.

Run `make build/arrays` and `./build/arrays`. Expected: `count=3 mean=20.0`. The loop maintains `sum` over already-visited elements. Conversion to `double` before division preserves the fractional mean.

## Initialization and boundaries

`int a[4] = { 1, 2 };` initializes the remaining two elements to zero. `int a[4];` as an ordinary local declaration leaves elements uninitialized. `int a[0];` is not a standard C99 zero-element array; represent an empty collection with a length of zero and suitable storage policy.

Array capacity is the number of elements storage can hold. Logical length is how many are currently meaningful. A buffer may have capacity 100 and length 3. Keep those concepts separate before accepting external input.

Arrays cannot be assigned with `a = b` after declaration. Copy elements in a loop for now. Library byte-copy functions come later.

The `sizeof array / sizeof array[0]` trick works where the object is actually an array. An array parameter to a function is adjusted to a pointer; Lesson 07 explains why you must pass the length separately there.

## Exercises

**06A.** Find the maximum of `{ -5, -2, -9 }`. Initialize the candidate from the first element, not zero. Explain why this algorithm requires at least one element.

**06B.** Change the array to `{ 2, 4, 8, 10 }`. Predict length and mean, then rebuild without hard-coding a new loop bound.

## Ready to continue when

You can draw the elements, identify valid indices, and explain capacity versus length. Solutions: [[06 Reference/programming-languages/c99/solutions|06A–06B]].

Previous: [[06 Reference/programming-languages/c99/lessons/05-functions|05]]. Next: [[06 Reference/programming-languages/c99/lessons/07-pointers|07]].
