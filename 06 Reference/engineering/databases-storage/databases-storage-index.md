---
summary: "Database internals, storage engines, indexing, transactions, SQL, schema design, and recovery notes."
status: active
tags: [reference, engineering, databases, storage, index]
private: false
---

# Databases and Storage - Index

## Purpose

Database internals, storage engines, indexing, transactions, SQL, schema design, and recovery notes.

## Notes

- [[06 Reference/engineering/databases-storage/backup-restore-and-pitr|Backup, Restore, and PITR]] - Backups matter only when restore is tested; PITR combines base backups with write-ahead logs to recover to a chosen point.
- [[06 Reference/engineering/databases-storage/buffer-pools-and-caches|Buffer Pools and Caches]] - Database buffer pools cache pages and mediate disk I/O; cache policy determines whether working sets stay hot or churn.
- [[06 Reference/engineering/databases-storage/columnar-storage-and-olap|Columnar Storage and OLAP]] - Columnar systems store values by column to accelerate scans, compression, vectorized execution, and analytical aggregation.
- [[06 Reference/engineering/databases-storage/event-sourcing-storage-model|Event Sourcing Storage Model]] - Event sourcing stores immutable domain events as the source of truth and derives current state by replaying or projecting them.
- [[06 Reference/engineering/databases-storage/foundationdb-unbundled-transactional-kv|FoundationDB Unbundled Transactional KV]] - FoundationDB is a distributed transactional key-value store with a disaggregated transaction, log, and storage architecture.
- [[06 Reference/engineering/databases-storage/indexes-btree-gin-brin|Indexes: B-Tree, GIN, GiST, and BRIN]] - Database indexes speed reads by maintaining alternate access paths, but every index adds write, storage, and planning cost.
- [[06 Reference/engineering/databases-storage/lsm-trees-and-rocksdb|LSM Trees and RocksDB]] - Log-structured merge trees optimize write-heavy workloads by buffering writes and compacting sorted files over time.
- [[06 Reference/engineering/databases-storage/normalization-and-data-modeling|Normalization and Data Modeling]] - Data modeling turns business invariants into tables, keys, relationships, constraints, and intentional denormalization.
- [[06 Reference/engineering/databases-storage/postgres-mvcc-vacuum|PostgreSQL MVCC and Vacuum]] - PostgreSQL MVCC keeps multiple row versions so readers and writers can proceed concurrently, then vacuum cleans dead tuples.
- [[06 Reference/engineering/databases-storage/query-planning-and-optimization|Query Planning and Optimization]] - A database optimizer estimates costs and chooses physical plans; wrong statistics or query shape can dominate performance.
- [[06 Reference/engineering/databases-storage/ramp-tao-read-atomic-transactions|RAMP-TAO Read-Atomic Transactions]] - RAMP-TAO layers read-atomic transaction semantics onto TAO while preserving the performance profile of a read-optimized eventually consistent graph store.
- [[06 Reference/engineering/databases-storage/relational-model-and-sql|Relational Model and SQL]] - The relational model represents data as relations and uses declarative queries so optimizers can choose execution plans.
- [[06 Reference/engineering/databases-storage/schema-migrations-and-evolution|Schema Migrations and Evolution]] - Schema evolution coordinates application deployments, data backfills, compatibility, and rollback paths.
- [[06 Reference/engineering/databases-storage/sqlite-architecture-and-file-format|SQLite Architecture and File Format]] - SQLite compiles SQL to bytecode executed by a virtual machine and persists databases as page-oriented single-file structures.
- [[06 Reference/engineering/databases-storage/tao-social-graph-store|TAO Social Graph Store]] - TAO is Meta's read-optimized distributed graph store for serving social graph objects and associations at massive scale.
- [[06 Reference/engineering/databases-storage/transactions-isolation-and-acid|Transactions, Isolation, and ACID]] - Transactions group reads and writes under atomicity, consistency, isolation, and durability, with isolation levels defining concurrency anomalies.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
