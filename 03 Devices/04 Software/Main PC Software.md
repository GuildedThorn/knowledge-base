---
summary: "Verified software stack for the Main PC (`nixos`): desktop apps, dev/AI tooling, gaming/VR/SDR, security modules, and Home Manager programs."
status: active
tags: [software, devices, main-pc, nixos]
---

# Main PC Software

## Purpose

Installed software and configuration notes for the Main PC (`nixos`, `192.168.1.6`, workstation role — see [[03 Devices/Main PC]]).

## Verified Sources

- ThornixOS: `modules/computers/nixos.nix`, `hosts/nixos/system.nix`, `hosts/nixos/home.nix`, `hosts/nixos/networking.nix`, `hosts/nixos/nfs.nix`, `hosts/nixos/secrets.nix`
- Vault: [[02 Systems/NixOS - Host nixos|Host nixos]]

## System Profile & Desktop

- `thorn-interactive` + `hjem`, `desktop-hyprland`, `processor-amd`, `graphics-amd`, `hardware-nixos` (`modules/computers/nixos.nix`).
- Hyprland with host-specific multi-monitor layout; Wayle bar; monitor layout/workspace rules (`hosts/nixos/home.nix`).
- Display: `displaylink`, `nwg-displays`, `nwg-look`; AMD tuning `corectrl`, `openrgb`.
- Home Manager programs: `firefox` (Glance homepage, SearXNG default search), `ghostty`, `zathura`, `zellij`, `lsd`, `obsidian`, `neomutt`, `claude-code`, `opencode` (FreeCAD/Ghidra integrations), `weechat` (OFTC + autojoin), `matcha` (3 Gmail accounts via sops), `loom-client`, `asciinema`, `nixcord`.

## Development & Productivity

- `codex`, `claude-code`, `opencode`, `postman`, `mongodb-compass` (Flatpak), `distrobox`, `android-studio`, Android SDK tools.
- `gnupg-agent`, `direnv` + `nil`, `starship`, `appimage`, `seahorse`, `dconf`, `npm`, `nix-ld`, Flatpak plus selected Flatpak apps (Sober, Vinegar, QRookie, Pulp).
- 3 mail accounts via `mbsync`/`msmtp`/`notmuch`/`neomutt`; printing via CUPS + drivers.

## Creative, Media & Gaming

- Creative/CAD: `blender`, `krita`, `kdenlive`, `orca-slicer`, `fritzing`, `freecad`, `plasticity`, `mixxx`, `hydrogen`, `jellyfin-desktop`.
- Gaming/VR: `steam`, `steam-run`, `steamcmd`, `heroic`, `osu-lazer-bin`, `clonehero`, `retroarch` with `libretro.pcsx-rearmed` and `libretro.pcsx2`, `openxr-loader`, `xrizer`, `wayvr`, `oversteer`, `piper`.
- Comms: `teamspeak6-client`, `element-desktop`, `telegram-desktop`, `slack`.
- SDR/hardware: `chirp`, `arduino`, `arduino-ide`, `pcscd` + `ccid`, YubiKey udev rule.

## Security & Operations

- `thorn.securityTools` fully enabled (all groups, containers, host tuning, targets `./htb-targets`); Hashtopolis agent to `https://hashtopolis.guildedthorn.arpa/api/server.php`.
- Lanzaboote Secure Boot (`pkiBundle = /var/lib/sbctl`); Tailscale (`routingFeatures = both`); telemetry + Velociraptor client via sops secrets.
- System health: `ananicy-cpp`, `earlyoom`, `fwupd`, `ratbagd`, `smartd`, `systemd-oomd`.
- Network: static NM profile on `enp42s0` (`192.168.1.6/24`, gw `192.168.1.1`), DNS `172.16.25.66, 172.16.25.2, 192.168.1.1`, open ports 4455/8500/5201/4444/8000; NFS automount `/mnt/media` from `truenas.guildedthorn.arpa:/platter/media` (NFSv4.2, nofail) — see [[03 Devices/granite|granite]].

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/Main PC|Main PC]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Software Map|Software Map]]
