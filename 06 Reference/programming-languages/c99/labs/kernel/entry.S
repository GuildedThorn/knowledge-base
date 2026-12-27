    .section .text.entry
    .globl _start
    .align 2
_start:
    /* Only hart 0 participates. Interrupts stay disabled throughout this lab. */
    csrr t0, mhartid
    bnez t0, .Lhalt
    csrw mie, zero
    li t0, 8
    csrc mstatus, t0
    la sp, __stack_top
    la t0, __bss_start
    la t1, __bss_end
.Lclear:
    bgeu t0, t1, .Lready
    sd zero, 0(t0)
    addi t0, t0, 8
    j .Lclear
.Lready:
    la t0, trap_entry
    csrw mtvec, t0
    call kernel_main
.Lhalt:
    wfi
    j .Lhalt

    /* Fatal diagnostics only: no resumable trap frame and no interrupt support.
     * This requires a valid, aligned current stack with room for the C handler.
     */
    .align 2
trap_entry:
    addi sp, sp, -16
    sd ra, 0(sp)
    csrr a0, mcause
    csrr a1, mepc
    csrr a2, mtval
    call trap_report
    j .Lhalt
