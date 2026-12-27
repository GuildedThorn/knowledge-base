---
summary: Learn comparisons, if/else, Boolean logic, interval tests, and decision boundary exercises.
status: active
tags: [reference, programming, c99, lesson]
private: false
---
**
# Lesson 03 — Decisions and Boolean Logic

## Before starting

You understand variables and arithmetic. Programs choose work based on conditions. In C, a condition is false when it compares equal to zero and true otherwise. Comparisons such as `temperature < 20` produce 0 or 1.

## Follow one path

Read `labs/beginner/choices.c`. Its temperature is 18. `temperature < 0` is false, so the first body is skipped. `temperature < 20` is true, so it prints `cool`. Once a branch is taken, the remaining `else` branch is skipped.

```sh
make build/choices
./build/choices
```

	Expected output: `cool`. Change the temperature and rebuild for -1, 0, 19, and 20. Boundary values tell you more about your conditions than repeatedly testing 18.

An `else` belongs to its matching `if`. Use braces even for one statement so inserting another line does not silently change the control flow.

## Comparisons and combinations

| Expression        | Meaning                             |     |                             |
| ----------------- | ----------------------------------- | --- | --------------------------- |
| `a == b`          | Equal values                        |     |                             |
| `a != b`          | Different values                    |     |                             |
| `a < b`, `a <= b` | Less than; less than or equal       |     |                             |
| `a > b`, `a >= b` | Greater than; greater than or equal |     |                             |
| `a && b`          | Both conditions true                |     |                             |
| `a                |                                     | b`  | At least one condition true |
| `!a`              | Condition is false                  |     |                             |

Write an inclusive range as `value >= 0 && value <= 100`. `0 <= value <= 100` does not mean mathematical chained comparison: the first comparison produces 0 or 1, which is then compared to 100.

`&&` evaluates its right side only if the left side is true; `||` only if the left side is false. This short-circuit behavior lets `divisor != 0 && numerator / divisor > 2` avoid division by zero. Do not confuse logical `&&`/`||` with bitwise `&`/`|`, which are taught later.

`#include <stdbool.h>` makes `bool`, `true`, and `false` available in C99. Use `bool valid = value >= 0;` when naming a yes/no fact helps readability. This header is required before using those names in C99.

## Common mistakes

`if (value = 5)` assigns 5 and then tests its nonzero value. You usually intended `==`. `if (condition);` ends the controlled statement immediately; the next block then executes independently. Read warnings rather than switching them off.

## Exercises

**03A.** Print `inside` for values from 10 through 20 inclusive and `outside` otherwise. Test 9, 10, 20, and 21. Hint: combine two comparisons.

**03B.** Classify an integer as negative, zero, or positive using exactly one `if`/`else if`/`else` chain.

## Ready to continue when

You can trace the executed branch without running the program and choose meaningful boundary tests. Solutions: [[06 Reference/programming-languages/c99/solutions|03A–03B]].

Previous: [[06 Reference/programming-languages/c99/lessons/02-values-and-types|02]]. Next: [[06 Reference/programming-languages/c99/lessons/04-loops|04]].
