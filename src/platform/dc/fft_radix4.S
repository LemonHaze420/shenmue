#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define FFT_RADIX4 _FftRadix4__Q37shenmue2dc3sdkPQ27shenmuet8Vector2T1ZflPCQ27shenmuet8Vector2T1Zf

    .macro butterfly ax, ay, bx, by, x, y, temp
    fmov    \ax,\x
    fsub    \bx,\x
    fadd    \bx,\ax
    fmov    \ay,\y
    fsub    \by,\y
    fadd    \by,\ay
    fmov    fr8,\temp
    fneg    \temp
    .endm

    .macro rotate x, y, temp, imag
    fmov    \y,\imag
    fmul    fr10,\imag
    fmov    \temp,fr0
    fmac    fr0,\x,\imag
    fmov    \y,fr1
    fmul    fr8,fr1
    fmov    \x,fr0
    fmac    fr0,fr10,fr1
    fmov    fr1,\x
    .endm

    .macro combine ax, ay, bx, by, y
    butterfly \ax,\ay,\bx,\by,fr6,\y,fr7
    fmov    \y,fr1
    fmul    fr10,fr1
    fmov    fr7,fr0
    fmac    fr0,fr6,fr1
    fmov    fr1,fr7
    fmov    \y,fr1
    fmul    fr8,fr1
    fmov    fr6,fr0
    fmac    fr0,fr10,fr1
    fmov    fr1,fr6
    .endm

    .section .text.FftRadix4,"ax",@progbits
    .align 5
    .global FFT_RADIX4
    .type FFT_RADIX4,@function
FFT_RADIX4:
    mov.l   r14,@-r15
    fmov    fr12,@-r15
    fmov    fr13,@-r15
    mov     r15,r14
    mov     #1,r1
    shld    r5,r1
    shar    r1
    mov     r6,r5
    mov     r1,r0
    shar    r0
    fmov    @r4+,fr12
    fmov    @r4+,fr11
    mov     r4,r7
.Lradix4:
    fmov    @r4+,fr6
    fmov    @r4+,fr7
    mov     r4,r3
    fmov    @r5+,fr10
    fmov    @r5+,fr8
    butterfly fr12,fr11,fr6,fr7,fr4,fr6,fr1
    rotate  fr4,fr6,fr1,fr5

    fmov    @r4+,fr13
    fmov    @r4+,fr2
    mov     r4,r1
    fmov    @r4+,fr6
    fmov    @r4+,fr7
    mov     r4,r2
    fmov    @r5+,fr10
    fmov    @r5+,fr8
    butterfly fr13,fr2,fr6,fr7,fr9,fr6,fr1
    rotate  fr9,fr6,fr1,fr3

    fmov    @r6+,fr10
    fmov    @r6+,fr8
    combine fr12,fr11,fr13,fr2,fr13
    fmov    fr11,@-r7
    add     #-4,r7
    fmov    fr12,@r7
    fmov    fr7,@-r1
    add     #-4,r1
    fmov    fr6,@r1
    combine fr4,fr5,fr9,fr3,fr9
    fmov    @r4+,fr12
    fmov    @r4+,fr11
    mov     r4,r7
    fmov    fr5,@-r3
    add     #-4,r3
    fmov    fr4,@r3
    fmov    fr7,@-r2
    add     #-4,r2
    dt      r0
    bf.s    .Lradix4
    fmov    fr6,@r2

    mov     r14,r15
    fmov    @r15+,fr13
    fmov    @r15+,fr12
    rts
    mov.l   @r15+,r14
    .size FFT_RADIX4,.-FFT_RADIX4
#endif
