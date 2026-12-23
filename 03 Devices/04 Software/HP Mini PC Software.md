---
summary: "Software inventory for the HP Mini PC (`mitm`): NGINX reverse proxy, disabled SearXNG, shared SSH/ClamAV/Bluetooth modules; note on missing host in current ThornixOS inventory."
status: active
tags: [software, devices, hp-mini-pc, mitm, legacy]
---

# HP Mini PC Software

## Purpose

Installed software and configuration notes for the HP Mini PC (`mitm`, `172.16.25.2`, `mitm.guildedthorn.arpa` — see [[03 Devices/HP Mini PC]]).

## Verified Sources & Caveat

- Vault: [[03 Devices/HP Mini PC]], [[02 Systems/NixOS - Host mitm|Host mitm]], [[05 Network/Firewall - mitm|MITM Firewall]]
- **Inventory caveat**: `/home/thorn/Development/ThornixOS/hosts/inventory.nix` currently has no `mitm` host (nor an HP Mini PC host), so the details below come from the vault's device/host notes and should be re-verified if the host is brought back into ThornixOS.

## Current Stack (per device/host notes)

- NixOS `26.06`, NetworkManager disabled, DNS `1.1.1.1`, open TCP/UDP ports `22`, `53`, `80`, `443`.
- Shared NixOS service modules imported: Bluetooth, ClamAV, SSH (see [[02 Systems/ThornixOS ClamAV Service|ClamAV]], [[02 Systems/ThornixOS SSH Service|SSH]]).
- `NGINX` reverse proxy:
  - `guildedthorn.com` → `https://proxmox.guildedthorn.arpa:5000`
  - `radio.guildedthorn.com` → `https://proxmox.guildedthorn.arpa:5001`
  - `searxng.guildedthorn.arpa` wired for local UWSGI socket proxying
- `SearXNG` configuration present but service disabled (`services.searx.enable = false`); commented-out MongoDB block inactive.

## Historical / Removed

- Technitium DNS and a locally-proxied Grafana instance were part of an earlier `mitm` config pass and are no longer present. Grafana now runs on `soc` (see [[09 Observability/Grafana|Grafana]]).
- The `proxmox-mitm` VM variant was removed from the repo.

## Maintenance

- Reconcile against the current ThornixOS repo before making changes; [[03 Devices/04 Software/Glance|Glance]] still monitors SearXNG as if live despite the service being disabled — see the discrepancy noted there.

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/HP Mini PC|HP Mini PC]]
- [[01 Maps/Devices Map|Devices Map]]
