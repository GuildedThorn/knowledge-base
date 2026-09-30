---
summary: "ThornCloud ACME module: Internal ACME certificates from step-ca on anvil, 24-hour lifetime, hourly renewal with 5m jitter, HTTP-01 on port 80 (only from anvil), bootstrap migration for existing certs."
status: active
tags: [reference, systems, thornixos, acme, step-ca, certificates, tls, pki, anvil]
private: false
---

# ThornCloud ACME (Internal Certificate Authority)

## Overview

ThornCloud ACME module — automatic internal certificates from step-ca on `anvil` (PKI host). 24-hour certificate lifetime, hourly renewal with 5min jitter, HTTP-01 validation only from anvil, bootstrap migration for existing certs.

## Module: `modules/services/thorncloud-acme.nix`

**ACME Server**: anvil (172.16.25.55) — step-ca at `https://anvil.guildedthorn.arpa/acme/thorncloud/directory`

## Configuration Options

```nix
options.thorn.acme = {
  enable = lib.mkEnableOption "automatic certificates from the ThornCloud internal ACME service";

  domain = lib.mkOption {
    type = lib.types.str;
    default = config.networking.fqdn;
    description = "Primary internal DNS name to place on the certificate.";
  };

  extraDomainNames = lib.mkOption {
    type = lib.types.listOf lib.types.str;
    default = [ ];
    description = "Additional internal DNS names to place on the certificate.";
  };

  email = lib.mkOption {
    type = lib.types.str;
    default = "admin@guildedthorn.com";
    description = "Contact attached to the internal ACME account.";
  };

  group = lib.mkOption {
    type = lib.types.str;
    default = "nginx";
    description = "Group allowed to read the issued private key.";
  };

  reloadServices = lib.mkOption {
    type = lib.types.listOf lib.types.str;
    default = [ "nginx.service" ];
    description = "Services reloaded after a successful issuance or renewal.";
  };

  # Bootstrap migration (first deployment only)
  bootstrapCertificate = lib.mkOption {
    type = lib.types.nullOr lib.types.path;
    default = null;
    description = "Existing certificate used until the first ACME order succeeds.";
  };

  bootstrapKey = lib.mkOption {
    type = lib.types.nullOr lib.types.str;
    default = null;
    description = "Runtime path to the existing private key used during migration.";
  };
};
```

## ACME Configuration

```nix
security.acme = {
  acceptTerms = true;
  defaults = {
    email = cfg.email;
    keyType = "ec256";              # EC P-256 keys
    renewInterval = "hourly";       # 24-hour certs → hourly check
    renewJitter = "15m";            # 15min random jitter
    server = "https://anvil.guildedthorn.arpa/acme/thorncloud/directory";
  };
  certs.${cfg.domain} = {
    extraDomainNames = cfg.extraDomainNames;
    group = cfg.group;
    reloadServices = cfg.reloadServices;
    webroot = "/var/lib/acme/acme-challenge";
  };
};
```

## Key Settings

| Setting | Value | Purpose |
|---------|-------|---------|
| **Key Type** | `ec256` | EC P-256 (smaller, faster than RSA) |
| **Renew Interval** | `hourly` | 24-hour cert lifetime → check hourly |
| **Renew Jitter** | `15m` | Random 0-15min delay |
| **ACME Server** | `anvil.guildedthorn.arpa/acme/thorncloud/directory` | step-ca on anvil |
| **Challenge** | HTTP-01 | Port 80, webroot `/var/lib/acme/acme-challenge` |
| **Key Type** | EC P-256 | Smaller, faster than RSA 2048 |

## HTTP-01 Firewall (Only Anvil)

```nix
networking.firewall.extraCommands = ''
  iptables -w -A nixos-fw -p tcp --dport 80 -s 172.16.25.55/32 -j nixos-fw-accept
'';
```

- Port 80 only for ACME HTTP-01 challenge
- **Only anvil (172.16.25.55)** can reach port 80
- All other traffic denied on port 80

## Renewal Timer Precision

