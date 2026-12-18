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
    li      s0, 40
1:
    # same address store then vector load then store elsewhere
    vse32.v v1, (t1)
    vle32.v v3, (t1)
    addi    t3, t1, 64
    vse32.v v3, (t3)
    # overlapping partial: store v2 at +16, load at +0 (half old, half new)
    addi    t3, t1, 16
    vse32.v v2, (t3)
    vle32.v v4, (t1)
    addi    t3, t1, 128
    vse32.v v4, (t3)
    # scalar load of freshly stored data, dependent check
    lw      t4, 16(t1)
    lw      t5, 32(t0)
    bne     t4, t5, fail
    lw      t4, 12(t1)
    lw      t5, 12(t0)
    bne     t4, t5, fail
    lw      t4, 128+16(t1)
    lw      t5, 32(t0)
    bne     t4, t5, fail
    lw      t4, 128+4(t1)
    lw      t5, 4(t0)
    bne     t4, t5, fail
    lw      t4, 64+28(t1)
    lw      t5, 28(t0)
    bne     t4, t5, fail
    # vector load of scalar-stored data
    li      t6, 0x5a5a5a5a
    sw      t6, 192+8(t1)
    sw      t6, 192+12(t1)
    addi    t6, t1, 192
    vle32.v v5, (t6)
    vmv.x.s a2, v5
    lw      a3, 192(t1)
    bne     a2, a3, fail
    addi    t1, t1, 256
    addi    s0, s0, -1
    bnez    s0, 1b
    j       pass
    US_EPILOGUE
    US_DATA
