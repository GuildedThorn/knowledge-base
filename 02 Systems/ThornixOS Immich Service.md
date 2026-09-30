---
summary: "Immich photo management on granite: Podman containers (PostgreSQL 18-vectorchord, Valkey, Immich server v3.1.0, ML), ZFS datasets on platter, Forgejo ACME cert, nginx reverse proxy."
status: active
tags: [reference, systems, thornixos, immich, photos, podman, postgresql, valkey, zfs]
private: false
---

# Immich Photo Management

## Overview

Immich on `granite` (storage host) — self-hosted photo/video backup with AI-powered search, running as Podman containers with ZFS datasets on the `platter` pool.

## Module: `modules/services/immich.nix`

**Host**: granite (172.16.25.4)

## Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    Immich Stack                         │
├──────────────┬──────────────┬──────────────┬────────────┤
│   PostgreSQL │    Valkey    │ Immich       │    ML      │
│  18-vectorchord│  (Redis)   │  Server v3.1 │  v3.1.0    │
│  127.0.0.1:5432│ 127.0.0.1:6379│ 127.0.0.1:2283│ 127.0.0.1:3003│
└──────────────┴──────────────┴──────────────┴────────────┘
         │           │           │           │
         └───────────┴───────────┴───────────┘
                         ▼
              ┌─────────────────┐
              │     Nginx       │
              │ (Forgejo cert)  │
              │  immich.*.arpa  │
              └─────────────────┘
```

## Containers

| Container | Image | Port | Volume |
|-----------|-------|------|--------|
| `immich-postgres` | `ghcr.io/immich-app/postgres:18-vectorchord0.5.3` | 5432 (host) | `/platter/ix-apps/app_mounts/immich/postgres_data` |
| `immich-redis` | `docker.io/valkey/valkey:9` | 6379 | `/var/lib/immich/redis` |
| `immich-server` | `ghcr.io/immich-app/immich-server:v3.1.0` | 2283 | `/platter/ix-apps/app_mounts/immich/data` |
| `immich-machine-learning` | `ghcr.io/immich-app/immich-machine-learning:v3.1.0` | 3003 | `/var/lib/immich/model-cache` |

**Network**: `--network=host` (all containers)

## ZFS Datasets (platter pool)

```nix
datasets = [
  "platter/ix-apps/app_mounts/immich"
  "platter/ix-apps/app_mounts/immich/data"
  "platter/ix-apps/app_mounts/immich/postgres_data"
];
```

Mounted explicitly by `immich-datasets` systemd service (oneshot, before containers) via `zfs mount`.

## Environment

`/etc/immich.env` (shared across containers):
- `DB_HOSTNAME=127.0.0.1`, `DB_PORT=5432`
- `REDIS_HOSTNAME=127.0.0.1`
- `MACHINE_LEARNING_URL=http://127.0.0.1:3003`
- `IMMICH_PORT=2283`
- `TZ=America/Chicago`
- `POSTGRES_INITDB_ARGS=--data-checksums`
- `PGDATA=/var/lib/postgresql/data`

## ZFS Dataset Mounting

`immich-datasets` oneshot service:
- Runs before all Immich containers
- After `zfs-import-platter.service` and `zfs-mount.service`
- Mounts each dataset with `zfs mount <dataset> || test "$(zfs get -H -o value mounted <dataset>)" = yes`

## Nginx + ACME

- Hostname: `immich.guildedthorn.arpa`
- **ACME cert from Forgejo**: `useACMEHost = "forgejo.guildedthorn.arpa"` (shared cert)
- Nginx reverse proxy: `proxyPass = "http://127.0.0.1:2283"`
- `client_max_body_size 50000m` (large uploads)

## Podman

```nix
virtualisation.podman.enable = true;
virtualisation.oci-containers.backend = "podman";
```

All containers use `--network=host`, `shm-size=128m` (PostgreSQL).

## ZFS Dataset Structure

```
/platter/
├── ix-apps/app_mounts/immich/              (config, model-cache)
│   ├── data/                                # uploads, thumbnails
│   └── postgres_data/                       # PostgreSQL data directory
```

## Related

- [[03 Devices/granite.md|granite]] (granite host, platter pool)
- [[02 Systems/ThornixOS Forgejo Service|Forgejo]] (shared ACME cert)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/immich.nix` (165 lines)*