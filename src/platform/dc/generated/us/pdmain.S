#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6c60,"ax",@progbits
    .align 5
    .global FUN_8c1f6c60
    .type FUN_8c1f6c60,@function
FUN_8c1f6c60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f6c60_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f6c60_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f6c60_16
    or	#240,r0
.LFUN_8c1f6c60_16:
    mov.l	.LFUN_8c1f6c60_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f6c60_1e
    or	#15,r0
.LFUN_8c1f6c60_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6c60_28:
    .long	0x003fff00
.LFUN_8c1f6c60_2c:
    .long	0x00020000
.LFUN_8c1f6c60_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f6c60,.-FUN_8c1f6c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f72a0,"ax",@progbits
    .align 5
    .global FUN_8c1f72a0
    .type FUN_8c1f72a0,@function
FUN_8c1f72a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f72a0_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f72a0_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f72a0_16
    or	#240,r0
.LFUN_8c1f72a0_16:
    mov.l	.LFUN_8c1f72a0_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f72a0_1e
    or	#15,r0
.LFUN_8c1f72a0_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f72a0_28:
    .long	0x003fff00
.LFUN_8c1f72a0_2c:
    .long	0x00020000
.LFUN_8c1f72a0_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f72a0,.-FUN_8c1f72a0
#endif

#endif
