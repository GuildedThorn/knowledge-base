---
summary: "Spicetify (Spotify theming) on nixos: spicetify-nix input, extensions (adblock, hidePodcasts, shuffle+), custom apps (newReleases, ncsVisualizer), snippets (rotatingCoverart, pointer)."
status: active
tags: [reference, systems, thornixos, spicetify, spotify, theming, cli]
private: false
---

# Spicetify (Spotify Theming)

## Overview

Spicetify on `nixos` — Spotify CLI theme/patch injector with extensions, custom apps, and snippets via spicetify-nix flake input.

## Module: `modules/services/spicetify.nix`

**Host**: nixos (primary workstation)

## Configuration

```nix
{ inputs, ... }:
{
  imports = [ inputs.spicetify-nix.nixosModules.default ];

  programs.spicetify = {
    enable = true;
    enabledExtensions = with spicePkgs.extensions; [
      adblock
      hidePodcasts
      shuffle # shuffle+ (special characters sanitized)
    ];
    enabledCustomApps = with spicePkgs.apps; [
      newReleases
      ncsVisualizer
    ];
    enabledSnippets = with spicePkgs.snippets; [
      rotatingCoverart
      pointer
    ];
  };
}
```

## spicetify-nix Input

```nix
spicePkgs = inputs.spicetify-nix.legacyPackages.${pkgs.stdenv.hostPlatform.system};
```

Uses `spicetify-nix` flake input for packaged extensions/apps/snippets.

## Extensions

| Extension | Purpose |
|-----------|---------|
| **adblock** | Blocks audio/video ads in Spotify |
| **hidePodcasts** | Hides podcast sections from UI |
| **shuffle** | Enhanced shuffle (shuffle+) |

## Custom Apps

| App | Purpose |
|-----|---------|
| **newReleases** | Shows new releases from followed artists |
| **ncsVisualizer** | NoCopyrightSounds visualizer |

## Snippets

| Snippet | Purpose |
|---------|---------|
| **rotatingCoverart** | Rotates album artwork |
| **pointer** | Custom cursor/pointer effects |

## Installation

Spicetify patches Spotify binary at runtime. Run after config changes:

```bash
spicetify apply
spicetify backup apply  # restore backup
```

## Configuration File

Generated at `~/.config/spicetify/config-xpui.ini` (or `config.ini` for legacy).

## Marketplace

Browse available extensions/apps/snippets:

```bash
spicetify marketplace
```

## Themes

Built-in themes (apply via `spicetify config current_theme <name>`):
- `dribbblish`, `fluent`, `github`, `material`, `monokai`, `nord`, `oceanic`, `one-dark`, `purple`, `solarized`, `spicetify-default`, `ziro`

## Backup/Restore

```bash
spicetify backup apply    # Restore original Spotify
spicetify restore        # Restore last backup
```

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (other user-space tools)
- [[01 Maps/Software Map|Software Map]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/spicetify.nix` (33 lines)*