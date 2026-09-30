---
summary: "PostgreSQL MVCC keeps multiple row versions so readers and writers can proceed concurrently, then vacuum cleans dead tuples."
status: active
tags: [reference, engineering, databases, postgres]
private: false
---

# PostgreSQL MVCC and Vacuum

## Purpose

PostgreSQL MVCC keeps multiple row versions so readers and writers can proceed concurrently, then vacuum cleans dead tuples.

## Core Model

- Updates create new tuple versions; old versions remain visible to transactions whose snapshots need them.
- Vacuum reclaims dead tuples and prevents transaction ID wraparound.
- Long-running transactions and replication slots can keep old versions alive, causing bloat.

## Engineering Notes

- Monitor autovacuum, table/index bloat, dead tuples, transaction age, and long-running sessions.
- Tune vacuum per workload; write-heavy tables often need explicit attention.
- Use indexes and query shape to reduce unnecessary version scanning.

## Sources

- PostgreSQL - MVCC - https://www.postgresql.org/docs/current/mvcc.html
- PostgreSQL - Routine vacuuming - https://www.postgresql.org/docs/current/routine-vacuuming.html
- PostgreSQL - Monitoring database activity - https://www.postgresql.org/docs/current/monitoring.html

## Related

- [[06 Reference/engineering/databases-storage/databases-storage-index|Databases and Storage - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
