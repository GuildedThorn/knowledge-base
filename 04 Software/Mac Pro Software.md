---
summary: "Verified software stack for the Mac Pro / Proxmox hypervisor (`mac`): Proxmox VE, Zeek, KSM, ClamAV, canary, and XFCE+i3 user profile."
status: active
tags: [software, devices, mac-pro, proxmox]
---

# Mac Pro Software

## Purpose

Installed software and configuration notes for the Mac Pro 5,1 (`mac`, `172.16.25.3`, FQDN `proxmox.guildedthorn.arpa`, hypervisor role — see [[03 Devices/Mac Pro 5,1]]).

## Verified Sources

- ThornixOS: `modules/computers/mac.nix`, `modules/services/proxmox.nix`, `hosts/mac/system.nix`, `hosts/mac/networking.nix`, `hosts/mac/disko.nix`, `hosts/mac/home.nix`
- Vault: [[02 Systems/NixOS - Host mac|Host mac]]

## System Profile & Hypervisor

- `thorn-interactive`, `desktop-xfce-i3`, `processor-intel`, `graphics-amd` (legacy AMD GPU support for Tahiti/HD 7950) (`modules/computers/mac.nix`, `hosts/mac/system.nix`).
- `services.proxmox-ve` enabled with `ipAddress = 172.16.25.3` and bridges `vmbr0`/`vmbr1`/`vmbr2`; `vmbr0` on `enp9s0` (Intel 82574L), mgmt IP `172.16.25.3/24`, gw `172.16.25.1`, DNS `172.16.25.66, 172.16.25.2, 172.16.25.1`.
- PAM package pinned to Proxmox `nixpkgs-stable`; OpenSSH `AcceptEnv` restricted to `LANG`/`LC_*`, root login `prohibit-password` with explicit keys; admin ports 22/8006 restricted to specific admin IPs.
- Additional disks mounted at `/mnt/pve/bulk` and `/mnt/pve/dumps` (nofail); system disk by WWN, systemd-boot EFI, `intel_iommu=on iommu=pt`, `kvm-intel`.

## Security, Monitoring & Backup

- Services from `modules/computers/mac.nix`: `canary`, `clamav`, `ksm`, `proxmox`, `proxmox-provisioner`, `ssh`, `zeek`.
- Zeek on `vmbr0` with local net `172.16.25.0/24`, TLS trust anchor, capture filter excluding Alloy→Loki host traffic, topology export enabled.
- KSM enabled with advisor settings; `thorn.audit.execScope = "all"`; journald/auditd retention limits; `smartd`.
- Backup at `02:00:00` for `/var/backup/proxmox` and `/mnt/pve/dumps/dump`, with pmxcfs SQLite backup + restore validation; vzdump retention tied to restic backup success.

## User Profile

- XFCE+i3 desktop rice; `firefox` (SearXNG default search), `ghostty`, `zathura`, `loom-client` (`hosts/mac/home.nix`).

## Hosted Workloads

- `websites` — production GuildedThorn.com VM (see [[02 Systems/NixOS - Host websites|Host websites]])
- `soc` — SIEM/observability VM (see [[09 Observability/SIEM and SOC - Architecture|SIEM and SOC - Architecture]])

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/Mac Pro 5,1|Mac Pro 5,1]]
- [[01 Maps/Devices Map|Devices Map]]
- [[01 Maps/NixOS Map|NixOS Map]]
