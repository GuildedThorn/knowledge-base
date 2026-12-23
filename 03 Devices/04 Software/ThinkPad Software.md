---
summary: "Verified software stack for the ThinkPad T15 (`scout`): Hyprland, ThinkPad power/fan tooling, WireGuard road-warrior, and laptop desktop apps."
status: active
tags: [software, devices, thinkpad, nixos]
---

# ThinkPad Software

## Purpose

Installed software and configuration notes for the ThinkPad T15 (`scout`, roaming workstation role — see [[03 Devices/ThinkPad T15]]).

## Verified Sources

- ThornixOS: `modules/computers/scout.nix`, `modules/hardware/scout.nix`, `hosts/scout/system.nix`, `hosts/scout/home.nix`, `hosts/scout/networking.nix`, `hosts/scout/wireguard.nix`, `hosts/scout/secrets.nix`
- Vault: [[02 Systems/NixOS - Host scout|Host scout]]

## System Profile & Desktop

- `thorn-interactive` + `hjem`, `desktop-hyprland`, `processor-intel`, `graphics-intel`, `hardware-scout`; services: `audio`, `bluetooth`, `clamav`, `displaylink`, `fingerprint`, `obs`, `observability-roaming`, `spicetify`, `sdr`, `ssh`.
- Hyprland rice/wallpaper with `suspendTimeout = 1800`; DVI/HDMI/eDP monitor layout and Wayle wildcard bar layout ("wildcard layout follows the ThinkPad", `hosts/scout/home.nix`).
- Home Manager programs: `firefox` (Glance homepage, SearXNG default), `ghostty`, `zathura`, `zellij`, `obsidian`, `claude-code`, `opencode` (FreeCAD/Ghidra integrations), `loom-client`, `asciinema`.

## Laptop & Hardware Tooling

- `thinkfan` with `/proc/acpi/ibm/thermal` and `/proc/acpi/ibm/fan` (`tpacpi`) and aggressive fan levels (see [[03 Devices/ThinkPad T15]]).
- `tlp` with battery charge thresholds (`START/STOP_CHARGE_THRESH_BAT0 = 75/80`); `upower`, `brightnessctl`, `udisks2`, `avahi`, `gvfs`.
- `networkmanager` with `wifi.powersave = true`; DHCP resolver per network (no static DNS pin).
- Lanzaboote Secure Boot; `fingerprint` (biometric auth); `pcscd`, `displaylink`, SDR tooling from the `sdr` service, `spicetify`.
- Hardware: xhci/nvme/usb/sd/rtsx initrd modules, `kvm-intel`, LUKS root+swap, 32G swapfile (`modules/hardware/scout.nix`).

## Applications & Security

- `postman`, `keepassxc`, `codex`, `claude-code`, `blender`, `krita`, `kdenlive`, `orca-slicer`, `fritzing`, `plasticity`, `chirp`, `gphoto2`, `jellyfin-desktop`, `glance`, `corectrl`, `openrgb`, `nwg-displays`/`nwg-look`, comms and audio apps (`hosts/scout/system.nix`).
- WireGuard road-warrior profiles `wg0` (full tunnel) / `wg1` (split tunnel) with aliases `vpn-full`, `vpn-split`, `vpn-off`, `vpn-status`; DNS `10.10.10.1` on tunnel (`hosts/scout/wireguard.nix`) — see [[05 Network/WireGuard - Road Warrior|WireGuard Road Warrior]].
- Tailscale (`routingFeatures = both`), printing, Flatpak (+MongoDB Compass), `ananicy-cpp`, `earlyoom`, `fwupd`, `ratbagd`, `smartd`, `systemd-oomd`; sops secrets for WireGuard keys and telemetry.

## Related

- [[03 Devices/04 Software/Software Index|Software Index]]
- [[03 Devices/ThinkPad T15|ThinkPad T15]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Software Map|Software Map]]
