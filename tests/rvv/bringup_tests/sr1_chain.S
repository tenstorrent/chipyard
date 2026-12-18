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
    addi    t1, t0, 32
    vle32.v v9, (t1)
    vfadd.vv v10, v8, v9
    vfadd.vv v11, v10, v8
    vfadd.vv v12, v10, v11
    vfsub.vv v13, v12, v10
    vfsub.vv v14, v8, v13
    vfadd.vv v15, v14, v14
    vfmul.vv v16, v15, v12
    vfmacc.vv v16, v15, v14
    vfmacc.vv v16, v16, v16
    vfadd.vv v17, v16, v10
    vadd.vv v18, v8, v9
    vadd.vv v19, v18, v18
    vadd.vv v20, v19, v18
    vmv1r.v v21, v20
    vmv1r.v v22, v21
    vadd.vv v23, v22, v21
    vfadd.vv v24, v17, v17
    vmv1r.v v25, v24
    vfadd.vv v26, v25, v24
    vsub.vv v27, v23, v20
    vsub.vv v28, v20, v27
    vmv1r.v v29, v28
    vfadd.vv v30, v13, v26
    vadd.vv v31, v29, v27
    vadd.vv v8, v8, v8
    vadd.vv v8, v8, v8
    vadd.vv v8, v8, v9
    vadd.vv v9, v8, v8
    vadd.vv v9, v9, v8
    j       pass
pass:
    SR_EPILOGUE
