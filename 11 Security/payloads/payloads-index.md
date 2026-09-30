---
summary: Web-injection payload cheat sheets distilled from PayloadsAllTheThings + HackTricks — SQLi, XSS, LFI, cmdi, upload, LOLBins.
status: active
tags: [security, payloads, web, reference, index]
private: false
---

# Payload Cheat Sheets — Index

Copy-paste payload libraries for the web attack classes, distilled from **[PayloadsAllTheThings](https://github.com/swisskyrepo/PayloadsAllTheThings)** and **[HackTricks](https://book.hacktricks.xyz)**. Methodology (when/why) lives in [[11 Security/playbook/web-app-testing|Web Application Testing]]; this is the "what do I paste" layer.

> Each note links its upstream source — go there for the exhaustive list; these are the reliable subset.

## Cheat sheets

- [[11 Security/payloads/sqli-payloads|SQL Injection payloads]] — auth bypass, UNION, blind, WAF bypass
- [[11 Security/payloads/xss-payloads|XSS payloads]] — PoC, filter bypasses, context breakouts, exfil
- [[11 Security/payloads/lfi-payloads|LFI / Path Traversal payloads]] — traversal, PHP wrappers, LFI→RCE
- [[11 Security/payloads/command-injection-payloads|Command Injection payloads]] — separators, blind, filter/space bypass
- [[11 Security/payloads/upload-bypass-payloads|File Upload bypass payloads]] — extension/MIME/magic-byte tricks, webshells
- [[11 Security/payloads/gtfobins-lolbas-quickref|GTFOBins / LOLBAS Quick Reference]] — living-off-the-land privesc & download/exec

Reverse-shell one-liners live in [[11 Security/playbook/reverse-shells|Reverse Shells & Payloads]].

## Related

- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook — Index]]
- [[11 Security/playbook/web-app-testing|Web Application Testing]]
- [[11 Security/tools/tools-index]]
