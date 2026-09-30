---
summary: "Jellyfin media server on granite: NixOS module, platter dataset, legacy path symlinks for TrueNAS migration, Forgejo ACME cert, nginx reverse proxy."
status: active
tags: [reference, systems, thornixos, jellyfin, media, streaming, trueNAS]
private: false
---

# Jellyfin Media Server

## Overview

Jellyfin on `granite` (storage host) — media streaming server, migrated from TrueNAS, data on `platter` ZFS dataset with legacy path symlinks for database compatibility.

## Module: `modules/services/jellyfin.nix`

**Host**: granite (172.16.25.4)

## Configuration

```nix
services.jellyfin = {
  enable = true;
  dataDir = "/platter/services/jellyfin";
  cacheDir = "/platter/services/jellyfin/cache";
  openFirewall = false;
};
```

**User/Group**: `jellyfin` user added to `media` group for shared access.

## Data Paths

| Path | Purpose |
|------|---------|
| `/platter/services/jellyfin` | Config, metadata, database |
| `/platter/services/jellyfin/cache` | Transcoding cache |
| `/platter/media/Movies` | Movies library (symlinked from `/mnt/movies`) |
| `/platter/media/Anime` | Anime library (symlinked from `/mnt/anime`) |
| `/platter/media/Shows` | TV shows library (symlinked from `/mnt/shows`) |
| `/platter/media/Music` | Music library (symlinked from `/mnt/music`) |

## Legacy Path Symlinks (TrueNAS Migration)

```nix
systemd.tmpfiles.rules = [
  "L+ /config - - - - /platter/services/jellyfin"
  "L+ /mnt/movies - - - - /platter/media/Movies"
  "L+ /mnt/anime - - - - /platter/media/Anime"
  "L+ /mnt/shows - - - - /platter/media/Shows"
  "L+ /mnt/music - - - - /platter/media/Music"
];
```

The imported TrueNAS database references paths like `/config/metadata/...` and `/mnt/movies`. Symlinks preserve database validity without re-scanning.

## Nginx + ACME

- Hostname: `jellyfin.guildedthorn.arpa`
- **ACME from Forgejo**: `useACMEHost = "forgejo.guildedthorn.arpa"` (shared cert)
- Reverse proxy: `proxyPass = "http://127.0.0.1:8096"`
- `client_max_body_size 128m`

## Network

- Firewall: 80/443 allowed
- Jellyfin listens on 127.0.0.1:8096
- No direct external access

## Media Group

```nix
users.users.jellyfin.extraGroups = [ "media" ];
systemd.services.jellyfin.serviceConfig.SupplementaryGroups = [ "media" ];
```

Shared with *arr stack via `media` group (GID 2770 on platter datasets).

## Related

- [[03 Devices/granite.md|granite]] (granite host, platter pool)
- [[02 Systems/ThornixOS Forgejo Service|Forgejo]] (shared ACME cert)
- [[02 Systems/ThornixOS Media Arr Stack|Media Arr Stack]] (shared media group)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/jellyfin.nix` (71 lines)*