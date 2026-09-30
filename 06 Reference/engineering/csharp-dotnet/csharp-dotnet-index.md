---
summary: "C#/.NET language, runtime, libraries, diagnostics, web, data, and deployment reference notes."
status: active
tags: [reference, engineering, csharp, dotnet, index]
private: false
---

# C# and .NET - Index

## Purpose

C#/.NET language, runtime, libraries, diagnostics, web, data, and deployment reference notes.

## Notes

- [[06 Reference/engineering/csharp-dotnet/dotnet-testing-benchmarking-diagnostics|.NET Testing, Benchmarking, and Diagnostics]] - .NET ships test frameworks, BenchmarkDotNet ecosystem support, and diagnostics tools for traces, counters, dumps, and managed profiling.
- [[06 Reference/engineering/csharp-dotnet/aspnet-core-middleware-and-minimal-apis|ASP.NET Core Middleware and Minimal APIs]] - ASP.NET Core request handling is a middleware pipeline ending in endpoints; Minimal APIs expose compact route definitions over the same hosting model.
- [[06 Reference/engineering/csharp-dotnet/async-await-task-asynchrony|Async/Await and Task-Based Asynchrony]] - C# async/await composes non-blocking I/O with Task-based APIs; it is a concurrency tool, not a magic performance switch.
- [[06 Reference/engineering/csharp-dotnet/csharp-language-and-dotnet-release-model|C# Language and .NET Release Model]] - C# evolves with the .NET SDK; language features, runtime libraries, and deployment targets should be pinned together in project documentation.
- [[06 Reference/engineering/csharp-dotnet/ef-core-querying-and-change-tracking|EF Core Querying and Change Tracking]] - EF Core maps object graphs to relational data, translating LINQ where possible and tracking entity changes for persistence.
- [[06 Reference/engineering/csharp-dotnet/garbage-collection-and-allocation|Garbage Collection and Allocation]] - .NET GC trades automatic memory management for allocation patterns, pause behavior, generations, and large-object-heap concerns.
- [[06 Reference/engineering/csharp-dotnet/generics-variance-and-constraints|Generics, Variance, and Constraints]] - C# generics provide type-safe reusable code; constraints and variance define what generic APIs can promise and safely substitute.
- [[06 Reference/engineering/csharp-dotnet/interop-pinvoke-and-safehandle|Interop, P/Invoke, and SafeHandle]] - .NET interop bridges managed code to native libraries; SafeHandle, marshaling, and lifetime ownership decide whether it stays reliable.
- [[06 Reference/engineering/csharp-dotnet/linq-query-model|LINQ Query Model]] - LINQ unifies query syntax over in-memory objects, expression trees, and provider-backed data sources, but execution semantics vary by provider.
- [[06 Reference/engineering/csharp-dotnet/nativeaot-trimming-single-file|NativeAOT, Trimming, and Single-File Deployment]] - Modern .NET deployment can publish trimmed, single-file, or NativeAOT binaries, but dynamic features must be designed for static analysis.
- [[06 Reference/engineering/csharp-dotnet/nullable-reference-types|Nullable Reference Types]] - Nullable reference types make nullability part of the C# type flow analysis so APIs can express and check null contracts.
- [[06 Reference/engineering/csharp-dotnet/source-generators-and-roslyn-analyzers|Source Generators and Roslyn Analyzers]] - Roslyn analyzers inspect C# at compile time, while source generators add code to the compilation based on syntax and semantic models.
- [[06 Reference/engineering/csharp-dotnet/span-memory-and-buffers|Span, Memory, and Buffers]] - Span<T>, Memory<T>, and pooled buffers let .NET code process contiguous memory with fewer allocations and clearer ownership boundaries.
- [[06 Reference/engineering/csharp-dotnet/threading-tpl-concurrency|Threading, TPL, and Concurrency]] - The Task Parallel Library, thread pool, locks, channels, and concurrent collections provide different concurrency tools for different failure modes.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
