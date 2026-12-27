---
summary: Build and verification instructions for the C99 course's runnable examples, libraries, Linux shell, monitor, and RV64 kernel.
status: active
tags: [reference, programming, c99, labs]
private: false
---

# C99 Course — Runnable Labs

## Start with the lesson, not the entire codebase

Copy this `labs/` directory to a separate learning workspace as explained in [[06 Reference/programming-languages/c99/lessons/00-terminal-and-workspace|Lesson 00]]. Each lesson names the source file to read and the target to build. All commands below run from that copied `labs/` directory.

## Host requirements and commands

Linux, a C99-capable compiler, GNU Make, binutils, Python 3, and common POSIX command-line tools (`printf`, `wc`, `seq`, `pwd`, `echo`) are needed for the complete host checks.

```sh
# On NixOS, enter this environment first:
nix-shell -p gcc gnumake binutils python3 gdb

make
make test
make sanitize
make release
```

The normal, sanitizer, and release modes use `build/`, `build/sanitize/`, and `build/release/`. The build directory is ignored by Git. Do not commit generated executable, object, map, or library files. If you manually change compiler settings in an existing mode, use `make -B` for that mode.

## Source map

| Directory/file | Lesson | Implemented behavior |
|---|---|---|
| `beginner/hello.c` | 01 | First complete program |
| `beginner/values.c` | 02 | Integers, fractions, formatting |
| `beginner/choices.c` | 03 | Conditional chain |
| `beginner/loops.c` | 04 | Loop/accumulator trace |
| `beginner/functions.c` | 05 | Temperature conversion functions |
| `beginner/arrays.c` | 06 | Fixed-array statistics |
| `beginner/pointers.c` | 07 | Swap through pointer parameters |
| `beginner/records.c` | 09 | Struct and enum |
| `beginner/input.c` | 10 | Bounded newline-terminated text conversion |
| `beginner/allocation.c` | 11 | Checked allocation and cleanup |
| `beginner/files.c` | 12 | File byte counter |
| `library/ring.*`, `demo.c`, `test_ring.c` | 15 | Caller-owned FIFO, static/shared consumers |
| `library/vector.*`, `test_vector.c` | Extension after 19 | Checked growth and deterministic failure tests |
| `shell/minish.c` | 16 | External commands, parent built-ins, one two-command pipe |
| `monitor/command.*`, `host.c` | 19 | Bounded ASCII monitor and host adapter |
| `kernel/` | 20 | Boot, UART, cooperative tasks, monitor, fatal diagnostic |
| `check.py` | Support | Executes host programs and verifies their behavior |

The starter project used for the module lesson is in the separate `starter/` directory beside the course notes. The labs remain buildable without copying that sibling.

## Optional Concord Discord bot

`concord/ping.c` replies `pong` to a human's exact `!ping` message. Read it after Lesson 19 for an example of callbacks and an external C library. See [[06 Reference/programming-languages/concord/concord-index|Concord reference]] and [upstream examples](https://github.com/cogmasters/concord/tree/master/examples).

From your copied `labs/` workspace, build the dependency beside it:

```sh
# NixOS development environment:
nix-shell -p gcc gnumake git curl
git clone https://github.com/cogmasters/concord.git ../concord
make -C ../concord
make concord CONCORD_DIR=../concord
```

This optional target uses the source checkout's static library and headers; it requires no system-wide Concord installation. Normal `make` and `make test` do not build or connect this bot.

Verified 2026-11-12 against Concord revision `fb0f834`: compiled with the lab's C99 warning flags and `-Werror`; missing-token startup rejects execution. Live Discord behavior has not been tested.

Create a Discord bot in the Developer Portal, enable its **Message Content Intent**, and invite it to a test server with View Channel and Send Messages permissions. In Bash or Zsh, enter the token without putting it in source or shell history:

```sh
read -r -s DISCORD_BOT_TOKEN
export DISCORD_BOT_TOKEN
./build/concord-ping
unset DISCORD_BOT_TOKEN
```

After entering the token, press Enter. Send `!ping` in a channel the bot can access; expect `pong`. Other text and bot messages are ignored. Stop with Ctrl-C. Do not commit tokens. The example submits replies asynchronously without a completion callback; use Concord's return callbacks as a follow-up exercise to report REST failures.

## Kernel requirements and commands

Add Clang with RISC-V support, LLD, and `qemu-system-riscv64`:

```sh
# Run from labs/, where shell.nix is supplied:
nix-shell
make kernel
make kernel-test
make -C kernel run
```

This target is QEMU `virt`, one RV64 hart, 128 MiB RAM, `-bios none`, M-mode, integer `lp64` ABI. The build uses Clang and LLD directly. The supplied `shell.nix` sets `CLANG` to the unwrapped compiler so the host Nix wrapper cannot inject incompatible target flags. Its nixpkgs source is not pinned; record or pin your input for repeatable tool versions. It uses no target libc, heap, OS, timer interrupt, or network. The shared monitor source is compiled for both the Linux host and this target.

The kernel checks boot a guest, wait for monitor readiness, verify both cooperative tasks yielded, execute commands, and terminate that guest. A second guest triggers a breakpoint and verifies fatal cause reporting. A timeout fails the test rather than leaving it waiting forever. Interactive `quit` halts the guest; Ctrl-A then X closes the interactive QEMU process.

## What the checks establish

Host checks cover expected beginner outputs, numeric rejection, a binary sample file, missing file failure, ring boundaries/order, vector allocation failure and growth, shared-library loading, a large pipeline, parent directory changes, failed exec, syntax rejection, line overflow recovery, embedded zero rejection, monitor CRLF/backspace, and monitor limits.

The checks do not prove general absence of bugs, provide physical-board validation, or implement the advanced OS features in Lesson 21. Kernel source intentionally contains target-specific assembly, MMIO, alignment attributes, and pointer/address conversions; portable modules are compiled separately as C99.

## Related

- [[06 Reference/programming-languages/c99/c99-index|Course index]]
- [[06 Reference/programming-languages/c99/troubleshooting|Troubleshooting]]
- [[06 Reference/programming-languages/c99/lessons/20-kernel-project|Kernel walkthrough]]
- [[06 Reference/programming-languages/c99/verification|Verification record and tested limits]]
