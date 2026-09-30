---
summary: "Event-driven systems communicate facts through messages or streams, reducing temporal coupling while adding ordering, schema, and replay concerns."
status: active
tags: [reference, engineering, architecture, events]
private: false
---

# Event-Driven Architecture

## Purpose

Event-driven systems communicate facts through messages or streams, reducing temporal coupling while adding ordering, schema, and replay concerns.

## Core Model

- Events describe something that happened; commands request something to happen.
- Brokers/logs decouple producers and consumers but do not remove contracts.
- Ordering is usually scoped by partition/key, not global.

## Engineering Notes

- Design event names, schema evolution, idempotent consumers, dead-letter handling, and replay semantics upfront.
- Use outbox/inbox patterns to bridge database commits and message publication.
- Avoid event soup: not every internal method call should become a distributed event.

## Sources

- Martin Fowler - What do you mean by Event-Driven? - https://martinfowler.com/articles/201701-event-driven.html
- Microsoft - Event-driven architecture - https://learn.microsoft.com/en-us/azure/architecture/guide/architecture-styles/event-driven
- Kafka documentation - https://kafka.apache.org/documentation/

## Related

- [[06 Reference/engineering/software-architecture/software-architecture-index|Software Architecture - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
