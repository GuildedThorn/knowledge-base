---
summary: "ThornixOS platform & infrastructure service modules: CI/CD (Hydra/Forge), GitOps (comin), netboot (Pixie), provisioning (Proxmox), DNS (Technitium), object storage (SeaweedFS), backup (restic), mail (Stalwart), notifications (ntfy), automation (n8n), container orchestration."
status: active
tags: [reference, systems, thornixos, platform, infrastructure, services, modules]
private: false
---

# ThornixOS Platform & Infrastructure Services

## Service Modules

| Module | Purpose | Key Options | Hosts |
|--------|---------|-------------|-------|
| `hydra-forge.nix` | Hydra CI (forge) + Forge promotion (GitOps gate) | `services.hydra.enable`, `services.forge.enable` | forge |
| `comin` (via thorn-user) | GitOps client: pulls `production` branch, activates | `services.comin.enable`, remotes, branches | all production |
| `pixie-netboot.nix` | iPXE netboot server (pixie), disko-based provisioning | `services.pixie.enable`, `disko` configs | pixie |
| `proxmox.nix` / `proxmox-provisioner.nix` / `proxmox-provisioner.sh` | Proxmox VE on mac + Terraform-like provisioner for VMs | `services.proxmox.enable`, provisioner API | mac |
| `netbox.nix` / `netbox-inventory.py` | NetBox (atlas): IPAM, DCIM, device inventory, API | `services.netbox.enable`, inventory sync | atlas |
| `technitium.nix` (resolver*) | Technitium DNS primary (resolver) + secondary (mitm) | `services.technitium.enable`, zones, API | resolver, mitm |
| `seaweedfs.nix` | S3-compatible object storage on truenas (backup target) | `services.seaweedfs.enable`, buckets, replication | truenas |
| `backup.nix` | Restic off-host backup to SeaweedFS, weekly restore tests | `thorn.backup.enable`, paths, schedules, postgresDumps | 17 hosts |
| `courier-mail.nix` / `courier-reconcile-stalwart.sh` | Stalwart mail server (courier): IMAP, SMTP, JMAP, web admin | `services.stalwart.enable`, domains, DKIM | courier |
| `herald.nix` / `herald_watchdog.py` | ntfy notification server + watchdog for delivery confirmation | `services.herald.enable`, topics, auth | herald |
| `n8n.nix` | n8n workflow automation on loom + MCP server + model gateway | `services.n8n.enable`, task runners, MCP, workflows | loom |
| `thornbot.nix` | Discord bot (ThornBot) with modular commands | `services.thornbot.enable`, token, prefix | thornbot |
| `mongodb.nix` | MongoDB for n8n (legacy), TheHive, other services | `services.mongodb.enable` | loom, casebook |
| `redis.nix` (via compose) | Redis for Greenbone, n8n queues, rate limiting | `services.redis.enable` | sieve, loom |
| `postgresql.nix` (via backup.nix) | PostgreSQL for n8n, TheHive, Velociraptor, etc. | `services.postgresql.enable`, backups | loom, casebook, hound |
| `crowdsec.nix` | Collaborative IPS on workstations | `services.crowdsec.enable` | nixos, scout |
| `ksm.nix` | Kernel Samepage Merging for Proxmox VM deduplication | `services.ksm.enable` | mac |
| `displaylink.nix` | DisplayLink evdi kernel module + manager for docks | `services.displaylink.enable` | nixos |
| `bluetooth.nix` | BlueZ, pipewire, per-host device policies | `services.bluetooth.enable` | nixos, scout |
| `fingerprint.nix` | fprintd for ThinkPad T15, libfprint | `services.fprintd.enable` | scout |
| `tablets.nix` | Wacom/Huion tablet support, input mapping | `services.tablets.enable` | nixos |
| `retroarch.nix` | RetroArch + libretro cores for gaming | `services.retroarch.enable` | nixos |
| `spicetify.nix` | Spotify CLI theme/patch injector | `programs.spicetify.enable` | nixos |
| `steam.nix` | Steam, Proton, Steam Deck integration | `programs.steam.enable` | nixos, deck |
| `sdr.nix` | HackRF, RTL-SDR, GNU Radio, SoapySDR | `services.sdr.enable` | nixos, mitm |
| `keybase.nix` | Keybase client, kbfs, git-remote-keybase | `programs.keybase.enable` | nixos |

## Module: hydra-forge.nix (Deep Dive)

**Hydra (forge)**: Builds all 28 production host closures from `main` branch.
- `hydra-eval-jobs` evaluates flake, produces jobset per host
- Results cached in **Cachix** (`guildedthorn` cache)
- Build failures block promotion

**Forge**: Custom promotion service (Go) that:
1. Polls Hydra for successful build of all production hosts
2. Verifies all required closures in Cachix
3. Fast-forwards `production` branch to `main` HEAD
4. `comin` on each host picks up new generation

**Config**: `modules/services/hydra-forge.nix` defines Hydra jobset, Forge webhook, Cachix auth.

## Module: comin (GitOps Client)

**Enabled via** `nixos.modules.thorn-user` → `services.comin.enable`
- Only on hosts with `deployment.enable = true` in inventory (28 production)
- Remote: `origin` → `https://github.com/GuildedThorn/ThornixOS.git`
- Branch: `production` (advanced by Forge)
- Desktop class → `comin.desktop.enable = true` (auto-reboot handling)
- Poll interval: 5 min, activation: `switch`

## Module: pixie-netboot.nix

**Host**: pixie (172.16.25.53)
- iPXE HTTP boot: `http://pixie.guildedthorn.arpa/boot.ipxe`
- Generates per-host iPXE scripts from disko configs
- `disko` partitioning → NixOS install via `nixos-anywhere` kexec
- API for `proxmox-provisioner` to trigger reinstalls

