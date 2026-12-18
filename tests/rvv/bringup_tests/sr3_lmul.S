.section .text
.globl _start
.option norvc
_start:
    .include "sr_common.inc"
    SR_PROLOGUE
    la      t0, src_i
    li      a0, 32
    vsetvli a1, a0, e32, m4, ta, ma
    vle32.v v8, (t0)
    vadd.vv v12, v8, v8
    vadd.vv v16, v12, v8
    vadd.vv v20, v16, v16
    vsub.vv v24, v20, v12
    vmv4r.v v28, v24
    vadd.vv v8, v28, v24
    vmv2r.v v12, v8
    vmv1r.v v14, v8
    li      a0, 16
    vsetvli a1, a0, e32, m2, ta, ma
    vadd.vv v16, v12, v14
    li      a0, 32
    vsetvli a1, a0, e32, m4, ta, ma
    li      a0, 16
    vsetvli a1, a0, e32, m2, ta, ma
    vadd.vv v2, v8, v8
    vwadd.vv v4, v2, v2
    vwadd.vv v24, v4, v2
    vwadd.wv v28, v24, v2
    vnsrl.wi v4, v4, 1
    vadd.vv v10, v4, v4
    vnsrl.wi v14, v28, 1
    vadd.vv v18, v14, v10
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vadd.vv v1, v2, v3
    vadd.vv v2, v1, v1
    vadd.vv v2, v2, v1
    li      a0, 16
    vsetvli a1, a0, e32, m2, ta, ma
    vadd.vv v20, v2, v4
    vadd.vv v22, v20, v20
    vadd.vv v20, v22, v20
    li      a0, 8
    vsetvli a1, a0, e16, mf2, ta, ma
    vadd.vv v8, v9, v10
    vadd.vv v9, v8, v8
    vadd.vv v8, v9, v8
    li      a0, 32
    vsetvli a1, a0, e32, m4, ta, ma
    vadd.vv v8, v8, v12
    vadd.vv v12, v8, v8
    vadd.vv v8, v12, v8
    vadd.vv v16, v8, v8
    vadd.vv v16, v16, v16
    j       pass
pass:
    SR_EPILOGUE
