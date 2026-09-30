---
summary: "SSH hardening across fleet: key-only auth, no password/kbd-interactive, no firewall opening (handled per-host), root key-only on firewall."
status: active
tags: [reference, systems, thornixos, ssh, hardening, security, openssh]
private: false
---

# SSH Hardening

## Overview

SSH hardening baseline across fleet — key-only authentication, no password/KbdInteractive, firewall handled per-host, root key-only on edge firewall.

## Module: `modules/services/ssh.nix`

```nix
services.openssh = {
  enable = true;
  openFirewall = false;
  settings = {
    KbdInteractiveAuthentication = false;
    PasswordAuthentication = false;
  };
};
```

## Hardening Settings

| Setting | Value | Purpose |
|---------|-------|---------|
| `PasswordAuthentication` | `false` | No password auth |
| `KbdInteractiveAuthentication` | `false` | No challenge-response |
| `openFirewall` | `false` | Firewall rules per-host |

## Per-Host Hardening (Examples)

### Firewall Host (`modules/computers/firewall.nix`)

```nix
services.openssh = {
  openFirewall = false;
  settings = {
    AllowUsers = [ "root" ];
    KbdInteractiveAuthentication = false;
    PasswordAuthentication = false;
    PermitRootLogin = "prohibit-password";
    X11Forwarding = false;
  };
};
users.users.root = {
  initialHashedPassword = "!";
  openssh.authorizedKeys.keys = adminSshKeys;  # imported from admin-ssh-keys.nix
};
services.sshguard.enable = true;
```

**Key Points**:
- Root login: `prohibit-password` (key-only)
- Only `root` user allowed
- `sshguard` for brute-force protection
- Root authorized keys from `adminSshKeys` import

### Scout (Laptop) & Nixos (Workstation)

```nix
# In home.nix / user config
services.openssh = {
  enable = true;
  openFirewall = false;
  settings = {
    KbdInteractiveAuthentication = false;
    PasswordAuthentication = false;
  };
};

# User SSH agent (from home-manager base.nix)
programs.ssh.startAgent = true;
```

## SSH Agent (User)

```nix
programs.ssh = {
  enable = true;
  startAgent = true;
  # ... agent config
};
```

Starts `ssh-agent` per user session, adds keys automatically.

## Firewall Host SSH Access

```nix
networking.firewall.extraCommands = ''
  iptables -w -A nixos-fw -p tcp -m multiport --dports 22,8006 -s 192.168.1.6/32 -j nixos-fw-accept
  iptables -w -A nixos-fw -p tcp -m multiport --dports 22,8006 -s 192.168.1.74/32 -j nixos-fw-accept
  iptables -w -A nixos-fw -p tcp -m multiport --dports 22,8006 -s 10.10.10.4/32 -j nixos-fw-accept
  iptables -w -A nixos-fw -p tcp --dport 8006 -s 172.16.25.51/32 -j nixos-fw-accept
  iptables -w -A nixos-fw -p tcp -m multiport --dports 22,8006 -s 172.16.25.103/32 -j nixos-fw-accept
  iptables -w -A nixos-fw -p udp --dport 5405:5412 -s 172.16.25.103/32 -j nixos-fw-accept
'';
```

**Allowed Sources for SSH (port 22) + Proxmox (8006)**:
- `192.168.1.6` (nixos workstation)
- `192.168.1.74` (Mac Pro)
- `10.10.10.4` (WireGuard)
- `172.16.25.51` (SOC)
- `172.16.25.103` (viewfinder)

## SSH Agent (System)

`services-ssh` module provides system-level SSH agent for host keys:
- `programs.ssh.startAgent = true` (system agent)
- Host keys signed by step-ca (Anvil PKI)

## Key Management

| Key Type | Location | Rotation |
|----------|----------|----------|
| **Host SSH keys** | `/etc/ssh/ssh_host_*_key` | Auto (step-ca) |
| **User SSH keys** | `~/.ssh/id_ed25519` | Manual |
| **Host SSH certs** | `/etc/ssh/ssh_host_ed25519_key-cert.pub` | Short-lived (step-ca) |
| **User SSH certs** | `~/.ssh/id_ed25519-cert.pub` | Short-lived (step-ca) |

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (ssh module)
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (SSH host keys as age recipients)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (Anvil PKI)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (user SSH agent)
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]

---

*Source: `modules/services/ssh.nix` (17 lines), `modules/computers/firewall.nix`, `modules/users/thorn.nix`*