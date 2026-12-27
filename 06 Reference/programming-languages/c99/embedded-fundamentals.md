---
summary: Move tested C99 modules onto embedded targets through cross compilation, startup, drivers, and interrupts.
status: active
tags: [reference, programming, c99, embedded]
private: false
---

# Cross Compilation and Embedded Firmware

## Pick an execution model

| Model | What you supply | Good first deliverable |
|---|---|---|
| Bare-metal superloop | Startup, drivers, periodic work loop | UART command monitor |
| RTOS | Board support and tasks on an existing scheduler | Sensor task plus command task |
| Embedded Linux | Kernel image/rootfs configuration and user programs | Appliance running your shell |
| Own kernel | Runtime, traps, scheduling, drivers, optional isolation | Teaching OS in QEMU |

Use an emulator before selecting physical hardware. A useful teaching target is single-core RV64 QEMU `virt`; microcontroller work is a separate target with different startup, peripherals, and memory limits. QEMU `virt` is a virtual board, not a physical board compatibility promise. See [QEMU RISC-V documentation](https://www.qemu.org/docs/master/system/target-riscv.html).

## Understand the cross toolchain

The host runs the compiler; the target runs the output. Record architecture, endianness, ISA extensions, ABI, libc, and board. A `riscv64-unknown-elf-` bare-metal toolchain and a `riscv64-linux-gnu-` Linux toolchain serve different environments. Prefixes vary by distribution; inspect `-dumpmachine` and `-print-multi-lib` rather than guessing.

An illustrative freestanding compile, assuming a compatible bare-metal toolchain:

```sh
riscv64-unknown-elf-gcc -std=c99 -Wall -Wextra -Wpedantic \
  -ffreestanding -march=rv64imac -mabi=lp64 -mcmodel=medany \
  -g -c kernel.c -o kernel.o
```

This creates an object only. It does not supply reset code, a stack, a linker script, a runtime, or a bootable image. Choose all target flags to match the actual startup/firmware contract.

## Reset-to-C lab

1. Read the board reset/boot specification and memory map.
2. Write target startup assembly that establishes the stack and required architectural state.
3. Place `.text`, `.rodata`, `.data`, and `.bss` with a linker script.
4. For flash/RAM targets, copy initialized data to RAM when required; clear `.bss`.
5. Initialize the runtime needed by the code, then call a C entry function.
6. Implement UART output and a defined halt/panic path.
7. Inspect symbols, disassembly, and a linker map to confirm placement.

Freestanding compilation does not guarantee zero helper calls. A compiler can emit memory routines or arithmetic helpers; inspect undefined symbols and supply compatible implementations or selected compiler runtime support. `-nostdlib` also omits normal runtime libraries and startup files.

## Drivers and concurrency

Use the device manual for register addresses, access width, alignment, side effects, clock setup, and interrupt clearing. MMIO pointer access depends on the implementation and target. `volatile` may be needed for device accesses but does not provide atomicity, CPU ordering, or thread synchronization. Use architecture barriers and synchronization rules where required.

Keep interrupt handlers short: acknowledge the device, capture bounded data, notify deferred work. Shared queues need a deliberate synchronization design. An interrupt arriving between two C operations can break an apparently simple invariant.

Study timers, UART, GPIO, I2C, SPI, DMA, watchdogs, debouncing, power states, and error recovery in that order as needed. For DMA, learn cache coherence and buffer ownership. Do not use compiler-dependent bit-field layouts as a portable hardware register definition.

## Completion gate

Print a boot banner, receive a bounded UART line, and toggle a periodic event without blocking input. Show the image's RAM/ROM footprint and explain every region in the map. Repeat after an intentional reset.

## Sources

- [GCC C dialect and freestanding options](https://gcc.gnu.org/onlinedocs/gcc/C-Dialect-Options.html)
- [QEMU RISC-V virt board](https://www.qemu.org/docs/master/system/riscv/virt.html)
- [RISC-V specifications](https://riscv.org/specifications/)
- [FreeRTOS documentation](https://www.freertos.org/Documentation/00-Overview)
- [[06 Reference/programming-languages/c99/embedded-linux|Embedded Linux path]]
- [[06 Reference/programming-languages/c99/kernel-development|Own-kernel path]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
