---
summary: "ThornBot Discord bot on thornbot host: Consumes guildedthorn-bot flake, sops-managed env, local RabbitMQ for GuestBookService, EPMD on 0.0.0.0:4369, MemoryDenyWriteExecute=false for .NET CoreCLR."
status: active
tags: [reference, systems, thornixos, thornbot, discord, bot, rabbitmq, dotnet]
private: false
---

# ThornBot Discord Bot

## Overview

ThornBot on `thornbot` host (172.16.25.68, discord-bot role) — Discord bot consuming `guildedthorn-bot` flake's nixosModule, sops-managed environment, local RabbitMQ for GuestBookService.

## Module: `modules/services/thornbot.nix`

**Host**: thornbot (172.16.25.68, discord-bot, production)

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                      ThornBot                               │
│  .NET CoreCLR app (guildedthorn-bot flake)                 │
└─────────────────────┬───────────────────────────────────────┘
                      │
        ┌─────────────┼─────────────┐
        ▼             ▼             ▼
   ┌─────────┐  ┌──────────┐  ┌──────────┐
   │ Discord │  │ RabbitMQ │  │ Lavalink │
   │  API    │  │ (local)  │  │ (audio)  │
   └─────────┘  └──────────┘  └──────────┘
```

## Configuration

```nix
imports = [ inputs.guildedthorn-bot.nixosModules.default ];

config = lib.mkIf (cfg.enable or false) {
  # Entire dotenv as one opaque sops secret
  services.thornbot.environmentFile = lib.mkForce config.sops.secrets.thornbot_env.path;

  # Local RabbitMQ for GuestBookService
  services.rabbitmq = {
    enable = true;
    listenAddress = "127.0.0.1";
    port = 5672;
    configItems = {
      "management.tcp.port" = "-1";  # Disable management API
    };
  };

  # EPMD on 0.0.0.0:4369 (IPv6 disabled on host)
  services.epmd.listenStream = "0.0.0.0:4369";

  # Create RabbitMQ user from sops env before thornbot starts
  systemd.services.thornbot-rabbitmq-user = { ... };

  # MemoryDenyWriteExecute=false for .NET CoreCLR JIT
  systemd.services.thornbot = {
    after = [ "thornbot-rabbitmq-user.service" "rabbitmq.service" ];
    wants = [ "thornbot-rabbitmq-user.service" ];
    serviceConfig.MemoryDenyWriteExecute = lib.mkForce false;
  };
};
```

## Key Components

| Component | Configuration |
|-----------|---------------|
| **Bot** | Consumes `guildedthorn-bot` flake's nixosModule |
| **Secrets** | Single sops secret `thornbot_env` (TOKEN, Discord IDs, Lavalink auth, RabbitMQ creds, Radio config) |
| **RabbitMQ** | Local, loopback-only (127.0.0.1:5672), management API disabled |
| **EPMD** | Listens on `0.0.0.0:4369` (covers 127.0.0.2 for IPv6-disabled host) |
| **RabbitMQ User** | Created from sops env before bot starts |

## RabbitMQ

```nix
services.rabbitmq = {
  enable = true;
  listenAddress = "127.0.0.1";
  port = 5672;
  configItems = {
    "management.tcp.port" = "-1";  # Disable management API
  };
};
```

- Loopback only (no LAN exposure)
- Management API disabled (`management.tcp.port = -1`)
- GuestBookService uses AMQP

## EPMD Configuration

```nix
services.epmd.listenStream = "0.0.0.0:4369";
```

- Host has `enableIPv6 = false`
- RabbitMQ node is `rabbit@thornbot` → NixOS maps hostname to 127.0.0.2
- EPMD on 0.0.0.0 covers both 127.0.0.1 and 127.0.0.2
- Port 4369 not in firewall allowedTCPPorts (LAN-invisible)

## RabbitMQ User Provisioning

```nix
systemd.services.thornbot-rabbitmq-user = {
  after = [ "rabbitmq.service" "sops-nix.service" ];
  before = [ "thornbot.service" ];
  requiredBy = [ "thornbot.service" ];
  script = ''
    set -euo pipefail
    env_file=${config.sops.secrets.thornbot_env.path}
    user=$(sed -n 's/^RabbitMQ__UserName=//p' "$env_file")
    pass=$(sed -n 's/^RabbitMQ__Password=//p' "$env_file")
    rabbitmqctl add_user "$user" "$pass" || true
    rabbitmqctl set_permissions -p / "$user" '.*' '.*' '.*' || true
  '';
  Environment = "HOME=/var/lib/rabbitmq";  # for erlang cookie
};
```

- Reads credentials from sops-decrypted env file
- Idempotent (`|| true`)
- Runs before `thornbot.service`

## .NET CoreCLR JIT Hardening

```nix
systemd.services.thornbot = {
  after = [ "thornbot-rabbitmq-user.service" "rabbitmq.service" ];
  wants = [ "thornbot-rabbitmq-user.service" ];
  serviceConfig.MemoryDenyWriteExecute = lib.mkForce false;
};
```

- `MemoryDenyWriteExecute = false` forced
- .NET CoreCLR JIT needs W+X page transitions
- Upstream flake sets MDWX → SEGVs ~150ms into startup

## SSH

```nix
services.openssh = lib.mkIf (config.services.openssh.enable or false) {
  openFirewall = false;
};
```

- Key-only (handled by thorn-user profile)
- No firewall opening

## Secrets

Single sops secret `thornbot_env` (from `hosts/thornbot/secrets.nix`):

```
TOKEN=<discord_bot_token>
Discord__OwnerId=<owner_id>
Discord__AuditChannelId=<channel_id>
Lavalink__Authorization=<lavalink_password>
RabbitMQ__UserName=<username>
RabbitMQ__Password=<password>
Radio__*  # Radio integration config
```

Materialized by `hosts/thornbot/secrets.nix`, overrides `Resources/config.json`.

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (thornbot role)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]

---

*Source: `modules/services/thornbot.nix` (111 lines)*