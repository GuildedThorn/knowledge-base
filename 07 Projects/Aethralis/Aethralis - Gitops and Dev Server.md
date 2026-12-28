---
summary: "The aethralis-mc Gitops split, apply pipeline, image-tag rewrite, and the standalone dev server."
status: active
tags: [projects, aethralis, minecraft, gitops]
---

## Purpose

Document the Gitops split between ThornixOS and `aethralis-mc`, the apply pipeline, and how the dev server differs from prod.

## Summary

[Aethralis/aethralis-mc](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-mc) is the fast-moving control plane for the Aethralis network: runtime config, plugin pins, manifests, Fleet/FAS sizing, and the dev overlay. ThornixOS remains authoritative for the host base and the Nix-built container images. `mc-gitops-sync.timer` on `minebox` pulls the repo and applies overlays every 60s so game tuning never requires a Nix build.

## Repository Layout

- `prod/kustomization.yaml` (namespace `mc`): resources for namespace/RBAC, lobby Fleet/FAS/fallback Service, Velocity Deployment/Service, HCF Deployment/Service, TNT Run Deployment/Service, RabbitMQ Deployment/Service/Secret, and `mc-mongo-credentials`; `configMapGenerator` entries for `mc-lobby-config`, `mc-velocity-config`, `mc-hcf-config`, `mc-tntrun-config`.
- `prod/config/`: per-workload `server.properties.tmpl`, `paper-global.yml.tmpl`, `bukkit.yml`, `whitelist.json`, `ops.json`, and `plugin-pins.txt`, plus `velocity.toml.tmpl` and `velocity-plugin-pins.txt`.
- `dev/kustomization.yaml`, `dev/namespace.yaml`, `dev/dev-deployment.yaml`, `dev/config/`: standalone dev server in namespace `mc-dev`.
- `e2e/`: mineflayer gameplay tests and RCON helper against the live prod stack (see [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]).

## Apply Pipeline (`lib/mc/gitops.nix`)

`mc-gitops-sync.service` / `.timer` (OnBootSec 2m, OnUnitActiveSec 60s, RandomizedDelaySec 15s) runs `mc-gitops-apply prod` and, when `thorn.mc-dev.enable` is set, `mc-gitops-apply dev`:

1. Clone `--depth 1` / `fetch` / `reset --hard` of `https://forgejo.guildedthorn.arpa/Aethralis/aethralis-mc.git` into `/var/lib/mc-gitops`.
2. Source `/etc/mc-image-tags/*.env` (written by the Nix `mc-lobby-install`, `mc-hcf-install`, `mc-tntrun-install`, `mc-dev-install` oneshots) and sed the `localhost/guildedthorn/*:latest` placeholders in the manifest image lines with the live content-addressed tags. Kustomize `images:` transforms cannot propagate out of nested kustomizations, hence the direct sed.
3. Run `kustomize build <overlay> > rendered.yaml` and `kubectl apply -f rendered.yaml`.
4. Post-process the rendered `mc-lobby-config-<hash>` reference inside the Fleet's nested template (kustomize only rewrites Deployment refs), so a config edit changes the Fleet spec and `strategy: Recreate` rolls the GameServers.
5. Delete stale hashed ConfigMaps in the overlay's namespace that are no longer referenced by `rendered.yaml`.

`mc-lobby-install.service` applies namespace + RBAC and creates `mc-secrets`, imports the lobby and Velocity images, publishes their tags, calls `mc-gitops-apply`, then waits for `deployment/mc-velocity` to roll out and for the first lobby GameServer to reach `Ready`. All install oneshots retry on failure every 30s so a bad commit cannot permanently wedge activation.

## Deployment Workflows

- **Tune a game knob** (Velocity/Bukkit config, whitelists, Fleet/FAS sizing, replicas, RabbitMQ): edit `aethralis-mc`, commit, push — applied within ~60s. ConfigMap hash changes roll Deployments and (via the Fleet ref rewrite) GameServers.
- **Promote a plugin snapshot/release**: edit `prod/config/*-plugin-pins.txt` with the new `<dest>|<sha256>|<url>` line, commit, push — the ConfigMap hash changes and pods roll, fetching and SHA-256-verifying the new JAR at startup. No ThornixOS commit needed.
- **Change JVM, Paper, or baked fallback config**: bump the Nix inputs in ThornixOS (`modules/services/mc-*.nix`, `lib/mc/*`) → comin builds/activates → install oneshot imports the new image and writes the new tag → next Gitops tick rolls pods.

## Dev Server

- `dev/dev-deployment.yaml`: plain Deployment in namespace `mc-dev`, 1 replica, `Recreate` (hostPort pins one pod at a time), `image: localhost/guildedthorn/mc-lobby:<DEV_TAG>`, game port exposed as hostPort `25566` on `minebox` (`172.16.25.102:25566`), RCON `:25575`, `mc-secrets` envFrom, `mc-dev-config` over `/opt`, writable hostPath `/var/lib/mc-dev/plugins`, and memory request 1024Mi / limit 2048Mi mirroring `thorn.mc-dev.heapGb = 1` (the image bakes `-Xmx1G`; bump both together).
- No Agones Fleet, no SDK sidecar, and no Velocity: `dev/config/paper-global.yml.tmpl` sets `proxies.velocity.enabled: false` so direct LAN joins work, `server.properties.tmpl` sets `motd=Aethralis Dev` and `white-list=false`, `bukkit.yml` disables connection throttling, and `whitelist.json` is empty.
- Plugins are tracked as **floating `0.1.0-SNAPSHOT` jars** from Reposilite (`aethralis-hcf`, `aethralis-lobby`, `aethralis-tntrun`), not pinned in `aethralis-mc`. The `dev` branch of `mc-gitops-apply` reads Reposilite `maven-metadata.xml` using credentials embedded in the Nix script, downloads the current snapshot to the hostPath, removes older duplicate jars (avoids Paper "Ambiguous plugin name"), and restarts `mc-dev` only when the combined jar SHA-256 changes.
- Dev has no `MONGO_HOST`, so HCF state stays in local JSON files; no RabbitMQ broker is deployed in `mc-dev`.

## Related

- [[07 Projects/Aethralis/Aethralis - Overview|Aethralis Overview]]
- [[07 Projects/Aethralis/Aethralis - Lobby and Velocity|Aethralis Lobby and Velocity]]
- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]]
- [[07 Projects/Aethralis/Aethralis - Shared Libraries|Aethralis Shared Libraries]]
