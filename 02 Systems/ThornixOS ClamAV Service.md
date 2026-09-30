---
summary: "ClamAV antivirus on nixos/scout: daemon + freshclam updater, signature database auto-update, manual scan via clamscan."
status: active
tags: [reference, systems, thornixos, clamav, antivirus, malware, scanner]
private: false
---

# ClamAV Antivirus

## Overview

ClamAV on `nixos` and `scout` — daemon + freshclam updater for signature database, manual scanning via `clamscan`.

## Module: `modules/services/clamav.nix`

**Hosts**: nixos, scout (any host with `thorn.securityTools.enable`)

## Configuration

```nix
environment.systemPackages = [ pkgs.clamav ];

services.clamav.daemon.enable = true;
services.clamav.updater.enable = true;
```

## Services

| Service | Purpose |
|---------|---------|
| `clamav.daemon` | `clamd` — on-access scanning daemon, listens on Unix socket |
| `clamav.updater` | `freshclam` — signature database auto-updater (hourly timer) |

## Usage

```bash
# Scan file/directory
clamscan -r /path/to/scan

# Scan with daemon (faster, requires clamd running)
clamdscan -r /path/to/scan

# Update signatures manually
freshclam

# Check daemon status
systemctl status clamav-daemon
systemctl status clamav-updater
```

## Daemon Socket

- Default: `/run/clamav/clamd.sock`
- Access: `clamav` group (add user for `clamdscan`)

```bash
# Add user to clamav group
sudo usermod -a -G clamav $USER
```

## Freshclam Timer

- Default: hourly (`OnCalendar=hourly`)
- Config: `/etc/clamav/freshclam.conf`
- Logs: `journalctl -u clamav-updater`

## Integration with Security Tools

Enabled when `thorn.securityTools.enable = true` (part of `thorn-headless` / `thorn-interactive` profiles).

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (clamav module)
- [[02 Systems/ThornixOS Security Tools|Security Tools]] (malware analysis tools)
- [[11 Security/tools/tools-index|Tools Index]]
- [[01 Maps/Security Map|Security Map]]

---

*Source: `modules/services/clamav.nix` (17 lines)*