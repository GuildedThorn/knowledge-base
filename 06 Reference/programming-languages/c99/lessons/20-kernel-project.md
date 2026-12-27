---
summary: Build, boot, inspect, and modify a complete small RV64 kernel with cooperative tasks, a UART monitor, and fatal trap diagnostics.
status: active
tags: [reference, programming, c99, lesson, kernel, embedded]
private: false
---

# Lesson 20 — Worked Project: Boot Your Own Teaching Kernel

## Before starting

Complete Lessons 00–19, especially the machine model, ABI, and monitor. Keep the first target fixed: QEMU `virt`, one RV64 hart, 128 MiB RAM, machine mode, no firmware, no interrupts, and the integer `lp64` ABI. A hart is a RISC-V hardware execution thread. These choices remove several independent sources of complexity while you learn boot and switching.

The supplied kernel is real runnable code. It establishes C startup state, writes to UART, switches between two task stacks cooperatively, runs the shared monitor, and diagnoses a deliberately triggered fatal exception. It has no user mode, memory isolation, filesystem, process loading, timer preemption, or resumable trap handling. Those are subsequent design stages, not hidden capabilities of this example.

## Install the tools and boot

On NixOS, from your copied `labs/` directory enter its supplied tools shell:

```sh
nix-shell
```

The included `shell.nix` selects an unwrapped Clang for the bare-metal build. The normal Nix Clang wrapper can inject desktop-specific hardening flags that do not work for this target. It also provides the host tools. Its nixpkgs input follows your local Nix configuration; pin that input before claiming reproducible tool versions.

On Debian/Ubuntu, install `clang lld qemu-system-misc make python3 binutils gdb-multiarch` using your package manager. Exact package availability depends on the distribution release. These are host tools; no board flashing is required.

From your copied `labs/` directory:

```sh
make kernel
make kernel-test
make -C kernel run
```

Expect a boot banner, `scheduler: two stacks, three yields each`, and `monitor ready`. Type `help`, `echo hello kernel`, and `version`, pressing Enter after each. `quit` halts the guest; it leaves QEMU running. With the interactive Make target, Ctrl-A then X exits QEMU. In that target Ctrl-] deliberately triggers a fatal breakpoint exception; test it in a fresh boot.

The automated check boots separate guests for normal commands and the breakpoint. It waits for readiness before sending input and terminates its own emulator processes afterward. You do not have to guess a boot delay.

## Read the project in dependency order

### 1. Makefile: choose a target, not your desktop

`--target=riscv64-unknown-elf` selects bare-metal output. `-march=rv64imac_zicsr` selects the instruction set and CSR instructions used here; `-mabi=lp64` selects the ABI. `-ffreestanding` changes the C environment assumptions. `-fno-builtin` prevents our minimal memory helpers from being optimized as ordinary library builtins. Clang compiles; `ld.lld` links the known objects without host startup/libc.

The lab disables relaxation and uses a matching code model so the shown assembly does not depend on an uninitialized global pointer. These are choices for this small target profile, not universal firmware flags. Read the generated linker map before changing them.

### 2. Linker script: put code and storage somewhere real

`linker.ld` places the image at `0x80000000` inside the selected QEMU RAM region. `ENTRY(_start)` names the entry symbol. The script groups text, read-only data, initialized data, and zero-initialized data, then reserves a 16 KiB main stack. ELF loading supplies initialized section contents; this RAM-loaded example does not need a flash-to-RAM `.data` copy.

`NOLOAD` reservations consume memory without storing equivalent zero-filled payload bytes in the file. The startup loop clears `.bss`; its boundaries are aligned for the eight-byte stores. Stack space is separately reserved and is not cleared by that loop.

### 3. Entry assembly: make it safe to call C

`entry.S` parks nonzero harts, disables interrupts, sets `sp`, clears `.bss`, installs `mtvec`, and calls `kernel_main`. The compiler cannot set these conditions before its own entry automatically. There is no hosted runtime to do it for us.

