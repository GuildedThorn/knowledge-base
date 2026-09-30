---
summary: "Complete index of all 31 ThornixOS host configurations with hardware, desktop, services, and per-host settings."
status: active
tags: [reference, systems, thornixos, hosts, index]
private: false
---

# ThornixOS Hosts — Complete Index

All 31 host configurations in `modules/computers/`. Each host composes hardware, processor, graphics, desktop, and service modules.

## anvil

**Source**: `modules/computers/anvil.nix`  
**Inventory entry**: anvil  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-anvil-ca`
- `config.nixos.modules.services-canary`

---

## atlas

**Source**: `modules/computers/atlas.nix`  
**Inventory entry**: atlas  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-netbox`
- `config.nixos.modules.services-thorncloud-acme`

---

## casebook

**Source**: `modules/computers/casebook.nix`  
**Inventory entry**: casebook  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-thehive`
- `config.nixos.modules.services-thorncloud-acme`

---

## codex

**Source**: `modules/computers/codex.nix`  
**Inventory entry**: codex  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-codex`
- `config.nixos.modules.services-thorncloud-acme`

---

## courier

**Source**: `modules/computers/courier.nix`  
**Inventory entry**: courier  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-courier-mail`
- `config.nixos.modules.services-thorncloud-acme`

---

## deck

**Source**: `modules/computers/deck.nix`  
**Inventory entry**: deck  

### Module Composition

- `config.nixos.modules.desktop-kde-wle`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-bluetooth`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.thorn-interactive`

### Enabled Services

- `services.flatpak.enable = true`

---

## firewall

**Source**: `modules/computers/firewall.nix`  
**Inventory entry**: firewall  

### Module Composition

- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-suricata`
- `config.nixos.modules.thorn-headless`

### Enabled Services

- `services.irqbalance.enable = true`
- `services.sshguard.enable = true`
- `services.vnstat.enable = true`

### Additional Packages

ethtool, wireguard-tools

---

## forge

**Source**: `modules/computers/forge.nix`  
**Inventory entry**: forge  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-hydra-forge`
- `config.nixos.modules.services-thorncloud-acme`

---

## granite

**Source**: `modules/computers/granite.nix`  
**Inventory entry**: granite, identity  

### Module Composition

- `config.nixos.modules.hardware-nixos`
- `config.nixos.modules.services-forgejo`
- `config.nixos.modules.services-immich`
- `config.nixos.modules.services-jellyfin`
- `config.nixos.modules.services-media-arr`
- `config.nixos.modules.services-mongodb`
- `config.nixos.modules.services-seaweedfs`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-thorncloud-acme`
- `config.nixos.modules.thorn-headless`

---

## herald

**Source**: `modules/computers/herald.nix`  
**Inventory entry**: herald  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-herald`
- `config.nixos.modules.services-thorncloud-acme`

---

## hound

**Source**: `modules/computers/hound.nix`  
**Inventory entry**: hound  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-thorncloud-acme`
- `config.nixos.modules.services-velociraptor`

---

## identity

**Source**: `modules/computers/identity.nix`  
**Inventory entry**: identity  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-authentik`

---

## loom

**Source**: `modules/computers/loom.nix`  
**Inventory entry**: loom  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-n8n-loom`
- `config.nixos.modules.services-thorncloud-acme`

---

## lure

**Source**: `modules/computers/lure.nix`  
**Inventory entry**: lure  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-opencanary`

---

## mac

**Source**: `modules/computers/mac.nix`  
**Inventory entry**: mac  

### Module Composition

- `config.nixos.modules.desktop-xfce-i3`
- `config.nixos.modules.graphics-amd`
- `config.nixos.modules.processor-intel`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-ksm`
- `config.nixos.modules.services-proxmox`
- `config.nixos.modules.services-proxmox-provisioner`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-zeek`
- `config.nixos.modules.thorn-interactive`

---

## mitm

**Source**: `modules/computers/mitm.nix`  
**Inventory entry**: mitm, shared  

### Module Composition

- `config.nixos.modules.hardware-mitm`
- `config.nixos.modules.services-hashtopolis-server`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-thorncloud-acme`
- `config.nixos.modules.thorn-headless`

