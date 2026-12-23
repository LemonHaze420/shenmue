#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3460,"ax",@progbits
    .align 5
    .global FUN_8c1f3460
    .type FUN_8c1f3460,@function
FUN_8c1f3460:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3460_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f3460_10:
    .long	_DAT_8c30dcd0
    .balign 32
    .size FUN_8c1f3460,.-FUN_8c1f3460
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20d580,"ax",@progbits
    .align 5
    .global FUN_8c20d580
    .type FUN_8c20d580,@function
FUN_8c20d580:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d580_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20d580_10:
    .long	_DAT_8c265d58
    .balign 32
    .size FUN_8c20d580,.-FUN_8c20d580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3480,"ax",@progbits
    .align 5
    .global FUN_8c1f3480
    .type FUN_8c1f3480,@function
FUN_8c1f3480:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3480_14,r1
    add	#1,r4
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3480_14:
    .long	_DAT_8c30dd60
    .balign 32
    .size FUN_8c1f3480,.-FUN_8c1f3480
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f34a0,"ax",@progbits
    .align 5
    .global FUN_8c1f34a0
    .type FUN_8c1f34a0,@function
FUN_8c1f34a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f34a0_10,r1
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f34a0_10:
    .long	_DAT_8c30dd7c
    .balign 32
    .size FUN_8c1f34a0,.-FUN_8c1f34a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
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
    .long	_DAT_8c30dcd8
    .size FUN_8c1f34c0,.-FUN_8c1f34c0
#endif

#endif
