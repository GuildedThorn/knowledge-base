---
summary: Learn function definitions, calls, parameters, return values, local scope, and pass-by-value behavior.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 05 — Functions and Small Contracts

## Before starting

You can write calculations and loops inside `main`. A function gives a calculation or action a name so you can reuse and test it independently.

## Understand the converter

In `labs/beginner/functions.c`:

```c
static double to_fahrenheit(double celsius)
{
    return celsius * 9.0 / 5.0 + 32.0;
}
```

The name is `to_fahrenheit`. Its input parameter is a `double` named `celsius`. Its result is a `double`. `static` on this file-level function limits its name to this source file; it is not needed by another file. You will learn linking later.

Calling `to_fahrenheit(100.0)` creates a local parameter with value 100.0, evaluates the expression, and supplies 212.0 as the result of the call. A `return` immediately ends this invocation. The next call gets its own parameter value.

Run `make build/functions` and `./build/functions`:

```text
0 C = 32.0 F
100 C = 212.0 F
```

## Inputs are copied

If a function assigns to its `int x` parameter, it changes that local parameter, not the caller's variable. C passes arguments by value. A later lesson uses copied pointer values to access a caller's object; that still follows pass by value.

The scope of a local name is the part of the program where it can be used. A variable declared inside a block is not available after that block. Giving every function a small job reduces how much state you must keep in your head.

## Declarations and definitions

A function must be declared before it is called. Defining helpers before `main` is the simplest way. Alternatively, write a prototype above the call:

```c
static int maximum(int left, int right);
```

Then supply the body later. Parameter names in a prototype are helpful documentation; the types form the calling contract. Use `(void)` for no parameters in C99; an empty `()` in a declaration has different historical semantics.

A contract states what inputs are accepted and what result or failure is promised. For example, a mean function must define what happens when count is zero. Do not hide an invalid input behind a plausible-looking result unless that behavior is explicitly the contract.

## Exercises

**05A.** Implement `static int maximum(int left, int right)` and print results for `(2, 7)`, `(7, 2)`, and `(4, 4)`.

**05B.** Implement Fahrenheit-to-Celsius conversion and check 32 F → 0 C and 212 F → 100 C. Hint: undo the addition before the scaling.

## Ready to continue when

You can identify a function's parameter types, result type, local variables, and valid inputs. Solutions: [[06 Reference/programming-languages/c99/solutions|05A–05B]].

Previous: [[06 Reference/programming-languages/c99/lessons/04-loops|04]]. Next: [[06 Reference/programming-languages/c99/lessons/06-arrays|06]].
