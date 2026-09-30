---
summary: "Catalog of the Ignitetechnologies/Mindmap collection — 100+ pentest/blue-team/compliance visual mind maps, grouped by domain and mapped to existing vault notes."
status: active
tags: [security, reference, mindmaps, index]
private: false
---

# Mindmap Library

## Purpose

Discovery index for the **Hacking Articles / Ignitetechnologies "Mindmap"** collection — 104 visual mind maps across 78 topics plus 9 standalone diagrams, covering offensive methodology, tooling, blue-team/DFIR, and compliance frameworks. This note catalogs what the collection holds and links each domain to the vault note that already covers it, so the maps are a discoverable reference rather than an opaque image dump.

> Scope: methodology reference for **authorized** engagements only (owned or explicitly permitted targets), consistent with the [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]].

## Source

- Repo: `https://github.com/Ignitetechnologies/Mindmap` (commit `8acfe75`, 2026-07-21)
- Publisher: Hacking Articles — `https://www.hackingarticles.in/`
- Format: each topic ships as a PDF plus Normal/HD/UHD PNG renders; a few folders link a companion article (Nmap → `Nmap-For-Pentester`, Mimikatz and Impacket → hackingarticles.in guides).
- **Not vendored:** the ~30 MB of binary PDF/PNG assets are intentionally left in the upstream repo, not copied into this text-first vault. To view a map, clone the repo or open it on GitHub; if a local copy is ever wanted, prefer the single PDF per topic under `91 Images/`, not the full multi-resolution set.

## Catalog

### Recon, OSINT & search
OSINT Framework · Shodan Filters · Censys · Google Hacking Dorks · Google Search Operators · Github Dorks · Red Team Dorks · Search Engine for Pentester · Subdomain Enumeration Tools · Enumeration · SMB Enumeration.
→ vault: [[11 Security/playbook/recon-enumeration|Recon & Enumeration]].

### Scanning, fuzzing & content discovery
nmap · Vulnerability Scanners · Web Directory Scanners · Feroxbuster · FFUF · gobuster · wfuzz · httpx · wpscan.
→ vault: [[11 Security/tools/nmap|nmap]] · [[11 Security/tools/ffuf-gobuster|ffuf / gobuster]].

### Web application testing
OWASP Web · OWASP Testing Checklist · OWASP Mobile Top 10 · Burp Suite · Burp Extensions · Sqlmap · XSS Testing Tools · SSRF Tools · HTTP Status Codes · Firefox Pentest Add-ons · Web App Pentest Lab (Docker).
→ vault: [[11 Security/playbook/web-app-testing|Web Application Testing]] · [[11 Security/tools/burp-suite|Burp Suite]] · [[11 Security/tools/sqlmap|sqlmap]] · [[11 Security/payloads/payloads-index|Payload Cheat Sheets]].

### Password attacks & cracking
Hashcat · John · John The Ripper Converter · hydra · medusa · Wordlists Generator.
→ vault: [[11 Security/playbook/password-attacks|Password Attacks & Hash Cracking]] · [[11 Security/tools/hashcat-john|hashcat / john]].

### Active Directory & Windows
AD Enumeration · AD Pentest · Active Directory Pentesting · Crackmapexec · NetExec (NXC) · Impacket · Mimikatz · PowerShell Empire · Windows Privileges · Windows Privs · Windows Meterpreter · Privs Tools.
→ vault: [[11 Security/playbook/active-directory|Active Directory]] · [[11 Security/playbook/windows-privesc|Windows Privilege Escalation]] · [[11 Security/tools/impacket-netexec|impacket / netexec]] · [[11 Security/tools/bloodhound|BloodHound]] · [[11 Security/techniques/techniques-index|Techniques Index]] (kerberoasting, LSASS dumping, pass-the-hash).

### Linux privilege escalation
Linux Privs · Capabilities Privilege Escalation (GTFOBins) · Privilege Escalation Cheatsheet.
→ vault: [[11 Security/playbook/linux-privesc|Linux Privilege Escalation]].

### Exploitation & C2 frameworks
Metasploit Framework · Windows Meterpreter · Meterpreter Android · PowerShell Empire.
→ vault: [[11 Security/tools/metasploit|Metasploit]] · [[11 Security/playbook/reverse-shells|Reverse Shells & Payloads]].

### Wireless, network & traffic
Aircrack-ng · Wireless Pentest Tools · Wireshark · Wireshark Display Filter · tcpdump · TShark · ICMP Status Code.
→ vault: [[11 Security/tools/wireshark|Wireshark]].

### Cloud, container & DevOps
Cloud Security Framework · Container Security · Docker Command Cheat Sheet · DevOps Roadmap · DevOps Tools · Web Application Pentest Lab (Docker) · Security Automation.

### Frameworks, compliance & governance
MITRE ATT&CK matrices (Enterprise, Windows, Linux, macOS, Cloud, Network, Containers, Android, iOS, Mobile Tactics, plus Credential Access / Defense Evasion / Command and Control tactic maps and a D3FEND map) · NIST Cybersecurity Framework · ISO 27001:2022 Controls · GDPR · HIPAA · FISMA · SOC 2.
→ vault: [[12 Datasets/zero-trust-architecture-nist|Zero Trust Architecture — NIST]]; map ATT&CK techniques to live CVEs with the [[01 Maps/Security Map|crossview]] skill.

### Blue team, DFIR & reversing
Blue Teaming · Digital Forensics Tools · IDA Pro Cheatsheet · Defensive Linux Security Tools.
→ vault: [[11 Security/Blue Team - Detection Engineering|Blue Team — Detection Engineering]] · [[11 Security/malware-analysis/malware-analysis-workflow|Malware Analysis Workflow]] · [[11 Security/tools/ghidra|Ghidra]].

### Tool collections
Bug Bounty Tools · Penetration Testing Tools · Red Team And Blue Team Tools · Offensive Linux Security Tools · Defensive Linux Security Tools · OSCP Practice Tools.
→ vault: [[11 Security/tools/tools-index|Offensive Tools Index]].

### Threat landscape
Types of Cyber Security Attacks · Types of Social Engineering Attacks · List of Ransomware · Famous Cyber Security Hacks · Zero-Day CVEs (2023) · Cyber Security Technologies · Security 360° · Red Teaming.
→ vault: [[11 Security/threat-intel/threat-intel-index|Threat Intel Index]].

### Training platforms
HTB Cheat Sheet · HTB BloodHound CTF · HTB Pivoting, Tunneling & Port Forwarding · HTB (Web) · TryHackMe.
→ vault: [[11 Security/playbook/pivoting-tunneling|Pivoting & Tunneling]]; live logs in the HTB campaigns off the [[01 Maps/Security Map]].

### Privacy
Privacy Tools · Privacy Email Accounts · Privacy Search Engines.

## Related

- [[11 Security/Research Library|Research Library]]
- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]]
- [[01 Maps/Security Map]]
- [[01 Maps/Security Map|11-security]]
