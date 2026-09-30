---
summary: "Codex personal information stack on codex host: SearXNG private search, Miniflux RSS reader, RSS-Bridge (GitHub), custom news API with read-only Miniflux access, PostgreSQL 16, ACME certs, seed feeds."
status: active
tags: [reference, systems, thornixos, codex, searxng, miniflux, rss-bridge, news-api, personal-info]
private: false
---

# Codex Personal Information Stack

## Overview

Codex host (172.16.25.67) — personal information aggregation: private search (SearXNG), RSS feeds (Miniflux), RSS-Bridge for GitHub, custom read-only news API for Casita automation.

## Module: `modules/services/codex.nix`

**Host**: codex (172.16.25.67)

## Services

| Service | Hostname | Purpose |
|---------|----------|---------|
| **SearXNG** | search.guildedthorn.arpa | Private search engine (debug=false, safe_search=0) |
| **Miniflux** | feeds.guildedthorn.arpa | RSS/Atom reader, admin user `thorn`, private networks allowed |
| **RSS-Bridge** | rss-bridge.guildedthorn.arpa | GitHub PR/Trending bridges |
| **Codex News API** | (internal, port 8090) | Read-only Miniflux API for Casita |
| **PostgreSQL** | 16 | DB for Miniflux + Codex news API |

## Architecture

```
SearXNG (search.*)          Miniflux (feeds.*)         RSS-Bridge (rss-bridge.*)
     │                            │                            │
     └──────────────────┬─────────┴──────────────────────────┘
                        ▼
              ┌─────────────────┐
              │     Nginx       │
              │  (TLS + ACL)    │
              └────────┬────────┘
                       ▼
              ┌─────────────────┐
              │  PostgreSQL 16  │
              │  (peer auth)    │
              └─────────────────┘
```

## Credential Generation (`codex-credentials` oneshot)

| File | Content |
|------|---------|
| `/var/lib/codex/searx.env` | `SEARX_SECRET_KEY=<32-byte hex>` |
| `/var/lib/codex/miniflux-admin.env` | `ADMIN_USERNAME=thorn`, `ADMIN_PASSWORD=<24-byte hex>` |

Both files `chmod 0400`, owned by root. Used directly by SearXNG/Miniflux via `environmentFile`.

## SearXNG Configuration

```yaml
general:
  debug: false
  instance_name: "GuildedThorn Search"
search:
  safe_search: 0
  autocomplete: "duckduckgo"
  formats: ["html"]
server:
  secret_key: "$SEARX_SECRET_KEY"
  limiter: false
  public_instance: false
  image_proxy: true
  default_http_headers:
    X-Content-Type-Options: "nosniff"
    X-Robots-Tag: "noindex, nofollow"
    Referrer-Policy: "no-referrer"
```

## Miniflux Configuration

- `BASE_URL=https://feeds.guildedthorn.arpa/`
- `FETCHER_ALLOW_PRIVATE_NETWORKS=1` (for RSS-Bridge)
- `LISTEN_ADDR=127.0.0.1:8081`
- `CREATE_ADMIN=1`, `RUN_MIGRATIONS=1`, `WATCHDOG=1`
- Admin user `thorn` created via `codex-credentials`

## RSS-Bridge

- Virtual host: `rss-bridge.guildedthorn.arpa`
- Enabled bridges: `GitHubPullRequestBridge`, `GithubTrendingBridge`
- Error output: HTTP, limit 1

## Codex News API (Custom)

**Purpose**: Bounded read-only Miniflux API for Casita (mitm host) workflow authoring.

**Components**:
- `codex-news-api.py` — Flask/FastAPI service, read-only Miniflux DB access
- `codex-news-db-access` oneshot — GRANTs SELECT on `entries, feeds, categories` to `codex-news` role
- `codex-news` systemd service — DynamicUser, ProtectSystem=strict, MemoryMax=128M, port 8090
- Nginx location `/api/news` → `http://127.0.0.1:8090/v1/news` (allow only 172.16.25.62/32)

**Database Grants** (via `codex-news-db-access`):
```sql
ALTER ROLE "codex-news" SET default_transaction_read_only = on;
ALTER ROLE "codex-news" SET statement_timeout = '5s';
GRANT SELECT ON TABLE entries, feeds, categories TO "codex-news";
```

## Seed Feeds

`seedFeeds` command (from `codex-seed-feeds.sh`) imports feeds from `hosts/codex/feeds.tsv`:
```bash
codex-seed-feeds [--force]
```

## Credential Helpers

| Command | Purpose |
|---------|---------|
| `codex-initial-password` | Show Miniflux admin credentials (root only) |
| `codex-seed-feeds` | Import feeds from TSV catalog |
| `codex-news-api` | Run news API server |

## Backup

```nix
thorn.backup = lib.mkIf backupReady {
  enable = true;
  schedule = "*-*-* 03:45:00";
  paths = [ "/var/backup/postgresql" "/var/lib/codex" ];
  restorePaths = [ minifluxCredentials ];
  postgresDumps.miniflux = "/var/backup/postgresql/miniflux.sql.zstd";
};
```

## ACME + Nginx

- Certificate: `codex.guildedthorn.arpa` (SANs: search, feeds, rss-bridge)
- Nginx virtual hosts with ACLs (allow 172.16.25.0/24, 192.168.1.0/24, 10.10.10.0/24)
- SearXNG on 127.0.0.1:8081 (uwsgi)
- Miniflux on 127.0.0.1:8081
- RSS-Bridge on 127.0.0.1:80 (phpfpm)
- Codex News API on 127.0.0.1:8090

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Network Map|Network Map]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]

---

*Source: `modules/services/codex.nix` (344 lines)*