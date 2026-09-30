---
summary: "Steam on nixos: Steam with gamescope session, gamescope, gamemode, mangohud overlay, steam-hardware enable."
status: active
tags: [reference, systems, thornixos, steam, gaming, gamescope, gamemode, mangohud, valve]
private: false
---

# Steam Gaming

## Overview

Steam on `nixos` (primary workstation) — Steam with gamescope session, gamescope compositor, gamemode, mangohud overlay, steam-hardware for controller support.

## Module: `modules/services/steam.nix`

**Host**: nixos (primary workstation), deck (Steam Deck)

## Configuration

```nix
programs.steam = {
  enable = true;
  gamescopeSession.enable = true;
};

hardware.steam-hardware.enable = true;

programs.gamemode.enable = true;
programs.gamescope.capSysNice = true;
programs.gamescope.enable = true;

environment.systemPackages = with pkgs; [
  mangohud
];
```

## Components

| Component | Purpose |
|-----------|---------|
| **Steam** | Game client, library, store |
| **gamescopeSession.enable** | Gamescope Wayland session (steam-deck-ui) |
| **gamescope** | Micro-compositor for HDR, upscaling, VRR |
| **gamemode** | Requests CPU/GPU priority for games |
| **gamescope.capSysNice** | Allows gamescope to set real-time priority |
| **mangohud** | Overlay: FPS, frametime, GPU/CPU stats |
| **steam-hardware** | udev rules for Steam Controller, Deck, etc. |

## Gamescope Session

```nix
programs.steam.gamescopeSession.enable = true;
```

Launches Steam in a dedicated gamescope Wayland session (like Steam Deck UI):
- Full-screen exclusive gamescope session
- HDR support, integer scaling, VRR
- Steam Big Picture mode optimized

## Gamescope

```nix
programs.gamescope = {
  enable = true;
  capSysNice = true;
};
```

- Micro-compositor for games
- HDR, VRR, integer scaling, FSR upscaling
- `capSysNice = true` — allows real-time scheduling (needs `cap_sys_nice`)

## Gamemode

```nix
programs.gamemode.enable = true;
```

- Requests CPU governor `performance`
- Requests GPU performance mode
- Renices game process
- Inhibits screensaver/sleep

## Mangohud

```nix
environment.systemPackages = [ pkgs.mangohud ];
```

Overlay (Vulkan/OpenGL):
- `MANGOHUD=1` + `mangohud <game>` to enable
- Shows: FPS, frametime, CPU/GPU usage, VRAM, temperatures
- Config: `~/.config/MangoHud/MangoHud.conf`

## Steam Hardware

```nix
hardware.steam-hardware.enable = true;
```

Udev rules for:
- Steam Controller (original + v2)
- Steam Deck
- Steam Deck Dock
- Valve Index controllers
- Other Valve hardware

## Usage

```bash
# Launch gamescope session (auto on login if enabled)
# Or manually:
gamescope -W 1920 -H 1080 -r 144 -f -- steam

# Launch game with mangohud
MANGOHUD=1 mangohud steam-app 123456

# Gamemode (auto via .desktop files, or manual)
gamemoderun ./game

# Steam with gamescope session (auto)
# Select "Gamescope Session" at login screen
```

## Environment Variables (Steam)

```nix
programs.steam.package = pkgs.steam.override {
  extraProfile = ''
    unset TZ                    # Fix VRChat timezone bug
    unset NIXOS_OZONE_WL        # Steam CEF hover menus on Wayland
    export PRESSURE_VESSEL_IMPORT_OPENXR_1_RUNTIMES=1  # Custom OpenXR runtimes
  '';
};
```

| Variable | Purpose |
|----------|---------|
| `unset TZ` | Fixes VRChat timezone bug |
| `unset NIXOS_OZONE_WL` | CEF hover menus render incorrectly on forced Wayland |
| `PRESSURE_VESSEL_IMPORT_OPENXR_1_RUNTIMES=1` | Allow custom OpenXR runtimes (WiVRn/Monado) |

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, gaming)
- [[03 Devices/Steam Deck.md|Steam Deck]] (deck host)
- [[02 Systems/ThornixOS VR Service|VR Service]] (WiVRn, OpenXR)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Steam, gamescope)
- [[01 Maps/Hobbies Map|Hobbies Map]] (Gaming, Steam Deck)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/steam.nix` (27 lines)*