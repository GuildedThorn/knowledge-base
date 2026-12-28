---
summary: "Proxy, lobby pool, and Agones autoscaling loop that route Aethralis players to game servers."
status: active
tags: [projects, aethralis, minecraft, velocity, agones]
---

## Purpose

Document the Velocity proxy and Agones-managed lobby pool: how players are routed, how lobbies scale, and which config knobs govern them.

## Summary

`mc-velocity` is the single entrypoint on `:25565` and `mc-lobby` is a warm Agones Fleet of Paper lobby servers. The two halves implement a Hypixel-style allocation loop over the Agones SDK sidecar and Kubernetes allocation API, with no RCON or kube API access from the lobby container.

## Velocity Proxy

- [Aethralis/aethralis-velocity](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-velocity) (`aethralis-velocity.jar`, pinned by SHA-256 in `prod/config/velocity-plugin-pins.txt`).
- `prod/config/velocity.toml.tmpl`: `bind = "0.0.0.0:25565"`, `motd = "<#09add3>Aethralis"`, `online-mode = false`, modern player-info forwarding via `forwarding.secret`, `read-timeout = 90000`, `login-ratelimit = 0`, `try = ["lobby"]`, forced host `lobby.mc.theroux.local → ["lobby"]`, query disabled.
- Static `[servers]` upstreams: `lobby` (`mc-lobby.mc.svc.cluster.local:25565`), `hcf` (`mc-hcf...`), `tntrun` (`mc-tntrun...`). Dynamic lobby allocations are registered as per-GameServer backends by the plugin.
- `AgonesAllocator.kt` POSTs `GameServerAllocation` requests to the aggregated allocation API with ordered selectors: backfill `Allocated` lobbies with ≥1 free slot first, else take a `Ready` lobby. `scheduling: Packed` bins players into as few lobbies as possible. On `UnAllocated` (fleet briefly empty during respawn) it retries with exponential backoff (~48s window); inactive outside a cluster, where it falls back to static routing.
- `prod/velocity-deployment.yaml` + `velocity-service.yaml`: 1 Deployment with ServiceAccount `mc-velocity` (Role `mc-velocity-allocations` grants `create`/`delete` on `gameserverallocations`), `mc-secrets` envFrom, `mc-velocity-config` over `/opt`, LoadBalancer service on `:25565`.

## Lobby Backend

- [Aethralis/aethralis-lobby](https://forgejo.guildedthorn.arpa/Aethralis/aethralis-lobby) (`net.aethralis.lobby.AethralisLobbyPlugin`, Paper 26.3, `aethralis-lobby.jar` plus ViaVersion/ViaBackwards 5.13.2 pinned in `prod/config/lobby-plugin-pins.txt`).
- `config.yml`: world spawn (`level-type=flat` in `server.properties.tmpl`), protection against build/damage/hunger/weather, a compass "Server Selector" GUI (3 rows) with entries for `hcf` and `tntrun`, `/rank`, `/hcf pardon` relay from the lobby (staff-gated), and Agones sidecar autoscale (`autoscale.enabled: true`, `idle-shutdown-seconds: 120`).
- `AgonesSidecar.kt` talks to the SDK REST gateway on `localhost:9358`: `POST /ready` once `ServerLoadEvent` fires (`health.disabled` on the Fleet, so this is the only path to `Ready`), and `POST /v1beta1/lists/players:addValue` / `:removeValue` on join/quit plus a periodic reconcile. Transfers to game servers remove the player from the list. Allocated lobbies stay allocated until the plugin calls `/shutdown` on an idle-empty server, recycling memory. Inert on a dev server with no sidecar; retries until one appears.

## Autoscaling Shape

- `prod/lobby-fleet.yaml`: Agones `Fleet` `mc-lobby`, `replicas: 2`, `scheduling: Packed`, `strategy: Recreate`, `health.disabled: true`, `lists.players.capacity: 40`, dynamic game port 25565, TCP readiness probe, injected `agones-sdk` sidecar via `rbac.yaml`, `mc-lobby-config` mounted over `/opt`.
- `prod/lobby-autoscaler.yaml`: `FleetAutoscaler` List policy on key `players` with `bufferSize: 80`, `minCapacity: 80`, `maxCapacity: 160`, `fixedInterval.seconds: 30`. Two-lobby buffer is load-tested: a 45-bot wave fills one 40-player lobby in ~16s, faster than a 30s autoscaler sync, so overflow must always find a second Ready lobby.
- `prod/lobby-service.yaml`: static fallback selector on `agones.dev/role`.
- `prod/config/lobby-server.properties.tmpl`: `motd=Aethralis`, `max-players=80`, `view-distance=6`, `online-mode=false`, RCON `:25575`, whitelist enforced; `lobby-paper-global.yml.tmpl` enables Velocity forwarding with `online-mode: false`.

## Constraints

- Keep `minCapacity >= bufferSize` (Agones requirement); both 80 in prod. Any Fleet `replicas` other than 2 fights the autoscaler and causes `Recreate` churn.
- Do not lower Velocity `read-timeout` below ~60s (90000ms covers allocator retry + full lobby boot).
- Offline UUIDs in whitelists exist only while `velocityOnlineMode = false`; remove them when online mode is restored.

## Related

- [[07 Projects/Aethralis/Aethralis - Overview|Aethralis Overview]]
- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]]
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]]
