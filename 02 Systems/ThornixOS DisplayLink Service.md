---
summary: "DisplayLink dock support on nixos: evdi kernel module built against running kernel, DisplayLink Manager daemon built against same evdi, udev hotplug rules, GPU-accelerated rendering on Wayland/Hyprland."
status: active
tags: [reference, systems, thornixos, displaylink, evdi, dock, usb-c, thunderbolt, wayland]
private: false
---

# DisplayLink Dock Support

## Overview

DisplayLink on `nixos` — evdi kernel module built against running kernel, DisplayLink Manager daemon built against same evdi version, udev hotplug rules for Thunderbolt/USB-C docks, GPU-accelerated rendering on Wayland/Hyprland.

## Module: `modules/services/displaylink.nix`

**Host**: nixos (primary workstation, Thunderbolt 4 docks)

## Configuration

```nix
{ config, pkgs, ... }:
let
  evdi = config.boot.kernelPackages.evdi;
  # Build the daemon against the same evdi we ship as a kernel module, so
  # the userspace lib matches the loaded module on the running kernel.
  displaylink = pkgs.displaylink.override { inherit evdi; };
in
{
  # Enable if using wayland
  # nix-prefetch-url --name displaylink-620.zip https://www.synaptics.com/sites/default/files/exe_files/2025-09/DisplayLink%20USB%20Graphics%20Software%20for%20Ubuntu6.2-EXE.zip
  boot.extraModulePackages = [
    evdi
  ];

  # Load evdi at boot so the virtual DRM device exists; the udev hotplug
  # rule only starts the daemon, it does not load the module.
  boot.kernelModules = [
    "evdi"
  ];

  # 99-displaylink.rules tags the dock and asks systemd to start
  # dlm.service when it is plugged in. Without it the device is enumerated
  # over USB but never driven.
  services.udev.packages = [
    displaylink
  ];

  systemd.services.dlm = {
    enable = true;
    description = "DisplayLink Manager Service";
    after = [ "systemd-udevd.service" ];
    requires = [ "systemd-udevd.service" ];
    wantedBy = [ "multi-user.target" ];
    serviceConfig = {
      Type = "simple";
      ExecStart = "${displaylink}/bin/DisplayLinkManager";
      Restart = "on-failure";
      RestartSec = 5;
      User = "root";
      Group = "root";
      LogsDirectory = "displaylink";
    };
  };

  # Enable if using X11
  # services.xserver.videoDrivers = [ "displaylink" "modesetting" ];
};
```

## Components

| Component | Package | Purpose |
|-----------|---------|---------|
| **evdi** | `config.boot.kernelPackages.evdi` | Kernel module for virtual displays |
| **DisplayLink Manager** | `pkgs.displaylink.override { inherit evdi; }` | User-space daemon (dlm) built against same evdi |
| **udev rules** | `services.udev.packages` | Hotplug detection via 99-displaylink.rules |

## Kernel Module

```nix
boot.extraModulePackages = [ evdi ];
boot.kernelModules = [ "evdi" ];
```

- `evdi` — Extensible Virtual Display Interface kernel module
- Built against running kernel via `config.boot.kernelPackages.evdi`
- Loaded at boot via `boot.kernelModules` — **udev rule only starts daemon, doesn't load module**

## DisplayLink Manager (dlm)

```nix
displaylink = pkgs.displaylink.override { inherit evdi; };

systemd.services.dlm = {
  enable = true;
  description = "DisplayLink Manager Service";
  after = [ "systemd-udevd.service" ];
  requires = [ "systemd-udevd.service" ];
  wantedBy = [ "multi-user.target" ];
  serviceConfig = {
    Type = "simple";
    ExecStart = "${displaylink}/bin/DisplayLinkManager";
    Restart = "on-failure";
    RestartSec = 5;
    User = "root";
    Group = "root";
    LogsDirectory = "displaylink";
  };
};
```

- Built with `pkgs.displaylink.override { inherit evdi; }` — matches kernel module
- Runs as root (requires access to `/dev/dri/*`, USB devices)
- Started after `systemd-udevd.service` (udev must be ready)
- Restarts on failure

## Udev Hotplug Rules

```nix
services.udev.packages = [ displaylink ];
```

Installs `99-displaylink.rules` which:
- Tags DisplayLink dock devices
- Starts `dlm.service` on device plug
- Sets permissions for `/dev/dri/*` access

## Hyprland Integration

Monitors config (from `hosts/nixos/home.nix`):
```
DP-1: Chrontel CRT 720×480@60  (pos 4329×3850, scale 1.0) — eww widget
DP-2: LG 24GN50W 1920×1080@144 (pos 489×3250, scale 1.0)   — workspace 1 default
DP-3: HP X24ih 1920×1080@144  (pos 2409×3235, scale 1.0)   — workspace 3 default
DP-4: Elgato 1080HDR 1920×1080@144 (pos 4329×3235, scale 1.0) — crt workspace
```

- DisplayLink dock outputs appear as additional DP/HDMI outputs
- Configured in Hyprland `monitors` section
- `hyprctl monitors` shows all connected displays

## Supported Docks

| Dock | Chipset | Ports | Notes |
|------|---------|-------|-------|
| CalDigit TS4 | DL-6950 | 2×DP, HDMI, 2.5GbE, USB-A/C | Thunderbolt 4 |
| OWC Thunderbolt Dock | DL-6950 | DP, HDMI, 2.5GbE, USB-A/C | Thunderbolt 3/4 |
| Dell WD19TBS | DL-6950 | 2×DP, HDMI, 2.5GbE | Thunderbolt 3 |
| Generic USB-C | DL-6xxx | DP/HDMI, USB-A, Ethernet | USB 3.x/Thunderbolt |

## Usage

```bash
# Check dlm status
systemctl status dlm

# View logs
journalctl -u dlm -f

# List evdi devices
ls /dev/dri/

# Hyprland monitor status
hyprctl monitors

# Restart dlm after dock reconnect
systemctl restart dlm
```

## X11 Support (Commented)

```nix
# Enable if using X11
# services.xserver.videoDrivers = [ "displaylink" "modesetting" ];
```

Currently Wayland-only (Hyprland).

## Troubleshooting

| Issue | Fix |
|-------|-----|
| Dock not detected | Check `lsusb`, `dmesg | grep -i displaylink`, restart `dlm` |
| Monitor not showing | `hyprctl monitors`, check `hyprctl output create headless` |
| Flickering/tearing | Check evdi module loaded (`lsmod | grep evdi`), restart `dlm` |
| Permission denied | `dlm` runs as root, check `User=root` in service |

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, Thunderbolt 4 docks)
- [[03 Devices/Docks and Displays.md|Docks & Displays]] (dock matrix, monitor configs)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Hyprland config)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (nixos hardware module)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/displaylink.nix` (52 lines)*