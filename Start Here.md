---
summary: Front door for navigating the vault by maps, indexes, and topic notes.
status: active
tags: [root, navigation]
---

# Start Here — Vault Orientation

This vault uses a **Map → Index → Notes** hierarchy. Start at a Map, drill into an Index, then open individual notes.

## Quick Map Directory

| Map | Purpose | Entry Points |
|---|---|---|
| [[01 Maps/Programming Languages Map|Programming Languages Map]] | Language learning, C99, libraries, Linux, embedded systems, shells, kernels | Programming Languages Index, C99 Learning Guide |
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
| [[01 Maps/Content Creation Map|Content Creation Map]] | Videos, podcasts, research, scripts, recording layouts, editing, and release | Content Creation Index, Steam Frame Video |
| [[01 Maps/Hobbies Map|Hobbies Map]] | 3D printing, SDR, emulation, music, streaming, VR, vehicle diagnostics | — |

## Navigation Conventions

- **Maps** (`01 Maps/*.md`) — top-level navigation, link to Index notes
- **Indexes** (`*/*-index.md` or `*/Index.md`) — domain hubs, link to individual notes
- **Notes** — atomic, one-topic-per-note, frontmatter with `summary`, `status`, `tags`
- **Images** — store images in `91 Images/` and embed with Obsidian wikilinks when needed
- **Links** — use `[[06 Reference/Commands Cheat Sheet|Commands Cheat Sheet]]` (Obsidian-native, VR Brain compatible)
- **No `kb://` links** — converted to wikilinks; slug scheme preserved in `.claude/index.json`

## Key Conventions (from AGENT.md)

- One topic per note
- Frontmatter: `summary`, `status` (active/draft/archived), `tags`, `private`
- Notes register themselves via Maps → never hand-edit `INDEX.md`
- `gen-index.py` regenerates `INDEX.md` and `.claude/index.json`
- `90 Templates/` has note templates; `99 Archive/` for retired notes

## Current Status

- **815 notes** cataloged in `INDEX.md`; all wikilinks resolve
- **Zero `kb://` links** remaining
- **kb-lint clean** (broken links, frontmatter, duplicate map entries) — see [[08 Improvements/KB Content Audit|KB Content Audit]] for resolved duplicates and archive proposals

## Useful Commands

```bash
# Regenerate index after changes
python3 .claude/gen-index.py

# Lint links, frontmatter, and map duplicates
python3 .claude/kb-lint.py

# Enable the repo's pre-commit hook (auto-refresh index + lint warning)
git config core.hooksPath .githooks
```

## Maintenance Notes

- `INDEX.md` and `.claude/index.json` are generated; avoid hand-editing them.
- Pre-commit runs `kb-lint.py` as a warning by default; set `KB_LINT_STRICT=1` to block commits on lint failures. CI enforces both lint and index freshness.
- If a link is intentionally external to the vault, prefer plain text or a URL instead of a wikilink.

---

*This note is the vault's front door. Edit freely — it's meant to be useful, not perfect.*
