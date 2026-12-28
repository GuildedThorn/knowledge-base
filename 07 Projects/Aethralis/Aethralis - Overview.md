---
summary: Document the architecture and Gitops deployment shape of the Aethralis Minecraft network.
status: active
tags: [projects, aethralis, minecraft]
---

## Purpose

Document the architecture and Gitops deployment shape of the Aethralis Minecraft network.

## Summary

Aethralis is a self-hosted Minecraft network on `minebox` (k3s + Agones): a Velocity proxy, Agones-managed lobby, HCF and TntRun game servers, and a dev server. ThornixOS owns the host base (k3s, Agones chart, firewall, metrics, monitoring) and the Nix-built container images with content-addressed plugin pins. Runtime tuning (Velocity/Bukkit config, whitelists, Fleet/FAS sizing, manifests) lives in the Forgejo Gitops repo [Aethralis/aethralis-mc](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-mc), so tuning commits deploy without a Nix build or NixOS commit.

## Architecture

- k3s on `minebox` (server role); prod namespace `mc`, dev namespace `mc-dev`. Agones 1.61.0 controller + allocator installed by `mc-agones-install.service`.
- `mc-velocity`: LoadBalancer on `:25565`; `read-timeout = 90000` covers the allocator retry window (~48s) plus full lobby boot.
- `mc-lobby`: Agones Fleet (Packed, players list cap 40) with a FleetAutoscaler List policy (buffer/min 80, max 160) and a static fallback `lobby-service.yaml`.
- `mc-hcf` (Recreate, ClusterIP, `Aethralis-HCF` chunk generator) and `mc-tntrun` (`Aethralis-TntRun` void generator) mounted over `/opt` with runtime ConfigMaps.
- `mc-dev`: plain Deployment (no Agones), Recreate, hostPort `25566`, "Aethralis Dev" motd, writable hostPath plugins tracking floating Reposilite snapshots.
- `mc-secrets` (`FORWARDING_SECRET`, `RCON_PASSWORD`) are sops-managed in ThornixOS and created by the `mc-lobby-install` / `mc-dev-install` oneshots.

## Deployment

- `mc-gitops-sync.timer` on `minebox` runs every 60s and calls `mc-gitops-apply prod` (plus `dev` when the dev server is enabled), implemented in `lib/mc/gitops.nix`.
- The apply script clones/pulls `https://forgejo.guildedthorn.arpa/Aethralis/aethralis-mc.git`, seds live Nix-built image tags from `/etc/mc-image-tags/*.env` over the `:latest` placeholders, then runs `kustomize build | kubectl apply`. ConfigMap hash changes roll Deployments; the Agones Fleet rolls via `strategy: Recreate`.
- Tune a knob: edit a file in `aethralis-mc`, commit, push — applied within ~60s.
- Promote a plugin release: bump the Nix pin in ThornixOS (`hosts/minebox/mc-*.nix`) → comin builds the image → install oneshot writes the tag to `/etc/mc-image-tags/*.env` → next gitops tick rolls the pods.
- Constraints: `minCapacity >= bufferSize` (both 80); whitelist entries are offline UUIDs while `velocityOnlineMode` is false; do not lower Velocity `read-timeout` below ~60s.

## Related

- [[07 Projects/Projects Index|Projects Index]]
- [[01 Maps/Projects Map|Projects Map]]
