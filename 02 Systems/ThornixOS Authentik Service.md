---
summary: "Authentik identity provider on identity host: PostgreSQL 16, custom Python 3.14 with Django package fixes, systemd hardening, first-boot secret generation, backup integration, Nginx TLS termination."
status: active
tags: [reference, systems, thornixos, authentik, identity, sso, oidc, ldap]
private: false
---

# Authentik Identity Provider

## Overview

Authentik (identity host) — self-hosted identity provider with OIDC, SAML, LDAP proxy, and OAuth2. Runs as `allinone` (web + worker combined) on Python 3.14 with extensive Django package fixes.

## Module: `modules/services/authentik.nix`

**Host**: identity (172.16.25.52)

## Architecture

| Component | Version/Details |
|-----------|-----------------|
| **Authentik** | Pinned via flake, custom Python 3.14 build |
| **PostgreSQL** | 16, peer auth (no password), DB: `authentik` |
| **Secret Key** | Generated on first boot (`/var/lib/authentik/secret-key`) |
| **State Dir** | `/var/lib/authentik` (data, certs) |
| **Listeners** | Loopback only: HTTP 9000, HTTPS 9443, metrics 9300, debug 9900/9901/6669 |
| **TLS** | Terminated by Nginx (ThornCloud_CA) |

## Python 3.14 Custom Build

The module patches nixpkgs' Python 3.14 to fix Django package version mismatches:

```nix
authentikPython = pkgs.python314 // {
  override = arguments: pkgs.python314.override (arguments // {
    packageOverrides = lib.composeExtensions ... {
      django-postgres-extra = ...; # postPatch fixes version
      django-tenants = ...; # pyproject.toml version fix
      ak-guardian = { version = "3.2.0"; };
      django-channels-postgres = { version = "0.1.0"; };
      django-dramatiq-postgres = { version = "0.1.0"; };
      django-postgres-cache = { version = "0.1.0"; };
      authentik-django = { pname = "authentik"; };
    };
  });
};
```

Fixed packages: `django-postgres-extra`, `django-tenants`, `ak-guardian`, `django-channels-postgres`, `django-dramatiq-postgres`, `django-postgres-cache`, `authentik-django`.

## Configuration (`authentik.yml`)

Key settings:
- `secret_key: file:///var/lib/authentik/secret-key`
- PostgreSQL peer auth (no password)
- Loopback listeners only (Nginx terminates TLS)
- File storage backend at `/var/lib/authentik/data`
- Certificate discovery at `/var/lib/authentik/certs`
- Auto-update disabled (`disable_update_check: true`)
- No telemetry (`disable_startup_analytics: true`, `error_reporting.enabled: false`)
- Outpost discovery disabled (no Docker socket)

## Systemd Hardening

```nix
serviceConfig = {
  Type = "simple";
  User = "authentik";
  Group = "authentik";
  StateDirectory = "authentik";
  StateDirectoryMode = "0700";
  WorkingDirectory = "/var/lib/authentik";
  ExecStart = "${authentikPackage}/bin/authentik allinone";
  Restart = "on-failure"; RestartSec = "5s";
  TimeoutStartSec = "15min"; TimeoutStopSec = "10min";
  UMask = "0077";
  AmbientCapabilities = [ "CAP_NET_BIND_SERVICE" ];
  CapabilityBoundingSet = [ "CAP_NET_BIND_SERVICE" ];
  NoNewPrivileges = true;
  PrivateDevices = true; PrivateTmp = true;
  ProtectClock = true; ProtectControlGroups = true;
  ProtectHome = true; ProtectHostname = true;
  ProtectKernelLogs = true; ProtectKernelModules = true;
  ProtectKernelTunables = true; ProtectSystem = "strict";
  RestrictRealtime = true; RestrictSUIDSGID = true;
  LockPersonality = true;
};
```

## Secret Generation

`systemd.services.authentik-secret-key` (oneshot, before authentik.service):
- Generates 60-char base64 secret at `/var/lib/authentik/secret-key`
- Runs as `authentik` user, `StateDirectory=authentik`, `UMask=0077`

## Backup

```nix
thorn.backup = {
  enable = true;
  schedule = "*-*-* 02:35:00";
  paths = [ "/var/backup/postgresql" "/var/lib/authentik" ];
  restorePaths = [ "/var/lib/authentik/secret-key" ];
  postgresDumps.authentik = "/var/backup/postgresql/authentik.sql.zstd";
};
```

## Nginx + ACME

```nix
thorn.acme = { enable = true; domain = "identity.guildedthorn.arpa"; ... };
services.nginx = { ... virtualHosts."identity.guildedthorn.arpa" = { ... }; };
```

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]
- [[01 Maps/Network Map|Network Map]]

---

*Source: `modules/services/authentik.nix` (277 lines)*