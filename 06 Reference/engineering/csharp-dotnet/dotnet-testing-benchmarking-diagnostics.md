---
summary: ".NET ships test frameworks, BenchmarkDotNet ecosystem support, and diagnostics tools for traces, counters, dumps, and managed profiling."
status: active
tags: [reference, engineering, dotnet, testing]
private: false
---

# .NET Testing, Benchmarking, and Diagnostics

## Purpose

.NET ships test frameworks, BenchmarkDotNet ecosystem support, and diagnostics tools for traces, counters, dumps, and managed profiling.

## Core Model

- Unit tests check fast local behavior; integration tests validate boundaries such as DBs, HTTP, file systems, and dependency injection.
- BenchmarkDotNet handles warmup, multiple runs, statistical output, runtime config, and disassembly for microbenchmarks.
- dotnet-counters, dotnet-trace, dotnet-dump, EventPipe, and PerfView expose runtime and app behavior.

## Engineering Notes

- Do not infer production performance from one benchmark; isolate microbenchmarks and confirm with end-to-end profiling.
- Keep test data and fixtures realistic enough to catch serialization, culture, time, and concurrency bugs.
- Capture traces during representative load, then inspect CPU, allocation, GC, lock contention, thread-pool starvation, and I/O.

## Sources

- Microsoft - Testing in .NET - https://learn.microsoft.com/en-us/dotnet/core/testing/
- BenchmarkDotNet documentation - https://benchmarkdotnet.org/articles/overview.html
- Microsoft - .NET diagnostics - https://learn.microsoft.com/en-us/dotnet/core/diagnostics/

## Related

- [[06 Reference/engineering/csharp-dotnet/csharp-dotnet-index|C# and .NET - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
