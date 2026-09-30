---
summary: "Kafka models durable ordered streams as partitioned replicated logs, decoupling producers and consumers at scale."
status: active
tags: [reference, engineering, distributed-systems, kafka]
private: false
---

# Kafka Distributed Log

## Purpose

Kafka models durable ordered streams as partitioned replicated logs, decoupling producers and consumers at scale.

## Core Model

- Topics split into partitions; order is guaranteed within a partition, not across a whole topic.
- Consumers track offsets and can replay logs as long as retention keeps data.
- Replication, ISR, acks, and controller metadata decide durability and failover behavior.

## Engineering Notes

- Choose partition keys for ordering, scaling, and hotspot avoidance together.
- Treat exactly-once as a specific producer/consumer/transaction configuration, not a blanket guarantee.
- Monitor lag, broker disk, under-replicated partitions, controller health, and retention pressure.

## Sources

- Kafka original paper - https://notes.stephenholiday.com/Kafka.pdf
- Apache Kafka documentation - https://kafka.apache.org/documentation/
- Confluent - Kafka design - https://docs.confluent.io/kafka/design/

## Related

- [[06 Reference/engineering/systems-distributed/systems-distributed-index|Systems and Distributed Computing - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
