---
summary: "VR/WiVRn OpenXR runtime on nixos: SteamVR integration, kernel patch for amdgpu cap_sys_nice, WiVRn service with autoStart, NIXOS_OZONE_WL=1 for Wayland, Steam CEF fixes."
status: active
tags: [reference, systems, thornixos, vr, openxr, wivrn, steam, steamvr, monado, amdgpu]
private: false
---

# VR / WiVRn OpenXR Runtime

## Overview

VR support on `nixos` (primary workstation) — WiVRn OpenXR runtime for SteamVR, with kernel patch for AMD GPU, Steam CEF/Wayland fixes, Monado disabled.

## Module: `modules/services/vr.nix`

**Host**: nixos (primary workstation, AMD GPU)

## Configuration

```nix
programs.envision = { enable = false; openFirewall = true; };
services.monado = { enable = false; defaultRuntime = false; highPriority = true; };

boot.kernelPatches = [
  {
    name = "amdgpu-ignore-ctx-privileges";
    patch = pkgs.fetchpatch {
      name = "cap_sys_nice_begone.patch";
      url = "https://github.com/Frogging-Family/community-patches/raw/master/linux61-tkg/cap_sys_nice_begone.mypatch";
      hash = "sha256-Y3a0+x2xvHsfLax/uwycdJf3xLxvVfkfDVqjkxNaYEo=";
    };
  }
];

programs.steam.package = pkgs.steam.override {
  extraProfile = ''
    unset TZ
    unset NIXOS_OZONE_WL
    export PRESSURE_VESSEL_IMPORT_OPENXR_1_RUNTIMES=1
  '';
};

services.wivrn = {
  enable = true;
  openFirewall = true;
  autoStart = true;
  # package = (pkgs.wivrn.override { cudaSupport = true; });  # for NVIDIA
};

environment.sessionVariables = {
  NIXOS_OZONE_WL = "1";
};
```

## Components

| Component | Status | Purpose |
|-----------|--------|---------|
| **WiVRn** | ✅ Enabled | OpenXR runtime for SteamVR (replaces SteamVR runtime) |
| **Monado** | ❌ Disabled | Alternative OpenXR runtime |
| **Envision** | ❌ Disabled | Another OpenXR runtime |
| **Steam** | Configured | Steam client with OpenXR env vars |

## Kernel Patch: amdgpu cap_sys_nice

```nix
boot.kernelPatches = [
  {
    name = "amdgpu-ignore-ctx-privileges";
    patch = pkgs.fetchpatch {
      name = "cap_sys_nice_begone.patch";
      url = "https://github.com/Frogging-Family/community-patches/raw/master/linux61-tkg/cap_sys_nice_begone.mypatch";
      hash = "sha256-Y3a0+x2xvHsfLax/uwycdJf3xLxvVfkfDVqjkxNaYEo=";
    };
  }
];
```

**Purpose**: Removes `cap_sys_nice` requirement for AMD GPU context priority (allows WiVRn to set real-time priority without CAP_SYS_NICE capability). From Frogging-Family community patches for linux61-tkg.

## Steam Configuration

```nix
programs.steam.package = pkgs.steam.override {
  extraProfile = ''
    unset TZ
    unset NIXOS_OZONE_WL
    export PRESSURE_VESSEL_IMPORT_OPENXR_1_RUNTIMES=1
  '';
};
```

| Setting | Purpose |
|---------|---------|
| `unset TZ` | Fixes VRChat timezone bug |
| `unset NIXOS_OZONE_WL` | Steam CEF hover menus render incorrectly when forced to Wayland |
| `PRESSURE_VESSEL_IMPORT_OPENXR_1_RUNTIMES=1` | Allows custom OpenXR runtimes (WiVRn/Monado) |

## WiVRn Configuration

```nix
services.wivrn = {
  enable = true;
  openFirewall = true;
  autoStart = true;
  # package = (pkgs.wivrn.override { cudaSupport = true; });  # for NVIDIA
};
```

- **autoStart**: Runs WiVRn as systemd service on startup
- **openFirewall**: Opens necessary ports for SteamVR discovery
- **cudaSupport**: Uncomment for NVIDIA GPU encoding (not needed for AMD)

## Environment Variables

```nix
environment.sessionVariables = {
  NIXOS_OZONE_WL = "1";
};
```

Forces Wayland backend for Electron/CEF apps (Steam, Discord, etc.) — required for proper Wayland integration.

## Firewall

`openFirewall = true` on WiVRn opens necessary ports for SteamVR local network discovery/streaming.

## NVIDIA Support

For NVIDIA GPU (not current nixos host):
```nix
services.wivrn.package = (pkgs.wivrn.override { cudaSupport = true; });
```

Enables NVENC hardware encoding for SteamVR streaming.

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, RTX 4090 / AMD GPU)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Steam, gamescope)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (AMD graphics module)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/vr.nix` (71 lines)*