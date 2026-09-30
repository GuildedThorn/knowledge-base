---
summary: "Security Workflow on loom: Grafana webhook relay → enriches critical alerts via Loki/Prometheus → creates TheHive cases via REST API, with OpenCTI indicator enrichment. Python relay service, loopback-only on port 9088, Prometheus scrape."
status: active
tags: [reference, systems, thornixos, security, workflow, grafana, thehive, opencti, loki, prometheus, automation, loom]
private: false
---

# Security Workflow Automation

## Overview

Security workflow automation on `loom` (n8n host, 172.16.25.62) — **Grafana webhook relay** that enriches critical security alerts via Loki/Prometheus and creates TheHive cases via REST API, with optional OpenCTI indicator enrichment. Not an n8n workflow — a dedicated Python relay service.

## Module: `modules/services/security-workflow.nix`

**Host**: loom (172.16.25.62, automation, production)

## Architecture

```
Grafana Alert (webhook) → Security Relay (loopback:9088) → Enrichment → TheHive Case
                              |
                              ├─ Loki (logs)     → event context
                              ├─ Prometheus (metrics) → host context
                              ├─ OpenCTI (optional) → threat intel enrichment
                              └─ TheHive API      → case creation
```

## Configuration Options

```nix
options.thorn.securityWorkflow = {
  enable = lib.mkEnableOption "Grafana to OpenCTI and TheHive security workflow";

  theHiveUrl = lib.mkOption {
    type = lib.types.str;
    default = "https://casebook.guildedthorn.arpa";
    description = "Trusted HTTPS base URL for TheHive.";
  };

  theHiveApiKeyFile = lib.mkOption {
    type = lib.types.path;
    description = "Root-readable file containing the TheHive service-account API key.";
  };

  openCtiUrl = lib.mkOption {
    type = lib.types.str;
    default = "https://oracle.guildedthorn.arpa";
    description = "Trusted HTTPS base URL for OpenCTI.";
  };

  openCtiApiTokenFile = lib.mkOption {
    type = lib.types.path;
    description = "Root-readable file containing the OpenCTI read-only service-account token.";
  };

  hmacSecretFile = lib.mkOption {
    type = lib.types.path;
    description = "Root-readable shared key used to authenticate Grafana webhook bodies.";
  };

  backupCatalogFile = lib.mkOption {
    type = lib.types.path;
    description = "Read-only JSON recovery contract consumed by the operations summary.";
  };

  listenPort = lib.mkOption {
    type = lib.types.port;
    default = 9088;
    description = "Loopback-only Grafana webhook and metrics port.";
  };
};
```

## Python Relay Service (`security_alert_relay.py`)

**Compiled as** `thorn-security-relay` shell application:

```bash
thorn-security-relay serve
```

**Flow**:
1. Receives Grafana webhook on `127.0.0.1:9088` (HMAC verified)
2. Enriches alert via Loki (logs) and Prometheus (metrics)
3. Optionally enriches with OpenCTI indicators
4. Creates TheHive case via REST API

**Configuration** (via environment variables):
| Variable | Source | Purpose |
|----------|--------|---------|
| `SECURITY_RELAY_LISTEN_HOST` | `127.0.0.1` | Loopback only |
| `SECURITY_RELAY_LISTEN_PORT` | `9088` | Webhook port |
| `SECURITY_RELAY_THEHIVE_URL` | `thorn.securityWorkflow.theHiveUrl` | TheHive base URL |
| `SECURITY_RELAY_OPENCTI_URL` | `thorn.securityWorkflow.openCtiUrl` | OpenCTI base URL |
| `SECURITY_RELAY_LOKI_URL` | `http://127.0.0.1:3101` | Loki query |
| `SECURITY_RELAY_PROMETHEUS_URL` | `http://127.0.0.1:9091` | Prometheus query |
| `SECURITY_RELAY_BACKUP_CATALOG_FILE` | `thorn.securityWorkflow.backupCatalogFile` | Recovery contract |
| `SECURITY_RELAY_CA_FILE` | `config.security.pki.caBundle` | mTLS CA bundle |

## Credentials (via systemd LoadCredential)

