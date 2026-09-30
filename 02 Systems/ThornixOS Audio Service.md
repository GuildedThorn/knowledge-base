---
summary: "ThornixOS audio service: PipeWire with WirePlumber, PulseAudio compatibility, rtkit real-time scheduling, pavucontrol."
status: active
tags: [reference, systems, thornixos, audio, pipewire, multimedia]
private: false
---

# ThornixOS Audio Service

## Overview

PipeWire-based audio stack with WirePlumber session manager, ALSA/JACK/PulseAudio compatibility, and real-time scheduling via rtkit.

## Module: `modules/services/audio.nix`

```nix
services.pipewire = {
  enable = true;
  pulse.enable = true;
  jack.enable = true;
  alsa = { enable = true; support32Bit = true; };
};
services.pipewire.wireplumber.enable = true;
security.rtkit.enable = true;
services.pulseaudio.enable = false;
environment.systemPackages = [ pavucontrol ];
```

## Components

| Component | Purpose |
|-----------|---------|
| **PipeWire** | Modern audio/video server, replaces PulseAudio/JACK |
| **WirePlumber** | Session/policy manager for PipeWire (replaces media-session) |
| **ALSA** | Kernel audio API, 32-bit support for Wine/Steam |
| **JACK** | Professional audio API compatibility layer |
| **PulseAudio compatibility** | `pulse.enable = true` routes PA clients to PipeWire |
| **rtkit** | Real-time scheduling for low-latency audio |
| **pavucontrol** | GTK volume control / device manager |

## Design Decisions

- **PulseAudio disabled** (`services.pulseaudio.enable = false`) — PipeWire's pulse module handles all PA clients
- **32-bit ALSA** — Required for Steam/Proton/Wine games
- **rtkit** — Grants real-time priority to PipeWire threads without full root
- **WirePlumber** — Modern Lua-based session manager, replaces legacy `media-session`

## Usage

```bash
# Control volume/devices
pavucontrol

# List audio devices
wpctl status

# PipeWire logs
journalctl -u pipewire --user -f
```

## Related

- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (pipewire user config)
- [[03 Devices/Main PC.md|Main PC]] (RTX 4090 HDMI audio)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]

---

*Source: `modules/services/audio.nix`*