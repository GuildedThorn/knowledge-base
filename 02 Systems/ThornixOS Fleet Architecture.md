---
summary: "36-host NixOS fleet with GitOps deployment, typed inventory, and service catalog — roles span PKI, inventory, IR, mail, personal info, edge firewall, CI, storage, notifications, endpoint response, identity, deception, automation, hypervisor, lab, DNS, workstation, threat intel, provisioning, templates, SIEM, password manager, capture card, web, discord bot, voice satellites."
status: active
tags: [reference, systems, thornixos, fleet, architecture, nixos]
private: false
---

# ThornixOS Fleet Architecture

## Overview

36 hosts managed from a single flake with **flake-parts + import-tree** (dendritic pattern). The authoritative fleet membership lives in `hosts/inventory.nix` — consumers (CI, monitoring, deployment) derive everything from this single source.

**Branch strategy**: `production` branch only. Hydra builds every production host closure; Forge advances `production` only after the complete production job set passes and required closures are available in Cachix. Validation hosts have `deploy = false` in inventory.

## Host Inventory (from `hosts/inventory.nix`)

| Host | Address | FQDN | Role | Class | Deploy | Monitoring |
|------|---------|------|------|-------|--------|------------|
| anvil | 172.16.25.55 | anvil.guildedthorn.arpa | pki | server | production | scrape + journal + canary |
| atlas | 172.16.25.54 | atlas.guildedthorn.arpa | inventory | server | production | scrape + journal + canary |
| casebook | 172.16.25.59 | casebook.guildedthorn.arpa | incident-response | server | production | scrape + journal + canary |
| courier | 172.16.25.64 | courier.guildedthorn.arpa | mail | server | production | scrape + journal + canary |
| codex | 172.16.25.67 | codex.guildedthorn.arpa | personal-information | server | production | scrape |
| deck | 172.16.25.26 | deck.guildedthorn.arpa | gaming-voice-satellite | handheld | false | scrape |
| firewall | 172.16.25.1 | firewall.guildedthorn.arpa | edge-firewall | server | production | scrape + journal |
| forge | 172.16.25.61 | forge.guildedthorn.arpa | continuous-integration | server | production | scrape + journal + canary |
| granite | 172.16.25.4 | granite.guildedthorn.arpa | storage | server | false | scrape + journal |
| herald | 172.16.25.63 | herald.guildedthorn.arpa | notifications | server | production | scrape + journal + canary |
| hound | 172.16.25.57 | hound.guildedthorn.arpa | endpoint-response | server | production | scrape + journal + canary |
| identity | 172.16.25.52 | identity.guildedthorn.arpa | identity | server | production | scrape |
| lure | 172.16.25.58 | lure.guildedthorn.arpa | deception | server | production | scrape + journal + canary |
| loom | 172.16.25.62 | loom.guildedthorn.arpa | automation | server | production | scrape + journal + canary |
| mac | 172.16.25.3 | proxmox.guildedthorn.arpa | hypervisor | server | production | scrape + journal + canary |
| mitm | 172.16.25.2 | mitm.guildedthorn.arpa | lab | server | production | scrape |
| nixos | 192.168.1.6 | nixos.guildedthorn.arpa | workstation | workstation | production | scrape + journal |
| oracle | 172.16.25.60 | oracle.guildedthorn.arpa | threat-intelligence | server | production | scrape + journal + canary |
| pixie | 172.16.25.53 | pixie.guildedthorn.arpa | provisioning | server | production | scrape |
| proxmox-guest | — | — | proxmox-template | template | false | — |
| resolver | 172.16.25.66 | resolver.guildedthorn.arpa | dns | server | production | scrape |
| scout | — | scout.guildedthorn.arpa | roaming-workstation | laptop | production | push + journal |
| sieve | 172.16.25.56 | sieve.guildedthorn.arpa | vulnerability-scanner | server | production | scrape + journal + canary |
| soc | 172.16.25.51 | soc.guildedthorn.arpa | siem | server | production | scrape + journal + canary |
| vmware-guest | — | — | vmware-template | template | false | — |
| vmware-test | — | — | vmware-test | test | false | — |
| voice-office | — | voice-office.guildedthorn.arpa | voice-satellite | satellite | false | — |
| vault | 172.16.25.65 | vault.guildedthorn.arpa | password-manager | server | production | scrape + journal + canary |
| viewfinder | 172.16.25.103 | viewfinder.guildedthorn.arpa | capture-card | workstation | false | disabled |
| websites | 172.16.25.50 | websites.guildedthorn.arpa | web | server | production | scrape + journal + canary |
| thornbot | 172.16.25.68 | thornbot.guildedthorn.arpa | discord-bot | server | production | scrape + journal |

