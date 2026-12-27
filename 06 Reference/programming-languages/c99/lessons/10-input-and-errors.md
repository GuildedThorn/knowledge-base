---
summary: Read a bounded text line, validate a numeric conversion, and separate input errors from valid values.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 10 — Input Is Data You Must Validate

## Before starting

You understand strings, pointers, conditions, and integer types. External input may be missing, too long, malformed, or outside your numeric range. Reading and validating are separate tasks.

## Follow the supplied program

Open `labs/beginner/input.c`. Its 64-byte array can hold at most 63 input bytes plus a terminator. `fgets` reads from `stdin`, the standard input stream. It returns the array pointer on success or `NULL` when no line can be obtained. A newline, if read, remains in the array.

The example finds that newline with `strchr`. This returns a pointer to the matching character or `NULL`. Assigning `*newline = '\0'` shortens the string to exclude the newline. This lesson deliberately requires newline-terminated input; it rejects a final line without newline and overlong input rather than guessing. Later projects implement their own full-line policy.

`strtol` converts text to `long`. Its `end` output pointer is updated to designate the first unconverted character; this is why the call passes `&end`, a pointer to the pointer object. `end == line` means no digits were consumed. `*end != '\0'` means characters remain.

Before conversion, set `errno = 0`. The documented `ERANGE` result indicates a value outside `long`'s conversion range. Finally compare against `INT_MIN` and `INT_MAX` before narrowing to `int`. Only after all checks does the example cast and print the value.

```sh
make build/input
printf '42\n' | ./build/input
printf '42x\n' | ./build/input
```

The first prints `you entered 42`; the second reports `invalid integer` on standard error and exits with status 1. The shell's `|` connects the left program's output to the right program's input. You will implement a pipeline much later.

`strtol` allows leading whitespace and an optional sign. This lesson accepts that behavior and rejects trailing characters. The earlier `starter/` parser uses a stricter grammar with no whitespace. Either policy can be correct when documented; do not silently change policy halfway through a program.

This first reader is for ordinary terminal text, not arbitrary binary data: embedded zero bytes require explicit byte-oriented framing. The monitor project handles that case.

## Error results need a separate channel

A parser should not use a plausible valid integer such as zero to mean failure. The starter parser returns a status and writes through an output pointer only on success. That makes valid zero distinct from an error and lets the caller choose reporting policy.

## Exercises

**10A.** Predict the result for blank input, `+12`, `12x`, ` 12`, and a huge run of nines. Run each case and explain which check decides it.

**10B.** After successful integer conversion, require a value from 0 through 100. Hint: distinguish representable integers from allowed application values.

## Ready to continue when

You can explain `line`, `end`, and `&end` without guessing, and identify where each error is detected. Solutions: [[06 Reference/programming-languages/c99/solutions|10A–10B]].

Previous: [[06 Reference/programming-languages/c99/lessons/09-records|09]]. Next: [[06 Reference/programming-languages/c99/lessons/11-allocation|11]].
