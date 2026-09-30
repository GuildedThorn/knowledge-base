---
summary: "MongoDB on granite: Podman container (MongoDB 8.3.9), `platter` ZFS dataset for data, host networking on 172.16.25.4:27017, auth enabled."
status: active
tags: [reference, systems, thornixos, mongodb, podman, database, truenas]
private: false
---

# MongoDB on Granite

## Overview

MongoDB 8.3.9 on `granite` (storage host) — runs as Podman container with data on `platter` ZFS dataset, host networking for database access.

## Module: `modules/services/mongodb.nix`

**Host**: granite (172.16.25.4)

## Container

```nix
virtualisation.podman.enable = true;
virtualisation.oci-containers.backend = "podman";

virtualisation.oci-containers.containers.mongodb = {
  image = "docker.io/library/mongo:8.3.9";
  user = "568:568";  # mongodb user
  ports = [ "172.16.25.4:27017:27017" ];  # host networking
  volumes = [
    "/.ix-apps/app_mounts/mongodb/data:/data/db"
  ];
  environmentFiles = [ "/etc/mongodb.env" ];
  cmd = [ "--bind_ip_all" "--auth" ];
};
```

## Key Details

| Setting | Value |
|---------|-------|
| **Image** | `mongo:8.3.9` (pinned) |
| **User** | `568:568` (mongodb UID/GID) |
| **Port** | 27017 on 172.16.25.4 (host networking) |
| **Data** | `/.ix-apps/app_mounts/mongodb/data` → `platter` ZFS dataset |
| **Auth** | `--auth` enabled |
| **Config** | `/etc/mongodb.env` (environment file) |
| **Cmd** | `--bind_ip_all --auth` |

## Networking

- **Host networking** (`--network=host` equivalent via `ports = [ "172.16.25.4:27017:27017" ]`)
- Binds to `172.16.25.4:27017` (management subnet)
- Firewall allows 27017: `networking.firewall.allowedTCPPorts = [ 27017 ]`

## Data Persistence

- Volume: `/.ix-apps/app_mounts/mongodb/data` → `/data/db` in container
- Backed by `platter` ZFS dataset (checksummed, replicated)
- UID/GID 568 matches container mongodb user

## Authentication

- `--auth` enabled → requires authentication
- Credentials managed via `/etc/mongodb.env` (environment file)
- SCRAM-SHA-256 (default for MongoDB 8.x)

## Firewall

```nix
networking.firewall.allowedTCPPorts = [ 27017 ];
```

Only accessible from management subnet (172.16.25.0/24) via firewall rules on other hosts.

## Podman

```nix
virtualisation.podman.enable = true;
virtualisation.oci-containers.backend = "podman";
```

Container runs as user 568 (mongodb), rootless podman.

## Related

- [[03 Devices/granite.md|granite]] (granite host, ZFS datasets)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/mongodb.nix` (34 lines)*