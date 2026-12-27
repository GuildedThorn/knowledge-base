---
summary: Plain-language definitions for C99, build tools, operating systems, embedded hardware, and kernel lessons.
status: active
tags: [reference, programming, c99, glossary]
private: false
---

# C99 Course — Glossary

Use this when an unfamiliar term interrupts a lesson; do not memorize it before starting.

| Term | Meaning in this course |
|---|---|
| ABI | Binary-level agreement about calling functions, registers, layout, and related conventions |
| Address | A value identifying a location in the target's address space |
| API | An interface callers use, including types, functions, and behavioral contracts |
| Argument | A value supplied at a call site |
| Array | A contiguous sequence of same-type elements with a defined number of elements |
| Automatic storage | Storage whose lifetime is associated with execution of a block/function under C rules |
| Binary | Depending on context, base-two notation or a machine-readable executable/data file |
| Buffer | Storage used to hold a bounded sequence of bytes or elements |
| Byte | C's smallest addressable unit; `sizeof(char)` is one; this target has eight bits per byte |
| Callback | A function supplied to another component to be called when needed |
| Capacity | Number of elements storage can hold |
| Compiler | Translates source under language/target rules into a lower-level form |
| Contract | Accepted inputs, guarantees, failure behavior, ownership, and lifetime rules |
| Cross compiler | Runs on one host and emits code for a selected target |
| Declaration | Introduces a name and type/properties without necessarily providing implementation/storage |
| Definition | Supplies the function body or defines an object, subject to the language's detailed rules |
| Dereference | Access the object or function designated by a pointer |
| Descriptor | Process-local OS handle, commonly an integer, for an open resource |
| ELF | Object/executable file format used by the course's Linux and RV64 tools |
| EOF | End-of-file indication; distinct from a normal input byte |
| Expression | Code computing a value, potentially with side effects |
| Firmware | Software closely tied to hardware operation and startup |
| Freestanding | C environment where ordinary hosted startup and full standard library are not assumed |
| Hart | RISC-V hardware execution thread |
| Header | Included source interface, conventionally ending in `.h` |
| Heap | Common name for runtime-managed dynamically allocated storage |
| Hosted | C environment providing the standard hosted execution/library model |
| Invariant | A property required to remain true at defined points in an algorithm/system |
| ISR | Interrupt service routine |
| Kernel | Privileged core managing some combination of hardware, tasks, memory, and interfaces |
| Length | Number of meaningful elements currently in a collection |
| Lifetime | Interval during which an object exists and can be used according to its rules |
| Linker | Combines object files and resolves references into an output image |
| MMIO | Device registers accessed through mapped addresses with target-specific semantics |
| Null pointer | Pointer value representing no designated object/function under the language rules |
| Object | Region of data storage holding values; not specifically an object-oriented class |
| Ownership | Responsibility for controlling a resource's lifetime and releasing it |
| Parameter | A function's named input in its declaration/definition |
| Pointer | A typed value that can designate an object/function, or be null/otherwise subject to validity rules |
| POSIX | A family of OS interface standards; separate from the ISO C language standard |
| Preemption | Suspending a running task without requiring its voluntary yield |
| Process | OS-managed execution environment, usually including its resource/address-space state |
| Register | Named CPU storage accessed directly by instructions |
| Reentrancy | Ability to enter code again while another invocation is active under its documented sharing rules |
| Scheduler | Code choosing which task runs next |
| Scope | Source region where a name can be used |
| Stack | Target-managed call/task storage convention used by generated and assembly code |
| Statement | A unit of execution such as an assignment statement, branch, loop, or return |
| String | Character sequence terminated by a zero byte |
| Syscall | Controlled request from less-privileged code into an OS kernel interface |
| Translation unit | Source after preprocessing one source file and its included content |
| Trap | Architectural transfer of control for an exception or interrupt under the target's rules |
| Undefined behavior | Behavior for which the C standard imposes no requirements after a specified rule is violated |
| Volatile | Type qualifier affecting accesses under implementation rules; not general synchronization |

## Related

- [[06 Reference/programming-languages/c99/c99-index|Course index]]
- [[06 Reference/programming-languages/c99/troubleshooting|Troubleshooting]]
