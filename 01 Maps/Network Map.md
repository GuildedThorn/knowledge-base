---
summary: Index for network topology, segmentation, routing, DNS, VPN, and access notes.
status: active
tags: [network, map]
---

# Network Map

Use this note as the index for network infrastructure, topology, and access.

## Network

- [[05 Network/Network Index|Network Index]] — parent hub for all network documentation.
- [[05 Network/Physical Topology.md|Physical Topology]] — rack layout, patch panel, fiber/copper runs, port map.
- [[05 Network/VLANs.md|VLANs]] — segmentation: mgmt, infra, servers, iot, guest, dmz; firewall zones.
- [[05 Network/Routing.md|Routing]] — static routes, default gateways, failover, future BGP.
- [[05 Network/DNS.md|DNS]] — internal zones (lan, dmz, iot), Pi-hole + Unbound, conditional forwarding.
- [[05 Network/WireGuard - Road Warrior.md|WireGuard Road Warrior]] — remote access: peers, allowed IPs, split tunnel, MTU.
- [[05 Network/SSH Access.md|SSH Access]] — jump host, bastion, Ed25519 keys, FIDO2, ssh-agent forwarding policy.
- [[05 Network/Serial Console Setup.md|Serial Console]] — Cyclades console server, USB-serial, BIOS/UEFI access.
- [[05 Network/NixOS Edge Firewall.md|NixOS Edge Firewall]] — rule philosophy, aliases, NAT, traffic shaping, Carp HA.
- [[05 Network/Firewall - mitm.md|MITM Firewall]] — TLS inspection, certificate pinning exceptions, privacy zones.
- [[05 Network/Host & IP Inventory.md|Host & IP Inventory]] — static leases, DHCP ranges, reserved IPs, documentation.
- [[05 Network/Remote Recovery.md|Remote Recovery]] — IPMI/KVM, Redfish, serial-over-LAN, disaster access procedures.

## Related

- [[01 Maps/Devices Map|Devices Map]]
- [[01 Maps/Observability Map|Observability Map]]
- [[01 Maps/Security Map|Security Map]]
- [[01 Maps/NixOS Map|NixOS Map]]