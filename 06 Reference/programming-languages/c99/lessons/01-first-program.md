---
summary: Write a first complete C99 program and understand each line, compilation, execution, and diagnostics.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 01 — Your First C Program

## Before starting

Complete Lesson 00. Stay in your tools environment. Create a separate `hello` directory inside `~/Development/c99-course` and enter it. This lesson introduces syntax without requiring you to understand how memory works yet.

## Type this into hello.c

```c
#include <stdio.h>

int main(void)
{
    puts("Hello, C99!");
    return 0;
}
```

`#include <stdio.h>` asks the preprocessor to include declarations for standard input/output facilities. A declaration tells the compiler how a function can be used. `stdio.h` is a standard header name; you do not create that file yourself.

`int main(void)` begins the definition of a function named `main`. A function is a named piece of work. In this ordinary Linux program, execution of your C code begins at `main`. `int` says it returns an integer; `void` here says it takes no parameters.

`{` and `}` delimit the function body. `puts("Hello, C99!");` calls another function with a string of text. Parentheses enclose its argument; double quotes form the string literal. `puts` writes the text and a newline. The semicolon ends this statement.

`return 0;` finishes `main` with a success status. It does not print zero. Whitespace and indentation make the structure readable; punctuation carries the syntax. C is case-sensitive: `Puts` is not `puts`.

## Build and run

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -g -Og hello.c -o hello
./hello
```

Expected output:

```text
Hello, C99!
```

`cc` starts the compiler driver. `-std=c99` selects the language version. The `-W` options request useful diagnostics. `-g` records debugging information; `-Og` chooses debugging-oriented optimization. `hello.c` is source input; `-o hello` names the executable output. `./hello` runs the executable from this directory. A filename without `./` is normally searched through the shell's command search path instead.

The compiler does not automatically rerun your program. Running an old executable after a failed compile still runs the old program. Always check compilation succeeded.

Immediately after running, `echo $?` prints the exit status of the previous command. Here it should be zero. `$?` belongs to the shell, not to C.

## Deliberate mistakes

Remove the semicolon after `puts`, save, and compile. Read the first diagnostic and restore the semicolon. Rename `puts` to `putss`; observe the diagnostic and possible linker error. Mistakes are useful when you can isolate and explain them.

## Exercises

**01A.** Print your name and `I am learning C99` on separate lines. Hint: call `puts` twice.

**01B.** Change the return value to 3. Predict the printed output and `echo $?` separately.

## Ready to continue when

You can explain every line and rebuild after an edit. The matching supplied example is `labs/beginner/hello.c`; read it after typing your version. Solutions: [[06 Reference/programming-languages/c99/solutions|01A–01B]].

Previous: [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|00]]. Next: [[06 Reference/programming-languages/c99/lessons/02-values-and-types|02]].
