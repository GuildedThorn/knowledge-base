---
summary: Verification record for the C99 course's host examples, documentation, library tests, shell, and QEMU kernel.
status: active
tags: [reference, programming, c99, verification]
private: false
---

# C99 Course — Verification Record

## Tested scope

Validated on 2026-11-10 using a Linux/Nix host, GCC 16.2.0, Clang 21.1.8, Python 3.14.8, and QEMU 11.1.2. These are observed tool versions, not minimum requirements or a pinned dependency set.

| Check | Result and scope |
|---|---|
| Host debug build | C99 programs compile with `-Wall -Wextra -Wpedantic -Werror` |
| Host behavioral checks | Beginner outputs, numeric errors, binary byte counting, library behavior, process/pipe behavior, monitor framing |
| ASan/UBSan build | Same hosted behavioral checks pass with memory/undefined-behavior instrumentation |
| Optimized build | Same hosted checks pass at `-O2` |
| Static/shared library | Separate ring consumers print the expected byte order; local dynamic loading works |
| Dynamic vector | Deterministic allocation failure preserves state; checked growth and cleanup pass |
| Large pipeline | 20,000 lines traverse the shell pipeline without the launch/wait deadlock |
| Rejected input | Shell/monitor discard invalid lines and recover for the next command |
| RV64 build | Unwrapped Clang and LLD produce a freestanding ELF using the supplied Nix shell |
| QEMU normal boot | Banner, two cooperative task stacks, repeated yields, monitor help/echo/version/quit |
| QEMU fatal exception | Deliberate breakpoint reports machine trap cause 3 and halts |
| Documentation checks | Lesson numbering, exercise/solution coverage, metadata, internal links, complete C examples |

## Reproduce the checks

From the vault root, enter the tools environment and run:

```sh
nix-shell '06 Reference/programming-languages/c99/labs/shell.nix'
python3 '06 Reference/programming-languages/c99/verify-course.py'
cd '06 Reference/programming-languages/c99/labs'
make test
make sanitize
make release
make kernel-test
```

From an independent labs copy, `nix-shell` in that directory provides the same environment definition, then run the Make targets. Documentation verification depends on the surrounding vault and is separate from the portable lab copy.

The native Nix Clang wrapper initially injected an unsupported host hardening flag during cross compilation. The supplied shell now explicitly selects `llvmPackages.clang-unwrapped`; the successful kernel test uses that configuration.

## Limits of this evidence

This verifies the supplied examples on the recorded host/emulator setup and the paths exercised by tests. Physical microcontrollers, alternative distributions/tool versions, the full Buildroot image workflow, timer preemption, user mode, filesystems, and executable loading were not validated by these checks. The latter kernel features are documented as further projects rather than represented as implemented.

The course can start from zero C knowledge, but understanding and independent practice remain necessary. Checkpoints deliberately ask for explanations and modifications rather than treating passing tests as proof of mastery.

## Related

- [[06 Reference/programming-languages/c99/labs/README|Lab instructions]]
- [[06 Reference/programming-languages/c99/checkpoints-and-study-log|Learning checkpoints]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
