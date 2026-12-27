---
summary: Continue from the working kernel into interrupts, protection, user programs, embedded Linux, RTOS work, and larger projects.
status: active
tags: [reference, programming, c99, lesson, systems]
private: false
---

# Lesson 21 — The Next Systems, With Honest Boundaries

## Before starting

You have built and understood the worked kernel and monitor. Further OS features require new mechanisms, not simply more command handlers. Choose one branch and complete a small experiment before combining it with the kernel.

## Extend your own kernel in dependency order

1. **Full synchronous trap frame.** Preserve the registers needed to resume arbitrary interrupted code. Define the exact frame layout in C and assembly. First return from one deliberately supported exception; do not repeatedly return to the same faulting instruction without a policy.
2. **Timer interrupts.** Under the chosen M-mode contract, identify the board's timer mechanism, program the next event, acknowledge/rearm correctly, and enable source/global bits in a controlled order. Demonstrate a stable tick count before scheduling inside the handler.
3. **Preemption and critical sections.** Decide when scheduling is allowed and how shared invariants survive interruption. A task interrupted while modifying a run queue cannot be switched away safely without a design for it.
4. **Physical page allocation.** Reserve the image, all stacks, device areas, and platform data before handing pages out. Test alignment, exhaustion, double-free detection, and reuse.
5. **Supervisor/user protection.** Learn page-table formats, privilege changes, permission bits, fault handling, and required address-translation synchronization. A page table alone is not a complete user-process design.
6. **System calls and user memory.** Define a calling convention, validate sizes and pointers, and copy through safe kernel interfaces. A user pointer is untrusted even if it is nonzero.
7. **Processes and executables.** Define lifecycle, address spaces, initial stack/arguments, task exit, waiting, and loader bounds. Begin with a constrained static format before broad ELF support.
8. **Initial filesystem and user shell.** Start with read-only in-memory files. Have the shell launch a user program through your process API and collect its exit status.

Use [[06 Reference/programming-languages/c99/kernel-development|the kernel milestone reference]] to track these steps. The supplied project implements boot, fatal diagnostics, cooperative tasks, and a kernel monitor; it does not already implement the mechanisms above. Use the [MIT xv6 source and book](https://pdos.csail.mit.edu/6.1810/2025/xv6.html) for worked examples of a much richer teaching OS and compare invariants rather than copying architecture-specific fragments blindly.

## Build an embedded Linux system

Follow [[06 Reference/programming-languages/c99/embedded-linux|the embedded Linux lab]] if you want a device that can use mature filesystems, drivers, and networking sooner. Build the base QEMU image first; then package your shell. Record a Buildroot release/configuration and use its generated launch instructions. The output depends on the chosen release and defconfig, so the course does not pretend one unversioned command boots every image.

## Move to a microcontroller or RTOS

Choose the exact board and its reference manual first. Learn its flash/RAM map, reset vector, clocks, pins, UART, debug probe, and recovery. Port the monitor's transport while leaving its parser alone. With an RTOS, define which task owns the device, how bytes reach the shell task, and whether handlers block. Neither the QEMU UART address nor the RV64 startup assembly is a portable microcontroller port.

## Your next larger projects

Pick one: checked dynamic vector, configuration language, allocator, bytecode interpreter, event-loop server, or persistent sensor logger. For each, write the input grammar, resource limits, error policy, ownership, and acceptance tests before the implementation. Use [[06 Reference/programming-languages/c99/practice-and-capstones|the project backlog]] when choosing.

## Exercises

**21A.** Write a one-page design for your next kernel feature. Include what changes, required invariant, observable test, failure behavior, and what remains unsupported.

**21B.** Compare an embedded Linux shell with a UART monitor. Identify which needs processes, which can run without a heap, and which source can be reused unchanged.

## Completion gate

You can explain the limits of your working system and choose a next experiment small enough to debug. Completing this course gives a foundation for further work; production real-time, security, hardware reliability, and OS maintenance need additional study and target-specific validation.

Previous: [[06 Reference/programming-languages/c99/lessons/20-kernel-project|20]]. Solutions: [[06 Reference/programming-languages/c99/solutions|21A–21B]]. Course: [[06 Reference/programming-languages/c99/c99-index|index]].
z`