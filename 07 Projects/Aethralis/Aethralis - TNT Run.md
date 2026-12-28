---
summary: "TNT Run subproject of Aethralis: collapsing-void arena gameplay, plugin rules, and production deployment."
status: active
tags: [projects, aethralis, minecraft, tntrun]
---

## Purpose

Document the TNT Run game server as a subproject of Aethralis: the plugin's arena and round loop, configuration, and production deployment.

## Summary

TNT Run is a solo-friendly collapsing-floor minigame behind Aethralis's Velocity proxy. The Kotlin/Paper plugin [Aethralis/aethralis-tntrun](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-tntrun) (`net.aethralis.tntrun.AethralisTntRunPlugin`, API 26.3, `load: STARTUP`) generates a pure void world with three stacked rectangular wool floors. Every 5 seconds random columns vanish on every floor simultaneously; players drop through holes and are eliminated below `elimination-y`. It runs as one static `mc-tntrun` Deployment in namespace `mc`, listed as `tntrun` in Velocity and the lobby server selector.

## Arena and Round Loop

- **Void generator (`Aethralis-TntRun`)**: `TntRunChunkGenerator` generates pure void; the plugin builds the floors itself on world load. `prod/config/tntrun-bukkit.yml` binds `worlds.world.generator: Aethralis-TntRun`.
- **Floors**: 3 stacked `white_wool` floors of 15×21 blocks centred on (0, y, 0), topmost at y=64 with 8-block vertical spacing (y=64, 56, 48). Each wave removes 5 random intact columns per floor at once; `fuse-seconds: 0` means blocks vanish instantly with an explosion sound (optional `primed-block: red_wool` fuse mode exists).
- **Phase machine** (1-tick scheduler): `WAITING` → `COUNTDOWN` (3s, auto-start at `min-players: 1`) → `RUNNING` → `ENDED` (10s intermission) → `WAITING` with a full arena rebuild. Eliminated players spectate from y=84; `elimination-y: 40` eliminates anyone below the bottom floor. The last survivor wins; with one player, elimination resets and starts the next round immediately.
- **Protection**: building and block breaking disabled, PvP disabled (pure platforming), hunger disabled. Live action bar shows round number, alive count, current floor, and seconds to the next wave.
- **Commands**: `/tntrun start`, `/tntrun stop`, `/tntrun reset` (admin), `/lobby` for returning to the proxy, and `/party` commands via the shared party library. Lobby-plugin dependencies are loaded through `aethralis-manager`.

## Production Deployment

- `prod/config/tntrun-server.properties.tmpl`: `level-type=flat`, `motd=Aethralis`, `max-players=24` (matching `game.max-players: 24`), `view-distance=6`, `online-mode=false`, RCON on `:25575`, `white-list=true`, `enforce-whitelist=true`.
- `prod/config/tntrun-paper-global.yml.tmpl` enables Velocity modern forwarding (`online-mode: true`) with `__FORWARDING_SECRET__` substituted at startup.
- `prod/config/tntrun-plugin-pins.txt` pins `aethralis-tntrun.jar` plus ViaVersion/ViaBackwards 5.13.2 with SHA-256 checksums, fetched and verified by the container entrypoint.
- `prod/tntrun-deployment.yaml`: 1 replica, `strategy: Recreate` (the world regenerates on start, so a surge pod adds nothing), `image: localhost/guildedthorn/mc-tntrun:<TNTRUN_TAG>`, ConfigMap `mc-tntrun-config` mounted read-only over `/opt`, `envFrom` for `mc-secrets` and `mc-rabbit-credentials`. `prod/tntrun-service.yaml` exposes ClusterIP `:25565` and `:25575` as `mc-tntrun`.
- The image is built by `modules/services/mc-tntrun.nix` (2G heap, JDK 25, Paper); `mc-tntrun-install.service` imports it into k3s and publishes `TNTRUN_TAG` to `/etc/mc-image-tags/tntrun.env` before `mc-lobby-install` runs the Gitops apply.
- Whitelist and ops mirror `hosts/minebox/mc-tntrun.nix` (real + offline `GuildedThorn` UUIDs and `Thorn00`–`Thorn49` load-test bots); `prod/config/tntrun-ops.json` grants level 4 to both `GuildedThorn` UUIDs.

## Related

- [[07 Projects/Aethralis/Aethralis - Overview|Aethralis Overview]]
- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]
- [[07 Projects/Aethralis/Aethralis - Lobby and Velocity|Aethralis Lobby and Velocity]]
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]]
- [[07 Projects/Aethralis/Aethralis - Shared Libraries|Aethralis Shared Libraries]]
