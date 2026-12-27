---
summary: "Starter track for firmware and hardware testing/CI, including unit tests, HIL, and artifact signing."
status: planned
tags: [reference, software, firmware, testing, ci, hardware]
---

## Purpose

Document testing and CI practices for firmware and hardware projects.

## Current State

- No firmware/hardware test-CI field documented.
- Related signals: ThornixOS has GitOps/CI experience; C99 course emphasizes tests/debugging; electronics dev tracks are being added.

## Key Topics

- **Firmware tests**: host-side unit tests for C/C++, mocks/fakes, hardware abstraction boundaries.
- **Integration/HIL**: hardware-in-the-loop rigs, flashing automation, serial/log capture, pass/fail criteria.
- **CI**: reproducible toolchains, build matrices, artifact generation, static analysis, lint/format.
- **Release integrity**: versioning, signed artifacts, SBOM/checksums, rollback strategy.
- **Debug artifacts**: symbols, logs, crash dumps, trace captures.

## Starter Workflow

1. Separate hardware-dependent code behind testable interfaces.
2. Add host-run unit tests for core logic.
3. Automate build + flash + smoke test in CI where hardware is available.
4. Publish versioned, checksummed artifacts and test reports.

## Related

- [[06 Reference/software-development-fields/software-development-fields-index|Software Development Fields - Index]]
- [[06 Reference/electronics-hardware-dev/Embedded Debugging and Toolchains|Embedded Debugging and Toolchains]]
- [[06 Reference/programming-languages/c99/testing-and-debugging|C99 Testing and Debugging]]
- [[02 Systems/ThornixOS GitOps Deployment|ThornixOS GitOps Deployment]]
