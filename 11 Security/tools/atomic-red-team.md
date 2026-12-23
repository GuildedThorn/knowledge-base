---
summary: Notes for using Atomic Red Team to validate ATT&CK-mapped detections.
status: active
tags: [security, tools, purple-team]
---

# Atomic Red Team

Small, portable **detection tests** mapped 1:1 to [MITRE ATT&CK](https://attack.mitre.org/) techniques — Red Canary's [atomic-red-team](https://github.com/redcanaryco/atomic-red-team). Each "atomic" is a single technique executed in isolation so you can answer one question: *when T1059.001 runs on this host, does my pipeline see it?* This is the purple-team bridge between the offensive side ([[11 Security/tools/tools-index|Tools Index]]) and the blue side ([[09 Observability/SIEM and SOC - Architecture|SIEM/SOC Architecture]]) — it exists to **validate detections**, not to gain access.

> ⚠️ Runs real (benign) attacker behaviour: touches the registry, spawns LOLBins, drops files, opens sockets. **Lab / owned hosts only**, and expect ClamAV/CrowdSec/Suricata to react — that reaction *is* the test. Never run on production or another party's estate. See [[08 Improvements/SIEM-SOC Rollout|SIEM-SOC Rollout → Purple-team loop]].

## Anatomy

- **Atomics** live in `atomics/T####/T####.yaml`, one folder per ATT&CK technique, with a matching markdown doc. Each defines `input_arguments`, `executor` (`command_prompt`, `powershell`, `sh`, `bash`, `manual`), and — critically — a `cleanup_command` to undo the change.
- **Coverage** is broadest on Windows, solid on Linux/macOS. Check the technique's `supported_platforms` before assuming.
- **Invoke-AtomicRedTeam** is the PowerShell runner (cross-platform via `pwsh`) that reads those YAMLs — install/run/cleanup with dependency handling.

## Run it (Invoke-AtomicRedTeam)

```powershell
# install runner + atomics (pwsh works on Linux too)
IEX (IWR 'https://raw.githubusercontent.com/redcanaryco/invoke-atomicredteam/master/install-atomicredteam.ps1' -UseBasicParsing)
Install-AtomicRedTeam -getAtomics

Invoke-AtomicTest T1059.001 -ShowDetailsBrief   # what would run
Invoke-AtomicTest T1059.001 -GetPrereqs          # fetch deps
Invoke-AtomicTest T1059.001                       # execute
Invoke-AtomicTest T1059.001 -Cleanup              # ALWAYS undo after
```

Scope with `-TestNumbers 1,3` or `-TestGuids <guid>`. `Invoke-AtomicTest All` exists but is a firehose — pick techniques deliberately.

## The loop against *this* SOC

The point isn't the attack, it's confirming the [[08 Improvements/SIEM-SOC Rollout|SIEM/SOC]] chain lights up. Run a technique, then verify each layer:

1. **auditd → Loki** — execve/file-watch record arrives (needs `execScope="all"` on headless hosts; this is the same chain the [[09 Observability/SIEM and SOC - Architecture|detection canary]] guards).
2. **Suricata** — network techniques (C2, transfer) surface as EVE alerts on `websites`.
3. **CrowdSec** — brute-force / recon atomics trip a scenario (detect-only today).
4. **Grafana `siem` alerts** — did the rule fire and reach Discord? A technique that runs silently is a **detection gap → write the LogQL/rule**.

Map candidate atomics to the rules you already have: T1110 (SSH brute force), T1059 (shell execution → execve audit), T1105 (ingress transfer → Suricata), T1543/T1547 (persistence → identity/unit watches). Track gaps back in [[08 Improvements/SIEM-SOC Rollout|SIEM-SOC Rollout]].

## Integration notes

- **Blocked on isolation** — a proper end-to-end purple-team run wants the disposable segment that's gated on [[05 Network/VLANs|VLANs]]. Until then, run single atomics on an owned lab host and watch the pipeline, not `Invoke-AtomicTest All` across the fleet.
- **Not a C2 / not stealthy** — ART makes noise on purpose. For adversary emulation with evasion, that's a different tool class; ART's job is coverage measurement.
- Pairs with [Caldera](https://github.com/mitre/caldera) if you later want automated, chained emulation instead of hand-run atomics.

## Related

- [[11 Security/tools/tools-index]]
- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]]
- [[08 Improvements/SIEM-SOC Rollout|SIEM-SOC Rollout]] · [[09 Observability/SIEM and SOC - Architecture|SIEM/SOC Architecture]]
- [[11 Security/malware-analysis/malware-analysis-workflow|Malware Analysis Workflow]]
- [[01 Maps/Security Map]]
