---
summary: Consolidate remaining C99 language features, conversions, recursion, preprocessing, variadic APIs, and portability after the main lessons.
status: active
tags: [reference, programming, c99, language]
private: false
---

# C99 — A Deeper Language Pass

## When to read

Read after the main course has made pointers, ownership, headers, and callbacks familiar. This is a second pass through language details, not a prerequisite checklist to memorize before Hello C99. Each experiment is deliberately small; use the familiar compile flags and sanitizers where appropriate.

## Integer conversions deserve their own experiments

C converts operands before many operations. Small integer types often promote to `int`; mixed signed/unsigned expressions follow additional rules. Consequently `-1 < 1u` can be false because the negative operand is converted to unsigned. Print the comparison result, then explain the converted types rather than assuming mathematics over unbounded integers.

Use `size_t` for sizes while remembering it is unsigned. Avoid subtracting first and asking whether the result is negative; check ordering before subtraction. For a proposed byte count, test `count > SIZE_MAX / element_size` before multiplication, with a positive element size.

Conversions can discard information. A cast expresses a conversion; it is not a proof that the source is in range. Check before narrowing. Floating-to-integer conversions have representability requirements too; do not cast an arbitrary large `double` and assume a useful result.

**Experiment:** print `sizeof(char)`, `sizeof(int)`, `sizeof(long)`, `sizeof(void *)`, and `CHAR_BIT` with correct formats. Compare a desktop build and the kernel's target layout using compiler information/disassembly rather than running desktop code on the guest accidentally.

## const follows the object it qualifies

| Declaration | Meaning |
|---|---|
| `const int *p` | Pointer can change; cannot modify the integer through `p` |
| `int *const p` | Pointer object cannot be reassigned; integer can be modified |
| `const int *const p` | Neither permitted through this declaration |

Adding `const` does not extend lifetime or make an allocation immutable to every alias. A pointer-to-pointer conversion has additional qualification rules; `char **` does not safely become `const char **` by simple analogy with `char *` becoming `const char *`. Read the compiler diagnostic and model which pointer object could be modified.

**Experiment:** create each declaration with an initializer, try pointer reassignment and pointed-to assignment separately, and record which operations are rejected.

## switch, enums, and state machines

`switch` selects a matching integral case label. Execution continues through later statements until `break`, `return`, or another transfer, so accidental fallthrough changes behavior. Use it to model states such as idle, receiving, rejected, and complete. Define legal transitions and error/reset transitions explicitly.

**Experiment:** replace a small `if` chain over an enum with `switch`, including a default invalid-state path. Remove one `break` in an experimental copy and explain the resulting extra work. Do not use undocumented compiler fallthrough attributes as if they were standard C99.

## Unions represent alternatives, not automatic type tags

A union overlays member storage. A tagged record commonly has an enum indicating which member is meaningful. The programmer must keep the tag and payload consistent; C does not enforce it at runtime.

```c
enum value_kind { VALUE_INTEGER, VALUE_REAL };
struct value {
    enum value_kind kind;
    union {
        long integer;
        double real;
    } payload;
};
```

This is a type-definition fragment. Initialize the chosen member and matching tag, then branch on the tag when reading. Do not use a union overlay as an unexplained portable decoder for network or peripheral bytes. Representation and aliasing rules need deliberate study.

**Experiment:** create one value of each kind and write a print function. Avoid accessing a payload member merely because its bytes overlap another member.

## Recursion needs progress and a resource bound

A function can call itself. Every path must either stop or move toward a stopping condition, and each active call consumes implementation resources such as stack space. Deep input can exhaust the stack even if the abstract algorithm is correct.

**Experiment:** write a recursive factorial for an explicitly restricted input range 0 through 10 using a sufficiently wide unsigned result, then write an iterative version. Trace the active calls for 3. Explain both the base case and why you restrict input. Never present factorial over arbitrary integers as a safe example without range checks.

For embedded code, bounded explicit work stacks or iterative traversal can make maximum memory use easier to reason about.

## Function pointers and generic callbacks

The monitor's callback is one example. `qsort` from `<stdlib.h>` takes a comparator receiving `const void *` arguments pointing to elements. Convert them to the correct object-pointer type, read the elements, and return negative/zero/positive for ordering.

For integer comparison prefer `(left > right) - (left < right)` to `left - right`, because subtraction can overflow. The comparator must satisfy a consistent ordering and must not depend on mutable state that changes unpredictably during sorting.

**Experiment:** sort an integer array containing both negative and large positive values; verify sorted order and that all original values remain present.

## Preprocessing is source transformation

Headers and macros are processed before normal translation. Conditional compilation can select a platform adapter while leaving portable logic unchanged. Keep platform selection at clear boundaries rather than scattering many `#ifdef` branches through one parser.

Object-like macros substitute tokens. Function-like macros can evaluate arguments repeatedly, and parentheses do not prevent repeated side effects. Prefer typed functions or `static inline` helpers for computation. C99 external `inline` has linkage rules beyond the simple private-header helper pattern.

**Experiment:** preprocess a tiny file with `cc -std=c99 -E` and find your macro's expansion. Compare a macro that duplicates its argument with a function that evaluates its argument once. Do not run an example with unsequenced modifications as if it had one defined expected output.

## Variadic functions trade away some type checking

`printf` receives a format followed by a variable argument list. The format and promoted argument types must agree. A string cannot be made safe as a format merely because it is stored in `const char *`.

Learn `<stdarg.h>` and default argument promotions before designing your own variadic API. Prefer a typed struct/array interface where practical. In a custom kernel formatter, explicitly document its supported subset rather than pretending to implement all of `printf`.

## Standard library study map

| Headers | Good next experiment |
|---|---|
| `<limits.h>`, `<stdint.h>`, `<inttypes.h>` | Inspect ranges and print fixed-width values with the matching macros |
| `<string.h>` | Compare strings, copy non-overlapping bytes, move overlapping bytes |
| `<ctype.h>` | Classify bytes after correct unsigned-char conversion |
| `<stdlib.h>` | Validated conversion, allocation, sorting, searching |
| `<math.h>`, `<float.h>` | Rounding, finite precision, representable limits; link with `-lm` where required |
| `<time.h>` | Separate elapsed CPU time from calendar time and OS monotonic clocks |
| `<locale.h>` | Observe which parsing/formatting behaviors are locale-sensitive |
| `<stdarg.h>` | A deliberately small typed/formatting experiment |
| `<assert.h>`, `<errno.h>` | Assumptions versus runtime errors and API-specific errno contracts |
| `<complex.h>`, `<fenv.h>`, `<wchar.h>` | Later numerical and text topics; do not assume these exist in your minimal firmware runtime |

C99's standard signal model is not a general-purpose embedded interrupt API. `setjmp`/`longjmp` also have subtle lifetime and state rules; they are not drop-in replacements for the target-specific task switch.

## Undefined, unspecified, and implementation-defined behavior

Undefined behavior gives no required outcome after a rule violation. Unspecified behavior allows one of several permitted outcomes without requiring documentation of a choice. Implementation-defined behavior requires the implementation to document its choice. These categories are not interchangeable.

Do not infer a portable rule from one compiler run. Read a precise reference when studying aliasing, object representation, order of evaluation, or conversion edge cases. Keep portable protocol/data code explicit about widths and byte order.

## Sources and related notes

- [WG14 N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf) — reference for detailed C99 rules and library contracts.
- [[06 Reference/programming-languages/c99/language-fundamentals|Fundamentals reference]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
