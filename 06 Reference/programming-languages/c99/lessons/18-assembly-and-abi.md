---
summary: Learn enough RV64 assembly and calling conventions to understand startup code and cooperative context switching.
status: active
tags: [reference, programming, c99, lesson, assembly]
private: false
---

# Lesson 18 — Assembly, Registers, and the Calling Convention

## Before starting

Complete the bits and machine-model lesson. Assembly is a textual representation of machine instructions. The CPU repeatedly fetches instructions at its program counter, performs them, and advances or branches. Registers are small named storage locations inside the CPU; memory is accessed using explicit load/store instructions.

This lesson uses RISC-V RV64, not the instruction set of your Linux desktop. A cross compiler runs on the desktop but emits RV64 instructions. You will execute them in QEMU.

## Register names needed by the lab

| Name | Role at a normal function call |
|---|---|
| `zero` | Always reads as zero |
| `ra` | Return address |
| `sp` | Stack pointer |
| `a0`–`a7` | Arguments; `a0`/`a1` also carry results under the relevant convention |
| `t0`–`t6` | Temporaries the caller must assume can change |
| `s0`–`s11` | Registers a called function must preserve |

The ABI, or application binary interface, defines this agreement along with data layout and stack alignment. The selected standard RV64 integer convention requires a 16-byte aligned stack at the relevant call boundaries. The lab uses `lp64` and no floating-point code; do not reuse its context switch for an ABI needing additional saved state without extending it.

## Read tiny functions

```asm
add_two:
    add a0, a0, a1
    ret
```

This conceptual function adds two register arguments and returns the result in `a0`. `ret` transfers control to `ra`. `call helper` arranges a return address and transfers control; assembler pseudo-instructions may expand into multiple real instructions.

```asm
    addi sp, sp, -16
    sd ra, 0(sp)
    call helper
    ld ra, 0(sp)
    addi sp, sp, 16
    ret
```

The second fragment reserves stack space, saves its own return address, calls another function, restores the address and stack, then returns. `sd` stores a 64-bit register; `ld` loads it. `0(sp)` is an address computed from `sp` plus a byte offset.

## What a context switch changes

A cooperative task calls a yield function normally. The switch saves the outgoing return address, stack pointer, and callee-saved registers into a context struct, then restores another context. Its `ret` continues on the other task's stack. Temporary registers need not survive a normal call under this ABI.

An interrupt can arrive between arbitrary instructions instead of at a call boundary. A resumable trap must preserve the complete interrupted state needed by that architecture and return correctly. The small cooperative switch is not an interrupt frame. Confusing them causes subtle corruption.

## Observe rather than memorize

After building the kernel, use `readelf -h -l build/kernel.elf` to inspect its entry and load segments. To disassemble, use a RISC-V-capable `llvm-objdump` or target binutils; desktop `objdump` may not support RISC-V. In GDB use `x/8i $pc`, `info registers`, and `si` to inspect and single-step instructions. The debugger must support the guest architecture.

## Exercises

**18A.** Why must a function that calls another function preserve its own `ra` if it plans to return normally?

**18B.** Match the 14 eight-byte fields in the lab's `struct context` with the byte offsets used in `switch.S`. Explain why changing the C field order requires changing assembly.

## Ready to continue when

You can trace one call/return and explain why each task needs its own stack. Solutions: [[06 Reference/programming-languages/c99/solutions|18A–18B]].

Sources: [RISC-V psABI](https://riscv-non-isa.github.io/riscv-elf-psabi-doc/), [Clang cross compilation](https://clang.llvm.org/docs/CrossCompilation.html). Previous: [[06 Reference/programming-languages/c99/lessons/17-bits-and-machine-model|17]]. Next: [[06 Reference/programming-languages/c99/lessons/19-embedded-monitor-project|19]].
