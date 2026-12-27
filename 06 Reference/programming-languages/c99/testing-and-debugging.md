---
summary: Find C defects with warnings, focused tests, GDB, sanitizers, static analysis, and profiling.
status: active
tags: [reference, programming, c99, debugging]
private: false
---

# Testing, Debugging, and Profiling

## A short feedback loop

Compile with warnings, run a focused test, reproduce failures with exact input, and inspect the first point where state becomes wrong. Keep a small regression case after fixing a real bug.

Use explicit checks that report failure, or `assert` in a dedicated test build. `assert` disappears with `NDEBUG`: never put required side effects inside it. Test contracts rather than reproducing implementation details.

| Component | Useful cases |
|---|---|
| Numeric parser | Empty, sign only, trailing junk, minimum/maximum, overflow |
| Buffer | Empty, full, capacity one, wraparound, rejected operation leaves state intact |
| Allocator-backed structure | Growth, failure injection, cleanup after partial construction |
| File utility | EOF, short input, malformed data, output failure |
| Shell | Blank line, overlong input, failed exec, pipeline closure, EOF |

## GDB workflow

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -g3 -Og main.c -o app
gdb --args ./app input.txt
```

Inside GDB:

```text
break main
run
next
step
print variable
backtrace
frame 0
info locals
watch variable
continue
```

Use names that exist in your program. `next` steps over function calls; `step` enters them. A backtrace shows how execution reached the current frame. Optimized builds can rearrange execution and remove locals, so begin with a debug build.

## Sanitizers and analysis

For hosted Linux programs, compile **and link** with:

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -g3 -O1 -fno-omit-frame-pointer \
  -fsanitize=address,undefined main.c -o app-sanitize
./app-sanitize
```

Use the compiler driver for the final link. AddressSanitizer detects many invalid memory accesses; UndefinedBehaviorSanitizer covers selected undefined operations. A clean run covers only executed paths and does not prove correctness. Target firmware often lacks these runtimes: test portable modules on the host and use target tools for hardware behavior. See [Clang AddressSanitizer documentation](https://clang.llvm.org/docs/AddressSanitizer.html).

Later try GCC `-fanalyzer`, Clang's static analyzer, and coverage-guided fuzzing of parsers. Fuzz entry points should accept arbitrary bytes and lengths without depending on files or device state. Run ThreadSanitizer separately when learning POSIX threading; it is not generally combined with AddressSanitizer.

## Performance after correctness

Use a release build with debug symbols, representative inputs, and repeated measurements. Inspect algorithms and allocation before rewriting loops. Learn `time`, `perf stat`, `perf record`, and `perf report` on Linux; access depends on host permissions. Compare baseline and changed versions. Undefined behavior can invalidate apparent optimization results.

## Completion gate

Capture a reproducible failing input, inspect it with GDB, fix the cause, and add a regression check. Explain what your tests still do not cover.

## Sources

- [GDB manual](https://sourceware.org/gdb/current/onlinedocs/gdb.html/)
- [Clang UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html)
- [[06 Reference/programming-languages/c99/linux-systems-and-shell|Next: Linux and a shell]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
