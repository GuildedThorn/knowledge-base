---
summary: "Keybase on nixos: KBFS via services.kbfs.enable, systemd user services with keybase.slice, git-remote-keybase, GUI client, per-device provisioning."
status: active
tags: [reference, systems, thornixos, keybase, kbfs, git, encryption, chat, teams]
private: false
---

# Keybase

## Overview

Keybase on `nixos` — KBFS encrypted filesystem via `services.kbfs.enable`, systemd user services with `keybase.slice`, git-remote-keybase for encrypted git repos, GUI client, per-device provisioning via `keybase login`.

## Module: `modules/services/keybase.nix`

**Host**: nixos (primary workstation)

## Configuration

```nix
services.kbfs = {
  enable = true;
  mountPoint = "%t/kbfs";
  extraFlags = [ "-label %u" ];
};

systemd.user.services = {
  keybase.serviceConfig.Slice = "keybase.slice";

  kbfs = {
    environment = {
      KEYBASE_RUN_MODE = "prod";
    };
    serviceConfig.Slice = "keybase.slice";
  };

  keybase-gui = {
    description = "Keybase GUI";
    requires = [ "keybase.service" "kbfs.service" ];
    after = [ "keybase.service" "kbfs.service" ];
    serviceConfig = {
      ExecStart = "${pkgs.keybase-gui}/share/keybase/Keybase";
      PrivateTmp = true;
      Slice = "keybase.slice";
    };
  };
};

environment.systemPackages = with pkgs; [
  keybase
  keybase-gui
];
```

## Keybase Slice

```nix
systemd.user.services.keybase.serviceConfig.Slice = "keybase.slice";
systemd.user.services.kbfs.serviceConfig.Slice = "keybase.slice";
systemd.user.services.keybase-gui.serviceConfig.Slice = "keybase.slice";
```

Resource isolation via systemd slice (CPU/memory limits if configured).

## KBFS (Keybase Filesystem)

```bash
# Mount point
/keybase/

# Structure
/keybase/public/<user>/      # Public files (signed, verifiable)
/keybase/private/<user>,<user>/  # Private encrypted chat/files
/keybase/team/<team>/       # Team shared folders
```

- FUSE mount at `/keybase/` (via `services.kbfs.enable`)
- End-to-end encrypted
- Automatic sync across devices
- `keybase fs ls` — list mounts
- `keybase fs sync` — force sync

## Git Remote Helper

```bash
# Clone encrypted repo
git clone keybase://private/user/repo

# Push to Keybase
git push keybase main

# Team repo
git clone keybase://team/teamname/repo
```

- `git-remote-keybase` handles encryption/decryption transparently
- Repos stored in KBFS (encrypted at rest)

## GUI Client

```bash
# Start GUI (systemd user service)
systemctl --user start keybase-gui

# Or from application menu
```

- Auto-starts via `systemd.user.services.keybase-gui`
- Depends on `keybase.service` and `kbfs.service`
- Runs in `keybase.slice`

## Device Provisioning

```bash
# First device
keybase login
# Enter passphrase, paper key generated

# Additional devices
keybase login
# Choose "I already have a key" -> paper key or device auth
```

- First device: generates paper key (write down!)
- Additional devices: paper key or existing device authorization
- `keybase device list` — list provisioned devices
- `keybase device remove <id>` — revoke device

## Paper Key

```bash
# Generate new paper key
keybase passphrase set --generate

# Export existing
keybase passphrase export
```

- 12-word mnemonic (BIP39)
- Required for new device provisioning
- Store securely (password manager, physical safe)

## Teams

```bash
# Create team
keybase team create <teamname>

# Add member
keybase team add-member <teamname> <username>

# Team shared folder
ls /keybase/team/<teamname>/
```

## Chat

```bash
# Send message
keybase chat send <username> "message"

# List conversations
keybase chat list

# Attach file
keybase chat attach <username> /path/to/file
```

- End-to-end encrypted
- Exploding messages (`keybase chat send --exploding-lifetime 1h`)
- Reactions, edits, deletions

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (other user-space tools)
- [[01 Maps/Software Map|Software Map]]
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/keybase.nix` (46 lines)*