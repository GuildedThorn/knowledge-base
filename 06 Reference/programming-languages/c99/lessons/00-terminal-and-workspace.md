---
summary: Learn the terminal, files, editor, compiler environment, and repeatable build loop before writing C.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 00 — Your Workspace and Terminal

## Before starting

No programming knowledge is required. You need a Linux terminal and permission to create files in your home directory. A terminal accepts shell commands; your shell starts programs. The shell language and C are different languages.

Read one section, perform it, and check its result before continuing. A code block labeled `sh` contains terminal commands. A block labeled `c` contains source to put in a file. Do not paste C source directly at the terminal prompt. The prompt itself (`$`, `%`, or a decorated host name) is not part of a command.

## Find your location

```sh
pwd
ls
mkdir -p ~/Development/c99-course
cd ~/Development/c99-course
pwd
```

`pwd` prints the current directory. `ls` lists its entries. `mkdir -p` creates directories, including missing parents. `cd` changes this shell's current directory. The final output should end in `/Development/c99-course`; the beginning depends on your username.

`~` means your home directory. `/` starts an absolute path; `main.c` is a relative path from your current directory. `.` means here and `..` means the parent. Linux distinguishes `Main.c` and `main.c`. Quote paths containing spaces: `cd "my project"`.

## Enter the tools environment

On NixOS:

```sh
nix-shell -p gcc gnumake gdb binutils git python3
```

Wait for a new prompt, then run `cc --version` and `make --version`. This temporary shell gives you development tools; it does not change C source. Opening another terminal does not automatically enter the same environment. `exit` leaves the temporary shell. Distribution alternatives are in [[06 Reference/programming-languages/c99/linux-project-setup|Linux project setup]].

Use an editor you already know. If you have no editor preference, `nix-shell -p nano gcc gnumake gdb binutils git python3` adds Nano. Run `nano hello.c`, type the source in the next lesson, save with Ctrl-O then Enter, and leave with Ctrl-X. Saving the file is required before compiling; an unsaved editor buffer is invisible to the compiler.

## Copy the course projects

The vault contains `06 Reference/programming-languages/c99/labs/`. Copy that directory into your workspace using your file manager, or from the vault root:

```sh
cp -R '06 Reference/programming-languages/c99/labs' ~/Development/c99-course/labs
cd ~/Development/c99-course/labs
ls
```

Copy once to a destination that does not already contain `labs`; otherwise `cp` may nest another copy. You should see `Makefile`, `beginner`, `library`, `shell`, `monitor`, `kernel`, and the check script. Keep your experiments in this copy.

## The repeatable loop

Edit → save → compile → read diagnostics → run → compare with your prediction. A successful compile normally prints nothing. Compiler diagnostics usually name `file:line:column`; fix the first error before chasing later messages.

Ctrl-C interrupts a running terminal program. It does not undo saved source changes. If you see a continuation prompt after an unmatched quote, Ctrl-C cancels that incomplete shell command.

## Exercises

**00A.** Create `practice`, enter it, and print your location. Return to its parent. Do not delete anything.

**00B.** Explain why changing a file in the vault would not change your copied project. Hint: compare two copies of a text file.

## Ready to continue when

You can find a file, save it, enter the compiler environment, and explain which directory a command uses. Solutions: [[06 Reference/programming-languages/c99/solutions|00A–00B]].

Next: [[06 Reference/programming-languages/c99/lessons/01-first-program|Lesson 01]]. Course: [[06 Reference/programming-languages/c99/c99-index|index]].
