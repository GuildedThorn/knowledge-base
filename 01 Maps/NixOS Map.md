---
summary: Index for the ThornixOS/NixOS fleet, hosts, modules, secrets, and deployment notes.
status: active
tags: [nixos, systems, map]
---

# NixOS Map

Use this note as the index for the NixOS fleet: 28 hosts across desktop, infrastructure, security, and lab roles.

## NixOS Fleet

- [[02 Systems/Systems Index|Systems Index]] — parent hub for all NixOS documentation.
- [[02 Systems/NixOS - Repository Layout.md|Repository Layout]] — flake-parts + import-tree, module namespaces, composition model.
- [[02 Systems/NixOS - Flake Structure.md|Flake Structure]] — inputs (nixpkgs, home-manager, disko, sops-nix), outputs, dendritic imports.
- [[02 Systems/NixOS - Hosts Overview.md|Hosts Overview]] — all 28 hosts: role, hardware profile, deployment target.
- [[02 Systems/NixOS - Host Layout.md|Host Layout]] — per-host directory: disko, networking, secrets, home.nix, host-specific config.
- [[02 Systems/NixOS - Shared Modules.md|Shared Modules]] — hardware/, processor/, graphics/, desktop/, services/, apps/ module organization.
- [[02 Systems/NixOS - Rebuild and Host Selection.md|Rebuild & Host Selection]] — nix build, nixos-rebuild switch, dry-build, CI matrix.
- [[02 Systems/NixOS - Secrets Strategy.md|Secrets Strategy]] — sops-nix, age keys, per-host secrets.yaml, Cachix, Forge promotion.
- [[02 Systems/NixOS - Host firewall.md|Host Firewall]] — nftables modules, per-role rule sets, compose into host.
- [[02 Systems/NixOS - Internal Mail and Notifications.md|Internal Mail & Notifications]] — systemd timers, msmtp, alerting webhooks.

## Deployment Model (GitOps via comin)

- Production branch → Hydra builds → Cachix → Forge advances production → comin pulls on each host.
- Validation hosts: deployment off in inventory.nix.
- All-or-nothing fleet promotion contract.

## Complete ThornixOS Indexes

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]] — 36 hosts, service catalog, backup catalog, deployment model
- [[02 Systems/ThornixOS Services - Complete Index|ThornixOS Services Index]] — all 61 service modules
- [[02 Systems/ThornixOS Hosts - Complete Index|ThornixOS Hosts Index]] — all 31 host configurations
- [[02 Systems/ThornixOS GitOps Deployment|ThornixOS GitOps Deployment]] — Hydra → Forge → comin pipeline
- [[02 Systems/ThornixOS Secrets Strategy|ThornixOS Secrets Strategy]] — sops-nix, PKI, ACME, rotation
- [[02 Systems/ThornixOS Hardware Profiles|ThornixOS Hardware Profiles]] — 7 hardware + 2 processor + 4 graphics + 4 desktop
- [[02 Systems/ThornixOS Home Manager Services|ThornixOS Home Manager Services]] — 20 user-space modules

## Related

- [[01 Maps/Devices Map|Devices Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Improvements Map|Improvements Map]]
- [[01 Maps/Reference Map|Reference Map]]