#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fc100,"ax",@progbits
    .align 5
    .global FUN_8c1fc100
    .type FUN_8c1fc100,@function
FUN_8c1fc100:
.LFUN_8c1fc100_0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fc100_50,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fc100_40
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fc100_54,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fc100_58,r1
    mov	r8,r4
    mov	#1,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fc100_42
    nop
    nop
    nop
    nop
.LFUN_8c1fc100_40:
    mov	#-1,r0
.LFUN_8c1fc100_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fc100_50:
    .long	FUN_8c1fdca0
.LFUN_8c1fc100_54:
    .long	FUN_8c1fdce0
.LFUN_8c1fc100_58:
    .long	FUN_8c1fdcc0
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fc100_b0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fc100_a0
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fc100_b4,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fc100_b8,r1
    mov	r8,r4
    mov	#18,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fc100_a2
    nop
    nop
    nop
    nop
.LFUN_8c1fc100_a0:
    mov	#-1,r0
.LFUN_8c1fc100_a2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fc100_b0:
    .long	FUN_8c1fdca0
.LFUN_8c1fc100_b4:
    .long	FUN_8c1fdce0
.LFUN_8c1fc100_b8:
    .long	FUN_8c1fdcc0
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fc100_d8,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fc100_d8:
    .long	.LFUN_8c1fc100_0
    .balign 32
    .size FUN_8c1fc100,.-FUN_8c1fc100
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fe6e0,"ax",@progbits
    .align 5
    .global FUN_8c1fe6e0
    .type FUN_8c1fe6e0,@function
FUN_8c1fe6e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#0,r10
    mov	#0,r8
    mov	#1,r9
    mov.l	.LFUN_8c1fe6e0_44,r12
    mov	#7,r11
.LFUN_8c1fe6e0_1a:
    mov	r8,r4
    jsr	@r12
    nop
    tst	r0,r0
    bt	.LFUN_8c1fe6e0_26
    or	r9,r10
.LFUN_8c1fe6e0_26:
    add	#1,r8
    add	r9,r9
    cmp/gt	r11,r8
    bf	.LFUN_8c1fe6e0_1a
    mov	r10,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fe6e0_44:
    .long	FUN_8c2076c0
    .balign 32
    .size FUN_8c1fe6e0,.-FUN_8c1fe6e0
#endif

#endif