---

## nixos

**Source**: `modules/computers/nixos.nix`  
**Inventory entry**: nixos  

### Module Composition

- `config.nixos.modules.desktop-hyprland`
- `config.nixos.modules.graphics-amd`
- `config.nixos.modules.hardware-nixos`
- `config.nixos.modules.processor-amd`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-bluetooth`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-crowdsec`
- `config.nixos.modules.services-displaylink`
- `config.nixos.modules.services-fingerprint`
- `config.nixos.modules.services-hashtopolis-agent`
- `config.nixos.modules.services-ollama`
- `config.nixos.modules.services-retroarch`
- `config.nixos.modules.services-sdr`
- `config.nixos.modules.services-security-tools`
- `config.nixos.modules.services-spicetify`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-steam`
- `config.nixos.modules.services-tablets`
- `config.nixos.modules.services-velociraptor-client`
- `config.nixos.modules.services-vr`
- `config.nixos.modules.thorn-glance`
- `config.nixos.modules.thorn-interactive`

### Enabled Services

- `services.ananicy.enable = true`
- `services.dbus.enable = true`
- `services.earlyoom.enable = true`
- `services.flatpak.enable = true`
- `services.fwupd.enable = true`
- `services.gvfs.enable = true`
- `services.pcscd.enable = true`
- `services.ratbagd.enable = true`
- `services.udisks2.enable = true`

### Additional Packages

android-studio, android-tools, arduino-ide, asciinema, chirp, clonehero, codex, displaylink, element-desktop, ffmpeg, fritzing, grim, heroic, jellyfin-desktop, kdePackages, krita, mkuimage, nwg-look, openrgb, osu-lazer-bin, pcsx-rearmed, pcsx2, piper, retroarch, slack, steam-run, swaybg, virt-viewer, wayvr, xrizer

---

## oracle

**Source**: `modules/computers/oracle.nix`  
**Inventory entry**: oracle  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-opencti`
- `config.nixos.modules.services-thorncloud-acme`

---

## pixie

**Source**: `modules/computers/pixie.nix`  
**Inventory entry**: pixie  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-pixie-netboot`

---

## proxmox-guest

**Source**: `modules/computers/proxmox-guest.nix`  
**Inventory entry**: proxmox-guest  

### Module Composition

- `config.nixos.modules.desktop-xfce-i3`
- `config.nixos.modules.hardware-proxmox-guest`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.thorn-glance`
- `config.nixos.modules.thorn-interactive`

### Enabled Services

- `services.qemuGuest.enable = true`

---

## resolver

**Source**: `modules/computers/resolver.nix`  
**Inventory entry**: shared, resolver  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-thorncloud-acme`

---

## scout

**Source**: `modules/computers/scout.nix`  
**Inventory entry**: scout  

### Module Composition

- `config.nixos.modules.desktop-hyprland`
- `config.nixos.modules.graphics-intel`
- `config.nixos.modules.hardware-scout`
- `config.nixos.modules.processor-intel`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-bluetooth`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-displaylink`
- `config.nixos.modules.services-fingerprint`
- `config.nixos.modules.services-obs`
- `config.nixos.modules.services-observability-roaming`
- `config.nixos.modules.services-sdr`
- `config.nixos.modules.services-spicetify`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.thorn-glance`
- `config.nixos.modules.thorn-interactive`

### Enabled Services

- `services.ananicy.enable = true`
- `services.dbus.enable = true`
- `services.earlyoom.enable = true`
- `services.flatpak.enable = true`
- `services.fwupd.enable = true`
- `services.gvfs.enable = true`
- `services.pcscd.enable = true`
- `services.ratbagd.enable = true`
- `services.thermald.enable = true`
- `services.udisks2.enable = true`
- `services.upower.enable = true`

