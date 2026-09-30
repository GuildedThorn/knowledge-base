---
summary: "ThornixOS edge firewall host: NixOS server at 172.16.25.1 running thorn-headless with Suricata IDS, manual nftables firewall, WireGuard/OpenVPN, and hardware monitoring."
status: active
tags: [devices, thornixos, firewall, security, network]
private: false
---

# NixOS Edge Firewall

## Purpose

Primary edge router and firewall for ThornCloud, running NixOS (`thorn-headless` profile) with Suricata IDS, manual nftables firewall, WireGuard/OpenVPN, and hardware monitoring.

## Identity

- **Hostname**: `firewall.guildedthorn.arpa`
- **Management IP**: `172.16.25.1` (also serves as default gateway for 172.16.25.0/24)
- **Platform**: Dedicated hardware (Intel CPU, NixOS)
- **Role**: `edge-firewall` (production, deploy=true)
- **Class**: `server`
- **Inventory entry**: `hosts/inventory.nix` → `firewall`

## Hardware

- **CPU**: Intel (kvm-intel kernel module)
- **NICs**: Multiple Intel igb/ixgbe interfaces (WAN, LAN, OPT1, MGMT)
- **Console**: Serial console on ttyS1 @ 115200 (GRUB serial console enabled)
- **Boot**: GRUB BIOS (non-UEFI), boot disk by WWN

## NixOS Configuration

**Profile**: `thorn-headless` (base + thorn-system + lan-hosts + geoip + backup + thorn-admin + observability + audit + audit-stack)

**Key modules** (from `modules/computers/firewall.nix`):
- `services-ssh` (hardened: root key-only, sshguard)
- `services-suricata` (IDS on `wan` + `opt1` interfaces)
- `thorn.telemetry` (Alloy → Loki on soc via mTLS)
- `thorn.audit.execScope = "all"` (full auditd scope)
- `services.lldpd` (neighbor discovery on lan,opt1)
- `services.smartd`, `services.irqbalance`, `services.vnstat`
- `services.sshguard` (brute-force protection)
- `thorn.suricata.interfaces = [ "wan" "opt1" ]`
- `thorn.suricata.bpfFilter = "ip or ip6 or arp"`
- `thorn.suricata.HOME_NET = [192.168.1.0/24, 172.16.25.0/24, 10.10.10.0/24, 127.0.0.0/8]`

**Kernel**: `kvm-intel` microcode, serial console, GRUB BIOS on WWN-identified disk

## Network Interfaces

| Interface | Role | IP / Subnet | Notes |
|-----------|------|-------------|-------|
| `wan` | Public / WAN | Public IP (64.53.182.82) | Suricata monitored |
| `lan` | Internal LAN | `192.168.1.1/24` | Feeds Netgear GS308E |
| `opt1` | Services / DMZ | `172.16.25.1/24` | Feeds Cisco Catalyst 3560G, Suricata monitored |
| `mgmt` | Management | (separate) | Isolated, restricted access |
| `opt3` | VPN / ThornVPN | `10.0.8.1/24` | OpenVPN |

**No VLANs** — segmentation via physical interfaces (see [[05 Network/VLANs|VLANs]])

## Firewall (nftables)

- **Default posture**: Default-deny on WAN; explicit allow rules
- **Management**: `services.openssh` hardened (root key-only, `sshguard`, `KbdInteractiveAuthentication=false`, `PasswordAuthentication=false`, `PermitRootLogin=prohibit-password`)
- **Inter-zone rules**: Defined per-interface in host config (manual nftables via `firewall.extraCommands` in host networking.nix)
- **Suricata IDS**: af-packet on `wan` and `opt1`, EVE JSON → Loki via Alloy
- **GeoIP**: MaxMind database for Suricata/CrowdSec context

## Services

| Service | Purpose |
|---------|---------|
| `services.suricata` | Network IDS (af-packet, EVE JSON → Loki) |
| `services.openssh` | Hardened remote access (key-only, root prohibited-password) |
| `services.sshguard` | Brute-force protection |
| `services.lldpd` | LLDP neighbor discovery (lan, opt1) |
| `services.vnstat` | Traffic accounting |
| `thorn.telemetry` | Alloy → Loki (mTLS), node-exporter (9100) + comin (4243) scrape by SOC |
| `thorn.audit` | auditd + auditbeat (full exec scope) |
| `services.smartd` | Disk health |
| `services.irqbalance` | IRQ affinity |

## VPN

| VPN | Protocol | Port | Interface | Purpose |
|-----|----------|------|-----------|---------|
| WireGuard | UDP | 5405-5412 | `opt1` (mgmt) | Road-warrior for scout |
| OpenVPN | UDP4 | 1194 | `opt3` | `ThornCloud Private Network` |

**WireGuard**: Configured in `hosts/scout/wireguard.nix`, peers managed via firewall-equivalent nftables rules
**OpenVPN**: `ThornCloud Private Network` on UDP4:1194, interface `opt3`

## Monitoring & Telemetry

- **Alloy**: Ships systemd journal → Loki on `soc` via mTLS (port 3100, nginx termination)
- **node-exporter**: Port 9100, scraped by Prometheus on `soc` (firewall allows only SOC IP)
- **comin**: Port 4243, deployment metrics
- **Suricata EVE**: JSON → Loki via Alloy (`job="suricata"`)
- **node-exporter textfiles**: `/var/lib/node-exporter-textfiles/` for backup/restore metrics

## Security Hardening

- `lanzaboote` UEFI Secure Boot (if UEFI; this host uses GRUB BIOS)
- `sshguard` on SSH
- `openssh` hardening: root key-only, no passwords, no X11, no agent forwarding
- `auditd` full exec scope (`thorn.audit.execScope = "all"`)
- `suricata` IDS on perimeter interfaces
- `sshguard` for brute-force mitigation
- `nftables` manual rules (no high-level firewall abstraction)
- Serial console for out-of-band access

## Related

- [[05 Network/NixOS Edge Firewall|NixOS Edge Firewall (network policy)]]
- [[01 Maps/Devices Map|Devices Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]
- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]]

## Follow-Up Documentation

- [ ] Document exact Netgear GS308E and Cisco Catalyst 3560G switch port mappings
- [ ] Document nftables rule intent per interface (WAN, LAN, OPT1, MGMT, OPT3)
- [ ] Document DHCP scopes and static leases (if any)
- [ ] Document NAT and port-forward inventory
- [ ] Document OpenVPN client/server details (tunnel subnet, split-tunnel, certs)
- [ ] Document backup/restore procedure for firewall host