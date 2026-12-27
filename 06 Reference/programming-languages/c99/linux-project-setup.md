---
summary: Set up Linux or NixOS for C99 and build a small multi-file project with Make.
status: active
tags: [reference, programming, c99, linux]
private: false
---

# First C99 Project on Linux

For the slower, zero-knowledge teaching path, start with [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|Lesson 00]] and [[06 Reference/programming-languages/c99/lessons/01-first-program|Lesson 01]]. This note is the compact setup reference.

## Tools

You need a compiler, GNU Make, a text editor, Git, and eventually GDB. These commands are for your development machine; they do not install tools into an embedded target.

```sh
# NixOS / Nix: temporary environment
nix-shell -p gcc gnumake gdb binutils git

# Debian / Ubuntu: alternative
sudo apt update
sudo apt install build-essential gdb binutils git

# Fedora: alternative
sudo dnf install gcc make gdb binutils git
```

Choose the command for your distribution. Check `cc --version`, `make --version`, and `gdb --version` inside that environment. On NixOS, keep the shell open while following the build lessons. For reproducibility later, put the environment in a flake and commit its `flake.lock`; the command above is not pinned.

## First program

```sh
mkdir -p ~/Development/c99-labs/hello
cd ~/Development/c99-labs/hello
git init
```

Create `main.c`:

```c
#include <stdio.h>

int main(void)
{
    puts("Hello, C99!");
    return 0;
}
```

```sh
cc -std=c99 -Wall -Wextra -Wpedantic -g3 -Og main.c -o hello
./hello
```

Expected output: `Hello, C99!`. `#include` provides declarations; `main` is the hosted entry point; `puts` writes a line; zero indicates successful termination. A declaration describes an entity, while a definition supplies its implementation or storage.

`-Og` enables debugging-oriented optimization and works with the default Nix hardening environment. `-O0` disables optimization, but some hardened toolchains warn because their fortified library checks require optimization.

## Understand the pipeline

```sh
cc -std=c99 -E main.c -o main.i
cc -std=c99 -S main.c -o main.s
cc -std=c99 -c main.c -o main.o
cc main.o -o hello
```

These expose preprocessing, compilation to assembly, compilation/assembly to an object, and linking. Inspect with `file hello`, `nm main.o`, `readelf -h hello`, and `objdump -d hello`.

## Reusable starter

The companion directory `starter/` beside this note contains a complete small project:

```text
starter/
  Makefile
  include/number.h
  src/number.c
  src/main.c
  tests/test_number.c
```

Copy it to your learning repository. Run these commands from the copied directory:

```sh
make
./build/number 42
./build/number invalid
make test
make sanitize
make release
```

The valid input prints `42`; invalid input prints a diagnostic and exits unsuccessfully. The test target checks conversion boundaries and invalid input. Build modes use separate directories, so sanitized objects cannot accidentally enter a normal build. Use `make -B` if manually changing compiler flags in the same mode.

Make recipes require literal tabs. `CPPFLAGS` is for include paths and preprocessor definitions, `CFLAGS` for compilation, `LDFLAGS` for link options, and `LDLIBS` for libraries. The compiler driver performs linking so its required runtime is included.

## Practice and completion gate

Change the greeting, intentionally omit a semicolon, and read the first compiler diagnostic. Add a second source file and call its function. Explain the difference between a compiler error, an undefined-reference linker error, and a runtime failure. Commit source and build instructions; ignore generated `build/` output.

## Sources

- [GCC dialect options](https://gcc.gnu.org/onlinedocs/gcc/C-Dialect-Options.html)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [[06 Reference/programming-languages/c99/language-fundamentals|Next: language fundamentals]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
