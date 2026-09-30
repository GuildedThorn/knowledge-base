Use this note as the index for security work — both offensive methodology (reusable pentest methodology, per-tool and per-payload references, live HTB/CTF campaign logs, malware analysis) and defensive/blue-team detection engineering. Offensive scope is **authorized** engagements only — targets you own or are explicitly permitted to test.

## Reference layer

- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]] — recon → foothold → privesc → AD → pivoting methodology
- [[11 Security/playbook/playbook-standard|Playbook & Engagement Note Standard]] — house rules for writing playbook and per-box engagement notes
- [[11 Security/tools/tools-index]] — per-tool flags and invocations (nmap, ffuf, Burp, Metasploit, hashcat, impacket, BloodHound…)
- [[11 Security/payloads/payloads-index|Payload Cheat Sheets — Index]] — copy-paste libraries: SQLi, XSS, LFI, command injection, upload bypass, GTFOBins/LOLBAS
- [[11 Security/Mindmap Library|Mindmap Library]] — catalog of the Ignitetechnologies/Mindmap collection (100+ pentest/blue-team/compliance visual mind maps), grouped by domain and cross-linked to vault notes

## Research library

- [[11 Security/Research Library|Research Library]] — ingested technical writeups, threat reports, and papers digested into source-cited per-topic notes across ten collections (threat intel, techniques, exploit dev, reversing, web, C2/post-ex, DFIR/detection, crypto/ransomware, cloud/container, mobile/hardware)
- [[12 Datasets/zero-trust-architecture-nist|Zero Trust Architecture - NIST]] — resource-centered access control architecture based on identity, device posture, policy, telemetry, and continuous authorization.

## Campaigns

- [[11 Security/htb/htb-bedsides/htb-bedsides-index|HTB: Bedsides — Campaign Index]] — recon → CVE-2025-64512 (pdfminer.six pickle RCE) foothold → root
- [[11 Security/htb/htb-cobblestone/htb-cobblestone-index|HTB: Cobblestone — Campaign Index]]
- [[11 Security/htb/htb-cap/htb-cap-index|HTB: Cap — Campaign Index]] — Linux capabilities attack surface, in progress
- [[11 Security/htb/htb-management/htb-management-index|HTB: Management — Campaign Index]] — SSO/AD surface (subdomain `sso`), in progress
- [[11 Security/juiceshop/juiceshop-index|Juice Shop — Campaign Index]] — authorized OWASP Juice Shop assessment: SQLi auth-bypass → admin, null-byte ACL bypass, BOLA user dump, SCA

## Defense / analysis

- [[11 Security/Blue Team - Detection Engineering|Blue Team - Detection Engineering]] — Sigma rules, threat hunting, MITRE D3FEND, log source prioritization, alert tuning, purple teaming
- [[11 Security/malware-analysis/malware-analysis-workflow|Malware Analysis Workflow]] — safe lab, static triage, dynamic/behavioral analysis
- [[11 Security/tools/atomic-red-team]] — purple-team: run ATT&CK atomics, confirm the [[08 Improvements/SIEM-SOC Rollout|SIEM/SOC]] detections fire
- [[SOC.md|SOC Gaps & Roadmap]] — living list of visibility, detection, and evidence gaps with cross-links to improvements

## Datasets

- [[12 Datasets/AI Agent Cybersecurity 2026/Dataset Index|AI Agent Cybersecurity Dataset 2026]] — AI-agent / LLM / MCP / autonomous-system attack, defense, and threat-intel corpus (data dictionaries + provenance)

## ThornixOS Security Infrastructure

- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]] — 19 security modules: security-tools, observability, velociraptor, suricata, zeek, crowdsec, audit, canary, opencanary, anvil-ca, thorncloud-acme, geoip, greenbone, hashtopolis, flare-agent, security-workflow
- [[02 Systems/ThornixOS Secrets Strategy|ThornixOS Secrets Strategy]] — sops-nix, age, PKI/step-ca, ACME, rotation

## Related

- [[01 Maps/Observability Map|Observability Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Reference Map]]

## ThornixOS Security Services

