---
summary: "Elgato 4K Pro capture card preview service on nixos/viewfinder: PCIe card detection via udev, Hyprland headless output, mpv fullscreen preview, uaccess permissions."
status: active
tags: [reference, systems, thornixos, capture-card, elgato, hyprland, mpv, pcie]
private: false
---

# Elgato 4K Pro Capture Card Preview

## Overview

User-level systemd service that provides a fullscreen mpv preview of the Elgato 4K Pro PCIe capture card on a Hyprland headless output. Used for screen sharing the capture feed without it appearing on a physical monitor.

## Module: `modules/services/capture-card.nix`

**Hosts**: nixos, viewfinder (both have Elgato 4K Pro / sc0710 firmware)

## Architecture

```
PCIe Card → sc0710 driver → /dev/video* → udev match (ID_V4L_PRODUCT)
                    ↓
            systemd user service (graphical-session.target)
                    ↓
            Hyprland headless output (CAPTURE-OUT)
                    ↓
            mpv fullscreen (av://v4l2:/dev/videoX)
                    ↓
            Screen share picker sees "Elgato Capture Preview" window
```

## Module Options (`thorn.captureCard`)

| Option | Default | Description |
|--------|---------|-------------|
| `enable` | false | Enable the preview service |
| `productPattern` | `*Elgato 4K Pro*` | udev glob for `ID_V4L_PRODUCT` |
| `headlessOutput` | `CAPTURE-OUT` | Hyprland headless output name |
| `windowTitle` | `Elgato Capture Preview` | mpv window title (for Hyprland rules) |
| `headlessMode` | `1920x1080@60` | Mode for headless output |
| `headlessScale` | `1` | Scale factor for headless output |
| `pollIntervalSeconds` | `1` | Card detection poll interval |

## Key Implementation Details

**Card Detection**: Matches on `ID_V4L_PRODUCT` (not USB IDs) because:
- 4K Pro is PCIe behind sc0710 driver
- No `ID_VENDOR_ID` exposed
- Video node numbering shifts with other devices
- Must skip v4l2loopback ("OBS Cam")

```bash
# Find card
udevadm info --query=property --name=/dev/video0 | grep ID_V4L_PRODUCT
```

**Headless Output**: Created via `hyprctl output create headless CAPTURE-OUT`, mode set via `hyprctl eval "hl.monitor({ output='CAPTURE-OUT', mode='1920x1080@60', scale=1 })"`. Preview never starts without this output, so it never falls back to a physical display.

**mpv Launch**: 
```bash
mpv "av://v4l2:/dev/videoX" \
  --profile=low-latency --untimed \
  --title="Elgato Capture Preview" \
  --no-border --keep-open=yes --osd-level=0 \
  --no-osc --no-osd-bar --no-input-default-bindings --input-conf=/dev/null
```

**Permissions**: udev rule grants uaccess to video4linux subsystem:
```nix
services.udev.extraRules = ''
  SUBSYSTEM=="video4linux", TAG+="uaccess"
'';
```

**Signal Handling**: Explicit trap for SIGTERM/SIGINT/EXIT to clean up mpv process.

## Hyprland Integration

Window rule (in `modules/home-manager/hyprland/window-rules.nix`):
```nix
windowrulev2 = "float, title:Elgato Capture Preview";
windowrulev2 = "monitor CAPTURE-OUT, title:Elgato Capture Preview";
```

## Usage

```bash
# Check service status
systemctl --user status elgato-capture-preview

# View logs
journalctl --user -u elgato-capture-preview -f

# Manual card detection test
for node in /dev/video*; do
  udevadm info --query=property --name="$node" 2>/dev/null | grep -q "ID_V4L_PRODUCT=.*Elgato 4K Pro" && echo $node
done
```

## Firmware Dependency

Requires `hardware-sc0710-firmware` module (ECP5 FPGA config for Elgato 4K Pro):
- Vendor: `1cfa:0012` (4K Pro, not MK.2 `1cfa:000e`)
- Firmware: `SC0710.FWI.HEX` (vendored from Windows driver, sha256 `80558bb8...`)
- Installed via `hardware.firmware` → survives rebuild/reinstall
- Gated on `hardware.sc0710.enable` from upstream `sc0710` input

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host)
- [[03 Devices/Viewfinder Capture.md|Viewfinder]] (capture workstation)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (sc0710 firmware)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Hyprland rules)

---

*Source: `modules/services/capture-card.nix` (276 lines)*