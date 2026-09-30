---
summary: "ThornixOS Home Manager modules: 21 user-space modules covering shell (zsh), editor (nixvim), terminal (ghostty), browser (firefox), WM (hyprland), chat (weechat/vesktop), mail (neomutt), AI coding (claude-code, opencode), and desktop theming (stylix, wallpaper, crt). All composed into `homeManager.modules.thorn` and wired via `nixos.modules.thorn-user`."
status: active
tags: [reference, systems, thornixos, home-manager, user-space, dotfiles, hyprland, nixvim]
private: false
---

# ThornixOS Home Manager Services

## Architecture

```
flake.nixosConfigurations.<host>
  → modules/computers/<host>.nix
    → nixos.modules.thorn-interactive (includes home-manager-base)
      → home-manager.users.thorn = config.homeManager.modules.thorn
```

**`homeManager.modules.thorn`** (composed in `modules/core/home-manager-modules.nix`):
```nix
imports = [ inputs.nixvim.homeModules.nixvim ];  # nixvim first
# Then each thorn.programs.<name>.enable pulls in its module
```

**Option namespace**: `thorn.programs.<name>.enable` (or `thorn.desktop.<name>.enable` for desktop/rice)
**Pattern**: `options.thorn.programs.<name>.enable` → `config = lib.mkIf cfg.enable { ... }`

## Module Inventory (21 modules)

| Module | Option | Purpose | Key Features |
|--------|--------|---------|--------------|
| `base.nix` | (always) | Foundation: zsh, gpg, yazi, zoxide, atuin, feh, GPG smartcard | Catppuccin Geist fonts, Nerd Font symbols |
| `hyprland/` (4 files) | `thorn.desktop.hyprland.enable` | Wayland compositor: animations, keybinds, window rules, core | Catppuccin Mocha, custom gestures, workspace rules |
| `desktop-rice.nix` | `thorn.desktop.rice.enable` | Global theming: colors, geometry, branding SVG | Catppuccin Mocha palette, shared across regreet, hyprlock, waybar |
| `wallpaper.nix` | `thorn.desktop.wallpaper.enable` | Dynamic wallpaper rotation, per-monitor | Catppuccin walls, swaybg/mpvpaper |
| `crt.nix` | `thorn.desktop.crt.enable` | CRT monitor (Chrontel TV DISPLAY) config: 720×480@60, scale 1.0 | Interlaced timing, eww widget for retro overlay |
| `ghostty.nix` | `thorn.programs.ghostty.enable` | GPU-accelerated terminal | Ligatures, Catppuccin, shell integration |
| `nixvim` (external) | (always via base) | Neovim config via Nix | LSP, treesitter, DAP, Catppuccin, GeistMono Nerd Font |
| `firefox.nix` | `thorn.programs.firefox.enable` | Hardened Firefox | Glance homepage, SearXNG default, containers, policies |
| `obsidian.nix` | `thorn.programs.obsidian.enable` | Obsidian vault sync, plugins, canvas | Community plugins disabled, vault at `~/Documents/knowledge-base` |
| `vesktop.nix` | `thorn.programs.vesktop.enable` | Discord client (Vesktop) | Wayland, hardware accel, plugin support |
| `weechat.nix` | `thorn.programs.weechat.enable` | IRC/Slack/Discord relay | OFTC (Kali, Wayland, freedesktop), SASL via client cert |
| `neomutt.nix` | `thorn.programs.neomutt.enable` | Mail client (Gmail x3) | mbsync, msmtp, notmuch, Gmail trash mapping |
| `zathura.nix` | `thorn.programs.zathura.enable` | PDF/document viewer | Vim keys, synctex, Catppuccin |
| `zellij.nix` | `thorn.programs.zellij.enable` | Terminal multiplexer | Catppuccin, session persistence |
| `lsd.nix` | `thorn.programs.lsd.enable` | Modern `ls` replacement | Icons, git status, tree view |
| `asciinema.nix` | `thorn.programs.asciinema.enable` | Terminal recorder | Auto-upload to asciinema.org |
| `claude-code.nix` | `thorn.programs.claude-code.enable` | Claude Code with custom statusline | Catppuccin Mocha powerline, git branch, context %, cost, burn rate |
| `opencode.nix` | `thorn.programs.opencode.enable` | OpenCode with MCP integrations | jCodeMunch, Serena, Context7, Graphify, Codex, FreeCAD; custom agents/commands |
| `matcha.nix` | `thorn.programs.matcha.enable` | GTK theme (Catppuccin) | Multiple Gmail accounts, app passwords |
| `dorion.nix` | `thorn.programs.dorion.enable` | CLI podcast client | OPML import, download queue |
| `loom-client.nix` | `thorn.programs.loom-client.enable` | n8n CLI client | Workflow management, credential sync |

