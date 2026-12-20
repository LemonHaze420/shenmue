#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .text
    .align 2
    .global _setjmp
    .type _setjmp,@function
_setjmp:
    mov.l	r15,@r4
    mov.l	r14,@(4,r4)
    sts	pr,r14
    mov.l	r14,@(8,r4)
    mov.l	@(4,r4),r14
    mov.l	r13,@(12,r4)
    mov.l	r12,@(16,r4)
    mov.l	r11,@(20,r4)
    mov.l	r10,@(24,r4)
    mov.l	r9,@(28,r4)
    mov.l	r8,@(32,r4)
    mov.l	r7,@(36,r4)
    mov.l	r6,@(40,r4)
    mov.l	r5,@(44,r4)
    mov.l	r4,@(48,r4)
    add	#48,r4
    mov.l	r3,@(4,r4)
    mov.l	r2,@(8,r4)
    mov.l	r1,@(12,r4)
    mov.l	r0,@(16,r4)
    sts	mach,r0
    mov.l	r0,@(20,r4)
    sts	macl,r0
    mov.l	r0,@(24,r4)
    stc	gbr,r0
    mov.l	r0,@(28,r4)
    add	#92,r4
    sts	fpscr,r0
    mov.l	r0,@(8,r4)
    sts	fpul,r0
    mov.l	r0,@(4,r4)
    fmov.s	fr15,@r4
    fmov.s	fr14,@-r4
    fmov.s	fr13,@-r4
    fmov.s	fr12,@-r4
    fmov.s	fr11,@-r4
    fmov.s	fr10,@-r4
    fmov.s	fr9,@-r4
    fmov.s	fr8,@-r4
    fmov.s	fr7,@-r4
    fmov.s	fr6,@-r4
    fmov.s	fr5,@-r4
    fmov.s	fr4,@-r4
    fmov.s	fr3,@-r4
    fmov.s	fr2,@-r4
    fmov.s	fr1,@-r4
    fmov.s	fr0,@-r4
    add	#-32,r4
    mov.l	@r4,r4
    rts
    mov	#0,r0
    .size _setjmp,.-_setjmp

#endif
