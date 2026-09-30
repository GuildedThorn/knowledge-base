---
summary: "Vaultwarden password manager on vault host: SQLite backend, admin token generated on first boot (argon2id hash), admin panel restricted to specific IPs, SQLite backup with integrity check."
status: active
tags: [reference, systems, thornixos, vaultwarden, bitwarden, password-manager, sqlite, backup]
private: false
---

# Vaultwarden Password Manager

## Overview

Vaultwarden on `vault` host (172.16.25.65, password-manager role) — lightweight Bitwarden-compatible password manager, SQLite backend, admin token generated on first boot, admin panel IP-restricted, SQLite backup with integrity check.

## Module: `modules/services/vaultwarden.nix`

**Host**: vault (172.16.25.65, password-manager, production)

## Configuration

```nix
services.vaultwarden = {
  enable = true;
  dbBackend = "sqlite";
  environmentFile = adminEnvironmentPath;  # /var/lib/vaultwarden/admin.env
  config = {
    DOMAIN = "https://vault.guildedthorn.arpa";
    ROCKET_ADDRESS = "127.0.0.1";
    ROCKET_PORT = 8222;
    SIGNUPS_ALLOWED = false;
    INVITATIONS_ALLOWED = true;
    PASSWORD_HINTS_ALLOWED = false;
    SHOW_PASSWORD_HINT = false;
    HTTP_REQUEST_BLOCK_NON_GLOBAL_IPS = true;
    WEB_VAULT_ENABLED = true;
  };
};
```

## Key Settings

| Setting | Value | Purpose |
|---------|-------|---------|
| **DB Backend** | `sqlite` | Single file `/var/lib/vaultwarden/db.sqlite3` |
| **Signups** | `false` | No self-registration |
| **Invitations** | `true` | Admin can invite users |
| **Password Hints** | `false` | Disabled for security |
| **Non-Global IPs** | `true` | Blocks RFC1918/loopback in API |
| **Web Vault** | `true` | Web UI enabled |
| **Listen** | `127.0.0.1:8222` | Loopback only |
| **Domain** | `https://vault.guildedthorn.arpa` | For WebAuthn, emails |

## Admin Token Generation

```nix
createAdminToken = pkgs.writeShellScript "vaultwarden-create-admin-token" ''
  set -o errexit -o nounset -o pipefail
  umask 0077

  token_path=${lib.escapeShellArg adminTokenPath}  # /var/lib/vaultwarden/initial-admin-token
  environment_path=${lib.escapeShellArg adminEnvironmentPath}  # /var/lib/vaultwarden/admin.env

  if [[ ! -s "$token_path" ]]; then
    openssl rand -base64 48 | tr -d '\n' > "$token_path.new"
    printf '\n' >> "$token_path.new"
    chmod 0400 "$token_path.new"
    mv -T "$token_path.new" "$token_path"
  fi

  if [[ ! -s "$environment_path" ]]; then
    salt=$(openssl rand -hex 16)
    token_hash=$(tr -d '\n' < "$token_path" | libargon2 "$salt" -id -k 65540 -t 3 -p 4 -l 32 -e)
    printf "ADMIN_TOKEN='%s'\n" "$token_hash" > "$environment_path.new"
    chmod 0400 "$environment_path.new"
    mv -T "$environment_path.new" "$environment_path"
  fi
'';
```

**Token**: 48-byte base64 (384 bits) → argon2id hash (salt 16 hex, 65540 KiB memory, 3 iterations, 4 parallelism, 32-byte output) stored in `admin.env` as `ADMIN_TOKEN`.

## Admin Token Management

| File | Path | Purpose |
|------|------|---------|
| **Raw token** | `/var/lib/vaultwarden/initial-admin-token` | Plaintext (for `vault-admin-token` command) |
| **Hashed token** | `/var/lib/vaultwarden/admin.env` | `ADMIN_TOKEN=<argon2id hash>` |

**Generation**: `vaultwarden-create-admin-token` oneshot (before `vaultwarden.service`)

## Admin Panel Access Control

```nix
locations = {
  "/" = { proxyPass = "http://127.0.0.1:8222"; proxyWebsockets = true; };
  "^~ /admin" = {
    proxyPass = "http://127.0.0.1:8222";
    extraConfig = ''
      allow 172.16.25.3;   # nixos workstation
      allow 192.168.1.6;   # nixos (legacy IP)
      allow 192.168.1.74;  # Mac Pro
      allow 10.10.10.4;    # WireGuard
      deny all;
    '';
  };
};
```

**Admin panel restricted to**:
- `172.16.25.3` (nixos workstation)
- `192.168.1.6` (nixos legacy)
- `192.168.1.74` (Mac Pro)
- `10.10.10.4` (WireGuard)

All other IPs denied on `/admin` paths.

## SQLite Database

```nix
services.vaultwarden = {
  dbBackend = "sqlite";
  # Database at /var/lib/vaultwarden/db.sqlite3
};
```

