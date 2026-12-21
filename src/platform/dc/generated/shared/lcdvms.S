#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1f40a0,"ax",@progbits
    .align 5
    .global FUN_8c1f40a0
    .type FUN_8c1f40a0,@function
FUN_8c1f40a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r0
    cmp/eq	#2,r0
    bt	.LFUN_8c1f40a0_60
    mov	#2,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c1f40a0_20
    cmp/eq	#1,r0
    bt	.LFUN_8c1f40a0_40
    bra	.LFUN_8c1f40a0_a0
    nop
    nop
    nop
    nop
.LFUN_8c1f40a0_20:
    cmp/eq	#3,r0
    bt	.LFUN_8c1f40a0_80
    bra	.LFUN_8c1f40a0_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f40a0_40:
    mov.l	.LFUN_8c1f40a0_b0,r1
    jsr	@r1
    nop
    bra	.LFUN_8c1f40a0_a6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f40a0_60:
    mov.l	.LFUN_8c1f40a0_b4,r1
    jsr	@r1
    nop
    bra	.LFUN_8c1f40a0_a6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f40a0_80:
    mov.l	.LFUN_8c1f40a0_b8,r1
    jsr	@r1
    nop
    bra	.LFUN_8c1f40a0_a6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f40a0_a0:
    mov.l	.LFUN_8c1f40a0_bc,r1
    jsr	@r1
    nop
.LFUN_8c1f40a0_a6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f40a0_b0:
    .long	_pdVmsLcdBltAsmFlipH
.LFUN_8c1f40a0_b4:
    .long	_pdVmsLcdBltAsmFlipV
.LFUN_8c1f40a0_b8:
    .long	_pdVmsLcdBltAsmFlipHV
.LFUN_8c1f40a0_bc:
    .long	_pdVmsLcdBltAsm
    .size FUN_8c1f40a0,.-FUN_8c1f40a0

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f4dc0,"ax",@progbits
    .align 5
    .global FUN_8c1f4dc0
    .type FUN_8c1f4dc0,@function
FUN_8c1f4dc0:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c1f4dc0_e
    mov.l	.LFUN_8c1f4dc0_20,r1
    mov.l	@r1,r1
    mov.l	r1,@r4
.LFUN_8c1f4dc0_e:
    tst	r5,r5
    bt	.LFUN_8c1f4dc0_18
    mov.l	.LFUN_8c1f4dc0_24,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
.LFUN_8c1f4dc0_18:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4dc0_20:
    .long	__mp_MajorVersion
.LFUN_8c1f4dc0_24:
    .long	__mp_MinorVersion
    .balign 32
    .size FUN_8c1f4dc0,.-FUN_8c1f4dc0
#endif

#endif
