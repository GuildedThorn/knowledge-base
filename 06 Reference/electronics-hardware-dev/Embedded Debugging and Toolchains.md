---
summary: "Starter track for embedded debugging, flashing, and firmware toolchains."
status: planned
tags: [reference, electronics, embedded, debugging, toolchains]
---

## Purpose

Document practical embedded debugging and firmware toolchain workflows for microcontrollers and boards.

## Current State

- No dedicated embedded debug/toolchain note documented.
- Related signal: C99 lessons cover embedded monitor/kernel concepts, but not a practical MCU debug stack.

## Key Topics

- **Toolchains**: GCC/Clang cross-compilers, CMake/Make, PlatformIO, vendor SDKs.
- **Flashing/debug**: JTAG, SWD, UART bootloaders, USB DFU, OpenOCD, probe-rs.
- **Debugging**: GDB, breakpoints/watchpoints, semihosting/logging, core dumps/fault handlers.
- **Measurement**: logic analyzers, oscilloscopes, serial consoles, power profiling.
- **Reproducibility**: pinned toolchains, board definitions, scripts, documented probe wiring.

## Starter Workflow

1. Confirm board, MCU, debug interface, and power path.
2. Get serial console working before deep debugging.
3. Flash a known-good firmware image.
4. Attach debugger/probe and validate reset/halt/read memory.
5. Capture a repeatable debug script or command set.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[06 Reference/electronics-hardware-dev/Microcontroller Development|Microcontroller Development]]
- [[06 Reference/programming-languages/c99/lessons/19-embedded-monitor-project|C99 Lesson 19 - Embedded Monitor Project]]
- [[06 Reference/programming-languages/c99/lessons/21-next-systems|C99 Lesson 21 - Next Systems]]
