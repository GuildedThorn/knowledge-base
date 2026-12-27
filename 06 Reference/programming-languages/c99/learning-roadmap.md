---
summary: A staged C99 learning plan with projects and evidence-based completion gates.
status: active
tags: [reference, programming, c99, learning]
private: false
---

# C99 Roadmap and Project Ladder

## Working rhythm

For your first pass, use [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|the numbered course beginning at Lesson 00]]. This roadmap describes the longer project ladder; its rows are not single beginner sessions. The complete first kernel lab is [[06 Reference/programming-languages/c99/lessons/20-kernel-project|Lesson 20]], followed by more advanced extensions.

Aim for three or four sessions per week: one reading session, two implementation sessions, and one review. Start with 45–90 minutes per session. Treat the stages as skill gates rather than deadlines; kernel work can take months beyond the foundations.

Keep a log: what you built, a bug you understood, the commands used to reproduce it, and the next small task. Move forward when you can explain your own implementation without copying it.

| Stage | Learn | Deliverable | Completion gate |
|---|---|---|---|
| 0 | Terminal, compiler, source/object/executable | Hello program in Git | Build from a fresh directory and explain each command |
| 1 | Types, branches, loops, functions | Unit converter and number statistics | Reject malformed input and explain every format specifier |
| 2 | Arrays, pointers, lifetime, allocation | Dynamic vector and string utilities | Explain ownership; test empty/full/failed growth |
| 3 | Streams, parsing, structs | Configuration reader and hex dump | Handle EOF, long lines, invalid numbers, and I/O errors |
| 4 | Headers, translation units, linking | Reusable ring-buffer library | Build a separate consumer with no private header access |
| 5 | Tests and debugging | Tested library and a bug diary | Fix one crash using GDB and one using a sanitizer |
| 6 | Processes, descriptors, pipes | Small Linux shell | Run a pipeline without leaking descriptors or zombies |
| 7 | Target ABI, startup, MMIO | UART firmware and command monitor | Explain reset-to-main and inspect its ELF/map file |
| 8A | Linux image construction | QEMU embedded Linux appliance | Boot a reproducible image and run your cross-built shell |
| 8B | Traps, scheduling, memory | Freestanding teaching kernel | Timer-driven tasks run and invalid operations trap predictably |
| 9 | Integration and maintenance | Embedded shell atop your kernel | Repeatable boot test, bounded input, documented limits |

Stages 8A and 8B are distinct paths. Build an embedded Linux appliance first if your goal is a useful device. Build your own kernel if your goal is understanding OS internals. A microcontroller may need only a superloop or RTOS.

## Early practice goals

Complete these as the corresponding numbered lessons introduce their prerequisites. Input parsing follows pointers and strings; do not try to finish every item in your first week.

- [ ] Install or enter a development environment; build Hello C99.
- [ ] Use functions to convert Celsius/Fahrenheit; test negative and fractional values.
- [ ] Read bounded text input and parse a number with `strtol`.
- [ ] Compute min/max/average over a fixed array; define empty-input behavior.
- [ ] Draw an array and pointers into it; compare array size with pointer size.
- [ ] Split the program into a header, implementation, and application.
- [ ] Introduce a bug, reproduce it, fix it, and write a short explanation.

## Before kernel development

Be comfortable with binary/hex, bit operations, stack frames, function pointers, ELF sections, assembly calling conventions, bounded buffers, and debugging. You should already have a tested portable library and a Linux shell. Read a small existing OS before designing your own.

## Sources and next lesson

- [MIT xv6 course and sources](https://pdos.csail.mit.edu/6.1810/2025/xv6.html) — a later-stage teaching OS, not a prerequisite for lesson one.
- [[06 Reference/programming-languages/c99/linux-project-setup|First project]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]`
