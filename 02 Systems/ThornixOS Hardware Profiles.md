---
summary: "ThornixOS hardware profiles: 8 modules for hardware configuration."
status: active
tags: [reference, systems, thornixos, hardware, profiles]
private: false
---

# ThornixOS Hardware Profiles

## bios-placeholder

**Module**: `hardware-bios-placeholder`  
**Source**: `modules/hardware/bios-placeholder.nix`  
```nix
{
  nixos.modules.hardware-bios-placeholder =
    { lib, ... }:
    {
      fileSystems."/" = {
        device = "/dev/disk/by-label/nixos-root";
        fsType = "ext4";
      };
      boot.loader.grub.devices = [ "/dev/sda" ];
      nixpkgs.hostPlatform = lib.mkDefault "x86_64-linux";
    };
}
```

---

## mitm

**Module**: `hardware-mitm`  
**Source**: `modules/hardware/mitm.nix`  
```nix
{
  nixos.modules.hardware-mitm =
    { config, lib, ... }:
    {
      boot.initrd.availableKernelModules = [
        "ahci"
        "nvme"
        "sd_mod"
        "sr_mod"
        "xhci_pci"
      ];
      boot.kernelModules = [ "kvm-intel" ];
      hardware.cpu.intel.updateMicrocode = lib.mkDefault config.hardware.enableRedistributableFirmware;
      nixpkgs.hostPlatform = lib.mkDefault "x86_64-linux";
    };
}
```

---

## nixos

**Module**: `hardware-nixos`  
**Source**: `modules/hardware/nixos.nix`  
```nix
{
  nixos.modules.hardware-nixos =
    {
      config,
      lib,
      modulesPath,
      ...
    }:
    {
      imports = [ (modulesPath + "/installer/scan/not-detected.nix") ];
      boot.initrd.availableKernelModules = [
        "nvme"
        "xhci_pci"
        "ahci"
        "xhci_pci_renesas"
        "usbhid"
        "sd_mod"
      ];
      boot.kernelModules = [ "kvm-amd" ];
      hardware.cpu.amd.updateMicrocode = lib.mkDefault config.hardware.enableRedistributableFirmware;
      nixpkgs.hostPlatform = lib.mkDefault "x86_64-linux";
    };
}
```

---

## proxmox-guest

**Module**: `hardware-proxmox-guest`  
**Source**: `modules/hardware/proxmox-guest.nix`  
```nix
{ config, ... }:
{
  nixos.modules.hardware-proxmox-guest =
    { ... }:
    {
      imports = [ config.nixos.modules.hardware-qemu-guest ];
      fileSystems."/" = {
        device = "/dev/sda1";
        autoResize = true;
        fsType = "ext4";
      };
      swapDevices = [ { device = "/dev/disk/by-label/swap"; } ];
    };
}
```

---

## qemu-guest

**Module**: `hardware-qemu-guest`  
**Source**: `modules/hardware/qemu-guest.nix`  
```nix
{
  nixos.modules.hardware-qemu-guest =
    { lib, modulesPath, ... }:
    {
      imports = [ (modulesPath + "/profiles/qemu-guest.nix") ];
      boot.initrd.availableKernelModules = [
        "ata_piix"
        "uhci_hcd"
        "virtio_pci"
        "virtio_scsi"
        "sd_mod"
        "sr_mod"
      ];
      nixpkgs.hostPlatform = lib.mkDefault "x86_64-linux";
    };
}
```

---

## sc0710-firmware

**Module**: `hardware-sc0710-firmware`  
**Source**: `modules/hardware/sc0710-firmware.nix`  
```nix
{
  nixos.modules.hardware-sc0710-firmware =
    {
      config,
      lib,
      pkgs,
      ...
    }:
    let
      firmware = pkgs.runCommand "sc0710-firmware" { } ''
        mkdir -p $out/lib/firmware/sc0710
        cp ${../..}/vendor/sc0710/SC0710.FWI.HEX $out/lib/firmware/sc0710/
      '';
    in
    {
      config = lib.mkIf (lib.attrByPath [ "sc0710" "enable" ] false config.hardware) {
        hardware.firmware = [ firmware ];
      };
    };
}
```

---

## scout

**Module**: `hardware-scout`  
**Source**: `modules/hardware/scout.nix`  
```nix
{
  nixos.modules.hardware-scout =
    {
      config,
      lib,
      modulesPath,
      ...
    }:
    {
      imports = [ (modulesPath + "/installer/scan/not-detected.nix") ];
      boot.initrd.availableKernelModules = [
        "xhci_pci"
        "nvme"
        "usb_storage"
        "sd_mod"
        "rtsx_pci_sdmmc"
      ];
      boot.kernelModules = [ "kvm-intel" ];
      fileSystems."/" = {
        device = "/dev/mapper/luks-94a756e8-bc39-41e6-b551-94e13bbb4b41";
        fsType = "ext4";
      };
      boot.initrd.luks.devices."luks-94a756e8-bc39-41e6-b551-94e13bbb4b41".device =
        "/dev/disk/by-uuid/94a756e8-bc39-41e6-b551-94e13bbb4b41";
      fileSystems."/boot" = {
        device = "/dev/disk/by-uuid/3515-60CB";
        fsType = "vfat";
        options = [
          "fmask=0077"
          "dmask=0077"
```

---

## viewfinder

**Module**: `hardware-viewfinder`  
**Source**: `modules/hardware/viewfinder.nix`  
```nix
{
  nixos.modules.hardware-viewfinder =
    {
      config,
      lib,
      modulesPath,
      ...
    }:
    {
      imports = [ (modulesPath + "/installer/scan/not-detected.nix") ];
      boot.initrd.availableKernelModules = [
        "nvme"
        "xhci_pci"
        "ahci"
        "usb_storage"
        "usbhid"
        "sd_mod"
      ];
      boot.kernelModules = [ "kvm-amd" ];
      swapDevices = [ { device = "/dev/disk/by-label/swap"; } ];
      hardware.cpu.amd.updateMicrocode = lib.mkDefault config.hardware.enableRedistributableFirmware;
      nixpkgs.hostPlatform = lib.mkDefault "x86_64-linux";
    };
}
```

---

