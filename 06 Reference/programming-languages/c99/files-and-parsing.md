---
summary: Build robust C99 file utilities and parsers with bounded input and explicit error handling.
status: active
tags: [reference, programming, c99, parsing]
private: false
---

# Files, Error Handling, and Parsing

## Standard streams first

Learn `FILE *`, `fopen`, `fclose`, `fgets`, `fread`, `fwrite`, `fprintf`, `feof`, and `ferror`. `stdin`, `stdout`, and `stderr` are streams. A failed operation drives the loop; EOF is not predicted with `while (!feof(file))`.

```c
#include <stdio.h>

int main(void)
{
    unsigned char buffer[256];
    size_t n;
    while ((n = fread(buffer, 1, sizeof buffer, stdin)) != 0) {
        if (fwrite(buffer, 1, n, stdout) != n) {
            fputs("write failed\n", stderr);
            return 1;
        }
    }
    if (ferror(stdin) || fflush(stdout) == EOF) {
        fputs("stream failed\n", stderr);
        return 1;
    }
    return 0;
}
```

This is a minimal binary-safe stream copier, not a full `cp` implementation. Exercise it with empty input, text, zero bytes, and an output destination that fails. For explicitly opened output files, also check `fclose`: buffered writes may fail late.

## Parse numbers deliberately

Use `strtol` rather than `atoi`: clear `errno`, inspect the end pointer, reject no conversion, check `ERANGE`, check the destination type's limits, and decide whether whitespace or trailing characters are allowed. The starter project's `number_parse` shows a strict policy. `strtol` accepts leading whitespace by default; reject it separately if your grammar forbids it.

When using `fgets`, detect a missing newline. It can mean an overlong line or a final unterminated line; define both cases. Never silently execute a truncated shell command. Do not use `gets`, unbounded `%s`, or user input as a `printf` format string.

## Parser progression

1. Read `key=value` lines with fixed limits.
2. Trim permitted whitespace; skip comments under an explicit grammar.
3. Return an error with line number for malformed input.
4. Define duplicate-key behavior and unknown-key behavior.
5. Separate tokenization, syntax, and semantic validation.
6. Keep parsing independent of file access so byte arrays can be tested directly.

Build a tiny lexer for command words, quoted strings, and separators before attempting shell grammar. Track whether characters are quoted; whitespace splitting alone cannot implement quoting.

## Error policy

Library code returns status and preserves documented invariants; applications decide how to report or exit. Use `errno` only where an API documents it. Save it before cleanup if cleanup could change it. A single cleanup label can simplify releasing several acquired resources; initialize ownership variables and release only resources actually acquired.

## Completion gate

Build `hexdump-lite` and a configuration reader. Test empty files, very long lines, missing final newline, overflow, duplicate keys, invalid bytes, and read/write failure. Never serialize a struct directly as a portable file format: define byte order, field widths, and versioning.

## Sources

- [C99 draft N1256](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf), sections 7.19 and 7.20.1.
- [[06 Reference/programming-languages/c99/builds-and-libraries|Next: builds and libraries]]
- [[06 Reference/programming-languages/c99/c99-index|Course index]]
