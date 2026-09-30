---
summary: "RetroArch emulation on nixos: Libretro cores (PCSX2, PCSX-ReARMed, Genesis Plus GX, Snes9x) symlinked to /etc/retroarch/cores, config points to core directory."
status: active
tags: [reference, systems, thornixos, retroarch, emulation, libretro, gaming]
private: false
---

# RetroArch Emulation

## Overview

RetroArch on `nixos` (primary workstation) — Libretro frontend with cores for PS2, PS1, Genesis, SNES. Cores symlinked to `/etc/retroarch/cores`, config points to that directory.

## Module: `modules/services/retroarch.nix`

**Host**: nixos (primary workstation)

## Configuration

```nix
environment.systemPackages = with pkgs; [
  retroarch
  libretro.pcsx-rearmed
  libretro.pcsx2
];

environment.etc."retroarch/cores".source = pkgs.buildEnv {
  name = "libretro-cores";
  paths = with pkgs.libretro; [
    pcsx2
    pcsx-rearmed
    genesis-plus-gx
    snes9x
  ];
  pathsToLink = [ "/lib/retroarch/cores" ];
};

environment.etc."retroarch/retroarch.cfg".text = ''
  core_directory = "/etc/retroarch/cores"
  libretro_directory = "/etc/retroarch/cores"
'';
```

## Cores

| Core | System | Package |
|------|--------|---------|
| **PCSX2** | PlayStation 2 | `libretro.pcsx2` |
| **PCSX-ReARMed** | PlayStation 1 | `libretro.pcsx-rearmed` |
| **Genesis Plus GX** | Sega Genesis/Mega Drive | `libretro.genesis-plus-gx` |
| **Snes9x** | Super Nintendo | `libretro.snes9x` |

## Core Directory

```
environment.etc."retroarch/cores".source = pkgs.buildEnv {
  name = "libretro-cores";
  paths = [ pcsx2 pcsx-rearmed genesis-plus-gx snes9x ];
  pathsToLink = [ "/lib/retroarch/cores" ];
};
```

Creates `/etc/retroarch/cores/` with symlinks to each core `.so` file.

## RetroArch Config

```ini
core_directory = "/etc/retroarch/cores"
libretro_directory = "/etc/retroarch/cores"
```

Points RetroArch to the managed core directory.

## Usage

```bash
# Launch RetroArch
retroarch

# Load core manually
retroarch -L /etc/retroarch/cores/pcsx2_libretro.so game.iso

# List cores
ls /etc/retroarch/cores/
```

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, gaming)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Steam, gamescope)
- [[01 Maps/Hobbies Map|Hobbies Map]] (Emulation & Retro Gaming)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/retroarch.nix` (30 lines)*