**Classes**: `server` (22), `workstation` (2), `handheld` (1), `laptop` (1), `satellite` (1), `template` (2), `test` (1)

**Production hosts**: 28 (deploy=true, production=true)
**Validation/non-production**: 8 (deploy=false or production=false)

## Module Composition Profiles (from `modules/core/thorn-core.nix`)

```
thorn-system-core   → base + thorn-system + lan-hosts + geoip + backup
thorn-headless      → thorn-system-core + thorn-admin + observability + audit + audit-stack
thorn-interactive   → thorn-headless + home-manager-base + thorn-user
thorn-core (compat) → thorn-interactive
```

Every production host starts with `thorn-interactive` (or `thorn-headless` for headless servers) and layers additional modules per role.

## Service Catalog (from `hosts/service-catalog.nix`)

46 services across the fleet, each with probe URL, launch URL, icon, and aliases for Casita/Home Assistant integration:

- **Core infra**: Anvil (PKI/ACME), Atlas (NetBox), Forge (Hydra CI), Pixie (netboot), Resolver (Technitium DNS)
- **Security**: Sieve (Greenbone), Hound (Velociraptor), Identity (Authentik), Lure (OpenCanary), Vault (Vaultwarden), Casebook (TheHive)
- **Observability**: SOC (Grafana/Loki/Prometheus), Loki, Prometheus
- **Comms**: Courier (Stalwart), Herald (ntfy), ThornBot (Discord)
- **Automation**: Loom (n8n), Hashtopolis (distributed cracking)
- **Storage**: SeaweedFS (on `granite` host, `platter` ZFS pool)
- **Media**: ThornFlix (Jellyfin), Owncast
- **Personal**: Codex (SearXNG/Miniflux/RSS-Bridge), Deck Voice/Ollama/Kokoro (voice satellites)
- **Web**: GuildedThorn.com, Owncast
- **Hypervisor**: Proxmox (on mac)

## Backup Catalog (from `hosts/backup-catalog.nix`)

17 managed backup datasets with off-host restic to SeaweedFS on `granite` host (`platter` pool), weekly application-aware restore tests, Prometheus metrics (`thorn_backup_last_success_seconds`, `thorn_backup_restore_last_success_seconds`).

**Protected (off-host restic)**: anvil, atlas, casebook, courier, forge, herald, hound, identity, loom, proxmox, home-assistant, oracle, sieve, websites, soc (prometheus+loki)

**Unprotected**: codex (miniflux/searxng), vault (vaultwarden), resolver (technitium)

**External-unverified**: truenas (jellyfin, seaweedfs)

## Deployment Model (GitOps via comin)

1. Push to `main` → Hydra builds all 28 production host closures
2. All closures must pass and land in Cachix
3. Forge merges `main` → `production` branch
4. Each production host runs `comin` against `production` branch
5. `comin` pulls, evaluates, and activates the new generation

Validation hosts (`deploy = false`) never auto-deploy; they're test beds.

## Key Infrastructure Services

| Service | Host | Purpose |
|---------|------|---------|
| step-ca (PKI) | anvil | Certificate authority, ACME for fleet |
| NetBox | atlas | IPAM, device inventory, circuit tracking |
| TheHive | casebook | Incident response case management |
| Stalwart | courier | Mail server (IMAP/SMTP) |
| Hydra | forge | CI/CD, builds all host closures |
| ntfy | herald | Push notifications |
| Velociraptor | hound | Endpoint detection & response |
| Authentik | identity | SSO, OIDC, LDAP proxy |
| OpenCanary | lure | Honeypot/deception sensor |
| n8n | loom | Workflow automation, MCP server |
| Greenbone | sieve | Vulnerability scanning (OpenVAS) |
| Grafana/Loki/Prometheus | soc | SIEM, logs, metrics, alerting |
| Vaultwarden | vault | Password manager |
| Technitium | resolver | Authoritative DNS (primary + secondary) |
| Jellyfin | truenas | Media streaming |
| SeaweedFS | truenas | S3-compatible object storage (backup target) |

