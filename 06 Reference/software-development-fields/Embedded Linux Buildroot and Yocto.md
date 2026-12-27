---
summary: "Starter track for embedded Linux development with Buildroot, Yocto, and custom device images."
status: planned
tags: [reference, software, embedded-linux, buildroot, yocto]
---

## Purpose

Document embedded Linux system development, including image building, board support, and deployment workflows.

## Current State

- No dedicated embedded Linux/Buildroot/Yocto field note documented.
- Related signal: C99 course includes [[06 Reference/programming-languages/c99/embedded-linux|Embedded Linux]] and next-systems guidance.

## Key Topics

- **Build systems**: Buildroot, Yocto/OpenEmbedded, NixOS-based images where applicable.
- **Board bring-up**: bootloader, kernel, device tree, rootfs, drivers.
- **Cross-compilation**: toolchains, sysroots, SDKs, package builds.
- **Deployment**: image flashing, OTA/update strategy, rollback, logging/debug.
- **Security/maintenance**: CVE tracking, reproducible builds, signed artifacts.

## Starter Workflow

1. Start with a QEMU or vendor reference image.
2. Build minimal bootable image and serial console.
3. Add packages/services incrementally.
4. Document image version, config, boot flow, and update mechanism.

## Related

- [[06 Reference/software-development-fields/software-development-fields-index|Software Development Fields - Index]]
- [[06 Reference/programming-languages/c99/embedded-linux|C99 Embedded Linux]]
- [[06 Reference/programming-languages/c99/lessons/21-next-systems|C99 Lesson 21 - Next Systems]]
- [[06 Reference/electronics-hardware-dev/Microcontroller Development|Microcontroller Development]]
