#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .text
    .align 2
    .global _longjmp
    .type _longjmp,@function
_longjmp:
    mov.l	.Lvalue_address,r0
    mov.l	r5,@r0
    add	#80,r4
    fmov.s	@r4+,fr0
    fmov.s	@r4+,fr1
    fmov.s	@r4+,fr2
    fmov.s	@r4+,fr3
    fmov.s	@r4+,fr4
    fmov.s	@r4+,fr5
    fmov.s	@r4+,fr6
    fmov.s	@r4+,fr7
    fmov.s	@r4+,fr8
    fmov.s	@r4+,fr9
    fmov.s	@r4+,fr10
    fmov.s	@r4+,fr11
    fmov.s	@r4+,fr12
    fmov.s	@r4+,fr13
    fmov.s	@r4+,fr14
    fmov.s	@r4,fr15
    mov.l	@(4,r4),r0
    lds	r0,fpul
    mov.l	@(8,r4),r0
    lds	r0,fpscr
    add	#-88,r4
    mov.l	@(24,r4),r0
    ldc	r0,gbr
    mov.l	@(20,r4),r0
    lds	r0,macl
    mov.l	@(16,r4),r0
    lds	r0,mach
    mov.l	@(8,r4),r1
    mov.l	@(4,r4),r2
    mov.l	@r4,r3
    add	#-52,r4
    mov.l	@(44,r4),r5
    mov.l	@(40,r4),r6
    mov.l	@(36,r4),r7
    mov.l	@(32,r4),r8
    mov.l	@(28,r4),r9
    mov.l	@(24,r4),r10
    mov.l	@(20,r4),r11
    mov.l	@(16,r4),r12
    mov.l	@(12,r4),r13
    mov.l	@(4,r4),r14
    mov	r4,r0
    mov.l	@(48,r0),r4
    mov.l	@r0,r15
    mov.l	@(8,r0),r0
    lds	r0,pr
    mov.l	.Lvalue_address,r0
    mov.l	@r0,r0
    cmp/eq	#0,r0
    bf	.Lreturn
    mov	#1,r0
.Lreturn:
    rts
    nop
    .align 2
.Lvalue_address:
    .long	.Lvalue
    .size _longjmp,.-_longjmp

    .section .bss
    .align 2
.Lvalue:
    .space 4

#endif