### Additional Packages

android-studio, android-tools, blender, brightnessctl, chirp, claude-code, codex, element-desktop, ethtool, fritzing, glance, gphoto2, hydrogen, jellyfin-desktop, kdePackages, keepassxc, komikku, krita, mixxx, networkmanager, nwg-displays, nwg-look, openrgb, orca-slicer, piper, plasticity, postman, system-config-printer, teamspeak6-client, telegram-desktop

---

## sieve

**Source**: `modules/computers/sieve.nix`  
**Inventory entry**: sieve  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-greenbone`
- `config.nixos.modules.services-thorncloud-acme`

---

## soc

**Source**: `modules/computers/soc.nix`  
**Inventory entry**: soc  

### Module Composition

- `config.nixos.modules.hardware-qemu-guest`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-crowdsec`
- `config.nixos.modules.services-security-workflow`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.thorn-headless`

---

## thornbot

**Source**: `modules/computers/thornbot.nix`  
**Inventory entry**: thornbot  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-thornbot`

### Enabled Services

- `services.thornbot.enable = true`

---

## vault

**Source**: `modules/computers/vault.nix`  
**Inventory entry**: vault  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-thorncloud-acme`
- `config.nixos.modules.services-vaultwarden`

---

## viewfinder

**Source**: `modules/computers/viewfinder.nix`  
**Inventory entry**: viewfinder  

### Module Composition

- `config.nixos.modules.desktop-hyprland`
- `config.nixos.modules.graphics-nvidia`
- `config.nixos.modules.hardware-sc0710-firmware`
- `config.nixos.modules.hardware-viewfinder`
- `config.nixos.modules.processor-amd`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-bluetooth`
- `config.nixos.modules.services-capture-card`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-flare-agent`
- `config.nixos.modules.services-flare-lab`
- `config.nixos.modules.services-hashtopolis-agent`
- `config.nixos.modules.services-obs`
- `config.nixos.modules.services-proxmox`
- `config.nixos.modules.services-spicetify`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-zeek`
- `config.nixos.modules.thorn-interactive`

### Enabled Services

- `services.earlyoom.enable = true`
- `services.fwupd.enable = true`

### Additional Packages

2070, CLI, GPUs, Hashtopolis, agent, agents, box, driven, ffmpeg, for, ghostty, hash-cracking, hashcat, host, is, its, jellyfin-desktop, manual, nwg-displays, of, one, own, s, the, these, this, two, use, v4l-utils, work

---

## vmware-guest

**Source**: `modules/computers/vmware-guest.nix`  
**Inventory entry**: vmware-guest  

### Module Composition

- `config.nixos.modules.desktop-xfce-i3`
- `config.nixos.modules.hardware-bios-placeholder`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-vmware-guest`
- `config.nixos.modules.thorn-interactive`

---

## vmware-test

**Source**: `modules/computers/vmware-test.nix`  
**Inventory entry**: vmware-test  

### Module Composition

- `config.nixos.modules.desktop-xfce-i3`
- `config.nixos.modules.hardware-bios-placeholder`
- `config.nixos.modules.services-audio`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-ssh`
- `config.nixos.modules.services-vmware-guest`
- `config.nixos.modules.thorn-interactive`

---

## voice-office

**Source**: `modules/computers/voice-office.nix`  
**Inventory entry**: voice-office  

### Additional Packages

alsa-utils, git

---

## websites

**Source**: `modules/computers/websites.nix`  
**Inventory entry**: websites  

### Module Composition

- `config.nixos.modules.profile-qemu-server`
- `config.nixos.modules.services-canary`
- `config.nixos.modules.services-clamav`
- `config.nixos.modules.services-crowdsec`
- `config.nixos.modules.services-suricata`

### Enabled Services

- `services.rabbitmq.enable = true`

---

