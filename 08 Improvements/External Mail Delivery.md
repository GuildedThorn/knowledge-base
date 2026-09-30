---
summary: Plan a future public outbound-mail bridge for Courier without exposing the current internal Herald and Stalwart services.
status: planned
tags: [improvements, mail, dns]
---

## Purpose

Preserve the steps for adding external e-mail delivery later while keeping the deployed Herald/Courier path internal-only today.

## Current State

This plan is **not implemented**.

- Herald and Courier use internal `guildedthorn.arpa` identities and ThornCloud CA certificates.
- Courier accepts authenticated submission only from trusted networks; public SMTP port 25 and inbound NAT remain closed.
- No public sender domain, external SMTP relay, public MX, SPF, DKIM, or DMARC configuration has been selected for this service.
- The existing internal flow is documented in [[02 Systems/NixOS - Internal Mail and Notifications|Internal Mail and Notifications]].

## Target Design

Start with outbound-only delivery through an authenticated upstream smart host. Keep Stalwart as the internal submission point and avoid public inbound SMTP.

- Use a dedicated public subdomain such as `infra.guildedthorn.com` unless all existing `guildedthorn.com` mail is intentionally being migrated.
- Use a service identity such as `herald@infra.guildedthorn.com`.
- Route local recipients to Stalwart's local store and non-local recipients through the upstream relay.
- Do not change the existing `guildedthorn.com` MX records merely to enable notification delivery.

## Tasks

### 1. Choose the public boundary

- [ ] Confirm whether the first phase is outbound-only. This is the recommended starting point.
- [ ] Choose the exact sender subdomain and upstream SMTP provider.
- [ ] Confirm the provider supports authenticated submission, verified TLS, DKIM signing, and the expected volume.

### 2. Prepare DNS

- [ ] Verify the sender domain with the provider.
- [ ] Publish the provider's exact SPF record and DKIM records.
- [ ] Add DMARC at `_dmarc.<sender-domain>` with `p=none` and an aggregate-report mailbox initially; tighten the policy only after aligned traffic is consistently passing.
- [ ] Add MX only if public inbound mail is deliberately enabled. An outbound-only smart-host design does not require Courier to receive Internet SMTP.
- [ ] Leave direct-delivery A/MX/PTR work out of the first phase; the upstream relay owns its sending IP reputation and reverse DNS.

### 3. Add the Courier relay

- [ ] Create the public Domain and a dedicated service account in Stalwart.
- [ ] Store the upstream SMTP secret as a sops-nix secret for Courier and expose it to Stalwart through the `File` or `EnvironmentVariable` secret variant. Never place the value in this vault or the Nix store.
- [ ] Under **Settings → MTA → Outbound → Routes**, create a Relay `MtaRoute` using the provider hostname and submission port.
- [ ] Require valid TLS (`allowInvalidCerts=false`) and configure the provider's authentication username and secret reference.
- [ ] Update `MtaOutboundStrategy` so local domains use the Local route and external recipients use the new Relay route.
- [ ] Restrict Courier's outbound firewall path to the chosen relay and port where practical.

### 4. Cut Herald over

- [ ] Create `herald@<sender-domain>` before changing Herald.
- [ ] Run `herald-configure-courier-relay` on Herald and enter the new full username and envelope/from address.
- [ ] Keep `NTFY_SMTP_SENDER_VERIFY=true` so authenticated users can send only to verified recipients.

### 5. Validate before declaring it live

- [ ] Send to at least two unrelated external providers and confirm delivery.
- [ ] Inspect the Stalwart outbound queue and events for TLS, authentication, deferrals, or bounces.
- [ ] Confirm the received headers report aligned SPF, DKIM, and DMARC passes for the chosen sender domain.
- [ ] Test a rejected recipient and verify the bounce is visible and actionable.
- [ ] Confirm internal `guildedthorn.arpa` delivery and Herald SMTP-to-topic publishing still work.
- [ ] Verify unauthenticated relay attempts are rejected and no public TCP 25 listener/NAT was introduced.

## Rollback

1. Re-run `herald-configure-courier-relay` with the internal `herald@guildedthorn.arpa` identity.
2. Disable the external `MtaOutboundStrategy` selection and Relay route.
3. Keep Courier TCP 25 and firewall inbound NAT closed.
4. Retain DNS records long enough to diagnose or drain queued messages, then remove provider-specific records if the integration is abandoned.

## Optional Later Phase: Public Inbound Mail

Treat inbound Internet mail as a separate project. It requires a public mail hostname and publicly trusted certificate, deliberate TCP 25 NAT, matching A/MX/PTR DNS, spam and abuse controls, rate limits, monitoring, durable backup, and recovery testing. Do not expose Courier's administration interface publicly.

## Related

- [[01 Maps/Improvements Map|Improvements Map]]
- [[02 Systems/NixOS - Internal Mail and Notifications|Internal Mail and Notifications]]
- [[02 Systems/NixOS - Secrets Strategy|Secrets Strategy]]
- [[05 Network/Host & IP Inventory|Host & IP Inventory]]
- [Stalwart outbound routing](https://stalw.art/docs/mta/outbound/routing/)
- [Stalwart domain DNS records](https://stalw.art/docs/domains/dns-records/)
- [Stalwart DKIM signing](https://stalw.art/docs/mta/authentication/dkim/sign/)
- [Stalwart DMARC](https://stalw.art/docs/mta/authentication/dmarc/)
- [ntfy e-mail configuration](https://docs.ntfy.sh/config/#e-mail-notifications)
