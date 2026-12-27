---
summary: Understand a complete bounded command monitor and reuse the same C99 parser on host and UART transports.
status: active
tags: [reference, programming, c99, lesson, embedded, shell]
private: false
---

# Lesson 19 — Worked Project: A Portable Embedded Monitor

## Before starting

You know structs, pointers, byte buffers, and bounded input. This project also introduces function pointers. Unlike the Linux shell, this monitor dispatches functions inside the current firmware image; it does not launch processes.

## Separate transport from command behavior

Read `labs/monitor/command.h`. The `console` stores a callback:

```c
void (*write)(void *user, const char *text);
```

This declares a pointer to a function returning `void` and receiving an opaque user pointer plus a borrowed string. The user pointer carries transport-specific context. On Linux it is a `FILE *`; on the teaching kernel it is unused. The parser calls the function without knowing how bytes reach a screen.

The monitor struct owns its fixed line array and input state. Its callback borrows the provided text only during the call; a transport that defers output must copy it or define a different lifetime contract.

## Feed bytes, preserve state

`monitor_feed` accepts one byte at a time. It accumulates printable ASCII bytes and tabs, processes backspace, and executes a line on CR or LF. If CR is followed by LF, the second ending is skipped. This state persists between calls; input arriving in different chunks must produce the same commands.

The buffer has 128 bytes, leaving room for at most 127 stored bytes plus termination. If a line overflows or contains a forbidden byte, the rejected flag remains set until its ending. No prefix is executed. Backspace cannot undo a rejected line; the user must start a new one.

The policy is explicit: this is an ASCII command monitor. It rejects embedded zero bytes and non-ASCII bytes, supports eight words, and rejects quotation marks, backslashes, and pipe syntax. Add a real grammar before claiming those features.

## Follow dispatch

At the line ending, the buffer is terminated. `dispatch` replaces separators with zero bytes and records pointers into that same buffer. These borrowed argument strings remain valid only while handling that command; the next input line reuses storage.

Commands are `help`, `version`, `echo`, and `quit`. `quit` returns a signal to the outer host/kernel loop rather than calling a platform exit function from portable code. This is a small example of separating application policy from a reusable module.

```sh
make build/monitor
printf 'help\necho hello device\nversion\nquit\n' | ./build/monitor
```

Expected:

```text
commands: help version echo quit
hello device
C99 monitor 1
bye
```

The host adapter does not provide interactive character echo or a prompt; your terminal supplies normal line editing when used interactively. The UART adapter in the kernel is also minimal and does not echo each typed character. Judge behavior from completed-command output, or add echo as a transport feature.

## Exercises

**19A.** Why must a handler not retain an `argv` pointer for later use without copying the text?

**19B.** Add a `ping` command returning `pong`. Change only `command.c`; run host tests before trying it in the kernel. Hint: add a dispatch branch before the unknown-command branch.

## Ready to continue when

You can explain callback types, byte-by-byte state, overflow recovery, and why no POSIX process API is needed here. Solutions: [[06 Reference/programming-languages/c99/solutions|19A–19B]].

Previous: [[06 Reference/programming-languages/c99/lessons/18-assembly-and-abi|18]]. Next: [[06 Reference/programming-languages/c99/lessons/20-kernel-project|20]]. Reference: [[06 Reference/programming-languages/c99/embedded-command-shell|monitor design extensions]].
