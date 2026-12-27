---
summary: Hints, reference answers, and explanations for all 44 numbered C99 course exercises.
status: active
tags: [reference, programming, c99, solutions]
private: false
---

# C99 Course — Exercise Solutions

Try each exercise before opening its answer. These are reference solutions, not the only correct implementations. Short snippets belong in the context specified; a function fragment is not an entire executable. Use the same warning flags as the lessons.

## 00 — Workspace

**00A.** From your course workspace:

```sh
mkdir practice
cd practice
pwd
cd ..
```

The printed path ends in `/practice`. `cd ..` changes the current shell's location; it does not remove the directory.

**00B.** A normal copy creates a separate file with its own contents. Editing the original does not synchronize the copy. Know which absolute path your editor is saving and which relative file your compiler reads.

## 01 — First program

**01A.** Replace the body of `main` with:

```c
puts("Thorn");
puts("I am learning C99");
return 0;
```

Keep the header and surrounding function definition. Each `puts` adds its own newline.

**01B.** Returning 3 changes the process status to 3; it does not add printed text. Immediately after the program finishes, `echo $?` prints 3. Running another command first replaces the status you were trying to inspect.

## 02 — Values and types

**02A.** `7 / 2` is integer 3; `7 % 2` is integer 1; `7 / 2.0` is `double` 3.5. Format the first two with `%d`, the last with `%.1f`.

**02B.** In a `main` with `<stdio.h>`:

```c
double width = 3.5;
double height = 2.0;
double area = width * height;
printf("area = %.1f\n", area);
```

The output is `area = 7.0`. Storing 3.5 in `int` first would discard the fraction, producing the wrong area.

## 03 — Decisions

**03A.** `if (value >= 10 && value <= 20) { puts("inside"); } else { puts("outside"); }`. The four requested results are outside, inside, inside, outside.

**03B.** Test `value < 0`, then `value == 0`, then use `else` for positive. Once the first branch is taken, later conditions are not evaluated. Three independent `if` statements are unnecessary here.

## 04 — Loops

**04A.** `for (int i = 0; i < 5; ++i) { printf("%d\n", i); }`. Starting at zero, `i <= 4` gives five iterations; `i < 4` gives four.

**04B.** Initialize `total = 0`; loop with `for (int i = 2; i <= 10; i += 2) { total += i; }`. The accumulator becomes 2, 6, 12, 20, 30. These fixed small inputs cannot overflow `int`.

## 05 — Functions

**05A.** Place this definition before `main`:

```c
static int maximum(int left, int right)
{
    if (left > right) {
        return left;
    }
    return right;
}
```

The requested results are 7, 7, 4. Returning either equal operand is correct.

**05B.** `static double to_celsius(double fahrenheit) { return (fahrenheit - 32.0) * 5.0 / 9.0; }`. Parentheses ensure the subtraction happens before scaling. Both test points match the requested values under ordinary formatting.

## 06 — Arrays

**06A.** Initialize `int largest = values[0];`, then inspect indices 1 through count minus one and update on a larger element. Result: -2. Initializing to zero falsely assumes an available element at least zero and fails for all-negative input. Count zero needs a separate failure/result policy because element zero does not exist.

**06B.** Length 4, sum 24, mean 6.0. Keep `sizeof readings / sizeof readings[0]` where `readings` is the actual array. Changing the initializer then updates the inferred count.

## 07 — Pointers

**07A.** Under the stated precondition and assuming the increment stays in range:

```c
static void increment(int *value)
{
    ++*value;
}
```

Call `increment(&counter)`. The pointer is copied into the parameter, and the function modifies the designated integer. Signed overflow still needs a policy in a general-purpose increment API.

**07B.** Include `<stddef.h>` for `size_t`:

```c
static int sum(const int *values, size_t count)
{
    int total = 0;
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    return total;
}
```

Count zero performs no accesses, so zero is a valid result under this contract. For positive count the pointer must designate that many live integers. `sizeof values` measures a pointer in this function, not the caller's array. The exercise assumes the running sum fits in `int`.

## 08 — Strings

**08A.** `'0'` is the character constant for a written zero digit; `'\0'` has numeric value zero and is the string terminator; `"0"` creates a string containing the digit and a terminator, requiring two `char` elements. A terminator is not the same as the visible character `0`.

**08B.** `snprintf` returns 4 because `id=7` would require four text bytes. A three-byte buffer can store two of those text bytes plus the terminator. `written >= sizeof message` detects truncation, and the example reports failure rather than using incomplete output.

## 09 — Records

**09A.** Under the no-overflow and valid-pointer preconditions:

```c
struct point { int x; int y; };

static void translate(struct point *point, int dx, int dy)
{
    point->x += dx;
    point->y += dy;
}
```

Call `translate(&position, 2, -1)`. `->` accesses a member through a pointer.

**09B.** The pointer value is copied; both `a.name` and `b.name` refer to the same characters. If `a` owned an allocation, assignment alone did not give `b` a distinct allocation or an independent right to free it. Define ownership before writing a destructor.

## 10 — Input and errors

**10A.** A blank line becomes an empty string after newline removal, so `end == line` rejects it. `+12` succeeds. `12x` leaves `x`, so the trailing-character check rejects it. Leading-space ` 12` succeeds under this lesson's stated policy. A huge run of nines is rejected either as a too-long line or as out-of-range conversion, depending on length. Choose a fitting line when testing `ERANGE` specifically.

**10B.** After conversion range checks, add `if (value < 0 || value > 100) { fputs("expected 0..100\n", stderr); return 1; }`. Being representable as an integer is necessary but not sufficient for an application's accepted domain.

## 11 — Allocation

