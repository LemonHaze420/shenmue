#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1ef5a0,"ax",@progbits
    .align 5
    .global FUN_8c1ef5a0
    .type FUN_8c1ef5a0,@function
FUN_8c1ef5a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r6,r13
    mov.l	@r5,r11
    mov	r5,r8
    add	#16,r8
    mov.l	.LFUN_8c1ef5a0_80,r1
    jsr	@r1
    nop
    extu.b	r0,r12
    mov	#0,r9
    cmp/ge	r11,r9
    bt	.LFUN_8c1ef5a0_68
.LFUN_8c1ef5a0_2a:
    mov	r8,r1
    add	#9,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    cmp/eq	r12,r1
    bf	.LFUN_8c1ef5a0_60
    mov	r13,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1ef5a0_48
    mov	r8,r5
    add	#10,r5
    mov	r10,r4
    mov.l	.LFUN_8c1ef5a0_84,r1
    bra	.LFUN_8c1ef5a0_50
    nop
.LFUN_8c1ef5a0_48:
    mov	r8,r5
    add	#10,r5
    mov	r10,r4
    mov.l	.LFUN_8c1ef5a0_88,r1
.LFUN_8c1ef5a0_50:
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c1ef5a0_60
    mov	r9,r0
    add	#1,r0
    bra	.LFUN_8c1ef5a0_6a
    nop
.LFUN_8c1ef5a0_60:
    add	#1,r9
    add	#44,r8
    cmp/ge	r11,r9
    bf	.LFUN_8c1ef5a0_2a
.LFUN_8c1ef5a0_68:
    mov	#0,r0
.LFUN_8c1ef5a0_6a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef5a0_80:
    .long	FUN_8c1ef6c0
.LFUN_8c1ef5a0_84:
    .long	FUN_8c1ef5c0
.LFUN_8c1ef5a0_88:
    .long	FUN_8c1ef620
    .balign 32
    .size FUN_8c1ef5a0,.-FUN_8c1ef5a0
#endif

#endif
