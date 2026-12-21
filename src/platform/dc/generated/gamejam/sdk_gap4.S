#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dc5c0,"ax",@progbits
    .align 5
    .global FUN_0c1dc5c0
    .type FUN_0c1dc5c0,@function
FUN_0c1dc5c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    flds	fr4,fpul
    sts	fpul,r8
    mov	#-23,r1
    mov	r8,r2
    shad	r1,r2
    mov	r2,r1
    add	#-127,r1
    swap.w	r8,r0
    exts.w	r0,r0
    or	#128,r0
    cmp/pz	r1
    bt.s	.LFUN_0c1dc5c0_26
    extu.b	r0,r0
    shad	r1,r0
    mov	#0,r1
.LFUN_0c1dc5c0_26:
    extu.b	r1,r1
    mov	r0,r8
    shll8	r8
    or	r1,r8
    mov.l	.LFUN_0c1dc5c0_40,r1
    jsr	@r1
    mov	r8,r4
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    mov.l	@r15+,r8
.LFUN_0c1dc5c0_40:
    .long	_kmSetFogDensity
    .balign 32, 0
    .size FUN_0c1dc5c0,.-FUN_0c1dc5c0
#endif

#endif
