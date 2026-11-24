.section .text
.globl _start
.option norvc
_start:
    .include "sr_common.inc"
    SR_PROLOGUE
    la      t0, src_i
    li      a0, 16
    vsetvli a1, a0, e16, m1, ta, ma
    vle16.v v4, (t0)
    addi    t1, t0, 32
    vle16.v v5, (t1)
    vwadd.vv v8, v4, v5
    vnsrl.wi v12, v8, 0
    vwaddu.wv v14, v8, v12
    vnsrl.wi v16, v14, 1
    vwmul.vv v18, v16, v12
    vnsra.wi v20, v18, 2
    vadd.vv v21, v20, v16
    vwadd.vv v22, v21, v20
    vnsrl.wv v24, v22, v12
    vadd.vv v25, v24, v21
    j       pass
pass:
    SR_EPILOGUE
