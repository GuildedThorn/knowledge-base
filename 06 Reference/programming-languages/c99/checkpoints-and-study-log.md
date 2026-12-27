---
summary: Independent C99 assessments, an adaptable study schedule, and a reusable learning log for the course.
status: active
tags: [reference, programming, c99, learning]
private: false
---

# C99 Course — Checkpoints and Study Log

## Use evidence rather than speed

Take as many sessions as needed. Reading quickly is not the same as being able to produce a program. Before starting a session, name one thing you will build or explain. At the end, write what you observed and one question that remains.

## Suggested pace

| Block | Lessons | Suggested work |
|---|---|---|
| First programs | 00–05 | Several short sessions: edit, predict, run, change, explain |
| Memory and input | 06–12 | Slow down; draw objects and test boundaries |
| Project structure | 13–15 | Rebuild by hand, understand each file and test |
| Linux processes | 16 | Trace descriptor/process ownership before adding features |
| Hardware bridge | 17–19 | Trace bit masks, one call frame, one monitor command |
| Kernel project | 20 | Follow boot order; inspect map and assembly |
| Independent extension | 21 | One new mechanism with an observable test |

These are blocks, not a promise that a beginner can complete a kernel in a fixed number of weeks. Repeat earlier exercises until the concepts are usable without the solutions open.

## Assessment A — After Lesson 05

From an empty file, write a function converting Celsius to Fahrenheit and a loop printing conversions for 0, 10, 20, and 30. Predict every output before running. Explain each type, condition, format, and return value. Pass when you can correct one introduced arithmetic error without copying the worked example.

## Assessment B — After Lesson 12

Write a small utility that accepts a filename, counts bytes, and reports errors. Then write a function accepting a fixed array plus count and returning its maximum through an output pointer, with an explicit empty-array failure. Draw all objects and pointers. Pass when you handle negative values, empty input, missing arguments, and a missing file correctly.

## Assessment C — After Lesson 15

Add one useful public ring operation and a separate consumer. Define the contract before the implementation, include it in the header, and test capacity one and wraparound. Pass when static and shared consumers work and you can explain which files the consumer needs.

## Assessment D — After Lesson 16

Draw all processes/descriptors for `printf hello | wc -c`. Explain which process creates, duplicates, closes, and waits on each resource. Introduce a missing-close defect in an experimental copy, reproduce the hang with a timeout, and repair it. Pass when you understand the EOF condition rather than just remembering to paste `close` calls.

## Assessment E — After Lesson 20

Draw boot through `_start`, `.bss` initialization, C entry, task switching, UART, and command dispatch. Change one monitor command and test it both on the host and in QEMU. Trigger the breakpoint and interpret cause/PC/value output. Pass when you can distinguish a fatal exception from a cooperative context switch and explain what the kernel cannot yet do.

## If an assessment is too hard

Return to the earliest concept you cannot explain. Reduce the problem: one variable instead of an array, one pointer instead of several, one process instead of a pipe. Work a similar small example, close the solution, then retry the original. Ask for an explanation using the exact line and your current interpretation; this exposes the missing concept quickly.

## Session log template

```text
Date:
Lesson / source revision:
Today's small goal:
Prediction before running:
Build command:
Input / output / status:
One thing I can now explain:
One bug and its cause:
Test that catches it:
Remaining question:
Next small task:
```

## Related

- [[06 Reference/programming-languages/c99/c99-index|Course index]]
- [[06 Reference/programming-languages/c99/solutions|Solutions]]
- [[06 Reference/programming-languages/c99/troubleshooting|Troubleshooting]]
