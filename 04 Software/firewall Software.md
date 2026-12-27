---
summary: "Verified software stack for the NixOS edge firewall (`firewall`): nftables, Suricata, WireGuard, Unbound/Kea exporters, sshguard, health watchdogs."
status: active
tags: [software, devices, firewall, network, security]
---

# firewall Software

## Purpose

Software and configuration inventory for the edge firewall (`firewall`, `172.16.25.1`, `firewall.guildedthorn.arpa`, Netgate XG-2758 — see [[03 Devices/NixOS Edge Firewall]]).

## Verified Sources

- ThornixOS: `modules/computers/firewall.nix`, `hosts/firewall/system.nix`, `hosts/firewall/networking.nix`, `hosts/firewall/disko.nix`, `hosts/firewall/secrets.nix`, `hosts/firewall/telemetry.nix`, `hosts/firewall/health.nix`, `hosts/firewall/README.md`
- Vault: [[05 Network/NixOS Edge Firewall|NixOS Edge Firewall]], [[03 Devices/NixOS Edge Firewall|Device: NixOS Edge Firewall]]

## Base Profile & Network Stack

- `thorn-headless` with `services-ssh` + `services-suricata`; imports disko/networking/secrets/telemetry/health/system (`modules/computers/firewall.nix`).
- Kernel modules for Intel NICs (`igb`, `ixgbe`, `ahci`, `ehci_pci`, `sd_mod`, `usb_storage`), `kvm-intel`, serial console ttyS1 @ 115200, GRUB BIOS on WWN-identified disk, Intel microcode.
- Networking (`hosts/firewall/networking.nix`): nftables backend, IPv4 forwarding, strict `rp_filter`; WAN/LAN/OPT1/WG0 zones with explicit interface-allowed ports and cross-zone forward rules; NAT masquerade on `wan` for `lan`/`opt1`/`wg0`; Lure egress restriction (HTTPS/NTP to WAN only).
- WireGuard private keys/PSKs via sops with `wg0` peers (Scout, Phone, Mitospha, TR1200) wired to networkd.

## Security & Observability

- **Suricata IDS**: af-packet on `wan` and `opt1`, EVE JSON → Loki via Alloy, GeoIP/HOME_NET context — see [[02 Systems/ThornixOS Suricata IDS|Suricata IDS]].
- **SSH**: `openssh` key-only, `PermitRootLogin = prohibit-password`, `PasswordAuthentication = false`, `KbdInteractiveAuthentication = false`, `sshguard` brute-force protection.
- **Audit/telemetry**: `thorn.audit.execScope = "all"`, `thorn.telemetry` (Alloy → Loki on `soc` via mTLS), `smartd`, `irqbalance`, `vnstat`, `lldpd` on `lan`/`opt1`.
- **Health exporters** (`hosts/firewall/health.nix`): textfile metrics for DHCP leases/capacity, WireGuard latest handshakes, service/DNS/route/egress-policy watchdog checks; `unbound-exporter` on `172.16.25.1:9167`; `kea-exporter` on `172.16.25.1:9547`.

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/NixOS Edge Firewall|NixOS Edge Firewall]]
- [[05 Network/NixOS Edge Firewall|NixOS Edge Firewall (Network)]]
- [[01 Maps/Network Map|Network Map]]
