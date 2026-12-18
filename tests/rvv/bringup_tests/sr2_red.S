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
    vredsum.vs v4, v10, v12
    vredsum.vs v6, v8, v4
    vmv.x.s a2, v6
    vadd.vv v14, v10, v8
    li      t2, 77
    vmv.s.x v16, t2
    vredmax.vs v18, v14, v16
    vredsum.vs v18, v14, v18
    vmv.x.s a3, v18
    li      a0, 8
    vsetvli a1, a0, e32, m1, ta, ma
    vadd.vv v20, v8, v8
    vmv.s.x v21, a3
    vadd.vv v22, v21, v20
    vmv.s.x v22, a2
    vadd.vv v23, v22, v21
    vmseq.vv v0, v20, v8
    vadd.vv v24, v20, v20, v0.t
    vmsltu.vv v0, v8, v20
    vadd.vv v25, v24, v24, v0.t
    vadd.vv v26, v25, v24
    vmsne.vv v1, v26, v25
    vmand.mm v2, v1, v0
    vadd.vv v27, v26, v26, v0.t
    vmv.s.x v28, x0
    vredsum.vs v28, v27, v28
    vadd.vv v29, v28, v28
    vmv.x.s a4, v29
    vmv.s.x v30, a4
    vadd.vv v31, v30, v29
    vadd.vv v0, v31, v30
    vadd.vv v3, v0, v0, v0.t
    j       pass
pass:
    SR_EPILOGUE
