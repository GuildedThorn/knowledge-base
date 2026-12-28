---
summary: "HCF subproject of Aethralis: plugin features, generated world, persistence, deployment, and E2E coverage."
status: active
tags: [projects, aethralis, minecraft, hcf]
---

## Purpose

Document the Hardcore Factions (HCF) game server as a subproject of Aethralis: its plugin, gameplay rules, world generation, persistence, and production deployment.

## Summary

HCF is the first playable game mode behind Aethralis's Velocity proxy. The Kotlin/Paper plugin [Aethralis/aethralis-hcf](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-hcf) (`net.aethralis.hcf.AethralisHcfPlugin`, API 26.3, `load: STARTUP`) supplies a custom chunk generator, faction claims with DTR, deathban and lives, combat tagging, staff mode, admin commands, action-bar region popups, and MongoDB-backed persistence. It runs as a single static `mc-hcf` Deployment in namespace `mc`, reached via Velocity's `hcf` upstream and the lobby selector.

## Gameplay and Plugin Features

- **World (`Aethralis-HCF` generator)**: deterministic three-octave value-noise land heightmap (`heightBase 64`, `heightAmplitude 18`, scale `0.02`, clamped 62–96, no oceans), with caves/ores/decorations from vanilla steps. A 150×150 smooth-stone spawn plaza at (0,0) ringed by red wool, four 45-wide smooth-stone cardinal roads, flat aprons (40 blocks around spawn, 20 around roads) blending over 32 blocks into natural terrain. Spawn safe-zone radius 75; warzone (no claims) radius 750; world border radius 3000.
- **Factions (`/f`, `/faction`)**: up to 10 members and 4 claims per member; DTR starts at 1.0, caps at 5.5, and regenerates +1.0 every 60s. Faction state lives in `hcf_factions` when MongoDB is active, else local JSON.
- **Deathban and lives (`/lives`)**: deathban enabled with 3600s ban length and 3 starting lives; lives are stored in `hcf_lives` in MongoDB (or `lives.json` locally). `/hcf pardon <player>` lifts a deathban and relays the pardon across the party bus so all HCF instances converge; `/hcf reload` reloads config, factions, and deathban state; `/hcf` reports status.
- **Combat tag**: 15s tag window managed via `aethralis-combat-manager`.
- **Staff mode (`/staff`, permission `hcf.staff`, default op)**: grants creative + flight and edit rights inside spawn/warzone; pre-staff game mode and inventory are restored on toggle-off, on leaving the allowed area, or on quit. Region transitions emit action-bar popups (spawn → wilderness, claim entry, back to spawn), which the E2E harness asserts by deep-scanning raw packets.
- **Shared systems**: party commands and cross-server party bus (`/party`), scoreboard, knockback, language, command framework, and `aethralis-database`; see [[07 Projects/Aethralis/Aethralis - Shared Libraries|Shared Libraries]].
- **Navigation**: `/lobby` and `/spawn` commands; `/lobby` transfers the player back to an allocated lobby over the proxy plugin-message channel.

## Production Deployment

- `prod/config/hcf-bukkit.yml` binds `worlds.world.generator: Aethralis-HCF` (with `connection-throttle: 0`); `prod/config/hcf-server.properties.tmpl` sets `level-type=normal`, `motd=Aethralis`, `max-players=80`, `view-distance=6`, `online-mode=false`, RCON on `:25575`, and `white-list=true`/`enforce-whitelist=true`.
- `prod/config/hcf-paper-global.yml.tmpl` enables Velocity modern forwarding (`online-mode: true`) using `__FORWARDING_SECRET__` substituted at startup by the container entrypoint.
- `prod/config/hcf-plugin-pins.txt` pins `aethralis-hcf.jar` (plus `viaversion.jar` and `viabackwards.jar` 5.13.2) with SHA-256 checksums; the entrypoint fetches and verifies them before Paper loads the plugins.
- `prod/hcf-deployment.yaml`: 1 replica, `strategy: Recreate`, `image: localhost/guildedthorn/mc-hcf:<HCF_TAG>`, ConfigMap `mc-hcf-config` mounted read-only over `/opt`, and `envFrom` for `mc-secrets`, `mc-rabbit-credentials`, `mc-mongo-credentials`. `prod/hcf-service.yaml` exposes ClusterIP `:25565` and `:25575` as `mc-hcf`.
- The image is built by `modules/services/mc-hcf.nix` using `lib/mc/configs.nix` + `lib/mc/entrypoints.nix`; `mc-hcf-install.service` imports it into k3s and publishes `HCF_TAG` to `/etc/mc-image-tags/hcf.env` before `mc-lobby-install` runs the Gitops apply.
- Ops and whitelists mirror `hosts/minebox/mc-hcf.nix` (real + offline `GuildedThorn` UUIDs, plus `Thorn00`–`Thorn49` load-test bots); `prod/config/hcf-ops.json` grants level 4 to both `GuildedThorn` UUIDs.

## E2E Verification

`aethralis-mc/e2e/` contains live-stack tests against Velocity → HCF:

- `region-staff-e2e.js` / `run-region-staff.sh` — survival baseline, `/staff` creative + flight, exact inventory restore on toggle-off, and action-bar region popups across spawn/wilderness/claim transitions. The bot anchors at a known-safe spawn spot because Paper playerdata persists position and health across sessions.
- `pardon-e2e.js` / `run-pardon.sh` — deathban pardon behaviour.
- `rcon.js` — minimal Source RCON client for ops tasks against `mc-hcf` (RCON is cluster-internal; tunnel via SSH and use `RCON_PASSWORD` from `mc-secrets`).

## Related

- [[07 Projects/Aethralis/Aethralis - Overview|Aethralis Overview]]
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]]
- [[07 Projects/Aethralis/Aethralis - Lobby and Velocity|Aethralis Lobby and Velocity]]
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]]
- [[07 Projects/Aethralis/Aethralis - Shared Libraries|Aethralis Shared Libraries]]
