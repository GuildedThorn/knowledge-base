---
summary: "SDR (HackRF, RTL-SDR) on nixos: hardware.enable for hackrf and rtl-sdr, hackrf package for CLI tools."
status: active
tags: [reference, systems, thornixos, sdr, hackrf, rtl-sdr, radio, gnu-radio]
private: false
---

# SDR (Software Defined Radio)

## Overview

SDR support on `nixos` — HackRF One and RTL-SDR hardware support via NixOS hardware enablement, HackRF CLI tools in system packages.

## Module: `modules/services/sdr.nix`

**Host**: nixos (primary workstation), mitm (lab host)

## Configuration

```nix
environment.systemPackages = [
  pkgs.hackrf
];

hardware.rtl-sdr.enable = true;
hardware.hackrf.enable = true;
```

## Hardware Support

| Device | NixOS Option | Package | Purpose |
|--------|--------------|---------|---------|
| **HackRF One** | `hardware.hackrf.enable` | `hackrf` | Wideband SDR (1 MHz - 6 GHz) |
| **RTL-SDR** | `hardware.rtl-sdr.enable` | (kernel module) | RTL2832U dongles (24-1766 MHz) |

## HackRF Package

```nix
environment.systemPackages = [ pkgs.hackrf ];
```

Provides CLI tools:
- `hackrf_info` — Device info, firmware version
- `hackrf_transfer` — RX/TX raw samples
- `hackrf_cpldjtag` — CPLD programming
- `hackrf_spiflash` — SPI flash programming
- `hackrf_debug` — Register read/write

## RTL-SDR

```nix
hardware.rtl-sdr.enable = true;
```

Enables:
- Kernel module `rtl2832u` / `rtl2830`
- udev rules for device permissions
- `rtl_sdr`, `rtl_tcp`, `rtl_fm`, `rtl_adsb`, `rtl_power` commands

## Udev Rules

Both modules add udev rules for device access (typically `MODE="0666"` or group `plugdev`).

## Usage

```bash
# HackRF
hackrf_info                    # Show device info
hackrf_transfer -r file.iq -f 100M -s 20M  # Receive
hackrf_transfer -t file.iq -f 100M -s 20M  # Transmit

# RTL-SDR
rtl_test                       # Test device
rtl_sdr -f 100M -s 2.4M - | ... # Pipe samples
rtl_fm -f 100.3M -M wbfm | aplay -r 32k -f S16_LE -c 1  # FM radio

# GNU Radio (if installed)
gnuradio-companion
```

## GNU Radio (Optional)

For GNU Radio flowgraphs, add:
```nix
environment.systemPackages = [ pkgs.gnuradio ];
```

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, HackRF One)
- [[10 Hobbies/Amateur Radio and SDR.md|Amateur Radio & SDR]] (hobby notes)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (GNU Radio, SDR tools)
- [[01 Maps/Hobbies Map|Hobbies Map]] (Amateur Radio & SDR)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/sdr.nix` (19 lines)*