---
summary: Bridge C to hardware with binary, hexadecimal, unsigned masks, alignment, endianness, and memory regions.
status: active
tags: [reference, programming, c99, lesson, embedded]
private: false
---

# Lesson 17 — Bits and the Machine Model

## Before starting

You understand integer types and memory ownership. You do not need assembly yet. This lesson prepares the vocabulary used by device and boot code.

## Numbers have several written forms

Decimal is base 10; binary base 2; hexadecimal base 16. One hexadecimal digit describes four bits. Decimal 32 is hexadecimal `0x20` and binary `00100000`. In C99 write hexadecimal with `0x`; `0b...` is not a portable C99 literal. Leading zero integer literals are octal, so `010` means decimal 8, not 10.

Bits are numbered from zero at the least significant position. In an 8-bit value, bit 5 has weight 32. `1u << 5` constructs an unsigned mask for it.

| Operation | Expression | Meaning |
|---|---|---|
| Test bit | `(value & mask) != 0` | At least one selected bit is set |
| Set bits | `value | mask` | Selected bits become one |
| Clear bits | `value & ~mask` | Selected bits become zero |
| Toggle bits | `value ^ mask` | Selected bits invert |
| Shift | `value >> count` | Move bits right under the type's rules |

Use unsigned types for bit manipulation. Shift counts must be nonnegative and less than the promoted operand's width. Do not rely on signed left-shift overflow or right-shift behavior for negative signed values.

## A small complete experiment

```c
#include <stdio.h>

int main(void)
{
    unsigned flags = 0;
    unsigned ready = 1u << 5;
    flags |= ready;
    printf("flags=0x%x ready=%d\n", flags, (flags & ready) != 0);
    flags &= ~ready;
    printf("flags=0x%x\n", flags);
    return 0;
}
```

Expected: `flags=0x20 ready=1`, then `flags=0x0`. `%x` formats an unsigned integer in hexadecimal.

## Bytes, alignment, and byte order

C defines `sizeof(char) == 1`, but a C byte is not universally guaranteed to contain eight bits. `<limits.h>` defines `CHAR_BIT`. The course's RISC-V/QEMU target uses eight-bit bytes and 64-bit address registers; that is a target choice.

Alignment constrains where objects of a type may be placed. A cast from a byte pointer does not magically make a misaligned address valid for a wider type. Endianness describes the order of bytes in a multi-byte value. To decode two little-endian bytes portably, combine their numeric values, for example `(unsigned)bytes[0] | ((unsigned)bytes[1] << 8)` on a platform where that unsigned width suffices.

## How program storage is grouped

ELF is a common executable/object format. Typical named sections include `.text` for instructions, `.rodata` for read-only data, `.data` for initialized writable data, and `.bss` for zero-initialized storage. These are toolchain conventions, not ISO C keywords. A linker script assigns their addresses.

A stack holds call-related state and automatic storage under the target implementation. Allocated storage uses a runtime allocator; a machine does not provide a magical C heap automatically. Firmware startup must establish the environment before C code can rely on it.

## Exercises

**17A.** Starting with `0x12`, set bit 5 and then clear bit 1. Predict the two hexadecimal results.

**17B.** Decode bytes `{ 0x34, 0x12 }` as a little-endian unsigned 16-bit quantity. Explain why a pointer cast is unnecessary.

## Ready to continue when

You can explain a bit mask and identify the target assumptions behind a memory access. Solutions: [[06 Reference/programming-languages/c99/solutions|17A–17B]].

Previous: [[06 Reference/programming-languages/c99/lessons/16-linux-shell-project|16]]. Next: [[06 Reference/programming-languages/c99/lessons/18-assembly-and-abi|18]].
