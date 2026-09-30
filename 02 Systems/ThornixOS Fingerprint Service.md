---
summary: "Fingerprint reader on scout (ThinkPad T15): fprintd with libfprint-2-tod1-vfs0090 driver, PAM integration for login/sudo."
status: active
tags: [reference, systems, thornixos, fingerprint, fprintd, libfprint, thinkpad, pam, biometrics]
private: false
---

# Fingerprint Reader (ThinkPad T15)

## Overview

Fingerprint authentication on `scout` (ThinkPad T15) — fprintd with libfprint-2-tod1-vfs0090 driver, PAM integration for login and sudo.

## Module: `modules/services/fingerprint.nix`

**Host**: scout (ThinkPad T15 laptop)

## Configuration

```nix
services.fprintd.enable = true;
services.fprintd.tod.enable = false;
services.fprintd.tod.driver = pkgs.libfprint-2-tod1-vfs0090;

security.pam.services.login.fprintAuth = true;
security.pam.services.sudo.fprintAuth = true;
```

## Components

| Component | Package/Option | Purpose |
|-----------|----------------|---------|
| fprintd | `services.fprintd.enable` | Fingerprint daemon (D-Bus service) |
| libfprint-2-tod1-vfs0090 | `services.fprintd.tod.driver` | Driver for Synaptics FS7604 (ThinkPad T15) |
| PAM login | `security.pam.services.login.fprintAuth` | Fingerprint at login screen |
| PAM sudo | `security.pam.services.sudo.fprintAuth` | Fingerprint for sudo |

## Hardware

| Laptop | Sensor | Driver |
|--------|--------|--------|
| ThinkPad T15 (Gen 1/2) | Synaptics FS7604 | `libfprint-2-tod1-vfs0090` |

The `tod` (Touchpad on Display) driver is specific to Synaptics sensors integrated in touchpad.

## Configuration Details

```nix
services.fprintd = {
  enable = true;
  tod.enable = false;  # Disable TOD (touchpad-on-display) feature
  tod.driver = pkgs.libfprint-2-tod1-vfs0090;  # Explicit driver
};
```

- `tod.enable = false` — Disables experimental touchpad-on-display feature
- Driver explicitly set to avoid auto-detection issues

## PAM Integration

```nix
security.pam.services.login.fprintAuth = true;
security.pam.services.sudo.fprintAuth = true;
```

Adds `pam_fprintd.so` to:
- `/etc/pam.d/login` — TTY/login prompt
- `/etc/pam.d/sudo` — sudo elevation

## Enrollment

```bash
# Enroll fingerprints (as user)
fprintd-enroll

# List enrolled fingers
fprintd-list $USER

# Verify enrollment
fprintd-verify $USER

# Delete enrollment
fprintd-delete $USER
```

## Usage

```bash
# Login: swipe finger at login prompt
# Sudo: swipe finger when prompted
sudo -v  # Will prompt for fingerprint

# Check enrolled prints
fprintd-list

# Daemon status
systemctl status fprintd
```

## Troubleshooting

| Issue | Fix |
|-------|-----|
| Sensor not detected | `lsusb | grep -i synaptics`, check `dmesg | grep -i fprint` |
| Enrollment fails | Clean sensor, try different finger, `fprintd-delete $USER && fprintd-enroll` |
| PAM not prompting | Check `/etc/pam.d/login` and `/etc/pam.d/sudo` for `pam_fprintd.so` |
| Daemon not running | `systemctl status fprintd`, check `systemctl --user status fprintd` |

## PAM Config (Generated)

```pam
# /etc/pam.d/login
auth sufficient pam_fprintd.so
auth include system-login

# /etc/pam.d/sudo
auth sufficient pam_fprintd.so
auth include system-auth
```

## Related

- [[03 Devices/ThinkPad T15.md|ThinkPad T15]] (scout laptop hardware)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (scout hardware module)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (user SSH agent, gpg-agent)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/fingerprint.nix` (17 lines)*