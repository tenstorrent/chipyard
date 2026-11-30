.section .text
.globl _start
.option norvc
_start:
    .include "us_common.inc"
    US_PROLOGUE
    la      t0, src
    la      t1, dst
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    li      s0, 32
1:
    vse32.v v1, (t1)
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vle32ff.v v2, (t0)
    csrr    a2, vl
    li      a3, 8
    bne     a2, a3, fail
    addi    t2, t1, 32
    vse32.v v2, (t2)
    fence
    vle32ff.v v3, (t2)
    addi    t2, t1, 64
    vse32.v v3, (t2)
    vse32.v v2, (t1)
    fence
    lw      t4, 0(t2)
    lw      t5, 0(t0)
    bne     t4, t5, fail
    lw      t4, 28(t2)
    lw      t5, 28(t0)
    bne     t4, t5, fail
    addi    t0, t0, 32
    addi    t1, t1, 96
    addi    s0, s0, -1
    bnez    s0, 1b
    j       pass
    US_EPILOGUE
    US_DATA
