---
summary: "Dynamo is Amazon's highly available key-value design using consistent hashing, quorums, vector clocks, sloppy quorum, and hinted handoff."
status: active
tags: [reference, engineering, distributed-systems, dynamo]
private: false
---

# Dynamo and Eventual Consistency

## Purpose

Dynamo is Amazon's highly available key-value design using consistent hashing, quorums, vector clocks, sloppy quorum, and hinted handoff.

## Core Model

- Consistent hashing distributes keys and reduces remapping when nodes change.
- N/R/W parameters tune durability, availability, and read/write consistency.
- Vector clocks detect divergent object versions so reconciliation can happen later.

## Engineering Notes

- Eventual consistency is an application contract; clients must tolerate or reconcile conflicts.
- Operational tuning affects correctness surface: sloppy quorum, read repair, anti-entropy, and hinted handoff all matter.
- Use conflict-free data types or explicit merge rules for data that can be concurrently edited.

## Sources

- Dynamo paper - https://www.allthingsdistributed.com/files/amazon-dynamo-sosp2007.pdf
- Amazon Builders Library - https://aws.amazon.com/builders-library/
- Cassandra architecture - https://cassandra.apache.org/doc/latest/cassandra/architecture/overview.html

## Related

- [[06 Reference/engineering/systems-distributed/systems-distributed-index|Systems and Distributed Computing - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
