---
summary: Document the internal-only Herald notification plane and Courier mail service, including boundaries, secrets, and routine checks.
status: active
tags: [systems, mail, notifications]
---

## Purpose

Document the deployed internal mail and notification path formed by Herald and Courier. Canonical addresses and endpoints live in [[05 Network/Host & IP Inventory|Host & IP Inventory]].

## Scope

- `herald`: private ntfy service for authenticated push notifications and SMTP-to-topic conversion.
- `courier`: Stalwart mail and collaboration service used for authenticated internal mail submission.
- Current policy: internal-only. Public Internet mail delivery and inbound public mail are not configured or supported.

## Current State

### Herald

- Self-registration is disabled; unknown callers cannot read or publish topics.
- HTTPS is the preferred publishing path.
- Legacy applications on OPT1 can submit SMTP to Herald. Mail addressed as `ntfy-TOPIC+TOKEN@herald.guildedthorn.arpa` becomes an ntfy notification rather than a mailbox message.
- SMTP-to-topic ingress is firewall-limited to OPT1. Protected topics still require their ntfy token in the recipient address.
- Outgoing ntfy e-mail requests require a verified recipient (`NTFY_SMTP_SENDER_VERIFY=true`).

### Courier

- Runs Stalwart `0.16.14` with its internal directory and RocksDB-backed application state.
- NixOS owns the package, hardened unit, firewall, ThornCloud certificate, and reconciliation tooling. Domains, accounts, and other Stalwart registry settings remain mutable application data.
- Trusted LAN, OPT1, and VPN clients may reach HTTPS and authenticated mail-client listeners. Courier's SMTP port 25 is not admitted by the host firewall.
- The certificate is issued by the internal ThornCloud CA and is not intended for public clients.

### Herald-to-Courier Relay

- Herald authenticates as `herald@guildedthorn.arpa` and submits requested e-mail notifications to Courier over TCP 587 with STARTTLS.
- Herald verifies Courier's hostname and ThornCloud CA chain before accepting new relay credentials.
- The current SMTP credential exists only in `/var/lib/ntfy-sh/courier-relay.env` on Herald. The file is owned by `ntfy-sh`, mode `0600`, and must never be copied into Git or this vault.
- No public sender domain, upstream smart host, or public delivery DNS is configured.

## Security Boundary

- Keep firewall inbound NAT closed for Courier and Herald.
- Keep Courier TCP 25 closed; authenticated submission stays on TCP 587 inside trusted networks.
- Treat `guildedthorn.arpa` addresses as internal identities only.
- The internal-only policy does not by itself prove an outbound network deny. If a hard egress boundary is required, audit Stalwart's mutable outbound strategy and firewall rules, then allow Courier to reach only explicitly approved destinations.

## Operations

Re-enter or rotate the Herald SMTP credential only through the guarded helper:

```sh
ssh -t root@herald herald-configure-courier-relay
```

The helper validates the full username/from addresses, verifies STARTTLS and the ThornCloud CA, proves SMTP authentication, atomically replaces the private environment file, and restarts ntfy only after validation succeeds.

Basic health checks:

```sh
ssh root@herald systemctl is-active nginx ntfy-sh herald-ntfy-admin
ssh root@courier systemctl is-active stalwart
ssh root@herald stat -c '%a %U:%G %n' /var/lib/ntfy-sh/courier-relay.env
```

Expected relay-file ownership is `600 ntfy-sh:ntfy-sh`. Never print the file contents during troubleshooting.

## Data and Recovery

- Herald's ntfy state and relay credential live under `/var/lib/ntfy-sh`.
- Courier's Stalwart registry and mail data live under `/var/lib/stalwart` on the VM disk.
- Courier mail is not currently NAS-backed; do not treat it as the only copy of important mail until a backup or external blob-store plan exists.

## Related

- [[01 Maps/NixOS Map|NixOS Map]]
- [[08 Improvements/External Mail Delivery|External Mail Delivery]]
- [[02 Systems/NixOS - Secrets Strategy|Secrets Strategy]]
- [[05 Network/Host & IP Inventory|Host & IP Inventory]]
- [ntfy e-mail configuration](https://docs.ntfy.sh/config/#e-mail-notifications)
- [Stalwart domains](https://stalw.art/docs/domains/)
