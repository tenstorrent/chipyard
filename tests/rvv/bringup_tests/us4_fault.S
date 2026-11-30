.section .text
.globl _start
.option norvc
_start:
    .include "us_common.inc"
    US_PROLOGUE
    la      t0, trap_vector2
    csrw    mtvec, t0
    la      s4, src
    la      s5, dst
    li      s0, 8
1:
    li      a0, 64
    vsetvli a1, a0, e32, m8, ta, ma
    vle32.v v8, (s4)
    vse32.v v8, (s5)          # older long store (LMUL8)
    li      t1, 0x40          # unmapped
    vse32.v v8, (t1)          # younger store faults
    j       fail              # must not reach
after_trap:
    csrr    t2, mcause
    li      t3, 7
    bne     t2, t3, fail
    fence
    lw      t2, 0(s4)
    lw      t3, 0(s5)
    bne     t2, t3, fail
    lw      t2, 252(s4)
    lw      t3, 252(s5)
    bne     t2, t3, fail
    addi    s5, s5, 256
    addi    s0, s0, -1
    bnez    s0, 1b
    j       pass
.align 2
trap_vector2:
    j       after_trap
    US_EPILOGUE
    US_DATA
