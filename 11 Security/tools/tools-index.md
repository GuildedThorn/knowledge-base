---
summary: Index of security tools, usage notes, and per-tool references.
status: active
tags: [security, tools, index]
---

# Offensive Tools — Index

Per-tool references: the flags and invocations you actually reach for. Methodology lives in the [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]]; this is the "how do I drive the tool" layer.

## Recon & web

- [[11 Security/tools/nmap|nmap]] — port/service scanning, NSE
- [[11 Security/tools/ffuf-gobuster|ffuf & gobuster]] — content/vhost/param fuzzing
- [[11 Security/tools/burp-suite|Burp Suite]] — intercepting proxy, Repeater/Intruder
- [[11 Security/tools/sqlmap|sqlmap]] — automated SQLi detection/exploitation/dump

## Exploitation & AD

- [[11 Security/tools/metasploit|Metasploit]] — exploit framework, msfvenom, meterpreter
- [[11 Security/tools/hashcat-john|hashcat & john]] — offline hash cracking
- [[11 Security/tools/impacket-netexec|impacket & netexec]] — SMB/AD/Kerberos toolkit, exec, spraying
- [[11 Security/tools/bloodhound|BloodHound]] — AD attack-path graph

## Analysis / defense

- [[11 Security/tools/wireshark|Wireshark & tcpdump]] — capture, dissect, extract creds/files
- [[11 Security/tools/ghidra|Ghidra]] — disassembly/decompilation, static RE
- [[11 Security/tools/atomic-red-team]] — purple-team detection tests mapped to MITRE ATT&CK; validate the SIEM/SOC pipeline

## Related

- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]]
- [[11 Security/payloads/payloads-index|Payload Cheat Sheets — Index]]
- [[01 Maps/Security Map|11-security]]
- [[06 Reference/Commands Cheat Sheet|Commands Cheat Sheet]]
