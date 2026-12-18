.section .text
.globl _start
.option norvc
_start:
    .include "us_common.inc"
    US_PROLOGUE
    la      t0, src
    la      t1, dst
    la      s3, poison
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vle32.v v1, (t0)
    vmv.v.i v2, -1
    li      s0, 120
    li      s1, 0x1d872b41
    li      s2, 0
1:
    slli    t3, s1, 13
    xor     s1, s1, t3
    srli    t3, s1, 7
    xor     s1, s1, t3
    slli    t3, s1, 17
    xor     s1, s1, t3
    vse32.v v1, (t1)
    andi    t3, s1, 1
    # taken (odd): skip poison stores; data-dependent, hard to predict
    bnez    t3, 2f
    vse32.v v2, (s3)
    addi    t4, s3, 32
    vse32.v v2, (t4)
    addi    s2, s2, 1
    j       3f
2:
    # not-taken-path alt: store to dst+32 real
    addi    t4, t1, 32
    vse32.v v1, (t4)
3:
    # dependent branch chain with stores in shadow (shadow only reached on odd-ness rarely)
    andi    t3, s1, 6
    bnez    t3, 4f
    vse32.v v2, (t1)       # overwrite real data with -1 (architecturally executes when bits 1,2 zero)
    vse32.v v1, (t1)       # restore
4:
    addi    t1, t1, 64
    addi    s0, s0, -1
    bnez    s0, 1b
    # check poison: written only if even path (s2 times) -> must be -1 words
    lw      t2, 0(s3)
    li      t3, -1
    beqz    s2, 5f
    bne     t2, t3, fail
5:
    # check real data: every 64B block holds v1 in first 32B
    la      t1, dst
    la      t0, src
    li      s0, 120
6:
    lw      t2, 0(t0)
    lw      t3, 0(t1)
    bne     t2, t3, fail
    lw      t2, 28(t0)
    lw      t3, 28(t1)
    bne     t2, t3, fail
    addi    t1, t1, 64
    addi    s0, s0, -1
    bnez    s0, 6b
    j       pass
    US_EPILOGUE
    US_DATA
