---
summary: Use explicit behavioral tests, debugger experiments, sanitizer reports, and a bug diary to learn C safely.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 14 — Prove Small Claims and Investigate Failures

## Before starting

You can build a multi-file program. A test turns one expected behavior into a repeatable check. A debugger lets you inspect execution; a sanitizer adds runtime checks. None replaces reasoning about the contract.

## Run the existing checks

From your copied labs directory, inside the tools environment:

```sh
make test
make sanitize
make release
```

`make test` builds the examples and runs the Python check script. You do not need to learn Python before learning C; it drives programs and checks their outputs. Read `library/test_ring.c` when you reach the library project: its C checks report the failed condition and source line.

Sanitizer and release builds use separate directories. Changing flags alone does not always make Make rebuild an existing target, so do not mix build modes in one directory. If you deliberately change flags in the same mode, `make -B` forces rebuilding.

## Step through a correct program first

```sh
gdb ./build/pointers
```

At the GDB prompt:

```text
break swap
run
print *left
print *right
next
next
print *left
backtrace
continue
quit
```

You should observe the values from the pointer lesson. A breakpoint stops at a location; `next` executes the next source-level operation, stepping over calls; `step` can enter calls. `backtrace` shows active function calls. Optimization may affect exactly where GDB stops and which values remain visible.

## A controlled sanitizer experiment

In a separate experimental file, create an allocated array of three `int` elements, write `values[3] = 9`, and free it. Compile with `-fsanitize=address,undefined -g -O1` at both compile and link time. Run once and read the reported out-of-bounds write. Fix the index or capacity and rerun. Keep this intentional defect out of the normal lesson examples and tests.

The first bad access is usually more useful than the eventual crash. A pointer bug may corrupt data long before failure becomes visible. “It printed the right answer” is weak evidence when the program already had undefined behavior.

## Write a useful bug diary entry

Record the smallest failing input, expected/actual behavior, compiler command, first incorrect state, root cause, correction, and a regression check. Avoid entries that merely say “fixed pointers.”

Use explicit checks in tests that must survive `NDEBUG`. `assert` is useful for development assumptions but can be compiled out; required work must not live solely inside an assertion.

## Exercises

**14A.** Add one invalid-number case to the starter tests and explain which contract it checks.

**14B.** In GDB, explain the difference between printing `left` and printing `*left`. Hint: one is an address and the other is an object value.

## Ready to continue when

You can reproduce a failure, inspect it, and describe why the correction works. Solutions: [[06 Reference/programming-languages/c99/solutions|14A–14B]].

Previous: [[06 Reference/programming-languages/c99/lessons/13-modules-and-builds|13]]. Next: [[06 Reference/programming-languages/c99/lessons/15-library-project|15]]. Reference: [[06 Reference/programming-languages/c99/testing-and-debugging|debugging tools]].
