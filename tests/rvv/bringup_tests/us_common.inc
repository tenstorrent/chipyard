# common for us* (US store pass-1 decouple) tests
.macro US_PROLOGUE
    la      sp, stack_top
    la      t0, trap_vector
    csrw    mtvec, t0
    li      t0, (3 << 9) | (3 << 13)
    csrs    mstatus, t0
    csrw    vstart, x0
    li      gp, 1
.endm
.macro US_EPILOGUE
pass:
    li      gp, 1
    j       write_tohost
fail:
    slli    gp, gp, 1
    ori     gp, gp, 1
    j       write_tohost
write_tohost:
    la      t5, tohost
    sd      gp, 0(t5)
1:  j       1b
.align 2
trap_vector:
    li      gp, 0x1F
    j       fail
.endm
.macro US_DATA
.section .data
.align 6
.global tohost
tohost:   .dword 0
.align 6
.global fromhost
fromhost: .dword 0
.align 6
src:
    .rept 512
    .dword 0x0101010101010101 * ((. - src) / 8 % 251 + 1) + 0x1234
    .endr
.align 6
dst:
    .skip 8192
.align 6
poison:
    .skip 1024
.section .bss
.align 4
stack_bottom:
    .skip 4096
stack_top:
.endm
