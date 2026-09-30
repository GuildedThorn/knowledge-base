---
summary: "ThornixOS processor profiles: 2 modules for processor configuration."
status: active
tags: [reference, systems, thornixos, processor, profiles]
private: false
---

# ThornixOS Processor Profiles

## amd

**Module**: `processor-amd`  
**Source**: `modules/processor/amd.nix`  
```nix
{
  nixos.modules.processor-amd =
    { ... }:
    {
      hardware.cpu.amd.updateMicrocode = true;
      services.hardware.openrgb = {
        motherboard = "amd";
      };
    };
}
```

---

## intel

**Module**: `processor-intel`  
**Source**: `modules/processor/intel.nix`  
```nix
{
  nixos.modules.processor-intel =
    { ... }:
    {
      hardware.cpu.intel.updateMicrocode = true;
    };
}
```

---

