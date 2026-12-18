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
    addi    t1, t0, 64
    vle32.v v10, (t1)
    vmsltu.vv v1, v8, v10
    vmseq.vv v2, v8, v8
    vmand.mm v3, v1, v2
    vmxor.mm v4, v3, v1
    vcompress.vm v12, v8, v3
    vcompress.vm v14, v12, v4
    vmsbf.m v5, v3
    vmsif.m v6, v5
    viota.m v16, v6
    vadd.vv v18, v16, v12
    vcpop.m a2, v6
    vfirst.m a3, v5
    vmv.x.s a4, v18
    j       pass
pass:
    SR_EPILOGUE