- Single file: `/var/lib/vaultwarden/db.sqlite3`
- No external database dependency
- Simple backup/restore

## Admin Token Generation

```nix
createAdminToken = pkgs.writeShellScript "vaultwarden-create-admin-token" ''
  set -o errexit -o nounset -o pipefail
  umask 0077

  token_path=/var/lib/vaultwarden/initial-admin-token
  environment_path=/var/lib/vaultwarden/admin.env

  if [[ ! -s "$token_path" ]]; then
    openssl rand -base64 48 | tr -d '\n' > "$token_path.new"
    printf '\n' >> "$token_path.new"
    chmod 0400 "$token_path.new"
    mv -T "$token_path.new" "$token_path"
  fi

  if [[ ! -s "$environment_path" ]]; then
    salt=$(openssl rand -hex 16)
    token_hash=$(tr -d '\n' < "$token_path" | libargon2 "$salt" -id -k 65540 -t 3 -p 4 -l 32 -e)
    printf "ADMIN_TOKEN='%s'\n" "$token_hash" > "$environment_path.new"
    chmod 0400 "$environment_path.new"
    mv -T "$environment_path.new" "$environment_path"
  fi
'';
```

**Argon2id Parameters**:
- Salt: 16 hex chars (8 bytes)
- Memory: 65540 KiB (~64 MB)
- Iterations: 3
- Parallelism: 4
- Output length: 32 bytes
- Algorithm: argon2id (hybrid)

## Admin Token Display

```nix
showAdminToken = pkgs.writeShellApplication {
  name = "vault-admin-token";
  text = ''
    if [[ $EUID -ne 0 ]]; then exit 1; fi
    if [[ ! -s /var/lib/vaultwarden/initial-admin-token ]]; then exit 1; fi
    tr -d '\n' < /var/lib/vaultwarden/initial-admin-token; printf '\n'
  '';
};
```

```bash
# Usage
vault-admin-token
# Output: <raw base64 token>
```

## Backup (SQLite + Integrity Check)

```nix
thorn.backup = lib.mkIf backupReady {
  enable = true;
  schedule = "*-*-* 03:50:00";
  paths = [ "/var/lib/vaultwarden" ];
  quiesceServices = [ "vaultwarden.service" ];
  restorePaths = [ "/var/lib/vaultwarden/db.sqlite3" ];
  restoreValidationCommand = ''
    sqlite3 "$RESTORE_ROOT/var/lib/vaultwarden/db.sqlite3" 'PRAGMA integrity_check;'
    | grep --fixed-strings --line-regexp ok >/dev/null
  '';
};
```

- **Schedule**: Daily 03:50
- **Quiesce**: Stops `vaultwarden.service` during backup
- **Validation**: `PRAGMA integrity_check` must return `ok`

## ACME + Nginx

```nix
thorn.acme = { enable = true; domain = "vault.guildedthorn.arpa"; ... };

services.nginx = {
  virtualHosts."vault.guildedthorn.arpa" = {
    forceSSL = true;
    useACMEHost = "vault.guildedthorn.arpa";
    locations = {
      "/" = { proxyPass = "http://127.0.0.1:8222"; proxyWebsockets = true; };
      "^~ /admin" = {
        proxyPass = "http://127.0.0.1:8222";
        extraConfig = '' allow 172.16.25.3; allow 192.168.1.6; allow 192.168.1.74; allow 10.10.10.4; deny all; '';
      };
    };
  };
};
```

**Admin panel restricted to**:
- `172.16.25.3` (nixos workstation)
- `192.168.1.6` (nixos legacy)
- `192.168.1.74` (Mac Pro)
- `10.10.10.4` (WireGuard)

## Admin Token Command

```nix
showAdminToken = pkgs.writeShellApplication {
  name = "vault-admin-token";
  text = ''
    if [[ $EUID -ne 0 ]]; then exit 1; fi
    if [[ ! -s /var/lib/vaultwarden/initial-admin-token ]]; then exit 1; fi
    tr -d '\n' < /var/lib/vaultwarden/initial-admin-token; printf '\n'
  '';
};
```

```bash
# Usage
vault-admin-token
# Output: <raw base64 token>
```

## Backup

```nix
thorn.backup = lib.mkIf backupReady {
  enable = true;
  schedule = "*-*-* 03:50:00";
  paths = [ stateDirectory ];
  quiesceServices = [ "vaultwarden.service" ];
  restorePaths = [ "${stateDirectory}/db.sqlite3" ];
  restoreValidationCommand = ''
    sqlite3 "$RESTORE_ROOT${stateDirectory}/db.sqlite3" 'PRAGMA integrity_check;'
    | grep --fixed-strings --line-regexp ok >/dev/null
  '';
};
```

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (vault role)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (admin token)
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]

---

*Source: `modules/services/vaultwarden.nix` (171 lines)*