#include "command.h"
#include <stddef.h>
#include <stdint.h>

/* QEMU virt teaching profile only. Real boards require their own drivers. */
#define UART ((volatile unsigned char *)(uintptr_t)0x10000000)

static void put_byte(unsigned char byte)
{
    while ((UART[5] & 0x20u) == 0) {
    }
    UART[0] = byte;
}

static void write_uart(void *user, const char *text)
{
    (void)user;
    while (*text != '\0') {
        put_byte((unsigned char)*text++);
    }
}

static void hex(uint64_t value)
{
    static const char digits[] = "0123456789abcdef";
    write_uart(NULL, "0x");
    for (int shift = 60; shift >= 0; shift -= 4) {
        put_byte((unsigned char)digits[(value >> shift) & 15u]);
    }
}

/* Freestanding compiler support, kept small and byte-oriented. */
void *memset(void *destination, int value, size_t count)
{
    unsigned char *out = destination;
    for (size_t i = 0; i < count; ++i) {
        out[i] = (unsigned char)value;
    }
    return destination;
}

void *memcpy(void *destination, const void *source, size_t count)
{
    unsigned char *out = destination;
    const unsigned char *in = source;
    for (size_t i = 0; i < count; ++i) {
        out[i] = in[i];
    }
    return destination;
}

void trap_report(uint64_t cause, uint64_t pc, uint64_t value)
{
    write_uart(NULL, "TRAP cause="); hex(cause);
    write_uart(NULL, " pc="); hex(pc);
    write_uart(NULL, " value="); hex(value);
    write_uart(NULL, "\nHALTED\n");
    for (;;) {
        __asm__ volatile ("wfi");
    }
}

struct context {
    uint64_t ra;
    uint64_t sp;
    uint64_t saved[12];
};

extern void context_switch(struct context *old, const struct context *next);
static struct context scheduler;
static struct context tasks[2];
/* Attribute and pointer/integer conversions here are target-specific. */
static unsigned char stacks[2][4096] __attribute__((aligned(16)));
static unsigned current;
static unsigned long work[2];

static void worker(void)
{
    for (;;) {
        ++work[current];
        context_switch(&tasks[current], &scheduler);
    }
}

void kernel_main(void)
{
    struct monitor monitor;
    struct console console = { write_uart, NULL };
    write_uart(NULL, "C99 teaching kernel: RV64 M-mode, cooperative\n");
    for (unsigned i = 0; i < 2; ++i) {
        tasks[i].ra = (uint64_t)(uintptr_t)worker;
        tasks[i].sp = (uint64_t)(uintptr_t)&stacks[i][sizeof stacks[i]];
    }
    for (unsigned round = 0; round < 3; ++round) {
        for (current = 0; current < 2; ++current) {
            context_switch(&scheduler, &tasks[current]);
        }
    }
    if (work[0] != 3 || work[1] != 3) {
        write_uart(NULL, "scheduler FAILED\n");
        for (;;) {
        }
    }
    write_uart(NULL, "scheduler: two stacks, three yields each\n");
    write_uart(NULL, "monitor ready; Ctrl-A X exits QEMU\n");
    monitor_init(&monitor, console);
    for (;;) {
        for (current = 0; current < 2; ++current) {
            context_switch(&scheduler, &tasks[current]);
        }
        if ((UART[5] & 1u) != 0) {
            unsigned char byte = UART[0];
            /* Ctrl-] deliberately triggers a breakpoint for the trap lab. */
            if (byte == 29) {
                __asm__ volatile ("ebreak");
            }
            if (monitor_feed(&monitor, byte)) {
                write_uart(NULL, "HALTED\n");
                for (;;) {
                    __asm__ volatile ("wfi");
                }
            }
        }
    }
}
