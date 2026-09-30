---
summary: "ThornixOS GitOps deployment: Hydra builds all 28 production host closures on main; Forge promotes to production branch only after all jobs succeed and closures are in Cachix; comin pulls production branch on each host. Validation hosts have deploy=false. All-or-nothing fleet promotion contract."
status: active
tags: [reference, systems, thornixos, gitops, hydra, forge, comin, deployment, ci, cachix]
private: false
---

# ThornixOS GitOps Deployment

## Pipeline Overview

```
main branch push
    ↓
Hydra (forge.guildedthorn.arpa) evaluates flake → 28 production host jobs
    ↓ (all must succeed, closures cached in Cachix)
Forge (thornix-promote-production) verifies + pushes main → production branch
    ↓
comin (on each production host) pulls production branch → activates new generation
```

## Components

| Component | Host | Role |
|-----------|------|------|
| **Hydra** | forge (172.16.25.61) | CI: evaluates flake, builds all 28 production host toplevels |
| **Cachix** | (external) | Binary cache: `guildedthorn` — stores all successful closures |
| **Forge** | forge | Promotion service: verifies Hydra + Cachix, fast-forwards `production` branch |
| **comin** | 28 production hosts | GitOps client: pulls `production` branch, `nixos-rebuild switch` |
| **GitHub** | (external) | Source repo: `GuildedThorn/ThornixOS.git`, deploy key with write access |

## Hydra Configuration (`modules/services/hydra-forge.nix`)

**Jobset**: `thornixos/main` evaluates flake for all hosts in `inventory.nix` with `production = true`
- **Build machines**: None (local builds on forge VM: 8 vCPU, 16 GiB)
- **Concurrency**: `max-jobs = 2`, `cores = 4` (two 4-core builds)
- **Allowed URIs**: github, channels.nixos.org, codeberg
- **IFD**: `allow_import_from_derivation = true` (for stylix base16 scheme)
- **Retention**: `keepnr = 2` evaluations (enforced by `hydra-retention-policy` service)
- **GC**: Daily at 04:30, Nix optimise weekly Sun 05:30
- **PostgreSQL backup**: Daily 03:15, zstd compressed

**Hydra URL**: `https://forge.guildedthorn.arpa` (nginx → Hydra on :3000, ACME via step-ca)

## Forge Promotion (`thornix-promote-production`)

**Script**: `thornix-promote-production` (shell app in `environment.systemPackages`)

**Logic**:
1. Clone/fetch `GuildedThorn/ThornixOS.git` (SSH, deploy key, pinned GitHub host key)
2. Get `main` and `production` branch commits
3. If equal → exit 0
4. Walk Hydra evaluations (newest first, max 3 pages × 20 evals):
   - Skip if not ancestor of `main` or not newer than `production`
   - For each expected production job (`production.<hostname>`):
     - Must be **finished**, **succeeded**, have **outputs**
   - If all 28 jobs ✓ → candidate found
4. Verify all closure output paths valid (`nix-store --check-validity`)
5. **Push all closures to Cachix** (`cachix push guildedthorn <paths>`)
6. Fast-forward `production` branch to candidate revision
7. `comin` on hosts picks up new generation

**Schedule**: systemd timer `OnBootSec=10m`, `OnUnitInactiveSec=10m`, `RandomizedDelaySec=20s`

**Credentials** (via systemd `LoadCredential`):
- `github-deploy-key`: SSH deploy key (repo-scoped, write access)
- `cachix-token`: Cachix auth token

**Hardening**: DynamicUser, ProtectSystem=strict, NoNewPrivileges, IPAddressDeny=any (except IPv4/IPv6/Unix), CapabilityBoundingSet="", MemoryMax=192M

## comin (GitOps Client)

**Module**: `nixos.modules.thorn-user` → `services.comin.enable`
**Enabled on**: Hosts with `deployment.enable = true` in inventory (28 production)
**Config**:
```nix
services.comin = {
  enable = true;
  desktop.enable = host.class == "workstation" || host.class == "laptop";
  remotes = [{
    name = "origin";
    url = "https://github.com/GuildedThorn/ThornixOS.git";
    branches.main.name = deployment.branch;  # "production" for production hosts
  }];
};
```
- **Branch**: `production` (advanced by Forge)
- **Desktop class**: Auto-reboot handling via `comin.desktop.enable`
- **Poll**: 5 min interval, `switch` activation

## Branch Strategy

| Branch | Purpose | Advanced By |
|--------|---------|-------------|
| `main` | Development, CI evaluation | Humans (push/PR) |
| `production` | Deployment target | Forge (only after full Hydra + Cachix success) |

**Validation hosts** (`deploy = false` in inventory): Never auto-deploy. Used for testing.

## Fleet Promotion Contract (All-or-Nothing)

**Critical invariant**: `production` branch **never** advances unless:
1. All 28 production host builds **succeeded** in same Hydra evaluation
2. All 28 closures **present in Cachix** (`cachix push` verified)
3. `main` commit is **descendant** of current `production` (fast-forward only)

