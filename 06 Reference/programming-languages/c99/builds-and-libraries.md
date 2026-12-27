---
summary: Design C APIs and build static and shared libraries with separate consumer programs.
status: active
tags: [reference, programming, c99, libraries]
private: false
---

# Build Systems and C Libraries

## Split interface from implementation

A `.h` declares a public contract; a `.c` defines it. Each compiled `.c` is a translation unit. Include your own header first in its implementation so missing dependencies become visible. Headers must be self-contained and use include guards.

```c
#ifndef RING_H
#define RING_H
#include <stddef.h>

struct ring;
/* Capacity must be positive. NULL indicates invalid size or allocation failure. */
struct ring *ring_create(size_t capacity);
void ring_destroy(struct ring *ring); /* accepts NULL */
/* Non-NULL ring required. Return 0 on success, -1 when full/empty. */
int ring_push(struct ring *ring, unsigned char value);
int ring_pop(struct ring *ring, unsigned char *out); /* out must be non-NULL */
#endif
```

This is an API design exercise, not an implementation to compile unchanged. Put the struct definition in `ring.c` to hide its representation. For embedded callers, add a separate caller-owned-storage API so no heap is required. Document whether functions are reentrant and whether synchronization belongs to the caller.

## Static library lab

After writing `include/ring.h`, `src/ring.c`, and a consumer `examples/demo.c`:

```sh
mkdir -p build
cc -std=c99 -Wall -Wextra -Wpedantic -Iinclude -c src/ring.c -o build/ring.o
ar rcs build/libring.a build/ring.o
cc -std=c99 -Iinclude examples/demo.c -Lbuild -lring -o build/demo-static
./build/demo-static
```

`ar` stores object files in an archive. The linker selects required archive members; static archives do not automatically package their dependencies. Put consumers before the libraries that satisfy their symbols. Inspect exports with `nm -g build/libring.a`.

## Shared library lab on Linux

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -Iinclude -fPIC -c src/ring.c -o build/ring.pic.o
cc -shared -Wl,-soname,libring.so.1 -o build/libring.so.1.0 build/ring.pic.o
ln -sfn libring.so.1.0 build/libring.so.1
ln -sfn libring.so.1 build/libring.so
cc -std=c99 -Iinclude examples/demo.c -Lbuild -lring -Wl,-rpath,'$ORIGIN' -o build/demo-shared
./build/demo-shared
readelf -d build/demo-shared
```

The shell quotes preserve literal `$ORIGIN`, which the dynamic loader interprets relative to the executable. These Linux ELF conventions are outside ISO C99. If moved into a Make recipe, write `$$ORIGIN` so Make passes a single dollar sign. Keep this local demo in `build/`; do not install experimental libraries globally.

API compatibility means source consumers still compile; ABI compatibility means already-built consumers still work. Changing exported layouts, calling conventions, or symbol signatures can break ABI. Opaque types, explicit versioning, documented ownership, and small public interfaces help.

## Build habits

- Generate header dependencies with `-MMD -MP` and include the `.d` files.
- Keep debug, release, sanitizer, host, and target objects in distinct directories.
- Use `static` for private file-local functions and objects.
- Do not define externally linked mutable globals in headers; declare with `extern` and define once if necessary.
- Later learn CMake target usage requirements, install rules, `pkg-config`, and exported package metadata.
- For reproducibility record compiler version, target triple, flags, dependencies, and source revision.

## Completion gate

Implement and test the ring API, then build a consumer from a separate directory using only the public header and library. Test full/empty, wraparound, capacity one, invalid construction, and destruction. Explain what the linker does and how the shared loader finds the SONAME.

## Sources

- [GNU binutils manuals](https://sourceware.org/binutils/docs/)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [[06 Reference/programming-languages/c99/testing-and-debugging|Next: tests and debugging]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
