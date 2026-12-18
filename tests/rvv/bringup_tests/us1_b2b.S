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
    vle32.v v1, (t0)
    addi    t2, t0, 32
    vle32.v v2, (t2)
    addi    t2, t0, 64
    vle32.v v3, (t2)
    # 48 consecutive vse, different addrs, 3 source regs, 32B each (some 16B-misaligned)
    .set off, 0
    .rept 48
    vse32.v v1, (t1)
    addi    t1, t1, 32
    vse32.v v2, (t1)
    addi    t1, t1, 32
    vse32.v v3, (t1)
    addi    t1, t1, 32
    .endr
    # 3 more at unaligned offsets
    addi    t1, t1, 4
    vse32.v v1, (t1)
    addi    t1, t1, 36
    vse32.v v2, (t1)
    fence
    # check: dst[0..] pattern v1,v2,v3 repeating
    la      t1, dst
    li      s0, 48
1:
    la      t0, src
    li      s1, 24
2:
    lw      t2, 0(t0)
    lw      t3, 0(t1)
    bne     t2, t3, fail
    addi    t0, t0, 4
    addi    t1, t1, 4
    addi    s1, s1, -1
    bnez    s1, 2b
    addi    s0, s0, -1
    bnez    s0, 1b
    # unaligned tail: v1 at +4 from end, v2 after
    addi    t1, t1, 4
    la      t0, src
    lw      t2, 0(t0)
    lw      t3, 0(t1)
    bne     t2, t3, fail
    lw      t2, 28(t0)
    lw      t3, 28(t1)
    bne     t2, t3, fail
    addi    t1, t1, 36
    lw      t2, 32(t0)
    lw      t3, 0(t1)
    bne     t2, t3, fail
    j       pass
    US_EPILOGUE
    US_DATA
