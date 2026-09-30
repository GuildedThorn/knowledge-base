---
summary: "Forgejo (Git forge) on granite storage host: SQLite, behind nginx with ACME via forgejo host, shared cert for jellyfin/immich/*arr services, mail via courier."
status: active
tags: [reference, systems, thornixos, forgejo, gitea, git, ci, sqlite]
private: false
---

# Forgejo Git Forge

## Overview

Forgejo (Git forge) on `granite` (storage host, 172.16.25.4) — lightweight Git forge with SQLite backend, behind nginx reverse proxy using shared ACME certificate from `forgejo.guildedthorn.arpa`.

## Module: `modules/services/forgejo.nix`

**Host**: granite (storage, 172.16.25.4, deploy=false validation host)

## Configuration

```nix
services.forgejo = {
  enable = true;
  stateDir = "/platter/services/forgejo";
  database.type = "sqlite3";

  settings = {
    server = {
      DOMAIN = "forgejo.guildedthorn.arpa";
      ROOT_URL = "https://forgejo.guildedthorn.arpa/";
      HTTP_ADDR = "127.0.0.1";
      HTTP_PORT = 3000;
      DISABLE_SSH = true;
    };
    service.DISABLE_REGISTRATION = true;
    mailer = {
      ENABLED = true;
      PROTOCOL = "smtp+starttls";
      SMTP_ADDR = "courier.guildedthorn.arpa";
      SMTP_PORT = 587;
      FROM = "forgejo@guildedthorn.arpa";
      USER = "forgejo@guildedthorn.arpa";
      PASSWD_URI = "file:/platter/services/forgejo/mailer_passwd";
    };
  };

  dump = { enable = true; backupDir = "/platter/backups/forgejo"; };
};
```

## Key Settings

| Setting | Value |
|---------|-------|
| **Database** | SQLite3 (`/platter/services/forgejo`) |
| **Domain** | `forgejo.guildedthorn.arpa` |
| **Listen** | 127.0.0.1:3000 |
| **SSH** | Disabled (`DISABLE_SSH=true`) |
| **Registration** | Disabled after first account |
| **Mail** | SMTP via courier.guildedthorn.arpa:587 |
| **Backups** | Daily dump to `/platter/backups/forgejo` |

## ACME Certificate (Shared)

```nix
thorn.acme = {
  enable = true;
  domain = "forgejo.guildedthorn.arpa";
  extraDomainNames = [
    "jellyfin.guildedthorn.arpa"
    "immich.guildedthorn.arpa"
    "qbittorrent.guildedthorn.arpa"
    "prowlarr.guildedthorn.arpa"
    "seerr.guildedthorn.arpa"
    "sonarr.guildedthorn.arpa"
    "radarr.guildedthorn.arpa"
    "truenas.guildedthorn.arpa"
  ];
  group = config.services.nginx.group;
  reloadServices = [ "nginx.service" ];
};
```

**Single certificate** covers 9 hostnames via SANs. Nginx on `forgejo` host terminates TLS and reverse-proxies to each service.

## Nginx Reverse Proxy

```nix
services.nginx.virtualHosts."forgejo.guildedthorn.arpa" = {
  forceSSL = true;
  useACMEHost = "forgejo.guildedthorn.arpa";
  locations."/" = { proxyPass = "http://127.0.0.1:3000"; proxyWebsockets = true; };
};
```

Other services on `granite` (jellyfin, immich, *arr) use `useACMEHost = "forgejo.guildedthorn.arpa"` to share the cert.

## Mail

- SMTP: `courier.guildedthorn.arpa:587` (STARTTLS)
- Credentials: `/platter/services/forgejo/mailer_passwd` (file)
- From: `forgejo@guildedthorn.arpa`

## Backup

- **Forgejo dump**: Daily to `/platter/backups/forgejo` (built-in)
- **thorn.backup**: Covers `/platter/services/forgejo` + `/platter/backups/forgejo`
- SQLite DB on platter ZFS dataset (checksummed, replicated)

## Network

- Firewall allows 80/443
- Only nginx listens on 80/443; Forgejo on 127.0.0.1:3000
- No SSH port exposed

## Related

- [[03 Devices/TrueNAS.md|TrueNAS]] (granite host, platter dataset)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (mail password)
- [[01 Maps/Network Map|Network Map]]

---

*Source: `modules/services/forgejo.nix` (99 lines)*