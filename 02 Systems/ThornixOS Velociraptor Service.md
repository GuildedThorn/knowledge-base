---
summary: "Velociraptor server on hound (endpoint response): v0.77.1 static binary, FileBaseDataStore, 10-year CA with 1-year certs reissued to 10yr, admin bootstrap, health checks, ACME cert, nginx reverse proxy with proxy_ssl_verify off."
status: active
tags: [reference, systems, thornixos, velociraptor, edr, endpoint, dfir, hound]
private: false
---

# Velociraptor Server (Hound)

## Overview

Velociraptor server on `hound` (172.16.25.57, endpoint-response role) — EDR/DFIR platform, v0.77.1 static binary, FileBaseDataStore, 10-year CA with auto-reissued certs, admin bootstrap, health checks, ACME cert.

## Module: `modules/services/velociraptor.nix`

**Host**: hound (172.16.25.57, endpoint-response, production)

## Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    Velociraptor Server                          │
├─────────────────────────────────────────────────────────────────┤
│  Frontend (GUI)     │ 127.0.0.1:8889  │ Basic auth              │
│  API                │ 0.0.0.0:8000    │ Client enrollment       │
│  Monitoring         │ 0.0.0.0:8003    │ Prometheus metrics      │
└─────────────────────────────────────────────────────────────────┘
                            │
                    ┌───────┴───────┐
                    ▼               ▼
            ┌───────────────┐ ┌──────────────┐
            │ FileBase      │ │ 10-year CA   │
            │ DataStore     │ │ + 10yr certs │
            │ (zlib)        │ │ reissued→10yr│
            └───────────────┘ └──────────────┘
```

## Module: `modules/services/velociraptor.nix`

**Host**: hound (172.16.25.57, endpoint-response, production)

## Binary

```nix
velociraptor = pkgs.callPackage ../../packages/velociraptor.nix { };
```

- **Version**: v0.77.1 (static binary, pinned by SHA256 in package)
- **Platform**: x86_64-linux only
- **No container**: Runs natively under systemd

## Configuration (Merge File)

```nix
configMerge = pkgs.writeText "hound-velociraptor-config-merge.json" (builtins.toJSON {
  Client.server_urls = [ "https://hound.guildedthorn.arpa:8000/" ];

  Datastore = {
    implementation = "FileBaseDataStore";
    location = "/var/lib/velociraptor/datastore";
    filestore_directory = "/var/lib/velociraptor/datastore";
    compression = "zlib";
  };

  Frontend = {
    bind_address = "0.0.0.0";
    bind_port = 8000;
    run_as_user = "velociraptor";
    concurrency = 10;
    resources = {
      expected_clients = 100;
      connections_per_second = 25;
      notifications_per_second = 10;
      max_upload_size = 104857600;  # 100MB
    };
  };

  Frontend = {
    bind_address = "127.0.0.1";
    bind_port = 8889;
    public_url = "https://hound.guildedthorn.arpa/app/index.html";
    allowed_cidr = [ "127.0.0.0/8" ];
    authenticator.type = "Basic";
  };

  Monitoring = {
    bind_address = "0.0.0.0";
    bind_port = 8003;
  };
});
```

**Key Points**:
- **CA**: 10-year validity
- **Frontend/Gateway certs**: Default 1 year, reissued to 10 years on first boot
- **Datastore**: FileBaseDataStore with zlib compression at `/var/lib/velociraptor/datastore`
- **Frontend (GUI)**: 127.0.0.1:8889, Basic auth, allowed_cidr=127.0.0.0/8
- **API**: 0.0.0.0:8000 (client enrollment)
- **Monitoring**: 0.0.0.0:8003
- **Resources**: 100 expected clients, 25 conn/s, 10 notif/s, 100MB max upload

## First-Boot Bootstrap

```bash
velociraptor config generate --merge_file <configMerge> > config.yaml
velociraptor --config config.yaml config reissue_certs --validity 3650 > reissued.yaml
```

1. Generate config from merge file
2. Generate CA (10yr) + frontend/gateway certs (1yr)
3. Reissue frontend/gateway certs to 10 years (3650 days)
4. Preserve CA, client trust anchor, private keys

## Admin User Bootstrap

```bash
velociraptor --config config.yaml user add --role administrator admin <random_password>
```

- Random 36-char base64 password generated on first boot
- Stored in `/var/lib/velociraptor/admin-initial-password` (mode 0600)
- Marker file `/var/lib/velociraptor/admin-created` prevents re-creation

## Health Checks

**Config Check** (build-time):
```bash
velociraptor config generate --merge_file <configMerge> > /tmp/config.yaml
velociraptor --config /tmp/config.yaml config show >/dev/null
grep -F 'hound.guildedthorn.arpa' /tmp/config.yaml
```

**Health Check** (every 5min):
```bash
# 1. Browser GUI 401 challenge
curl -s --cacert ThornCloud_CA.crt --resolve hound.guildedthorn.arpa:443:127.0.0.1 \
  https://hound.guildedthorn.arpa/app/index.html
