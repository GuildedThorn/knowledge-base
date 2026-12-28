---
summary: "Kotlin/Gradle library modules, Hydra CI, and Reposilite snapshot publishing behind the Aethralis plugins."
status: active
tags: [projects, aethralis, minecraft, kotlin]
---

## Purpose

Document the shared Kotlin library layer that backs the Aethralis Paper and Velocity plugins, plus the CI/artifact pipeline that publishes them.

## Summary

Every Aethralis plugin is a Kotlin/Gradle project targeting Paper API 26.3 on JDK 25, with Nix `flake.nix` wrappers so Hydra CI can build and test them. Common functionality is factored into 13 `net.aethralis.*` library repositories in the [Forgejo Aethralis org](https://forgejo.guildedthorn.arpa/Aethralis); green Hydra checks publish floating `0.1.0-SNAPSHOT` artifacts to Reposilite on `granite`.

## Library Modules

- `aethralis-manager` — `ManagerPluginBase`, `Manager`, `ManagerHandler`, auto-loader for no-arg manager classes and prefixed logging; used by HCF, TNT Run, and Lobby plugins.
- `aethralis-command` — `BaseCommand`, `SubCommand`, `CommandTrait` command framework used by HCF and Lobby.
- `aethralis-database` — `Database`, `DatabaseFactory`, query/batch abstractions with `MemoryBackend` and `MongoBackend`; powers HCF faction/lives persistence when `MONGO_HOST` is set.
- `aethralis-datamanager` — per-player session lifecycle (`PlayerSession`, `SessionDependency`, player settings UI options).
- `aethralis-party` / `aethralis-rabbit` — cross-server party bus: `PartyBus`, topic-exchange events, RabbitMQ connection/factory, server notifier and request/reply messaging via `mc-rabbit` in namespace `mc`.
- `aethralis-combat-manager` — combat tag tracking and `CombatEndEvent` (used for HCF's 15s combat tag).
- `aethralis-knockback` — configurable knockback listener.
- `aethralis-language` — translation/message ID layer (`Language`, `Translatable`, `LanguageMeta`).
- `aethralis-network` — server/network player metadata and session settings.
- `aethralis-requests` — timed player request lifecycle (`Request`, `RequestHolder`, accept/send events).
- `aethralis-scoreboard` / `aethralis-tag-store` — scoreboard lines/titles and reusable score tags.
- `plugin-template` — skeleton for new Paper plugins.

## Build and CI Shape

- Each plugin/library repo carries `build.gradle.kts`, `settings.gradle.kts`, `gradle.properties` (version `0.1.0-SNAPSHOT`), Gradle wrapper, and a generated `flake.nix` / `flake.lock` exposing `packages.<system>.default` (build), `.release` (`-Penv=prod build`), `.publish` (build + publish to Reposilite), and `checks.<system>.build` / `.release`.
- Hydra CI on `forge` evaluates the Forgejo jobsets via webhooks; `checks.build` runs build + test and publishes the floating snapshot, so a green jobset equals a published dev snapshot. `nix flake check` locally publishes the same artifact.
- Hydra's Nix settings allow `https://forgejo.guildedthorn.arpa/` and `git+https://...`, run with `sandbox = false` because Gradle builds need network access to Reposilite, PaperMC, and Maven Central (sibling `net.aethralis` deps are mutable snapshots and cannot be vendored with stable hashes), and share `/var/lib/hydra-gradle-home` as a common Gradle module cache to avoid Maven Central 429 rate limits.
- Reposilite at `https://reposilite.guildedthorn.arpa` is fronted by nginx on `granite` using the shared ThornCloud/Anvil CA certificate; the merged truststore is injected into Gradle's JVM args during builds, and container entrypoints carry the same CA chain.

## How Plugins Reach Production

1. Green Hydra check publishes `net.aethralis:<artifact>:0.1.0-SNAPSHOT` to Reposilite with a timestamped jar name.
2. **Dev**: `mc-gitops-apply dev` pulls the latest snapshot for `aethralis-hcf`, `aethralis-lobby`, and `aethralis-tntrun` into `/var/lib/mc-dev/plugins` and restarts `mc-dev` when the jar set changes.
3. **Prod**: edit the SHA-256 pin in `aethralis-mc/prod/config/*-plugin-pins.txt` to point at the published jar, commit, push — the ConfigMap hash changes and the workload rolls, with the entrypoint verifying the checksum before Paper loads it.

## Related

- [[07 Projects/Aethralis/Aethralis - Overview|Aethralis Overview]]
- [[07 Projects/Aethralis/Aethralis - HCF|Aethralis HCF]]
- [[07 Projects/Aethralis/Aethralis - TNT Run|Aethralis TNT Run]]
- [[07 Projects/Aethralis/Aethralis - Gitops and Dev Server|Aethralis Gitops and Dev Server]]