If any host fails → entire fleet holds at previous generation. No partial deployments.

## Deployment Flow (Step by Step)

```
1. Developer pushes to main
       ↓
2. Hydra detects new main commit
       ↓
3. Hydra evaluates flake → discovers 28 production hosts from inventory.nix
       ↓
4. Hydra schedules 28 build jobs (max 2 concurrent, 4 cores each)
       ↓
5. Each job: nixos-rebuild build --flake .#<host> → toplevel closure
       ↓
6. Successful builds → stored in Hydra, gc-roots created
       ↓
7. Forge timer fires (every 10 min)
       ↓
8. Forge queries Hydra API for latest completed evaluations
       ↓
9. Forge finds evaluation where ALL 28 jobs = "succeeded" + has outputs
       ↓
10. Forge verifies nix-store --check-validity on all output paths
       ↓
11. Forge pushes ALL 28 closures to Cachix (cachix push guildedthorn)
       ↓
12. Forge git push origin candidate:refs/heads/production (fast-forward)
       ↓
13. comin on each production host detects new production commit
       ↓
14. comin pulls, evaluates, activates (nixos-rebuild switch --flake .#<host>)
       ↓
15. New generation active across entire fleet (atomic from user perspective)
```

## Validation Hosts (Non-Production)

| Host | deploy | production | Purpose |
|------|--------|------------|---------|
| deck | false | false | Steam Deck voice satellite (handheld) |
| granite | false | false | Storage test bed |
| proxmox-guest | false | false | Proxmox VM template |
| vmware-guest | false | false | VMware template |
| vmware-test | false | false | VMware test |
| voice-office | false | false | Voice satellite (aarch64) |
| viewfinder | false | false | Capture card workstation |

These hosts:
- **Never** auto-deploy (`deployment.enable = false`)
- Can be manually rebuilt: `nixos-rebuild switch --flake .#<host>`
- Used for testing changes before main push

## Cachix Cache (`guildedthorn`)

- **Public cache** for binary substitution
- **Write access**: Forge (via `cachix-token`), developers (via `cachix` CLI)
- **Retention**: Unlimited (closures retained as long as needed)
- **Used by**: Forge (push), comin (pull via binary substitution), developers (local builds)

## Monitoring & Alerting

| Metric/Probe | Source | Alert On |
|--------------|--------|----------|
| Hydra eval duration | Prometheus scrape | > 30 min |
| Hydra job failures | Prometheus scrape | Any production job failed |
| Forge promotion lag | Prometheus (custom) | > 30 min after Hydra success |
| Cachix push failures | Forge logs / journal | Any push failure |
| comin activation failures | Journal + Prometheus | Any host fails to activate |
| `production` branch age | Custom exporter | > 24h without promotion |

**SOC probes** (from `service-catalog.nix`):
- `https://forge.guildedthorn.arpa/` (Hydra UI)
- `https://forge.guildedthorn.arpa/health` (if implemented)

## Emergency Procedures

| Scenario | Action |
|----------|--------|
| **Forge stuck / promotion failed** | 1. Check Hydra UI for failed jobs 2. Fix build failure in main 3. Push fix → Hydra re-evaluates → Forge promotes |
| **Cachix push fails** | 1. Check Cachix token validity 2. Check network to cachix.org 3. Manual `cachix push guildedthorn <paths>` if urgent |
| **comin fails on one host** | 1. Check host journal: `journalctl -u comin` 2. Manual rebuild: `nixos-rebuild switch --flake .#<host>` 3. If persistent: investigate host-specific issue (disk, network, secrets) |
| **Partial fleet at different generations** | Should not happen (all-or-nothing). If it does: 1. Verify Hydra eval that Forge used 2. Force comin sync on lagging hosts 3. Investigate why comin missed promotion |
| **Need to rollback fleet** | 1. `git push origin <old-commit>:refs/heads/production --force` (Forge allows force-push) 2. comin picks up rollback on next poll |
| **Hydra down / forge down** | 1. Manual deploy: `nixos-rebuild switch --flake .#<host>` on each host 2. Restore Hydra/Forge from backup (postgresql + state dir) |

## Adding a New Production Host

1. Add host to `hosts/inventory.nix` with `production = true`
2. Create `hosts/<host>/` with disko, networking, secrets, home.nix
3. Create `modules/computers/<host>.nix` composing hardware + desktop + services
4. Push to `main`
5. Hydra picks up new host in next eval → builds closure
6. Forge promotes when all 29 jobs succeed
7. comin deploys to new host automatically

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Platform Services|ThornixOS Platform Services]]
- [[02 Systems/ThornixOS Secrets Strategy|ThornixOS Secrets Strategy]]
- [[02 Systems/NixOS - Rebuild and Host Selection|Rebuild & Host Selection]]
- [[02 Systems/ThornixOS Platform Services|Hydra/Forge (in Platform Services)]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Improvements Map|Improvements Map]]