## Module: proxmox.nix / provisioner

**Host**: mac (Proxmox VE on Mac Pro 5,1)
- Bridges: `vmbr0` (LAN), `vmbr1` (isolated), `vmbr2` (storage)
- `proxmox-provisioner.nix`: NixOS module exposing provisioner CLI
- `proxmox-provisioner.sh`: Shell wrapper for VM lifecycle (create, start, stop, reinstall)
- Integrates with pixie for netboot reinstall
- Terraform state alternative: declarative VM specs in Nix

## Module: netbox.nix

**Host**: atlas (172.16.25.54)
- NetBox (Django + PostgreSQL + Redis)
- `netbox-inventory.py`: sync script → pulls from inventory.nix, pushes to NetBox API
- Source of truth for: devices, interfaces, IP addresses, VLANs, racks, cables
- Webhooks → Atlas updates trigger Zeek topology refresh, Prometheus target reload

## Module: technitium.nix

**Primary** (resolver): `resolver.guildedthorn.arpa` (172.16.25.66)
- Authoritative for `guildedthorn.arpa`, `guildedthorn.com` (internal view)
- DNS-over-HTTPS/TLS, DNSSEC, conditional forwarding
- API for dynamic updates (Pixie, Proxmox provisioner)

**Secondary** (mitm): `resolver2.guildedthorn.arpa` (172.16.25.2)
- AXFR from primary, serves lab subnet
- DNS-over-HTTPS for Casita/voice satellites

## Module: seaweedfs.nix

**Host**: truenas (172.16.25.4)
- S3 API on :30304, Filer on :8888
- Per-host buckets: `<host>-backup` for restic
- Replication: truenas → offsite (Wasabi/Backblaze) via rclone
- Used by: restic backups, n8n workflow artifacts, Jellyfin transcoding cache

## Module: backup.nix (Deep Dive)

**File**: `modules/services/backup.nix` (367 lines)

**Architecture**: Restic → SeaweedFS (S3) → offsite replication
- Per-host `backup-secrets.yaml` (sops) with restic password + S3 creds
- Daily backup: `*-*-* 04:00:00` (randomized ±10m)
- Quiesce: stops listed services during snapshot (databases)
- Prune: 7d/5w/6m/2y retention
- Compression: zstd max

**Weekly Restore Test** (`thorn-backup-restore-test.timer` Sun 10:00 ±4h):
1. `restic check --read-data-subset=5%`
2. Restore latest to `/run/thorn-backup-restore-test/restore`
3. Verify all `restorePaths` exist
4. If `postgresDumps` defined: restore dump → test DB → `SELECT 1`
5. Run `restoreValidationCommand` (custom)
6. Emit `thorn_backup_restore_last_success_seconds` metric

**Metrics** (node-exporter textfile):
- `thorn_backup_last_success_seconds{dataset}`
- `thorn_backup_restore_last_success_seconds{dataset}`
- Ready marker: `/var/lib/thorn-backup/<dataset>.ready`

**Backup Catalog** (`hosts/backup-catalog.nix`): 17 managed + 3 unprotected + 1 external-unverified

## Module: courier-mail.nix

**Host**: courier (172.16.25.64)
- Stalwart Mail (IMAP, SMTP, JMAP, ManageSieve)
- Web admin: `https://courier.guildedthorn.arpa/admin`
- DKIM/DMARC/SPF signing
- `courier-reconcile-stalwart.sh`: syncs domains/users from NetBox/NetBox inventory
- Dovecot LMTP for local delivery (if needed)

## Module: herald.nix

**Host**: herald (172.16.25.63)
- ntfy.sh self-hosted (WebSocket + HTTP)
- Topics per service: `alerts`, `backup`, `deploy`, `security`, `casita`
- `herald_watchdog.py`: confirms delivery, retries, dead-letter to Discord
- Auth: token per topic, read/write separation

## Module: n8n.nix (Deep Dive)

**Host**: loom (172.16.25.62)
- n8n 1.x (pinned in `packages/n8n.nix` for CVE-2024-xxxx)
- PostgreSQL 16 (local), peer auth
- Task runners: external Node.js processes (4 max concurrency)
- **MCP Server**: authenticated, exposed via nginx `/mcp-server/http`
- **Model Gateway** (`loom-model-workflows`): Python policy proxy for Casita
  - Port 5689, allow 172.16.25.2 (mitm/Casita) + 172.16.25.51 (soc)
  - Protected workflow IDs/names/tags/prefixes (personal workflows blocked)
- **Workflow Seed**: starter pack import after owner setup (timer: boot+5m, repeat 5m)
  - CAAL ESPN sports tool (pinned, credential-free)
  - ThornixOS operational workflows (inactive until reviewed)
- **Hardening**:
  - `N8N_BLOCK_ENV_ACCESS_IN_NODE=true`
  - `N8N_BLOCK_FILE_ACCESS_TO_N8N_FILES=true`
  - `N8N_RESTRICT_FILE_ACCESS_TO=/var/lib/n8n-files`
  - `NODES_EXCLUDE=["n8n-nodes-base.executeCommand"]`
  - `N8N_SSRF_PROTECTION_ENABLED=true`, allowed `*.guildedthorn.arpa`
  - DynamicUser, ProtectSystem=strict, IPAddressDeny=any (model gateway)

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]]
- [[02 Systems/ThornixOS Home Manager Services|ThornixOS Home Manager Services]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Observability Map|Observability Map]]
- [[01 Maps/Improvements Map|Improvements Map]]
- [[12 Datasets/Datasets Index|Datasets Index]]