---
summary: "Media automation stack on granite: qBittorrent, Prowlarr, Sonarr, Radarr, Seerr, FlareSolverr (native), Byparr (container), shared platter storage, media group, Forgejo ACME cert."
status: active
tags: [reference, systems, thornixos, media, arr, qbittorrent, prowlarr, sonarr, radarr, seerr, flaresolverr]
private: false
---

# Media Automation Stack (*arr)

## Overview

Complete media automation on `granite` (storage host): qBittorrent + Prowlarr + Sonarr + Radarr + Seerr + FlareSolverr + Byparr, all on `platter` ZFS pool, shared `media` group, behind nginx with Forgejo's ACME certificate.

## Module: `modules/services/media-arr.nix`

**Host**: granite (172.16.25.4)

## Services

| Service | Hostname | Port | Data Dir | User |
|---------|----------|------|----------|------|
| **qBittorrent** | qbittorrent.guildedthorn.arpa | 8080 (UI), 51413 (torrent) | `/platter/services/qbittorrent` | qbittorrent |
| **Prowlarr** | prowlarr.guildedthorn.arpa | 9696 | `/platter/services/prowlarr` | prowlarr |
| **Sonarr** | sonarr.guildedthorn.arpa | 8989 | `/platter/services/sonarr` | sonarr |
| **Radarr** | radarr.guildedthorn.arpa | 7878 | `/platter/services/radarr` | radarr |
| **Seerr** | seerr.guildedthorn.arpa | 5055 | `/var/lib/seerr` | seerr |
| **FlareSolverr** | (internal) | 8191 | — | — |
| **Byparr** | (container) | 8192 | — | — |

## Storage (platter ZFS pool)

```nix
downloadRoot = "/platter/downloads";
mediaRoot = "/platter/media";
```

**Directory Structure** (created via `systemd.tmpfiles.rules`):
```
/platter/downloads/                    2770 root:media
├── incomplete/                        2770
├── complete/                          2770
│   ├── sonarr/                        2770
│   └── radarr/                        2770
/platter/media/                        2770 root:media
/platter/services/qbittorrent/         0750 qbittorrent:media
/platter/services/sonarr/              0750 sonarr:media
/platter/services/radarr/              0750 radarr:media
/platter/services/prowlarr/            0750 prowlarr:media
```

**Permissions**: `media` group (GID 2770), UMask `0007` for qBittorrent/Sonarr/Radarr.

## Service Configuration

### qBittorrent
- WebUI: 8080, Torrenting: 51413 (firewall allowed)
- Profile: `/platter/services/qbittorrent`
- Save paths: `complete/`, `incomplete/`

### Sonarr / Radarr
- Data dirs: `/platter/services/sonarr`, `/platter/services/radarr`
- UMask `0007` for shared media group access
- OpenFirewall = false (behind nginx)

### Prowlarr
- User: `prowlarr` (system user, home `/platter/services/prowlarr`, group `media`)
- DynamicUser forced false, explicit user/group

### Seerr
- Config: `/var/lib/seerr` (native filesystem, not platter — avoids mount ordering)
- Port 5055
- Systemd: `ProtectSystem=full`, `StateDirectory=seerr`

### FlareSolverr (native)
- Port 8191, local only
- HTTP automation for Cloudflare challenges (Prowlarr indexer)

### Byparr (Podman container)
```nix
virtualisation.oci-containers.containers.byparr = {
  image = "ghcr.io/thephaseless/byparr:latest";
  ports = [ "127.0.0.1:8192:8191" ];
  environment = { HOST="0.0.0.0"; PORT="8191"; BROWSER_LOCALE="en-US"; };
  extraOptions = [ "--shm-size=512m" ];
};
```
- FlareSolverr-compatible API on separate port (8192)
- Prowlarr can test without removing existing fallback

## Media Group & Permissions

```nix
users.groups.media = { };
users.users.prowlarr = { isSystemUser=true; group="media"; home="/platter/services/prowlarr"; };
# ... sonarr, radarr, qbittorrent users also in media group

systemd.services.<service>.serviceConfig.UMask = lib.mkForce "0007";
```

Shared `media` group (GID 2770) with UMask `0007` allows all *arr services to read/write each other's files on platter.

## Nginx + ACME (Forgejo Cert)

All services behind nginx reverse proxy using **Forgejo's shared ACME cert**:

```nix
useACMEHost = "forgejo.guildedthorn.arpa";
```

| Service | Location |
|---------|----------|
| qBittorrent | `qbittorrent.guildedthorn.arpa` → 127.0.0.1:8080 |
| Sonarr | `sonarr.guildedthorn.arpa` → 127.0.0.1:8989 |
| Prowlarr | `prowlarr.guildedthorn.arpa` → 127.0.0.1:9696 |
| Seerr | `seerr.guildedthorn.arpa` → 127.0.0.1:5055 |
| Radarr | `radarr.guildedthorn.arpa` → 127.0.0.1:7878 |

All `forceSSL=true`, `forceSSL=true`, `client_max_body_size` not limited.

## Network

- **Firewall**: Only port 51413 (qBittorrent torrenting) allowed
- All web UIs behind nginx (80/443)
- No direct external access to service ports

## Flow

```
User → Nginx (TLS, Forgejo cert) → *arr service (loopback)
                    │
                    ▼
            platter ZFS pool (downloads/media)
                    │
                    ▼
            Jellyfin reads from /platter/media
```

## Related

- [[03 Devices/granite.md|granite]] (granite, platter pool)
- [[02 Systems/ThornixOS Jellyfin Service|Jellyfin]] (consumes media)
- [[02 Systems/ThornixOS Forgejo Service|Forgejo]] (shared ACME cert)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/media-arr.nix` (171 lines)*