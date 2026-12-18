# Bare-metal startup for Caracal crypto tests: zero GPRs + fcsr, enable
# mstatus.VS/FS, tohost in DRAM. Pass = tohost==1, fail = (idx<<1)|1.
    .option norvc
    .section .text.init
    .globl _start
_start:
    la    t0, trap_vector
    csrw  mtvec, t0
    li    t0, (3<<9)|(3<<13)      # VS=FS=Dirty
    csrs  mstatus, t0
    li    x1, 0
    li    x2, 0
    li    x3, 0
    li    x4, 0
    li    x5, 0
    li    x6, 0
    li    x7, 0
    li    x8, 0
    li    x9, 0
    li    x10, 0
    li    x11, 0
    li    x12, 0
    li    x13, 0
    li    x14, 0
    li    x15, 0
    li    x16, 0
    li    x17, 0
    li    x18, 0
    li    x19, 0
    li    x20, 0
    li    x21, 0
    li    x22, 0
    li    x23, 0
    li    x24, 0
    li    x25, 0
    li    x26, 0
    li    x27, 0
    li    x28, 0
    li    x29, 0
    li    x30, 0
    li    x31, 0
    fscsr x0
    la    sp, stack_top
    call  main                    # main() writes tohost and never returns
1:  j     1b

    .align 4
trap_vector:
    li    gp, 0x1F                # trap -> fail code idx 0xF
    la    t5, tohost
    sd    gp, 0(t5)
1:  j     1b

    .section .data
    .align 6
    .globl tohost
tohost:   .dword 0
    .globl fromhost
fromhost: .dword 0

    .section .bss
    .align 4
stack_bottom:
    .space 16384
    .globl stack_top
stack_top:
