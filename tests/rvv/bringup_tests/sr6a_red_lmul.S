.section .text
.globl _start
.option norvc
_start:
    .include "sr_common.inc"
    SR_PROLOGUE
    la      t0, src_i
    li      a0, 16
    vsetvli a1, a0, e32, m2, ta, ma
    vle32.v v8, (t0)
    vadd.vv v10, v8, v8
    vmv.s.x v12, x0
    vredsum.vs v13, v10, v12
    vmv.x.s a2, v13
    vmv.s.x v14, a2
    vredsum.vs v15, v8, v14
    vmv.x.s a3, v15
    li      a0, 32
    vsetvli a1, a0, e32, m4, ta, ma
    vle32.v v16, (t0)
    vadd.vv v20, v16, v16
    vmv.s.x v24, a3
    vredsum.vs v25, v20, v24
    vmv.x.s a4, v25
    vredmax.vs v26, v16, v25
    vmv.x.s a5, v26
    vadd.vv v28, v20, v16
    vredsum.vs v27, v28, v26
    vmv.x.s a6, v27
    li      a0, 32
    vsetvli a1, a0, e32, m8, ta, ma
    vle32.v v8, (t0)
    vadd.vv v16, v8, v8
    vmv.s.x v24, a6
    vredsum.vs v25, v16, v24
    vmv.x.s a7, v25
    vredmin.vs v26, v8, v25
    vmv.x.s t3, v26
    j       pass
pass:
    SR_EPILOGUE
