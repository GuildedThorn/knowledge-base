---
summary: House standard for writing pentest playbook notes and per-box HTB engagement notes — layout, frontmatter, step-note decomposition, evidence, and secret handling.
status: active
tags: [security, playbook, standard, engagement]
private: false
---

# Pentest Playbook & Engagement Note Standard

Governs every note under `11 Security/playbook/` (reusable methodology) and
`11 Security/htb/<machine>/` (per-box campaigns). Extends
[[06 Reference/Codex Generation Standard|Codex Generation Standard]] — that note
sets vault-wide rules; this one sets the pentest layer. Where they agree, Codex wins.

## Purpose

Make playbook notes reusable and engagement notes predictable, so a technique
learned on one box lands in the right place, and a half-finished box is
resumable by you or an agent six months later.

## The two layers

| Layer | Path | Holds | Lifetime |
|---|---|---|---|
| Playbook | `playbook/<topic>.md` | Reusable technique, no box specifics | Permanent, refined |
| Engagement | `htb/<machine>/` | What happened on one box | Frozen once rooted |

**The split rule:** if a note is only true about one box, it belongs in
`htb/<machine>/`. If it would help on a box you have never seen, it belongs in
`playbook/`. Every box is a chance to promote a technique upward. Nothing
box-specific ever goes in `playbook/` — no IPs, no flags, no `tun0`.

## Engagement layout

One directory per machine, named after the box:

```
htb/<machine>/
  htb-<machine>-index.md          # campaign index — the entry point
  htb-<machine>-NN-<slug>.md      # numbered step notes, zero-padded
  htb-<machine>-full-writeup.pdf  # optional final artifact
```

- **Index** — machine name, IP, subdomains, difficulty, status, current foothold,
  open threads, flag status. This is what you open first.
- **Step notes** — one attack stage each, numbered in execution order.
  `01-nmap`, `02-web-80`, `05-upload-probe`, `10-root`. Numbering is what lets
  the index link "picked up from step 07" without prose archaeology.

Decompose when a step is a discrete stage with its own recon, or when it
outgrows ~60 lines. Do not split a single shell session across three notes.

## Required frontmatter

Flat YAML, one key per line — `.claude/gen-index.py` parses it with a flat
regex, so nested YAML will not be read.

```
---
summary: One line, ≤160 chars — the whole note in a sentence.
status: active          # active | in-progress | rooted | planned | template
tags: [security, htb, engagement, <machine>]
private: false
target: 10.129.120.182  # engagement notes only
started: 2026-09-29
---
```

`summary` and `tags` are what `INDEX.md` renders — without them the catalog
falls back to guessing. `target` is an extra key the standard permits;
it does not conflict with Codex.

Every note gets frontmatter, including index notes. Three variants currently
exist in `htb/` — this standard collapses them to this one.

## Checklist format

Playbook notes are reference material, so they use bullets. **Engagement notes
are live state, so they use checkboxes** — unchecked boxes are what make a box
resumable.

```markdown
## Local enumeration

- [x] `id`, `sudo -l`, `ls -la /home`
- [x] SUID sweep: `find / -perm -4000 2>/dev/null`
- [ ] Check `/etc/cron*` and writable systemd units
```

Rules for checklists:

- One `- [ ]` per verifiable action, phrased as a command or a specific check.
- Tick on completion, not on intent.
- Leave failures as `- [ ]` with the error inline — dead ends are information.
- Mark abandoned threads `- [~]` rather than deleting them.
- A checklist is a *plan*, not a log. What actually happened goes in prose below.

## Writing a step note

- Open with where the previous step left off: `Picks up from [[htb-<machine>-NN-slug]]`.
- Lead with the result, then the path. Outcome first — a reader resuming later
  wants to know what this step bought them.
- Real output over paraphrase. Trim noise, keep the line that proves the claim.
- Link every claim to its evidence: which command, which file, which line.
- Record the false start, or the predicted path and what it actually was.
  Bedsides step 10 does this well — a prediction that was right in spirit but
  routed differently is more useful than a clean retelling.
- End with `← back: [[…]] · index: [[…]]` so navigation is bidirectional.

## Secrets and evidence

- **Never commit live flags, passwords, hashes, or private keys in plaintext.**
  These are perishable credentials, not knowledge. Record that you *have* the
  user flag and root flag and the path to each; if the value matters later,
  store it outside the repo.
- Credentials go in the vault's secrets path or a sops file — not in the note.
- If a secret is already committed, rotate it and purge the note; do not rely
  on the repo being private.
- Binaries (`.pcap`, `.bin`, memory dumps) do not belong in a git vault. Note the
  capture in the engagement and store the file outside the repo, referenced by path.
- Flag and loot *locations* are durable knowledge — record those freely.

## Registering the box

An engagement is not discoverable until it is linked. When a campaign starts:

1. Create `htb/<machine>/htb-<machine>-index.md` with frontmatter.
2. Add it to [[01 Maps/Security Map|Security Map]].
3. Add the IP to [[05 Network/Host & IP Inventory|Host & IP Inventory]] —
   the one place addresses live — and link that from the index rather than
   restating the inventory.
4. Set `status: in-progress` on the index; the catalog reflects it immediately.

## Definition of done

An engagement note is finished when:

- The index reflects reality — status, flags, current foothold.
- Every step note has frontmatter and backlinks.
- Techniques worth reusing are promoted into `playbook/` or
  `11 Security/techniques/`.
- No live secrets remain in the working tree.
- The Security Map links the campaign.

## Do not

- put box-specific IPs, flags, or findings in `playbook/`
- start a box without an index note
- create an engagement the Security Map does not link
- commit credentials, keys, or captures in plaintext
- rewrite a step note's history when the approach changes — add a correction block
- hand-edit `INDEX.md`; it regenerates via `.claude/gen-index.py`

## Related

- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]]
- [[06 Reference/Codex Generation Standard|Codex Generation Standard]]
- [[01 Maps/Security Map|Security Map]]
- [[05 Network/Host & IP Inventory|Host & IP Inventory]]
