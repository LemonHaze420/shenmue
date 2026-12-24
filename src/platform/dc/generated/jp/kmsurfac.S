#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208440,"ax",@progbits
    .align 5
    .global FUN_8c208440
    .type FUN_8c208440,@function
FUN_8c208440:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    exts.b	r5,r5
    mov.l	.LFUN_8c208440_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208440_40
    add	#-8,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208440_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208440_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208440_40:
    mov.l	.LFUN_8c208440_60,r1
    mov.l	.LFUN_8c208440_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208440_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208440_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c208440_5c:
    .long	FUN_8c2084c0
.LFUN_8c208440_60:
    .long	FUN_8c1f4ac0
.LFUN_8c208440_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c208440,.-FUN_8c208440
#endif

#endif