```nix
systemd.timers."acme-renew-${cfg.domain}".timerConfig.AccuracySec = lib.mkForce "5m";
```

- Default systemd timer coalescing (1 day) too slow for 24-hour certs
- Forced to 5min accuracy → checks every hour ±5min

## Bootstrap Migration (First Deployment)

```nix
bootstrapConfigured = cfg.bootstrapCertificate != null && cfg.bootstrapKey != null;

system.activationScripts.thorncloudAcmeBootstrap = {
  deps = [ "setupSecrets" ];
  text = ''
    set -eu
    certificate_directory=${lib.escapeShellArg certificateDirectory}
    if [ ! -e "$certificate_directory/acme-success" ]; then
      install -d -m 0750 -o acme -g ${cfg.group} "$certificate_directory"
      install -m 0640 -o acme -g ${cfg.group} \
        ${cfg.bootstrapCertificate} "$certificate_directory/fullchain.pem"
      install -m 0640 -o acme -g ${cfg.group} \
        ${cfg.bootstrapKey} "$certificate_directory/key.pem"
      install -m 0640 -o acme -g ${cfg.group} \
        ${rootCertificate} "$certificate_directory/chain.pem"
      touch "$certificate_directory/acme-success"
      chown acme:${cfg.group} "$certificate_directory/acme-success"
    fi
  '';
};
```

**Migration Flow**:
1. First activation: copies bootstrap cert/key/chain to `/var/lib/acme/<domain>/`
2. Creates `acme-success` marker
3. Subsequent activations: skips (marker exists)
4. After first successful ACME renewal: remove bootstrap options

## Certificate Storage

```
/var/lib/acme/<domain>/
├── fullchain.pem     # Certificate + chain
├── key.pem           # Private key (mode 0640, acme:nginx)
├── chain.pem         # ThornCloud_CA chain
└── acme-success      # Marker file (migration complete)
```

**Permissions**: `acme:nginx`, `0750` dir, `0640` files

## Usage

```nix
# In a service module:
thorn.acme = {
  enable = true;
  domain = "service.guildedthorn.arpa";
  extraDomainNames = [ "alias1.guildedthorn.arpa" "alias2.guildedthorn.arpa" ];
  group = "nginx";
  reloadServices = [ "nginx.service" ];
};
```

## Firewall Requirement

Every host using `thorn.acme` must allow port 80 from anvil:

```nix
networking.firewall.extraCommands = ''
  iptables -w -A nixos-fw -p tcp --dport 80 -s 172.16.25.55/32 -j nixos-fw-accept
'';
```

## Validation

```nix
assertions = [
  { assertion = lib.hasSuffix ".guildedthorn.arpa" cfg.domain; }
  { assertion = (cfg.bootstrapCertificate == null) == (cfg.bootstrapKey == null); }
];
```

- Domain must be `*.guildedthorn.arpa` (internal only)
- Bootstrap cert and key must be provided together

## Certificate Details

| Property | Value |
|----------|-------|
| **Key Type** | EC P-256 (secp256r1) |
| **Lifetime** | 24 hours |
| **Renewal Check** | Hourly ±15min jitter |
| **Challenge** | HTTP-01 (port 80) |
| **CA** | ThornCloud_CA (step-ca on anvil) |
| **Chain** | Includes ThornCloud_CA root |

## Renewal Flow

```
Hourly timer (5m accuracy)
    ↓
ACME client checks cert expiry
    ↓
If < 24h remaining → Request renewal
    ↓
HTTP-01 challenge on port 80
    ↓
Anvil (step-ca) validates → Issues cert
    ↓
ACME client writes new cert/key/chain
    ↓
systemd reloads nginx (and other reloadServices)
    ↓
acme-success marker updated
```

## Related

- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (anvil PKI)
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (certificates)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (nginx, services using ACME)
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (certificates)
- [[01 Maps/Network Map|Network Map]]
- [[02 Systems/ThornixOS Security Services|Security Services]] (anvil-ca)

---

*Source: `modules/services/thorncloud-acme.nix` (142 lines)*