---
summary: "ThornixOS secrets management: sops-nix with age encryption, per-host secrets.yaml + shared telemetry-secrets.yaml, SSH host keys as age recipients, sops templates for config files, velociraptor client separate sops file, PKI via step-ca on anvil, ACME via thorncloud-acme, certs in /etc/ssl/certs."
status: active
tags: [reference, systems, thornixos, secrets, sops, age, encryption, pki, acme]
private: false
---

# ThornixOS Secrets Strategy

## Overview

**Tool**: `sops-nix` with **age** encryption (primary) + PGP fallback
**Key source**: SSH host ED25519 key (`/etc/ssh/ssh_host_ed25519_key`) → age recipient
**Per-host secrets**: `hosts/<host>/secrets.yaml` (age-encrypted to host's SSH key)
**Shared secrets**: `hosts/shared/telemetry-secrets.yaml` (encrypted to 28 fleet host keys + 2 PGP)
**Velociraptor client**: Separate `velociraptor-client.sops` per host
**Templates**: `sops.templates.*` render decrypted secrets into config files
**PKI**: step-ca on anvil (ThornCloud_CA) → ACME for *.guildedthorn.arpa, mTLS for Alloy/Velociraptor/n8n

## Secret Files

| File | Scope | Recipients | Purpose |
|------|-------|------------|---------|
| `hosts/<host>/secrets.yaml` | Per-host | Host's SSH host key (age) + 1 PGP | Gmail app passwords, wakatime, OFTC cert, telemetry reader key, wakatime.cfg template |
| `hosts/<host>/velociraptor-client.sops` | Per-host | Host's SSH key | Velociraptor client enrollment credentials |
| `hosts/shared/telemetry-secrets.yaml` | Fleet (28 prod) | 28 age recipients (all prod hosts) + 1 PGP | `telemetry_writer_key` for Alloy → Loki mTLS |
| `hosts/<host>/backup-secrets.yaml` | Per-host (17 managed) | Host's SSH key | Restic password, S3 access/secret keys, S3 env template |
| `certs/ThornCloud_CA.crt` | Public | — | Root CA cert (installed fleet-wide via `security.pki.certificates`) |
| `certs/telemetry-writer.crt` | Fleet | — | Fleet writer cert (signed by ThornCloud_CA, used by Alloy) |

## Age Recipients (from SSH Host Keys)

Each host's `ssh_host_ed25519_key.pub` → age public key via `ssh-to-age`. The `sops-nix` module automatically derives age recipient from `/etc/ssh/ssh_host_ed25519_key`.

**Shared file (`telemetry-secrets.yaml`)** has 28 age recipients (one per production host) + 1 PGP key (`fp: 3E2AD2D2A175671C2924D74ECDDB953CD893FC5C`).

## Secret Inventory (nixos host)

| Secret | Owner | Consumed By | Template |
|--------|-------|-------------|----------|
| `wakatime_api_key` | thorn | `~/.wakatime.cfg` | `sops.templates.wakatime.cfg` |
| `gmail_guildedthorn_app_password` | thorn | neomutt/mbsync/msmtp, matcha | Direct file read via `passwordCommand` |
| `gmail_opticalpvpx_app_password` | thorn | neomutt/mbsync/msmtp, matcha | Direct file read |
| `gmail_jamieduddleston2_app_password` | thorn | neomutt/mbsync/msmtp, matcha | Direct file read |
| `oftc_client_cert` | thorn | WeeChat (CertFP) | Direct file read |
| `telemetry_reader_key` | thorn | CRT Loki/Prometheus queries | Direct file read |

## Template: wakatime.cfg

```nix
sops.templates."wakatime.cfg" = {
  content = ''
    [settings]
    api_key = ${config.sops.placeholder.wakatime_api_key}
    api_url = https://wakapi.dev/api
  '';
  path = "/home/thorn/.wakatime.cfg";
  owner = "thorn";
};
```

Renders decrypted `wakatime_api_key` into `~/.wakatime.cfg` on activation.

## Gmail App Passwords (3 accounts)

Used by:
1. **neomutt/mbsync/msmtp** (`hosts/nixos/home.nix` → `mkGmailAccount`): `passwordCommand = "cat ${osConfig.sops.secrets.${secretName}.path}"`
2. **matcha** (`modules/home-manager/matcha.nix`): `secretPath = osConfig.sops.secrets.gmail_*_app_password.path`

No manual re-entry — both read decrypted file directly off disk.

## OFTC WeeChat CertFP

- `oftc_client_cert`: PEM with client cert + private key concatenated
- WeeChat reads directly off disk
- Register once with NickServ: `/msg NickServ CERT ADD` (after rebuild with cert loaded)

## Telemetry Reader Key (CRT)

- `telemetry_reader_key`: mTLS client cert for CRT's direct Loki/Prometheus queries
- Public cert in `certs/`; nginx on soc grants this CN query endpoints only (no push/remote-write/admin)

## Velociraptor Client Secrets

**File**: `hosts/<host>/velociraptor-client.sops` (per host)
- Enrollment credentials for Velociraptor server (hound)
- Decrypted by `sops-nix` → placed in credential directory for `velociraptor-client` service

## Backup Secrets (17 managed hosts)

**File**: `hosts/<host>/backup-secrets.yaml` (per host)
- `thorn_backup_restic_password`
- `thorn_backup_s3_access_key_id`
- `thorn_backup_s3_secret_access_key`
- Template: `thorn-backup-s3.env` → `AWS_ACCESS_KEY_ID`, `AWS_SECRET_ACCESS_KEY`
- Used by restic backup service + weekly restore test

## PKI: ThornCloud_CA (step-ca on anvil)

**Host**: anvil (172.16.25.55)
**Service**: `services.step-ca` (via `anvil-ca.nix`)
**Root CA**: Offline (ThornCloud_CA)
**Intermediate**: Online on anvil
**Provisioners**:
- **ACME**: for *.guildedthorn.arpa (used by loom, anvil, etc. via `thorncloud-acme.nix`)
- **SSH Certificate**: host + user certs (short-lived, principal-based)
- **mTLS**: Alloy, Velociraptor, n8n client certs

**Fleet trust**: `certs/ThornCloud_CA.crt` installed on all hosts via `security.pki.certificates`

## ACME via thorncloud-acme.nix

**Module**: `modules/services/thorncloud-acme.nix`
**Used by**: loom (n8n), anvil (step-ca), others
**Options**:
```nix
thorn.acme = {
  enable = true;
  domain = "loom.guildedthorn.arpa";
  group = config.services.nginx.group;
  reloadServices = [ "nginx.service" ];
};
```
- ACME challenge via step-ca on anvil
- Certs → `/var/lib/acme/<domain>/`
- Nginx reloads on renewal

## Certificates on Hosts

| Cert | Path | Purpose |
|------|------|---------|
| ThornCloud_CA.crt | `/etc/ssl/certs/ThornCloud_CA.crt` | Trust anchor for all mTLS |
| telemetry-writer.crt | `/var/lib/sops-nix/telemetry-writer.crt` | Alloy client cert (loaded via systemd `LoadCredential`) |
| telemetry-writer.key | `/var/lib/sops-nix/telemetry-writer.key` | Alloy client key (sops secret) |
| Host SSH cert | `/etc/ssh/ssh_host_ed25519_key-cert.pub` | SSH host auth (short-lived, step-ca signed) |
| User SSH cert | `~/.ssh/id_ed25519-cert.pub` | SSH user auth (principal=thorn) |

## Secret Rotation

| Secret | Rotation | Method |
|--------|----------|--------|
| Gmail app passwords | As needed | Update sops file, rebuild host |
| OFTC client cert | Annual / on compromise | Generate new cert, update sops, `/msg NickServ CERT ADD` |
| Telemetry writer key | Annual | Re-encrypt `telemetry-secrets.yaml` to all 28 host keys, rebuild fleet |
| Restic passwords | Annual | Update per-host `backup-secrets.yaml`, rebuild host |
| Velociraptor enrollment | On compromise | Re-enroll client, update `velociraptor-client.sops` |
| step-ca root CA | Multi-year | Offline ceremony, re-sign intermediate, distribute new CA cert |
| SSH host certs | Daily (short-lived) | step-ca SSH provisioner auto-renews |

## sops-nix Configuration (per host)

```nix
{ config, ... }:
{
  sops.defaultSopsFile = ./secrets.yaml;
  sops.age.sshKeyPaths = [ "/etc/ssh/ssh_host_ed25519_key" ];
  # secrets and templates declared here
}
```

**Key derivation**: `sops-nix` reads `/etc/ssh/ssh_host_ed25519_key` (private) → derives age private key → decrypts secrets encrypted to corresponding age public key.

## Adding a New Host

1. Generate SSH host keys (automatic on first boot)
2. Extract age public key: `ssh-to-age -private < /etc/ssh/ssh_host_ed25519_key > /dev/null` (or `age-keygen -y`)
3. Add recipient to `hosts/shared/telemetry-secrets.yaml` (re-encrypt for all 28+1)
4. Create `hosts/<host>/secrets.yaml` with host-specific secrets
5. Create `hosts/<host>/velociraptor-client.sops`
6. Create `hosts/<host>/backup-secrets.yaml` (if managed backup)
7. Add host to `hosts/inventory.nix`
8. Run `sops updatekeys` on shared files if recipient set changed

## Security Properties

- **No secrets in Nix store**: `sops-nix` decrypts at activation → files in `/run/secrets/` or `/run/credentials/`
- **SSH host key as age key**: No separate age key management; rotates with host key
- **Per-host isolation**: Each host only decrypts its own `secrets.yaml` + shared fleet secrets
- **Templates**: Render at activation, never touch Nix store
- **velociraptor client**: Separate sops file (different threat model)
- **Backup secrets**: Separate per-host file (different rotation schedule)

## Emergency Procedures

| Scenario | Action |
|----------|--------|
| Host compromised | 1. Revoke SSH host cert (step-ca) 2. Re-encrypt shared secrets without host's key 3. Rebuild all hosts 4. Rotate all per-host secrets |
| anvil (CA) compromised | 1. Offline root CA ceremony 2. New intermediate on new anvil 3. Re-issue all certs 4. Distribute new `ThornCloud_CA.crt` fleet-wide |
| Telemetry writer key leaked | 1. Generate new key 2. Re-encrypt `telemetry-secrets.yaml` 3. Rebuild all 28 prod hosts |
| Backup credential leaked | 1. Rotate S3 creds in SeaweedFS on `granite` 2. Update per-host `backup-secrets.yaml` 3. Rebuild affected hosts |

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|ThornixOS Platform Services]]
- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]]
- [[02 Systems/NixOS - Secrets Strategy|NixOS - Secrets Strategy]]
- [[02 Systems/NixOS - Host Layout|Host Layout]]
- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]]