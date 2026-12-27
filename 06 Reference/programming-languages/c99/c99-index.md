---
summary: A practical C99 course from a first Linux program to libraries, embedded firmware, shells, and a teaching kernel.
status: active
tags: [reference, programming, c99, index]
private: false
---

# C99 - Learning Guide

## Start here

**Begin with [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|Lesson 00 — Your Workspace and Terminal]].** No C or assembly knowledge is required at the beginning. Follow the numbered lessons in order; the topic references below are a second reading layer, not your required first pass.

For each lesson: read, predict the result, type or inspect the named source, build, run, change one thing, and explain what happened. Attempt its two exercises before checking [[06 Reference/programming-languages/c99/solutions|the solutions]]. Do not advance merely because an example compiled: use the lesson's readiness check.

The course includes complete runnable beginner programs, a static/shared ring library, an allocation-failure-tested dynamic vector, a small Linux shell, a portable embedded monitor, and a bootable RV64 teaching kernel. The kernel has cooperative tasks and fatal trap diagnostics; protection, preemption, filesystems, and a user-process shell are later extensions, clearly separated from implemented features.

## Numbered course — read in this order

| Lesson | What you learn |
|---|---|
| [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|00 — Workspace and terminal]] | Directories, editor, tools, copying labs |
| [[06 Reference/programming-languages/c99/lessons/01-first-program|01 — First program]] | Every line of Hello C99, compiling and running |
| [[06 Reference/programming-languages/c99/lessons/02-values-and-types|02 — Values and types]] | Variables, arithmetic, formatting |
| [[06 Reference/programming-languages/c99/lessons/03-decisions|03 — Decisions]] | Comparisons, branches, Boolean logic |
| [[06 Reference/programming-languages/c99/lessons/04-loops|04 — Loops]] | Repetition, traces, boundaries |
| [[06 Reference/programming-languages/c99/lessons/05-functions|05 — Functions]] | Parameters, return values, scope, contracts |
| [[06 Reference/programming-languages/c99/lessons/06-arrays|06 — Arrays]] | Elements, counts, capacity, indexing |
| [[06 Reference/programming-languages/c99/lessons/07-pointers|07 — Pointers]] | Addresses, dereferencing, lifetime |
| [[06 Reference/programming-languages/c99/lessons/08-strings|08 — Strings]] | Terminators, byte lengths, formatting limits |
| [[06 Reference/programming-languages/c99/lessons/09-records|09 — Records]] | Structs, enums, state, copies |
| [[06 Reference/programming-languages/c99/lessons/10-input-and-errors|10 — Input and errors]] | Bounded lines and validated conversion |
| [[06 Reference/programming-languages/c99/lessons/11-allocation|11 — Allocation]] | malloc/free, ownership, growth |
| [[06 Reference/programming-languages/c99/lessons/12-files|12 — Files]] | Streams, EOF, I/O errors, cleanup |
| [[06 Reference/programming-languages/c99/lessons/13-modules-and-builds|13 — Modules and builds]] | Headers, objects, linking, Make |
| [[06 Reference/programming-languages/c99/lessons/14-tests-and-debugging|14 — Tests and debugging]] | GDB, sanitizers, regression checks |
| [[06 Reference/programming-languages/c99/lessons/15-library-project|15 — Worked library]] | Ring invariants, static/shared consumers |
| [[06 Reference/programming-languages/c99/lessons/16-linux-shell-project|16 — Worked Linux shell]] | Processes, descriptors, pipelines |
| [[06 Reference/programming-languages/c99/lessons/17-bits-and-machine-model|17 — Machine model]] | Binary, hex, masks, layout, ELF |
| [[06 Reference/programming-languages/c99/lessons/18-assembly-and-abi|18 — Assembly and ABI]] | Registers, stack frames, context switches |
| [[06 Reference/programming-languages/c99/lessons/19-embedded-monitor-project|19 — Worked embedded monitor]] | Callbacks, framing, portable parser |
| [[06 Reference/programming-languages/c99/lessons/20-kernel-project|20 — Worked teaching kernel]] | Startup, UART, two task stacks, traps |
| [[06 Reference/programming-languages/c99/lessons/21-next-systems|21 — Next systems]] | Guided extensions and embedded Linux/RTOS paths |