## Module: base.nix (Foundation)

**Always imported**. Sets up:
- **zsh**: oh-my-zsh, syntax highlighting, atuin (history sync 10m), intelli-shell
- **GPG**: scdaemon (YubiKey), YubiKey Manager, yubioath-flutter
- **yazi**: file manager, mount plugin, Catppuccin styling via stylix
- **zoxide**: smart cd, zsh integration
- **atuin**: encrypted history sync, fuzzy search, compact style
- **fonts**: Geist (sans/serif), GeistMono Nerd Font, Noto Color Emoji
- **stylix**: base16 scheme = `assets/catppuccin-mocha.yaml`

## Module: hyprland/ (Wayland Compositor)

**4 files** in `modules/home-manager/hyprland/`:

| File | Lines | Purpose |
|------|-------|---------|
| `core.nix` | 27k | Main config: monitors, workspaces, gaps, borders, input, output, debug |
| `keybinds.nix` | 16k | Super+vim keys, workspace nav, window ops, scratchpads, eww, launcher |
| `animations.nix` | 5k | Bezier curves, bezier-ease, slide/fade, per-window-type |
| `window-rules.nix` | 7k | Float/class/size rules: Obsidian, Vesktop, Firefox, Steam, VR, popups |

**Monitors** (from `hosts/nixos/home.nix`):
```
DP-1: Chrontel CRT 720×480@60  (pos 4329×3850, scale 1.0) — eww widget
DP-2: LG 24GN50W 1920×1080@144 (pos 489×3250, scale 1.0)   — workspace 1 default
DP-3: HP X24ih 1920×1080@144  (pos 2409×3235, scale 1.0)   — workspace 3 default
DP-4: Elgato 1080HDR 1920×1080@144 (pos 4329×3235, scale 1.0) — crt workspace
```

**Workspace rules**: Steam→LG, work→HP, crt→Chrontel

## Module: claude-code.nix (Catppuccin Statusline)

**Custom powerline statusline** (`claude-statusline` shell script):
- **Line 1**: model (Nix snowflake 🌐), dir, git branch (± dirty), output style, worktree, agent
- **Line 2**: context % (red≥80/yellow≥50/green), cost $, duration, burn rate $/hr, lines ±, 5h rate limit
- **Colors**: Catppuccin Mocha RGB (crust 17;17;27, mauve 203;166;247, etc.)
- **Nerd Font glyphs**:  (sep),  (branch),  (Nix)
- **Caching**: git branch cached 5s per session to avoid `git status` on every refresh

**Activation**: shallow-merges `statusLine` into `~/.claude/settings.json` on every home-manager switch (preserves in-app writes).

## Module: opencode.nix (MCP Integration Hub)

**Options** (`thorn.programs.opencode`):
- `enable`, `package`, `extraPackages` (bat, fd, gh, jq, nixd, nixfmt, ripgrep, shellcheck, statix, tree, etc.)
- **Integrations** (all default `true`):
  - `jcodemunch`: locked v1.108.279, trusted folders `~/Documents`, secure whitelist
  - `serena`: locked v1.7.0, IDE context, suppresses overlapping tools
  - `context7`: docs MCP server
  - `graphify`: CLI + skill + reminder plugin (auto-reminds if `graphify-out/graph.json` exists)
  - `freecad`: MCP bridge (requires FreeCAD running with RPC addon)
  - `codex`: OpenCode's OpenAI OAuth, GPT-5.6-sol / GPT-5.6-terra models

