---
summary: "ThornixOS security service modules: 19 modules covering SIEM, endpoint response, vulnerability scanning, deception, PKI, secrets, network monitoring, host hardening, and engagement tooling."
status: active
tags: [reference, systems, thornixos, security, services, modules]
private: false
---

# ThornixOS Security Services

All modules in `modules/services/` with security focus. Each is a NixOS module opt-in via `thorn.securityTools`, `thorn.telemetry`, or service-specific options.

## Service Modules

| Module | Purpose | Key Options | Hosts |
|--------|---------|-------------|-------|
| `security-tools.nix` | MITRE ATT&CK-grouped engagement toolkit (14 tactic groups + 4 cross-cutting) + target list with `htb-targets` CLI | `thorn.securityTools.enable`, `groups.*`, `targets.*`, `containers`, `hostTuning` | nixos (workstation) |
| `observability.nix` | Fleet telemetry via Alloy → Loki (mTLS), Prometheus node-exporter scrape restricted to SOC | `thorn.telemetry.enable`, `services.alloy.enable` | all fleet hosts |
| `observability-roaming.nix` | Scout (laptop) push-mode telemetry to SOC | `thorn.telemetry.enable` + push config | scout |
| `velociraptor.nix` / `velociraptor-client.nix` | Velociraptor server (hound) + client enrollment on all hosts | `services.velociraptor.enable`, `services.velociraptor-client.enable` | server + all |
| `suricata.nix` | Network IDS on websites (perimeter) and mitm (lab) | `services.suricata.enable`, interfaces, rules | websites, mitm |
| `zeek.nix` / `zeek-topology-exporter.py` | Network security monitoring, topology export for Atlas/NetBox | `services.zeek.enable`, topology exporter | firewall, mitm |
| `crowdsec.nix` | Collaborative IPS on workstations | `services.crowdsec.enable` | nixos, scout |
| `audit.nix` / `audit-stack.nix` | auditd + audit rules (STIG/CIS aligned), auditbeat shipper | `services.auditd.enable`, `services.auditbeat.enable` | all |
| `canary.nix` | Canary tokens / honeytokens for detection | `services.canary.enable` | lure, soc |
| `opencanary.nix` | OpenCanary honeypot on lure | `services.opencanary.enable`, services config | lure |
| `lure-compose.yaml` | Docker compose for lure deception stack | — | lure |
| `anvil-ca.nix` | step-ca PKI on anvil: ACME, mTLS, SSH certificates | `services.step-ca.enable`, provisioners | anvil |
| `thorncloud-acme.nix` | ACME via step-ca for *.guildedthorn.arpa | `thorn.acme.enable`, domain, reload services | loom, anvil, etc. |
| `sops-nix` (via sops.secrets) | Per-host encrypted secrets, age keys, sops templates | `sops.secrets.*`, `sops.templates.*` | all |
| `geoip.nix` | MaxMind GeoIP database for Suricata/Zeek/CrowdSec | `services.geoip.enable` | firewall, websites, mitm |
| `greenbone.nix` / `greenbone-compose.yaml` | OpenVAS/GVM vulnerability scanner on sieve | `services.greenbone.enable` | sieve |
| `hashtopolis-agent.nix` / `hashtopolis-server.nix` | Distributed hashcat on mitm (server) + agents | `services.hashtopolis-server.enable`, `services.hashtopolis-agent.enable` | mitm, nixos |
| `flare-agent.nix` / `flare-agent.sh` / `flare-lab.nix` / `flare-lab-check.sh` | FLARE VM / malware analysis lab automation | `services.flare-agent.enable` | mitm, casebook |
| `security-workflow.nix` | Automation workflows for security operations (n8n integration) | `thorn.securityWorkflow.enable` | loom |

## Module: security-tools.nix (Deep Dive)

**File**: `modules/services/security-tools.nix` (583 lines)

**Threat model**: Workstation = analysis platform, not target. Every group opt-in. Tools grouped by MITRE ATT&CK Enterprise tactics (14) + 4 cross-cutting groups.

### Groups (all default `false`)

