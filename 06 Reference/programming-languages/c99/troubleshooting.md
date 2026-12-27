---
summary: Diagnose common beginner C, build, shell, and QEMU problems with targeted checks and recovery steps.
status: active
tags: [reference, programming, c99, troubleshooting]
private: false
---

# C99 Course — Troubleshooting

## Find the failing stage first

| Symptom | Likely stage | First check |
|---|---|---|
| `cc: command not found` | Environment | Re-enter the tools shell in this terminal |
| Source file not found | Path | `pwd`, then `ls`; check spelling and case |
| `expected ';'` | Source translation | Read the first diagnostic and the previous source line |
| Implicit function declaration | Missing/wrong declaration | Include the proper header; check the function spelling |
| Undefined reference | Linking | Include the implementation object/library in the final link |
| Multiple definition | Linking | Check for repeated external definitions in headers |
| `Permission denied` running source | Invocation | Compile `.c` source, then run the resulting executable |
| Old output after edits | Build workflow | Save the edited file and confirm compilation succeeded |
| Make `missing separator` | Recipe syntax | Use an actual tab before a recipe command |
| Make ignores changed flags | Dependency model | Use a separate build directory or force rebuilding with `-B` |
| Segmentation fault | Runtime | Reproduce with GDB/sanitizers and inspect the first invalid access |
| “Works” only without optimization | Runtime/assumptions | Investigate undefined behavior and lifetime; do not blame optimization first |
| Shared library not found | Runtime loader | Inspect `readelf -d`; confirm the library is beside the lab consumer |
| Pipeline hangs | Process/descriptor lifecycle | Ensure both children start before waiting and every unused pipe end closes |
| QEMU blank output | Boot/console | Inspect target, ELF entry/load segments, startup, then UART |

## Compiler errors can cascade

One missing brace can produce many later messages. Fix the first error, save, and rebuild before changing unrelated lines. A diagnostic naming a header can still result from a bad declaration or macro in your own source.

Warnings often expose real problems: incorrect format strings, signedness conversions, uninitialized objects, or declarations. The labs use `-Werror` to keep known examples warning-free; your first experimental compile can use warnings without `-Werror` while you learn their meaning. Do not suppress a warning you cannot explain.

On hardened Nix toolchains, `-O0` may trigger a warning about fortified library checks requiring optimization. The course uses `-Og` for host debugging. Do not globally disable hardening to hide an unrelated source problem.

## Read expected output precisely

Output and exit status are separate. `stderr` contains diagnostics; `stdout` contains normal results. If a test fails, capture all three. `wc` may pad a number with spaces, so the shell project's checks compare the numeric text after trimming whitespace. Addresses and exact OS error wording can vary.

## EOF and terminal behavior

On a typical Linux terminal, Ctrl-D on an empty line supplies end-of-input. It is not a character your parser reads as a normal byte. Ctrl-C sends a signal to the foreground process group; the teaching shell does not implement full signal/job control. The monitor host project exits normally on EOF; an unfinished line is intentionally not dispatched.

The kernel's UART adapter does not echo your keystrokes. Type a complete command and Enter, then inspect command output. `quit` halts the guest rather than closing the QEMU host process. Use Ctrl-A then X with the interactive `-nographic` Make target.

## Cross-toolchain problems

The compiler executable's host and its output target are different facts. `clang --version` alone is not proof your output is RV64; inspect `readelf -h kernel/build/kernel.elf`. The kernel Makefile invokes a bare-metal Clang target and LLD directly to avoid accidentally linking Linux startup or libc.

On NixOS, enter the supplied `labs/shell.nix` environment with `nix-shell` from `labs/`. It exports `CLANG` as the raw compiler path. If you see an unsupported host hardening flag such as `-fzero-call-used-regs=used-gpr` during an RV64 compile, check whether a native Nix compiler wrapper was used instead. Fix the target tool selection rather than changing application logic.

If GDB cannot identify RISC-V, use a debugger configured for that target. If disassembly is unsupported by desktop binutils, use `llvm-objdump` from an LLVM tools package or RISC-V binutils. These are tool capabilities, not defects in your source.

## When you get stuck

Write down the exact command, full first diagnostic, source file/line, expected behavior, actual behavior, and the smallest input that reproduces it. Reduce the example before changing multiple components. Return to the prerequisite lesson if you cannot explain a type or lifetime in the failing line.

## Related

- [[06 Reference/programming-languages/c99/c99-index|Course index]]
- [[06 Reference/programming-languages/c99/testing-and-debugging|Debugging reference]]
- [[06 Reference/programming-languages/c99/solutions|Exercise solutions]]