`la` loads a symbol address; `csrw` writes a control/status register; `sd` stores a register; `bgeu` branches based on an unsigned comparison. Trace the `.bss` loop from its start address to its end before changing it.

### 4. UART: addresses with hardware meaning

`kernel.c` treats `0x10000000` as this QEMU board's UART base. It reads the line-status byte at offset 5 and tests bit 5 before transmitting. Receive readiness uses bit 0. These are target/device assumptions, not ordinary array storage. A real board requires its documented peripheral setup, access widths, and ordering rules.

The pointer uses `volatile` to request the required accesses under this implementation. This does not make general concurrency safe or supply every hardware barrier a different system might need. A production board port should discover devices from its platform description instead of copying arbitrary addresses.

### 5. Cooperative scheduling: switch the saved execution path

`struct context` stores `ra`, `sp`, and 12 saved integer registers. `switch.S` uses matching byte offsets. Each task starts with a 4 KiB aligned stack and a return address pointing to `worker`.

The `extern` declaration tells C the switch function is defined elsewhere; its actual definition is the assembly symbol linked from `switch.S`. The stack array's `__attribute__((aligned(16)))` requests alignment through a compiler extension. Its function/address conversions are also target-dependent work. Keep these pieces in the architecture layer rather than treating them as portable ISO C99 patterns.

The scheduler calls `context_switch(&scheduler, &tasks[current])`. It saves its own continuation and restores a task. On the task's first entry, `ret` begins `worker`. That function increments its counter and switches back. On a later entry, it resumes after the earlier call and loops. Both scheduler and task code see an ordinary call that eventually returns, but on alternating stacks.

The boot check runs each task three times and verifies both counters. If one worker never yields, the monitor and other worker stop making progress. That is the defining limitation of cooperative scheduling. The workers share one address space, and no task cleanup is needed because they never finish in this lab.

### 6. Monitor: reuse already-tested portable code

The exact `monitor/command.c` built for Linux is linked into the kernel. Only the output callback and byte source change. This is why you separated parsing from transport before writing hardware code.

### 7. Fatal trap: report what happened

The trap entry reads `mcause`, `mepc`, and `mtval`, passes them to a C diagnostic function, and halts. The breakpoint experiment expects cause 3. This handler assumes a valid aligned stack with enough remaining space; it cannot diagnose arbitrary stack corruption reliably. It saves no resumable full register frame because it never resumes. Keep interrupts disabled until you implement and validate a proper trap/interrupt path.

## Debug a boot failure methodically

Run `make -C kernel debug`, then in a second terminal start a RISC-V-capable GDB with `kernel/build/kernel.elf` and connect using `target remote :1234`. Break on `_start` or `kernel_main`, then `continue`. `x/8i $pc` shows instructions and `info registers` shows machine state. Some Nix GDB builds lack RISC-V support; use a debugger built with that target or `gdb-multiarch` where provided.

Inspect the ELF entry/load segments with `readelf -h -l kernel/build/kernel.elf` and the `kernel.map` file. Check machine/ABI, load address, entry, stack alignment, and UART setup in that order. Do not “fix” a blank console by randomly changing several addresses at once.

## Exercises

**20A.** Explain why a static variable begins at zero even though the kernel does not call a hosted C runtime. Point to the exact startup loop responsible here.

**20B.** Change the initial scheduler self-check from three rounds to five, updating the check and message consistently. Verify boot again. Then explain why the total later work counters are not a clock.

## Ready to continue when

You can rebuild from source, explain reset-to-monitor, inspect one switch in assembly, and reproduce the breakpoint diagnostic. Solutions: [[06 Reference/programming-languages/c99/solutions|20A–20B]].

Sources: [QEMU virt](https://www.qemu.org/docs/master/system/riscv/virt.html), [RISC-V ISA](https://docs.riscv.org/reference/isa/priv/machine.html), [psABI](https://riscv-non-isa.github.io/riscv-elf-psabi-doc/). Previous: [[06 Reference/programming-languages/c99/lessons/19-embedded-monitor-project|19]]. Next: [[06 Reference/programming-languages/c99/lessons/21-next-systems|21]].