# Expect HTTP 401 (Basic auth challenge)

# 2. Internal cert validity >30 days
curl -k https://127.0.0.1:8000/server.pem | openssl x509 -checkend 2592000 -noout
```

- **Timer**: OnBootSec=5m, OnUnitActiveSec=5m, AccuracySec=1m
- **Requires**: `runtimeReadyMarker` (/run/hound/admin-created)

## Nginx Reverse Proxy

```nix
services.nginx.virtualHosts."hound.guildedthorn.arpa" = {
  forceSSL = true; useACMEHost = "hound.guildedthorn.arpa";
  allow 127.0.0.1; allow ::1; allow 172.16.25.0/24; allow 192.168.1.0/24; allow 10.10.10.0/24; deny all;
  locations."/" = {
    proxyPass = "https://127.0.0.1:8889";
    proxyWebsockets = true;
    proxy_ssl_verify off;          # Internal Velociraptor CA
    proxy_ssl_server_name on;
    proxy_ssl_name hound.guildedthorn.arpa;
    proxy_buffering off;
    proxy_read_timeout 600s; proxy_send_timeout 600s;
    # Returns 503 if runtimeReadyMarker missing
  };
};
```

**Key**: `proxy_ssl_verify off` — internal Velociraptor CA not in system trust store.

## Systemd Hardening

```nix
serviceConfig = {
  Type = "simple";
  User = "velociraptor"; Group = "velociraptor";
  StateDirectory = "velociraptor"; StateDirectoryMode = "0700";
  WorkingDirectory = "/var/lib/velociraptor"; UMask = "0077";
  LimitNOFILE = 65536;
  CapabilityBoundingSet = ""; LockPersonality = true; NoNewPrivileges = true;
  PrivateDevices = true; PrivateTmp = true;
  ProtectClock = true; ProtectControlGroups = true;
  ProtectHome = true; ProtectHostname = true;
  ProtectKernelLogs = true; ProtectKernelModules = true;
  ProtectKernelTunables = true; ProtectSystem = "strict";
  RemoveIPC = true; RestrictAddressFamilies = [ "AF_INET" "AF_INET6" "AF_UNIX" ];
  RestrictNamespaces = true; RestrictRealtime = true; RestrictSUIDSGID = true;
  SystemCallArchitectures = "native";
  MemoryDenyWriteExecute = true;  # Velociraptor is Go, no JIT
};
```

## Client Enrollment

```bash
# On hound
hound-export-client-config /absolute/output/client.config.yaml

# On client (via velociraptor-client.nix)
velociraptor --config /run/credentials/client.config.yaml client
```

**Client Config Validation**:
```bash
velociraptor --config client.config.yaml config show >/dev/null
grep -F 'https://hound.guildedthorn.arpa:8000/' client.config.yaml
grep -Eq 'nonce:\s*\S+' client.config.yaml
```

## Backup

```nix
thorn.backup = {
  enable = true;
  schedule = "*-*-* 04:30:00";
  paths = [ "/var/lib/velociraptor" ];
  quiesceServices = [ "velociraptor-server.service" ];
  restorePaths = [ "/var/lib/velociraptor/server.config.yaml" ];
};
```

## ACME

```nix
thorn.acme = { enable = true; domain = "hound.guildedthorn.arpa"; group = "nginx"; reloadServices = [ "nginx.service" ]; };
```

## Binary Package

```nix
# packages/velociraptor.nix
{ pkgs, ... }:
pkgs.buildGoModule {
  pname = "velociraptor";
  version = "0.77.1";
  modSha256 = "sha256-...";
  vendorSha256 = "sha256-...";
  subPackages = [ "." ];
  meta = { platforms = platforms.linux ++ [ "x86_64-linux" ]; };
}
```

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (velociraptor module)
- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (hound role)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]
- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]] (EDR usage)

---

*Source: `modules/services/velociraptor.nix` (436 lines) + `packages/velociraptor.nix`*