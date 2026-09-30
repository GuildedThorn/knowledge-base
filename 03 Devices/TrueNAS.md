---
summary: "TrueNAS has been completely removed. The `granite` host (172.16.25.4) now runs NixOS directly managing the `platter` ZFS pool, NFS exports, and all services as Podman containers."
status: active
tags: [devices, truenas, storage, nas, zfs, jellyfin, samba, removed]
private: false
---

# TrueNAS — REMOVED

## Status

**TrueNAS SCALE has been completely removed.** The `granite` host (172.16.25.4) now runs NixOS directly managing the `platter` ZFS pool.

## What Changed

| Before (TrueNAS) | After (NixOS on `granite`) |
|---|---|
| TrueNAS SCALE 25.10.4 | NixOS (`thorn-headless` profile) |
| TrueNAS web UI (`truenas.guildedthorn.arpa`) | Removed |
| CIFS media share (`//172.16.25.4/media`) | NFS export (`/platter/media`) |
| TrueNAS app infrastructure (`platter/ix-apps`) | Podman containers on NixOS |
| TrueNAS CIFS/NFS | NixOS `services.nfs.server` |

## Current State (on `granite` host)

- **ZFS pool**: `platter` (7.25T, 8-disk four-mirror) managed directly by NixOS
- **NFS export**: `/platter/media` → 172.16.25.0/24 and 192.168.1.6/32
- **Services** (Podman containers on NixOS):
  - Jellyfin (media streaming)
  - MongoDB (database)
  - Immich (photo management)
  - SeaweedFS (S3 object storage)
  - qBittorrent, Prowlarr, Sonarr, Radarr, Seerr (Media Arr stack)
  - FlareSolverr, Byparr

## Removed Components

| Component | Status |
|---|---|
| TrueNAS SCALE OS | ✅ Removed |
| TrueNAS web UI (`truenas.guildedthorn.arpa`) | ✅ Removed |
| CIFS/SMB shares | ✅ Replaced by NFS |
| TrueNAS app infrastructure (`platter/ix-apps`) | ✅ Replaced by Podman |
| TrueNAC CIFS share (`//172.16.25.4/media`) | ✅ Replaced by NFS `/platter/media` |
| TrueNAS app mounts (`platter/ix-apps/...`) | ✅ Replaced by Podman volumes |

## Related

- [[03 Devices/granite.md|granite host (NixOS)]]
- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[08 Improvements/Backup and DR Strategy|Backup and DR Strategy]] (SPOF discussion)

---

*TrueNAS SCALE 25.10.4 was removed. The `granite` host now runs NixOS directly.*