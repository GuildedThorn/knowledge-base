---
summary: "NixOS edge firewall policy: interface separation, nftables rules, Suricata IDS, WireGuard/OpenVPN, inter-zone routing, and validation procedures for the ThornCloud firewall host."
status: active
tags: [network, thornixos, firewall, security, nftables, suricata]
private: false
---

# NixOS Edge Firewall — Network Policy

## Purpose

Document firewall policy, interface separation, nftables rules, Suricata IDS, VPN exposure, inter-zone routing, and validation procedures for the ThornCloud NixOS edge firewall host (`firewall.guildedthorn.arpa`).

## Scope

Applies to the **NixOS edge firewall host** (`firewall.guildedthorn.arpa`, 172.16.25.1) running `thorn-headless` profile with Suricata IDS, manual nftables, and WireGuard/OpenVPN.

Device details: [[03 Devices/NixOS Edge Firewall|NixOS Edge Firewall (device)]]

## Interface Inventory & Trust Zones

| Interface | Zone | CIDR | Downstream | Suricata | Purpose |
|-----------|------|------|------------|----------|---------|
| `wan` | Untrusted | Public /64 | Internet | ✅ af-packet | Internet-facing |
| `lan` | Trusted | 192.168.1.0/24 | Netgear GS308E → workstations | — | User workstations |
| `opt1` | Services/DMZ | 172.16.25.0/24 | Cisco Catalyst 3560G → servers | ✅ af-packet | Production services |
| `mgmt` | Management | (isolated) | Admin access only | — | Out-of-band mgmt |
| `opt3` | VPN | 10.0.8.0/24 | OpenVPN clients | — | Legacy VPN |

**No VLANs** — segmentation via physical interfaces (see [[VLANs]])

## Firewall Policy (nftables)

### Default Posture

- **WAN**: Default-deny inbound; explicit allow only
- **LAN/OPT1/MGMT/OPT3**: Default-allow intra-zone; inter-zone requires explicit rules
- **Broadcast/multicast**: Evaluated per-interface, not broadly allowed

### Management Plane (Hardened)

- **SSH**: Key-only auth (`PermitRootLogin=prohibit-password`, `PasswordAuthentication=false`, `KbdInteractiveAuthentication=false`, `X11Forwarding=false`)
- **Root**: `prohibit-password` only (Ed25519 keys via `adminSshKeys` import)
- **sshguard**: Enabled for brute-force mitigation
- **Serial console**: GRUB serial on ttyS1 @ 115200 (out-of-band)

### Suricata IDS

- **Interfaces**: `wan`, `opt1` (af-packet mode)
- **BPF filter**: `ip or ip6 or arp`
- **HOME_NET**: `[192.168.1.0/24, 172.16.25.0/24, 10.10.10.0/24, 127.0.0.0/8]`
- **Output**: EVE JSON → Loki via Alloy (`job="suricata"`)
- **GeoIP**: MaxMind for context enrichment

### GeoIP

- MaxMind database auto-updated
- Used by Suricata and CrowdSec (on workstations) for context

## Inter-Zone Routing Rules

| From → To | Policy | Notes |
|-----------|--------|-------|
| LAN ↔ OPT1 | Explicit allow | Routed through firewall; no VLANs |
| WAN → LAN/OPT1 | Default deny | Explicit port-forwards only |
| MGMT → * | Restricted | Admin sources only (see `networking.firewall.extraCommands`) |
| VPN → Internal | Constrained | WireGuard: split-tunnel; OpenVPN: full-tunnel |

**No VLANs** — all segmentation via physical interfaces on separate NICs (see [[VLANs]])

## NAT & Port Forwards

- **Outbound NAT**: Masquerade on WAN for LAN/OPT1/OPT3
- **Inbound port forwards**: Document per-service (see follow-up)
- **1:1 NAT**: None currently
- **Reflection/hairpin**: Not configured

### Known Exposures (to document)

- [ ] Management-plane access rules for firewall web UI (N/A — no web UI) and SSH
- [ ] DNS policy per subnet
- [ ] Outbound restrictions / egress filtering
- [ ] Logging rules: noisy vs. actionable

## VPN Configuration

### WireGuard (Road Warrior)

- **Peer**: `scout` (ThinkPad T15 laptop)
- **Interface**: `opt1` (mgmt zone)
- **Ports**: UDP 5405-5412
- **Mode**: On-demand (`autostart = false`) — avoids hairpin when on LAN
- **DNS**: `10.10.10.1` (firewall over tunnel) for `.arpa` resolution
- **Keys**: Shared identity (same keys/tunnel IP `10.10.10.3/32`)
- **Config**: `hosts/scout/wireguard.nix` (client), firewall nftables (server)

### OpenVPN (Legacy)

- **Service**: `ThornCloud Private Network`
- **Protocol**: UDP4
- **Port**: 1194
- **Interface**: `opt3` (10.0.8.0/24)
- **Status**: Legacy, being replaced by WireGuard

## Validation Procedures

When changing firewall/NAT/VPN rules, verify:

1. **Management access** works from intended admin networks only
2. **Internal DNS** resolution works (`.arpa` zones)
3. **Exposed public services** reachable only on intended ports
4. **VPN clients** can reach only intended internal networks
5. **Logs** show no unexpected new deny events
6. **Suricata EVE** still flows to Loki (`job="suricata"`)
7. **Prometheus scrapes** succeed (node-exporter :9100, comin :4243)

## Change Log Template

Record for each rule change:
- Date
- Interface(s) affected
- Reason for change
- Expected user-visible effect
- Rollback path (git revert + `nixos-rebuild switch`)

## Related

- [[03 Devices/NixOS Edge Firewall|NixOS Edge Firewall (device)]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]
- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]]
- [[VLANs]]
- [[Routing]]
- [[WireGuard - Road Warrior]]
- [[SSH Access]]
- [[Remote Recovery]]