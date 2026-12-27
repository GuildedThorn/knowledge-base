---
summary: Review and activation instructions for the prepared granite Live Sports NixOS patch, including SSH identity and DNS prerequisites.
status: in-progress
tags: [projects, thornixos, granite, media, deployment]
private: false
---

# Live Sports on granite — Deployment

## Prepared change

The companion `ThornixOS-live-sports.patch` adds a named NixOS module and composes it into the existing granite host. It is based on ThornixOS commit `831d025c10b251bca37360fa38a9e7d4476cdaea` and upstream Live Sports commit `08366cfc530b80256aceb6452bff000bf809e0d7`.

An isolated preparation checkout is at `/tmp/thornixos-live-sports`; temporary paths are not durable artifacts. The patch stored beside this note is the durable review artifact. The original ThornixOS checkout is `/home/thorn/Development/GuildedThorn/ThornixOS`. Preparation alone does not mean the host has been changed.

## Blocker: server identity

The remote server currently presents:

```text
SHA256:8iN1iW9Bt2rx9noN7EYIbwVN1khsHbveA+lEeAzHdho
```

This differs from the previously trusted key for granite's address. From granite's physical/VM console or another already trusted management path, run:

```sh
ssh-keygen -lf /etc/ssh/ssh_host_ed25519_key.pub
```

Compare the console result with the presented fingerprint before updating any known-hosts entry. Do not disable strict host-key checking or treat a network keyscan as independent verification. A reinstall can explain a changed key, but that explanation must be verified rather than assumed.

## Apply and review locally

After checking the checkout is still clean apart from intended work, from the original ThornixOS checkout:

```sh
git apply --check '/home/thorn/Development/GuildedThorn/knowledge-base/07 Projects/Live Sports on granite/ThornixOS-live-sports.patch'
git apply '/home/thorn/Development/GuildedThorn/knowledge-base/07 Projects/Live Sports on granite/ThornixOS-live-sports.patch'
git diff -- modules/computers/granite.nix modules/services/live-sports.nix
```

The new module is initially untracked. A plain local Git-flake evaluation excludes untracked files. Either include the new file in your intended Git change before normal flake commands, or evaluate using the explicit `path:` form shown below. Do not accidentally commit unrelated local edits.

```sh
nix flake check path:. --no-build
nix build path:.#nixosConfigurations.granite.config.system.build.toplevel --no-link
```

The OS build validates module composition and can realize the pinned source. It does not execute `podman build`; the image build happens in its systemd prerequisite on the target and needs outbound package/image access. Preserve logs and verify this step independently during activation.

## DNS and TLS prerequisites

Create the internal DNS record `sports.guildedthorn.arpa` pointing to granite's inventory address in the authoritative internal DNS service. This change adds a local mapping on granite only; it does not automatically teach televisions, phones, or other hosts the name. The fleet's forwarding DNS configuration points the internal zone toward its authoritative server; do not create an unrelated competing zone blindly.

The patch merges the hostname into `thorn.acme.extraDomainNames` for the existing Forgejo certificate. Confirm the internal issuer accepts the new name, renewal succeeds, and the served certificate contains it. Clients must trust the internal CA. Test HTTPS with normal certificate verification, not `curl -k` as an acceptance check.

## Activation after identity and build checks

`granite` currently has `deploy=false` and `production=false` in inventory. Publishing a commit alone will not activate this host. Use the existing manual granite deployment workflow from a trusted management connection, deploying the reviewed closure; do not change fleet promotion or inventory just to start this service.

For a reviewed checkout already available on granite, activation is:

```sh
sudo nixos-rebuild switch --flake path:.#granite
```

Run this on granite from that checkout, not on the workstation. The image builder has a 45-minute timeout and constrained CPU/memory; inspect its journal if the first start takes time. If image construction fails, investigate its actual error before retrying. Jellyfin is independently configured and does not require restarting for application image construction.

## Acceptance checks on granite

```sh
systemctl is-active jellyfin nginx podman-live-sports
curl --fail http://127.0.0.1:7000/health
curl --fail https://sports.guildedthorn.arpa/manifest.json
curl --fail --output /dev/null https://sports.guildedthorn.arpa/configure
ss -ltn 'sport = :7000'
sudo podman port live-sports
```

Require a loopback-only host listener for 7000 and no published resolver port. Check that both generated stream URLs and addon URLs use the intended origin. Test the configuration page and manifest from an actual client, then test playback of a chosen provider. Record failures separately: DNS, certificate, server startup, catalog, resolver, upstream provider, and player compatibility are distinct stages.

## Rollback and maintenance

Retain the prior NixOS generation and the previous revision-tagged image during rollout. If activation fails, use the established NixOS generation rollback on granite. Reverting the module removes the new service on the next activation; leave its state directory intact until deciding whether to remove it. Do not delete media or Jellyfin paths as part of this service's cleanup.

To update later, review a new upstream commit, compute/verify its new source hash, rebuild a new revision-tagged image, and rerun checks. Keep the previous image until the new version passes. Initial upstream base/dependency downloads are mutable, so retain the built image or publish it by digest to your own registry if you need exact artifact reproduction.

## Related

- [[02 Systems/ThornixOS Live Sports Service|Service configuration and boundaries]]
- [[02 Systems/ThornixOS Jellyfin Service|Existing Jellyfin configuration]]
- [[granite|Target host]]
- [[01 Maps/Projects Map]]
