---
summary: Understand addresses, dereferencing, pointer parameters, array traversal, const, and lifetime.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 07 — Pointers Without Guessing

## Before starting

You know variables, functions, and arrays. An address identifies a location in memory. A pointer value can designate an object at such a location. It is not the object itself.

```c
int value = 7;
int *pointer = &value;
*pointer = 9;
```

In the declaration, `int *pointer` declares a pointer to `int`. In an expression, `&value` obtains the address of `value`, and `*pointer` accesses the object designated by the pointer. After the assignment the original `value` holds 9.

```text
pointer [ address ] ──────► value [ 9 ]
```

The symbol's role depends on context. `*` in `a * b` multiplies; in `*pointer` it dereferences; in a declaration it helps form a pointer type. Read the whole expression rather than memorizing one meaning per symbol.

## Change a caller's objects

Read and run `labs/beginner/pointers.c`. The caller passes `&a` and `&b`; `swap` receives copies of those pointer values. Its assignments through `*left` and `*right` affect the original integers. The temporary variable preserves the first value before it is overwritten.

Expected output: `a=8 b=3`. Passing `a` rather than `&a` would give an integer where a pointer is expected; do not silence that diagnostic with a cast.

## Arrays and pointer parameters

In most expressions an array converts to a pointer to its first element. A function can accept `const int *values` plus `size_t count` and use `values[i]`. The `const` means it will not modify elements through that pointer. It does not make the pointer carry a length.

`values + 1` advances by one element of its pointed-to type, not necessarily one byte. You may form a one-past pointer for iteration but must not dereference it. Do arithmetic only within the relevant array bounds; unrelated objects are not one big C array.

## Lifetime and null pointers

A local object's lifetime normally ends when its block exits. Returning `&local` gives a pointer whose referent no longer exists after the function returns. No amount of casting repairs that.

`NULL` from a standard header is a null pointer constant used to represent absence. Check a nullable pointer before dereferencing it. A non-NULL pointer can still be invalid, dangling, misaligned, or out of bounds; null checking alone is not validation.

Declare pointers separately: `int *a, b;` declares `a` as a pointer and `b` as an integer. Prefer one declaration per line while learning.

## Exercises

**07A.** Implement `static void increment(int *value)` and use it on a caller variable. Contract: the pointer must designate a live `int`.

**07B.** Implement `static int sum(const int *values, size_t count)` for a small array whose sum fits `int`. Return zero for count zero. Explain why you cannot infer count with `sizeof values` inside the function.

## Ready to continue when

You can draw the pointer and referent, explain pass by value, and name the lifetime of each object. Solutions: [[06 Reference/programming-languages/c99/solutions|07A–07B]].

Previous: [[06 Reference/programming-languages/c99/lessons/06-arrays|06]]. Next: [[06 Reference/programming-languages/c99/lessons/08-strings|08]].
