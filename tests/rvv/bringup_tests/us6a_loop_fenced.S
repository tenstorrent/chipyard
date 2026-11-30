.section .text
.globl _start
.option norvc
_start:
    .include "us_common.inc"
    US_PROLOGUE
    la      s4, src
    la      s5, dst
    li      s0, 20
1:
    li      a0, 100
    vsetvli a1, a0, e8, m1, ta, ma
    vle8.v  v8, (s4)
    vse8.v  v8, (s5)
    addi    t1, s5, 100
    vse8.v  v8, (t1)
    li      a0, 50
    vsetvli a1, a0, e16, m2, ta, ma
    vle16.v v8, (s4)
    addi    t1, s5, 256
    vse16.v v8, (t1)
    addi    t1, s5, 358
    vse16.v v8, (t1)
    li      a0, 40
    vsetvli a1, a0, e32, m4, ta, ma
    vle32.v v8, (s4)
    addi    t1, s5, 512
    vse32.v v8, (t1)
    addi    t1, s5, 700
    vse32.v v8, (t1)
    li      a0, 64
    vsetvli a1, a0, e64, m8, ta, ma
    vle64.v v8, (s4)
    addi    t1, s5, 1024
    vse64.v v8, (t1)
    li      a0, 4
    vsetvli a1, a0, e64, m1, ta, ma
    vle64.v v8, (s4)
    addi    t1, s5, 1600
    vse64.v v8, (t1)
    vse64.v v8, (s5)
    li      a0, 24
    vsetvli a1, a0, e32, m2, ta, ma
    vle32.v v8, (s4)
    addi    t1, s5, 1700
    vse32.v v8, (t1)
    addi    t1, s5, 1800
    vse32.v v8, (t1)
    fence
    # verify a few: e32 m2 vl=24 copy at 1800 vs src
    lw      t2, 0(s4)
    lw      t3, 1800(s5)
    bne     t2, t3, fail
    lw      t2, 60(s4)
    lw      t3, 1860(s5)
    bne     t2, t3, fail
    ld      t2, 8(s4)
    ld      t3, 1608(s5)
    bne     t2, t3, fail
    lw      t2, 0(s4)
    lw      t3, 512(s5)
    bne     t2, t3, fail
    ld      t2, 248(s4)
    ld      t3, 1024+248(s5)
    bne     t2, t3, fail
    addi    s5, s5, 0
    addi    s0, s0, -1
    bnez    s0, 1b
    j       pass
    US_EPILOGUE
    US_DATA
