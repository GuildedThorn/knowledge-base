---
summary: "TLS 1.3 secures transport sessions with simplified handshakes, modern cipher suites, forward secrecy, and reduced legacy surface."
status: active
tags: [reference, engineering, networking, tls]
private: false
---

# TLS 1.3

## Purpose

TLS 1.3 secures transport sessions with simplified handshakes, modern cipher suites, forward secrecy, and reduced legacy surface.

## Core Model

- TLS authenticates servers with certificates and negotiates encrypted session keys.
- TLS 1.3 removed many legacy algorithms and reduced handshake round trips.
- 0-RTT data improves latency but can be replayed and must be limited to replay-safe operations.

## Engineering Notes

- Use automated certificate management and monitor expiry.
- Disable obsolete protocol versions and weak ciphers at the edge.
- Treat TLS termination points as trust boundaries where headers, client identity, and logging can change.

## Sources

- RFC 8446 - TLS 1.3 - https://www.rfc-editor.org/rfc/rfc8446
- Mozilla SSL Configuration Generator - https://ssl-config.mozilla.org/
- Let's Encrypt docs - https://letsencrypt.org/docs/

## Related

- [[06 Reference/engineering/networking-protocols/networking-protocols-index|Networking and Protocols - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
