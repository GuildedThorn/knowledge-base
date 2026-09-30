---
summary: "ThornixOS graphics profiles: 3 modules for graphics configuration."
status: active
tags: [reference, systems, thornixos, graphics, profiles]
private: false
---

# ThornixOS Graphics Profiles

## amd

**Module**: `graphics-amd`  
**Source**: `modules/graphics/amd.nix`  
```nix
{
  nixos.modules.graphics-amd =
    { pkgs, ... }:
    {
      environment.systemPackages = with pkgs; [
        radeontop
        vulkan-tools
        rocmPackages.rocblas
        rocmPackages.hipblas
      ];
      hardware.graphics = {
        enable = true;
        enable32Bit = true;
        extraPackages = with pkgs; [
          rocmPackages.clr.icd
        ];
      };
      hardware.amdgpu.overdrive = {
        enable = true;
      };
      services.xserver.videoDrivers = [ "amdgpu" ];
      hardware.amdgpu.opencl.enable = true;
      environment.etc."OpenCL/vendors/amdocl64.icd".source =
        "${pkgs.rocmPackages.clr.icd}/etc/OpenCL/vendors/amdocl64.icd";
      hardware.amdgpu.initrd.enable = true;
      services.lact.enable = true;
    };
}
```

---

## intel

**Module**: `graphics-intel`  
**Source**: `modules/graphics/intel.nix`  
```nix
{
  nixos.modules.graphics-intel =
    { pkgs, ... }:
    {
      hardware.graphics = {
        enable = true;
        enable32Bit = true;
        extraPackages = with pkgs; [
          intel-vaapi-driver
          intel-media-driver
          vpl-gpu-rt # for newer GPUs on NixOS >24.05 or unstable
        ];
      };
    };
}
```

---

## nvidia

**Module**: `graphics-nvidia`  
**Source**: `modules/graphics/nvidia.nix`  
```nix
{
  nixos.modules.graphics-nvidia =
    { config, lib, ... }:
    {
      hardware.graphics = {
        enable = true;
        enable32Bit = true;
      };
      hardware.nvidia.package = config.boot.kernelPackages.nvidiaPackages.stable;
      hardware.nvidia.modesetting.enable = true;
      hardware.nvidia.powerManagement.enable = false;
      hardware.nvidia.powerManagement.finegrained = false;
      hardware.nvidia.open = false;
      hardware.nvidia.nvidiaSettings = true;
      environment.etc."OpenCL/vendors/nvidia.icd".source =
        "${config.hardware.nvidia.package}/etc/OpenCL/vendors/nvidia.icd";
      services.xserver.videoDrivers = lib.mkForce [ "nvidia" ];
      boot.blacklistedKernelModules = [ "nouveau" ];
    };
}
```

---