| Credential | File Option | Purpose |
|------------|-------------|---------|
| `thehive-api-key` | `thorn.securityWorkflow.theHiveApiKeyFile` | TheHive service account |
| `opencti-api-token` | `thorn.securityWorkflow.openCtiApiTokenFile` | OpenCTI read-only token |
| `grafana-webhook-hmac` | `thorn.securityWorkflow.hmacSecretFile` | Webhook HMAC secret |

## Systemd Service Hardening

```nix
systemd.services.thorn-security-relay = {
  description = "Enrich critical Grafana security alerts and create TheHive alerts";
  after = [ "network-online.target" ];
  serviceConfig = {
    Type = "simple";
    ExecStart = "${relayPackage}/bin/thorn-security-relay serve";
    Restart = "on-failure"; RestartSec = "5s";
    DynamicUser = true;
    StateDirectory = "thorn-security-relay";
    StateDirectoryMode = "0700";
    LoadCredential = [
      "thehive-api-key:${cfg.theHiveApiKeyFile}"
      "opencti-api-token:${cfg.openCtiApiTokenFile}"
      "grafana-webhook-hmac:${cfg.hmacSecretFile}"
    ];
    AmbientCapabilities = "";
    CapabilityBoundingSet = "";
    LockPersonality = true;
    MemoryDenyWriteExecute = true;
    NoNewPrivileges = true;
    PrivateDevices = true;
    PrivateTmp = true;
    ProtectClock = true;
    ProtectControlGroups = true;
    ProtectHome = true;
    ProtectHostname = true;
    ProtectKernelLogs = true;
    ProtectKernelModules = true;
    ProtectKernelTunables = true;
    ProtectProc = "invisible";
    ProtectSystem = "strict";
    RemoveIPC = true;
    RestrictAddressFamilies = [ "AF_INET" "AF_INET6" ];
    RestrictNamespaces = true;
    RestrictRealtime = true;
    RestrictSUIDSGID = true;
    SystemCallArchitectures = "native";
    UMask = "0077";
    MemoryMax = "256M";
    TasksMax = 64;
  };
};
```

## Prometheus Monitoring

```nix
services.prometheus.scrapeConfigs = lib.mkAfter [
  {
    job_name = "security-relay";
    static_configs = [ { targets = [ "127.0.0.1:9088" ]; } ];
    metrics_path = "/metrics";
  }
];
```

## Python Relay Source (`security_alert_relay.py`)

**Key functions**:
- `serve` — HTTP server on `127.0.0.1:9088`
- HMAC verification of Grafana webhook
- Loki query for alert context (`SECURITY_RELAY_LOKI_URL`)
- Prometheus query for host metrics (`SECURITY_RELAY_PROMETHEUS_URL`)
- TheHive case creation via REST API
- OpenCTI indicator enrichment (optional)
- Prometheus `/metrics` endpoint for Prometheus scraping

## Unit Tests (`security_alert_relay_test.py`)

```nix
relayTests = pkgs.runCommand "thorn-security-relay-tests" { nativeBuildInputs = [ pkgs.python3 ]; } ''
  export PYTHONPATH=${./.}
  python3 ${relayTestsSource}
  touch "$out"
'';
```

Run at build time via `system.checks = [ relayTests ];`.

## Network

- **Listen**: `127.0.0.1:9088` (loopback only)
- **Firewall**: Not opened (loopback only)
- **Grafana**: Configured to POST to `http://loom.guildedthorn.arpa:9088/webhook` with HMAC

## Not n8n

Despite being on `loom` (n8n host), this is a **standalone Python relay service**, not an n8n workflow. It runs as a systemd service with DynamicUser hardening.

## Related

- [[02 Systems/ThornixOS Platform Services|Platform Services]] (n8n on loom)
- [[02 Systems/ThornixOS Security Services|Security Services]] (suricata, zeek, velociraptor, opencti)
- [[11 Security/Threat Intel/threat-intel-index|Threat Intel Index]] (OpenCTI)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (TheHive/Casebook)
- [[01 Maps/Security Map|Security Map]]
- [[01 Maps/Network Map|Network Map]]

---

*Source: `modules/services/security-workflow.nix` (154 lines)*