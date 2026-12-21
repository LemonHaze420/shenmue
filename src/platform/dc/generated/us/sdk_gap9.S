#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20d200,"ax",@progbits
    .align 5
    .global FUN_8c20d200
    .type FUN_8c20d200,@function
FUN_8c20d200:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d200_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20d200_10:
    .long	_DAT_8c2649b0
    .balign 32
    .size FUN_8c20d200,.-FUN_8c20d200
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f34c0,"ax",@progbits
    .align 5
    .global FUN_8c1f34c0
    .type FUN_8c1f34c0,@function
FUN_8c1f34c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#31,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c1f34c0_12
    mov.l	.LFUN_8c1f34c0_1c,r1
    mov	r4,r0
    shll2	r0
    mov.l	r5,@(r0,r1)
.LFUN_8c1f34c0_12:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f34c0_1c:
    .long	_DAT_8c30c898
    .size FUN_8c1f34c0,.-FUN_8c1f34c0
#endif

#endif
