---
summary: "systemd models services, mounts, sockets, timers, devices, and boot milestones as units with explicit dependencies and ordering."
status: active
tags: [reference, engineering, systemd, linux]
private: false
---

# systemd Units, Targets, and Dependencies

## Purpose

systemd models services, mounts, sockets, timers, devices, and boot milestones as units with explicit dependencies and ordering.

## Core Model

- Unit dependencies such as Requires, Wants, BindsTo, PartOf, Before, and After express requirement and ordering relationships.
- Targets group units into boot or operational states.
- Service Type, ExecStart, Restart, User, WorkingDirectory, environment, sandboxing, and resource controls shape runtime behavior.

## Engineering Notes

- Separate requirement from ordering: `Wants=` does not imply `After=`.
- Prefer systemd sandboxing and resource controls over custom wrapper scripts.
- Use `systemd-analyze critical-chain`, `journalctl -u`, and `systemctl show` to debug startup behavior.

## Sources

- systemd.unit manual - https://www.freedesktop.org/software/systemd/man/latest/systemd.unit.html
- systemd.service manual - https://www.freedesktop.org/software/systemd/man/latest/systemd.service.html
- systemd.special manual - https://www.freedesktop.org/software/systemd/man/latest/systemd.special.html

## Related

- [[06 Reference/engineering/linux-nix-systems/linux-nix-systems-index|Linux, Nix, and Systems - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
