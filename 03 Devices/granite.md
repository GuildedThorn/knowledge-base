---
summary: "`granite` host (172.16.25.4): NixOS storage host running `platter` ZFS pool, NFS exports. Services: Jellyfin, MongoDB, Immich, SeaweedFS, Media Arr stack as Podman containers. No TrueNAS."
status: active
tags: [devices, nixos, storage, zfs, nfs, platter]
private: false
---

# `granite` Host (NixOS Storage Host)

## Identity

- **Hostname**: `granite.guildedthorn.arpa`
- **IP**: `172.16.25.4`
- **Role**: `storage` (validation host, `deploy=false`, `production=false`)
- **Class**: `server`
- **NixOS profile**: `thorn-headless` + `thorn-admin` + `observability` + `audit` + `audit-stack`

## Hardware

- **CPU**: Intel (kvm-intel kernel module)
- **ZFS pool**: `platter` (8-disk, four-mirror, 7.25T)
- **Boot**: GRUB BIOS (non-UEFI), boot disk by WWN
- **Console**: Serial console on ttyS1 @ 115200

## NixOS Configuration

**Profile**: `thorn-headless` (base + thorn-system + lan-hosts + geoip + backup + thorn-admin + observability + audit + audit-stack)

**Key modules**:
- `services.zfs` — auto scrub on `platter` pool
- `services.nfs.server` — exports `/platter/media` to 172.16.25.0/24 and 192.168.1.6/32
- `thorn.telemetry` — Alloy → Loki (mTLS), node-exporter (9100), comin (4243)
- `services.smartd`, `services.irqbalance`, `services.vnstat`
- `thorn.audit.execScope = "all"` — full auditd scope

## ZFS Pool: `platter`

| Property | Value |
|---|---|
| **Size** | 7.25T |
| **Used** | 540G |
| **Free** | 6.72T |
| **Health** | ONLINE |

**Layout**: 8-disk, four-mirror vdevs

**Key datasets**:
| Dataset | Size | Purpose |
|---|---|---|
| `platter/media` | 447G | NFS export for media (mounted by `nixos` at `/mnt/media`) |
| `platter/ix-apps` | 16.8G | App infrastructure (Gitea, Jellyfin, MongoDB, SeaweedFS, Docker layers) |
| `platter/malware` | 53.6G | Sample storage |
| `platter/.system` | 2.16G | Service state |

## Services Running on `granite` (Podman containers on NixOS)

| Service | Port | Data Dir | Purpose |
|---|---|---|---|
| **Jellyfin** | 8096 (internal) | `/platter/services/jellyfin` | Media streaming |
| **MongoDB** | 27017 | `/.ix-apps/app_mounts/mongodb/data` | Database for Immich, etc. |
| **Immich** | 2283/3003 | `/platter/ix-apps/app_mounts/immich` | Photo management |
| **SeaweedFS** | 30304/8888 | `/mnt/seaweedfs/volumes` | S3-compatible object storage |
| **qBittorrent** | 8080/51413 | `/platter/downloads` | Torrent client |
| **Prowlarr** | 9696 | `/platter/services/prowlarr` | Indexer |
| **Sonarr** | 8989 | `/platter/services/sonarr` | TV automation |
| **Radarr** | 7878 | `/platter/services/radarr` | Movie automation |
| **Seerr** | 5055 | `/var/lib/seerr` | Media requests |
| **FlareSolverr** | 8191 | — | Cloudflare solver |
| **Byparr** | 8192 | — | FlareSolverr fallback |

## NFS Exports

```nix
services.nfs.server = {
  enable = true;
  exports = ''
    /platter/media 172.16.25.0/24(rw,sync,no_subtree_check) 192.168.1.6/32(rw,sync,no_subtree_check)
  '';
};
```

| Export | Path | Clients | Options |
|---|---|---|---|
| `/platter/media` | `/platter/media` | 172.16.25.0/24, 192.168.1.6/32 | `rw,sync,no_subtree_check` |

## Network

| Interface | Role | IP/Subnet |
|---|---|---|
| `enp3s0` | Management | 172.16.25.4/24 |
| Default gateway | | 172.16.25.1 |
| Nameservers | | 172.16.25.66, 172.16.25.2, 172.16.25.1 |

## Monitoring

- **Alloy** → Loki on `soc` (mTLS, port 3100)
- **node-exporter**: 9100 (scraped by Prometheus on `soc`)
- **comin**: 4243 (deployment metrics)
- **smartd** — disk health
- **vnstat** — traffic accounting

## Deployment

Planned addition: [[02 Systems/ThornixOS Live Sports Service|Live Sports]] as a separate service alongside Jellyfin. See [[07 Projects/Live Sports on granite/Deployment|deployment preparation]] for its review patch and current activation blockers; it is not listed as running.

- **Validation host**: `deploy = false`, `production = false` in inventory
- **GitOps**: `comin` pulls from `production` branch (but this host doesn't auto-deploy)
- **Manual rebuild**: `nixos-rebuild switch --flake .#granite`

## No TrueNAS

**TrueNAS is completely removed.** The ZFS pool `platter` is managed directly by NixOS. All services run as Podman containers on NixOS. No TrueNAS SCALE, no CIFS shares, no TrueNAS web UI, no TrueNAS app infrastructure.

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (SeaweedFS, Jellyfin, Media Arr)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (hardware-proxmox-guest)
- [[01 Maps/Devices Map|Devices Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Reference Map|Reference Map]]

---

*Source: `hosts/granite/` (disko.nix, networking.nix, nfs.nix, storage.nix, monitoring.nix, telemetry.nix)*