- [[02 Systems/ThornixOS Security Services|ThornixOS Security Services]] -- 19 security modules overview
- [[02 Systems/ThornixOS Suricata IDS|Suricata IDS]] -- af-packet IDS, EVE JSON, GeoIP
- [[02 Systems/ThornixOS Zeek Service|Zeek Network Sensor]] -- passive sensor, Community ID, topology
- [[02 Systems/ThornixOS Velociraptor Service|Velociraptor Server]] -- EDR/DFIR, 10yr CA, client enrollment
- [[02 Systems/ThornixOS Greenbone Service|Greenbone (OpenVAS)]] -- vulnerability scanner, Docker Compose
- [[02 Systems/ThornixOS Lure OpenCanary|Lure (OpenCanary)]] -- deception sensor, honeypot
- [[02 Systems/ThornixOS TheHive Service|TheHive (Casebook)]] -- incident response, Cassandra/ES
- [[02 Systems/ThornixOS ThornBot Service|ThornBot]] -- Discord bot, RabbitMQ
- [[02 Systems/ThornixOS ThornCloud ACME|ThornCloud ACME]] -- internal ACME, step-ca
- [[02 Systems/ThornixOS Casebook TheHive|Casebook (TheHive)]] -- IR platform
- [[02 Systems/ThornixOS Greenbone Service|Greenbone]] -- OpenVAS/GVM
- [[02 Systems/ThornixOS Lure OpenCanary|Lure]] -- honeypot
- [[02 Systems/ThornixOS TheHive Service|TheHive]] -- incident response
- [[02 Systems/ThornixOS ThornBot Service|ThornBot]] -- Discord bot
- [[02 Systems/ThornixOS ThornCloud ACME|ThornCloud ACME]] -- internal ACME
- [[02 Systems/ThornixOS Casebook TheHive|Casebook]] -- IR platform
- [[02 Systems/ThornixOS Greenbone Service|Greenbone]] -- vulnerability scanner
- [[02 Systems/ThornixOS Lure OpenCanary|Lure]] -- honeypot
- [[02 Systems/ThornixOS TheHive Service|TheHive]] -- IR platform
- [[02 Systems/ThornixOS ThornBot Service|ThornBot]] -- Discord bot
- [[02 Systems/ThornixOS ThornCloud ACME|ThornCloud ACME]] -- internal CA

## Network Security

- [[02 Systems/ThornixOS NixOS Edge Firewall|NixOS Edge Firewall]] -- nftables, Suricata, WireGuard
- [[05 Network/NixOS Edge Firewall|NixOS Edge Firewall Policy]] -- nftables, Suricata, VPN
- [[05 Network/SSH Access|SSH Access]] -- jump host, FIDO2, hardening
- [[05 Network/WireGuard - Road Warrior|WireGuard Road Warrior]] -- road warrior VPN
- [[05 Network/Firewall - mitm|MITM Firewall]] -- TLS inspection
- [[02 Systems/ThornixOS SSH Service|SSH Hardening]] -- key-only, per-host firewall
- [[02 Systems/ThornixOS SSH Service|SSH]] -- key-only auth
- [[02 Systems/ThornixOS SSH Service|SSH]] -- hardening

## Endpoint Security

- [[02 Systems/ThornixOS Velociraptor Service|Velociraptor]] -- EDR/DFIR
- [[02 Systems/ThornixOS ClamAV Service|ClamAV]] -- antivirus daemon
- [[02 Systems/ThornixOS CrowdSec|CrowdSec]] -- collaborative IPS
- [[02 Systems/ThornixOS Audit|Auditd]] -- auditd + auditbeat
- [[02 Systems/ThornixOS Canary|Canary]] -- canary tokens
- [[02 Systems/ThornixOS OpenCanary|OpenCanary]] -- honeypot
- [[02 Systems/ThornixOS Fingerprint Service|Fingerprint]] -- biometric auth
- [[02 Systems/ThornixOS Velociraptor Service|Velociraptor]] -- EDR
- [[02 Systems/ThornixOS ClamAV Service|ClamAV]] -- antivirus
- [[02 Systems/ThornixOS CrowdSec|CrowdSec]] -- IPS
- [[02 Systems/ThornixOS Audit|Audit]] -- auditd
- [[02 Systems/ThornixOS Canary|Canary]] -- tokens
- [[02 Systems/ThornixOS Fingerprint Service|Fingerprint]] -- biometrics

## Identity & Access

- [[02 Systems/ThornixOS Authentik Service|Authentik]] -- SSO, OIDC, LDAP proxy
- [[02 Systems/ThornixOS Vaultwarden Service|Vaultwarden]] -- password manager
- [[02 Systems/ThornixOS Keybase Service|Keybase]] -- encrypted chat/fs/git
- [[02 Systems/ThornixOS Authentik Service|Authentik]] -- identity
- [[02 Systems/ThornixOS Vaultwarden Service|Vaultwarden]] -- passwords
- [[02 Systems/ThornixOS Keybase Service|Keybase]] -- encrypted

## Threat Intelligence

- [[02 Systems/ThornixOS OpenCTI Service|OpenCTI]] -- threat intel platform
- [[11 Security/Threat Intel/threat-intel-index|Threat Intel Index]] -- ingested writeups
- [[Intelligence/Dossiers/|Intelligence Dossiers]] -- threat actor dossiers
- [[Intelligence/Briefings/|Daily Briefings]] -- CVE/KEV updates
- [[02 Systems/ThornixOS OpenCTI Service|OpenCTI]] -- threat intel
- [[Intelligence/Dossiers/|Dossiers]] -- threat actors
- [[Intelligence/Briefings/|Briefings]] -- daily

## Related

- [[01 Maps/Observability Map|Observability Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Reference Map|Reference Map]]
