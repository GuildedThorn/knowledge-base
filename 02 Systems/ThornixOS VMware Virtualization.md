---
summary: "VMware Workstation on nixos host: VMware Workstation Pro with macOS guests enabled, vmmon/vmnet kernel modules. VMware guest module for nested NixOS VMs."
status: active
tags: [reference, systems, thornixos, vmware, virtualization, workstation, kernel-modules]
private: false
---

# VMware Virtualization

## Overview

VMware Workstation host module (for nixos) and VMware guest module (for nested NixOS VMs).

## Modules

| Module | File | Purpose |
|--------|------|---------|
| Host | `modules/services/vmware.nix` | VMware Workstation Pro on nixos |
| Guest | `modules/services/vmware-guest.nix` | VMware Tools in NixOS guests |

---

## VMware Workstation Host (`vmware.nix`)

**Host**: nixos (primary workstation)

```nix
virtualisation.vmware.host.enable = true;
virtualisation.vmware.host.package = pkgs.vmware-workstation.override { enableMacOSGuests = true; };
boot.kernelModules = [ "vmmon" "vmnet" ];
```

### Key Settings

| Setting | Value |
|---------|-------|
| **Package** | `vmware-workstation` with `enableMacOSGuests = true` |
| **Kernel Modules** | `vmmon`, `vmnet` (loaded at boot) |
| **macOS Guests** | Enabled via `override { enableMacOSGuests = true; }` |

### Kernel Modules

- `vmmon` — Virtual Machine Monitor (core virtualization)
- `vmnet` — Virtual Network (bridged/NAT/host-only networking)

Loaded at boot via `boot.kernelModules`.

### macOS Guests

```nix
virtualisation.vmware.host.package = pkgs.vmware-workstation.override { enableMacOSGuests = true; };
```

Unlocks macOS guest support via unlocker patch (requires VMware Workstation Pro license).

### Commented: Guest/Docker Config

```nix
# virtualisation.vmware.guest.enable = true;
# virtualisation.docker = {
#   enable = true;
#   enableOnBoot = true;
#   autoPrune.enable = true;
#   extraOptions = ''--iptables=false --ip6tables=false'';
# };
```

Guest tools and Docker config commented out — host runs Workstation, not as guest.

---

## VMware Guest (`vmware-guest.nix`)

For NixOS VMs running inside VMware (Workstation/Fusion/ESXi).

```nix
virtualisation.vmware.guest.enable = true;
```

Enables:
- `open-vm-tools` (open-vm-tools package)
- VMware kernel modules (`vmw_vmci`, `vmw_balloon`, etc.)
- VMware guest services (time sync, clipboard, drag-and-drop, shared folders)

---

## Kernel Modules (Host vs Guest)

| Module | Host | Guest | Purpose |
|--------|------|-------|---------|
| `vmmon` | ✅ | ❌ | VMM (host only) |
| `vmnet` | ✅ | ❌ | Virtual networking (host only) |
| `vmw_vmci` | ❌ | ✅ | VM Communication Interface |
| `vmw_balloon` | ❌ | ✅ | Memory balloon driver |
| `vmhgfs` | ❌ | ✅ | Shared folders (HGFS) |
| `vsock` | ❌ | ✅ | VM sockets |

---

## Licensing

VMware Workstation Pro requires a license key. The `enableMacOSGuests` override applies the unlocker patch but does not provide a license.

## Related

- [[03 Devices/Main PC.md|Main PC]] (nixos host, VMware Workstation)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (vmware-guest/qemu-guest hardware modules)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (Proxmox for VMs)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/vmware.nix` (25 lines), `modules/services/vmware-guest.nix` (11 lines)*