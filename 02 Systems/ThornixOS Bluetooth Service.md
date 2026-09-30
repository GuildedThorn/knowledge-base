---
summary: "Bluetooth on nixos: BlueZ with blueman, auto-enable, fast connect, experimental features, privacy=device, game controller support (hid-sony), uinput, blueman GUI."
status: active
tags: [reference, systems, thornixos, bluetooth, bluez, blueman, uinput, game-controller, pipewire]
private: false
---

# Bluetooth

## Overview

Bluetooth on `nixos` — BlueZ stack with blueman GUI, auto-enable, fast connect, experimental features, privacy device mode, game controller support (DualShock 4), uinput for input devices.

## Module: `modules/services/bluetooth.nix`

**Host**: nixos (primary workstation)

## Configuration

```nix
hardware.bluetooth = {
  enable = true;
  powerOnBoot = true;
  input.General.ClassicBondedOnly = false;
  settings = {
    General = {
      AutoEnable = true;
      FastConnectable = true;
      Experimental = true;
      JustWorksRepairing = "always";
      Privacy = "device";
    };
  };
  package = pkgs.bluez;
};

services.blueman.enable = lib.mkDefault true;

# Enable game controller support
hardware.uinput.enable = true;

# DualShock 4 kernel driver
boot.kernelModules = [
  "hid-sony"
  "hid-sony-ps"
  "hid-playstation"
];
```

## BlueZ Settings

| Setting | Value | Purpose |
|---------|-------|---------|
| `enable` | `true` | Enable Bluetooth |
| `powerOnBoot` | `true` | Power on controller at boot |
| `AutoEnable` | `true` | Auto-enable controller |
| `FastConnectable` | `true` | Fast connection mode |
| `Experimental` | `true` | Enable experimental features |
| `JustWorksRepairing` | `"always"` | Auto-accept pairing |
| `Privacy` | `"device"` | MAC address randomization |
| `package` | `pkgs.bluez` | BlueZ package |

## Blueman GUI

```nix
services.blueman.enable = lib.mkDefault true;
```

- GTK Bluetooth manager
- System tray applet
- Pairing wizard, device management

## Game Controller Support

```nix
hardware.uinput.enable = true;

boot.kernelModules = [
  "hid-sony"
  "hid-sony-ps"
  "hid-playstation"
];
```

| Module | Purpose |
|--------|---------|
| `uinput` | Userspace input device support |
| `hid-sony` | Sony HID devices |
| `hid-sony-ps` | PlayStation-specific Sony HID |
| `hid-playstation` | PlayStation controllers (DualShock 4, DualSense) |

## PipeWire Integration (from base.nix)

```nix
services.pipewire = {
  enable = true;
  pulse.enable = true;
  jack.enable = true;
  alsa = { enable = true; support32Bit = true; };
};
services.pipewire.wireplumber.enable = true;
```

Bluetooth audio routed through PipeWire/WirePlumber.

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, Bluetooth headsets, controllers)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (yubikey-manager, gpg-agent)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/bluetooth.nix` (35 lines)*