| Tactic | Tools (sample) |
|--------|----------------|
| reconnaissance | nmap, masscan, rustscan, amass, subfinder, httpx, ffuf, feroxbuster, wafw00f, recon-ng |
| resourceDevelopment | interactsh, tlsx, asnmap, cdncheck, pacu, prowler |
| initialAccess | exploitdb, burpsuite, sqlmap, nuclei, wfuzz, wpscan, kerbrute, freerdp |
| execution | metasploit, powershell, pwncat, netexec, impacket, chisel, ligolo-ng |
| persistence | netexec, impacket, powershell, pacu, chisel |
| privilegeEscalation | netexec, impacket, pwntools, ropgadget, ropper, checksec, gdb, pspy |
| defenseEvasion | frida-tools, upx, detect-it-easy, libfaketime, mkcert |
| credentialAccess | hashcat, john, hydra, responder, certipy, bettercap, ettercap, keepassxc |
| discovery | netexec, bloodhound, ldapdomaindump, enum4linux, kerbrute, certipy, nmap, pacu |
| lateralMovement | chisel, ligolo-ng, sshuttle, impacket, freerdp, wireguard-tools |
| collection | sleuthkit, binwalk, foremost, wireshark, tshark, volatility3, yara |
| commandAndControl | chisel, ligolo-ng, gost, iodine, stunnel, ngrok, frp, tor |
| exfiltration | rclone, gost, iodine, frp, tor, openvpn |
| impact | metasploit, netexec, bettercap, mdk4, masscan |
| exploitation | metasploit, exploitdb |
| reversing | ghidra, radare2, cutter, rizin, detect-it-easy |
| pwn | gdb, pwntools, ropgadget, checksec, capstone, z3-solver, gef, pwninit |
| wireless | aircrack-ng, bettercap, kismet, hcxtools, mdk4 |
| forensics | sleuthkit, binwalk, foremost, volatility3, autopsy, ddrescue |
| utilities | jq, yq, gron, fzf, ripgrep, fd, bat, eza, htop, tmux, neovim, strace |

### Target Management

- **Source**: `hosts/nixos/htb-targets` (plain text: `IP name` per line, `#` comments)
- **Installed to**: `/etc/security-tools/targets`
- **CLI**: `htb-targets` (or custom `command` option)
  - `htb-targets` → list all
  - `htb-targets -a <name>` → address
  - `htb-targets -n <IP>` → name
- **etcHosts option**: merges into `networking.hosts` (stale risk — rebuild clears)

### Hardening Flags (hostTuning)

```
kernel.unprivileged_userns_clone = 1
fs.inotify.max_user_watches = 524288
fs.inotify.max_user_instances = 512
```

### Docker Containers

`containers = true` → `virtualisation.docker.enable` for tools only packaged as images.

## Module: observability.nix (Deep Dive)

**File**: `modules/services/observability.nix` (151 lines)

**Architecture**: 
- Alloy on every host → ships `systemd-journal` to Loki on soc
- mTLS: Loki bound to loopback, nginx terminates on :3100 with ThornCloud_CA
- Alloy config validated at build time via `alloyConfigCheck` system check
- Prometheus node-exporter (9100) + comin (4243) scraped by soc only (firewall rule)

**Credentials**:
- `certs/telemetry-writer.crt` (signed by ThornCloud_CA)
- `hosts/shared/telemetry-secrets.yaml` (sops) → `telemetry_writer_key`
- systemd `LoadCredential` injects into Alloy's credential directory

**Alloy Pipeline**:
```
loki.source.journal "journal" → relabel (unit, host) → loki.write.soc
```

**Hosts with `thorn.telemetry.enable = true`**: all production fleet (28 hosts)
**Scout**: uses `observability-roaming.nix` (push mode)

## Module: velociraptor.nix / velociraptor-client.nix

**Server** (`hound`): Velociraptor frontend + datastore, HTTPS, artifact collection
**Client**: Enrolled on all fleet hosts via `services.velociraptor-client.enable`
- Client config pulled from server at enrollment
- Hunts, artifact collection, scheduled queries orchestrated from hound

## Module: suricata.nix

**Interfaces**: `enp42s0` (websites perimeter), `enp9s0` (mitm lab)
**Rules**: ET Pro + custom, updated via cron
**Eve JSON** → Loki via Alloy

## Module: zeek.nix

**Deployment**: firewall (perimeter), mitm (lab)
**Topology exporter** (`zeek-topology-exporter.py`): extracts network topology → NetBox via API
**Logs**: conn, dns, http, ssl, ssh, x509 → Loki

## Module: audit.nix / audit-stack.nix

**auditd**: STIG/CIS rule set, immutable (`audit=1` kernel param via lanzaboote)
**auditbeat**: ships audit logs to Loki (alternative path)
**Rules**: execve, path, socketcall, syscall, file access, privilege escalation

## Module: anvil-ca.nix

**step-ca** on anvil:
- ACME provisioner for *.guildedthorn.arpa
- SSH certificate provisioner (host + user certs)
- mTLS provisioner (Alloy, Velociraptor, n8n)
- Root CA: ThornCloud_CA (offline root → online intermediate on anvil)

## Module: greenbone.nix

**OpenVAS / GVM** on sieve:
- Daily feed sync
- Scheduled scans per asset group
- Results → Loki, reports via email (Herald/ntfy)
- Docker compose: `greenbone-compose.yaml` (gsad, gvmd, ospd-openvas, redis, postgres)

## Related

- [[02 Systems/ThornixOS Fleet Architecture|ThornixOS Fleet Architecture]]
- [[01 Maps/Security Map|Security Map]]
- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]]
- [[11 Security/tools/tools-index|Tools Index]]
- [[02 Systems/NixOS - Secrets Strategy|Secrets Strategy]]
- [[02 Systems/NixOS - Host firewall|Host Firewall]]