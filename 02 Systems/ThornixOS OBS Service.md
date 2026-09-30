---
summary: "OBS Studio on nixos: v4l2loopback for virtual camera, plugins (wlrobs, background removal, pipewire audio, optional AMD VAAPI, gstreamer)."
status: active
tags: [reference, systems, thornixos, obs, streaming, recording, virtual-camera, v4l2loopback, pipewire]
private: false
---

# OBS Studio

## Overview

OBS Studio on nixos -- streaming/recording with v4l2loopback virtual camera, plugins for Wayland capture (wlrobs), background removal, PipeWire audio, optional AMD VAAPI hardware encoding, gstreamer.

## Module: modules/services/obs.nix

Host: nixos (primary workstation)

## Configuration

programs.obs-studio = {
  enable = true;

  plugins = with pkgs.obs-studio-plugins; [
    wlrobs
    obs-backgroundremoval
    obs-pipewire-audio-capture

    # optional AMD hardware acceleration
    obs-vaapi

    obs-gstreamer
  ];
};

boot.extraModulePackages = with config.boot.kernelPackages; [
  v4l2loopback
];

boot.extraModprobeConfig = ''
  options v4l2loopback devices=1 video_nr=10 card_label="OBS Cam" exclusive_caps=1 max_buffers=2
'';

## Components

| Component | Package | Purpose |
|-----------|---------|---------|
| OBS Studio | obs-studio | Main application |
| wlrobs | obs-studio-plugins.wlrobs | Wayland screen capture (pipewire) |
| obs-backgroundremoval | obs-studio-plugins.obs-backgroundremoval | AI background removal |
| obs-pipewire-audio-capture | obs-studio-plugins.obs-pipewire-audio-capture | PipeWire audio sources |
| obs-vaapi | obs-studio-plugins.obs-vaapi | AMD VAAPI hardware encoding (optional) |
| obs-gstreamer | obs-studio-plugins.obs-gstreamer | GStreamer integration |

## v4l2loopback (Virtual Camera)

boot.extraModulePackages = [ v4l2loopback ];

boot.extraModprobeConfig = ''
  options v4l2loopback devices=1 video_nr=10 card_label="OBS Cam" exclusive_caps=1 max_buffers=2
'';

Creates /dev/video10 labeled "OBS Cam" with exclusive caps for OBS virtual camera output.

## Plugins

| Plugin | Purpose |
|--------|---------|
| wlrobs | Wayland screen capture via PipeWire (required for Hyprland) |
| obs-backgroundremoval | AI-powered background removal (requires model download) |
| obs-pipewire-audio-capture | PipeWire audio source/capture (replaces PulseAudio) |
| obs-vaapi | AMD VAAPI hardware encoding (requires AMD GPU, rocm) |
| obs-gstreamer | GStreamer pipeline integration |

## Usage

```bash
# Launch OBS
obs

# Start virtual camera (in OBS: Tools -> Start Virtual Camera)
# Output appears as /dev/video10 "OBS Cam"

# Use in video calls
# Select "OBS Cam" as camera in Discord, Zoom, Firefox, etc.
```

## AMD VAAPI (Optional)

```nix
# Uncomment in plugins list:
# obs-vaapi
```

Requires:
- AMD GPU (services.ollama.package = pkgs.ollama-rocm)
- rocm packages installed
- VAAPI driver (mesa-vaapi)

## PipeWire Audio

obs-pipewire-audio-capture provides:
- Desktop audio capture (PipeWire)
- Application audio capture
- Microphone input
- No PulseAudio dependency

## Related

- 03 Devices/Main PC.md (nixos host, AMD GPU, streaming)
- 02 Systems/ThornixOS Home Manager Services.md (Ghostty, NixVim, Firefox)
- 01 Maps/Hobbies Map.md (Streaming Setup)
- 01 Maps/Devices Map.md (Devices Map)

Source: modules/services/obs.nix (32 lines)