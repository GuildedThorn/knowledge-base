---
summary: "Internet protocols, HTTP, TLS, QUIC, DNS, routing, load balancing, gRPC, and service connectivity notes."
status: active
tags: [reference, engineering, networking, protocols, index]
private: false
---

# Networking and Protocols - Index

## Purpose

Internet protocols, HTTP, TLS, QUIC, DNS, routing, load balancing, gRPC, and service connectivity notes.

## Notes

- [[06 Reference/engineering/networking-protocols/bgp-routing-and-rpki|BGP Routing and RPKI]] - BGP exchanges reachability between autonomous systems, while RPKI lets networks validate whether an AS is authorized to originate a prefix.
- [[06 Reference/engineering/networking-protocols/dns-resolution-and-operations|DNS Resolution and Operations]] - DNS translates names into records through recursive and authoritative systems with caching, delegation, TTLs, and security extensions.
- [[06 Reference/engineering/networking-protocols/grpc-and-protobuf|gRPC and Protocol Buffers]] - gRPC uses HTTP/2 and Protocol Buffers to define strongly typed service contracts, streaming calls, deadlines, metadata, and status codes.
- [[06 Reference/engineering/networking-protocols/http-caching-and-cdns|HTTP Caching and CDNs]] - HTTP caching uses freshness, validators, cache-control directives, and surrogate infrastructure to reduce latency and origin load.
- [[06 Reference/engineering/networking-protocols/http-semantics-rfc9110|HTTP Semantics (RFC 9110)]] - HTTP defines resource-oriented request/response semantics independent of a specific wire version such as HTTP/1.1, HTTP/2, or HTTP/3.
- [[06 Reference/engineering/networking-protocols/ipv6-addressing-and-subnetting|IPv6 Addressing and Subnetting]] - IPv6 changes addressing scale, neighbor discovery, autoconfiguration, extension headers, and operational assumptions compared with IPv4.
- [[06 Reference/engineering/networking-protocols/load-balancing-and-reverse-proxies|Load Balancing and Reverse Proxies]] - Load balancers and reverse proxies route traffic, terminate TLS, enforce policy, perform health checks, and shape failure behavior.
- [[06 Reference/engineering/networking-protocols/ospf-and-interior-routing|OSPF and Interior Routing]] - OSPF is a link-state interior routing protocol that floods topology information so routers can compute shortest paths.
- [[06 Reference/engineering/networking-protocols/quic-and-http3|QUIC and HTTP/3]] - QUIC runs over UDP to provide encrypted multiplexed streams, connection migration, and lower handshake latency for HTTP/3 and other protocols.
- [[06 Reference/engineering/networking-protocols/tcp-ip-stack-model|TCP/IP Stack Model]] - The TCP/IP stack composes link, internet, transport, and application layers, each with separate addressing and failure behavior.
- [[06 Reference/engineering/networking-protocols/tls-13|TLS 1.3]] - TLS 1.3 secures transport sessions with simplified handshakes, modern cipher suites, forward secrecy, and reduced legacy surface.
- [[06 Reference/engineering/networking-protocols/websockets-and-server-sent-events|WebSockets and Server-Sent Events]] - WebSockets and SSE keep long-lived application connections open for realtime updates, with different bidirectionality and infrastructure tradeoffs.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
