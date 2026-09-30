---
summary: "Complete index of all 61 ThornixOS service modules with options, services, packages, and host assignments."
status: active
tags: [reference, systems, thornixos, services, index]
private: false
---

# ThornixOS Services — Complete Index

All 61 service modules in `modules/services/`. Each entry links to the module source and documents key options, enabled services, packages, and host assignments.

## anvil-ca

**Module**: `services-anvil-ca`  
**Source**: `modules/services/anvil-ca.nix`  
**Hosts**: anvil  

---

## audio

**Module**: `services-audio`  
**Source**: `modules/services/audio.nix`  

### Key Packages

pavucontrol

---

## audit

**Module**: `services-audit`  
**Source**: `modules/services/audit.nix`  

---

## audit-stack

**Module**: `services-audit-stack`  
**Source**: `modules/services/audit-stack.nix`  

---

## authentik

**Module**: `services-authentik`  
**Source**: `modules/services/authentik.nix`  

---

## backup

**Module**: `services-backup`  
**Source**: `modules/services/backup.nix`  
**Has `enable` option**: yes  

---

## bluetooth

**Module**: `services-bluetooth`  
**Source**: `modules/services/bluetooth.nix`  

---

## canary

**Module**: `services-canary`  
**Source**: `modules/services/canary.nix`  

---

## capture-card

**Module**: `services-capture-card`  
**Source**: `modules/services/capture-card.nix`  
**Has `enable` option**: yes  

---

## clamav

**Module**: `services-clamav`  
**Source**: `modules/services/clamav.nix`  

---

## codex

**Module**: `services-codex`  
**Source**: `modules/services/codex.nix`  
**Hosts**: codex  

---

## courier-mail

**Module**: `services-courier-mail`  
**Source**: `modules/services/courier-mail.nix`  

---

## crowdsec

**Module**: `services-crowdsec`  
**Source**: `modules/services/crowdsec.nix`  

---

## displaylink

**Module**: `services-displaylink`  
**Source**: `modules/services/displaylink.nix`  

---

## fingerprint

**Module**: `services-fingerprint`  
**Source**: `modules/services/fingerprint.nix`  

### Enabled Services

- `services.fprintd.enable = true`

---

## flare-agent

**Module**: `services-flare-agent`  
**Source**: `modules/services/flare-agent.nix`  

---

## flare-lab

**Module**: `services-flare-lab`  
**Source**: `modules/services/flare-lab.nix`  
**Has `enable` option**: yes  

### Imports

- `config.nixos.modules.services-flare-lab`

---

## forgejo

**Module**: `services-forgejo`  
**Source**: `modules/services/forgejo.nix`  

---

## geoip

**Module**: `services-geoip`  
**Source**: `modules/services/geoip.nix`  
**Has `enable` option**: yes  

---

## greenbone

**Module**: `services-greenbone`  
**Source**: `modules/services/greenbone.nix`  

---

## hashtopolis-agent

**Module**: `services-hashtopolis-agent`  
**Source**: `modules/services/hashtopolis-agent.nix`  
**Hosts**: nixos  
**Has `enable` option**: yes  

---

## hashtopolis-server

**Module**: `services-hashtopolis-server`  
**Source**: `modules/services/hashtopolis-server.nix`  
**Has `enable` option**: yes  

---

## herald

**Module**: `services-herald`  
**Source**: `modules/services/herald.nix`  

---

## hydra-forge

**Module**: `services-hydra-forge`  
**Source**: `modules/services/hydra-forge.nix`  
**Has `enable` option**: yes  

---

## immich

**Module**: `services-immich`  
**Source**: `modules/services/immich.nix`  

---

## jellyfin

**Module**: `services-jellyfin`  
**Source**: `modules/services/jellyfin.nix`  

---

## keybase

**Module**: `services-keybase`  
**Source**: `modules/services/keybase.nix`  

### Key Packages

keybase, keybase-gui

---

## ksm

**Module**: `services-ksm`  
**Source**: `modules/services/ksm.nix`  
**Has `enable` option**: yes  

---

## media-arr

**Module**: `services-media-arr`  
**Source**: `modules/services/media-arr.nix`  

---

## mongodb

