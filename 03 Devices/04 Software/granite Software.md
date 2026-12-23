---
summary: "Verified software stack for `granite` (172.16.25.4): ZFS `platter`, NFS, Forgejo, Jellyfin, Immich, SeaweedFS, MongoDB, Media *arr, Harmonia Nix cache, Kiwix wiki."
status: active
tags: [software, devices, granite, zfs, podman]
---

# granite Software

## Purpose

Software and service inventory for `granite` (`172.16.25.4`, `granite.guildedthorn.arpa`, storage role — see [[03 Devices/granite]]).

## Verified Sources

- ThornixOS: `modules/computers/granite.nix`, `hosts/granite/storage.nix`, `hosts/granite/nfs.nix`, `hosts/granite/monitoring.nix`, `hosts/granite/telemetry.nix`, `hosts/granite/backup.nix`, `hosts/granite/<service>/default.nix`
- Vault: [[03 Devices/granite|granite]], [[05 Network/Host & IP Inventory|Host & IP Inventory]]

## Base Profile & Storage Stack

- `thorn-headless` + `services-ssh`; imports service stacks for forgejo, reposilite, jellyfin, seaweedfs, mongodb, immich, media-arr, musicgrabber, live-sports, wiki, reference, maps, rfc-viewer, nixos-docs, nix-cache, plus thorncloud-acme, hardware-nixos, disko/networking/nfs/storage/monitoring/telemetry, secrets, backup (`modules/computers/granite.nix`).
- Kernel pinned to `linuxPackages_7_2` for ZFS/OpenZFS compatibility; `platter` ZFS pool imported via `boot.zfs.extraPools`, ZFS autoscrub enabled; GRUB EFI removable, `hostId = 708ee474`, static `172.16.25.4/24` on `enp3s0`, DNS `172.16.25.66/.2/.1` (`hosts/granite/storage.nix`, `networking.nix`).
- NFS server exports `/platter/media` to `172.16.25.0/24` and `192.168.1.6/32` (TCP 2049).
- `smartd` + ZED events; telemetry (Alloy → Loki, node-exporter 9100, comin 4243); `thorn.audit.execScope = "all"`.
- Backup at `04:15:00` snapshots Jellyfin + SeaweedFS metadata dirs (excludes cache/logs), quiesces `jellyfin.service`, validates Jellyfin SQLite DB on restore (`hosts/granite/backup.nix`).

## Hosted Applications & Containers

| Software | Deployment / Endpoint | Notes |
|---|---|---|
| **Forgejo** | `localhost:3000` behind nginx/ACME (`forgejo.guildedthorn.arpa`) | SQLite, SSH disabled, registration disabled, SMTP mailer |
| **Jellyfin** | nginx → `127.0.0.1:8096` | data/cache on `platter`, media path symlinks |
| **Immich** | Podman OCI (postgres/redis/server/machine-learning), host network | ZFS dataset mount unit, nginx proxy |
| **SeaweedFS** | master/volume/filer/s3 | S3-compatible object storage on `platter` |
| **MongoDB** | `27017` | `/.ix-apps/app_mounts/mongodb/data` |
| **Media *arr** | qBittorrent, Prowlarr, Sonarr, Radarr, Seerr, FlareSolverr, Byparr | Media automation stack |
| **Harmonia Nix cache** | local Nix cache + populate service | dedicated `platter` store |
| **Kiwix wiki** | port `8082`, restricted to MITM | offline wiki server |

See also [[02 Systems/ThornixOS Forgejo Service|Forgejo]], [[02 Systems/ThornixOS Jellyfin Service|Jellyfin]], [[02 Systems/ThornixOS Immich Service|Immich]], [[02 Systems/ThornixOS SeaweedFS Service|SeaweedFS]], [[02 Systems/ThornixOS Media Arr Stack|Media *arr Stack]].

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/granite|granite]]
- [[01 Maps/NixOS Map|NixOS Map]]
