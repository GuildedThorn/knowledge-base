---
summary: Hub for the ingested security research library — technical writeups, threat reports, and papers digested into per-topic notes across offense, defense, and analysis.
status: active
tags: [security, research-library, index]
private: false
---

# Research Library

A curated corpus of real security technical writeups, vendor threat reports, conference papers, and researcher blogs — each digested into a dense, source-cited vault note. Every note carries a `## Sources` section with the URLs it was built from. Scope is **authorized research and education**.

This hub sits above ten topic collections; each collection has its own index.

## Collections

- [[11 Security/research-source-corpus|Research Source Corpus]] — source bibliography for the library: papers, standards, docs, books, vendor research, and writeups.
- [[11 Security/threat-intel/threat-intel-index|Threat Intel — Index]] — malware families & APT groups (Emotet, TrickBot/Qakbot, LockBit, Mirai, Stuxnet, Lazarus, APT29, FIN7, SolarWinds)
- [[11 Security/techniques/techniques-index|Techniques — Index]] — ATT&CK technique deep-dives (injection, DLL sideloading, AMSI/ETW bypass, LSASS dumping, persistence, LOLBins)
- [[11 Security/exploit-dev/exploit-dev-index|Exploit Dev — Index]] — memory-corruption bug classes and mitigation bypasses (stack/heap, UAF, ROP, CFG/DEP/ASLR)
- [[11 Security/reversing/reversing-index|Reversing — Index]] — static/dynamic RE, packers, anti-analysis, obfuscation, YARA, shellcode
- [[11 Security/web-advanced/web-advanced-index|Web-Advanced — Index]] — SSRF, deserialization, request smuggling, prototype pollution, JWT, OAuth/SAML, SSTI, GraphQL
- [[11 Security/c2-postex/c2-postex-index|C2 & Post-Ex — Index]] — C2 framework internals, malleable profiles, lateral movement, Kerberos, BloodHound
- [[11 Security/dfir-detection/dfir-detection-index|DFIR & Detection — Index]] — detection engineering, Sigma, memory forensics, threat hunting, IR lifecycle
- [[11 Security/crypto-ransomware/crypto-ransomware-index|Crypto & Ransomware — Index]] — ransomware crypto, supply-chain, code-signing abuse, hashing/cracking
- [[11 Security/cloud-container/cloud-container-index|Cloud & Container — Index]] — AWS/Azure/GCP attacks, Kubernetes, container escapes, IMDS SSRF, CI/CD
- [[11 Security/mobile-hardware/mobile-hardware-index|Mobile & Hardware — Index]] — Android/iOS RE, firmware, IoT, fault injection, baseband, UEFI bootkits

## Conventions

- One topic per note; every claim grounded in a fetched source (see each note's `## Sources`).
- Techniques mapped to **MITRE ATT&CK** IDs where documented.
- Offensive material is defensively framed — mechanics plus detection/mitigation.

## Related

- [[01 Maps/Security Map]]
- [[11 Security/malware-analysis/malware-analysis-workflow|Malware Analysis Workflow]]
- [[11 Security/Blue Team - Detection Engineering|Blue Team - Detection Engineering]]
- [[01 Maps/Security Map|11-security]]
