---
summary: Build a reproducible embedded Linux image and deploy a C99 application and shell under QEMU.
status: active
tags: [reference, programming, c99, embedded, linux]
private: false
---

# Embedded Linux: From Source to Booting Appliance

## What you are building

An embedded Linux system typically combines firmware/bootloader, Linux, a device tree where applicable, a root filesystem, init, libc, and user applications. Compiling a C executable is one part of that system. Building Linux configures an existing kernel; it is distinct from writing your own kernel.

Use Buildroot as a first image-building lab. Its manual describes toolchains, kernel/rootfs construction, package integration, and external trees. Learn Yocto later when its larger distribution and layer model solves a concrete need. See the [Buildroot manual](https://buildroot.org/downloads/manual/manual.html).

## QEMU lab sequence

1. Obtain an official stable Buildroot release; record its version and verification information.
2. Read its host prerequisites and work in a normal unprivileged build directory.
3. Choose a provided QEMU defconfig, such as `qemu_riscv64_virt_defconfig`, if present in that release.
4. Build the unmodified image first. Save the configuration, logs, and the generated emulator launch instructions.
5. Boot it and identify PID 1, root filesystem type, kernel command line, and console device.
6. Cross-build your small application using that image's SDK/toolchain and sysroot.
7. Add it as a proper package in a `BR2_EXTERNAL` tree; use an overlay for configuration files.
8. Add an init service, rebuild, and verify it starts on boot.
9. Repeat from saved source revisions/configuration and compare artifacts or explain variation.

Typical configuration entry points, from a matching Buildroot source checkout:

```sh
make qemu_riscv64_virt_defconfig
make menuconfig
make
```

These commands are a starting configuration workflow, not a universal launch command. Follow the release's board README or generated `output/images/start-qemu.sh` when available; kernel, firmware, rootfs, and console arguments must agree. Record `make savedefconfig` output and the external tree in version control. Avoid directly editing `output/target` as your durable integration method.

## Deploy your shell

Cross-build the Linux shell from the earlier lesson. Verify architecture with `file`/`readelf` and verify its interpreter and shared-library requirements against the rootfs. A dynamic executable may report “not found” when its dynamic loader is missing even though the executable itself exists. Static linking reduces some deployment dependencies but does not make an executable portable across architectures or kernel interfaces.

Initially keep an existing rescue shell and launch yours as a normal user program. Replacing PID 1 adds signal handling, orphan reaping, startup ordering, and shutdown responsibilities; it is a separate exercise.

## Device-facing work

Add a bounded serial command service, configuration loading, a watchdog policy, persistent logs with storage limits, and clean restart behavior. Use kernel userspace interfaces before writing a new driver. For a driver project, study the target kernel's APIs, locking, lifetime rules, and build system; the Linux kernel uses GNU C11 and extensions, per [its language documentation](https://docs.kernel.org/process/programming-language.html).

## Completion gate

Boot a fresh image in QEMU, run your shell, execute an external program, read configuration, and recover from malformed input. Document the complete boot command, toolchain, rootfs contents, image size, boot log, and reset/recovery procedure. Move to physical hardware only after selecting its exact board support and serial recovery method.

## Sources

- [Buildroot manual](https://buildroot.org/downloads/manual/manual.html)
- [QEMU RISC-V virt](https://www.qemu.org/docs/master/system/riscv/virt.html)
- [[06 Reference/programming-languages/c99/embedded-command-shell|Embedded shell integration]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
