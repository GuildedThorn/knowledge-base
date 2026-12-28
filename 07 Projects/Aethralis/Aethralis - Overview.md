---
summary: "Current architecture, repositories, subprojects, Gitops deployment, and operational constraints of the Aethralis Minecraft network."
status: active
tags: [projects, aethralis, minecraft]
---

## Purpose

Document all of Aethralis as it currently stands: the Minecraft network's hosts, services, subprojects, repositories, and deployment workflows.

## Summary

Aethralis is a self-hosted Minecraft network running on `minebox` (`172.16.25.102`) under k3s + Agones 1.61.0. Players enter through a Velocity proxy (`:25565`) into an Agones-autoscaled lobby Fleet, from which they can transfer to the HCF and TNT Run game servers; a standalone dev server runs on `:25566`. The whole network is Kotlin/Paper 26.3 (Java 25), with a shared set of Gradle libraries published as snapshots to Reposilite on `granite`.

Responsibility is split deliberately between two repos:

- **ThornixOS** owns the host base (k3s, Agones chart, firewall, sops secrets, metrics/monitoring) and builds the content-addressed container images (Paper/Velocity JARs, JVM, entrypoints, baked fallback config) via `modules/services/mc-*.nix` and `lib/mc/*`.
- **[Aethralis/aethralis-mc](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-mc)** on LAN Forgejo owns Gitops manifests, runtime ConfigMaps (Velocity/Bukkit config, whitelists, ops, plugin pins), Fleet/FAS sizing, the RabbitMQ broker, and the dev overlay. A 60s timer applies it without a Nix build or NixOS commit.

## Network Topology

| Workload | Kind | Namespace | Exposure | Notes |
| --- | --- | --- | --- | --- |
| `mc-velocity` | Deployment (1 replica) | `mc` | LoadBalancer `:25565` | Proxy, Agones `GameServerAllocation` routing, `mc-velocity` ServiceAccount |
| `mc-lobby` | Agones Fleet (`Packed`, cap 40) + FleetAutoscaler | `mc` | Dynamic pod ports | Warm pool, List policy buffer/min 80, max 160, 30s sync |
| `mc-hcf` | Deployment (1 replica, `Recreate`) | `mc` | ClusterIP `:25565`, RCON `:25575` | Static backend, `Aethralis-HCF` world generator |
| `mc-tntrun` | Deployment (1 replica, `Recreate`) | `mc` | ClusterIP `:25565`, RCON `:25575` | Static backend, `Aethralis-TntRun` void generator |
| `mc-rabbit` | Deployment (1 replica) | `mc` | ClusterIP `:5672` | Ephemeral RabbitMQ transport for the party bus |
| `mc-dev` | Deployment (1 replica, `Recreate`) | `mc-dev` | hostPort `:25566` | Standalone Paper server, no Agones/Velocity |

Supporting infrastructure:

- MongoDB on `granite` (`172.16.25.4:27017`, database `aethralis`) persists HCF factions and deathban lives when `MONGO_HOST` is set; dev has no `MONGO_HOST` and uses local JSON files.
- Reposilite at `https://reposilite.guildedthorn.arpa` stores private `net.aethralis` plugin snapshots and releases; Forgejo at `https://forgejo.guildedthorn.arpa/Aethralis` hosts source and Hydra CI consumes its webhooks.
- Secrets: `mc-secrets` (`FORWARDING_SECRET`, `RCON_PASSWORD`, `REPOSILITE_*`) is created by the `mc-lobby-install` / `mc-dev-install` oneshots from sops-managed ThornixOS secrets; `mc-rabbit-credentials` and `mc-mongo-credentials` are Gitops-owned Secrets in `aethralis-mc`.

## Subprojects

- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]] — hardcore factions, claims/DTR, deathban, combat tag, staff mode, MongoDB persistence, and live gameplay E2E harnesses.
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]] — collapsing-floor minigame in a generated void world, solo-friendly round loop.
- [[07 Projects/Aethralis/Aethralis - Lobby and Velocity|Aethralis Lobby and Velocity]] — proxy routing, Agones allocator/sidecar autoscaling loop, lobby navigator and protection.
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]] — `aethralis-mc` overlay layout, image-tag rewrite, config/rollout mechanics, dev server snapshot sync.
- [[07 Projects/Aethralis/Aethralis - Shared Libraries|Aethralis Shared Libraries]] — Kotlin/Gradle library modules, Hydra CI, and Reposilite publishing.

