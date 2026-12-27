---
summary: Understand C string termination, buffer capacity, byte lengths, safe formatting, and character handling.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 08 — Strings Are Arrays With a Terminator

## Before starting

You understand arrays and pointers. C has no built-in growable string object. A C string is a sequence of characters ending at the first zero byte, written `'\0'` in source.

```c
char name[] = "Ada";
```

This creates four elements: `'A'`, `'d'`, `'a'`, `'\0'`. The terminator is not printed as part of ordinary text. `sizeof name` is 4; `strlen(name)` from `<string.h>` is 3. `strlen` searches for the terminator; calling it on unterminated storage can access beyond the object.

`char name[4] = "Ada";` has no space to append another character while retaining a terminator. A capacity of 4 holds a string of at most 3 nonzero bytes. A UTF-8 visible character can occupy multiple bytes; these operations count bytes, not human-perceived characters.

## Compare text, not addresses

`left == right` compares pointer values when those names are pointers. Use `strcmp(left, right) == 0` to ask whether two valid strings have equal content. A negative or positive result indicates ordering, but not a fixed magnitude.

You may change `name[0] = 'E';` in the writable array above. Do not modify storage belonging to a string literal through `char *p = "Ada";`; use `const char *p` for a borrowed literal.

## A complete formatting experiment

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char message[16];
    int written = snprintf(message, sizeof message, "id=%d", 7);
    if (written < 0 || (size_t)written >= sizeof message) {
        fputs("formatting failed or truncated\n", stderr);
        return 1;
    }
    printf("%s length=%zu\n", message, strlen(message));
    return 0;
}
```

Save as `strings.c` and compile with the familiar flags. Expected: `id=7 length=4`. `snprintf` returns the length it would have written, excluding the terminator. With a nonzero capacity it terminates the output, but truncation still requires handling. This example checks a negative result before converting it to unsigned `size_t`.

Always write `printf("%s", text)` for externally supplied text, never `printf(text)`. The latter treats percent sequences as format instructions.

## Byte buffers are different

`unsigned char bytes[] = { 65, 0, 66 };` is a three-byte buffer. A string view would stop at its middle zero. Carry explicit lengths for binary input, network packets, and firmware images. `memcpy` copies bytes between non-overlapping valid ranges; `memmove` supports overlap. Neither discovers your buffer's capacity.

## Exercises

**08A.** Explain the difference among `'0'`, `'\0'`, and `"0"`, including the storage needed for the string.

**08B.** Change `message` to three bytes and observe the error path. Hint: `id=7` needs five bytes including termination.

## Ready to continue when

You can identify capacity, text length, and terminator separately. Solutions: [[06 Reference/programming-languages/c99/solutions|08A–08B]].

Previous: [[06 Reference/programming-languages/c99/lessons/07-pointers|07]]. Next: [[06 Reference/programming-languages/c99/lessons/09-records|09]].
