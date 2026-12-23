---
summary: Results of a vault-wide content audit — duplicates resolved, merge/archive proposals, and lint/CI wiring.
status: active
tags: [improvements, kb, maintenance, audit]
---

# KB Content Audit

Snapshot audit of duplicate/stale content across the vault (beyond map-level link hygiene), plus the maintenance tooling added to keep it clean.

## Resolved in this pass

| Issue | Action |
|---|---|
| `01 Maps/Reference Map.md` repeated the same ThornixOS service list 4–6 times (165 duplicate lines) | Removed repeated blocks; kept one alphabetical service list + canonical index links |
| `02 Systems/ThornixOS Casebook TheHive.md` was a 96%-identical older copy of `02 Systems/ThornixOS TheHive Service.md` (which added SHA256 pins, Nginx IP restrictions, backup details) | Deleted the older copy; `ThornixOS TheHive Service.md` is canonical (no inbound links needed rewiring) |
| `02 Systems/ThornixOS Vaultwarden Service.md` repeated Admin Token Generation, Admin Token Display/Command, and Backup sections | Deduplicated; kept the richer variant + Argon2id parameter table |
| `02 Systems/ThornixOS Greenbone Service.md` repeated `Nginx (Greenbone)`, `gvm-config`, and `OpenVAS Log Fix` 3× each | Removed 2 exact duplicate blocks (76 lines) |
| `02 Systems/ThornixOS Velociraptor Service.md` repeated the `Module` heading block | Removed the duplicate block |
| `02 Systems/ThornixOS Ollama Service.md`, `ThornixOS Tablet Service.md` reused headings for distinct content | Renamed second headings (`Preloaded Models (Nix Config)`, `OpenTabletDriver Configuration`) |
| `00 Inbox/test.md` contained the same ThornixOS refactoring paste 2× plus stray `message.txt` / `10 KB` lines | Deduplicated to one copy, labeled and fenced as captured inbox material |
| `03 Devices/04 Software/Software Index.md` referenced 6 nonexistent per-device software notes | Created the 6 baseline notes and linked them |

## Proposals (need your call before executing)

1. **Archive legacy VMware host notes.** `02 Systems/NixOS - Host vmware-guest.md` and `02 Systems/NixOS - Host vmware-test.md` describe hosts that no longer exist in `/home/thorn/Development/ThornixOS/hosts/inventory.nix` (the current ThornixOS fleet lists `casebook`, not these two). They are still cross-linked from `02 Systems/NixOS - Hosts Overview.md`, `NixOS - Host Layout.md`, `NixOS - Home Manager Layout.md`, `08 Improvements/NixOS Improvements.md`, and `05 Network/SSH Access.md`. Recommended: move both notes to `99 Archive/` and mark the mentions as historical.
2. **Triage `00 Inbox/test.md`.** Now that it's deduplicated, its content is a ThornixOS refactoring audit (15 findings + phased plan). Either promote it into `08 Improvements/` after verifying against the current repo, or archive it.
3. **Map ↔ Index overlap (keep, but watch drift).** `01 Maps/Datasets Map.md` ↔ `12 Datasets/Datasets Index.md`, `01 Maps/Improvements Map.md` ↔ `08 Improvements/Improvements Index.md`, and `01 Maps/Projects Map.md` ↔ `07 Projects/Projects Index.md` have ~56–64% token overlap. These serve different roles (top-level navigation vs domain hub), so **no merge recommended** — consider generating map bullet lists from index notes if drift becomes an issue.
4. **Generated index subheadings are intentional.** Repeated `### Enabled Services`, `### Key Packages`, and `### Module Composition` in `02 Systems/ThornixOS Hosts - Complete Index.md` and `Services - Complete Index.md` are per-host/per-service sections, not duplication.

## Maintenance tooling

- `.claude/kb-lint.py` — checks broken wikilinks, missing YAML frontmatter, and duplicate wikilink entries inside `01 Maps/*.md`. Exits non-zero on issues (`kb-lint: OK` when clean).
- `.githooks/pre-commit` — regenerates `INDEX.md` / `.claude/index.json` on commit, then runs `kb-lint.py` as a warning; set `KB_LINT_STRICT=1` to make lint failures block commits. Enable locally with `git config core.hooksPath .githooks` (already enabled on this checkout).
- `.github/workflows/kb-lint.yml` — CI runs `kb-lint.py` strictly and verifies that `gen-index.py` leaves `INDEX.md` / `.claude/index.json` unchanged.

## Related

- [[Start Here|Start Here — Vault Orientation]]
- [[AGENT|AGENT.md]]
- [[08 Improvements/Improvements Index|Improvements Index]]