## Support while learning

- [[06 Reference/programming-languages/c99/solutions|Solutions to all 44 numbered exercises]]
- [[06 Reference/programming-languages/c99/checkpoints-and-study-log|Independent assessments and study log]]
- [[06 Reference/programming-languages/c99/troubleshooting|Troubleshooting]]
- [[06 Reference/programming-languages/c99/glossary|Glossary]]
- [[06 Reference/programming-languages/c99/dynamic-vector-walkthrough|Worked dynamic vector extension]] — read after callbacks in Lesson 19.
- [[06 Reference/programming-languages/c99/c99-language-deeper-study|Deeper C99 language pass]] — conversions, qualifiers, unions, recursion, macros, callbacks, and standard library experiments.
- [[06 Reference/programming-languages/c99/labs/README|Lab source, commands, and verification]]
- [[06 Reference/programming-languages/c99/verification|Verification record and tested limits]]
- [[06 Reference/programming-languages/c99/learning-roadmap|Long-term roadmap]]

## Topic references — consult as needed

- [[06 Reference/programming-languages/c99/linux-project-setup|Linux setup reference]]
- [[06 Reference/programming-languages/c99/language-fundamentals|Language fundamentals]]
- [[06 Reference/programming-languages/c99/memory-and-data|Memory and data structures]]
- [[06 Reference/programming-languages/c99/files-and-parsing|Files and parsing]]
- [[06 Reference/programming-languages/c99/builds-and-libraries|Builds and library design]]
- [[06 Reference/programming-languages/c99/testing-and-debugging|Debugging and profiling]]
- [[06 Reference/programming-languages/c99/linux-systems-and-shell|Linux APIs and shell extensions]]
- [[06 Reference/programming-languages/c99/embedded-fundamentals|Embedded fundamentals]]
- [[06 Reference/programming-languages/c99/embedded-linux|Embedded Linux lab]]
- [[06 Reference/programming-languages/c99/kernel-development|Kernel extension milestones]]
- [[06 Reference/programming-languages/c99/embedded-command-shell|Embedded shell design]]
- [[06 Reference/programming-languages/c99/practice-and-capstones|Further projects and capstones]]

## Know which environment you are using

| Environment | Available facilities | Course boundary |
|---|---|---|
| Hosted ISO C99 | Standard C library, normal `main` entry | Portable core and initial tools |
| Linux/POSIX | Processes, descriptors, terminals, sockets, pthreads | Platform APIs added to C99 |
| Freestanding firmware/kernel | Startup, drivers, and runtime supplied by the project | Target-specific assembly and extensions may be necessary |

Select `-std=c99` explicitly for portable lessons. C99 has no standard threads or atomics; `_Atomic`, `_Static_assert`, `_Generic`, and `<threads.h>` are later features. GCC dialect selection is documented in [GCC's C dialect options](https://gcc.gnu.org/onlinedocs/gcc/C-Dialect-Options.html).

Linux kernel development is a later branch: the kernel uses GNU C11 and extensions, so learning C99 is preparation rather than its complete language profile. See [Linux programming-language documentation](https://docs.kernel.org/process/programming-language.html).

## Reference shelf

- [[06 Reference/programming-languages/concord/concord-index|Concord - C Discord API Library]] — apply C99 callbacks and library linking to a Discord bot.

- [WG14 N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf) — public C99 committee draft incorporating technical corrigenda; use as a lookup reference, not a first textbook.
- [[06 Reference/programming-languages/c99/practice-and-capstones|Practice and sources]]
- [[06 Reference/programming-languages/programming-languages-index|Programming Languages - Index]]
