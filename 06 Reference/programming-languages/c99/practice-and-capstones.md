---
summary: C99 practice projects, capstone acceptance criteria, and a broad systems-programming study backlog.
status: active
tags: [reference, programming, c99, exercises]
private: false
---

# C99 Practice, Capstones, and Further Study

## Small projects in increasing difficulty

| Project | Main lesson | Acceptance criterion |
|---|---|---|
| Converter | Functions and types | Validates input and handles negative/fractional values |
| Statistics CLI | Arrays and overflow | Defines empty input and checks its numeric range |
| Hex dump | Bytes and files | Correct offsets, final partial row, and binary zero bytes |
| Configuration reader | Parsing and diagnostics | Useful line errors and defined duplicate-key policy |
| Vector/string builder | Allocation and invariants | Failed growth preserves previous state |
| Ring-buffer library | APIs and modular builds | Static/shared consumers pass boundary tests |
| Expression evaluator | Lexer and parser | Operator precedence and malformed input tested |
| Arena allocator | Alignment and lifetime | Capacity failure and reset behavior documented |
| TCP echo server | Partial I/O and descriptors | Multiple client disconnects do not leak resources |
| Mini shell | Processes and pipes | EOF, pipeline completion, and child reaping verified |
| UART monitor | Bounded embedded input | Overflow rejects a whole command and recovers |

## Capstone A: reusable systems library

Combine a byte ring, checked numeric parser, and configuration parser with independent public headers. Supply host tests, sanitizer builds, an example consumer, documentation of ownership/errors, and a reproducible build. Keep POSIX dependencies out of the portable core. Measure code size and allocation behavior before porting to firmware.

## Capstone B: embedded Linux appliance

Create a pinned Buildroot configuration with your shell and one useful service: serial sensor logger, local device-status console, or simple network diagnostic. Supply the image recipe, boot transcript, startup integration, storage limits, and a recovery method. Demonstrate a fresh build and reboot without hand-editing the generated rootfs.

## Capstone C: teaching kernel and shell

Boot in QEMU, print a console, handle traps, run timer-driven tasks, and expose bounded diagnostic commands. Then optionally add user-mode isolation, syscalls, an initial filesystem, executable loading, and a user shell. Submit invariants and limitations along with source: supported architecture, single-core assumption, maximum tasks, memory limits, and unimplemented features.

## Extend your knowledge deliberately

| Area | Topics to study after the foundations |
|---|---|
| Language precision | Effective types, aliasing, alignment, integer promotions, sequence points, variadic APIs, `restrict` contracts |
| Standard library | `qsort`/`bsearch`, locale, time, math, floating-point environment, complex numbers, wide characters |
| Algorithms | Sorting, trees, hash tables, graphs, complexity, cache-friendly layouts |
| Binary formats | ELF, symbol relocation, endianness, checksums, explicit wire formats |
| Compilers | Lexing, parsing, ASTs, bytecode VM, code generation, optimization |
| Networking | Framing, TCP stream parsing, UDP loss, timeouts, protocol state machines |
| Concurrency | POSIX threads, mutexes, condition variables, race detection; C11 atomics as a later language extension |
| Embedded | DMA, cache maintenance, watchdogs, low power, bootloaders, firmware updates, fault recovery |
| Real-time | Worst-case execution, bounded allocation, priority inversion, response-time reasoning |
| Storage | Block I/O, filesystems, wear limits, journaling, power-loss behavior |
| Quality | Static analysis, fuzzing, coverage, API review, coding conventions, reproducible builds |
| Integration | C ABI boundaries, C++ `extern "C"`, managed-language FFI, ownership across runtimes |

For any unfamiliar topic, write the smallest experiment that answers one question before adding it to a capstone. Read mature implementations after making your own first attempt, then compare error paths and tradeoffs.

## Review questions

- Can another person build the project from your README?
- Can you trace one input byte through parsing, storage, and output?
- Does every allocation, descriptor, task, and buffer have an owner?
- What happens on exhaustion, malformed input, disconnect, or reset?
- Which code is ISO C99, which is POSIX, and which is target-specific?
- Which properties did you test, and which remain assumptions?

## Sources and supporting collections

- [WG14 C99 draft](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf)
- [GCC manuals](https://gcc.gnu.org/onlinedocs/)
- [Linux man-pages](https://www.kernel.org/doc/man-pages/)
- [MIT xv6](https://pdos.csail.mit.edu/6.1810/2025/xv6.html)
- [Buildroot manual](https://buildroot.org/downloads/manual/manual.html)
- [[06 Reference/engineering/algorithms-cs/algorithms-cs-index|Algorithms and CS]]
- [[06 Reference/engineering/linux-nix-systems/linux-nix-systems-index|Linux and Nix systems]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
