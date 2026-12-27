---
summary: Move from one C file to public headers, separate objects, Make rules, and reusable libraries.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 13 — Several Files, One Program

## Before starting

Complete the beginner lessons through files. You know declarations, definitions, and function contracts. Now separate a public interface from the code that implements it.

## Start with the small parser project

Copy the existing `starter/` directory next to your labs copy. Read in this order: `include/number.h`, `src/number.c`, `src/main.c`, `Makefile`, `tests/test_number.c`.

The header declares `number_parse`. A consumer knows its name, parameter types, result, and contract without seeing the body. The implementation includes this header first, which lets the compiler detect a mismatch between its declaration and definition. The application includes the same header and calls the function.

Header guards use `#ifndef`, `#define`, and `#endif` to prevent repeated processing of a header's contents within a translation unit. They do not create an implementation or automatically link anything.

## Build it by hand once

From the starter directory:

```sh
mkdir -p manual-build
cc -std=c99 -Wall -Wextra -Wpedantic -Iinclude -c src/number.c -o manual-build/number.o
cc -std=c99 -Wall -Wextra -Wpedantic -Iinclude -c src/main.c -o manual-build/main.o
cc manual-build/main.o manual-build/number.o -o manual-build/number
./manual-build/number 42
```

`-Iinclude` adds a header-search directory. `-c` stops at an object file; it does not produce a runnable program. The final command links the two objects and the normal platform runtime. If you omit `number.o`, a declaration still allows `main.c` to compile, but the linker cannot find the definition of `number_parse`.

## Read a Make rule

```make
build/number.o: src/number.c include/number.h
	cc -std=c99 -Iinclude -c src/number.c -o build/number.o
```

The target is the file before `:`. Prerequisites follow it. The recipe is the tab-indented command. When a prerequisite is newer than the target, Make rebuilds it. The directory must exist before this simplified rule runs.

The supplied Makefiles use variables and automatic variables: `$@` is the target, `$<` the first prerequisite, and `$^` all prerequisites. `| build` makes the directory an order-only prerequisite: it must exist, but changing its timestamp should not rebuild every object. `-MMD -MP` in the starter generates header dependencies so header edits trigger recompilation.

## Keep file boundaries meaningful

Declare public functions in headers; define them in one source file. Mark private helpers `static`. Avoid including a `.c` file from another `.c` file. Avoid defining externally linked mutable objects in a header; repeated inclusion across source files can cause multiple definitions.

## Exercises

**13A.** Build the starter with the implementation object omitted from the final link. Explain why this fails at a different stage from a missing semicolon.

**13B.** Add a private `static` helper to `number.c`. Should an application call it directly? Explain the interface boundary.

## Ready to continue when

You can compile two files separately, link them, and explain what a header does. Solutions: [[06 Reference/programming-languages/c99/solutions|13A–13B]].

Previous: [[06 Reference/programming-languages/c99/lessons/12-files|12]]. Next: [[06 Reference/programming-languages/c99/lessons/14-tests-and-debugging|14]].
