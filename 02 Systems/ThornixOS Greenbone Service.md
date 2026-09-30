---
summary: "Greenbone (OpenVAS/GVM) vulnerability scanner on sieve: Docker Compose stack from Greenbone Community Containers, 20+ services, Nginx TLS on 127.0.0.1:9443, feed sync, health checks."
status: active
tags: [reference, systems, thornixos, greenbone, openvas, gvm, vulnerability-scanner, sieve, docker-compose]
private: false
---

# Greenbone Vulnerability Scanner (OpenVAS/GVM)

## Overview

Greenbone (OpenVAS/GVM) on `sieve` (172.16.25.56, vulnerability-scanner role) — comprehensive vulnerability scanner via Greenbone Community Containers Docker Compose. 20+ services: feed sync, scanners, managers, web UI, API.

## Module: `modules/services/greenbone.nix` + `greenbone-compose.yaml`

**Host**: sieve (172.16.25.56, vulnerability-scanner, production)

## Architecture (Greenbone Community Containers)

```
┌─────────────────────────────────────────────────────────────────┐
│                    Greenbone Stack                              │
├─────────────────────────────────────────────────────────────────┤
│ Feed Services (KEEP_ALIVE=1):                                   │
│   vulnerability-tests  |  notus-data  |  scap-data              │
│   cert-bund-data       |  dfn-cert-data | data-objects          │
│   report-formats       |  gpg-data                                   │
├─────────────────────────────────────────────────────────────────┤
│ Core Services:                                                  │
│   redis-server      |  pg-gvm (PostgreSQL)                      │
│   pg-gvm-migrator   |  gvmd (Vulnerability Manager)             │
│   gsa (Web UI)      |  gsad (API)                               │
│   gvm-config        |  nginx (TLS termination)                  │
│   openvas-scanner   |  openvasd  |  ospd-openvas                │
│   gvm-tools         |  configure-openvas                        │
└─────────────────────────────────────────────────────────────────┘
```

All executable images pinned to SHA256. Feed/data images on rolling tags (updated by timer).

## Key Services

| Service | Image | Purpose |
|---------|-------|---------|
| `vulnerability-tests` | `community/vulnerability-tests` | NVTs, FEED_RELEASE=24.10 |
| `notus-data` | `community/notus-data` | Notus advisories |
| `scap-data` | `community/scap-data` | SCAP data (slow init, 10m start_period) |
| `cert-bund-data` | `community/cert-bund-data` | BSI cert data |
| `dfn-cert-data` | `community/dfn-cert-data` | DFN-CERT data (depends on cert-bund) |
| `data-objects` | `community/data-objects` | Report formats data |
| `report-formats` | `community/report-formats` | Report templates (depends on data-objects) |
| `gpg-data` | `community/gpg-data` | GPG keys for feed verification |
| `redis-server` | `community/redis-server` (pinned) | Socket at `/run/redis/` |
| `pg-gvm` | `community/pg-gvm` (pinned) | PostgreSQL for GVM |
| `pg-gvm-migrator` | `community/pg-gvm-migrator` (pinned) | DB migrations |
| `gvmd` | `community/gvmd` (pinned) | Core vulnerability manager |
| `gsa` | `community/gsa` (pinned) | Web UI (Greenbone Security Assistant) |
| `gsad` | `community/gsad` (pinned) | API daemon (HTTP_ONLY, API_ONLY) |
| `gvm-config` | `community/gvm-config` | Generates nginx config + TLS certs |
| `nginx` | `community/nginx` (pinned) | TLS termination on 127.0.0.1:9443 |
| `configure-openvas` | `community/openvas-scanner` | Generates openvas.conf |
| `openvas` | `community/openvas-scanner` | Scanner daemon (logs) |
| `openvasd` | `community/openvas-scanner` | openvasd service (NOTUS mode) |
| `ospd-openvas` | `community/ospd-openvas` | OSP daemon for OpenVAS |
| `gvm-tools` | `community/gvm-tools` | CLI tools |

All executable images pinned to SHA256. Feed/data images on rolling tags (updated by timer).

## Network & TLS

- **Nginx** terminates TLS on `127.0.0.1:9443` (never exposed to network)
- **NixOS nginx** on sieve reaches it over loopback and terminates trusted Anvil TLS
- **gvm-config** generates self-signed certs for nginx (not exposed externally)
- **GVMD** binds to `gvmd_socket_vol:/run/gvmd`
- **GSAD** connects to `gvmd_socket_vol:/run/gvmd`

## Feed Configuration

```yaml
environment:
  FEED_RELEASE: "24.10"  # Greenbone feed release
  KEEP_ALIVE: "1"        # Keep feed containers running
```

Feed containers download and maintain vulnerability data. Rolling tags refreshed by automatic update timer.

## Volumes (21 named volumes)

| Volume | Purpose |
|--------|---------|
| `vt_data_vol` | Vulnerability tests |
| `notus_data_vol` | Notus advisories |
| `scap_data_vol` | SCAP data |
| `cert_data_vol` | Cert-BUND + DFN-CERT |
| `data_objects_vol` | Data objects / report formats |
| `gpg_data_vol` | GPG keys |
| `redis_socket_vol` | Redis socket |
| `psql_data_vol` | PostgreSQL data |
| `psql_socket_vol` | PostgreSQL socket |
| `gvmd_data_vol` | GVMD data |
| `gvmd_socket_vol` | GVMD socket |
| `ospd_openvas_socket_vol` | OSPD socket |
| `redis_data_vol` | Redis data |
| `openvas_data_vol` | OpenVAS config |
| `openvas_log_data_vol` | OpenVAS logs |
| `gsa_data_vol` | GSA web UI |
| `nginx_config_vol` | Nginx config |
| `nginx_certificates_vol` | Nginx TLS certs |

