---
summary: Learn Linux/POSIX process and descriptor APIs by implementing a staged command shell.
status: active
tags: [reference, programming, c99, linux, shell]
private: false
---

# Linux System Programming and a Shell

## Bridge from C99 to POSIX

These are OS APIs, not ISO C99. Start with `_POSIX_C_SOURCE=200809L` defined before headers, or compile with `-D_POSIX_C_SOURCE=200809L`. Read local manual pages such as `man 2 read`, `man 2 fork`, `man 3 exec`, and `man 2 waitpid`.

Learn file descriptors, `open`/`read`/`write`/`close`, `errno`, `EINTR`, short reads and writes, `pipe`, `dup2`, `fork`, `execvp`, `waitpid`, `chdir`, signals, and terminal control. A descriptor is a process-local handle, distinct from a `FILE *` stream.

## First process exercise

```c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        char *args[] = { "echo", "hello from child", NULL };
        execvp(args[0], args);
        perror("execvp");
        _exit(127);
    }
    int status;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            perror("waitpid");
            return 1;
        }
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
```

This is a single-threaded example. `fork` creates a child; successful `execvp` replaces its image and never returns. `_exit` avoids flushing copied parent stdio buffers after failed exec. Error-reporting constraints after `fork` are stricter in multithreaded programs.

## Shell milestones

1. **Bounded REPL:** prompt, read line, detect overlong input, handle EOF. Prompt only when appropriate for interactive input; flush it.
2. **Built-ins:** `help`, `exit`, `pwd`, `cd`. Execute `cd` in the parent or it cannot change the shell's directory.
3. **External commands:** build a NULL-terminated `argv`, fork, exec, reap, report status. Initially state that quotes and expansion are unsupported.
4. **Tokenizer:** explicit states for unquoted/single-quoted/double-quoted input and escapes; reject unfinished quotes.
5. **Redirection:** open files, `dup2`, then close originals. Validate missing paths and restore descriptors if a parent built-in is redirected.
6. **Pipelines:** launch every stage before waiting; close unused pipe ends in every process. Retaining a writer prevents readers from receiving EOF.
7. **Signals:** define Ctrl-C behavior for shell and children; reap background children. Do minimal signal-handler work and use safe notification patterns.
8. **Job control:** process groups, controlling terminal, `tcsetpgrp`, stopped jobs. Treat this as an advanced separate feature.

Do not claim POSIX shell compatibility until the grammar, expansion rules, redirections, and semantics are implemented. Avoid implementing command execution by handing raw input to `system`; that bypasses your parser and introduces another shell's semantics.

## Test transcript

Check blank input, EOF, a nonexistent command, `cd /`, `pwd`, `printf hello | wc -c` (expect 5), a pipeline larger than pipe capacity, redirection failure, and Ctrl-C during a foreground command. Test quotes only after implementing them. Inspect processes and descriptors to find zombies and leaks.

## More Linux projects

Build a TCP echo server, bounded HTTP request reader, directory walker, event loop with `poll`, and a pthread producer/consumer queue. Check partial I/O and cancellation/lifetime rules. POSIX threads are a platform extension; C99 `volatile` cannot replace mutexes or atomics.

## Sources

- [POSIX.1-2024 specification](https://pubs.opengroup.org/onlinepubs/9799919799/) — consult function and shell definitions.
- [Linux man-pages project](https://www.kernel.org/doc/man-pages/)
- [[06 Reference/engineering/linux-nix-systems/linux-processes-signals-and-exec|Existing process reference]]
- [[06 Reference/programming-languages/c99/embedded-fundamentals|Next: embedded foundations]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
