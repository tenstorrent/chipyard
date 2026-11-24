.section .text
.globl _start
.option norvc
_start:
    .include "sr_common.inc"
    SR_PROLOGUE
    la      t0, src_i
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vle32.v v8, (t0)
    vle32.v v9, (t0)
    li      s0, 64
    li      s1, 0x1d872b41
    li      s2, 0
1:
    slli    t3, s1, 13
    xor     s1, s1, t3
    srli    t3, s1, 7
    xor     s1, s1, t3
    slli    t3, s1, 17
    xor     s1, s1, t3
    vadd.vv v10, v8, v9
    vadd.vv v11, v10, v10
    vmv.x.s a0, v11
    andi    t3, s1, 1
    bnez    t3, 2f
    vadd.vv v12, v11, v10
    vadd.vv v13, v12, v12
    vadd.vv v8, v13, v12
    vadd.vv v9, v8, v8
    j       3f
2:
    vadd.vv v12, v10, v10
    vsub.vv v9, v12, v11
    vadd.vv v8, v9, v9
3:
    vadd.vv v14, v8, v9
    vadd.vv v15, v14, v14
    vmv.x.s a1, v15
    andi    t4, a1, 4
    beqz    t4, 4f
    vadd.vv v8, v15, v14
    vadd.vv v9, v8, v15
4:
    vadd.vv v8, v8, v9
    vsub.vv v9, v8, v9
    vsub.vv v8, v8, v9
    vmv.x.s a2, v8
    add     s2, s2, a2
    andi    t5, a2, 1
    bnez    t5, 5f
    vadd.vv v16, v8, v9
    vadd.vv v17, v16, v16
5:
    vadd.vv v18, v8, v9
    addi    s0, s0, -1
    bnez    s0, 1b
    j       pass
pass:
    SR_EPILOGUE