**Module**: `services-mongodb`  
**Source**: `modules/services/mongodb.nix`  

---

## n8n

**Module**: `services-n8n-loom`  
**Source**: `modules/services/n8n.nix`  
**Hosts**: loom  

---

## netbox

**Module**: `services-netbox`  
**Source**: `modules/services/netbox.nix`  

---

## obs

**Module**: `services-obs`  
**Source**: `modules/services/obs.nix`  

---

## observability

**Module**: `services-observability`  
**Source**: `modules/services/observability.nix`  
**Hosts**: shared  
**Has `enable` option**: yes  

### Enabled Services

- `services.alloy.enable = true`

---

## observability-roaming

**Module**: `services-observability-roaming`  
**Source**: `modules/services/observability-roaming.nix`  

---

## ollama

**Module**: `services-ollama`  
**Source**: `modules/services/ollama.nix`  

### Enabled Services

- `services.open-webui.enable = true`

---

## opencanary

**Module**: `services-opencanary`  
**Source**: `modules/services/opencanary.nix`  

---

## opencti

**Module**: `services-opencti`  
**Source**: `modules/services/opencti.nix`  

---

## pixie-netboot

**Module**: `services-pixie-netboot`  
**Source**: `modules/services/pixie-netboot.nix`  
**Hosts**: pixie  

---

## proxmox

**Module**: `services-proxmox`  
**Source**: `modules/services/proxmox.nix`  

---

## proxmox-provisioner

**Module**: `services-proxmox-provisioner`  
**Source**: `modules/services/proxmox-provisioner.nix`  

---

## retroarch

**Module**: `services-retroarch`  
**Source**: `modules/services/retroarch.nix`  

### Key Packages

libretro, pcsx-rearmed, pcsx2, retroarch

---

## sdr

**Module**: `services-sdr`  
**Source**: `modules/services/sdr.nix`  

---

## seaweedfs

**Module**: `services-seaweedfs`  
**Source**: `modules/services/seaweedfs.nix`  

---

## security-tools

**Module**: `services-security-tools`  
**Source**: `modules/services/security-tools.nix`  
**Has `enable` option**: yes  

---

## security-workflow

**Module**: `services-security-workflow`  
**Source**: `modules/services/security-workflow.nix`  
**Has `enable` option**: yes  

---

## spicetify

**Module**: `services-spicetify`  
**Source**: `modules/services/spicetify.nix`  

---

## ssh

**Module**: `services-ssh`  
**Source**: `modules/services/ssh.nix`  

---

## steam

**Module**: `services-steam`  
**Source**: `modules/services/steam.nix`  

### Key Packages

mangohud

---

## suricata

**Module**: `services-suricata`  
**Source**: `modules/services/suricata.nix`  

---

## tablets

**Module**: `services-tablets`  
**Source**: `modules/services/tablets.nix`  

---

## thehive

**Module**: `services-thehive`  
**Source**: `modules/services/thehive.nix`  

---

## thornbot

**Module**: `services-thornbot`  
**Source**: `modules/services/thornbot.nix`  
**Hosts**: thornbot  

---

## thorncloud-acme

**Module**: `services-thorncloud-acme`  
**Source**: `modules/services/thorncloud-acme.nix`  
**Has `enable` option**: yes  

---

## vaultwarden

**Module**: `services-vaultwarden`  
**Source**: `modules/services/vaultwarden.nix`  
**Hosts**: vault  

---

## velociraptor

**Module**: `services-velociraptor`  
**Source**: `modules/services/velociraptor.nix`  

---

## velociraptor-client

**Module**: `services-velociraptor-client`  
**Source**: `modules/services/velociraptor-client.nix`  
**Has `enable` option**: yes  

---

## vmware

**Module**: `services-vmware`  
**Source**: `modules/services/vmware.nix`  

---

## vmware-guest

**Module**: `services-vmware-guest`  
**Source**: `modules/services/vmware-guest.nix`  

---

## vr

**Module**: `services-vr`  
**Source**: `modules/services/vr.nix`  

---

## zeek

**Module**: `services-zeek`  
**Source**: `modules/services/zeek.nix`  
**Has `enable` option**: yes  

---

