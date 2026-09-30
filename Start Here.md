# Start Here — Vault Orientation

This vault uses a **Map → Index → Notes** hierarchy. Start at a Map, drill into an Index, then open individual notes.

## Quick Map Directory

| Map | Purpose | Entry Points |
|---|---|---|
| [[01 Maps/Security Map|Security Map]] | Pentest methodology, HTB campaigns, malware analysis, blue team, tools, payloads | Playbooks, Campaigns, Research Library |
| [[01 Maps/Reference Map|Reference Map]] | Engineering library (C#, algorithms, systems, DBs, Linux, networking, arch, SRE, graphics, AI/ML), science, 3D/geo, commands, templates | Engineering Research Library, Science Index, Commands |
| [[01 Maps/NixOS Map|NixOS Map]] | 28-host fleet: flake structure, hosts, modules, secrets, GitOps deployment | Systems Index, Hosts Overview, Shared Modules |
| [[01 Maps/Devices Map|Devices Map]] | Hardware inventory, device configs, firmware research | Devices Index, Main PC, Mac Pro, `granite`, NixOS Edge Firewall |
| [[01 Maps/Software Map|Software Map]] | Per-device software inventories, package configs | Software Index, AI Coding Tools, NixVim, Firefox |
| [[01 Maps/Network Map|Network Map]] | Topology, VLANs, routing, DNS, VPN, firewall, access | Network Index, Physical Topology, VLANs, WireGuard |
| [[01 Maps/Observability Map|Observability Map]] | SIEM/SOC architecture, Grafana, alerting, SOC status | SIEM Architecture, Grafana, SIEM Review Log |
| [[01 Maps/Projects Map|Projects Map]] | Active/archived projects: VR Brain, GuildedThorn, SkyDestroyer, ThornBot | Projects Index, VR Brain Arch, GuildedThorn Arch |
| [[01 Maps/Improvements Map|Improvements Map]] | Tracker, SIEM rollout, NixOS refactors, network, backup, roadmap | Improvements Index, Tracker, SIEM-SOC Rollout |
| [[01 Maps/Datasets Map|Datasets Map]] | Curated datasets: AI Agent Cybersec 2026, Zero Trust NIST, `granite` storage capture | Datasets Index, AI Agent Dataset, Zero Trust |
| [[01 Maps/Intelligence Map|Intelligence Map]] | Daily briefings, threat actor dossiers, threat intel index | Briefings, Dossiers, Threat Intel Index |
| [[01 Maps/Hobbies Map|Hobbies Map]] | 3D printing, SDR, emulation, music, streaming, VR, vehicle diagnostics | — |

## Navigation Conventions

- **Maps** (`01 Maps/*.md`) — top-level navigation, link to Index notes
- **Indexes** (`*/*-index.md` or `*/Index.md`) — domain hubs, link to individual notes
- **Notes** — atomic, one-topic-per-note, frontmatter with `summary`, `status`, `tags`
- **Images** — `![[20260828-175512-web.png]]` embeds, stored alongside notes
- **Links** — use `[[06 Reference/Commands Cheat Sheet|Commands Cheat Sheet]]` (Obsidian-native, VR Brain compatible)
- **No `kb://` links** — converted to wikilinks; slug scheme preserved in index.json

## Key Conventions (from AGENT.md)

- One topic per note
- Frontmatter: `summary`, `status` (active/draft/archived), `tags`, `private`
- Notes register themselves via Maps → never hand-edit `INDEX.md`
- `gen-index.py` regenerates `INDEX.md` and `.claude/index.json`
- `90 Templates/` has note templates; `99 Archive/` for retired notes

## Current Status

- **758 notes**, all linked via wikilinks (Obsidian graph fully connected)
- **5 isolated** (expected): `SOC.md`, `Untitled.md`, `00 Inbox/test.md`, 2 VR Brain auto-captures
- **191 map links** — all resolve
- **Zero `kb://` links** remaining

## Useful Commands

```bash
# Regenerate index after changes
nix-shell -p python3 --run "python3 .claude/gen-index.py"

# Check for broken links / orphans
nix-shell -p python3 --run "python3 /tmp/opencode/kb-orphans.py"
```

---

*This note is the vault's front door. Edit freely — it's meant to be useful, not perfect.*