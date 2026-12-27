---
summary: A staged plan for a single-core RISC-V teaching kernel with boot, traps, scheduling, syscalls, and a shell.
status: active
tags: [reference, programming, c99, kernel, embedded]
private: false
---

# Developing a Small Embedded Teaching Kernel

## Scope and prerequisites

First complete [[06 Reference/programming-languages/c99/lessons/20-kernel-project|the worked RV64 kernel project]], with source in `labs/kernel/`. This reference describes the larger milestone ladder beyond that project's cooperative scheduler and fatal trap handler.

Build a single-core RV64 teaching kernel under QEMU `virt`. Begin with a serial console and kernel-resident commands; introduce isolated user programs much later. This lab sequence requires assembly, a target ABI, linker scripts, interrupt architecture, and device documentation in addition to C99. Keep portable components C99; clearly mark target-specific assembly and compiler extensions.

Read [MIT's xv6 book and sources](https://pdos.csail.mit.edu/6.1810/2025/xv6.html) as a worked teaching design. Follow one system call, one trap, and one context switch through its code before designing your equivalents. xv6's own build settings apply to xv6; it is not a strict C99 starter template.

## Choose a boot contract first

| Contract | Entry environment | Your responsibility |
|---|---|---|
| Firmware/OpenSBI boots an S-mode payload | Firmware supplies machine-mode services under its documented ABI | Supervisor traps, memory, SBI calls, supervisor runtime |
| `-bios none`, own machine-mode entry | Your image owns early machine-level setup | Machine traps, privilege transitions, timers, PMP/delegation as needed |

Do not mix startup code or timer assumptions between the two. Record entry address, privilege mode, hart ID, device-tree pointer, enabled ISA, memory map, and firmware version. Use one hart until the single-core kernel is reliable. Consult [QEMU's board documentation](https://www.qemu.org/docs/master/system/riscv/virt.html) for the supported loading paths.

## Suggested source layout

```text
kernel/
  arch/riscv/entry.S   trap.S   switch.S
  arch/riscv/linker.ld
  drivers/uart.c
  include/
  runtime/            # memory routines, bounded formatting, panic
  mm/                 # physical pages, later page tables
  sched/              # tasks, run queues, synchronization
  syscall/
  fs/
  tests/              # host tests for portable components
  Makefile
```

## Milestones and evidence

| Step | Implement | Demonstrate before proceeding |
|---|---|---|
| 1. Entry | Assembly entry, stack, linker regions, `.bss`, C entry, halt | GDB reaches C; known static zero values are correct |
| 2. Console | UART polling, bounded formatter, panic | Boot banner and intentional panic with location |
| 3. Traps | Trap vector, saved register frame, cause/PC reporting | Deliberate exception reports correctly without corrupting state |
| 4. Timer | Target-specific timer setup and interrupt acknowledgement | Repeated ticks, no interrupt storm |
| 5. Memory | Reserved image/stack regions, page allocator, optional simple arena | Exhaustion and reuse tests preserve reserved memory |
| 6. Cooperative tasks | Per-task stacks, saved context, yield | Two tasks alternate; stack alignment follows ABI |
| 7. Preemption | Timer-driven scheduling and critical sections | Compute-heavy task cannot starve a second task |
| 8. Command monitor | UART input ring and bounded command dispatcher | Help/status commands while timers continue |
| 9. Protection | Page tables and user/supervisor separation | User access to protected memory faults predictably |
| 10. Syscalls | Validated user-copy routines, read/write/exit, task cleanup | Bad user pointers return failure or terminate the task safely |
| 11. Programs | Initial RAM filesystem and constrained executable loading | A user program prints and exits through syscalls |
| 12. User shell | User process using console/syscall interfaces | Launch another program and reclaim its resources |

Each step should have a repeatable emulator check, serial log, and a short invariant list. Do not begin SMP, networking, writable disk filesystems, USB, or a GUI until these gates are reliable.

## Key design lessons

- A trap frame preserves interrupted execution state; a context-switch frame preserves the state needed to resume a scheduled task. They have different roles.
- Stack alignment and saved-register conventions come from the ABI, not intuition.
- Decide whether nested interrupts are supported before enabling them.
- Kernel allocation and driver operations need failure policies; panic is suitable only for explicitly fatal conditions.
- Disabling interrupts on one core does not synchronize multiple cores. Start single-core and document that limit.
- A kernel monitor runs privileged commands. A userspace shell needs a process model and kernel interfaces; it does not directly access arbitrary MMIO.
- A scheduler does not imply memory protection. Cooperative tasks can share one address space.

## Debug workflow

After creating a valid `kernel.elf` for the selected machine-mode contract, a representative launch is:

```sh
qemu-system-riscv64 -machine virt -smp 1 -m 128M \
  -nographic -bios none -kernel build/kernel.elf -S -s
riscv64-unknown-elf-gdb build/kernel.elf
```

In a separate terminal/GDB session, `target remote :1234`, set a breakpoint at your entry symbol, then `continue`. `-S` pauses execution and `-s` enables the GDB stub. Adapt the command for OpenSBI rather than reusing `-bios none`. Inspect ELF load segments and PC when boot fails; an object file alone is not bootable. Keep the debugger port local to your development environment.

## Further kernel labs

Priority scheduling and inversion, sleeping/wakeup races, lock ordering, virtual memory, copy-on-write, ELF validation, VFS and device interfaces, read-only filesystems, block caching, crash consistency, and SMP are separate advanced projects. An embedded production RTOS or Linux system also requires timing, fault recovery, and maintenance work well beyond a teaching kernel.

## Sources

- [MIT xv6 source and book](https://pdos.csail.mit.edu/6.1810/2025/xv6.html)
- [RISC-V specifications](https://riscv.org/specifications/) — privileged architecture and ISA.
- [RISC-V ELF psABI](https://riscv-non-isa.github.io/riscv-elf-psabi-doc/) — calling convention and binary interface.
- [QEMU RISC-V virt](https://www.qemu.org/docs/master/system/riscv/virt.html)
- [QEMU GDB usage](https://www.qemu.org/docs/master/system/gdb.html)
- [[06 Reference/programming-languages/c99/embedded-command-shell|Next: embedded command shell]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