**11A.** Failed `realloc` returns `NULL` while retaining the original allocation. Direct assignment overwrites the only pointer to it, leaking that allocation. Keep the old pointer until successful replacement. Also validate the requested size before calling.

**11B.** With `<stdlib.h>` and the struct definition visible:

```c
static void vector_destroy(struct vector *vector)
{
    free(vector->data);
    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;
}
```

The argument designates a live vector whose `data` is either NULL or its owned allocation base. It must not have been shallow-copied into another independent owner. Resetting one object does not repair aliases elsewhere.

## 12 — Files

**12A.** An empty file yields `bytes=0` and success. A missing path makes `fopen` fail, produces a diagnostic on standard error, and returns status 1. The exact OS error wording can vary.

**12B.** `fgetc` needs to distinguish every unsigned-byte value from the separate EOF sentinel. Converting its result to `char` before checking may lose that distinction and can confuse a valid high-byte value with EOF or fail to detect EOF.

## 13 — Modules

**13A.** The header declaration lets the compiler check a call to `number_parse`. The linker still needs the function's machine-code definition. Omitting its object produces an unresolved/undefined reference during linking. A missing semicolon prevents valid source translation earlier.

**13B.** A `static` file-level helper has internal linkage. Applications use the public API in `number.h`; they should not depend on its private helpers. If outside consumers need a capability, design a public contract rather than exposing every implementation detail.

## 14 — Debugging

**14A.** Add `"1.5"` to the invalid string cases: the parser promises a decimal integer with no trailing characters, so this must fail and preserve the output. A good explanation names both the rejected syntax and the unchanged-output guarantee.

**14B.** `print left` shows the pointer value, typically formatted as an address. `print *left` reads the integer it designates. The latter requires a valid referent; inspecting a bad pointer can produce a debugger access error.

## 15 — Library

**15A.** Initially head/length = 0/0. Push A → 0/1; push B → 0/2; pop A → 1/1; push C wraps to slot 0 → 1/2; pop B → 0/1; pop C → 1/0. An empty ring need not have head zero. Logical order is defined by head and length, not by printing physical storage from index zero.

**15B.** Declare `size_t ring_count(const struct ring *ring);` in the header and define it to return `ring->length`, under a valid-initialized-ring precondition. `const` restricts writes through this pointer; it does not synchronize a concurrent writer or make a read race-free.

## 16 — Linux shell

**16A.** The reader waits for EOF while a write descriptor remains open in the parent. The parent waits for the reader, so neither completes. Close all unused ends in all relevant processes, not just in the writer.

**16B.** Add a parent-handled branch before external-command execution that calls `printf("%d\n", last_status);`. Decide and document whether `status` preserves the previous status or sets its own success status. For the exercise, preserving it makes repeated status inspection convenient. If you also classify it as a builtin, update pipeline rejection consistently. Test a nonexistent command followed by `status` and verify 127.

## 17 — Bits

**17A.** `0x12 | 0x20` is `0x32`; clearing bit 1 with `& ~0x02u` gives `0x30`. Bit positions begin at zero.

**17B.** `0x34 | (0x12 << 8)` gives `0x1234`, decimal 4660. Explicit byte-value assembly avoids alignment and host-endianness assumptions from casting byte storage to a wider pointer type.

## 18 — Assembly and ABI

**18A.** `call` writes a new return address into `ra`, overwriting the address this function needs to return to its own caller. Save and restore that original address, commonly on its stack, unless a valid tail-call transformation removes the need.

**18B.** `ra` is offset 0, `sp` offset 8, then saved registers `s0` through `s11` at offsets 16, 24, …, 104. The structure occupies 112 bytes under the selected target layout. Assembly has no automatic knowledge of later C field changes; mismatched offsets save/restore the wrong values. Add compile-time/layout checks when evolving the format.

## 19 — Monitor

**19A.** Arguments borrow storage inside `monitor.line`. After the handler finishes, the same storage receives the next command, so a retained pointer can designate changed text. Copy needed data to owned storage with a checked lifetime and capacity before returning.

**19B.** Add `else if (same(args[0], "ping") && count == 1) { say(monitor, "pong\n"); }`, update help text, and add a host behavior check. Rebuild both host and kernel because both link this same source module. You may choose to require exactly one argument for help/version too; document and test any such policy changes.

## 20 — Kernel

**20A.** The linker groups zero-initialized static storage in `.bss`. `_start` loops from `__bss_start` to `__bss_end`, storing zero in eight-byte steps before calling `kernel_main`. The linker aligns the boundaries accordingly. This is our replacement for one part of hosted runtime initialization.

**20B.** Change the loop bound to five and require both work counters to equal five before printing the updated success message. Also update the boot-check expectation. Later work counts depend on how often the scheduler loop runs, emulator speed, and console work; they are not elapsed-time units. A real clock requires a documented timer source.

## 21 — Next systems

**21A.** Example design: add a monotonic hardware-tick counter before preemption. State the selected timer mechanism and mode, initialize it with interrupts disabled, preserve interrupted registers, service/rearm the interrupt, and check a known duration against the emulator's time source. Define wraparound and missed-tick behavior. Keep scheduling out of the first timer experiment. Your exact implementation must follow the selected target's timer specification.

**21B.** The Linux shell uses process creation, execution, waiting, and descriptors. A UART monitor can run in a single bare-metal loop using fixed storage and no heap. Its portable command parser/callback interface can be reused; UART addresses and POSIX process code cannot simply be swapped without an adapter and execution model.

## Related

- [[06 Reference/programming-languages/c99/c99-index|Course index]]
- [[06 Reference/programming-languages/c99/troubleshooting|Troubleshooting]]
