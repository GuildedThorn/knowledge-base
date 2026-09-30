---
summary: "Architecture patterns, API design, DDD, event-driven systems, testing strategy, ADRs, and legacy-system evolution notes."
status: active
tags: [reference, engineering, architecture, software-design, index]
private: false
---

# Software Architecture - Index

## Purpose

Architecture patterns, API design, DDD, event-driven systems, testing strategy, ADRs, and legacy-system evolution notes.

## Notes

- [[06 Reference/engineering/software-architecture/architecture-decision-records|Architecture Decision Records]] - ADRs capture important design decisions, context, options, consequences, and status in a durable lightweight format.
- [[06 Reference/engineering/software-architecture/clean-architecture-ports-adapters|Clean Architecture, Hexagonal Architecture, and Ports/Adapters]] - Ports-and-adapters architectures isolate domain/application logic from delivery and infrastructure details through explicit boundaries.
- [[06 Reference/engineering/software-architecture/cqrs-and-read-models|CQRS and Read Models]] - CQRS separates write-side commands from read-side queries when they have materially different models, scaling needs, or consistency requirements.
- [[06 Reference/engineering/software-architecture/dependency-injection-composition-root|Dependency Injection and Composition Root]] - Dependency injection separates object construction from behavior; the composition root wires concrete implementations at application startup.
- [[06 Reference/engineering/software-architecture/domain-driven-design-bounded-contexts|Domain-Driven Design and Bounded Contexts]] - DDD uses domain language, model boundaries, and strategic design to keep software aligned with business concepts.
- [[06 Reference/engineering/software-architecture/event-driven-architecture|Event-Driven Architecture]] - Event-driven systems communicate facts through messages or streams, reducing temporal coupling while adding ordering, schema, and replay concerns.
- [[06 Reference/engineering/software-architecture/feature-flags-progressive-delivery|Feature Flags and Progressive Delivery]] - Feature flags decouple deployment from release, enabling gradual rollout, experiments, kill switches, and operational control.
- [[06 Reference/engineering/software-architecture/llvm-compiler-pipeline|LLVM Compiler Pipeline]] - LLVM-based compilers typically lex, parse, build an AST, emit LLVM IR, optimize, JIT or lower to object code, and attach debug information.
- [[06 Reference/engineering/software-architecture/microservices-vs-modular-monolith|Microservices vs Modular Monolith]] - Microservices optimize independent deployment and ownership at the cost of distributed-systems complexity; modular monoliths optimize local simplicity with internal boundaries.
- [[06 Reference/engineering/software-architecture/openapi-contracts|OpenAPI Contracts]] - OpenAPI describes HTTP APIs in a machine-readable contract for documentation, clients, servers, validation, and governance.
- [[06 Reference/engineering/software-architecture/refactoring-legacy-systems|Refactoring Legacy Systems]] - Legacy-system evolution is controlled change: characterization tests, seams, strangler patterns, and small reversible refactors.
- [[06 Reference/engineering/software-architecture/rest-api-design|REST API Design]] - REST-style APIs model resources, representations, links, methods, status codes, caching, and stateless interactions over HTTP.
- [[06 Reference/engineering/software-architecture/testing-pyramid-and-contract-tests|Testing Pyramid and Contract Tests]] - A healthy test strategy layers fast unit tests, focused integration tests, contract tests, and a smaller number of end-to-end workflows.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
