---
summary: "OpenCTI threat intelligence platform on oracle host: Docker Compose stack (Redis, Elasticsearch, MinIO, RabbitMQ, OpenCTI platform, 4 workers, 5 connectors), SHA256-pinned images, first-boot secret generation, health checks, ACME cert."
status: active
tags: [reference, systems, thornixos, opencti, threat-intel, docker-compose, elasticsearch, minio, rabbitmq]
private: false
---

# OpenCTI Threat Intelligence Platform

## Overview

OpenCTI on `oracle` (threat-intelligence host, 172.16.25.60) — comprehensive threat intelligence platform via Docker Compose: OpenCTI platform + 4 workers + 5 connectors (MITRE ATT&CK, CISA KEV, ThreatFox, FIRST EPSS), backed by Redis, Elasticsearch, MinIO, RabbitMQ.

## Module: `modules/services/opencti.nix`

**Host**: oracle (172.16.25.60, threat-intelligence role, production)

## Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    OpenCTI Stack (Docker Compose)               │
├────────────┬──────────────┬────────────┬──────────┬────────────┤
│   Redis    │ Elasticsearch │   MinIO    │ RabbitMQ │  OpenCTI   │
│  8.8.0     │   8.19.16     │  latest    │  4.3-mgmt│  7.260728  │
│  3GB mem   │   6G heap     │  1G mem    │  2G mem  │  7G mem    │
└─────┬──────┴──────┬───────┴─────┬──────┴────┬──────┴─────┬──────┘
      │             │             │           │          │
      └─────────────┴─────────────┴───────────┴──────────┘
                          ▼
              ┌───────────────────────┐
              │  4 Workers (1G each)  │
              └───────────────────────┘
                          ▼
              ┌───────────────────────┐
              │   5 Connectors        │
              │ MITRE, CISA KEV,      │
              │ ThreatFox, FIRST EPSS │
              └───────────────────────┘
```

## Docker Compose Services (Pinned to SHA256)

| Service | Image | Memory | Purpose |
|---------|-------|--------|---------|
| `redis` | `redis:8.8.0` | 4GB | Cache, sessions |
| `elasticsearch` | `elasticsearch:8.19.16` | 7GB | Search, analytics |
| `minio` | `minio/minio:latest` | 1GB | Object storage (files, exports) |
| `rabbitmq` | `rabbitmq:4.3-management` | 2GB | Message queue |
| `opencti` | `opencti/platform:7.260728.0` | 7GB | Core platform |
| `worker` | `opencti/worker:7.260728.0` | 1GB ×4 | Background jobs |
| `connector-opencti` | `opencti/connector-opencti:7.260728.0` | 1GB | OpenCTI datasets |
| `connector-mitre` | `opencti/connector-mitre:7.260728.0` | 1GB | MITRE ATT&CK |
| `connector-cisa-kev` | `opencti/connector-cisa-kev:7.260728.0` | 768MB | CISA KEV |
| `connector-threatfox` | `opencti/connector-threatfox:7.260728.0` | 768MB | ThreatFox IOCs |
| `connector-first-epss` | `opencti/connector-first-epss:7.260728.0` | 768MB | FIRST EPSS scores |

All images pinned to SHA256 digests.

## Network & Volumes

- **Network**: `oracle` (bridge)
- **Volumes**: `redis-data`, `elasticsearch-data`, `minio-data`, `rabbitmq-data`

## First-Boot Secret Generation

`hound-velociraptor-bootstrap` (actually `oracle-opencti-prepare`) generates secrets on first boot:

| Secret | Path | Generated |
|--------|------|-----------|
| `MINIO_ROOT_PASSWORD` | `/var/lib/oracle/secrets.env` | 32-byte hex |
| `RABBITMQ_DEFAULT_PASS` | `/var/lib/oracle/secrets.env` | 32-byte hex |
| `OPENCTI_ADMIN_PASSWORD` | `/var/lib/oracle/secrets.env` | base64 36-char |
| `OPENCTI_ADMIN_TOKEN` | `/var/lib/oracle/secrets.env` | UUID |
| `OPENCTI_ENCRYPTION_KEY` | `/var/lib/oracle/secrets.env` | base64 32-char |
| `OPENCTI_HEALTHCHECK_ACCESS_KEY` | `/var/lib/oracle/secrets.env` | UUID |
| `CONNECTOR_*_ID` | `/var/lib/oracle/secrets.env` | UUID ×5 |

Secrets file: `/var/lib/oracle/secrets.env` (mode 0600)
Admin password file: `/var/lib/oracle/admin-initial-password` (mode 0600)

## Health Checks

- **Compose check** (build-time): `docker-compose config --quiet`
- **Health check service** (`oracle-opencti-health`): Every 5min, checks:
  - All 11 containers running
  - HTTPS `/health?health_access_key=...` returns 200
  - Internal cert `/server.pem` validity >30 days
- **Timer**: OnBootSec=10m, OnUnitActiveSec=5m

## Backup

```nix
thorn.backup = {
  enable = true;
  schedule = "*-*-* 05:30:00";
  paths = [ "/var/lib/oracle" "/var/lib/docker/volumes" ];
  quiesceServices = [ "oracle-opencti.service" ];
  restorePaths = [ "/var/lib/oracle/secrets.env" ];
};
```

Quiesces the stack during backup, restores secrets.

## Nginx + ACME

- Hostname: `oracle.guildedthorn.arpa`
- ACME via thorncloud-acme (Anvil step-ca)
- Nginx reverse proxy: `proxyPass = "http://127.0.0.1:8080"`
- Allowed networks: 127.0.0.1, ::1, 172.16.25.0/24, 192.168.1.0/24, 10.10.10.0/24
- Returns 503 until `admin-secured` marker exists (admin bootstrapped)
- `proxy_buffering off`, `proxy_read_timeout 600s`

## Kernel Tuning

```nix
boot.kernel.sysctl."vm.max_map_count" = 1048575;  # for Elasticsearch
```

## Docker

```nix
virtualisation.docker = {
  enable = true;
  enableOnBoot = true;
  daemon.settings = {
    "live-restore" = true;
    "log-driver" = "journald";
    "userland-proxy" = false;
  };
};
```

## Admin Commands

| Command | Purpose |
|---------|---------|
| `oracle-admin-password` | Show initial admin password (root) |
| `oracle-compose` | docker-compose wrapper (requires root) |
| `oracle-opencti-health` | Manual health check |

## Connectors Detail

| Connector | Schedule | Scope | Confidence |
|-----------|----------|-------|------------|
| `connector-opencti` | 7 days | marking-definition, identity, location | 100 |
| `connector-mitre` | 7 days | mitre | 75 |
| `connector-cisa-kev` | 1 day (P1D) | cisa | 100 |
| `connector-threatfox` | 1 hour (PT1H) | ThreatFox | 80 |
| `connector-first-epss` | Auto | vulnerability | 100 |

## Kernel Requirement

```nix
assert pkgs.stdenv.hostPlatform.system == "x86_64-linux";
```

Only linux/amd64 images pinned.

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (oracle role)
- [[11 Security/Threat Intel/threat-intel-index|Threat Intel Index]]
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Network Map|Network Map]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]

---

*Source: `modules/services/opencti.nix` (436 lines) + `modules/services/oracle-compose.yaml` (282 lines)*