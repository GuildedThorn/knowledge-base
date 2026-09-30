---
summary: "KSM (Kernel Same-page Merging) on mac (Proxmox host): adaptive scan-time advisor, CPU quota, smart scan, per-VM memory deduplication."
status: active
tags: [reference, systems, thornixos, ksm, kernel, memory, deduplication, proxmox, virtualization]
private: false
---

# KSM (Kernel Same-page Merging)

## Overview

KSM on mac (Proxmox VE host) -- adaptive scan-time advisor for memory deduplication across Proxmox VMs, CPU-bounded, smart scan mode, monitoring via node_exporter.

## Module: modules/services/ksm.nix

Host: mac (Proxmox hypervisor, 172.16.25.3)

## Configuration

options.thorn.ksm = {
  enable = lib.mkEnableOption "adaptive Kernel Same-page Merging for a trusted VM host";

  advisor = {
    maxCpuPercent = lib.mkOption {
      type = lib.types.ints.between 1 100;
      default = 10;
      description = "Maximum CPU percentage the KSM scan-time advisor may consume.";
    };

    targetScanTimeSeconds = lib.mkOption {
      type = lib.types.ints.positive;
      default = 600;
      description = "Target time in seconds for one complete scan of mergeable memory.";
    };

    minPagesToScan = lib.mkOption {
      type = lib.types.ints.positive;
      default = 500;
      description = "Minimum pages the KSM advisor may inspect in one scan batch.";
    };

    maxPagesToScan = lib.mkOption {
      type = lib.types.ints.positive;
      default = 30000;
      description = "Maximum pages the KSM advisor may inspect in one scan batch.";
    };
  };
};

## Adaptive Scan-Time Advisor

hardware.ksm.enable = true;

systemd.services.enable-ksm = {
  before = [ "pve-guests.service" ];
  script = ''
    set -o errexit -o nounset -o pipefail

    ksm=/sys/kernel/mm/ksm
    for knob in \
      run advisor_mode advisor_max_cpu advisor_target_scan_time \
      advisor_min_pages_to_scan advisor_max_pages_to_scan smart_scan
    do
      if [[ ! -w "$ksm/$knob" ]]; then
        echo "adaptive KSM requires writable $ksm/$knob" >&2
        exit 1
      fi
    done

    printf '0\n' > "$ksm/run"
    printf '%s\n' ${toString cfg.advisor.maxCpuPercent} > "$ksm/advisor_max_cpu"
    printf '%s\n' ${toString cfg.advisor.targetScanTimeSeconds} > "$ksm/advisor_target_scan_time"
    printf '%s\n' ${toString cfg.advisor.minPagesToScan} > "$ksm/advisor_min_pages_to_scan"
    printf '%s\n' ${toString cfg.advisor.maxPagesToScan} > "$ksm/advisor_max_pages_to_scan"
    printf '1\n' > "$ksm/smart_scan"
    printf '1\n' > "$ksm/advisor_mode"
    printf '1\n' > "$ksm/run"
  '';

  preStop = ''
    if [[ -w /sys/kernel/mm/ksm/run ]]; then
      printf '2\n' > /sys/kernel/mm/ksm/run
    fi
  '';
};

## Advisor Parameters

| Parameter | Default | Range | Purpose |
|-----------|---------|-------|---------|
| maxCpuPercent | 10% | 1-100% | Max CPU for KSM scanning |
| targetScanTimeSeconds | 600s | >0 | Target full-scan duration |
| minPagesToScan | 500 | >0 | Min pages per scan batch |
| maxPagesToScan | 30000 | >0 | Max pages per scan batch |

## How It Works

1. Pause (run=0) while configuring
2. Set advisor params (CPU%, target time, page bounds)
3. Enable smart scan (smart_scan=1) -- only scans pages likely to merge
4. Advisor mode (advisor_mode=scan-time) -- dynamically adjusts scan rate to hit target time
5. Resume (run=1)

## QEMU Guest Integration

QEMU marks ordinary guest RAM as mergeable by default (-machine mem-merge=on). KSM scans all VM memory, deduplicates identical pages. Single host service covers all VMs on mac.

## Systemd Hardening

CapabilityBoundingSet = ""
LockPersonality = true
NoNewPrivileges = true
PrivateDevices = true
PrivateNetwork = true
PrivateTmp = true
ProtectClock = true
ProtectControlGroups = true
ProtectHome = true
ProtectHostname = true
ProtectKernelLogs = true
ProtectKernelModules = true
ProtectKernelTunables = true
ProtectSystem = "strict"
RestrictAddressFamilies = [ "AF_UNIX" ]
RestrictRealtime = true
RestrictSUIDSGID = true
SystemCallArchitectures = "native"

## PreStop Cleanup

preStop = ''
  if [[ -w /sys/kernel/mm/ksm/run ]]; then
    printf '2\n' > /sys/kernel/mm/ksm/run
  fi
'';

On disable: run=2 -- unmerge all pages, disable KSM. Prevents side-channel leakage from stale merged pages.

## Monitoring (node_exporter)

services.prometheus.exporters.node.enabledCollectors = [ "ksmd" ];

Exports metrics:
- ksm_pages_shared -- pages currently shared
- ksm_pages_sharing -- sites sharing pages
- ksm_pages_unshared -- pages not shared
- ksm_pages_volatile -- pages changing too fast
- ksm_full_scans -- completed full scans
- ksm_cpu_percent -- actual CPU usage

## PreStop Behavior

On module disable: run=2 -- unmerges all pages, disables KSM completely. Prevents side-channel leakage from stale merged pages.

## Related

- 03 Devices/Mac Pro 5,1.md (mac host, Proxmox VE)
- 02 Systems/ThornixOS Platform Services.md (Proxmox provisioner)
- 02 Systems/ThornixOS Hardware Profiles.md (mac hardware module)
- 02 Systems/ThornixOS Platform Services.md (Proxmox)
- 01 Maps/Devices Map.md (Devices Map)

Source: modules/services/ksm.nix (120 lines)