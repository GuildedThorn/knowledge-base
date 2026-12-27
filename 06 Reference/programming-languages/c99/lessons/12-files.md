---
summary: Open and close files, distinguish EOF from errors, and understand binary bytes, argv, and buffered output.
status: active
tags: [reference, programming, c99, lesson]
private: false
---

# Lesson 12 — Files and Resource Lifetimes

## Before starting

You know pointers, loops, and error checking. Files introduce another owned resource: a stream you must close. A `FILE *` is a pointer to a library-managed stream, not a pointer to the entire file contents.

## Supply a path to main

In `labs/beginner/files.c`, `main(int argc, char *argv[])` receives command-line arguments. `argc` counts them; `argv` contains string pointers, followed by a null pointer. In the normal invocation here, `argv[0]` names the program and `argv[1]` is the provided path. Check `argc` before accessing an optional argument.

```sh
make build/files
printf 'abc\n' > sample.txt
./build/files sample.txt
```

Expected: `bytes=4`. `>` is shell redirection: it writes the first command's output to a file, replacing that file's existing content. Use a new sample path for experiments.

## Walk the resource lifecycle

`fopen(path, "rb")` opens for binary reading and returns `NULL` on failure. `perror("fopen")` writes the label and the current error explanation when this API has failed.

`fgetc` returns either a byte converted to `int` or `EOF`. Store the result in `int`, not `char`, so a valid byte cannot be confused with the EOF indicator. The loop attempts a read first and tests its result. `while (!feof(file))` asks about a past read condition and is not the correct way to predict whether the next read succeeds.

After the loop, `ferror(file)` distinguishes an I/O failure from ordinary end of input. `fclose` releases the stream; after calling it the pointer no longer refers to an open stream. The example preserves an earlier read error while also checking close failure.

This demonstration assumes a small file whose byte count fits `unsigned long`; extend the counter policy before treating it as an arbitrary-size file utility.

## Output may fail later

Standard I/O can buffer writes in memory. A successful `fprintf` may not mean bytes reached the final device. Check `fflush` or `fclose` when output correctness matters. Keep error messages on `stderr` so they do not corrupt binary or machine-readable output on `stdout`.

## Practice project

Write a binary-safe stream copier using the complete example in [[06 Reference/programming-languages/c99/files-and-parsing|files and parsing]]. Trace why `fread` returns a count and why a shorter final block is still valid data. Then add file paths and one cleanup path that closes all successfully opened streams.

## Exercises

**12A.** Run the byte counter on an empty file and a nonexistent path. Predict output and status separately.

**12B.** Explain why a counter loop using `char byte = fgetc(file);` is wrong even if it works for ordinary letters.

## Ready to continue when

Every acquired resource has a cleanup path and EOF is distinct from failure. Solutions: [[06 Reference/programming-languages/c99/solutions|12A–12B]].

Previous: [[06 Reference/programming-languages/c99/lessons/11-allocation|11]]. Next: [[06 Reference/programming-languages/c99/lessons/13-modules-and-builds|13]].
