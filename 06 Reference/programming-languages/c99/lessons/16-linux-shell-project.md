---
summary: Understand and build a complete small Linux shell with parent builtins, external programs, and a two-command pipeline.
status: active
tags: [reference, programming, c99, lesson, shell]
private: false
---

# Lesson 16 — Worked Project: A Linux Shell

## Before starting

You know pointer arrays, strings, function boundaries, and cleanup. This lesson adds Linux/POSIX APIs. They are facilities supplied by the OS, not functions required by ISO C99. Read the process example in [[06 Reference/programming-languages/c99/linux-systems-and-shell|Linux system programming]] once before tracing the full project.

## Define the language before implementing it

`labs/shell/minish.c` supports words separated by spaces/tabs, external commands, `help`, `cd PATH`, `exit`, and one two-command pipeline. Quotes, escaping, variable expansion, redirection, background execution, and job control are rejected or unsupported. It is an educational command language, not a replacement for Bash or a POSIX-compatible shell.

Its maximum input line is 255 bytes; its token array has space for 31 tokens and the null sentinel. An overlong or invalid line is drained through its ending and never executed partially. An unterminated final line at EOF is accepted if it otherwise fits.

## Read the code in this order

1. **`read_line`:** `getchar` obtains bytes. A rejection flag persists to the end of the line. This prevents an overlong command from becoming two commands.
2. **`tokenize`:** word pointers refer into the writable line buffer. Inserting zero bytes separates words without allocating. A pipe is stored as its own token, including when adjacent to a word.
3. **Main parser:** identifies at most one pipe and rejects missing left/right commands. It terminates the left `argv` by replacing the pipe token with `NULL`.
4. **Built-ins:** `cd` runs in the parent; changing a child's directory cannot change the parent. `exit` returns the last command status.
5. **`run`:** starts one child or two children and closes resources.
6. **`wait_for`:** retries interruption, reaps the child, and decodes status macros.

## What fork and exec do

`fork` returns a child PID in the parent, zero in the child, or -1 on failure. Both processes continue after the call. `execvp` replaces the child with the selected program and searches PATH; successful exec does not return. On failure, the child reports and calls `_exit(127)`.

Each process has its own descriptor table. Descriptors 0, 1, and 2 conventionally mean standard input, output, and error. This example assumes those descriptors are already open, as in a normal terminal invocation. `dup2` connects an existing pipe end to one of those conventional descriptor numbers.

## Why pipelines need two running children

```text
first child's stdout → pipe buffer → second child's stdin
```

The pipe has finite capacity. If the parent waits for the writer before starting the reader, a large writer fills the pipe and blocks forever. The supplied code starts both before waiting. Each child closes both original pipe descriptors after duplicating its needed one. The parent also closes both. A stray open write end can prevent the reader seeing EOF.

If the second fork fails, the code closes the parent's descriptors, terminates/reaps the first child, and reports failure. It does not leave an indefinitely blocked pipeline behind.

## Run and check

```sh
make build/minish
./build/minish
```

At its prompt enter `help`, `cd /`, `pwd`, `printf hello|wc -c`, and `exit`. The pipeline prints 5, possibly with surrounding spaces from the local `wc`. The check suite also sends 20,000 lines through a pipe to catch the launch-before-waiting issue.

This shell intentionally has no job control or Ctrl-C policy; Ctrl-C may terminate the shell along with a foreground child. Implement process groups and terminal ownership only after understanding the additional signal/terminal chapter in the reference. Do not describe a missing feature as implemented.

## Exercises

**16A.** Explain what would happen if the parent kept its pipe write end open while waiting for `wc` to finish.

**16B.** Add a `status` built-in that prints the previous status without accidentally overwriting it before printing. Hint: decide the state update order.

## Ready to continue when

You can trace every process and pipe end, demonstrate recovery after rejected input, and explain why `cd` belongs in the parent. Solutions: [[06 Reference/programming-languages/c99/solutions|16A–16B]].

Previous: [[06 Reference/programming-languages/c99/lessons/15-library-project|15]]. Next: [[06 Reference/programming-languages/c99/lessons/17-bits-and-machine-model|17]].
