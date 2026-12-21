#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6fe0,"ax",@progbits
    .align 5
    .global FUN_8c1f6fe0
    .type FUN_8c1f6fe0,@function
FUN_8c1f6fe0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f6fe0_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f6fe0_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f6fe0_16
    or	#240,r0
.LFUN_8c1f6fe0_16:
    mov.l	.LFUN_8c1f6fe0_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f6fe0_1e
    or	#15,r0
.LFUN_8c1f6fe0_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6fe0_28:
    .long	0x003fff00
.LFUN_8c1f6fe0_2c:
    .long	0x00020000
.LFUN_8c1f6fe0_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f6fe0,.-FUN_8c1f6fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f7620,"ax",@progbits
    .align 5
    .global FUN_8c1f7620
    .type FUN_8c1f7620,@function
FUN_8c1f7620:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f7620_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f7620_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f7620_16
    or	#240,r0
.LFUN_8c1f7620_16:
    mov.l	.LFUN_8c1f7620_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f7620_1e
    or	#15,r0
.LFUN_8c1f7620_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f7620_28:
    .long	0x003fff00
.LFUN_8c1f7620_2c:
    .long	0x00020000
.LFUN_8c1f7620_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f7620,.-FUN_8c1f7620
#endif

#endif
