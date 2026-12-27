---
summary: Design a bounded serial command shell reusable on a host, microcontroller, RTOS, or teaching kernel.
status: active
tags: [reference, programming, c99, embedded, shell]
private: false
---

# A Bounded Embedded Command Shell

## Decide what shell means

A UART command monitor dispatches built-in functions in one firmware image. A Linux shell launches processes through POSIX. A shell for your own OS uses the syscalls you designed. Build the monitor first: it teaches parsing and device integration without requiring a Unix process model.

Separate four layers: transport receives bytes, line editing builds a bounded line, parsing creates arguments, and dispatch invokes a command. Keep transport and parser independent so the parser can be tested on Linux.

## Command interface

```c
#include <stddef.h>

typedef int (*command_fn)(int argc, char *argv[]);
struct command {
    const char *name;
    const char *help;
    command_fn run;
};
```

Implement handlers for `help`, `version`, `uptime`, `tasks`, and `echo`. Keep the table read-only and use a linear search initially. Document handler return codes, argument lifetime, output limits, and whether a handler may block.

## Lab sequence

1. Host REPL with a 128-byte line buffer and a maximum of eight arguments. Reserve one byte for the terminator and one pointer slot for a NULL sentinel.
2. Whitespace tokenizer with explicit unsupported syntax. Mutate a private line buffer; argument pointers borrow from it only until command completion.
3. Reject overlong input by discarding through the line ending and executing nothing from that line.
4. Add bounded quoting and escape handling; return an error for unfinished syntax or too many arguments.
5. Adapt input/output through callbacks for host stdio, UART, and kernel console.
6. Add backspace and CR/LF handling; define whether CRLF produces one command.
7. Use an interrupt-fed receive ring with documented overflow behavior. Parse in task/main context, not in the ISR.
8. Add incremental or queued handling for long commands so input and watchdog service remain responsive.

Do not expose arbitrary memory reads/writes as default commands. Prefer typed diagnostic commands with explicit bounds; if a low-level development command is added, define its allowed regions and access widths.

## Integration targets

| Target | Execution and resource policy |
|---|---|
| Superloop | Handlers return promptly; no hidden indefinite waits |
| RTOS | Shell task reads a queue; shared drivers have ownership and locking rules |
| Teaching kernel monitor | Handlers run privileged; avoid blocking while interrupts/locks prohibit it |
| Teaching OS user shell | Read/write console through validated syscalls; spawn only supported executable formats |
| Embedded Linux | Use the POSIX shell project; terminal/process features remain userspace work |

## Completion gate

Test empty input, unknown command, buffer boundary, one byte beyond it, too many arguments, embedded zero bytes, invalid control bytes, unmatched quotes, CRLF, backspace, ring overflow, and a slow command. Inject bytes in different chunk sizes and confirm the same completed commands result. State the maximum RAM used by line, argument, and receive buffers.

## Sources

- [C99 draft N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf) — function pointers, arrays, and object lifetime.
- [FreeRTOS documentation](https://www.freertos.org/Documentation/00-Overview) — task/queue integration for the RTOS branch.
- [[06 Reference/programming-languages/c99/practice-and-capstones|Next: capstones and further study]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
