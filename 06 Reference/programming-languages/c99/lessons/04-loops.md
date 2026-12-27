---
summary: Learn repetition, loop traces, termination, off-by-one errors, and useful loop invariants.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 04 — Loops and Tracing State

## Before starting

You can follow conditions. A loop repeats a body while a condition permits it. The hard part is often choosing correct boundaries, not writing punctuation.

## Trace the example by hand

Read `labs/beginner/loops.c`. The `for` loop has three parts: initialize `i = 1` once, test `i <= 4` before each iteration, and execute `++i` after each body. `total += i` adds the current `i` to `total`.

| Before body: i | Before: total | After addition: total |
|---|---|---|
| 1 | 0 | 1 |
| 2 | 1 | 3 |
| 3 | 3 | 6 |
| 4 | 6 | 10 |

After the fourth body, `i` becomes 5. The next test fails. Nothing is added for 5. Run `make build/loops` then `./build/loops` and compare the four printed lines with this table.

A useful invariant is a statement that stays true at a particular point: before each body, `total` contains the sum of the earlier values from 1 through `i - 1`. At loop exit this helps explain why the result is 10. Invariants become important for buffers and schedulers later.

## Other loop forms

```c
int remaining = 3;
while (remaining > 0) {
    printf("%d\n", remaining);
    --remaining;
}
```

This fragment belongs inside a program that includes `<stdio.h>`. It prints 3, 2, 1. A `while` loop may run zero times. A `do { ... } while (condition);` tests after its body and therefore runs at least once.

`break` exits the nearest enclosing loop. `continue` skips the rest of the current iteration. In a `for` loop, its increment still runs; in a `while` loop, a skipped manual increment can accidentally prevent progress.

## Boundaries and termination

For five positions numbered 0 through 4, write `i < 5`. `i <= 5` includes a sixth position. This distinction will protect array access in Lesson 06.

Every loop needs a reason to stop or an intentional design that runs forever. If a test program runs forever unexpectedly, press Ctrl-C, then inspect whether the condition can change. Do not write unsigned countdowns as `i >= 0`: unsigned values never become negative.

## Exercises

**04A.** Print 0 through 4, one value per line. Predict how many iterations `i <= 4` and `i < 4` produce when starting at zero.

**04B.** Sum the even numbers 2, 4, 6, 8, 10. Hint: either increment by two or test the remainder. Trace your accumulator and verify 30.

## Ready to continue when

You can show initialization, condition, body, increment, and exit separately. Solutions: [[06 Reference/programming-languages/c99/solutions|04A–04B]].

Previous: [[06 Reference/programming-languages/c99/lessons/03-decisions|03]]. Next: [[06 Reference/programming-languages/c99/lessons/05-functions|05]].
