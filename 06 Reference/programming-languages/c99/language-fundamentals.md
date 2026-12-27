---
summary: Learn C99 types, expressions, control flow, functions, structs, and preprocessing through small exercises.
status: active
tags: [reference, programming, c99]
private: false
---

# C99 Language Fundamentals

## Values, types, and expressions

An object is storage holding a value of a type. A variable names an object. An expression computes a value and may have side effects. Initialization gives an object its initial value; assignment changes a modifiable object afterward.

```c
#include <stdio.h>

static double mean(int sum, unsigned count)
{
    return (double)sum / (double)count; /* caller guarantees count > 0 */
}

int main(void)
{
    int values[] = { 3, 5, 7 };
    int sum = 0;
    for (unsigned i = 0; i < 3; ++i) {
        sum += values[i];
    }
    printf("mean = %.2f\n", mean(sum, 3));
    return 0;
}
```

Compile as in the setup lesson. Output: `mean = 5.00`. Remove the casts and explain integer division. The small fixed values keep the sum in range; a general implementation must handle overflow.

| Topic | Learn | Exercise |
|---|---|---|
| Integers | `char`, `short`, `int`, `long`, `long long`, signedness, `<limits.h>` | Print integer limits; do not assume `int` is 32 bits |
| Floating point | `float`, `double`, rounding and comparisons | Show why adding decimal fractions can round |
| Boolean | `<stdbool.h>`, comparisons, `&&`, `||`, `!` | Validate a numeric interval |
| Branching | `if`, `else`, `switch`, fallthrough, `break` | Menu-based converter |
| Loops | `for`, `while`, `do`, `continue` | Sum bounded input and stop at EOF |
| Functions | Prototypes, parameters, return values, pass by value | Write min/max functions with tests |
| Aggregates | `struct`, `enum`, `typedef`, designated initializers | Model a sensor sample and status |
| Scope/linkage | Block scope, file scope, `static`, `extern` | Hide a helper in one translation unit |

Use `size_t` for object sizes and array lengths; print it with `%zu`. Use `%d` for `int`, `%u` for `unsigned`, `%ld` for `long`. Use `<inttypes.h>` format macros for exact-width integers. Mismatched variadic formats can cause undefined behavior.

## C99 features to recognize

Mixed declarations and statements, loop-variable declarations, `//` comments, designated initializers, compound literals, `<stdint.h>`, `<stdbool.h>`, and `snprintf` are useful C99 facilities. Exact-width types such as `uint32_t` exist only when the implementation supports that exact width.

Variable-length arrays exist in C99, but postpone them: their size must be valid and large runtime sizes can exhaust stack space. Use explicit bounded arrays or checked heap allocation in beginner projects.

Prefer ordinary functions over macros with side effects. `#define SQUARE(x) ((x) * (x))` still evaluates `x` twice; `SQUARE(i++)` is unsafe. `static inline` helpers in headers avoid many macro problems; external `inline` linkage has additional C99 rules to study later.

## Errors to learn early

- `=` assigns; `==` compares. Braces make control flow clear.
- Integer division truncates toward zero. Signed overflow is undefined; unsigned arithmetic wraps modulo its range.
- Mixed signed/unsigned comparisons may convert a negative value to a large unsigned value.
- Do not read uninitialized automatic objects or modify string literals.
- Avoid multiple modifications of one object in an expression, such as `i = i++`.
- `const` restricts modification through an access path; it is not a general compile-time constant mechanism in C.

## Completion gate

Write a calculator with separate functions and explicit division-by-zero handling. Explain each parameter's type and valid range. Compile without diagnostics using the course warning flags; add `-Wconversion -Wshadow` as you become comfortable interpreting them.

## Sources

- [C99 draft N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf), sections 6.2–6.10.
- [[06 Reference/programming-languages/c99/memory-and-data|Next: memory and data]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