## Repositories

The Forgejo `Aethralis` org holds 19 public repositories:

- **Deployable plugins (Paper, `net.aethralis`)**: `aethralis-hcf`, `aethralis-tntrun`, `aethralis-lobby`, `aethralis-velocity`.
- **Shared Kotlin libraries**: `aethralis-manager`, `aethralis-combat-manager`, `aethralis-command`, `aethralis-database`, `aethralis-datamanager`, `aethralis-knockback`, `aethralis-language`, `aethralis-network`, `aethralis-party`, `aethralis-rabbit`, `aethralis-requests`, `aethralis-scoreboard`, `aethralis-tag-store`.
- **Infrastructure and scaffolding**: `aethralis-mc` (Gitops manifests), `plugin-template` (new plugin skeleton).
- `aethralis-mc` is also mirrored in purpose by the ThornixOS modules `modules/services/mc-cluster.nix`, `mc-lobby.nix`, `mc-hcf.nix`, `mc-tntrun.nix`, `mc-dev.nix`, and builders in `lib/mc/`.

## Build and Deployment Shape

- Container images are Nix `dockerTools.buildLayeredImage` builds pinned to `pkgs.jdk25` and `pkgs.papermc`, with content-addressed tags (`prod-<hash>` / `dev-<hash>`) hashed from baked config, entrypoints, and tool versions. The `*-install` oneshots import them with `k3s ctr images import` and write tags to `/etc/mc-image-tags/*.env`.
- Plugin JARs are **not** baked into images. Each container entrypoint reads `/opt/plugin-pins.txt` from a Gitops ConfigMap, fetches each `<dest>|<sha256>|<url>` entry at startup (with machine-scoped netrc credentials for Reposilite), and verifies its SHA-256 before launching the JVM.
- `mc-gitops-sync.timer` (60s, 2m after boot, 15s randomized delay) calls `mc-gitops-apply prod` and, when the dev server is enabled, `mc-gitops-apply dev`. The script pulls `aethralis-mc`, seds the live image tags over `:latest` placeholders, runs `kustomize build | kubectl apply`, and prunes stale hashed ConfigMaps.
- Config edits change ConfigMap hashes and roll Deployments automatically; for the Agones Fleet, `mc-gitops-apply` post-processes the rendered YAML to point the nested Fleet template at the hashed `mc-lobby-config` name, and `strategy: Recreate` rolls the GameServers.
- Tuning a game knob = commit/push to `aethralis-mc` (applied within ~60s). Promoting a plugin release = edit the pin in `aethralis-mc` (or bump a Nix image pin in ThornixOS for JVM/Paper changes). See [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Gitops and Dev Server]] for the exact flows.

## Operational Constraints

- `minCapacity >= bufferSize` for Agones FleetAutoscaler List policy; both are 80 (two warm lobbies of 40), `maxCapacity` 160. Any Fleet `replicas` value other than 2 fights the autoscaler.
- `velocityOnlineMode = false` currently (offline-mode testing while premium-account E2E is pending). Whitelists therefore contain offline UUIDs (`md5("OfflinePlayer:<name>")`) alongside real Mojang UUIDs, plus `Thorn00`–`Thorn49` load-test bots; drop the offline/bot entries when online mode is re-enabled.
- Velocity `read-timeout = 90000` (ms) is load-tested: covers the ~48s allocator retry window plus full lobby boot. Do not lower below ~60s. `login-ratelimit = 0` prevents network-wide join serialization behind the single proxy address.
- HCF's `level-type=normal` must not be the vanilla flat preset: `generator-settings={}` triggers MC-197934. The world generator is bound through `bukkit.yml`, so the plugin loads at `STARTUP` (before `POSTWORLD`).
- All four prod workloads are whitelisted (`white-list=true`, `enforce-whitelist=true`); dev has an open whitelist.
- Gameplay E2E tests in `aethralis-mc/e2e/` drive mineflayer bots against the live Velocity → HCF stack (`region-staff-e2e.js` and `pardon-e2e.js`) plus an RCON helper.

## Related

- [[07 Projects/Projects Index|Projects Index]]
- [[01 Maps/Projects Map|Projects Map]]
- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]]
- [[07 Projects/Aethralis/Aethralis - Lobby and Velocity|Aethralis Lobby and Velocity]]
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]]
- [[07 Projects/Aethralis/Aethralis - Shared Libraries|Aethralis Shared Libraries]]
