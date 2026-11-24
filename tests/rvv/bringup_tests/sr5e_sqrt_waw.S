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
    vfsqrt.v v12, v8
    vadd.vv v12, v8, v9
    vadd.vv v13, v12, v12
    j       pass
pass:
    SR_EPILOGUE
