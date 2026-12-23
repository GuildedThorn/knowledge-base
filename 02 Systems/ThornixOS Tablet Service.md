---
summary: "Tablet support on nixos: uinput kernel module, OpenTabletDriver for Wacom/Huion drawing tablets."
status: active
tags: [reference, systems, thornixos, tablet, wacom, huion, drawing, uinput, opentabletdriver]
private: false
---

# Tablet Support (Drawing Tablets)

## Overview

Drawing tablet support on `nixos` — uinput kernel module, OpenTabletDriver for Wacom/Huion tablets.

## Module: `modules/services/tablets.nix`

**Host**: nixos (primary workstation)

## Configuration

```nix
hardware.uinput.enable = true;
boot.kernelModules = [ "uinput" ];
hardware.opentabletdriver.enable = true;
```

## Components

| Component | Purpose |
|-----------|---------|
| `hardware.uinput.enable` | Enables uinput kernel module (userspace input) |
| `boot.kernelModules = [ "uinput" ]` | Loads uinput at boot |
| `hardware.opentabletdriver.enable` | OpenTabletDriver daemon for Wacom/Huion |

## Supported Tablets

| Brand | Models | Driver |
|-------|--------|--------|
| **Wacom** | Intuos, Cintiq, One, Bamboo | OpenTabletDriver |
| **Huion** | Kamvas, Inspiroy, H610, H950P | OpenTabletDriver |
| **XP-Pen** | Deco, Artist, Star | OpenTabletDriver |
| **Gaomon** | S620, M106K, PD1560 | OpenTabletDriver |
| **Veikk** | VK1560, A15, A30 | OpenTabletDriver |

## OpenTabletDriver

OpenTabletDriver is an open-source, cross-platform tablet driver supporting 100+ devices. Features:
- Per-device configuration (area, buttons, pressure curve)
- Multi-monitor support
- Pressure curve editing
- Button mapping
- Tilt support (where hardware supports)

## OpenTabletDriver Configuration

```bash
# Launch GUI configurator
opentabletdriver-gui

# Or CLI
opentabletdriver-cli

# Systemd service (auto-start)
systemctl --user status opentabletdriver
```

## uinput Kernel Module

```nix
hardware.uinput.enable = true;
boot.kernelModules = [ "uinput" ];
```

- `uinput` — Userspace input subsystem, allows OpenTabletDriver to inject input events
- Loaded at boot via `boot.kernelModules`

## Udev Rules

OpenTabletDriver installs udev rules for device permissions (typically `MODE="0666"` or group `input`).

## GUI Configuration

```bash
# Launch configurator
opentabletdriver-gui

# Or via application menu
```

Per-device settings:
- Screen mapping (multi-monitor)
- Active area
- Pressure curve
- Button mapping
- Tilt sensitivity

## Systemd Service (User)

```bash
# Check status
systemctl --user status opentabletdriver

# Enable/start
systemctl --user enable --now opentabletdriver

# Logs
journalctl --user -u opentabletdriver -f
```

## Troubleshooting

| Issue | Fix |
|-------|-----|
| Tablet not detected | Check `lsusb`, `dmesg`, `libinput list-devices` |
| Pressure not working | Check pressure curve in GUI, verify uinput loaded |
| Buttons not mapping | Check button mapping in GUI, verify device supported |
| Multi-monitor issues | Set screen mapping in GUI per device |

## Kernel Module

```bash
# Verify uinput loaded
lsmod | grep uinput

# Load manually
sudo modprobe uinput
```

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, drawing tablets)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (other hardware)
- [[01 Maps/Devices Map|Devices Map]]
- [[10 Hobbies/3D Printing and Fabrication.md|3D Printing]] (tablet for CAD)

---

*Source: `modules/services/tablets.nix` (19 lines)*