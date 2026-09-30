---
summary: "NixOS fleet management: flakes, hosts, modules, secrets, and operational procedures."
status: active
tags: [reference, systems, nixos, index]
private: false
---

# Systems Index

## Purpose

Central index for the NixOS infrastructure documentation covering 28 hosts across desktop, infrastructure, security, and lab roles.

## Collections

- [[02 Systems/NixOS - Repository Layout|NixOS - Repository Layout]] — flake-parts + import-tree structure, module option namespaces.
- [[02 Systems/NixOS - Flake Structure.md|NixOS - Flake Structure]] — inputs, outputs, and the dendritic import-tree pattern.
- [[02 Systems/NixOS - Hosts Overview|NixOS - Hosts Overview]] — all 28 hosts and their role classifications.
- [[02 Systems/NixOS - Host Layout.md|NixOS - Host Layout]] — per-host directory structure and composition.
- [[02 Systems/NixOS - Shared Modules.md|NixOS - Shared Modules]] — hardware, processor, graphics, desktop, services, apps module organization.
- [[02 Systems/NixOS - Rebuild and Host Selection.md|Rebuild & Host Selection]] — dry-build, nixos-rebuild switch, and CI/Hydra/Forge pipeline.
- [[02 Systems/NixOS - Secrets Strategy.md|Secrets Strategy]] — sops, age keys, per-host secrets.yaml, and deployment model.
- [[02 Systems/NixOS - Host firewall.md|Host Firewall]] — nftables, per-host rules, and module composition.
- [[02 Systems/NixOS - Internal Mail and Notifications.md|Internal Mail & Notifications]] — systemd timers, mail delivery, and alerting.

## Related

- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Reference Map|Reference Map]]
