---
summary: Understand variables, initialization, arithmetic, integer division, floating point, and printf formats.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 02 — Values, Variables, and Types

## Before starting

You can compile Lesson 01. A variable gives a name to an object: a region of storage holding a value. A type says which values and operations are supported. Begin with `int` for small whole numbers and `double` for ordinary fractional calculations.

## Work through the example

Open `labs/beginner/values.c`. It starts with `int apples = 7;` and `int people = 2;`. These declarations create and initialize two objects. Initialization supplies a first value; assignment later replaces a value.

`apples / people` is 3 because both operands are integers. Integer division discards the fractional part, truncating toward zero. `apples % people` is 1, the remainder. `double share = (double)apples / people;` first converts `apples` to `double`, so division produces 3.5. Conversion before division matters: assigning the result of `7 / 2` to a `double` gives 3.0, not 3.5.

`printf` combines literal text and formatted values. `%d` requests an `int`; `%.1f` requests one digit after the decimal point for a `double`; `\n` is the newline escape inside a string. The arguments after the format supply the values in order. Do not pass an `int` where `%f` expects a `double`.

From the copied `labs` directory:

```sh
make build/values
./build/values
```

```text
whole = 3, remainder = 1
share = 3.5
now = 8
```

`apples = apples + 1;` computes the right-hand value from the old `apples`, then stores it back. `=` means assignment, not mathematical equality. `apples += 1` and `++apples` are useful increment forms; keep increments separate from complex expressions while learning.

## What can go wrong

- `int total;` without initialization does not give a usable initial value for a local variable. Initialize it before reading it.
- `5 / 0` is invalid; validate a divisor first.
- Signed integers have finite limits. Overflow is undefined behavior, not a guaranteed wraparound.
- `double` uses finite precision. Decimal fractions may round; do not expect all decimal arithmetic to be exact.
- `char` stores a character-sized integer. `'A'` is a character constant; `"A"` is a string. They are different kinds of expressions.

You do not need to memorize every integer type yet. Later lessons explain sizes, signedness, and conversions. Avoid choosing types merely by guessing how many bytes they use on your current machine.

## Exercises

**02A.** Predict `7 / 2`, `7 % 2`, and `7 / 2.0` before printing them. Hint: inspect operand types.

**02B.** Compute the area of a rectangle with width 3.5 and height 2.0. Print one fractional digit. Explain why `int` would lose information.

## Ready to continue when

You distinguish initialization, assignment, calculation, output, and exit status. Solutions: [[06 Reference/programming-languages/c99/solutions|02A–02B]].

Previous: [[06 Reference/programming-languages/c99/lessons/01-first-program|01]]. Next: [[06 Reference/programming-languages/c99/lessons/03-decisions|03]].
