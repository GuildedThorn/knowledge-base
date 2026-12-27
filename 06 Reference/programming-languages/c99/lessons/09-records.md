---
summary: Group related data using structs and enums, then understand member access, copies, and ownership.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 09 — Structs, Enums, and State

## Before starting

You understand functions, pointers, and strings. A `struct` groups named members that can have different types. An `enum` gives names to related integer values. Together they let you model a small part of the problem directly.

Read `labs/beginner/records.c`. The type definition does not create a sensor reading; `struct sample reading = ...;` creates one object of that type. The semicolon after a struct definition is required.

C99 designated initializers such as `.temperature = 21.5` name the member being initialized. They make the meaning clearer than a long positional list. The dot operator accesses a member of an object: `reading.id`. If `pointer` points to a struct, `pointer->id` means `(*pointer).id`.

Run `make build/records` and `./build/records`:

```text
sensor=2 temperature=21.5 ok=1
```

The last expression compares the state against `SENSOR_OK`, so the printed integer is 1.

## State belongs with its invariants

Suppose a buffer has storage, capacity, and used length. Placing these in a struct lets a function accept one coherent object. Its invariant might be `length <= capacity`. A function is responsible for preserving that invariant on success and on failure.

Do not use a magic integer such as `state = 7` without explaining it. An enum improves names but does not validate all integers at runtime. Parse and check external values before treating them as an allowed state.

`typedef` creates an alias for a type, not a new runtime object. `typedef struct sample Sample;` lets you write `Sample reading;`; it is optional. Follow one style consistently rather than adding aliases to hide pointer ownership.

## Copies and layout

Struct assignment copies member values. If a member is a pointer, the pointed-to allocation is not copied. Two structs can then refer to the same storage; freeing both as if they owned independent allocations causes a double free.

Implementations can insert padding between members and at the end for alignment. Do not assume `sizeof(struct sample)` equals the sum of member sizes. Do not write the raw struct bytes as a portable file or network format. Explicit field encoding comes later.

## Exercises

**09A.** Create `struct point` with `int x` and `int y`. Write a function taking `struct point *` that translates it by `dx` and `dy`, assuming the results fit in `int`.

**09B.** Explain what is copied by `struct item { char *name; };` followed by `struct item b = a;`. Draw both pointers.

## Ready to continue when

You can distinguish type definitions from objects and explain `.`, `->`, and shallow copying. Solutions: [[06 Reference/programming-languages/c99/solutions|09A–09B]].

Previous: [[06 Reference/programming-languages/c99/lessons/08-strings|08]]. Next: [[06 Reference/programming-languages/c99/lessons/10-input-and-errors|10]].
