.section .text
.globl _start
.option norvc
_start:
    .include "sr_common.inc"
    SR_PROLOGUE
    la      t0, src_a
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vle32.v v8, (t0)
    vle32.v v9, (t0)
    vfdiv.vv v10, v8, v9
    vfadd.vv v10, v8, v9
    vfadd.vv v11, v10, v10
    vfmul.vv v11, v11, v8
    vfsqrt.v v12, v8
    vadd.vv v12, v8, v9
    vadd.vv v13, v12, v12
    vfredusum.vs v14, v8, v9
    vadd.vv v14, v8, v9
    vadd.vv v15, v14, v14
    vfredosum.vs v16, v8, v9
    vfadd.vv v16, v8, v9
    vfadd.vv v17, v16, v16
    li      a0, 32
    vsetvli a1, a0, e32, m4, ta, ma
    vmv2r.v v12, v8
    vadd.vv v16, v8, v8
    vadd.vv v20, v12, v12
    vmv1r.v v22, v8
    vadd.vv v24, v22, v22
    vmv2r.v v26, v8
    vmv1r.v v28, v9
    vadd.vv v8, v24, v24
    vadd.vv v8, v8, v8
    vadd.vv v8, v8, v8
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vmv.s.x v30, a0
    vadd.vv v30, v8, v9
    vadd.vv v31, v30, v30
    vfmacc.vv v10, v8, v9
    vfmacc.vv v10, v8, v9
    vfmacc.vv v10, v8, v9
    vfmacc.vv v10, v10, v9
    j       pass
pass:
    SR_EPILOGUE
