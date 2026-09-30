---
summary: "Distributed systems papers and design notes: consensus, clocks, replication, logs, storage systems, and failure handling."
status: active
tags: [reference, engineering, distributed-systems, systems, index]
private: false
---

# Systems and Distributed Computing - Index

## Purpose

Distributed systems papers and design notes: consensus, clocks, replication, logs, storage systems, and failure handling.

## Notes

- [[06 Reference/engineering/systems-distributed/api-idempotency-keys|API Idempotency Keys]] - Idempotency keys make retrying mutating API requests safe by binding repeated attempts to one server-side operation result.
- [[06 Reference/engineering/systems-distributed/actor-model-message-passing|Actor Model and Message Passing]] - The actor model structures concurrent systems as isolated entities that communicate by asynchronous messages.
- [[06 Reference/engineering/systems-distributed/bigtable-wide-column-storage|Bigtable Wide-Column Storage]] - Bigtable stores sparse distributed sorted maps over rows, columns, and timestamps, influencing HBase, Cassandra, and many cloud databases.
- [[06 Reference/engineering/systems-distributed/borg-large-scale-cluster-management|Borg Large-Scale Cluster Management]] - Borg is Google's large-scale cluster manager for scheduling service and batch workloads across shared machine pools.
- [[06 Reference/engineering/systems-distributed/cap-pacelc-consistency|CAP, PACELC, and Consistency Models]] - CAP and PACELC describe tradeoffs between consistency, availability, latency, and partition tolerance in replicated systems.
- [[06 Reference/engineering/systems-distributed/consensus-paxos|Consensus: Paxos]] - Paxos is a family of consensus algorithms for agreeing on a value despite crash failures and asynchronous communication.
- [[06 Reference/engineering/systems-distributed/consensus-raft|Consensus: Raft]] - Raft is a consensus algorithm designed for understandability, using leader election, log replication, and safety rules.
- [[06 Reference/engineering/systems-distributed/distributed-locks-leases-and-fencing|Distributed Locks, Leases, and Fencing]] - Distributed locks need leases, fencing tokens, and failure-aware design because clients can pause, partition, or continue after losing ownership.
- [[06 Reference/engineering/systems-distributed/distributed-systems-principles|Distributed Systems Principles]] - Distributed systems coordinate multiple computers under partial failure, latency, concurrency, and independent clocks.
- [[06 Reference/engineering/systems-distributed/dynamo-eventual-consistency|Dynamo and Eventual Consistency]] - Dynamo is Amazon's highly available key-value design using consistent hashing, quorums, vector clocks, sloppy quorum, and hinted handoff.
- [[06 Reference/engineering/systems-distributed/google-file-system|Google File System]] - GFS is a distributed file system designed for large files, sequential workloads, chunk replication, and commodity-machine failure.
- [[06 Reference/engineering/systems-distributed/kafka-distributed-log|Kafka Distributed Log]] - Kafka models durable ordered streams as partitioned replicated logs, decoupling producers and consumers at scale.
- [[06 Reference/engineering/systems-distributed/logical-clocks-and-vector-clocks|Logical Clocks and Vector Clocks]] - Logical clocks capture ordering without relying on synchronized wall clocks; vector clocks detect causality and concurrency.
- [[06 Reference/engineering/systems-distributed/mapreduce-dataflow-model|MapReduce Dataflow Model]] - MapReduce popularized large-scale batch processing by decomposing jobs into map, shuffle/sort, and reduce phases over distributed storage.
- [[06 Reference/engineering/systems-distributed/replication-quorums-and-conflict-resolution|Replication, Quorums, and Conflict Resolution]] - Replication improves availability and durability but introduces quorum, lag, conflict, and failover tradeoffs.
- [[06 Reference/engineering/systems-distributed/sagas-and-workflow-orchestration|Sagas and Workflow Orchestration]] - Sagas coordinate long-running distributed business transactions through local commits and compensating actions.
- [[06 Reference/engineering/systems-distributed/spanner-and-truetime|Spanner and TrueTime]] - Spanner combines replication, transactions, SQL, and TrueTime uncertainty bounds to provide externally consistent distributed transactions.
- [[06 Reference/engineering/systems-distributed/timeouts-retries-and-idempotency|Timeouts, Retries, and Idempotency]] - Timeouts, retries, and idempotency keys turn transient failure handling from accidental duplicate work into a controlled protocol.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