**Custom Agent**: `thornix-auditor` (read-only NixOS/Home Manager audit)
**Custom Commands**:
- `thornix-audit` → runs auditor agent on `$ARGUMENTS`
- `thornix-check` → format, evaluate, build affected hosts end-to-end
- `graphify` → skill wrapper (query/path/explain/update)

**Managed Settings** (`~/.config/opencode/nix-managed.json` via `OPCODE_CONFIG`):
- Privacy/reliability defaults + user `managedSettings` overlay
- `tuiSettings` merged over Stylix-owned theme
- Assertions block `plugin` and `theme` keys (owned by global config / Stylix)

**Instructions** (`~/.config/opencode/instructions/retrieval.md`): generated per enabled integration.

**Aliases**: `oc`, `ocauth`, `ocd`, `ocmcp`, `ocmodels`, `ocplug`, `ocpure`, `ocsync`, `ocstats`

## Module: nixvim (Editor)

**Imported in `base.nix`** via `inputs.nixvim.homeModules.nixvim`
- **Core**: LSP (nixd, lua_ls, pyright, rust_analyzer, etc.), treesitter, DAP
- **UI**: Catppuccin Mocha, GeistMono Nerd Font, statusline, tabline
- **Features**: git signs, telescope, trouble, neo-tree, which-key, flash, leap
- **Languages**: Nix, Lua, Python, Rust, TypeScript, Go, C/C++, Markdown, YAML, TOML
- **Nix-specific**: nixd LSP, nixfmt on save, flake evaluation, `nix-rebuild` command

## Module: firefox.nix (Hardened Browser)

- **Homepage**: Glance dashboard (`thorn.programs.firefox.glanceHomepage`)
- **Default search**: SearXNG (`thorn.programs.firefox.searxngDefault`)
- **Containers**: Multi-account containers, temporary containers
- **Policies**: `policies.json` via Nix (disable telemetry, pocket, studies, DRM prompt)
- **Extensions**: uBlock Origin, SponsorBlock, Dark Reader, Vimium, Container Tabs

## Module: obsidian.nix

- **Vault**: `~/Documents/knowledge-base` (symlink managed)
- **Plugins**: core only (community disabled via policy)
- **Sync**: none (local-first, git-backed)
- **Canvas**: enabled, files in vault root

## Module: weechat.nix (IRC Relay)

- **Server**: OFTC (irc.oftc.net/6697, TLS, client cert auth)
- **Autojoin**: `#kali-linux`, `#oftc`, `#kali-nethunter`, `#linux`, `#home-manager`, `#wayland`, `#freedesktop`
- **Relay**: WeeSlack, WeeDiscord plugins (Slack/Discord bridging)
- **SASL**: via client certificate (OFTC doesn't advertise sasl capability)

## Module: neomutt.nix (Mail)

- **3 Gmail accounts** (guildedthorn, opticalpvpx, jamieduddleston2)
- **mbsync**: Maildir, flatten `.`, create missing, bi-directional expunge
- **Trash**: mapped to `[Gmail].Trash` (Gmail's actual trash)
- **notmuch**: indexing, search, tags
- **msmtp**: SMTP via Gmail, app passwords in sops

## Module: matcha.nix (GTK Theme)

- **Theme**: Catppuccin Mocha GTK3/4, libadwaita
- **Accounts**: 3 Gmail (same as neomutt), app passwords via sops
- **Custom CSS**: overrides for specific apps

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]]
- [[02 Systems/ThornixOS Platform Services|ThornixOS Platform Services]]
- [[02 Systems/NixOS - Host Layout|Host Layout]]
- [[02 Systems/ThornixOS Hardware Profiles|ThornixOS Hardware Profiles]]
- [[01 Maps/Software Map|Software Map]]
- [[01 Maps/Devices Map|Devices Map]]
- [[03 Devices/04 Software/Software Index|Software Index]]