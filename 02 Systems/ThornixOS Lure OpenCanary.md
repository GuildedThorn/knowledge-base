---
summary: "Lure (OpenCanary) deception sensor on lure host: Docker container (thinkst/opencanary:0.9.8), host network, read-only rootfs, comprehensive service emulation (FTP, HTTP, SSH, MySQL, RDP, etc.), self-signed TLS, health API on port 9101."
status: active
tags: [reference, systems, thornixos, lure, opencanary, deception, honeypot, docker]
private: false
---

# Lure (OpenCanary) Deception Sensor

## Overview

Lure on `lure` host (172.16.25.58, deception role) — OpenCanary honeypot emulating NAS device (`nas01`) with comprehensive service emulation, self-signed TLS, health API for SOC monitoring.

## Module: `modules/services/opencanary.nix` + `lure-compose.yaml`

**Host**: lure (172.16.25.58, deception, production)

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    OpenCanary Container                     │
│  thinkst/opencanary:0.9.8 (SHA256 pinned)                   │
│  network_mode: host | read_only: true | init: true          │
└─────────────────────────────────────────────────────────────┘
                            │
                    ┌───────┴───────┐
                    ▼               ▼
            /etc/lure/opencanary.conf   /var/lib/lure/tls/
                    │                       │
                    ▼               ▼
            OpenCanary config         Self-signed TLS
            (nas01, services)         (nas01.guildedthorn.arpa)
```

## Container Security

```yaml
image: thinkst/opencanary:0.9.8@sha256:1db1e004fc66ad5b02715c66fb91ea459b3c4a26a859fcd6aa3ec5c2c7290729
container_name: lure-opencanary
network_mode: host
restart: unless-stopped
read_only: true
init: true
tmpfs:
  - /run:size=16m,mode=0755
  - /tmp:size=32m,mode=1777
volumes:
  - /etc/lure/opencanary.conf:/root/.opencanary.conf:ro
  - /var/lib/lure/tls:/tls:ro
cap_drop: [ALL]
cap_add: [NET_BIND_SERVICE, SETGID, SETUID]
security_opt: [no-new-privileges:true]
pids_limit: 128
mem_limit: 768m
```

**Hardening**: Read-only rootfs, minimal caps (NET_BIND_SERVICE for ports <1024, SETGID/SETUID for user switching), no-new-privileges, pids_limit, mem_limit.

## OpenCanary Configuration (`/etc/lure/opencanary.conf`)

**Device Identity**: `device.node_id = "nas01"`

**Ignored IPs**: `127.0.0.1`, `172.16.25.56` (sieve authorized vuln scans)

## Enabled Services

| Service | Port | Banner/Skin | Notes |
|---------|------|-------------|-------|
| **Git** | 9418 | — | `enabled=true` |
| **FTP** | 21 | `220 NAS01 FTP server ready` | Auth logging |
| **HTTP** | 80 | `Apache/2.2.22 (Ubuntu)` | nasLogin skin, log unimplemented/redirect |
| **HTTPS** | 443 | nasLogin skin | TLS cert from `/tls/` |
| **HTTP Proxy** | 8080 | squid skin | |
| **LLMNR** | 5355 | hostname=NAS01 | Disabled by default |
| **MySQL** | 3306 | `5.5.43-0ubuntu0.14.04.1` | Connection logging |
| **SSH** | 2222 | `SSH-2.0-OpenSSH_5.1p1 Debian-4` | Real SSH on 22 (source-limited) |
| **Redis** | 6379 | — | |
| **RDP** | 3389 | — | |
| **SIP** | 5060 | — | |
| **SNMP** | 161 | Disabled | |
| **Telnet** | 23 | `NAS01 login: ` | Honeycreds: `admin`/`admin1` |
| **MSSQL** | 1433 | `2012` | |
| **VNC** | 5900 | — | |
| **MongoDB** | 27017 | `4.4.6` | |
| **TCP Banner** | Various | Disabled | |
| **Portscan** | — | Disabled | |
| **SMB** | — | Disabled | |

**SSH Note**: Real OpenSSH remains on port 22 (source-limited to 3 admin machines). Decoy SSH on 2222 with fake banner.

**TLS**: Self-signed cert for `nas01.guildedthorn.arpa` with SAN `IP:172.16.25.58`.

## TLS Certificate Generation

`prepare` oneshot service:
- Generates self-signed cert if missing: `openssl req -x509 -newkey rsa:2048 -nodes -days 3650 -sha256 -subj "/CN=nas01.guildedthorn.arpa" -addext "subjectAltName=DNS:nas01.guildedthorn.arpa,IP:172.16.25.58"`
- Installs to `/var/lib/lure/tls/certificate.pem` and `key.pem` (mode 0444)

## Docker Compose & Systemd

**Compose**: `thornix-lure-opencanary-compose.yaml` (from `lure-compose.yaml`)
**Project**: `thornix-lure`
**Lock file**: `/run/lock/lure-opencanary.lock` (flock 300s)

**Services**:
- `lure-opencanary-prepare` — Generate TLS cert
- `lure-opencanary` — Start container, wait for HTTP listener (90 attempts × 2s)
- `lure-opencanary-health` — Verify container + HTTP 200 (every 5min)
- `lure-opencanary-health-api` — Python HTTP server on port 9101 (`/health` endpoint)

## Health API (Port 9101)

```python
GET /health → {
  "status": "healthy|unhealthy",
  "sensor": "OpenCanary"
}
```

Runs `lure-opencanary-health` script (curl to HTTP listener), returns 200/503.

## Health Check Script

```bash
# Wait for container + HTTP 200
for attempt in 1..90:
  container_id = docker-compose ps -q opencanary
  curl -f -s --connect-timeout 2 --max-time 5 http://127.0.0.1/
```

Times out after 3 minutes.

## Security Hardening

| Setting | Value |
|---------|-------|
| `read_only` | `true` |
| `network_mode` | `host` |
| `cap_drop` | `ALL` |
| `cap_add` | `NET_BIND_SERVICE, SETGID, SETUID` |
| `security_opt` | `no-new-privileges:true` |
| `pids_limit` | 128 |
| `mem_limit` | 768m |
| `tmpfs` | `/run` (16M), `/tmp` (32M) |
| `init` | `true` |

## Ignored IPs

```json
"ip.ignorelist": ["127.0.0.1", "172.16.25.56"]
```

Sieve (172.16.25.56) runs authorized vulnerability scans — ignored to reduce noise.

## Logging

```json
"logger": {
  "class": "PyLogger",
  "kwargs": {
    "formatters.plain.format": "%(message)s",
    "handlers.console": {
      "class": "logging.StreamHandler",
      "stream": "ext://sys.stdout"
    }
  }
}
```

JSON-free plain format to stdout → journald → Alloy → Loki.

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

## Systemd Timers

- **Health check**: OnBootSec=3m, OnUnitActiveSec=5m, AccuracySec=1m

## Compose Check

Build-time validation: `docker-compose config --quiet`

## Assertions

```nix
assertions = [
  { assertion = config.networking.hostName == "lure"; }
  { assertion = pkgs.stdenv.hostPlatform.system == "x86_64-linux"; }
];
```

Only on lure host, linux/amd64 (pinned image digest).

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (canary, opencanary)
- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (lure role)
- [[02 Systems/ThornixOS Security Services|Security Services]] (SIEM integration)
- [[01 Maps/Network Map|Network Map]]
- [[11 Security/tools/tools-index|Tools Index]] (OpenCanary usage)

---

*Source: `modules/services/opencanary.nix` (402 lines) + `modules/services/lure-compose.yaml` (24 lines)*