## Network Topology

- **Management subnet**: 172.16.25.0/24 (VLAN for infra)
- **Workstation subnet**: 192.168.1.0/24
- **Edge firewall**: 172.16.25.1 (NixOS edge firewall on dedicated hardware)
- **Internal DNS**: resolver.guildedthorn.arpa (Technitium primary) + resolver2.guildedthorn.arpa (secondary on mitm)
- **PKI domain**: guildedthorn.arpa (internal), guildedthorn.com (public)

## Hardware Profiles

| Profile | Hosts | Key Characteristics |
|---------|-------|---------------------|
| nixos (workstation) | nixos, viewfinder | Hyprland, AMD GPU, multi-monitor incl. CRT, 2×NVMe, lanzaboote UEFI |
| mac (hypervisor) | mac | Mac Pro 5,1, Proxmox VE, bridges vmbr0/vmbr1/vmbr2, Intel 82574L NICs |
| scout (laptop) | scout | Roaming workstation, push-mode monitoring, WireGuard |
| mitm (lab) | mitm | Lab host, Casita HA, Hashtopolis, DNS secondary |
| deck (handheld) | deck | Steam Deck, voice satellite, Ollama, Kokoro TTS |
| soc (server) | soc | SIEM stack, 2-vCPU Loki/Prometheus/Grafana |
| pixie (server) | pixie | iPXE netboot, disko-based provisioning |
| vmware-guest / vmware-test (templates) | — | Proxmox/VMware VM templates |

## Security Hardening (Baseline)

- **lanzaboote** UEFI Secure Boot on all x86_64 workstations/servers
- **sops-nix** for all secrets (age-encrypted, per-host keys)
- **comin** GitOps with Cachix binary cache
- **CrowdSec** on workstations
- **Velociraptor** endpoint agents on servers
- **Hardened kernel params**: unprivileged userns, inotify limits
- **systemd hardening**: ProtectSystem=strict, NoNewPrivileges, DynamicUser, MemoryDenyWriteExecute, etc.
- **Firewall**: nftables with explicit allow-lists, SOC-only metrics scrape
- **SSH**: Ed25519 keys, FIDO2, jump host pattern, PAM U2F for sudo

## Secret Management

- **sops-nix** with age encryption
- Per-host `secrets.yaml` in `hosts/<host>/`
- Shared secrets in `hosts/shared/` (telemetry writer key, backup S3 creds)
- Fleet writer certificate: `certs/telemetry-writer.crt` signed by ThornCloud_CA
- Restic passwords, S3 credentials, service passwords never touch Nix store

## Observability Stack

- **Alloy** (Grafana Agent successor) on every fleet host → ships journals to Loki on soc via mTLS
- **Loki** on soc (loopback + nginx mTLS termination on :3100)
- **Prometheus** on soc scrapes node-exporter (9100) and comin (4243) from fleet — firewall rules restrict to SOC IP only
- **Grafana** on soc (:3000) for dashboards, alerting, Explore
- **Node exporter textfile directory**: `/var/lib/node-exporter-textfiles` for backup/restore metrics, Zeek runtime metrics
- **Weekly restore tests**: `thorn-backup-restore-test.timer` validates backup integrity + application-aware restores

## Related

- [[02 Systems/Systems Index|Systems Index]]
- [[02 Systems/NixOS - Repository Layout|Repository Layout]]
- [[02 Systems/NixOS - Flake Structure|Flake Structure]]
- [[02 Systems/NixOS - Hosts Overview|Hosts Overview]]
- [[02 Systems/NixOS - Host Layout|Host Layout]]
- [[02 Systems/NixOS - Shared Modules|Shared Modules]]
- [[02 Systems/NixOS - Rebuild and Host Selection|Rebuild & Host Selection]]
- [[02 Systems/NixOS - Secrets Strategy|Secrets Strategy]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Observability Map|Observability Map]]
- [[11 Security/threat-intel/threat-intel-index.md|Threat Intel Index]]