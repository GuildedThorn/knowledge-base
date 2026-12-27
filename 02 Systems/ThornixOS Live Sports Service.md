---
summary: Prepared Live Sports deployment beside Jellyfin on granite; activation awaits SSH identity verification and DNS readiness.
status: planned
tags: [systems, thornixos, media, sports, streaming, granite]
private: false
---

# Live Sports on granite

## Purpose

Host [rajhodedara/live-sport-plugin](https://github.com/rajhodedara/live-sport-plugin) on the same NixOS machine as Jellyfin. The application serves Nuvio/Stremio add-on endpoints and a web interface. It is a separate service; this deployment does not import channels into Jellyfin.

## Current state

Deployment preparation began on 2026-11-10. The authoritative local ThornixOS configuration places Jellyfin on `granite`, using the native NixOS Jellyfin service and nginx. Some older device notes describe every service as a container; the current `modules/services/jellyfin.nix` is the reference for Jellyfin's actual declared configuration.

The prepared change is in [[07 Projects/Live Sports on granite/Deployment|the deployment runbook and patch]]. It is not an activated service. The proposed hostname is `sports.guildedthorn.arpa`, matching the host's internal media-service naming. Client choice and hostname can be adjusted before activation.

**Remote deployment is blocked by SSH identity verification.** The saved key for granite's address differs from the server's presented key. Verify the fingerprint through the server console before changing trust records or connecting. The observed fingerprint and exact verification command are in the runbook.

## Prepared architecture

| Component | Declaration |
|---|---|
| Target | Existing `granite` configuration; see [[05 Network/Host & IP Inventory|host inventory]] |
| New module | `modules/services/live-sports.nix`, named `services-live-sports` |
| Application | Upstream source pinned to `08366cfc530b80256aceb6452bff000bf809e0d7` |
| Image | Built from the upstream Dockerfile into rootful Podman's local image storage |
| Application listener | Container port 7000, host mapping `127.0.0.1:7000` |
| Reverse proxy | `https://sports.guildedthorn.arpa` through granite's nginx |
| TLS | Additional SAN on the existing Forgejo-owned internal certificate |
| State | `/var/lib/live-sports/environment` and `/var/lib/live-sports/cache/` |
| Runtime secret | Stable random APP_SECRET generated locally at first activation |
| Resource baseline | Container limited to two CPUs, 1536 MiB RAM, and 256 processes |
| Resolver | Private container loopback only; port 7003 is not published |

The container has no Jellyfin data or media mounts and no host network namespace. The module does not change Jellyfin's existing ports, paths, or service. Existing HTTP(S) firewall access is used; application/resolver ports are not opened to the LAN.

## Important runtime configuration

Set `ADDON_URL` and `STREAM_URL` to the actual client-reachable HTTPS origin. Set `TZ=America/Chicago`. Route match, logo, and overlay caches to the state volume. Generate a separate worker-budget token instead of leaving its administrative endpoint unprotected.

At the selected revision, resolver-dependent routes are denied unless a transport mode is selected. The proposed configuration explicitly enables legacy TCP **only inside the app's private container network namespace**, where the app launches its own resolver. This is a compatibility choice, not authenticated resolver transport. Do not add host networking, share this namespace with unrelated containers, or publish port 7003 without redesigning that boundary. Upstream documents an alternative isolated Unix/TLS transport.

The source archive is hash-pinned. The upstream Dockerfile still uses a mutable Node base tag and network npm/tool downloads; the image build is not fully reproducible solely because the source revision is pinned. The initial image build runs before the container starts and may take time. Later restarts reuse the revision-tagged local image.

## Client use after activation

1. Verify clients resolve and trust the internal HTTPS hostname.
2. Open `https://sports.guildedthorn.arpa/configure`.
3. Choose providers, sports, teams, and timezone; import the generated manifest URL into Nuvio/Stremio.
4. Test a catalog and playback separately. An HTTP-healthy service does not guarantee every third-party provider works.

This hostname is internal. Off-network use requires an existing trusted VPN/routing arrangement or a separately designed public endpoint. No public tunnel or external DNS publication is included in this change.

## Operations

After activation, inspect:

```sh
systemctl status live-sports-image live-sports-secrets podman-live-sports
journalctl -u live-sports-image -u podman-live-sports -n 100 --no-pager
curl --fail http://127.0.0.1:7000/health
curl --fail https://sports.guildedthorn.arpa/manifest.json
```

Do not print or commit the environment file. Cache files are disposable; the persistent secret should be included in an appropriate protected host backup before relying on stable signed URLs. This preparation does not add a backup policy or claim that a restore test exists.

## Sources

- [Pinned upstream source](https://github.com/rajhodedara/live-sport-plugin/tree/08366cfc530b80256aceb6452bff000bf809e0d7)
- [Upstream Dockerfile](https://github.com/rajhodedara/live-sport-plugin/blob/08366cfc530b80256aceb6452bff000bf809e0d7/Dockerfile)
- [Runtime environment reference](https://github.com/rajhodedara/live-sport-plugin/blob/08366cfc530b80256aceb6452bff000bf809e0d7/.env.example)
- [Resolver transport discussion](https://github.com/rajhodedara/live-sport-plugin/blob/08366cfc530b80256aceb6452bff000bf809e0d7/docs/RESOLVER_PORT_SAFETY_DRAFT.md)
- Local `ThornixOS/modules/computers/granite.nix`, `modules/services/jellyfin.nix`, and `modules/services/forgejo.nix`, reviewed 2026-11-10.

## Related

- [[02 Systems/ThornixOS Jellyfin Service]]
- [[granite]]
- [[01 Maps/Software Map]]
