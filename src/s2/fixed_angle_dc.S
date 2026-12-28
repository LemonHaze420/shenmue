#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .section .text.am2ArcTanFixed,"ax",@progbits
    .align 2
    .global _am2ArcTanFixed
    .type _am2ArcTanFixed,@function
_am2ArcTanFixed:
    fmov fr12,@-r15
    mov.l .Lcoefficients_ptr,r0
    fmov fr13,@-r15
    fmov fr4,fr0
    fabs fr0
    fmov fr4,fr2
    fldi1 fr1
    fcmp/gt fr1,fr0
    bf/s .Latan_series
    pref @r0
    fdiv fr2,fr1
    fmov fr1,fr2
.Latan_series:
    fmov fr2,fr0
    fmov @r0+,fr6
    fmul fr0,fr0
    fmov @r0+,fr7
    fmul fr0,fr6
    fmov @r0+,fr8
    fdiv fr7,fr6
    fmov @r0+,fr9
    fmul fr0,fr8
    pref @r0
    fadd fr6,fr9
    fmov @r0+,fr10
    fdiv fr9,fr8
    fmov @r0+,fr11
    fmul fr0,fr10
    fmov @r0+,fr6
    fadd fr8,fr11
    fmov @r0+,fr7
    fdiv fr11,fr10
    pref @r0
    fmul fr0,fr6
    fmov @r0+,fr8
    fadd fr10,fr7
    fmov @r0+,fr9
    fdiv fr7,fr6
    fmov @r0+,fr10
    fmul fr0,fr8
    fmov @r0+,fr11
    fadd fr6,fr9
    pref @r0
    fdiv fr9,fr8
    fmov @r0+,fr12
    fmul fr0,fr10
    fmov @r0+,fr13
    fadd fr8,fr11
    fmov @r0+,fr6
    fdiv fr11,fr10
    fmov @r0+,fr7
    fmul fr0,fr12
    pref @r0
    fadd fr10,fr13
    fmov @r0+,fr8
    fdiv fr13,fr12
    fmov @r0+,fr9
    fmul fr0,fr6
    fmov @r0+,fr10
    fadd fr12,fr7
    fmov @r0+,fr11
    fdiv fr7,fr6
    pref @r0
    fmul fr0,fr8
    fmov @r0+,fr12
    fadd fr6,fr9
    fmov @r0+,fr13
    fdiv fr9,fr8
    fmov @r0+,fr6
    fmul fr0,fr10
    fmov @r0+,fr7
    fadd fr8,fr11
    pref @r0
    fdiv fr11,fr10
    fmov @r0+,fr8
    fmul fr0,fr12
    fmov @r0+,fr9
    fadd fr10,fr13
    fmov @r0+,fr1
    fdiv fr13,fr12
    fmov @r0+,fr3
    fmul fr0,fr6
    fmov @r0+,fr5
    fadd fr12,fr7
    fdiv fr7,fr6
    fmul fr0,fr8
    fadd fr6,fr9
    fldi1 fr0
    fdiv fr9,fr8
    fadd fr0,fr8
    fdiv fr8,fr2
    fadd fr1,fr2
    fmul fr3,fr2
    fdiv fr1,fr2
    fadd fr5,fr2
    ftrc fr2,fpul
    fmov @r15+,fr13
    sts fpul,r0
    fmov @r15+,fr12
    fcmp/gt fr0,fr4
    bf/s .Latan_negative
    extu.w r0,r0
    mov.w .Lquarter_turn,r1
    sub r0,r1
    rts
    extu.w r1,r0
.Lquarter_turn:
    .short 0x4000
.Lcoefficients_ptr:
    .long .Lcoefficients
.Latan_negative:
    fneg fr0
    fcmp/gt fr4,fr0
    bf .Latan_done
    mov.l .Lnegative_quarter_turn,r1
    sub r0,r1
    rts
    extu.w r1,r0
    .align 2
.Lnegative_quarter_turn:
    .long 0xc000
.Latan_done:
    rts
    nop
    .size _am2ArcTanFixed,.-_am2ArcTanFixed

    .global _InverseFixedAtan2__Q27shenmue2s2ff
    .type _InverseFixedAtan2__Q27shenmue2s2ff,@function
_InverseFixedAtan2__Q27shenmue2s2ff:
    fneg fr4
    fneg fr5
    fcmp/gt fr5,fr4
    movt r0
    shll r0
    fmov fr4,fr1
    fneg fr1
    fcmp/gt fr5,fr1
    movt r1
    or r1,r0
    shll2 r0
    mov.l .Lsector_table_ptr,r1
    mov.l @(r0,r1),r0
    jmp @r0
    fldi0 fr0
    .align 2
.Lsector_table_ptr:
    .long .Lsector_table
.Lpositive_x:
    fcmp/eq fr5,fr0
    bf .Latan_y_over_x
    rts
    xor r0,r0
.Latan_y_over_x:
    bra _am2ArcTanFixed
    fdiv fr5,fr4

    .macro vertical_sector angle
    fcmp/eq fr4,fr0
    bf 1f
    mov.l \angle,r0
    rts
    nop
1:
    sts.l pr,@-r15
    fdiv fr4,fr5
    bsr _am2ArcTanFixed
    fmov fr5,fr4
    lds.l @r15+,pr
    mov.l \angle,r1
    sub r0,r1
    rts
    extu.w r1,r0
    .endm

.Lnegative_y:
    vertical_sector .Ldown
.Lpositive_y:
    vertical_sector .Lup
.Lnegative_x:
    fcmp/eq fr5,fr0
    bf .Latan_opposite
    mov.l .Lleft,r0
    rts
    nop
.Latan_opposite:
    sts.l pr,@-r15
    bsr _am2ArcTanFixed
    fdiv fr5,fr4
    lds.l @r15+,pr
    mov.l .Lleft,r1
    add r1,r0
    rts
    extu.w r0,r0
    .align 2
.Lsector_table:
    .long .Lpositive_x, .Lnegative_y, .Lpositive_y, .Lnegative_x
.Ldown:
    .long 0xc000
.Lleft:
    .long 0x8000
.Lup:
    .long 0x4000
    .size _InverseFixedAtan2__Q27shenmue2s2ff,.-_InverseFixedAtan2__Q27shenmue2s2ff

.Lcoefficients:
    .float 169.0, 27.0, 144.0, 25.0, 121.0, 23.0, 100.0, 21.0
    .float 81.0, 19.0, 64.0, 17.0, 49.0, 15.0, 36.0, 13.0
    .float 25.0, 11.0, 16.0, 9.0, 9.0, 7.0, 4.0, 5.0, 1.0, 3.0
    .float 6.283185307179586, 65536.0, 0.5
#endif