## Health Checks

- **SCAP data**: `start_period: 10m` (initial extraction slow)
- **GSA**: `test -e /run/gsa/copying.done`, start_period 5s
- **Configure-openvas**: `service_completed_successfully`
- **Feed containers**: `KEEP_ALIVE=1` (run indefinitely)

## OpenVAS Scanner Chain

```
configure-openvas → generates openvas.conf + openvas_log.conf
       ↓
openvas (daemon) ← reads config, tails log
       ↓
openvasd (NOTUS mode) ← depends on vulnerability-tests, notus-data, configure-openvas, gpg-data
       ↓
ospd-openvas ← wraps openvasd, provides OSP protocol for gvmd
       ↓
gvmd ← manages scans, results, feeds
```

## OpenVAS Config Generation (`configure-openvas`)

```bash
printf "table_driven_lsc = yes\nopenvasd_server = http://openvasd:80\n" > /mnt/openvas.conf
sed "s/127/128/" /etc/openvas/openvas_log.conf | sed 's/gvm/openvas/' > /mnt/openvas_log.conf
chmod 644 /mnt/openvas.conf /mnt/openvas_log.conf
touch /var/log/openvas/openvas.log
chmod 666 /var/log/openvas/openvas.log
```

Fixes log config (127→128 for openvasd, gvm→openvas for log ownership).

## Nginx (Greenbone)

```yaml
ports:
  - 127.0.0.1:9443:443
volumes:
  - nginx_config_vol:/etc/nginx/conf.d:ro
  - nginx_certificates_vol:/etc/nginx/certs:ro
  - gsa_data_vol:/usr/share/nginx/html:ro
```

- Listens only on loopback
- Self-signed cert generated by gvm-config
- NixOS nginx on sieve terminates Anvil TLS externally

## gvm-config

```yaml
environment:
  ENABLE_NGINX_CONFIG: "true"
  ENABLE_TLS_GENERATION: "true"
  NGINX_HOST: "sieve.guildedthorn.arpa"
  NGINX_ACCESS_CONTROL_ALLOW_ORIGIN_HEADER: "https://sieve.guildedthorn.arpa"
volumes:
  - nginx_config_vol:/mnt/nginx/configs
  - nginx_certificates_vol:/mnt/nginx/certs
```

Generates nginx config + self-signed TLS for internal loopback listener.

## OpenVAS Log Fix

```bash
sed "s/127/128/" /etc/openvas/openvas_log.conf | sed 's/gvm/openvas/' > /mnt/openvas_log.conf
```

Maps log facility 127→128, renames gvm→openvas for log ownership.

## Nginx (Greenbone)

```yaml
ports:
  - 127.0.0.1:9443:443
volumes:
  - nginx_config_vol:/etc/nginx/conf.d:ro
  - nginx_certificates_vol:/etc/nginx/certs:ro
  - gsa_data_vol:/usr/share/nginx/html:ro
```

- Listens only on loopback
- Self-signed cert generated by gvm-config
- NixOS nginx on sieve terminates Anvil TLS externally

## gvm-config

```yaml
environment:
  ENABLE_NGINX_CONFIG: "true"
  ENABLE_TLS_GENERATION: "true"
  NGINX_HOST: "sieve.guildedthorn.arpa"
  NGINX_ACCESS_CONTROL_ALLOW_ORIGIN_HEADER: "https://sieve.guildedthorn.arpa"
volumes:
  - nginx_config_vol:/mnt/nginx/configs
  - nginx_certificates_vol:/mnt/nginx/certs
```

Generates nginx config + self-signed TLS for internal loopback listener.

## OpenVAS Log Fix

```bash
sed "s/127/128/" /etc/openvas/openvas_log.conf | sed 's/gvm/openvas/' > /mnt/openvas_log.conf
```

Maps log facility 127→128, renames gvm→openvas for log ownership.

## Nginx (Greenbone)

```yaml
ports:
  - 127.0.0.1:9443:443
volumes:
  - nginx_config_vol:/etc/nginx/conf.d:ro
  - nginx_certificates_vol:/etc/nginx/certs:ro
  - gsa_data_vol:/usr/share/nginx/html:ro
```

- Listens only on loopback
- Self-signed cert generated by gvm-config
- NixOS nginx on sieve terminates Anvil TLS externally

## gvm-config

```yaml
environment:
  ENABLE_NGINX_CONFIG: "true"
  ENABLE_TLS_GENERATION: "true"
  NGINX_HOST: "sieve.guildedthorn.arpa"
  NGINX_ACCESS_CONTROL_ALLOW_ORIGIN_HEADER: "https://sieve.guildedthorn.arpa"
volumes:
  - nginx_config_vol:/mnt/nginx/configs
  - nginx_certificates_vol:/mnt/nginx/certs
```

Generates nginx config + self-signed TLS for internal loopback listener.

## OpenVAS Log Fix

```bash
sed "s/127/128/" /etc/openvas/openvas_log.conf | sed 's/gvm/openvas/' > /mnt/openvas_log.conf
```

Maps log facility 127→128, renames gvm→openvas for log ownership.

## NixOS Integration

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

Docker with journald logging, live-restore for container survival across daemon restarts.

## Automatic Feed Updates

Feed containers (`vulnerability-tests`, `notus-data`, `scap-data`, etc.) run with `KEEP_ALIVE=1` and rolling tags. Updated by automatic timer (not shown in compose).

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (greenbone module)
- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (sieve role)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[11 Security/tools/tools-index|Tools Index]] (OpenVAS usage)
- [[01 Maps/Network Map|Network Map]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]

---

*Source: `modules/services/greenbone.nix` + `modules/services/greenbone-compose.yaml` (322 lines)*